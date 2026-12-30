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
__attribute__((noinline)) void fn_009ba3b0(X86 *RECOMP_CTX c) {
    {   /* 009ba3b0 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ba3b5u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9ba3b0u; recomp_jump(c, 0x9ba3b5u); return;
}
__attribute__((noinline)) void fn_009ba3b5(X86 *RECOMP_CTX c) {
    wr32(0xae23e8u, (uint32_t)(c->r[0]));  /* 009ba3b5 MOV dword ptr [0xae23e8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ba3ba RET */
}
__attribute__((noinline)) void fn_009ba3c0(X86 *RECOMP_CTX c) {
    {   /* 009ba3c0 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ba3c5u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9ba3c0u; recomp_jump(c, 0x9ba3c5u); return;
}
__attribute__((noinline)) void fn_009ba3c5(X86 *RECOMP_CTX c) {
    wr32(0xae2404u, (uint32_t)(c->r[0]));  /* 009ba3c5 MOV dword ptr [0xae2404],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ba3ca RET */
}
__attribute__((noinline)) void fn_009ba3d0(X86 *RECOMP_CTX c) {
    {   /* 009ba3d0 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ba3d5u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9ba3d0u; recomp_jump(c, 0x9ba3d5u); return;
}
__attribute__((noinline)) void fn_009ba3d5(X86 *RECOMP_CTX c) {
    wr32(0xae2414u, (uint32_t)(c->r[0]));  /* 009ba3d5 MOV dword ptr [0xae2414],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ba3da RET */
}
__attribute__((noinline)) void fn_009ba3e0(X86 *RECOMP_CTX c) {
    {   /* 009ba3e0 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ba3e5u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9ba3e0u; recomp_jump(c, 0x9ba3e5u); return;
}
__attribute__((noinline)) void fn_009ba3e5(X86 *RECOMP_CTX c) {
    wr32(0xae2410u, (uint32_t)(c->r[0]));  /* 009ba3e5 MOV dword ptr [0xae2410],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ba3ea RET */
}
__attribute__((noinline)) void fn_009ba3f0(X86 *RECOMP_CTX c) {
    {   /* 009ba3f0 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ba3f5u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9ba3f0u; recomp_jump(c, 0x9ba3f5u); return;
}
__attribute__((noinline)) void fn_009ba3f5(X86 *RECOMP_CTX c) {
    wr32(0xae2418u, (uint32_t)(c->r[0]));  /* 009ba3f5 MOV dword ptr [0xae2418],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ba3fa RET */
}
__attribute__((noinline)) void fn_009ba400(X86 *RECOMP_CTX c) {
    {   /* 009ba400 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ba405u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9ba400u; recomp_jump(c, 0x9ba405u); return;
}
__attribute__((noinline)) void fn_009ba405(X86 *RECOMP_CTX c) {
    wr32(0xae240cu, (uint32_t)(c->r[0]));  /* 009ba405 MOV dword ptr [0xae240c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ba40a RET */
}
__attribute__((noinline)) void fn_009ba410(X86 *RECOMP_CTX c) {
    {   /* 009ba410 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ba415u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9ba410u; recomp_jump(c, 0x9ba415u); return;
}
__attribute__((noinline)) void fn_009ba415(X86 *RECOMP_CTX c) {
    wr32(0xae23f8u, (uint32_t)(c->r[0]));  /* 009ba415 MOV dword ptr [0xae23f8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ba41a RET */
}
__attribute__((noinline)) void fn_009ba420(X86 *RECOMP_CTX c) {
    {   /* 009ba420 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ba425u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9ba420u; recomp_jump(c, 0x9ba425u); return;
}
__attribute__((noinline)) void fn_009ba425(X86 *RECOMP_CTX c) {
    wr32(0xae2420u, (uint32_t)(c->r[0]));  /* 009ba425 MOV dword ptr [0xae2420],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ba42a RET */
}
__attribute__((noinline)) void fn_009ba430(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae2428u;  /* 009ba430 MOV ECX,0xae2428 */
    c->eip = 0x9ba435u; recomp_jump(c, 0x6f0c20u); return;  /* 009ba435 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009ba440(X86 *RECOMP_CTX c) {
    {   /* 009ba440 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ba445u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9ba440u; recomp_jump(c, 0x9ba445u); return;
}
__attribute__((noinline)) void fn_009ba445(X86 *RECOMP_CTX c) {
    wr32(0xae2458u, (uint32_t)(c->r[0]));  /* 009ba445 MOV dword ptr [0xae2458],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ba44a RET */
}
__attribute__((noinline)) void fn_009ba450(X86 *RECOMP_CTX c) {
    {   /* 009ba450 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ba455u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9ba450u; recomp_jump(c, 0x9ba455u); return;
}
__attribute__((noinline)) void fn_009ba455(X86 *RECOMP_CTX c) {
    wr32(0xae243cu, (uint32_t)(c->r[0]));  /* 009ba455 MOV dword ptr [0xae243c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ba45a RET */
}
__attribute__((noinline)) void fn_009ba460(X86 *RECOMP_CTX c) {
    {   /* 009ba460 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ba465u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9ba460u; recomp_jump(c, 0x9ba465u); return;
}
__attribute__((noinline)) void fn_009ba465(X86 *RECOMP_CTX c) {
    wr32(0xae2454u, (uint32_t)(c->r[0]));  /* 009ba465 MOV dword ptr [0xae2454],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ba46a RET */
}
__attribute__((noinline)) void fn_009ba470(X86 *RECOMP_CTX c) {
    {   /* 009ba470 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ba475u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9ba470u; recomp_jump(c, 0x9ba475u); return;
}
__attribute__((noinline)) void fn_009ba475(X86 *RECOMP_CTX c) {
    wr32(0xae247cu, (uint32_t)(c->r[0]));  /* 009ba475 MOV dword ptr [0xae247c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ba47a RET */
}
__attribute__((noinline)) void fn_009ba480(X86 *RECOMP_CTX c) {
    {   /* 009ba480 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ba485u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9ba480u; recomp_jump(c, 0x9ba485u); return;
}
__attribute__((noinline)) void fn_009ba485(X86 *RECOMP_CTX c) {
    wr32(0xae2460u, (uint32_t)(c->r[0]));  /* 009ba485 MOV dword ptr [0xae2460],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ba48a RET */
}
__attribute__((noinline)) void fn_009ba490(X86 *RECOMP_CTX c) {
    {   /* 009ba490 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ba495u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9ba490u; recomp_jump(c, 0x9ba495u); return;
}
__attribute__((noinline)) void fn_009ba495(X86 *RECOMP_CTX c) {
    wr32(0xae2438u, (uint32_t)(c->r[0]));  /* 009ba495 MOV dword ptr [0xae2438],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ba49a RET */
}
__attribute__((noinline)) void fn_009ba4a0(X86 *RECOMP_CTX c) {
    {   /* 009ba4a0 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ba4a5u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9ba4a0u; recomp_jump(c, 0x9ba4a5u); return;
}
__attribute__((noinline)) void fn_009ba4a5(X86 *RECOMP_CTX c) {
    wr32(0xae2488u, (uint32_t)(c->r[0]));  /* 009ba4a5 MOV dword ptr [0xae2488],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ba4aa RET */
}
__attribute__((noinline)) void fn_009ba4b0(X86 *RECOMP_CTX c) {
    {   /* 009ba4b0 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ba4b5u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9ba4b0u; recomp_jump(c, 0x9ba4b5u); return;
}
__attribute__((noinline)) void fn_009ba4b5(X86 *RECOMP_CTX c) {
    wr32(0xae2444u, (uint32_t)(c->r[0]));  /* 009ba4b5 MOV dword ptr [0xae2444],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ba4ba RET */
}
__attribute__((noinline)) void fn_009ba4c0(X86 *RECOMP_CTX c) {
    {   /* 009ba4c0 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ba4c5u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9ba4c0u; recomp_jump(c, 0x9ba4c5u); return;
}
__attribute__((noinline)) void fn_009ba4c5(X86 *RECOMP_CTX c) {
    wr32(0xae244cu, (uint32_t)(c->r[0]));  /* 009ba4c5 MOV dword ptr [0xae244c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ba4ca RET */
}
__attribute__((noinline)) void fn_009ba4d0(X86 *RECOMP_CTX c) {
    {   /* 009ba4d0 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ba4d5u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9ba4d0u; recomp_jump(c, 0x9ba4d5u); return;
}
__attribute__((noinline)) void fn_009ba4d5(X86 *RECOMP_CTX c) {
    wr32(0xae248cu, (uint32_t)(c->r[0]));  /* 009ba4d5 MOV dword ptr [0xae248c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ba4da RET */
}
__attribute__((noinline)) void fn_009ba4e0(X86 *RECOMP_CTX c) {
    {   /* 009ba4e0 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ba4e5u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9ba4e0u; recomp_jump(c, 0x9ba4e5u); return;
}
__attribute__((noinline)) void fn_009ba4e5(X86 *RECOMP_CTX c) {
    wr32(0xae2474u, (uint32_t)(c->r[0]));  /* 009ba4e5 MOV dword ptr [0xae2474],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ba4ea RET */
}
__attribute__((noinline)) void fn_009ba4f0(X86 *RECOMP_CTX c) {
    {   /* 009ba4f0 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ba4f5u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9ba4f0u; recomp_jump(c, 0x9ba4f5u); return;
}
__attribute__((noinline)) void fn_009ba4f5(X86 *RECOMP_CTX c) {
    wr32(0xae2448u, (uint32_t)(c->r[0]));  /* 009ba4f5 MOV dword ptr [0xae2448],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ba4fa RET */
}
__attribute__((noinline)) void fn_009ba500(X86 *RECOMP_CTX c) {
    {   /* 009ba500 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ba505u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9ba500u; recomp_jump(c, 0x9ba505u); return;
}
__attribute__((noinline)) void fn_009ba505(X86 *RECOMP_CTX c) {
    wr32(0xae2484u, (uint32_t)(c->r[0]));  /* 009ba505 MOV dword ptr [0xae2484],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ba50a RET */
}
__attribute__((noinline)) void fn_009ba510(X86 *RECOMP_CTX c) {
    {   /* 009ba510 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ba515u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9ba510u; recomp_jump(c, 0x9ba515u); return;
}
__attribute__((noinline)) void fn_009ba515(X86 *RECOMP_CTX c) {
    wr32(0xae2440u, (uint32_t)(c->r[0]));  /* 009ba515 MOV dword ptr [0xae2440],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ba51a RET */
}
__attribute__((noinline)) void fn_009ba520(X86 *RECOMP_CTX c) {
    {   /* 009ba520 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ba525u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9ba520u; recomp_jump(c, 0x9ba525u); return;
}
__attribute__((noinline)) void fn_009ba525(X86 *RECOMP_CTX c) {
    wr32(0xae245cu, (uint32_t)(c->r[0]));  /* 009ba525 MOV dword ptr [0xae245c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ba52a RET */
}
__attribute__((noinline)) void fn_009ba530(X86 *RECOMP_CTX c) {
    {   /* 009ba530 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ba535u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9ba530u; recomp_jump(c, 0x9ba535u); return;
}
__attribute__((noinline)) void fn_009ba535(X86 *RECOMP_CTX c) {
    wr32(0xae246cu, (uint32_t)(c->r[0]));  /* 009ba535 MOV dword ptr [0xae246c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ba53a RET */
}
__attribute__((noinline)) void fn_009ba540(X86 *RECOMP_CTX c) {
    {   /* 009ba540 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ba545u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9ba540u; recomp_jump(c, 0x9ba545u); return;
}
__attribute__((noinline)) void fn_009ba545(X86 *RECOMP_CTX c) {
    wr32(0xae2468u, (uint32_t)(c->r[0]));  /* 009ba545 MOV dword ptr [0xae2468],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ba54a RET */
}
__attribute__((noinline)) void fn_009ba550(X86 *RECOMP_CTX c) {
    {   /* 009ba550 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ba555u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9ba550u; recomp_jump(c, 0x9ba555u); return;
}
__attribute__((noinline)) void fn_009ba555(X86 *RECOMP_CTX c) {
    wr32(0xae2470u, (uint32_t)(c->r[0]));  /* 009ba555 MOV dword ptr [0xae2470],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ba55a RET */
}
__attribute__((noinline)) void fn_009ba560(X86 *RECOMP_CTX c) {
    {   /* 009ba560 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ba565u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9ba560u; recomp_jump(c, 0x9ba565u); return;
}
__attribute__((noinline)) void fn_009ba565(X86 *RECOMP_CTX c) {
    wr32(0xae2464u, (uint32_t)(c->r[0]));  /* 009ba565 MOV dword ptr [0xae2464],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ba56a RET */
}
__attribute__((noinline)) void fn_009ba570(X86 *RECOMP_CTX c) {
    {   /* 009ba570 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ba575u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9ba570u; recomp_jump(c, 0x9ba575u); return;
}
__attribute__((noinline)) void fn_009ba575(X86 *RECOMP_CTX c) {
    wr32(0xae2450u, (uint32_t)(c->r[0]));  /* 009ba575 MOV dword ptr [0xae2450],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ba57a RET */
}
__attribute__((noinline)) void fn_009ba580(X86 *RECOMP_CTX c) {
    {   /* 009ba580 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ba585u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9ba580u; recomp_jump(c, 0x9ba585u); return;
}
__attribute__((noinline)) void fn_009ba585(X86 *RECOMP_CTX c) {
    wr32(0xae2478u, (uint32_t)(c->r[0]));  /* 009ba585 MOV dword ptr [0xae2478],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ba58a RET */
}
__attribute__((noinline)) void fn_009ba590(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae2480u;  /* 009ba590 MOV ECX,0xae2480 */
    c->eip = 0x9ba595u; recomp_jump(c, 0x6f0c20u); return;  /* 009ba595 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009ba5a0(X86 *RECOMP_CTX c) {
    {   /* 009ba5a0 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ba5a5u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9ba5a0u; recomp_jump(c, 0x9ba5a5u); return;
}
__attribute__((noinline)) void fn_009ba5a5(X86 *RECOMP_CTX c) {
    wr32(0xae24b0u, (uint32_t)(c->r[0]));  /* 009ba5a5 MOV dword ptr [0xae24b0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ba5aa RET */
}
__attribute__((noinline)) void fn_009ba5b0(X86 *RECOMP_CTX c) {
    {   /* 009ba5b0 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ba5b5u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9ba5b0u; recomp_jump(c, 0x9ba5b5u); return;
}
__attribute__((noinline)) void fn_009ba5b5(X86 *RECOMP_CTX c) {
    wr32(0xae2494u, (uint32_t)(c->r[0]));  /* 009ba5b5 MOV dword ptr [0xae2494],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ba5ba RET */
}
__attribute__((noinline)) void fn_009ba5c0(X86 *RECOMP_CTX c) {
    {   /* 009ba5c0 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ba5c5u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9ba5c0u; recomp_jump(c, 0x9ba5c5u); return;
}
__attribute__((noinline)) void fn_009ba5c5(X86 *RECOMP_CTX c) {
    wr32(0xae24acu, (uint32_t)(c->r[0]));  /* 009ba5c5 MOV dword ptr [0xae24ac],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ba5ca RET */
}
__attribute__((noinline)) void fn_009ba5d0(X86 *RECOMP_CTX c) {
    {   /* 009ba5d0 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ba5d5u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9ba5d0u; recomp_jump(c, 0x9ba5d5u); return;
}
__attribute__((noinline)) void fn_009ba5d5(X86 *RECOMP_CTX c) {
    wr32(0xae24d4u, (uint32_t)(c->r[0]));  /* 009ba5d5 MOV dword ptr [0xae24d4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ba5da RET */
}
__attribute__((noinline)) void fn_009ba5e0(X86 *RECOMP_CTX c) {
    {   /* 009ba5e0 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ba5e5u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9ba5e0u; recomp_jump(c, 0x9ba5e5u); return;
}
__attribute__((noinline)) void fn_009ba5e5(X86 *RECOMP_CTX c) {
    wr32(0xae24b8u, (uint32_t)(c->r[0]));  /* 009ba5e5 MOV dword ptr [0xae24b8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ba5ea RET */
}
__attribute__((noinline)) void fn_009ba5f0(X86 *RECOMP_CTX c) {
    {   /* 009ba5f0 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ba5f5u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9ba5f0u; recomp_jump(c, 0x9ba5f5u); return;
}
__attribute__((noinline)) void fn_009ba5f5(X86 *RECOMP_CTX c) {
    wr32(0xae2490u, (uint32_t)(c->r[0]));  /* 009ba5f5 MOV dword ptr [0xae2490],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ba5fa RET */
}
__attribute__((noinline)) void fn_009ba600(X86 *RECOMP_CTX c) {
    {   /* 009ba600 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ba605u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9ba600u; recomp_jump(c, 0x9ba605u); return;
}
__attribute__((noinline)) void fn_009ba605(X86 *RECOMP_CTX c) {
    wr32(0xae24e0u, (uint32_t)(c->r[0]));  /* 009ba605 MOV dword ptr [0xae24e0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ba60a RET */
}
__attribute__((noinline)) void fn_009ba610(X86 *RECOMP_CTX c) {
    {   /* 009ba610 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ba615u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9ba610u; recomp_jump(c, 0x9ba615u); return;
}
__attribute__((noinline)) void fn_009ba615(X86 *RECOMP_CTX c) {
    wr32(0xae249cu, (uint32_t)(c->r[0]));  /* 009ba615 MOV dword ptr [0xae249c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ba61a RET */
}
__attribute__((noinline)) void fn_009ba620(X86 *RECOMP_CTX c) {
    {   /* 009ba620 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ba625u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9ba620u; recomp_jump(c, 0x9ba625u); return;
}
__attribute__((noinline)) void fn_009ba625(X86 *RECOMP_CTX c) {
    wr32(0xae24a4u, (uint32_t)(c->r[0]));  /* 009ba625 MOV dword ptr [0xae24a4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ba62a RET */
}
__attribute__((noinline)) void fn_009ba630(X86 *RECOMP_CTX c) {
    {   /* 009ba630 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ba635u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9ba630u; recomp_jump(c, 0x9ba635u); return;
}
__attribute__((noinline)) void fn_009ba635(X86 *RECOMP_CTX c) {
    wr32(0xae24e4u, (uint32_t)(c->r[0]));  /* 009ba635 MOV dword ptr [0xae24e4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ba63a RET */
}
__attribute__((noinline)) void fn_009ba640(X86 *RECOMP_CTX c) {
    {   /* 009ba640 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ba645u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9ba640u; recomp_jump(c, 0x9ba645u); return;
}
__attribute__((noinline)) void fn_009ba645(X86 *RECOMP_CTX c) {
    wr32(0xae24ccu, (uint32_t)(c->r[0]));  /* 009ba645 MOV dword ptr [0xae24cc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ba64a RET */
}
__attribute__((noinline)) void fn_009ba650(X86 *RECOMP_CTX c) {
    {   /* 009ba650 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ba655u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9ba650u; recomp_jump(c, 0x9ba655u); return;
}
__attribute__((noinline)) void fn_009ba655(X86 *RECOMP_CTX c) {
    wr32(0xae24a0u, (uint32_t)(c->r[0]));  /* 009ba655 MOV dword ptr [0xae24a0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ba65a RET */
}
__attribute__((noinline)) void fn_009ba660(X86 *RECOMP_CTX c) {
    {   /* 009ba660 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ba665u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9ba660u; recomp_jump(c, 0x9ba665u); return;
}
__attribute__((noinline)) void fn_009ba665(X86 *RECOMP_CTX c) {
    wr32(0xae24dcu, (uint32_t)(c->r[0]));  /* 009ba665 MOV dword ptr [0xae24dc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ba66a RET */
}
__attribute__((noinline)) void fn_009ba670(X86 *RECOMP_CTX c) {
    {   /* 009ba670 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ba675u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9ba670u; recomp_jump(c, 0x9ba675u); return;
}
__attribute__((noinline)) void fn_009ba675(X86 *RECOMP_CTX c) {
    wr32(0xae2498u, (uint32_t)(c->r[0]));  /* 009ba675 MOV dword ptr [0xae2498],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ba67a RET */
}
__attribute__((noinline)) void fn_009ba680(X86 *RECOMP_CTX c) {
    {   /* 009ba680 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ba685u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9ba680u; recomp_jump(c, 0x9ba685u); return;
}
__attribute__((noinline)) void fn_009ba685(X86 *RECOMP_CTX c) {
    wr32(0xae24b4u, (uint32_t)(c->r[0]));  /* 009ba685 MOV dword ptr [0xae24b4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ba68a RET */
}
__attribute__((noinline)) void fn_009ba690(X86 *RECOMP_CTX c) {
    {   /* 009ba690 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ba695u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9ba690u; recomp_jump(c, 0x9ba695u); return;
}
__attribute__((noinline)) void fn_009ba695(X86 *RECOMP_CTX c) {
    wr32(0xae24c4u, (uint32_t)(c->r[0]));  /* 009ba695 MOV dword ptr [0xae24c4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ba69a RET */
}
__attribute__((noinline)) void fn_009ba6a0(X86 *RECOMP_CTX c) {
    {   /* 009ba6a0 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ba6a5u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9ba6a0u; recomp_jump(c, 0x9ba6a5u); return;
}
__attribute__((noinline)) void fn_009ba6a5(X86 *RECOMP_CTX c) {
    wr32(0xae24c0u, (uint32_t)(c->r[0]));  /* 009ba6a5 MOV dword ptr [0xae24c0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ba6aa RET */
}
__attribute__((noinline)) void fn_009ba6b0(X86 *RECOMP_CTX c) {
    {   /* 009ba6b0 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ba6b5u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9ba6b0u; recomp_jump(c, 0x9ba6b5u); return;
}
__attribute__((noinline)) void fn_009ba6b5(X86 *RECOMP_CTX c) {
    wr32(0xae24c8u, (uint32_t)(c->r[0]));  /* 009ba6b5 MOV dword ptr [0xae24c8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ba6ba RET */
}
__attribute__((noinline)) void fn_009ba6c0(X86 *RECOMP_CTX c) {
    {   /* 009ba6c0 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ba6c5u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9ba6c0u; recomp_jump(c, 0x9ba6c5u); return;
}
__attribute__((noinline)) void fn_009ba6c5(X86 *RECOMP_CTX c) {
    wr32(0xae24bcu, (uint32_t)(c->r[0]));  /* 009ba6c5 MOV dword ptr [0xae24bc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ba6ca RET */
}
__attribute__((noinline)) void fn_009ba6d0(X86 *RECOMP_CTX c) {
    {   /* 009ba6d0 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ba6d5u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9ba6d0u; recomp_jump(c, 0x9ba6d5u); return;
}
__attribute__((noinline)) void fn_009ba6d5(X86 *RECOMP_CTX c) {
    wr32(0xae24a8u, (uint32_t)(c->r[0]));  /* 009ba6d5 MOV dword ptr [0xae24a8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ba6da RET */
}
__attribute__((noinline)) void fn_009ba6e0(X86 *RECOMP_CTX c) {
    {   /* 009ba6e0 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ba6e5u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9ba6e0u; recomp_jump(c, 0x9ba6e5u); return;
}
__attribute__((noinline)) void fn_009ba6e5(X86 *RECOMP_CTX c) {
    wr32(0xae24d0u, (uint32_t)(c->r[0]));  /* 009ba6e5 MOV dword ptr [0xae24d0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ba6ea RET */
}
__attribute__((noinline)) void fn_009ba6f0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae24d8u;  /* 009ba6f0 MOV ECX,0xae24d8 */
    c->eip = 0x9ba6f5u; recomp_jump(c, 0x6f0c20u); return;  /* 009ba6f5 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009ba700(X86 *RECOMP_CTX c) {
    {   /* 009ba700 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ba705u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9ba700u; recomp_jump(c, 0x9ba705u); return;
}
__attribute__((noinline)) void fn_009ba705(X86 *RECOMP_CTX c) {
    wr32(0xae2508u, (uint32_t)(c->r[0]));  /* 009ba705 MOV dword ptr [0xae2508],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ba70a RET */
}
__attribute__((noinline)) void fn_009ba710(X86 *RECOMP_CTX c) {
    {   /* 009ba710 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ba715u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9ba710u; recomp_jump(c, 0x9ba715u); return;
}
__attribute__((noinline)) void fn_009ba715(X86 *RECOMP_CTX c) {
    wr32(0xae24ecu, (uint32_t)(c->r[0]));  /* 009ba715 MOV dword ptr [0xae24ec],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ba71a RET */
}
__attribute__((noinline)) void fn_009ba720(X86 *RECOMP_CTX c) {
    {   /* 009ba720 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ba725u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9ba720u; recomp_jump(c, 0x9ba725u); return;
}
__attribute__((noinline)) void fn_009ba725(X86 *RECOMP_CTX c) {
    wr32(0xae2504u, (uint32_t)(c->r[0]));  /* 009ba725 MOV dword ptr [0xae2504],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ba72a RET */
}
__attribute__((noinline)) void fn_009ba730(X86 *RECOMP_CTX c) {
    {   /* 009ba730 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ba735u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9ba730u; recomp_jump(c, 0x9ba735u); return;
}
__attribute__((noinline)) void fn_009ba735(X86 *RECOMP_CTX c) {
    wr32(0xae252cu, (uint32_t)(c->r[0]));  /* 009ba735 MOV dword ptr [0xae252c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ba73a RET */
}
__attribute__((noinline)) void fn_009ba740(X86 *RECOMP_CTX c) {
    {   /* 009ba740 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ba745u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9ba740u; recomp_jump(c, 0x9ba745u); return;
}
__attribute__((noinline)) void fn_009ba745(X86 *RECOMP_CTX c) {
    wr32(0xae2510u, (uint32_t)(c->r[0]));  /* 009ba745 MOV dword ptr [0xae2510],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ba74a RET */
}
__attribute__((noinline)) void fn_009ba750(X86 *RECOMP_CTX c) {
    {   /* 009ba750 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ba755u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9ba750u; recomp_jump(c, 0x9ba755u); return;
}
__attribute__((noinline)) void fn_009ba755(X86 *RECOMP_CTX c) {
    wr32(0xae24e8u, (uint32_t)(c->r[0]));  /* 009ba755 MOV dword ptr [0xae24e8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ba75a RET */
}
__attribute__((noinline)) void fn_009ba760(X86 *RECOMP_CTX c) {
    {   /* 009ba760 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ba765u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9ba760u; recomp_jump(c, 0x9ba765u); return;
}
__attribute__((noinline)) void fn_009ba765(X86 *RECOMP_CTX c) {
    wr32(0xae2538u, (uint32_t)(c->r[0]));  /* 009ba765 MOV dword ptr [0xae2538],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ba76a RET */
}
__attribute__((noinline)) void fn_009ba770(X86 *RECOMP_CTX c) {
    {   /* 009ba770 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ba775u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9ba770u; recomp_jump(c, 0x9ba775u); return;
}
__attribute__((noinline)) void fn_009ba775(X86 *RECOMP_CTX c) {
    wr32(0xae24f4u, (uint32_t)(c->r[0]));  /* 009ba775 MOV dword ptr [0xae24f4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ba77a RET */
}
__attribute__((noinline)) void fn_009ba780(X86 *RECOMP_CTX c) {
    {   /* 009ba780 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ba785u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9ba780u; recomp_jump(c, 0x9ba785u); return;
}
__attribute__((noinline)) void fn_009ba785(X86 *RECOMP_CTX c) {
    wr32(0xae24fcu, (uint32_t)(c->r[0]));  /* 009ba785 MOV dword ptr [0xae24fc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ba78a RET */
}
__attribute__((noinline)) void fn_009ba790(X86 *RECOMP_CTX c) {
    {   /* 009ba790 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ba795u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9ba790u; recomp_jump(c, 0x9ba795u); return;
}
__attribute__((noinline)) void fn_009ba795(X86 *RECOMP_CTX c) {
    wr32(0xae253cu, (uint32_t)(c->r[0]));  /* 009ba795 MOV dword ptr [0xae253c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ba79a RET */
}
__attribute__((noinline)) void fn_009ba7a0(X86 *RECOMP_CTX c) {
    {   /* 009ba7a0 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ba7a5u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9ba7a0u; recomp_jump(c, 0x9ba7a5u); return;
}
__attribute__((noinline)) void fn_009ba7a5(X86 *RECOMP_CTX c) {
    wr32(0xae2524u, (uint32_t)(c->r[0]));  /* 009ba7a5 MOV dword ptr [0xae2524],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ba7aa RET */
}
__attribute__((noinline)) void fn_009ba7b0(X86 *RECOMP_CTX c) {
    {   /* 009ba7b0 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ba7b5u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9ba7b0u; recomp_jump(c, 0x9ba7b5u); return;
}
__attribute__((noinline)) void fn_009ba7b5(X86 *RECOMP_CTX c) {
    wr32(0xae24f8u, (uint32_t)(c->r[0]));  /* 009ba7b5 MOV dword ptr [0xae24f8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ba7ba RET */
}
__attribute__((noinline)) void fn_009ba7c0(X86 *RECOMP_CTX c) {
    {   /* 009ba7c0 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ba7c5u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9ba7c0u; recomp_jump(c, 0x9ba7c5u); return;
}
__attribute__((noinline)) void fn_009ba7c5(X86 *RECOMP_CTX c) {
    wr32(0xae2534u, (uint32_t)(c->r[0]));  /* 009ba7c5 MOV dword ptr [0xae2534],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ba7ca RET */
}
__attribute__((noinline)) void fn_009ba7d0(X86 *RECOMP_CTX c) {
    {   /* 009ba7d0 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ba7d5u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9ba7d0u; recomp_jump(c, 0x9ba7d5u); return;
}
__attribute__((noinline)) void fn_009ba7d5(X86 *RECOMP_CTX c) {
    wr32(0xae24f0u, (uint32_t)(c->r[0]));  /* 009ba7d5 MOV dword ptr [0xae24f0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ba7da RET */
}
__attribute__((noinline)) void fn_009ba7e0(X86 *RECOMP_CTX c) {
    {   /* 009ba7e0 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ba7e5u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9ba7e0u; recomp_jump(c, 0x9ba7e5u); return;
}
__attribute__((noinline)) void fn_009ba7e5(X86 *RECOMP_CTX c) {
    wr32(0xae250cu, (uint32_t)(c->r[0]));  /* 009ba7e5 MOV dword ptr [0xae250c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ba7ea RET */
}
__attribute__((noinline)) void fn_009ba7f0(X86 *RECOMP_CTX c) {
    {   /* 009ba7f0 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ba7f5u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9ba7f0u; recomp_jump(c, 0x9ba7f5u); return;
}
__attribute__((noinline)) void fn_009ba7f5(X86 *RECOMP_CTX c) {
    wr32(0xae251cu, (uint32_t)(c->r[0]));  /* 009ba7f5 MOV dword ptr [0xae251c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ba7fa RET */
}
__attribute__((noinline)) void fn_009ba800(X86 *RECOMP_CTX c) {
    {   /* 009ba800 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ba805u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9ba800u; recomp_jump(c, 0x9ba805u); return;
}
__attribute__((noinline)) void fn_009ba805(X86 *RECOMP_CTX c) {
    wr32(0xae2518u, (uint32_t)(c->r[0]));  /* 009ba805 MOV dword ptr [0xae2518],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ba80a RET */
}
__attribute__((noinline)) void fn_009ba810(X86 *RECOMP_CTX c) {
    {   /* 009ba810 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ba815u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9ba810u; recomp_jump(c, 0x9ba815u); return;
}
__attribute__((noinline)) void fn_009ba815(X86 *RECOMP_CTX c) {
    wr32(0xae2520u, (uint32_t)(c->r[0]));  /* 009ba815 MOV dword ptr [0xae2520],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ba81a RET */
}
__attribute__((noinline)) void fn_009ba820(X86 *RECOMP_CTX c) {
    {   /* 009ba820 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ba825u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9ba820u; recomp_jump(c, 0x9ba825u); return;
}
__attribute__((noinline)) void fn_009ba825(X86 *RECOMP_CTX c) {
    wr32(0xae2514u, (uint32_t)(c->r[0]));  /* 009ba825 MOV dword ptr [0xae2514],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ba82a RET */
}
__attribute__((noinline)) void fn_009ba830(X86 *RECOMP_CTX c) {
    {   /* 009ba830 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ba835u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9ba830u; recomp_jump(c, 0x9ba835u); return;
}
__attribute__((noinline)) void fn_009ba835(X86 *RECOMP_CTX c) {
    wr32(0xae2500u, (uint32_t)(c->r[0]));  /* 009ba835 MOV dword ptr [0xae2500],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ba83a RET */
}
__attribute__((noinline)) void fn_009ba840(X86 *RECOMP_CTX c) {
    {   /* 009ba840 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ba845u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9ba840u; recomp_jump(c, 0x9ba845u); return;
}
__attribute__((noinline)) void fn_009ba845(X86 *RECOMP_CTX c) {
    wr32(0xae2528u, (uint32_t)(c->r[0]));  /* 009ba845 MOV dword ptr [0xae2528],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ba84a RET */
}
__attribute__((noinline)) void fn_009ba850(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae2530u;  /* 009ba850 MOV ECX,0xae2530 */
    c->eip = 0x9ba855u; recomp_jump(c, 0x6f0c20u); return;  /* 009ba855 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009ba860(X86 *RECOMP_CTX c) {
    {   /* 009ba860 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ba865u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9ba860u; recomp_jump(c, 0x9ba865u); return;
}
__attribute__((noinline)) void fn_009ba865(X86 *RECOMP_CTX c) {
    wr32(0xae2564u, (uint32_t)(c->r[0]));  /* 009ba865 MOV dword ptr [0xae2564],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ba86a RET */
}
__attribute__((noinline)) void fn_009ba870(X86 *RECOMP_CTX c) {
    {   /* 009ba870 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ba875u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9ba870u; recomp_jump(c, 0x9ba875u); return;
}
__attribute__((noinline)) void fn_009ba875(X86 *RECOMP_CTX c) {
    wr32(0xae2548u, (uint32_t)(c->r[0]));  /* 009ba875 MOV dword ptr [0xae2548],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ba87a RET */
}
__attribute__((noinline)) void fn_009ba880(X86 *RECOMP_CTX c) {
    {   /* 009ba880 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ba885u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9ba880u; recomp_jump(c, 0x9ba885u); return;
}
__attribute__((noinline)) void fn_009ba885(X86 *RECOMP_CTX c) {
    wr32(0xae2560u, (uint32_t)(c->r[0]));  /* 009ba885 MOV dword ptr [0xae2560],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ba88a RET */
}
__attribute__((noinline)) void fn_009ba890(X86 *RECOMP_CTX c) {
    {   /* 009ba890 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ba895u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9ba890u; recomp_jump(c, 0x9ba895u); return;
}
__attribute__((noinline)) void fn_009ba895(X86 *RECOMP_CTX c) {
    wr32(0xae2588u, (uint32_t)(c->r[0]));  /* 009ba895 MOV dword ptr [0xae2588],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ba89a RET */
}
__attribute__((noinline)) void fn_009ba8a0(X86 *RECOMP_CTX c) {
    {   /* 009ba8a0 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ba8a5u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9ba8a0u; recomp_jump(c, 0x9ba8a5u); return;
}
__attribute__((noinline)) void fn_009ba8a5(X86 *RECOMP_CTX c) {
    wr32(0xae256cu, (uint32_t)(c->r[0]));  /* 009ba8a5 MOV dword ptr [0xae256c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ba8aa RET */
}
__attribute__((noinline)) void fn_009ba8b0(X86 *RECOMP_CTX c) {
    {   /* 009ba8b0 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ba8b5u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9ba8b0u; recomp_jump(c, 0x9ba8b5u); return;
}
__attribute__((noinline)) void fn_009ba8b5(X86 *RECOMP_CTX c) {
    wr32(0xae2544u, (uint32_t)(c->r[0]));  /* 009ba8b5 MOV dword ptr [0xae2544],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ba8ba RET */
}
__attribute__((noinline)) void fn_009ba8c0(X86 *RECOMP_CTX c) {
    {   /* 009ba8c0 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ba8c5u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9ba8c0u; recomp_jump(c, 0x9ba8c5u); return;
}
__attribute__((noinline)) void fn_009ba8c5(X86 *RECOMP_CTX c) {
    wr32(0xae2594u, (uint32_t)(c->r[0]));  /* 009ba8c5 MOV dword ptr [0xae2594],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ba8ca RET */
}
__attribute__((noinline)) void fn_009ba8d0(X86 *RECOMP_CTX c) {
    {   /* 009ba8d0 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ba8d5u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9ba8d0u; recomp_jump(c, 0x9ba8d5u); return;
}
__attribute__((noinline)) void fn_009ba8d5(X86 *RECOMP_CTX c) {
    wr32(0xae2550u, (uint32_t)(c->r[0]));  /* 009ba8d5 MOV dword ptr [0xae2550],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ba8da RET */
}
__attribute__((noinline)) void fn_009ba8e0(X86 *RECOMP_CTX c) {
    {   /* 009ba8e0 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ba8e5u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9ba8e0u; recomp_jump(c, 0x9ba8e5u); return;
}
__attribute__((noinline)) void fn_009ba8e5(X86 *RECOMP_CTX c) {
    wr32(0xae2558u, (uint32_t)(c->r[0]));  /* 009ba8e5 MOV dword ptr [0xae2558],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ba8ea RET */
}
__attribute__((noinline)) void fn_009ba8f0(X86 *RECOMP_CTX c) {
    {   /* 009ba8f0 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ba8f5u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9ba8f0u; recomp_jump(c, 0x9ba8f5u); return;
}
__attribute__((noinline)) void fn_009ba8f5(X86 *RECOMP_CTX c) {
    wr32(0xae2598u, (uint32_t)(c->r[0]));  /* 009ba8f5 MOV dword ptr [0xae2598],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ba8fa RET */
}
__attribute__((noinline)) void fn_009ba900(X86 *RECOMP_CTX c) {
    {   /* 009ba900 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ba905u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9ba900u; recomp_jump(c, 0x9ba905u); return;
}
__attribute__((noinline)) void fn_009ba905(X86 *RECOMP_CTX c) {
    wr32(0xae2580u, (uint32_t)(c->r[0]));  /* 009ba905 MOV dword ptr [0xae2580],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ba90a RET */
}
__attribute__((noinline)) void fn_009ba910(X86 *RECOMP_CTX c) {
    {   /* 009ba910 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ba915u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9ba910u; recomp_jump(c, 0x9ba915u); return;
}
__attribute__((noinline)) void fn_009ba915(X86 *RECOMP_CTX c) {
    wr32(0xae2554u, (uint32_t)(c->r[0]));  /* 009ba915 MOV dword ptr [0xae2554],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ba91a RET */
}
__attribute__((noinline)) void fn_009ba920(X86 *RECOMP_CTX c) {
    {   /* 009ba920 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ba925u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9ba920u; recomp_jump(c, 0x9ba925u); return;
}
__attribute__((noinline)) void fn_009ba925(X86 *RECOMP_CTX c) {
    wr32(0xae2590u, (uint32_t)(c->r[0]));  /* 009ba925 MOV dword ptr [0xae2590],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ba92a RET */
}
__attribute__((noinline)) void fn_009ba930(X86 *RECOMP_CTX c) {
    {   /* 009ba930 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ba935u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9ba930u; recomp_jump(c, 0x9ba935u); return;
}
__attribute__((noinline)) void fn_009ba935(X86 *RECOMP_CTX c) {
    wr32(0xae254cu, (uint32_t)(c->r[0]));  /* 009ba935 MOV dword ptr [0xae254c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ba93a RET */
}
__attribute__((noinline)) void fn_009ba940(X86 *RECOMP_CTX c) {
    {   /* 009ba940 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ba945u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9ba940u; recomp_jump(c, 0x9ba945u); return;
}
__attribute__((noinline)) void fn_009ba945(X86 *RECOMP_CTX c) {
    wr32(0xae2568u, (uint32_t)(c->r[0]));  /* 009ba945 MOV dword ptr [0xae2568],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ba94a RET */
}
__attribute__((noinline)) void fn_009ba950(X86 *RECOMP_CTX c) {
    {   /* 009ba950 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ba955u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9ba950u; recomp_jump(c, 0x9ba955u); return;
}
__attribute__((noinline)) void fn_009ba955(X86 *RECOMP_CTX c) {
    wr32(0xae2578u, (uint32_t)(c->r[0]));  /* 009ba955 MOV dword ptr [0xae2578],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ba95a RET */
}
__attribute__((noinline)) void fn_009ba960(X86 *RECOMP_CTX c) {
    {   /* 009ba960 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ba965u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9ba960u; recomp_jump(c, 0x9ba965u); return;
}
__attribute__((noinline)) void fn_009ba965(X86 *RECOMP_CTX c) {
    wr32(0xae2574u, (uint32_t)(c->r[0]));  /* 009ba965 MOV dword ptr [0xae2574],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ba96a RET */
}
__attribute__((noinline)) void fn_009ba970(X86 *RECOMP_CTX c) {
    {   /* 009ba970 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ba975u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9ba970u; recomp_jump(c, 0x9ba975u); return;
}
__attribute__((noinline)) void fn_009ba975(X86 *RECOMP_CTX c) {
    wr32(0xae257cu, (uint32_t)(c->r[0]));  /* 009ba975 MOV dword ptr [0xae257c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ba97a RET */
}
__attribute__((noinline)) void fn_009ba980(X86 *RECOMP_CTX c) {
    {   /* 009ba980 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ba985u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9ba980u; recomp_jump(c, 0x9ba985u); return;
}
__attribute__((noinline)) void fn_009ba985(X86 *RECOMP_CTX c) {
    wr32(0xae2570u, (uint32_t)(c->r[0]));  /* 009ba985 MOV dword ptr [0xae2570],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ba98a RET */
}
__attribute__((noinline)) void fn_009ba990(X86 *RECOMP_CTX c) {
    {   /* 009ba990 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ba995u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9ba990u; recomp_jump(c, 0x9ba995u); return;
}
__attribute__((noinline)) void fn_009ba995(X86 *RECOMP_CTX c) {
    wr32(0xae255cu, (uint32_t)(c->r[0]));  /* 009ba995 MOV dword ptr [0xae255c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ba99a RET */
}
__attribute__((noinline)) void fn_009ba9a0(X86 *RECOMP_CTX c) {
    {   /* 009ba9a0 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ba9a5u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9ba9a0u; recomp_jump(c, 0x9ba9a5u); return;
}
__attribute__((noinline)) void fn_009ba9a5(X86 *RECOMP_CTX c) {
    wr32(0xae2584u, (uint32_t)(c->r[0]));  /* 009ba9a5 MOV dword ptr [0xae2584],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ba9aa RET */
}
__attribute__((noinline)) void fn_009ba9b0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae258cu;  /* 009ba9b0 MOV ECX,0xae258c */
    c->eip = 0x9ba9b5u; recomp_jump(c, 0x6f0c20u); return;  /* 009ba9b5 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009ba9c0(X86 *RECOMP_CTX c) {
    {   /* 009ba9c0 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ba9c5u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9ba9c0u; recomp_jump(c, 0x9ba9c5u); return;
}
__attribute__((noinline)) void fn_009ba9c5(X86 *RECOMP_CTX c) {
    wr32(0xae25bcu, (uint32_t)(c->r[0]));  /* 009ba9c5 MOV dword ptr [0xae25bc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ba9ca RET */
}
__attribute__((noinline)) void fn_009ba9d0(X86 *RECOMP_CTX c) {
    {   /* 009ba9d0 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ba9d5u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9ba9d0u; recomp_jump(c, 0x9ba9d5u); return;
}
__attribute__((noinline)) void fn_009ba9d5(X86 *RECOMP_CTX c) {
    wr32(0xae25a0u, (uint32_t)(c->r[0]));  /* 009ba9d5 MOV dword ptr [0xae25a0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ba9da RET */
}
__attribute__((noinline)) void fn_009ba9e0(X86 *RECOMP_CTX c) {
    {   /* 009ba9e0 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ba9e5u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9ba9e0u; recomp_jump(c, 0x9ba9e5u); return;
}
__attribute__((noinline)) void fn_009ba9e5(X86 *RECOMP_CTX c) {
    wr32(0xae25b8u, (uint32_t)(c->r[0]));  /* 009ba9e5 MOV dword ptr [0xae25b8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ba9ea RET */
}
__attribute__((noinline)) void fn_009ba9f0(X86 *RECOMP_CTX c) {
    {   /* 009ba9f0 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ba9f5u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9ba9f0u; recomp_jump(c, 0x9ba9f5u); return;
}
__attribute__((noinline)) void fn_009ba9f5(X86 *RECOMP_CTX c) {
    wr32(0xae25e0u, (uint32_t)(c->r[0]));  /* 009ba9f5 MOV dword ptr [0xae25e0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ba9fa RET */
}
__attribute__((noinline)) void fn_009baa00(X86 *RECOMP_CTX c) {
    {   /* 009baa00 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9baa05u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9baa00u; recomp_jump(c, 0x9baa05u); return;
}
__attribute__((noinline)) void fn_009baa05(X86 *RECOMP_CTX c) {
    wr32(0xae25c4u, (uint32_t)(c->r[0]));  /* 009baa05 MOV dword ptr [0xae25c4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009baa0a RET */
}
__attribute__((noinline)) void fn_009baa10(X86 *RECOMP_CTX c) {
    {   /* 009baa10 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9baa15u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9baa10u; recomp_jump(c, 0x9baa15u); return;
}
__attribute__((noinline)) void fn_009baa15(X86 *RECOMP_CTX c) {
    wr32(0xae259cu, (uint32_t)(c->r[0]));  /* 009baa15 MOV dword ptr [0xae259c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009baa1a RET */
}
__attribute__((noinline)) void fn_009baa20(X86 *RECOMP_CTX c) {
    {   /* 009baa20 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9baa25u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9baa20u; recomp_jump(c, 0x9baa25u); return;
}
__attribute__((noinline)) void fn_009baa25(X86 *RECOMP_CTX c) {
    wr32(0xae25ecu, (uint32_t)(c->r[0]));  /* 009baa25 MOV dword ptr [0xae25ec],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009baa2a RET */
}
__attribute__((noinline)) void fn_009baa30(X86 *RECOMP_CTX c) {
    {   /* 009baa30 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9baa35u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9baa30u; recomp_jump(c, 0x9baa35u); return;
}
__attribute__((noinline)) void fn_009baa35(X86 *RECOMP_CTX c) {
    wr32(0xae25a8u, (uint32_t)(c->r[0]));  /* 009baa35 MOV dword ptr [0xae25a8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009baa3a RET */
}
__attribute__((noinline)) void fn_009baa40(X86 *RECOMP_CTX c) {
    {   /* 009baa40 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9baa45u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9baa40u; recomp_jump(c, 0x9baa45u); return;
}
__attribute__((noinline)) void fn_009baa45(X86 *RECOMP_CTX c) {
    wr32(0xae25b0u, (uint32_t)(c->r[0]));  /* 009baa45 MOV dword ptr [0xae25b0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009baa4a RET */
}
__attribute__((noinline)) void fn_009baa50(X86 *RECOMP_CTX c) {
    {   /* 009baa50 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9baa55u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9baa50u; recomp_jump(c, 0x9baa55u); return;
}
__attribute__((noinline)) void fn_009baa55(X86 *RECOMP_CTX c) {
    wr32(0xae25f0u, (uint32_t)(c->r[0]));  /* 009baa55 MOV dword ptr [0xae25f0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009baa5a RET */
}
__attribute__((noinline)) void fn_009baa60(X86 *RECOMP_CTX c) {
    {   /* 009baa60 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9baa65u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9baa60u; recomp_jump(c, 0x9baa65u); return;
}
__attribute__((noinline)) void fn_009baa65(X86 *RECOMP_CTX c) {
    wr32(0xae25d8u, (uint32_t)(c->r[0]));  /* 009baa65 MOV dword ptr [0xae25d8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009baa6a RET */
}
__attribute__((noinline)) void fn_009baa70(X86 *RECOMP_CTX c) {
    {   /* 009baa70 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9baa75u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9baa70u; recomp_jump(c, 0x9baa75u); return;
}
__attribute__((noinline)) void fn_009baa75(X86 *RECOMP_CTX c) {
    wr32(0xae25acu, (uint32_t)(c->r[0]));  /* 009baa75 MOV dword ptr [0xae25ac],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009baa7a RET */
}
__attribute__((noinline)) void fn_009baa80(X86 *RECOMP_CTX c) {
    {   /* 009baa80 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9baa85u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9baa80u; recomp_jump(c, 0x9baa85u); return;
}
__attribute__((noinline)) void fn_009baa85(X86 *RECOMP_CTX c) {
    wr32(0xae25e8u, (uint32_t)(c->r[0]));  /* 009baa85 MOV dword ptr [0xae25e8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009baa8a RET */
}
__attribute__((noinline)) void fn_009baa90(X86 *RECOMP_CTX c) {
    {   /* 009baa90 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9baa95u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9baa90u; recomp_jump(c, 0x9baa95u); return;
}
__attribute__((noinline)) void fn_009baa95(X86 *RECOMP_CTX c) {
    wr32(0xae25a4u, (uint32_t)(c->r[0]));  /* 009baa95 MOV dword ptr [0xae25a4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009baa9a RET */
}
__attribute__((noinline)) void fn_009baaa0(X86 *RECOMP_CTX c) {
    {   /* 009baaa0 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9baaa5u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9baaa0u; recomp_jump(c, 0x9baaa5u); return;
}
__attribute__((noinline)) void fn_009baaa5(X86 *RECOMP_CTX c) {
    wr32(0xae25c0u, (uint32_t)(c->r[0]));  /* 009baaa5 MOV dword ptr [0xae25c0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009baaaa RET */
}
__attribute__((noinline)) void fn_009baab0(X86 *RECOMP_CTX c) {
    {   /* 009baab0 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9baab5u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9baab0u; recomp_jump(c, 0x9baab5u); return;
}
__attribute__((noinline)) void fn_009baab5(X86 *RECOMP_CTX c) {
    wr32(0xae25d0u, (uint32_t)(c->r[0]));  /* 009baab5 MOV dword ptr [0xae25d0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009baaba RET */
}
__attribute__((noinline)) void fn_009baac0(X86 *RECOMP_CTX c) {
    {   /* 009baac0 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9baac5u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9baac0u; recomp_jump(c, 0x9baac5u); return;
}
__attribute__((noinline)) void fn_009baac5(X86 *RECOMP_CTX c) {
    wr32(0xae25ccu, (uint32_t)(c->r[0]));  /* 009baac5 MOV dword ptr [0xae25cc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009baaca RET */
}
__attribute__((noinline)) void fn_009baad0(X86 *RECOMP_CTX c) {
    {   /* 009baad0 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9baad5u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9baad0u; recomp_jump(c, 0x9baad5u); return;
}
__attribute__((noinline)) void fn_009baad5(X86 *RECOMP_CTX c) {
    wr32(0xae25d4u, (uint32_t)(c->r[0]));  /* 009baad5 MOV dword ptr [0xae25d4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009baada RET */
}
__attribute__((noinline)) void fn_009baae0(X86 *RECOMP_CTX c) {
    {   /* 009baae0 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9baae5u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9baae0u; recomp_jump(c, 0x9baae5u); return;
}
__attribute__((noinline)) void fn_009baae5(X86 *RECOMP_CTX c) {
    wr32(0xae25c8u, (uint32_t)(c->r[0]));  /* 009baae5 MOV dword ptr [0xae25c8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009baaea RET */
}
__attribute__((noinline)) void fn_009baaf0(X86 *RECOMP_CTX c) {
    {   /* 009baaf0 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9baaf5u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9baaf0u; recomp_jump(c, 0x9baaf5u); return;
}
__attribute__((noinline)) void fn_009baaf5(X86 *RECOMP_CTX c) {
    wr32(0xae25b4u, (uint32_t)(c->r[0]));  /* 009baaf5 MOV dword ptr [0xae25b4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009baafa RET */
}
__attribute__((noinline)) void fn_009bab00(X86 *RECOMP_CTX c) {
    {   /* 009bab00 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bab05u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9bab00u; recomp_jump(c, 0x9bab05u); return;
}
__attribute__((noinline)) void fn_009bab05(X86 *RECOMP_CTX c) {
    wr32(0xae25dcu, (uint32_t)(c->r[0]));  /* 009bab05 MOV dword ptr [0xae25dc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bab0a RET */
}
__attribute__((noinline)) void fn_009bab10(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae25e4u;  /* 009bab10 MOV ECX,0xae25e4 */
    c->eip = 0x9bab15u; recomp_jump(c, 0x6f0c20u); return;  /* 009bab15 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009bab20(X86 *RECOMP_CTX c) {
    {   /* 009bab20 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bab25u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9bab20u; recomp_jump(c, 0x9bab25u); return;
}
__attribute__((noinline)) void fn_009bab25(X86 *RECOMP_CTX c) {
    wr32(0xae2614u, (uint32_t)(c->r[0]));  /* 009bab25 MOV dword ptr [0xae2614],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bab2a RET */
}
__attribute__((noinline)) void fn_009bab30(X86 *RECOMP_CTX c) {
    {   /* 009bab30 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bab35u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9bab30u; recomp_jump(c, 0x9bab35u); return;
}
__attribute__((noinline)) void fn_009bab35(X86 *RECOMP_CTX c) {
    wr32(0xae25f8u, (uint32_t)(c->r[0]));  /* 009bab35 MOV dword ptr [0xae25f8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bab3a RET */
}
__attribute__((noinline)) void fn_009bab40(X86 *RECOMP_CTX c) {
    {   /* 009bab40 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bab45u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9bab40u; recomp_jump(c, 0x9bab45u); return;
}
__attribute__((noinline)) void fn_009bab45(X86 *RECOMP_CTX c) {
    wr32(0xae2610u, (uint32_t)(c->r[0]));  /* 009bab45 MOV dword ptr [0xae2610],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bab4a RET */
}
__attribute__((noinline)) void fn_009bab50(X86 *RECOMP_CTX c) {
    {   /* 009bab50 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bab55u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9bab50u; recomp_jump(c, 0x9bab55u); return;
}
__attribute__((noinline)) void fn_009bab55(X86 *RECOMP_CTX c) {
    wr32(0xae2638u, (uint32_t)(c->r[0]));  /* 009bab55 MOV dword ptr [0xae2638],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bab5a RET */
}
__attribute__((noinline)) void fn_009bab60(X86 *RECOMP_CTX c) {
    {   /* 009bab60 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bab65u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9bab60u; recomp_jump(c, 0x9bab65u); return;
}
__attribute__((noinline)) void fn_009bab65(X86 *RECOMP_CTX c) {
    wr32(0xae261cu, (uint32_t)(c->r[0]));  /* 009bab65 MOV dword ptr [0xae261c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bab6a RET */
}
__attribute__((noinline)) void fn_009bab70(X86 *RECOMP_CTX c) {
    {   /* 009bab70 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bab75u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9bab70u; recomp_jump(c, 0x9bab75u); return;
}
__attribute__((noinline)) void fn_009bab75(X86 *RECOMP_CTX c) {
    wr32(0xae25f4u, (uint32_t)(c->r[0]));  /* 009bab75 MOV dword ptr [0xae25f4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bab7a RET */
}
__attribute__((noinline)) void fn_009bab80(X86 *RECOMP_CTX c) {
    {   /* 009bab80 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bab85u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9bab80u; recomp_jump(c, 0x9bab85u); return;
}
__attribute__((noinline)) void fn_009bab85(X86 *RECOMP_CTX c) {
    wr32(0xae2644u, (uint32_t)(c->r[0]));  /* 009bab85 MOV dword ptr [0xae2644],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bab8a RET */
}
__attribute__((noinline)) void fn_009bab90(X86 *RECOMP_CTX c) {
    {   /* 009bab90 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bab95u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9bab90u; recomp_jump(c, 0x9bab95u); return;
}
__attribute__((noinline)) void fn_009bab95(X86 *RECOMP_CTX c) {
    wr32(0xae2600u, (uint32_t)(c->r[0]));  /* 009bab95 MOV dword ptr [0xae2600],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bab9a RET */
}
__attribute__((noinline)) void fn_009baba0(X86 *RECOMP_CTX c) {
    {   /* 009baba0 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9baba5u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9baba0u; recomp_jump(c, 0x9baba5u); return;
}
__attribute__((noinline)) void fn_009baba5(X86 *RECOMP_CTX c) {
    wr32(0xae2608u, (uint32_t)(c->r[0]));  /* 009baba5 MOV dword ptr [0xae2608],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009babaa RET */
}
__attribute__((noinline)) void fn_009babb0(X86 *RECOMP_CTX c) {
    {   /* 009babb0 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9babb5u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9babb0u; recomp_jump(c, 0x9babb5u); return;
}
__attribute__((noinline)) void fn_009babb5(X86 *RECOMP_CTX c) {
    wr32(0xae2648u, (uint32_t)(c->r[0]));  /* 009babb5 MOV dword ptr [0xae2648],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009babba RET */
}
__attribute__((noinline)) void fn_009babc0(X86 *RECOMP_CTX c) {
    {   /* 009babc0 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9babc5u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9babc0u; recomp_jump(c, 0x9babc5u); return;
}
__attribute__((noinline)) void fn_009babc5(X86 *RECOMP_CTX c) {
    wr32(0xae2630u, (uint32_t)(c->r[0]));  /* 009babc5 MOV dword ptr [0xae2630],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009babca RET */
}
__attribute__((noinline)) void fn_009babd0(X86 *RECOMP_CTX c) {
    {   /* 009babd0 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9babd5u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9babd0u; recomp_jump(c, 0x9babd5u); return;
}
__attribute__((noinline)) void fn_009babd5(X86 *RECOMP_CTX c) {
    wr32(0xae2604u, (uint32_t)(c->r[0]));  /* 009babd5 MOV dword ptr [0xae2604],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009babda RET */
}
__attribute__((noinline)) void fn_009babe0(X86 *RECOMP_CTX c) {
    {   /* 009babe0 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9babe5u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9babe0u; recomp_jump(c, 0x9babe5u); return;
}
__attribute__((noinline)) void fn_009babe5(X86 *RECOMP_CTX c) {
    wr32(0xae2640u, (uint32_t)(c->r[0]));  /* 009babe5 MOV dword ptr [0xae2640],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009babea RET */
}
__attribute__((noinline)) void fn_009babf0(X86 *RECOMP_CTX c) {
    {   /* 009babf0 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9babf5u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9babf0u; recomp_jump(c, 0x9babf5u); return;
}
__attribute__((noinline)) void fn_009babf5(X86 *RECOMP_CTX c) {
    wr32(0xae25fcu, (uint32_t)(c->r[0]));  /* 009babf5 MOV dword ptr [0xae25fc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009babfa RET */
}
__attribute__((noinline)) void fn_009bac00(X86 *RECOMP_CTX c) {
    {   /* 009bac00 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bac05u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9bac00u; recomp_jump(c, 0x9bac05u); return;
}
__attribute__((noinline)) void fn_009bac05(X86 *RECOMP_CTX c) {
    wr32(0xae2618u, (uint32_t)(c->r[0]));  /* 009bac05 MOV dword ptr [0xae2618],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bac0a RET */
}
__attribute__((noinline)) void fn_009bac10(X86 *RECOMP_CTX c) {
    {   /* 009bac10 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bac15u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9bac10u; recomp_jump(c, 0x9bac15u); return;
}
__attribute__((noinline)) void fn_009bac15(X86 *RECOMP_CTX c) {
    wr32(0xae2628u, (uint32_t)(c->r[0]));  /* 009bac15 MOV dword ptr [0xae2628],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bac1a RET */
}
__attribute__((noinline)) void fn_009bac20(X86 *RECOMP_CTX c) {
    {   /* 009bac20 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bac25u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9bac20u; recomp_jump(c, 0x9bac25u); return;
}
__attribute__((noinline)) void fn_009bac25(X86 *RECOMP_CTX c) {
    wr32(0xae2624u, (uint32_t)(c->r[0]));  /* 009bac25 MOV dword ptr [0xae2624],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bac2a RET */
}
__attribute__((noinline)) void fn_009bac30(X86 *RECOMP_CTX c) {
    {   /* 009bac30 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bac35u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9bac30u; recomp_jump(c, 0x9bac35u); return;
}
__attribute__((noinline)) void fn_009bac35(X86 *RECOMP_CTX c) {
    wr32(0xae262cu, (uint32_t)(c->r[0]));  /* 009bac35 MOV dword ptr [0xae262c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bac3a RET */
}
__attribute__((noinline)) void fn_009bac40(X86 *RECOMP_CTX c) {
    {   /* 009bac40 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bac45u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9bac40u; recomp_jump(c, 0x9bac45u); return;
}
__attribute__((noinline)) void fn_009bac45(X86 *RECOMP_CTX c) {
    wr32(0xae2620u, (uint32_t)(c->r[0]));  /* 009bac45 MOV dword ptr [0xae2620],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bac4a RET */
}
__attribute__((noinline)) void fn_009bac50(X86 *RECOMP_CTX c) {
    {   /* 009bac50 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bac55u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9bac50u; recomp_jump(c, 0x9bac55u); return;
}
__attribute__((noinline)) void fn_009bac55(X86 *RECOMP_CTX c) {
    wr32(0xae260cu, (uint32_t)(c->r[0]));  /* 009bac55 MOV dword ptr [0xae260c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bac5a RET */
}
__attribute__((noinline)) void fn_009bac60(X86 *RECOMP_CTX c) {
    {   /* 009bac60 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bac65u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9bac60u; recomp_jump(c, 0x9bac65u); return;
}
__attribute__((noinline)) void fn_009bac65(X86 *RECOMP_CTX c) {
    wr32(0xae2634u, (uint32_t)(c->r[0]));  /* 009bac65 MOV dword ptr [0xae2634],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bac6a RET */
}
__attribute__((noinline)) void fn_009bac70(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae263cu;  /* 009bac70 MOV ECX,0xae263c */
    c->eip = 0x9bac75u; recomp_jump(c, 0x6f0c20u); return;  /* 009bac75 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009bac80(X86 *RECOMP_CTX c) {
    {   /* 009bac80 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bac85u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9bac80u; recomp_jump(c, 0x9bac85u); return;
}
__attribute__((noinline)) void fn_009bac85(X86 *RECOMP_CTX c) {
    wr32(0xae266cu, (uint32_t)(c->r[0]));  /* 009bac85 MOV dword ptr [0xae266c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bac8a RET */
}
__attribute__((noinline)) void fn_009bac90(X86 *RECOMP_CTX c) {
    {   /* 009bac90 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bac95u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9bac90u; recomp_jump(c, 0x9bac95u); return;
}
__attribute__((noinline)) void fn_009bac95(X86 *RECOMP_CTX c) {
    wr32(0xae2650u, (uint32_t)(c->r[0]));  /* 009bac95 MOV dword ptr [0xae2650],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bac9a RET */
}
__attribute__((noinline)) void fn_009baca0(X86 *RECOMP_CTX c) {
    {   /* 009baca0 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9baca5u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9baca0u; recomp_jump(c, 0x9baca5u); return;
}
__attribute__((noinline)) void fn_009baca5(X86 *RECOMP_CTX c) {
    wr32(0xae2668u, (uint32_t)(c->r[0]));  /* 009baca5 MOV dword ptr [0xae2668],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bacaa RET */
}
__attribute__((noinline)) void fn_009bacb0(X86 *RECOMP_CTX c) {
    {   /* 009bacb0 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bacb5u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9bacb0u; recomp_jump(c, 0x9bacb5u); return;
}
__attribute__((noinline)) void fn_009bacb5(X86 *RECOMP_CTX c) {
    wr32(0xae2690u, (uint32_t)(c->r[0]));  /* 009bacb5 MOV dword ptr [0xae2690],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bacba RET */
}
__attribute__((noinline)) void fn_009bacc0(X86 *RECOMP_CTX c) {
    {   /* 009bacc0 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bacc5u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9bacc0u; recomp_jump(c, 0x9bacc5u); return;
}
__attribute__((noinline)) void fn_009bacc5(X86 *RECOMP_CTX c) {
    wr32(0xae2674u, (uint32_t)(c->r[0]));  /* 009bacc5 MOV dword ptr [0xae2674],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bacca RET */
}
__attribute__((noinline)) void fn_009bacd0(X86 *RECOMP_CTX c) {
    {   /* 009bacd0 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bacd5u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9bacd0u; recomp_jump(c, 0x9bacd5u); return;
}
__attribute__((noinline)) void fn_009bacd5(X86 *RECOMP_CTX c) {
    wr32(0xae264cu, (uint32_t)(c->r[0]));  /* 009bacd5 MOV dword ptr [0xae264c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bacda RET */
}
__attribute__((noinline)) void fn_009bace0(X86 *RECOMP_CTX c) {
    {   /* 009bace0 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bace5u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9bace0u; recomp_jump(c, 0x9bace5u); return;
}
__attribute__((noinline)) void fn_009bace5(X86 *RECOMP_CTX c) {
    wr32(0xae269cu, (uint32_t)(c->r[0]));  /* 009bace5 MOV dword ptr [0xae269c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bacea RET */
}
__attribute__((noinline)) void fn_009bacf0(X86 *RECOMP_CTX c) {
    {   /* 009bacf0 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bacf5u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9bacf0u; recomp_jump(c, 0x9bacf5u); return;
}
__attribute__((noinline)) void fn_009bacf5(X86 *RECOMP_CTX c) {
    wr32(0xae2658u, (uint32_t)(c->r[0]));  /* 009bacf5 MOV dword ptr [0xae2658],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bacfa RET */
}
__attribute__((noinline)) void fn_009bad00(X86 *RECOMP_CTX c) {
    {   /* 009bad00 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bad05u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9bad00u; recomp_jump(c, 0x9bad05u); return;
}
__attribute__((noinline)) void fn_009bad05(X86 *RECOMP_CTX c) {
    wr32(0xae2660u, (uint32_t)(c->r[0]));  /* 009bad05 MOV dword ptr [0xae2660],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bad0a RET */
}
__attribute__((noinline)) void fn_009bad10(X86 *RECOMP_CTX c) {
    {   /* 009bad10 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bad15u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9bad10u; recomp_jump(c, 0x9bad15u); return;
}
__attribute__((noinline)) void fn_009bad15(X86 *RECOMP_CTX c) {
    wr32(0xae26a0u, (uint32_t)(c->r[0]));  /* 009bad15 MOV dword ptr [0xae26a0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bad1a RET */
}
__attribute__((noinline)) void fn_009bad20(X86 *RECOMP_CTX c) {
    {   /* 009bad20 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bad25u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9bad20u; recomp_jump(c, 0x9bad25u); return;
}
__attribute__((noinline)) void fn_009bad25(X86 *RECOMP_CTX c) {
    wr32(0xae2688u, (uint32_t)(c->r[0]));  /* 009bad25 MOV dword ptr [0xae2688],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bad2a RET */
}
__attribute__((noinline)) void fn_009bad30(X86 *RECOMP_CTX c) {
    {   /* 009bad30 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bad35u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9bad30u; recomp_jump(c, 0x9bad35u); return;
}
__attribute__((noinline)) void fn_009bad35(X86 *RECOMP_CTX c) {
    wr32(0xae265cu, (uint32_t)(c->r[0]));  /* 009bad35 MOV dword ptr [0xae265c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bad3a RET */
}
__attribute__((noinline)) void fn_009bad40(X86 *RECOMP_CTX c) {
    {   /* 009bad40 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bad45u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9bad40u; recomp_jump(c, 0x9bad45u); return;
}
__attribute__((noinline)) void fn_009bad45(X86 *RECOMP_CTX c) {
    wr32(0xae2698u, (uint32_t)(c->r[0]));  /* 009bad45 MOV dword ptr [0xae2698],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bad4a RET */
}
__attribute__((noinline)) void fn_009bad50(X86 *RECOMP_CTX c) {
    {   /* 009bad50 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bad55u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9bad50u; recomp_jump(c, 0x9bad55u); return;
}
__attribute__((noinline)) void fn_009bad55(X86 *RECOMP_CTX c) {
    wr32(0xae2654u, (uint32_t)(c->r[0]));  /* 009bad55 MOV dword ptr [0xae2654],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bad5a RET */
}
__attribute__((noinline)) void fn_009bad60(X86 *RECOMP_CTX c) {
    {   /* 009bad60 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bad65u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9bad60u; recomp_jump(c, 0x9bad65u); return;
}
__attribute__((noinline)) void fn_009bad65(X86 *RECOMP_CTX c) {
    wr32(0xae2670u, (uint32_t)(c->r[0]));  /* 009bad65 MOV dword ptr [0xae2670],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bad6a RET */
}
__attribute__((noinline)) void fn_009bad70(X86 *RECOMP_CTX c) {
    {   /* 009bad70 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bad75u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9bad70u; recomp_jump(c, 0x9bad75u); return;
}
__attribute__((noinline)) void fn_009bad75(X86 *RECOMP_CTX c) {
    wr32(0xae2680u, (uint32_t)(c->r[0]));  /* 009bad75 MOV dword ptr [0xae2680],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bad7a RET */
}
__attribute__((noinline)) void fn_009bad80(X86 *RECOMP_CTX c) {
    {   /* 009bad80 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bad85u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9bad80u; recomp_jump(c, 0x9bad85u); return;
}
__attribute__((noinline)) void fn_009bad85(X86 *RECOMP_CTX c) {
    wr32(0xae267cu, (uint32_t)(c->r[0]));  /* 009bad85 MOV dword ptr [0xae267c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bad8a RET */
}
__attribute__((noinline)) void fn_009bad90(X86 *RECOMP_CTX c) {
    {   /* 009bad90 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bad95u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9bad90u; recomp_jump(c, 0x9bad95u); return;
}
__attribute__((noinline)) void fn_009bad95(X86 *RECOMP_CTX c) {
    wr32(0xae2684u, (uint32_t)(c->r[0]));  /* 009bad95 MOV dword ptr [0xae2684],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bad9a RET */
}
__attribute__((noinline)) void fn_009bada0(X86 *RECOMP_CTX c) {
    {   /* 009bada0 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bada5u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9bada0u; recomp_jump(c, 0x9bada5u); return;
}
__attribute__((noinline)) void fn_009bada5(X86 *RECOMP_CTX c) {
    wr32(0xae2678u, (uint32_t)(c->r[0]));  /* 009bada5 MOV dword ptr [0xae2678],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009badaa RET */
}
__attribute__((noinline)) void fn_009badb0(X86 *RECOMP_CTX c) {
    {   /* 009badb0 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9badb5u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9badb0u; recomp_jump(c, 0x9badb5u); return;
}
__attribute__((noinline)) void fn_009badb5(X86 *RECOMP_CTX c) {
    wr32(0xae2664u, (uint32_t)(c->r[0]));  /* 009badb5 MOV dword ptr [0xae2664],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009badba RET */
}
__attribute__((noinline)) void fn_009badc0(X86 *RECOMP_CTX c) {
    {   /* 009badc0 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9badc5u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9badc0u; recomp_jump(c, 0x9badc5u); return;
}
__attribute__((noinline)) void fn_009badc5(X86 *RECOMP_CTX c) {
    wr32(0xae268cu, (uint32_t)(c->r[0]));  /* 009badc5 MOV dword ptr [0xae268c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009badca RET */
}
__attribute__((noinline)) void fn_009badd0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae2694u;  /* 009badd0 MOV ECX,0xae2694 */
    c->eip = 0x9badd5u; recomp_jump(c, 0x6f0c20u); return;  /* 009badd5 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009bade0(X86 *RECOMP_CTX c) {
    {   /* 009bade0 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bade5u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9bade0u; recomp_jump(c, 0x9bade5u); return;
}
__attribute__((noinline)) void fn_009bade5(X86 *RECOMP_CTX c) {
    wr32(0xae26c8u, (uint32_t)(c->r[0]));  /* 009bade5 MOV dword ptr [0xae26c8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009badea RET */
}
__attribute__((noinline)) void fn_009badf0(X86 *RECOMP_CTX c) {
    {   /* 009badf0 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9badf5u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9badf0u; recomp_jump(c, 0x9badf5u); return;
}
__attribute__((noinline)) void fn_009badf5(X86 *RECOMP_CTX c) {
    wr32(0xae26acu, (uint32_t)(c->r[0]));  /* 009badf5 MOV dword ptr [0xae26ac],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009badfa RET */
}
__attribute__((noinline)) void fn_009bae00(X86 *RECOMP_CTX c) {
    {   /* 009bae00 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bae05u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9bae00u; recomp_jump(c, 0x9bae05u); return;
}
__attribute__((noinline)) void fn_009bae05(X86 *RECOMP_CTX c) {
    wr32(0xae26c4u, (uint32_t)(c->r[0]));  /* 009bae05 MOV dword ptr [0xae26c4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bae0a RET */
}
__attribute__((noinline)) void fn_009bae10(X86 *RECOMP_CTX c) {
    {   /* 009bae10 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bae15u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9bae10u; recomp_jump(c, 0x9bae15u); return;
}
__attribute__((noinline)) void fn_009bae15(X86 *RECOMP_CTX c) {
    wr32(0xae26ecu, (uint32_t)(c->r[0]));  /* 009bae15 MOV dword ptr [0xae26ec],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bae1a RET */
}
__attribute__((noinline)) void fn_009bae20(X86 *RECOMP_CTX c) {
    {   /* 009bae20 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bae25u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9bae20u; recomp_jump(c, 0x9bae25u); return;
}
__attribute__((noinline)) void fn_009bae25(X86 *RECOMP_CTX c) {
    wr32(0xae26d0u, (uint32_t)(c->r[0]));  /* 009bae25 MOV dword ptr [0xae26d0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bae2a RET */
}
__attribute__((noinline)) void fn_009bae30(X86 *RECOMP_CTX c) {
    {   /* 009bae30 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bae35u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9bae30u; recomp_jump(c, 0x9bae35u); return;
}
__attribute__((noinline)) void fn_009bae35(X86 *RECOMP_CTX c) {
    wr32(0xae26a8u, (uint32_t)(c->r[0]));  /* 009bae35 MOV dword ptr [0xae26a8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bae3a RET */
}
__attribute__((noinline)) void fn_009bae40(X86 *RECOMP_CTX c) {
    {   /* 009bae40 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bae45u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9bae40u; recomp_jump(c, 0x9bae45u); return;
}
__attribute__((noinline)) void fn_009bae45(X86 *RECOMP_CTX c) {
    wr32(0xae26f8u, (uint32_t)(c->r[0]));  /* 009bae45 MOV dword ptr [0xae26f8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bae4a RET */
}
__attribute__((noinline)) void fn_009bae50(X86 *RECOMP_CTX c) {
    {   /* 009bae50 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bae55u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9bae50u; recomp_jump(c, 0x9bae55u); return;
}
__attribute__((noinline)) void fn_009bae55(X86 *RECOMP_CTX c) {
    wr32(0xae26b4u, (uint32_t)(c->r[0]));  /* 009bae55 MOV dword ptr [0xae26b4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bae5a RET */
}
__attribute__((noinline)) void fn_009bae60(X86 *RECOMP_CTX c) {
    {   /* 009bae60 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bae65u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9bae60u; recomp_jump(c, 0x9bae65u); return;
}
__attribute__((noinline)) void fn_009bae65(X86 *RECOMP_CTX c) {
    wr32(0xae26bcu, (uint32_t)(c->r[0]));  /* 009bae65 MOV dword ptr [0xae26bc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bae6a RET */
}
__attribute__((noinline)) void fn_009bae70(X86 *RECOMP_CTX c) {
    {   /* 009bae70 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bae75u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9bae70u; recomp_jump(c, 0x9bae75u); return;
}
__attribute__((noinline)) void fn_009bae75(X86 *RECOMP_CTX c) {
    wr32(0xae26fcu, (uint32_t)(c->r[0]));  /* 009bae75 MOV dword ptr [0xae26fc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bae7a RET */
}
__attribute__((noinline)) void fn_009bae80(X86 *RECOMP_CTX c) {
    {   /* 009bae80 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bae85u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9bae80u; recomp_jump(c, 0x9bae85u); return;
}
__attribute__((noinline)) void fn_009bae85(X86 *RECOMP_CTX c) {
    wr32(0xae26e4u, (uint32_t)(c->r[0]));  /* 009bae85 MOV dword ptr [0xae26e4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bae8a RET */
}
__attribute__((noinline)) void fn_009bae90(X86 *RECOMP_CTX c) {
    {   /* 009bae90 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bae95u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9bae90u; recomp_jump(c, 0x9bae95u); return;
}
__attribute__((noinline)) void fn_009bae95(X86 *RECOMP_CTX c) {
    wr32(0xae26b8u, (uint32_t)(c->r[0]));  /* 009bae95 MOV dword ptr [0xae26b8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bae9a RET */
}
__attribute__((noinline)) void fn_009baea0(X86 *RECOMP_CTX c) {
    {   /* 009baea0 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9baea5u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9baea0u; recomp_jump(c, 0x9baea5u); return;
}
__attribute__((noinline)) void fn_009baea5(X86 *RECOMP_CTX c) {
    wr32(0xae26f4u, (uint32_t)(c->r[0]));  /* 009baea5 MOV dword ptr [0xae26f4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009baeaa RET */
}
__attribute__((noinline)) void fn_009baeb0(X86 *RECOMP_CTX c) {
    {   /* 009baeb0 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9baeb5u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9baeb0u; recomp_jump(c, 0x9baeb5u); return;
}
__attribute__((noinline)) void fn_009baeb5(X86 *RECOMP_CTX c) {
    wr32(0xae26b0u, (uint32_t)(c->r[0]));  /* 009baeb5 MOV dword ptr [0xae26b0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009baeba RET */
}
__attribute__((noinline)) void fn_009baec0(X86 *RECOMP_CTX c) {
    {   /* 009baec0 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9baec5u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9baec0u; recomp_jump(c, 0x9baec5u); return;
}
__attribute__((noinline)) void fn_009baec5(X86 *RECOMP_CTX c) {
    wr32(0xae26ccu, (uint32_t)(c->r[0]));  /* 009baec5 MOV dword ptr [0xae26cc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009baeca RET */
}
__attribute__((noinline)) void fn_009baed0(X86 *RECOMP_CTX c) {
    {   /* 009baed0 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9baed5u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9baed0u; recomp_jump(c, 0x9baed5u); return;
}
__attribute__((noinline)) void fn_009baed5(X86 *RECOMP_CTX c) {
    wr32(0xae26dcu, (uint32_t)(c->r[0]));  /* 009baed5 MOV dword ptr [0xae26dc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009baeda RET */
}
__attribute__((noinline)) void fn_009baee0(X86 *RECOMP_CTX c) {
    {   /* 009baee0 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9baee5u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9baee0u; recomp_jump(c, 0x9baee5u); return;
}
__attribute__((noinline)) void fn_009baee5(X86 *RECOMP_CTX c) {
    wr32(0xae26d8u, (uint32_t)(c->r[0]));  /* 009baee5 MOV dword ptr [0xae26d8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009baeea RET */
}
__attribute__((noinline)) void fn_009baef0(X86 *RECOMP_CTX c) {
    {   /* 009baef0 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9baef5u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9baef0u; recomp_jump(c, 0x9baef5u); return;
}
__attribute__((noinline)) void fn_009baef5(X86 *RECOMP_CTX c) {
    wr32(0xae26e0u, (uint32_t)(c->r[0]));  /* 009baef5 MOV dword ptr [0xae26e0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009baefa RET */
}
__attribute__((noinline)) void fn_009baf00(X86 *RECOMP_CTX c) {
    {   /* 009baf00 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9baf05u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9baf00u; recomp_jump(c, 0x9baf05u); return;
}
__attribute__((noinline)) void fn_009baf05(X86 *RECOMP_CTX c) {
    wr32(0xae26d4u, (uint32_t)(c->r[0]));  /* 009baf05 MOV dword ptr [0xae26d4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009baf0a RET */
}
__attribute__((noinline)) void fn_009baf10(X86 *RECOMP_CTX c) {
    {   /* 009baf10 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9baf15u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9baf10u; recomp_jump(c, 0x9baf15u); return;
}
__attribute__((noinline)) void fn_009baf15(X86 *RECOMP_CTX c) {
    wr32(0xae26c0u, (uint32_t)(c->r[0]));  /* 009baf15 MOV dword ptr [0xae26c0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009baf1a RET */
}
__attribute__((noinline)) void fn_009baf20(X86 *RECOMP_CTX c) {
    {   /* 009baf20 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9baf25u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9baf20u; recomp_jump(c, 0x9baf25u); return;
}
__attribute__((noinline)) void fn_009baf25(X86 *RECOMP_CTX c) {
    wr32(0xae26e8u, (uint32_t)(c->r[0]));  /* 009baf25 MOV dword ptr [0xae26e8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009baf2a RET */
}
__attribute__((noinline)) void fn_009baf30(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae26f0u;  /* 009baf30 MOV ECX,0xae26f0 */
    c->eip = 0x9baf35u; recomp_jump(c, 0x6f0c20u); return;  /* 009baf35 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009baf40(X86 *RECOMP_CTX c) {
    {   /* 009baf40 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9baf45u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9baf40u; recomp_jump(c, 0x9baf45u); return;
}
__attribute__((noinline)) void fn_009baf45(X86 *RECOMP_CTX c) {
    wr32(0xae2734u, (uint32_t)(c->r[0]));  /* 009baf45 MOV dword ptr [0xae2734],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009baf4a RET */
}
__attribute__((noinline)) void fn_009baf50(X86 *RECOMP_CTX c) {
    {   /* 009baf50 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9baf55u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9baf50u; recomp_jump(c, 0x9baf55u); return;
}
__attribute__((noinline)) void fn_009baf55(X86 *RECOMP_CTX c) {
    wr32(0xae2718u, (uint32_t)(c->r[0]));  /* 009baf55 MOV dword ptr [0xae2718],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009baf5a RET */
}
__attribute__((noinline)) void fn_009baf60(X86 *RECOMP_CTX c) {
    {   /* 009baf60 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9baf65u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9baf60u; recomp_jump(c, 0x9baf65u); return;
}
__attribute__((noinline)) void fn_009baf65(X86 *RECOMP_CTX c) {
    wr32(0xae2730u, (uint32_t)(c->r[0]));  /* 009baf65 MOV dword ptr [0xae2730],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009baf6a RET */
}
__attribute__((noinline)) void fn_009baf70(X86 *RECOMP_CTX c) {
    {   /* 009baf70 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9baf75u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9baf70u; recomp_jump(c, 0x9baf75u); return;
}
__attribute__((noinline)) void fn_009baf75(X86 *RECOMP_CTX c) {
    wr32(0xae2758u, (uint32_t)(c->r[0]));  /* 009baf75 MOV dword ptr [0xae2758],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009baf7a RET */
}
__attribute__((noinline)) void fn_009baf80(X86 *RECOMP_CTX c) {
    {   /* 009baf80 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9baf85u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9baf80u; recomp_jump(c, 0x9baf85u); return;
}
__attribute__((noinline)) void fn_009baf85(X86 *RECOMP_CTX c) {
    wr32(0xae273cu, (uint32_t)(c->r[0]));  /* 009baf85 MOV dword ptr [0xae273c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009baf8a RET */
}
__attribute__((noinline)) void fn_009baf90(X86 *RECOMP_CTX c) {
    {   /* 009baf90 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9baf95u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9baf90u; recomp_jump(c, 0x9baf95u); return;
}
__attribute__((noinline)) void fn_009baf95(X86 *RECOMP_CTX c) {
    wr32(0xae2714u, (uint32_t)(c->r[0]));  /* 009baf95 MOV dword ptr [0xae2714],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009baf9a RET */
}
__attribute__((noinline)) void fn_009bafa0(X86 *RECOMP_CTX c) {
    {   /* 009bafa0 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bafa5u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9bafa0u; recomp_jump(c, 0x9bafa5u); return;
}
__attribute__((noinline)) void fn_009bafa5(X86 *RECOMP_CTX c) {
    wr32(0xae2764u, (uint32_t)(c->r[0]));  /* 009bafa5 MOV dword ptr [0xae2764],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bafaa RET */
}
__attribute__((noinline)) void fn_009bafb0(X86 *RECOMP_CTX c) {
    {   /* 009bafb0 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bafb5u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9bafb0u; recomp_jump(c, 0x9bafb5u); return;
}
__attribute__((noinline)) void fn_009bafb5(X86 *RECOMP_CTX c) {
    wr32(0xae2720u, (uint32_t)(c->r[0]));  /* 009bafb5 MOV dword ptr [0xae2720],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bafba RET */
}
__attribute__((noinline)) void fn_009bafc0(X86 *RECOMP_CTX c) {
    {   /* 009bafc0 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bafc5u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9bafc0u; recomp_jump(c, 0x9bafc5u); return;
}
__attribute__((noinline)) void fn_009bafc5(X86 *RECOMP_CTX c) {
    wr32(0xae2728u, (uint32_t)(c->r[0]));  /* 009bafc5 MOV dword ptr [0xae2728],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bafca RET */
}
__attribute__((noinline)) void fn_009bafd0(X86 *RECOMP_CTX c) {
    {   /* 009bafd0 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bafd5u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9bafd0u; recomp_jump(c, 0x9bafd5u); return;
}
__attribute__((noinline)) void fn_009bafd5(X86 *RECOMP_CTX c) {
    wr32(0xae2768u, (uint32_t)(c->r[0]));  /* 009bafd5 MOV dword ptr [0xae2768],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bafda RET */
}
__attribute__((noinline)) void fn_009bafe0(X86 *RECOMP_CTX c) {
    {   /* 009bafe0 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bafe5u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9bafe0u; recomp_jump(c, 0x9bafe5u); return;
}
__attribute__((noinline)) void fn_009bafe5(X86 *RECOMP_CTX c) {
    wr32(0xae2750u, (uint32_t)(c->r[0]));  /* 009bafe5 MOV dword ptr [0xae2750],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bafea RET */
}
__attribute__((noinline)) void fn_009baff0(X86 *RECOMP_CTX c) {
    {   /* 009baff0 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9baff5u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9baff0u; recomp_jump(c, 0x9baff5u); return;
}
__attribute__((noinline)) void fn_009baff5(X86 *RECOMP_CTX c) {
    wr32(0xae2724u, (uint32_t)(c->r[0]));  /* 009baff5 MOV dword ptr [0xae2724],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009baffa RET */
}
__attribute__((noinline)) void fn_009bb000(X86 *RECOMP_CTX c) {
    {   /* 009bb000 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bb005u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9bb000u; recomp_jump(c, 0x9bb005u); return;
}
__attribute__((noinline)) void fn_009bb005(X86 *RECOMP_CTX c) {
    wr32(0xae2760u, (uint32_t)(c->r[0]));  /* 009bb005 MOV dword ptr [0xae2760],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bb00a RET */
}
__attribute__((noinline)) void fn_009bb010(X86 *RECOMP_CTX c) {
    {   /* 009bb010 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bb015u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9bb010u; recomp_jump(c, 0x9bb015u); return;
}
__attribute__((noinline)) void fn_009bb015(X86 *RECOMP_CTX c) {
    wr32(0xae271cu, (uint32_t)(c->r[0]));  /* 009bb015 MOV dword ptr [0xae271c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bb01a RET */
}
__attribute__((noinline)) void fn_009bb020(X86 *RECOMP_CTX c) {
    {   /* 009bb020 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bb025u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9bb020u; recomp_jump(c, 0x9bb025u); return;
}
__attribute__((noinline)) void fn_009bb025(X86 *RECOMP_CTX c) {
    wr32(0xae2738u, (uint32_t)(c->r[0]));  /* 009bb025 MOV dword ptr [0xae2738],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bb02a RET */
}
__attribute__((noinline)) void fn_009bb030(X86 *RECOMP_CTX c) {
    {   /* 009bb030 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bb035u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9bb030u; recomp_jump(c, 0x9bb035u); return;
}
__attribute__((noinline)) void fn_009bb035(X86 *RECOMP_CTX c) {
    wr32(0xae2748u, (uint32_t)(c->r[0]));  /* 009bb035 MOV dword ptr [0xae2748],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bb03a RET */
}
__attribute__((noinline)) void fn_009bb040(X86 *RECOMP_CTX c) {
    {   /* 009bb040 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bb045u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9bb040u; recomp_jump(c, 0x9bb045u); return;
}
__attribute__((noinline)) void fn_009bb045(X86 *RECOMP_CTX c) {
    wr32(0xae2744u, (uint32_t)(c->r[0]));  /* 009bb045 MOV dword ptr [0xae2744],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bb04a RET */
}
__attribute__((noinline)) void fn_009bb050(X86 *RECOMP_CTX c) {
    {   /* 009bb050 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bb055u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9bb050u; recomp_jump(c, 0x9bb055u); return;
}
__attribute__((noinline)) void fn_009bb055(X86 *RECOMP_CTX c) {
    wr32(0xae274cu, (uint32_t)(c->r[0]));  /* 009bb055 MOV dword ptr [0xae274c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bb05a RET */
}
__attribute__((noinline)) void fn_009bb060(X86 *RECOMP_CTX c) {
    {   /* 009bb060 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bb065u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9bb060u; recomp_jump(c, 0x9bb065u); return;
}
__attribute__((noinline)) void fn_009bb065(X86 *RECOMP_CTX c) {
    wr32(0xae2740u, (uint32_t)(c->r[0]));  /* 009bb065 MOV dword ptr [0xae2740],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bb06a RET */
}
__attribute__((noinline)) void fn_009bb070(X86 *RECOMP_CTX c) {
    {   /* 009bb070 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bb075u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9bb070u; recomp_jump(c, 0x9bb075u); return;
}
__attribute__((noinline)) void fn_009bb075(X86 *RECOMP_CTX c) {
    wr32(0xae272cu, (uint32_t)(c->r[0]));  /* 009bb075 MOV dword ptr [0xae272c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bb07a RET */
}
__attribute__((noinline)) void fn_009bb080(X86 *RECOMP_CTX c) {
    {   /* 009bb080 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bb085u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9bb080u; recomp_jump(c, 0x9bb085u); return;
}
__attribute__((noinline)) void fn_009bb085(X86 *RECOMP_CTX c) {
    wr32(0xae2754u, (uint32_t)(c->r[0]));  /* 009bb085 MOV dword ptr [0xae2754],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bb08a RET */
}
__attribute__((noinline)) void fn_009bb090(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae275cu;  /* 009bb090 MOV ECX,0xae275c */
    c->eip = 0x9bb095u; recomp_jump(c, 0x6f0c20u); return;  /* 009bb095 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009bb0a0(X86 *RECOMP_CTX c) {
    {   /* 009bb0a0 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bb0a5u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9bb0a0u; recomp_jump(c, 0x9bb0a5u); return;
}
__attribute__((noinline)) void fn_009bb0a5(X86 *RECOMP_CTX c) {
    wr32(0xae2794u, (uint32_t)(c->r[0]));  /* 009bb0a5 MOV dword ptr [0xae2794],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bb0aa RET */
}
__attribute__((noinline)) void fn_009bb0b0(X86 *RECOMP_CTX c) {
    {   /* 009bb0b0 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bb0b5u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9bb0b0u; recomp_jump(c, 0x9bb0b5u); return;
}
__attribute__((noinline)) void fn_009bb0b5(X86 *RECOMP_CTX c) {
    wr32(0xae2778u, (uint32_t)(c->r[0]));  /* 009bb0b5 MOV dword ptr [0xae2778],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bb0ba RET */
}
__attribute__((noinline)) void fn_009bb0c0(X86 *RECOMP_CTX c) {
    {   /* 009bb0c0 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bb0c5u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9bb0c0u; recomp_jump(c, 0x9bb0c5u); return;
}
__attribute__((noinline)) void fn_009bb0c5(X86 *RECOMP_CTX c) {
    wr32(0xae2790u, (uint32_t)(c->r[0]));  /* 009bb0c5 MOV dword ptr [0xae2790],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bb0ca RET */
}
__attribute__((noinline)) void fn_009bb0d0(X86 *RECOMP_CTX c) {
    {   /* 009bb0d0 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bb0d5u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9bb0d0u; recomp_jump(c, 0x9bb0d5u); return;
}
__attribute__((noinline)) void fn_009bb0d5(X86 *RECOMP_CTX c) {
    wr32(0xae27b8u, (uint32_t)(c->r[0]));  /* 009bb0d5 MOV dword ptr [0xae27b8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bb0da RET */
}
__attribute__((noinline)) void fn_009bb0e0(X86 *RECOMP_CTX c) {
    {   /* 009bb0e0 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bb0e5u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9bb0e0u; recomp_jump(c, 0x9bb0e5u); return;
}
__attribute__((noinline)) void fn_009bb0e5(X86 *RECOMP_CTX c) {
    wr32(0xae279cu, (uint32_t)(c->r[0]));  /* 009bb0e5 MOV dword ptr [0xae279c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bb0ea RET */
}
__attribute__((noinline)) void fn_009bb0f0(X86 *RECOMP_CTX c) {
    {   /* 009bb0f0 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bb0f5u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9bb0f0u; recomp_jump(c, 0x9bb0f5u); return;
}
__attribute__((noinline)) void fn_009bb0f5(X86 *RECOMP_CTX c) {
    wr32(0xae2774u, (uint32_t)(c->r[0]));  /* 009bb0f5 MOV dword ptr [0xae2774],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bb0fa RET */
}
__attribute__((noinline)) void fn_009bb100(X86 *RECOMP_CTX c) {
    {   /* 009bb100 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bb105u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9bb100u; recomp_jump(c, 0x9bb105u); return;
}
__attribute__((noinline)) void fn_009bb105(X86 *RECOMP_CTX c) {
    wr32(0xae27c4u, (uint32_t)(c->r[0]));  /* 009bb105 MOV dword ptr [0xae27c4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bb10a RET */
}
__attribute__((noinline)) void fn_009bb110(X86 *RECOMP_CTX c) {
    {   /* 009bb110 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bb115u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9bb110u; recomp_jump(c, 0x9bb115u); return;
}
__attribute__((noinline)) void fn_009bb115(X86 *RECOMP_CTX c) {
    wr32(0xae2780u, (uint32_t)(c->r[0]));  /* 009bb115 MOV dword ptr [0xae2780],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bb11a RET */
}
__attribute__((noinline)) void fn_009bb120(X86 *RECOMP_CTX c) {
    {   /* 009bb120 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bb125u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9bb120u; recomp_jump(c, 0x9bb125u); return;
}
__attribute__((noinline)) void fn_009bb125(X86 *RECOMP_CTX c) {
    wr32(0xae2788u, (uint32_t)(c->r[0]));  /* 009bb125 MOV dword ptr [0xae2788],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bb12a RET */
}
__attribute__((noinline)) void fn_009bb130(X86 *RECOMP_CTX c) {
    {   /* 009bb130 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bb135u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9bb130u; recomp_jump(c, 0x9bb135u); return;
}
__attribute__((noinline)) void fn_009bb135(X86 *RECOMP_CTX c) {
    wr32(0xae27c8u, (uint32_t)(c->r[0]));  /* 009bb135 MOV dword ptr [0xae27c8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bb13a RET */
}
__attribute__((noinline)) void fn_009bb140(X86 *RECOMP_CTX c) {
    {   /* 009bb140 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bb145u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9bb140u; recomp_jump(c, 0x9bb145u); return;
}
__attribute__((noinline)) void fn_009bb145(X86 *RECOMP_CTX c) {
    wr32(0xae27b0u, (uint32_t)(c->r[0]));  /* 009bb145 MOV dword ptr [0xae27b0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bb14a RET */
}
__attribute__((noinline)) void fn_009bb150(X86 *RECOMP_CTX c) {
    {   /* 009bb150 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bb155u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9bb150u; recomp_jump(c, 0x9bb155u); return;
}
__attribute__((noinline)) void fn_009bb155(X86 *RECOMP_CTX c) {
    wr32(0xae2784u, (uint32_t)(c->r[0]));  /* 009bb155 MOV dword ptr [0xae2784],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bb15a RET */
}
__attribute__((noinline)) void fn_009bb160(X86 *RECOMP_CTX c) {
    {   /* 009bb160 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bb165u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9bb160u; recomp_jump(c, 0x9bb165u); return;
}
__attribute__((noinline)) void fn_009bb165(X86 *RECOMP_CTX c) {
    wr32(0xae27c0u, (uint32_t)(c->r[0]));  /* 009bb165 MOV dword ptr [0xae27c0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bb16a RET */
}
__attribute__((noinline)) void fn_009bb170(X86 *RECOMP_CTX c) {
    {   /* 009bb170 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bb175u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9bb170u; recomp_jump(c, 0x9bb175u); return;
}
__attribute__((noinline)) void fn_009bb175(X86 *RECOMP_CTX c) {
    wr32(0xae277cu, (uint32_t)(c->r[0]));  /* 009bb175 MOV dword ptr [0xae277c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bb17a RET */
}
__attribute__((noinline)) void fn_009bb180(X86 *RECOMP_CTX c) {
    {   /* 009bb180 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bb185u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9bb180u; recomp_jump(c, 0x9bb185u); return;
}
__attribute__((noinline)) void fn_009bb185(X86 *RECOMP_CTX c) {
    wr32(0xae2798u, (uint32_t)(c->r[0]));  /* 009bb185 MOV dword ptr [0xae2798],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bb18a RET */
}
__attribute__((noinline)) void fn_009bb190(X86 *RECOMP_CTX c) {
    {   /* 009bb190 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bb195u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9bb190u; recomp_jump(c, 0x9bb195u); return;
}
__attribute__((noinline)) void fn_009bb195(X86 *RECOMP_CTX c) {
    wr32(0xae27a8u, (uint32_t)(c->r[0]));  /* 009bb195 MOV dword ptr [0xae27a8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bb19a RET */
}
__attribute__((noinline)) void fn_009bb1a0(X86 *RECOMP_CTX c) {
    {   /* 009bb1a0 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bb1a5u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9bb1a0u; recomp_jump(c, 0x9bb1a5u); return;
}
__attribute__((noinline)) void fn_009bb1a5(X86 *RECOMP_CTX c) {
    wr32(0xae27a4u, (uint32_t)(c->r[0]));  /* 009bb1a5 MOV dword ptr [0xae27a4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bb1aa RET */
}
__attribute__((noinline)) void fn_009bb1b0(X86 *RECOMP_CTX c) {
    {   /* 009bb1b0 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bb1b5u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9bb1b0u; recomp_jump(c, 0x9bb1b5u); return;
}
__attribute__((noinline)) void fn_009bb1b5(X86 *RECOMP_CTX c) {
    wr32(0xae27acu, (uint32_t)(c->r[0]));  /* 009bb1b5 MOV dword ptr [0xae27ac],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bb1ba RET */
}
__attribute__((noinline)) void fn_009bb1c0(X86 *RECOMP_CTX c) {
    {   /* 009bb1c0 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bb1c5u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9bb1c0u; recomp_jump(c, 0x9bb1c5u); return;
}
__attribute__((noinline)) void fn_009bb1c5(X86 *RECOMP_CTX c) {
    wr32(0xae27a0u, (uint32_t)(c->r[0]));  /* 009bb1c5 MOV dword ptr [0xae27a0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bb1ca RET */
}
__attribute__((noinline)) void fn_009bb1d0(X86 *RECOMP_CTX c) {
    {   /* 009bb1d0 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bb1d5u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9bb1d0u; recomp_jump(c, 0x9bb1d5u); return;
}
__attribute__((noinline)) void fn_009bb1d5(X86 *RECOMP_CTX c) {
    wr32(0xae278cu, (uint32_t)(c->r[0]));  /* 009bb1d5 MOV dword ptr [0xae278c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bb1da RET */
}
__attribute__((noinline)) void fn_009bb1e0(X86 *RECOMP_CTX c) {
    {   /* 009bb1e0 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bb1e5u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9bb1e0u; recomp_jump(c, 0x9bb1e5u); return;
}
__attribute__((noinline)) void fn_009bb1e5(X86 *RECOMP_CTX c) {
    wr32(0xae27b4u, (uint32_t)(c->r[0]));  /* 009bb1e5 MOV dword ptr [0xae27b4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bb1ea RET */
}
__attribute__((noinline)) void fn_009bb1f0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae27bcu;  /* 009bb1f0 MOV ECX,0xae27bc */
    c->eip = 0x9bb1f5u; recomp_jump(c, 0x6f0c20u); return;  /* 009bb1f5 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009bb200(X86 *RECOMP_CTX c) {
    {   /* 009bb200 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bb205u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9bb200u; recomp_jump(c, 0x9bb205u); return;
}
__attribute__((noinline)) void fn_009bb205(X86 *RECOMP_CTX c) {
    wr32(0xae27f0u, (uint32_t)(c->r[0]));  /* 009bb205 MOV dword ptr [0xae27f0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bb20a RET */
}
__attribute__((noinline)) void fn_009bb210(X86 *RECOMP_CTX c) {
    {   /* 009bb210 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bb215u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9bb210u; recomp_jump(c, 0x9bb215u); return;
}
__attribute__((noinline)) void fn_009bb215(X86 *RECOMP_CTX c) {
    wr32(0xae27d4u, (uint32_t)(c->r[0]));  /* 009bb215 MOV dword ptr [0xae27d4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bb21a RET */
}
__attribute__((noinline)) void fn_009bb220(X86 *RECOMP_CTX c) {
    {   /* 009bb220 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bb225u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9bb220u; recomp_jump(c, 0x9bb225u); return;
}
__attribute__((noinline)) void fn_009bb225(X86 *RECOMP_CTX c) {
    wr32(0xae27ecu, (uint32_t)(c->r[0]));  /* 009bb225 MOV dword ptr [0xae27ec],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bb22a RET */
}
__attribute__((noinline)) void fn_009bb230(X86 *RECOMP_CTX c) {
    {   /* 009bb230 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bb235u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9bb230u; recomp_jump(c, 0x9bb235u); return;
}
__attribute__((noinline)) void fn_009bb235(X86 *RECOMP_CTX c) {
    wr32(0xae281cu, (uint32_t)(c->r[0]));  /* 009bb235 MOV dword ptr [0xae281c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bb23a RET */
}
__attribute__((noinline)) void fn_009bb240(X86 *RECOMP_CTX c) {
    {   /* 009bb240 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bb245u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9bb240u; recomp_jump(c, 0x9bb245u); return;
}
__attribute__((noinline)) void fn_009bb245(X86 *RECOMP_CTX c) {
    wr32(0xae27f8u, (uint32_t)(c->r[0]));  /* 009bb245 MOV dword ptr [0xae27f8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bb24a RET */
}
__attribute__((noinline)) void fn_009bb250(X86 *RECOMP_CTX c) {
    {   /* 009bb250 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bb255u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9bb250u; recomp_jump(c, 0x9bb255u); return;
}
__attribute__((noinline)) void fn_009bb255(X86 *RECOMP_CTX c) {
    wr32(0xae27d0u, (uint32_t)(c->r[0]));  /* 009bb255 MOV dword ptr [0xae27d0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bb25a RET */
}
__attribute__((noinline)) void fn_009bb260(X86 *RECOMP_CTX c) {
    {   /* 009bb260 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bb265u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9bb260u; recomp_jump(c, 0x9bb265u); return;
}
__attribute__((noinline)) void fn_009bb265(X86 *RECOMP_CTX c) {
    wr32(0xae2828u, (uint32_t)(c->r[0]));  /* 009bb265 MOV dword ptr [0xae2828],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bb26a RET */
}
__attribute__((noinline)) void fn_009bb270(X86 *RECOMP_CTX c) {
    {   /* 009bb270 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bb275u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9bb270u; recomp_jump(c, 0x9bb275u); return;
}
__attribute__((noinline)) void fn_009bb275(X86 *RECOMP_CTX c) {
    wr32(0xae27dcu, (uint32_t)(c->r[0]));  /* 009bb275 MOV dword ptr [0xae27dc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bb27a RET */
}
__attribute__((noinline)) void fn_009bb280(X86 *RECOMP_CTX c) {
    {   /* 009bb280 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bb285u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9bb280u; recomp_jump(c, 0x9bb285u); return;
}
__attribute__((noinline)) void fn_009bb285(X86 *RECOMP_CTX c) {
    wr32(0xae27e4u, (uint32_t)(c->r[0]));  /* 009bb285 MOV dword ptr [0xae27e4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bb28a RET */
}
__attribute__((noinline)) void fn_009bb290(X86 *RECOMP_CTX c) {
    {   /* 009bb290 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bb295u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9bb290u; recomp_jump(c, 0x9bb295u); return;
}
__attribute__((noinline)) void fn_009bb295(X86 *RECOMP_CTX c) {
    wr32(0xae282cu, (uint32_t)(c->r[0]));  /* 009bb295 MOV dword ptr [0xae282c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bb29a RET */
}
__attribute__((noinline)) void fn_009bb2a0(X86 *RECOMP_CTX c) {
    {   /* 009bb2a0 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bb2a5u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9bb2a0u; recomp_jump(c, 0x9bb2a5u); return;
}
__attribute__((noinline)) void fn_009bb2a5(X86 *RECOMP_CTX c) {
    wr32(0xae2814u, (uint32_t)(c->r[0]));  /* 009bb2a5 MOV dword ptr [0xae2814],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bb2aa RET */
}
__attribute__((noinline)) void fn_009bb2b0(X86 *RECOMP_CTX c) {
    {   /* 009bb2b0 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bb2b5u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9bb2b0u; recomp_jump(c, 0x9bb2b5u); return;
}
__attribute__((noinline)) void fn_009bb2b5(X86 *RECOMP_CTX c) {
    wr32(0xae27e0u, (uint32_t)(c->r[0]));  /* 009bb2b5 MOV dword ptr [0xae27e0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bb2ba RET */
}
__attribute__((noinline)) void fn_009bb2c0(X86 *RECOMP_CTX c) {
    {   /* 009bb2c0 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bb2c5u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9bb2c0u; recomp_jump(c, 0x9bb2c5u); return;
}
__attribute__((noinline)) void fn_009bb2c5(X86 *RECOMP_CTX c) {
    wr32(0xae2824u, (uint32_t)(c->r[0]));  /* 009bb2c5 MOV dword ptr [0xae2824],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bb2ca RET */
}
__attribute__((noinline)) void fn_009bb2d0(X86 *RECOMP_CTX c) {
    {   /* 009bb2d0 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bb2d5u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9bb2d0u; recomp_jump(c, 0x9bb2d5u); return;
}
__attribute__((noinline)) void fn_009bb2d5(X86 *RECOMP_CTX c) {
    wr32(0xae27d8u, (uint32_t)(c->r[0]));  /* 009bb2d5 MOV dword ptr [0xae27d8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bb2da RET */
}
__attribute__((noinline)) void fn_009bb2e0(X86 *RECOMP_CTX c) {
    {   /* 009bb2e0 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bb2e5u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9bb2e0u; recomp_jump(c, 0x9bb2e5u); return;
}
__attribute__((noinline)) void fn_009bb2e5(X86 *RECOMP_CTX c) {
    wr32(0xae27f4u, (uint32_t)(c->r[0]));  /* 009bb2e5 MOV dword ptr [0xae27f4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bb2ea RET */
}
__attribute__((noinline)) void fn_009bb2f0(X86 *RECOMP_CTX c) {
    {   /* 009bb2f0 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bb2f5u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9bb2f0u; recomp_jump(c, 0x9bb2f5u); return;
}
__attribute__((noinline)) void fn_009bb2f5(X86 *RECOMP_CTX c) {
    wr32(0xae2804u, (uint32_t)(c->r[0]));  /* 009bb2f5 MOV dword ptr [0xae2804],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bb2fa RET */
}
__attribute__((noinline)) void fn_009bb300(X86 *RECOMP_CTX c) {
    {   /* 009bb300 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bb305u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9bb300u; recomp_jump(c, 0x9bb305u); return;
}
__attribute__((noinline)) void fn_009bb305(X86 *RECOMP_CTX c) {
    wr32(0xae2800u, (uint32_t)(c->r[0]));  /* 009bb305 MOV dword ptr [0xae2800],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bb30a RET */
}
__attribute__((noinline)) void fn_009bb310(X86 *RECOMP_CTX c) {
    {   /* 009bb310 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bb315u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9bb310u; recomp_jump(c, 0x9bb315u); return;
}
__attribute__((noinline)) void fn_009bb315(X86 *RECOMP_CTX c) {
    wr32(0xae2810u, (uint32_t)(c->r[0]));  /* 009bb315 MOV dword ptr [0xae2810],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bb31a RET */
}
__attribute__((noinline)) void fn_009bb320(X86 *RECOMP_CTX c) {
    {   /* 009bb320 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bb325u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9bb320u; recomp_jump(c, 0x9bb325u); return;
}
__attribute__((noinline)) void fn_009bb325(X86 *RECOMP_CTX c) {
    wr32(0xae27fcu, (uint32_t)(c->r[0]));  /* 009bb325 MOV dword ptr [0xae27fc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bb32a RET */
}
__attribute__((noinline)) void fn_009bb330(X86 *RECOMP_CTX c) {
    {   /* 009bb330 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bb335u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9bb330u; recomp_jump(c, 0x9bb335u); return;
}
__attribute__((noinline)) void fn_009bb335(X86 *RECOMP_CTX c) {
    wr32(0xae27e8u, (uint32_t)(c->r[0]));  /* 009bb335 MOV dword ptr [0xae27e8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bb33a RET */
}
__attribute__((noinline)) void fn_009bb340(X86 *RECOMP_CTX c) {
    {   /* 009bb340 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bb345u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9bb340u; recomp_jump(c, 0x9bb345u); return;
}
__attribute__((noinline)) void fn_009bb345(X86 *RECOMP_CTX c) {
    wr32(0xae2818u, (uint32_t)(c->r[0]));  /* 009bb345 MOV dword ptr [0xae2818],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bb34a RET */
}
__attribute__((noinline)) void fn_009bb350(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae2820u;  /* 009bb350 MOV ECX,0xae2820 */
    c->eip = 0x9bb355u; recomp_jump(c, 0x6f0c20u); return;  /* 009bb355 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009bb360(X86 *RECOMP_CTX c) {
    {   /* 009bb360 PUSH 0x42200000 */
        uint32_t v_ = 0x42200000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009bb365 PUSH 0xa27e04 */
        uint32_t v_ = 0xa27e04u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae2808u;  /* 009bb36a MOV ECX,0xae2808 */
    {   /* 009bb36f CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bb374u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9bb36fu; recomp_jump(c, 0x9bb374u); return;
}
__attribute__((noinline)) void fn_009bb374(X86 *RECOMP_CTX c) {
    {   /* 009bb374 PUSH 0x9e8210 */
        uint32_t v_ = 0x9e8210u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009bb379 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9bb37eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9bb379u; recomp_jump(c, 0x9bb37eu); return;
}
__attribute__((noinline)) void fn_009bb37e(X86 *RECOMP_CTX c) {
    {   /* 009bb37e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bb37f RET */
}
__attribute__((noinline)) void fn_009bb380(X86 *RECOMP_CTX c) {
    {   /* 009bb380 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bb385u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9bb380u; recomp_jump(c, 0x9bb385u); return;
}
__attribute__((noinline)) void fn_009bb385(X86 *RECOMP_CTX c) {
    wr32(0xae2854u, (uint32_t)(c->r[0]));  /* 009bb385 MOV dword ptr [0xae2854],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bb38a RET */
}
__attribute__((noinline)) void fn_009bb390(X86 *RECOMP_CTX c) {
    {   /* 009bb390 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bb395u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9bb390u; recomp_jump(c, 0x9bb395u); return;
}
__attribute__((noinline)) void fn_009bb395(X86 *RECOMP_CTX c) {
    wr32(0xae2838u, (uint32_t)(c->r[0]));  /* 009bb395 MOV dword ptr [0xae2838],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bb39a RET */
}
__attribute__((noinline)) void fn_009bb3a0(X86 *RECOMP_CTX c) {
    {   /* 009bb3a0 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bb3a5u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9bb3a0u; recomp_jump(c, 0x9bb3a5u); return;
}
__attribute__((noinline)) void fn_009bb3a5(X86 *RECOMP_CTX c) {
    wr32(0xae2850u, (uint32_t)(c->r[0]));  /* 009bb3a5 MOV dword ptr [0xae2850],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bb3aa RET */
}
__attribute__((noinline)) void fn_009bb3b0(X86 *RECOMP_CTX c) {
    {   /* 009bb3b0 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bb3b5u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9bb3b0u; recomp_jump(c, 0x9bb3b5u); return;
}
__attribute__((noinline)) void fn_009bb3b5(X86 *RECOMP_CTX c) {
    wr32(0xae2880u, (uint32_t)(c->r[0]));  /* 009bb3b5 MOV dword ptr [0xae2880],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bb3ba RET */
}
__attribute__((noinline)) void fn_009bb3c0(X86 *RECOMP_CTX c) {
    {   /* 009bb3c0 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bb3c5u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9bb3c0u; recomp_jump(c, 0x9bb3c5u); return;
}
__attribute__((noinline)) void fn_009bb3c5(X86 *RECOMP_CTX c) {
    wr32(0xae285cu, (uint32_t)(c->r[0]));  /* 009bb3c5 MOV dword ptr [0xae285c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bb3ca RET */
}
__attribute__((noinline)) void fn_009bb3d0(X86 *RECOMP_CTX c) {
    {   /* 009bb3d0 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bb3d5u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9bb3d0u; recomp_jump(c, 0x9bb3d5u); return;
}
__attribute__((noinline)) void fn_009bb3d5(X86 *RECOMP_CTX c) {
    wr32(0xae2834u, (uint32_t)(c->r[0]));  /* 009bb3d5 MOV dword ptr [0xae2834],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bb3da RET */
}
__attribute__((noinline)) void fn_009bb3e0(X86 *RECOMP_CTX c) {
    {   /* 009bb3e0 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bb3e5u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9bb3e0u; recomp_jump(c, 0x9bb3e5u); return;
}
__attribute__((noinline)) void fn_009bb3e5(X86 *RECOMP_CTX c) {
    wr32(0xae288cu, (uint32_t)(c->r[0]));  /* 009bb3e5 MOV dword ptr [0xae288c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bb3ea RET */
}
__attribute__((noinline)) void fn_009bb3f0(X86 *RECOMP_CTX c) {
    {   /* 009bb3f0 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bb3f5u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9bb3f0u; recomp_jump(c, 0x9bb3f5u); return;
}
__attribute__((noinline)) void fn_009bb3f5(X86 *RECOMP_CTX c) {
    wr32(0xae2840u, (uint32_t)(c->r[0]));  /* 009bb3f5 MOV dword ptr [0xae2840],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bb3fa RET */
}
__attribute__((noinline)) void fn_009bb400(X86 *RECOMP_CTX c) {
    {   /* 009bb400 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bb405u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9bb400u; recomp_jump(c, 0x9bb405u); return;
}
__attribute__((noinline)) void fn_009bb405(X86 *RECOMP_CTX c) {
    wr32(0xae2848u, (uint32_t)(c->r[0]));  /* 009bb405 MOV dword ptr [0xae2848],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bb40a RET */
}
__attribute__((noinline)) void fn_009bb410(X86 *RECOMP_CTX c) {
    {   /* 009bb410 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bb415u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9bb410u; recomp_jump(c, 0x9bb415u); return;
}
__attribute__((noinline)) void fn_009bb415(X86 *RECOMP_CTX c) {
    wr32(0xae2890u, (uint32_t)(c->r[0]));  /* 009bb415 MOV dword ptr [0xae2890],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bb41a RET */
}
__attribute__((noinline)) void fn_009bb420(X86 *RECOMP_CTX c) {
    {   /* 009bb420 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bb425u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9bb420u; recomp_jump(c, 0x9bb425u); return;
}
__attribute__((noinline)) void fn_009bb425(X86 *RECOMP_CTX c) {
    wr32(0xae2878u, (uint32_t)(c->r[0]));  /* 009bb425 MOV dword ptr [0xae2878],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bb42a RET */
}
__attribute__((noinline)) void fn_009bb430(X86 *RECOMP_CTX c) {
    {   /* 009bb430 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bb435u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9bb430u; recomp_jump(c, 0x9bb435u); return;
}
__attribute__((noinline)) void fn_009bb435(X86 *RECOMP_CTX c) {
    wr32(0xae2844u, (uint32_t)(c->r[0]));  /* 009bb435 MOV dword ptr [0xae2844],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bb43a RET */
}
__attribute__((noinline)) void fn_009bb440(X86 *RECOMP_CTX c) {
    {   /* 009bb440 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bb445u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9bb440u; recomp_jump(c, 0x9bb445u); return;
}
__attribute__((noinline)) void fn_009bb445(X86 *RECOMP_CTX c) {
    wr32(0xae2888u, (uint32_t)(c->r[0]));  /* 009bb445 MOV dword ptr [0xae2888],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bb44a RET */
}
__attribute__((noinline)) void fn_009bb450(X86 *RECOMP_CTX c) {
    {   /* 009bb450 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bb455u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9bb450u; recomp_jump(c, 0x9bb455u); return;
}
__attribute__((noinline)) void fn_009bb455(X86 *RECOMP_CTX c) {
    wr32(0xae283cu, (uint32_t)(c->r[0]));  /* 009bb455 MOV dword ptr [0xae283c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bb45a RET */
}
__attribute__((noinline)) void fn_009bb460(X86 *RECOMP_CTX c) {
    {   /* 009bb460 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bb465u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9bb460u; recomp_jump(c, 0x9bb465u); return;
}
__attribute__((noinline)) void fn_009bb465(X86 *RECOMP_CTX c) {
    wr32(0xae2858u, (uint32_t)(c->r[0]));  /* 009bb465 MOV dword ptr [0xae2858],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bb46a RET */
}
__attribute__((noinline)) void fn_009bb470(X86 *RECOMP_CTX c) {
    {   /* 009bb470 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bb475u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9bb470u; recomp_jump(c, 0x9bb475u); return;
}
__attribute__((noinline)) void fn_009bb475(X86 *RECOMP_CTX c) {
    wr32(0xae2868u, (uint32_t)(c->r[0]));  /* 009bb475 MOV dword ptr [0xae2868],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bb47a RET */
}
__attribute__((noinline)) void fn_009bb480(X86 *RECOMP_CTX c) {
    {   /* 009bb480 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bb485u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9bb480u; recomp_jump(c, 0x9bb485u); return;
}
__attribute__((noinline)) void fn_009bb485(X86 *RECOMP_CTX c) {
    wr32(0xae2864u, (uint32_t)(c->r[0]));  /* 009bb485 MOV dword ptr [0xae2864],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bb48a RET */
}
__attribute__((noinline)) void fn_009bb490(X86 *RECOMP_CTX c) {
    {   /* 009bb490 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bb495u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9bb490u; recomp_jump(c, 0x9bb495u); return;
}
__attribute__((noinline)) void fn_009bb495(X86 *RECOMP_CTX c) {
    wr32(0xae2874u, (uint32_t)(c->r[0]));  /* 009bb495 MOV dword ptr [0xae2874],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bb49a RET */
}
__attribute__((noinline)) void fn_009bb4a0(X86 *RECOMP_CTX c) {
    {   /* 009bb4a0 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bb4a5u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9bb4a0u; recomp_jump(c, 0x9bb4a5u); return;
}
__attribute__((noinline)) void fn_009bb4a5(X86 *RECOMP_CTX c) {
    wr32(0xae2860u, (uint32_t)(c->r[0]));  /* 009bb4a5 MOV dword ptr [0xae2860],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bb4aa RET */
}
__attribute__((noinline)) void fn_009bb4b0(X86 *RECOMP_CTX c) {
    {   /* 009bb4b0 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bb4b5u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9bb4b0u; recomp_jump(c, 0x9bb4b5u); return;
}
__attribute__((noinline)) void fn_009bb4b5(X86 *RECOMP_CTX c) {
    wr32(0xae284cu, (uint32_t)(c->r[0]));  /* 009bb4b5 MOV dword ptr [0xae284c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bb4ba RET */
}
__attribute__((noinline)) void fn_009bb4c0(X86 *RECOMP_CTX c) {
    {   /* 009bb4c0 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bb4c5u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9bb4c0u; recomp_jump(c, 0x9bb4c5u); return;
}
__attribute__((noinline)) void fn_009bb4c5(X86 *RECOMP_CTX c) {
    wr32(0xae287cu, (uint32_t)(c->r[0]));  /* 009bb4c5 MOV dword ptr [0xae287c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bb4ca RET */
}
__attribute__((noinline)) void fn_009bb4d0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae2884u;  /* 009bb4d0 MOV ECX,0xae2884 */
    c->eip = 0x9bb4d5u; recomp_jump(c, 0x6f0c20u); return;  /* 009bb4d5 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009bb4e0(X86 *RECOMP_CTX c) {
    {   /* 009bb4e0 PUSH 0x3e19999a */
        uint32_t v_ = 0x3e19999au;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009bb4e5 PUSH 0xa27ed0 */
        uint32_t v_ = 0xa27ed0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae286cu;  /* 009bb4ea MOV ECX,0xae286c */
    {   /* 009bb4ef CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bb4f4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9bb4efu; recomp_jump(c, 0x9bb4f4u); return;
}
__attribute__((noinline)) void fn_009bb4f4(X86 *RECOMP_CTX c) {
    {   /* 009bb4f4 PUSH 0x9e8220 */
        uint32_t v_ = 0x9e8220u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009bb4f9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9bb4feu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9bb4f9u; recomp_jump(c, 0x9bb4feu); return;
}
__attribute__((noinline)) void fn_009bb4fe(X86 *RECOMP_CTX c) {
    {   /* 009bb4fe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bb4ff RET */
}
__attribute__((noinline)) void fn_009bb500(X86 *RECOMP_CTX c) {
    {   /* 009bb500 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bb505u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9bb500u; recomp_jump(c, 0x9bb505u); return;
}
__attribute__((noinline)) void fn_009bb505(X86 *RECOMP_CTX c) {
    wr32(0xae28c0u, (uint32_t)(c->r[0]));  /* 009bb505 MOV dword ptr [0xae28c0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bb50a RET */
}
__attribute__((noinline)) void fn_009bb510(X86 *RECOMP_CTX c) {
    {   /* 009bb510 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bb515u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9bb510u; recomp_jump(c, 0x9bb515u); return;
}
__attribute__((noinline)) void fn_009bb515(X86 *RECOMP_CTX c) {
    wr32(0xae28a4u, (uint32_t)(c->r[0]));  /* 009bb515 MOV dword ptr [0xae28a4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bb51a RET */
}
__attribute__((noinline)) void fn_009bb520(X86 *RECOMP_CTX c) {
    {   /* 009bb520 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bb525u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9bb520u; recomp_jump(c, 0x9bb525u); return;
}
__attribute__((noinline)) void fn_009bb525(X86 *RECOMP_CTX c) {
    wr32(0xae28bcu, (uint32_t)(c->r[0]));  /* 009bb525 MOV dword ptr [0xae28bc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bb52a RET */
}
__attribute__((noinline)) void fn_009bb530(X86 *RECOMP_CTX c) {
    {   /* 009bb530 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bb535u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9bb530u; recomp_jump(c, 0x9bb535u); return;
}
__attribute__((noinline)) void fn_009bb535(X86 *RECOMP_CTX c) {
    wr32(0xae290cu, (uint32_t)(c->r[0]));  /* 009bb535 MOV dword ptr [0xae290c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bb53a RET */
}
__attribute__((noinline)) void fn_009bb540(X86 *RECOMP_CTX c) {
    {   /* 009bb540 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bb545u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9bb540u; recomp_jump(c, 0x9bb545u); return;
}
__attribute__((noinline)) void fn_009bb545(X86 *RECOMP_CTX c) {
    wr32(0xae28e8u, (uint32_t)(c->r[0]));  /* 009bb545 MOV dword ptr [0xae28e8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bb54a RET */
}
__attribute__((noinline)) void fn_009bb550(X86 *RECOMP_CTX c) {
    {   /* 009bb550 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bb555u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9bb550u; recomp_jump(c, 0x9bb555u); return;
}
__attribute__((noinline)) void fn_009bb555(X86 *RECOMP_CTX c) {
    wr32(0xae28a0u, (uint32_t)(c->r[0]));  /* 009bb555 MOV dword ptr [0xae28a0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bb55a RET */
}
__attribute__((noinline)) void fn_009bb560(X86 *RECOMP_CTX c) {
    {   /* 009bb560 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bb565u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9bb560u; recomp_jump(c, 0x9bb565u); return;
}
__attribute__((noinline)) void fn_009bb565(X86 *RECOMP_CTX c) {
    wr32(0xae2918u, (uint32_t)(c->r[0]));  /* 009bb565 MOV dword ptr [0xae2918],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bb56a RET */
}
__attribute__((noinline)) void fn_009bb570(X86 *RECOMP_CTX c) {
    {   /* 009bb570 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bb575u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9bb570u; recomp_jump(c, 0x9bb575u); return;
}
__attribute__((noinline)) void fn_009bb575(X86 *RECOMP_CTX c) {
    wr32(0xae28acu, (uint32_t)(c->r[0]));  /* 009bb575 MOV dword ptr [0xae28ac],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bb57a RET */
}
__attribute__((noinline)) void fn_009bb580(X86 *RECOMP_CTX c) {
    {   /* 009bb580 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bb585u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9bb580u; recomp_jump(c, 0x9bb585u); return;
}
__attribute__((noinline)) void fn_009bb585(X86 *RECOMP_CTX c) {
    wr32(0xae28b4u, (uint32_t)(c->r[0]));  /* 009bb585 MOV dword ptr [0xae28b4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bb58a RET */
}
__attribute__((noinline)) void fn_009bb590(X86 *RECOMP_CTX c) {
    {   /* 009bb590 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bb595u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9bb590u; recomp_jump(c, 0x9bb595u); return;
}
__attribute__((noinline)) void fn_009bb595(X86 *RECOMP_CTX c) {
    wr32(0xae291cu, (uint32_t)(c->r[0]));  /* 009bb595 MOV dword ptr [0xae291c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bb59a RET */
}
__attribute__((noinline)) void fn_009bb5a0(X86 *RECOMP_CTX c) {
    {   /* 009bb5a0 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bb5a5u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9bb5a0u; recomp_jump(c, 0x9bb5a5u); return;
}
__attribute__((noinline)) void fn_009bb5a5(X86 *RECOMP_CTX c) {
    wr32(0xae2904u, (uint32_t)(c->r[0]));  /* 009bb5a5 MOV dword ptr [0xae2904],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bb5aa RET */
}
__attribute__((noinline)) void fn_009bb5b0(X86 *RECOMP_CTX c) {
    {   /* 009bb5b0 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bb5b5u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9bb5b0u; recomp_jump(c, 0x9bb5b5u); return;
}
__attribute__((noinline)) void fn_009bb5b5(X86 *RECOMP_CTX c) {
    wr32(0xae28b0u, (uint32_t)(c->r[0]));  /* 009bb5b5 MOV dword ptr [0xae28b0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bb5ba RET */
}
__attribute__((noinline)) void fn_009bb5c0(X86 *RECOMP_CTX c) {
    {   /* 009bb5c0 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bb5c5u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9bb5c0u; recomp_jump(c, 0x9bb5c5u); return;
}
__attribute__((noinline)) void fn_009bb5c5(X86 *RECOMP_CTX c) {
    wr32(0xae2914u, (uint32_t)(c->r[0]));  /* 009bb5c5 MOV dword ptr [0xae2914],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bb5ca RET */
}
__attribute__((noinline)) void fn_009bb5d0(X86 *RECOMP_CTX c) {
    {   /* 009bb5d0 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bb5d5u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9bb5d0u; recomp_jump(c, 0x9bb5d5u); return;
}
__attribute__((noinline)) void fn_009bb5d5(X86 *RECOMP_CTX c) {
    wr32(0xae28a8u, (uint32_t)(c->r[0]));  /* 009bb5d5 MOV dword ptr [0xae28a8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bb5da RET */
}
__attribute__((noinline)) void fn_009bb5e0(X86 *RECOMP_CTX c) {
    {   /* 009bb5e0 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bb5e5u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9bb5e0u; recomp_jump(c, 0x9bb5e5u); return;
}
__attribute__((noinline)) void fn_009bb5e5(X86 *RECOMP_CTX c) {
    wr32(0xae28c4u, (uint32_t)(c->r[0]));  /* 009bb5e5 MOV dword ptr [0xae28c4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bb5ea RET */
}
__attribute__((noinline)) void fn_009bb5f0(X86 *RECOMP_CTX c) {
    {   /* 009bb5f0 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bb5f5u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9bb5f0u; recomp_jump(c, 0x9bb5f5u); return;
}
__attribute__((noinline)) void fn_009bb5f5(X86 *RECOMP_CTX c) {
    wr32(0xae28f4u, (uint32_t)(c->r[0]));  /* 009bb5f5 MOV dword ptr [0xae28f4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bb5fa RET */
}
__attribute__((noinline)) void fn_009bb600(X86 *RECOMP_CTX c) {
    {   /* 009bb600 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bb605u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9bb600u; recomp_jump(c, 0x9bb605u); return;
}
__attribute__((noinline)) void fn_009bb605(X86 *RECOMP_CTX c) {
    wr32(0xae28f0u, (uint32_t)(c->r[0]));  /* 009bb605 MOV dword ptr [0xae28f0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bb60a RET */
}
__attribute__((noinline)) void fn_009bb610(X86 *RECOMP_CTX c) {
    {   /* 009bb610 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bb615u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9bb610u; recomp_jump(c, 0x9bb615u); return;
}
__attribute__((noinline)) void fn_009bb615(X86 *RECOMP_CTX c) {
    wr32(0xae2900u, (uint32_t)(c->r[0]));  /* 009bb615 MOV dword ptr [0xae2900],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bb61a RET */
}
__attribute__((noinline)) void fn_009bb620(X86 *RECOMP_CTX c) {
    {   /* 009bb620 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bb625u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9bb620u; recomp_jump(c, 0x9bb625u); return;
}
__attribute__((noinline)) void fn_009bb625(X86 *RECOMP_CTX c) {
    wr32(0xae28ecu, (uint32_t)(c->r[0]));  /* 009bb625 MOV dword ptr [0xae28ec],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bb62a RET */
}
__attribute__((noinline)) void fn_009bb630(X86 *RECOMP_CTX c) {
    {   /* 009bb630 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bb635u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9bb630u; recomp_jump(c, 0x9bb635u); return;
}
__attribute__((noinline)) void fn_009bb635(X86 *RECOMP_CTX c) {
    wr32(0xae28b8u, (uint32_t)(c->r[0]));  /* 009bb635 MOV dword ptr [0xae28b8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bb63a RET */
}
__attribute__((noinline)) void fn_009bb640(X86 *RECOMP_CTX c) {
    {   /* 009bb640 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bb645u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9bb640u; recomp_jump(c, 0x9bb645u); return;
}
__attribute__((noinline)) void fn_009bb645(X86 *RECOMP_CTX c) {
    wr32(0xae2908u, (uint32_t)(c->r[0]));  /* 009bb645 MOV dword ptr [0xae2908],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bb64a RET */
}
__attribute__((noinline)) void fn_009bb650(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae2910u;  /* 009bb650 MOV ECX,0xae2910 */
    c->eip = 0x9bb655u; recomp_jump(c, 0x6f0c20u); return;  /* 009bb655 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009bb660(X86 *RECOMP_CTX c) {
    {   /* 009bb660 PUSH 0x41200000 */
        uint32_t v_ = 0x41200000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009bb665 PUSH 0xa27f6c */
        uint32_t v_ = 0xa27f6cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae28f8u;  /* 009bb66a MOV ECX,0xae28f8 */
    {   /* 009bb66f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bb674u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9bb66fu; recomp_jump(c, 0x9bb674u); return;
}
__attribute__((noinline)) void fn_009bb674(X86 *RECOMP_CTX c) {
    {   /* 009bb674 PUSH 0x9e8230 */
        uint32_t v_ = 0x9e8230u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009bb679 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9bb67eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9bb679u; recomp_jump(c, 0x9bb67eu); return;
}
__attribute__((noinline)) void fn_009bb67e(X86 *RECOMP_CTX c) {
    {   /* 009bb67e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bb67f RET */
}
__attribute__((noinline)) void fn_009bb680(X86 *RECOMP_CTX c) {
    {   /* 009bb680 PUSH 0x42c80000 */
        uint32_t v_ = 0x42c80000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009bb685 PUSH 0xa27f7c */
        uint32_t v_ = 0xa27f7cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae28d8u;  /* 009bb68a MOV ECX,0xae28d8 */
    {   /* 009bb68f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bb694u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9bb68fu; recomp_jump(c, 0x9bb694u); return;
}
__attribute__((noinline)) void fn_009bb694(X86 *RECOMP_CTX c) {
    {   /* 009bb694 PUSH 0x9e8240 */
        uint32_t v_ = 0x9e8240u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009bb699 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9bb69eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9bb699u; recomp_jump(c, 0x9bb69eu); return;
}
__attribute__((noinline)) void fn_009bb69e(X86 *RECOMP_CTX c) {
    {   /* 009bb69e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bb69f RET */
}
__attribute__((noinline)) void fn_009bb6a0(X86 *RECOMP_CTX c) {
    {   /* 009bb6a0 PUSH 0x40400000 */
        uint32_t v_ = 0x40400000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009bb6a5 PUSH 0xa27f8c */
        uint32_t v_ = 0xa27f8cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae28c8u;  /* 009bb6aa MOV ECX,0xae28c8 */
    {   /* 009bb6af CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bb6b4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9bb6afu; recomp_jump(c, 0x9bb6b4u); return;
}
__attribute__((noinline)) void fn_009bb6b4(X86 *RECOMP_CTX c) {
    {   /* 009bb6b4 PUSH 0x9e8250 */
        uint32_t v_ = 0x9e8250u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009bb6b9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9bb6beu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9bb6b9u; recomp_jump(c, 0x9bb6beu); return;
}
__attribute__((noinline)) void fn_009bb6be(X86 *RECOMP_CTX c) {
    {   /* 009bb6be POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bb6bf RET */
}
__attribute__((noinline)) void fn_009bb6c0(X86 *RECOMP_CTX c) {
    {   /* 009bb6c0 PUSH 0x42c80000 */
        uint32_t v_ = 0x42c80000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009bb6c5 PUSH 0xa27f9c */
        uint32_t v_ = 0xa27f9cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae28d0u;  /* 009bb6ca MOV ECX,0xae28d0 */
    {   /* 009bb6cf CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bb6d4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9bb6cfu; recomp_jump(c, 0x9bb6d4u); return;
}
__attribute__((noinline)) void fn_009bb6d4(X86 *RECOMP_CTX c) {
    {   /* 009bb6d4 PUSH 0x9e8260 */
        uint32_t v_ = 0x9e8260u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009bb6d9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9bb6deu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9bb6d9u; recomp_jump(c, 0x9bb6deu); return;
}
__attribute__((noinline)) void fn_009bb6de(X86 *RECOMP_CTX c) {
    {   /* 009bb6de POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bb6df RET */
}
__attribute__((noinline)) void fn_009bb6e0(X86 *RECOMP_CTX c) {
    {   /* 009bb6e0 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009bb6e5 PUSH 0xa27fac */
        uint32_t v_ = 0xa27facu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae2898u;  /* 009bb6ea MOV ECX,0xae2898 */
    {   /* 009bb6ef CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bb6f4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9bb6efu; recomp_jump(c, 0x9bb6f4u); return;
}
__attribute__((noinline)) void fn_009bb6f4(X86 *RECOMP_CTX c) {
    {   /* 009bb6f4 PUSH 0x9e8270 */
        uint32_t v_ = 0x9e8270u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009bb6f9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9bb6feu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9bb6f9u; recomp_jump(c, 0x9bb6feu); return;
}
__attribute__((noinline)) void fn_009bb6fe(X86 *RECOMP_CTX c) {
    {   /* 009bb6fe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bb6ff RET */
}
__attribute__((noinline)) void fn_009bb700(X86 *RECOMP_CTX c) {
    {   /* 009bb700 PUSH 0x42f00000 */
        uint32_t v_ = 0x42f00000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009bb705 PUSH 0xa27fbc */
        uint32_t v_ = 0xa27fbcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae28e0u;  /* 009bb70a MOV ECX,0xae28e0 */
    {   /* 009bb70f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bb714u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9bb70fu; recomp_jump(c, 0x9bb714u); return;
}
__attribute__((noinline)) void fn_009bb714(X86 *RECOMP_CTX c) {
    {   /* 009bb714 PUSH 0x9e8280 */
        uint32_t v_ = 0x9e8280u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009bb719 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9bb71eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9bb719u; recomp_jump(c, 0x9bb71eu); return;
}
__attribute__((noinline)) void fn_009bb71e(X86 *RECOMP_CTX c) {
    {   /* 009bb71e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bb71f RET */
}
__attribute__((noinline)) void fn_009bb720(X86 *RECOMP_CTX c) {
    {   /* 009bb720 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bb725u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9bb720u; recomp_jump(c, 0x9bb725u); return;
}
__attribute__((noinline)) void fn_009bb725(X86 *RECOMP_CTX c) {
    wr32(0xae2940u, (uint32_t)(c->r[0]));  /* 009bb725 MOV dword ptr [0xae2940],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bb72a RET */
}
__attribute__((noinline)) void fn_009bb730(X86 *RECOMP_CTX c) {
    {   /* 009bb730 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bb735u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9bb730u; recomp_jump(c, 0x9bb735u); return;
}
__attribute__((noinline)) void fn_009bb735(X86 *RECOMP_CTX c) {
    wr32(0xae2924u, (uint32_t)(c->r[0]));  /* 009bb735 MOV dword ptr [0xae2924],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bb73a RET */
}
__attribute__((noinline)) void fn_009bb740(X86 *RECOMP_CTX c) {
    {   /* 009bb740 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bb745u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9bb740u; recomp_jump(c, 0x9bb745u); return;
}
__attribute__((noinline)) void fn_009bb745(X86 *RECOMP_CTX c) {
    wr32(0xae293cu, (uint32_t)(c->r[0]));  /* 009bb745 MOV dword ptr [0xae293c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bb74a RET */
}
__attribute__((noinline)) void fn_009bb750(X86 *RECOMP_CTX c) {
    {   /* 009bb750 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bb755u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9bb750u; recomp_jump(c, 0x9bb755u); return;
}
__attribute__((noinline)) void fn_009bb755(X86 *RECOMP_CTX c) {
    wr32(0xae296cu, (uint32_t)(c->r[0]));  /* 009bb755 MOV dword ptr [0xae296c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bb75a RET */
}
__attribute__((noinline)) void fn_009bb760(X86 *RECOMP_CTX c) {
    {   /* 009bb760 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bb765u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9bb760u; recomp_jump(c, 0x9bb765u); return;
}
__attribute__((noinline)) void fn_009bb765(X86 *RECOMP_CTX c) {
    wr32(0xae2948u, (uint32_t)(c->r[0]));  /* 009bb765 MOV dword ptr [0xae2948],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bb76a RET */
}
__attribute__((noinline)) void fn_009bb770(X86 *RECOMP_CTX c) {
    {   /* 009bb770 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bb775u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9bb770u; recomp_jump(c, 0x9bb775u); return;
}
__attribute__((noinline)) void fn_009bb775(X86 *RECOMP_CTX c) {
    wr32(0xae2920u, (uint32_t)(c->r[0]));  /* 009bb775 MOV dword ptr [0xae2920],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bb77a RET */
}
__attribute__((noinline)) void fn_009bb780(X86 *RECOMP_CTX c) {
    {   /* 009bb780 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bb785u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9bb780u; recomp_jump(c, 0x9bb785u); return;
}
__attribute__((noinline)) void fn_009bb785(X86 *RECOMP_CTX c) {
    wr32(0xae2978u, (uint32_t)(c->r[0]));  /* 009bb785 MOV dword ptr [0xae2978],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bb78a RET */
}
__attribute__((noinline)) void fn_009bb790(X86 *RECOMP_CTX c) {
    {   /* 009bb790 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bb795u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9bb790u; recomp_jump(c, 0x9bb795u); return;
}
__attribute__((noinline)) void fn_009bb795(X86 *RECOMP_CTX c) {
    wr32(0xae292cu, (uint32_t)(c->r[0]));  /* 009bb795 MOV dword ptr [0xae292c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bb79a RET */
}
__attribute__((noinline)) void fn_009bb7a0(X86 *RECOMP_CTX c) {
    {   /* 009bb7a0 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bb7a5u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9bb7a0u; recomp_jump(c, 0x9bb7a5u); return;
}
__attribute__((noinline)) void fn_009bb7a5(X86 *RECOMP_CTX c) {
    wr32(0xae2934u, (uint32_t)(c->r[0]));  /* 009bb7a5 MOV dword ptr [0xae2934],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bb7aa RET */
}
__attribute__((noinline)) void fn_009bb7b0(X86 *RECOMP_CTX c) {
    {   /* 009bb7b0 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bb7b5u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9bb7b0u; recomp_jump(c, 0x9bb7b5u); return;
}
__attribute__((noinline)) void fn_009bb7b5(X86 *RECOMP_CTX c) {
    wr32(0xae297cu, (uint32_t)(c->r[0]));  /* 009bb7b5 MOV dword ptr [0xae297c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bb7ba RET */
}
__attribute__((noinline)) void fn_009bb7c0(X86 *RECOMP_CTX c) {
    {   /* 009bb7c0 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bb7c5u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9bb7c0u; recomp_jump(c, 0x9bb7c5u); return;
}
__attribute__((noinline)) void fn_009bb7c5(X86 *RECOMP_CTX c) {
    wr32(0xae2964u, (uint32_t)(c->r[0]));  /* 009bb7c5 MOV dword ptr [0xae2964],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bb7ca RET */
}
__attribute__((noinline)) void fn_009bb7d0(X86 *RECOMP_CTX c) {
    {   /* 009bb7d0 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bb7d5u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9bb7d0u; recomp_jump(c, 0x9bb7d5u); return;
}
__attribute__((noinline)) void fn_009bb7d5(X86 *RECOMP_CTX c) {
    wr32(0xae2930u, (uint32_t)(c->r[0]));  /* 009bb7d5 MOV dword ptr [0xae2930],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bb7da RET */
}
__attribute__((noinline)) void fn_009bb7e0(X86 *RECOMP_CTX c) {
    {   /* 009bb7e0 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bb7e5u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9bb7e0u; recomp_jump(c, 0x9bb7e5u); return;
}
__attribute__((noinline)) void fn_009bb7e5(X86 *RECOMP_CTX c) {
    wr32(0xae2974u, (uint32_t)(c->r[0]));  /* 009bb7e5 MOV dword ptr [0xae2974],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bb7ea RET */
}
__attribute__((noinline)) void fn_009bb7f0(X86 *RECOMP_CTX c) {
    {   /* 009bb7f0 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bb7f5u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9bb7f0u; recomp_jump(c, 0x9bb7f5u); return;
}
__attribute__((noinline)) void fn_009bb7f5(X86 *RECOMP_CTX c) {
    wr32(0xae2928u, (uint32_t)(c->r[0]));  /* 009bb7f5 MOV dword ptr [0xae2928],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bb7fa RET */
}
__attribute__((noinline)) void fn_009bb800(X86 *RECOMP_CTX c) {
    {   /* 009bb800 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bb805u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9bb800u; recomp_jump(c, 0x9bb805u); return;
}
__attribute__((noinline)) void fn_009bb805(X86 *RECOMP_CTX c) {
    wr32(0xae2944u, (uint32_t)(c->r[0]));  /* 009bb805 MOV dword ptr [0xae2944],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bb80a RET */
}
__attribute__((noinline)) void fn_009bb810(X86 *RECOMP_CTX c) {
    {   /* 009bb810 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bb815u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9bb810u; recomp_jump(c, 0x9bb815u); return;
}
__attribute__((noinline)) void fn_009bb815(X86 *RECOMP_CTX c) {
    wr32(0xae2954u, (uint32_t)(c->r[0]));  /* 009bb815 MOV dword ptr [0xae2954],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bb81a RET */
}
__attribute__((noinline)) void fn_009bb820(X86 *RECOMP_CTX c) {
    {   /* 009bb820 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bb825u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9bb820u; recomp_jump(c, 0x9bb825u); return;
}
__attribute__((noinline)) void fn_009bb825(X86 *RECOMP_CTX c) {
    wr32(0xae2950u, (uint32_t)(c->r[0]));  /* 009bb825 MOV dword ptr [0xae2950],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bb82a RET */
}
__attribute__((noinline)) void fn_009bb830(X86 *RECOMP_CTX c) {
    {   /* 009bb830 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bb835u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9bb830u; recomp_jump(c, 0x9bb835u); return;
}
__attribute__((noinline)) void fn_009bb835(X86 *RECOMP_CTX c) {
    wr32(0xae2960u, (uint32_t)(c->r[0]));  /* 009bb835 MOV dword ptr [0xae2960],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bb83a RET */
}
__attribute__((noinline)) void fn_009bb840(X86 *RECOMP_CTX c) {
    {   /* 009bb840 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bb845u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9bb840u; recomp_jump(c, 0x9bb845u); return;
}
__attribute__((noinline)) void fn_009bb845(X86 *RECOMP_CTX c) {
    wr32(0xae294cu, (uint32_t)(c->r[0]));  /* 009bb845 MOV dword ptr [0xae294c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bb84a RET */
}
__attribute__((noinline)) void fn_009bb850(X86 *RECOMP_CTX c) {
    {   /* 009bb850 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bb855u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9bb850u; recomp_jump(c, 0x9bb855u); return;
}
__attribute__((noinline)) void fn_009bb855(X86 *RECOMP_CTX c) {
    wr32(0xae2938u, (uint32_t)(c->r[0]));  /* 009bb855 MOV dword ptr [0xae2938],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bb85a RET */
}
__attribute__((noinline)) void fn_009bb860(X86 *RECOMP_CTX c) {
    {   /* 009bb860 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bb865u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9bb860u; recomp_jump(c, 0x9bb865u); return;
}
__attribute__((noinline)) void fn_009bb865(X86 *RECOMP_CTX c) {
    wr32(0xae2968u, (uint32_t)(c->r[0]));  /* 009bb865 MOV dword ptr [0xae2968],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bb86a RET */
}
__attribute__((noinline)) void fn_009bb870(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae2970u;  /* 009bb870 MOV ECX,0xae2970 */
    c->eip = 0x9bb875u; recomp_jump(c, 0x6f0c20u); return;  /* 009bb875 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009bb880(X86 *RECOMP_CTX c) {
    {   /* 009bb880 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009bb885 PUSH 0xa282bc */
        uint32_t v_ = 0xa282bcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae2958u;  /* 009bb88a MOV ECX,0xae2958 */
    {   /* 009bb88f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bb894u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9bb88fu; recomp_jump(c, 0x9bb894u); return;
}
__attribute__((noinline)) void fn_009bb894(X86 *RECOMP_CTX c) {
    {   /* 009bb894 PUSH 0x9e8290 */
        uint32_t v_ = 0x9e8290u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009bb899 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9bb89eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9bb899u; recomp_jump(c, 0x9bb89eu); return;
}
__attribute__((noinline)) void fn_009bb89e(X86 *RECOMP_CTX c) {
    {   /* 009bb89e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bb89f RET */
}
__attribute__((noinline)) void fn_009bb8a0(X86 *RECOMP_CTX c) {
    {   /* 009bb8a0 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bb8a5u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9bb8a0u; recomp_jump(c, 0x9bb8a5u); return;
}
__attribute__((noinline)) void fn_009bb8a5(X86 *RECOMP_CTX c) {
    wr32(0xae29a0u, (uint32_t)(c->r[0]));  /* 009bb8a5 MOV dword ptr [0xae29a0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bb8aa RET */
}
__attribute__((noinline)) void fn_009bb8b0(X86 *RECOMP_CTX c) {
    {   /* 009bb8b0 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bb8b5u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9bb8b0u; recomp_jump(c, 0x9bb8b5u); return;
}
__attribute__((noinline)) void fn_009bb8b5(X86 *RECOMP_CTX c) {
    wr32(0xae2984u, (uint32_t)(c->r[0]));  /* 009bb8b5 MOV dword ptr [0xae2984],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bb8ba RET */
}
__attribute__((noinline)) void fn_009bb8c0(X86 *RECOMP_CTX c) {
    {   /* 009bb8c0 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bb8c5u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9bb8c0u; recomp_jump(c, 0x9bb8c5u); return;
}
__attribute__((noinline)) void fn_009bb8c5(X86 *RECOMP_CTX c) {
    wr32(0xae299cu, (uint32_t)(c->r[0]));  /* 009bb8c5 MOV dword ptr [0xae299c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bb8ca RET */
}
__attribute__((noinline)) void fn_009bb8d0(X86 *RECOMP_CTX c) {
    {   /* 009bb8d0 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bb8d5u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9bb8d0u; recomp_jump(c, 0x9bb8d5u); return;
}
__attribute__((noinline)) void fn_009bb8d5(X86 *RECOMP_CTX c) {
    wr32(0xae29c4u, (uint32_t)(c->r[0]));  /* 009bb8d5 MOV dword ptr [0xae29c4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bb8da RET */
}
__attribute__((noinline)) void fn_009bb8e0(X86 *RECOMP_CTX c) {
    {   /* 009bb8e0 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bb8e5u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9bb8e0u; recomp_jump(c, 0x9bb8e5u); return;
}
__attribute__((noinline)) void fn_009bb8e5(X86 *RECOMP_CTX c) {
    wr32(0xae29a8u, (uint32_t)(c->r[0]));  /* 009bb8e5 MOV dword ptr [0xae29a8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bb8ea RET */
}
__attribute__((noinline)) void fn_009bb8f0(X86 *RECOMP_CTX c) {
    {   /* 009bb8f0 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bb8f5u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9bb8f0u; recomp_jump(c, 0x9bb8f5u); return;
}
__attribute__((noinline)) void fn_009bb8f5(X86 *RECOMP_CTX c) {
    wr32(0xae2980u, (uint32_t)(c->r[0]));  /* 009bb8f5 MOV dword ptr [0xae2980],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bb8fa RET */
}
__attribute__((noinline)) void fn_009bb900(X86 *RECOMP_CTX c) {
    {   /* 009bb900 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bb905u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9bb900u; recomp_jump(c, 0x9bb905u); return;
}
__attribute__((noinline)) void fn_009bb905(X86 *RECOMP_CTX c) {
    wr32(0xae29d0u, (uint32_t)(c->r[0]));  /* 009bb905 MOV dword ptr [0xae29d0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bb90a RET */
}
__attribute__((noinline)) void fn_009bb910(X86 *RECOMP_CTX c) {
    {   /* 009bb910 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bb915u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9bb910u; recomp_jump(c, 0x9bb915u); return;
}
__attribute__((noinline)) void fn_009bb915(X86 *RECOMP_CTX c) {
    wr32(0xae298cu, (uint32_t)(c->r[0]));  /* 009bb915 MOV dword ptr [0xae298c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bb91a RET */
}
__attribute__((noinline)) void fn_009bb920(X86 *RECOMP_CTX c) {
    {   /* 009bb920 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bb925u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9bb920u; recomp_jump(c, 0x9bb925u); return;
}
__attribute__((noinline)) void fn_009bb925(X86 *RECOMP_CTX c) {
    wr32(0xae2994u, (uint32_t)(c->r[0]));  /* 009bb925 MOV dword ptr [0xae2994],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bb92a RET */
}
__attribute__((noinline)) void fn_009bb930(X86 *RECOMP_CTX c) {
    {   /* 009bb930 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bb935u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9bb930u; recomp_jump(c, 0x9bb935u); return;
}
__attribute__((noinline)) void fn_009bb935(X86 *RECOMP_CTX c) {
    wr32(0xae29d4u, (uint32_t)(c->r[0]));  /* 009bb935 MOV dword ptr [0xae29d4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bb93a RET */
}
__attribute__((noinline)) void fn_009bb940(X86 *RECOMP_CTX c) {
    {   /* 009bb940 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bb945u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9bb940u; recomp_jump(c, 0x9bb945u); return;
}
__attribute__((noinline)) void fn_009bb945(X86 *RECOMP_CTX c) {
    wr32(0xae29bcu, (uint32_t)(c->r[0]));  /* 009bb945 MOV dword ptr [0xae29bc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bb94a RET */
}
__attribute__((noinline)) void fn_009bb950(X86 *RECOMP_CTX c) {
    {   /* 009bb950 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bb955u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9bb950u; recomp_jump(c, 0x9bb955u); return;
}
__attribute__((noinline)) void fn_009bb955(X86 *RECOMP_CTX c) {
    wr32(0xae2990u, (uint32_t)(c->r[0]));  /* 009bb955 MOV dword ptr [0xae2990],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bb95a RET */
}
__attribute__((noinline)) void fn_009bb960(X86 *RECOMP_CTX c) {
    {   /* 009bb960 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bb965u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9bb960u; recomp_jump(c, 0x9bb965u); return;
}
__attribute__((noinline)) void fn_009bb965(X86 *RECOMP_CTX c) {
    wr32(0xae29ccu, (uint32_t)(c->r[0]));  /* 009bb965 MOV dword ptr [0xae29cc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bb96a RET */
}
__attribute__((noinline)) void fn_009bb970(X86 *RECOMP_CTX c) {
    {   /* 009bb970 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bb975u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9bb970u; recomp_jump(c, 0x9bb975u); return;
}
__attribute__((noinline)) void fn_009bb975(X86 *RECOMP_CTX c) {
    wr32(0xae2988u, (uint32_t)(c->r[0]));  /* 009bb975 MOV dword ptr [0xae2988],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bb97a RET */
}
__attribute__((noinline)) void fn_009bb980(X86 *RECOMP_CTX c) {
    {   /* 009bb980 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bb985u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9bb980u; recomp_jump(c, 0x9bb985u); return;
}
__attribute__((noinline)) void fn_009bb985(X86 *RECOMP_CTX c) {
    wr32(0xae29a4u, (uint32_t)(c->r[0]));  /* 009bb985 MOV dword ptr [0xae29a4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bb98a RET */
}
__attribute__((noinline)) void fn_009bb990(X86 *RECOMP_CTX c) {
    {   /* 009bb990 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bb995u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9bb990u; recomp_jump(c, 0x9bb995u); return;
}
__attribute__((noinline)) void fn_009bb995(X86 *RECOMP_CTX c) {
    wr32(0xae29b4u, (uint32_t)(c->r[0]));  /* 009bb995 MOV dword ptr [0xae29b4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bb99a RET */
}
__attribute__((noinline)) void fn_009bb9a0(X86 *RECOMP_CTX c) {
    {   /* 009bb9a0 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bb9a5u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9bb9a0u; recomp_jump(c, 0x9bb9a5u); return;
}
__attribute__((noinline)) void fn_009bb9a5(X86 *RECOMP_CTX c) {
    wr32(0xae29b0u, (uint32_t)(c->r[0]));  /* 009bb9a5 MOV dword ptr [0xae29b0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bb9aa RET */
}
__attribute__((noinline)) void fn_009bb9b0(X86 *RECOMP_CTX c) {
    {   /* 009bb9b0 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bb9b5u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9bb9b0u; recomp_jump(c, 0x9bb9b5u); return;
}
__attribute__((noinline)) void fn_009bb9b5(X86 *RECOMP_CTX c) {
    wr32(0xae29b8u, (uint32_t)(c->r[0]));  /* 009bb9b5 MOV dword ptr [0xae29b8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bb9ba RET */
}
__attribute__((noinline)) void fn_009bb9c0(X86 *RECOMP_CTX c) {
    {   /* 009bb9c0 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bb9c5u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9bb9c0u; recomp_jump(c, 0x9bb9c5u); return;
}
__attribute__((noinline)) void fn_009bb9c5(X86 *RECOMP_CTX c) {
    wr32(0xae29acu, (uint32_t)(c->r[0]));  /* 009bb9c5 MOV dword ptr [0xae29ac],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bb9ca RET */
}
__attribute__((noinline)) void fn_009bb9d0(X86 *RECOMP_CTX c) {
    {   /* 009bb9d0 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bb9d5u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9bb9d0u; recomp_jump(c, 0x9bb9d5u); return;
}
__attribute__((noinline)) void fn_009bb9d5(X86 *RECOMP_CTX c) {
    wr32(0xae2998u, (uint32_t)(c->r[0]));  /* 009bb9d5 MOV dword ptr [0xae2998],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bb9da RET */
}
__attribute__((noinline)) void fn_009bb9e0(X86 *RECOMP_CTX c) {
    {   /* 009bb9e0 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bb9e5u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9bb9e0u; recomp_jump(c, 0x9bb9e5u); return;
}
__attribute__((noinline)) void fn_009bb9e5(X86 *RECOMP_CTX c) {
    wr32(0xae29c0u, (uint32_t)(c->r[0]));  /* 009bb9e5 MOV dword ptr [0xae29c0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bb9ea RET */
}
__attribute__((noinline)) void fn_009bb9f0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae29c8u;  /* 009bb9f0 MOV ECX,0xae29c8 */
    c->eip = 0x9bb9f5u; recomp_jump(c, 0x6f0c20u); return;  /* 009bb9f5 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009bba00(X86 *RECOMP_CTX c) {
    {   /* 009bba00 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bba05u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9bba00u; recomp_jump(c, 0x9bba05u); return;
}
__attribute__((noinline)) void fn_009bba05(X86 *RECOMP_CTX c) {
    wr32(0xae2a5cu, (uint32_t)(c->r[0]));  /* 009bba05 MOV dword ptr [0xae2a5c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bba0a RET */
}
__attribute__((noinline)) void fn_009bba10(X86 *RECOMP_CTX c) {
    {   /* 009bba10 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bba15u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9bba10u; recomp_jump(c, 0x9bba15u); return;
}
__attribute__((noinline)) void fn_009bba15(X86 *RECOMP_CTX c) {
    wr32(0xae2a40u, (uint32_t)(c->r[0]));  /* 009bba15 MOV dword ptr [0xae2a40],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bba1a RET */
}
__attribute__((noinline)) void fn_009bba20(X86 *RECOMP_CTX c) {
    {   /* 009bba20 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bba25u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9bba20u; recomp_jump(c, 0x9bba25u); return;
}
__attribute__((noinline)) void fn_009bba25(X86 *RECOMP_CTX c) {
    wr32(0xae2a58u, (uint32_t)(c->r[0]));  /* 009bba25 MOV dword ptr [0xae2a58],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bba2a RET */
}
__attribute__((noinline)) void fn_009bba30(X86 *RECOMP_CTX c) {
    {   /* 009bba30 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bba35u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9bba30u; recomp_jump(c, 0x9bba35u); return;
}
__attribute__((noinline)) void fn_009bba35(X86 *RECOMP_CTX c) {
    wr32(0xae2a80u, (uint32_t)(c->r[0]));  /* 009bba35 MOV dword ptr [0xae2a80],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bba3a RET */
}
__attribute__((noinline)) void fn_009bba40(X86 *RECOMP_CTX c) {
    {   /* 009bba40 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bba45u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9bba40u; recomp_jump(c, 0x9bba45u); return;
}
__attribute__((noinline)) void fn_009bba45(X86 *RECOMP_CTX c) {
    wr32(0xae2a64u, (uint32_t)(c->r[0]));  /* 009bba45 MOV dword ptr [0xae2a64],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bba4a RET */
}
__attribute__((noinline)) void fn_009bba50(X86 *RECOMP_CTX c) {
    {   /* 009bba50 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bba55u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9bba50u; recomp_jump(c, 0x9bba55u); return;
}
__attribute__((noinline)) void fn_009bba55(X86 *RECOMP_CTX c) {
    wr32(0xae2a3cu, (uint32_t)(c->r[0]));  /* 009bba55 MOV dword ptr [0xae2a3c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bba5a RET */
}
__attribute__((noinline)) void fn_009bba60(X86 *RECOMP_CTX c) {
    {   /* 009bba60 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bba65u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9bba60u; recomp_jump(c, 0x9bba65u); return;
}
__attribute__((noinline)) void fn_009bba65(X86 *RECOMP_CTX c) {
    wr32(0xae2a8cu, (uint32_t)(c->r[0]));  /* 009bba65 MOV dword ptr [0xae2a8c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bba6a RET */
}
__attribute__((noinline)) void fn_009bba70(X86 *RECOMP_CTX c) {
    {   /* 009bba70 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bba75u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9bba70u; recomp_jump(c, 0x9bba75u); return;
}
__attribute__((noinline)) void fn_009bba75(X86 *RECOMP_CTX c) {
    wr32(0xae2a48u, (uint32_t)(c->r[0]));  /* 009bba75 MOV dword ptr [0xae2a48],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bba7a RET */
}
__attribute__((noinline)) void fn_009bba80(X86 *RECOMP_CTX c) {
    {   /* 009bba80 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bba85u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9bba80u; recomp_jump(c, 0x9bba85u); return;
}
__attribute__((noinline)) void fn_009bba85(X86 *RECOMP_CTX c) {
    wr32(0xae2a50u, (uint32_t)(c->r[0]));  /* 009bba85 MOV dword ptr [0xae2a50],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bba8a RET */
}
__attribute__((noinline)) void fn_009bba90(X86 *RECOMP_CTX c) {
    {   /* 009bba90 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bba95u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9bba90u; recomp_jump(c, 0x9bba95u); return;
}
__attribute__((noinline)) void fn_009bba95(X86 *RECOMP_CTX c) {
    wr32(0xae2a90u, (uint32_t)(c->r[0]));  /* 009bba95 MOV dword ptr [0xae2a90],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bba9a RET */
}
__attribute__((noinline)) void fn_009bbaa0(X86 *RECOMP_CTX c) {
    {   /* 009bbaa0 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bbaa5u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9bbaa0u; recomp_jump(c, 0x9bbaa5u); return;
}
__attribute__((noinline)) void fn_009bbaa5(X86 *RECOMP_CTX c) {
    wr32(0xae2a78u, (uint32_t)(c->r[0]));  /* 009bbaa5 MOV dword ptr [0xae2a78],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bbaaa RET */
}
__attribute__((noinline)) void fn_009bbab0(X86 *RECOMP_CTX c) {
    {   /* 009bbab0 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bbab5u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9bbab0u; recomp_jump(c, 0x9bbab5u); return;
}
__attribute__((noinline)) void fn_009bbab5(X86 *RECOMP_CTX c) {
    wr32(0xae2a4cu, (uint32_t)(c->r[0]));  /* 009bbab5 MOV dword ptr [0xae2a4c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bbaba RET */
}
__attribute__((noinline)) void fn_009bbac0(X86 *RECOMP_CTX c) {
    {   /* 009bbac0 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bbac5u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9bbac0u; recomp_jump(c, 0x9bbac5u); return;
}
__attribute__((noinline)) void fn_009bbac5(X86 *RECOMP_CTX c) {
    wr32(0xae2a88u, (uint32_t)(c->r[0]));  /* 009bbac5 MOV dword ptr [0xae2a88],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bbaca RET */
}
__attribute__((noinline)) void fn_009bbad0(X86 *RECOMP_CTX c) {
    {   /* 009bbad0 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bbad5u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9bbad0u; recomp_jump(c, 0x9bbad5u); return;
}
__attribute__((noinline)) void fn_009bbad5(X86 *RECOMP_CTX c) {
    wr32(0xae2a44u, (uint32_t)(c->r[0]));  /* 009bbad5 MOV dword ptr [0xae2a44],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bbada RET */
}
__attribute__((noinline)) void fn_009bbae0(X86 *RECOMP_CTX c) {
    {   /* 009bbae0 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bbae5u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9bbae0u; recomp_jump(c, 0x9bbae5u); return;
}
__attribute__((noinline)) void fn_009bbae5(X86 *RECOMP_CTX c) {
    wr32(0xae2a60u, (uint32_t)(c->r[0]));  /* 009bbae5 MOV dword ptr [0xae2a60],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bbaea RET */
}
__attribute__((noinline)) void fn_009bbaf0(X86 *RECOMP_CTX c) {
    {   /* 009bbaf0 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bbaf5u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9bbaf0u; recomp_jump(c, 0x9bbaf5u); return;
}
__attribute__((noinline)) void fn_009bbaf5(X86 *RECOMP_CTX c) {
    wr32(0xae2a70u, (uint32_t)(c->r[0]));  /* 009bbaf5 MOV dword ptr [0xae2a70],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bbafa RET */
}
__attribute__((noinline)) void fn_009bbb00(X86 *RECOMP_CTX c) {
    {   /* 009bbb00 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bbb05u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9bbb00u; recomp_jump(c, 0x9bbb05u); return;
}
__attribute__((noinline)) void fn_009bbb05(X86 *RECOMP_CTX c) {
    wr32(0xae2a6cu, (uint32_t)(c->r[0]));  /* 009bbb05 MOV dword ptr [0xae2a6c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bbb0a RET */
}
__attribute__((noinline)) void fn_009bbb10(X86 *RECOMP_CTX c) {
    {   /* 009bbb10 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bbb15u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9bbb10u; recomp_jump(c, 0x9bbb15u); return;
}
__attribute__((noinline)) void fn_009bbb15(X86 *RECOMP_CTX c) {
    wr32(0xae2a74u, (uint32_t)(c->r[0]));  /* 009bbb15 MOV dword ptr [0xae2a74],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bbb1a RET */
}
__attribute__((noinline)) void fn_009bbb20(X86 *RECOMP_CTX c) {
    {   /* 009bbb20 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bbb25u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9bbb20u; recomp_jump(c, 0x9bbb25u); return;
}
__attribute__((noinline)) void fn_009bbb25(X86 *RECOMP_CTX c) {
    wr32(0xae2a68u, (uint32_t)(c->r[0]));  /* 009bbb25 MOV dword ptr [0xae2a68],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bbb2a RET */
}
__attribute__((noinline)) void fn_009bbb30(X86 *RECOMP_CTX c) {
    {   /* 009bbb30 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bbb35u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9bbb30u; recomp_jump(c, 0x9bbb35u); return;
}
__attribute__((noinline)) void fn_009bbb35(X86 *RECOMP_CTX c) {
    wr32(0xae2a54u, (uint32_t)(c->r[0]));  /* 009bbb35 MOV dword ptr [0xae2a54],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bbb3a RET */
}
__attribute__((noinline)) void fn_009bbb40(X86 *RECOMP_CTX c) {
    {   /* 009bbb40 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bbb45u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9bbb40u; recomp_jump(c, 0x9bbb45u); return;
}
__attribute__((noinline)) void fn_009bbb45(X86 *RECOMP_CTX c) {
    wr32(0xae2a7cu, (uint32_t)(c->r[0]));  /* 009bbb45 MOV dword ptr [0xae2a7c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bbb4a RET */
}
__attribute__((noinline)) void fn_009bbb50(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae2a84u;  /* 009bbb50 MOV ECX,0xae2a84 */
    c->eip = 0x9bbb55u; recomp_jump(c, 0x6f0c20u); return;  /* 009bbb55 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009bbb60(X86 *RECOMP_CTX c) {
    {   /* 009bbb60 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bbb65u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9bbb60u; recomp_jump(c, 0x9bbb65u); return;
}
__attribute__((noinline)) void fn_009bbb65(X86 *RECOMP_CTX c) {
    wr32(0xae2ab8u, (uint32_t)(c->r[0]));  /* 009bbb65 MOV dword ptr [0xae2ab8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bbb6a RET */
}
__attribute__((noinline)) void fn_009bbb70(X86 *RECOMP_CTX c) {
    {   /* 009bbb70 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bbb75u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9bbb70u; recomp_jump(c, 0x9bbb75u); return;
}
__attribute__((noinline)) void fn_009bbb75(X86 *RECOMP_CTX c) {
    wr32(0xae2a9cu, (uint32_t)(c->r[0]));  /* 009bbb75 MOV dword ptr [0xae2a9c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bbb7a RET */
}
__attribute__((noinline)) void fn_009bbb80(X86 *RECOMP_CTX c) {
    {   /* 009bbb80 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bbb85u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9bbb80u; recomp_jump(c, 0x9bbb85u); return;
}
__attribute__((noinline)) void fn_009bbb85(X86 *RECOMP_CTX c) {
    wr32(0xae2ab4u, (uint32_t)(c->r[0]));  /* 009bbb85 MOV dword ptr [0xae2ab4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bbb8a RET */
}
__attribute__((noinline)) void fn_009bbb90(X86 *RECOMP_CTX c) {
    {   /* 009bbb90 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bbb95u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9bbb90u; recomp_jump(c, 0x9bbb95u); return;
}
__attribute__((noinline)) void fn_009bbb95(X86 *RECOMP_CTX c) {
    wr32(0xae2adcu, (uint32_t)(c->r[0]));  /* 009bbb95 MOV dword ptr [0xae2adc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bbb9a RET */
}
__attribute__((noinline)) void fn_009bbba0(X86 *RECOMP_CTX c) {
    {   /* 009bbba0 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bbba5u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9bbba0u; recomp_jump(c, 0x9bbba5u); return;
}
__attribute__((noinline)) void fn_009bbba5(X86 *RECOMP_CTX c) {
    wr32(0xae2ac0u, (uint32_t)(c->r[0]));  /* 009bbba5 MOV dword ptr [0xae2ac0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bbbaa RET */
}
__attribute__((noinline)) void fn_009bbbb0(X86 *RECOMP_CTX c) {
    {   /* 009bbbb0 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bbbb5u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9bbbb0u; recomp_jump(c, 0x9bbbb5u); return;
}
__attribute__((noinline)) void fn_009bbbb5(X86 *RECOMP_CTX c) {
    wr32(0xae2a98u, (uint32_t)(c->r[0]));  /* 009bbbb5 MOV dword ptr [0xae2a98],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bbbba RET */
}
__attribute__((noinline)) void fn_009bbbc0(X86 *RECOMP_CTX c) {
    {   /* 009bbbc0 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bbbc5u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9bbbc0u; recomp_jump(c, 0x9bbbc5u); return;
}
__attribute__((noinline)) void fn_009bbbc5(X86 *RECOMP_CTX c) {
    wr32(0xae2ae8u, (uint32_t)(c->r[0]));  /* 009bbbc5 MOV dword ptr [0xae2ae8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bbbca RET */
}
__attribute__((noinline)) void fn_009bbbd0(X86 *RECOMP_CTX c) {
    {   /* 009bbbd0 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bbbd5u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9bbbd0u; recomp_jump(c, 0x9bbbd5u); return;
}
__attribute__((noinline)) void fn_009bbbd5(X86 *RECOMP_CTX c) {
    wr32(0xae2aa4u, (uint32_t)(c->r[0]));  /* 009bbbd5 MOV dword ptr [0xae2aa4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bbbda RET */
}
__attribute__((noinline)) void fn_009bbbe0(X86 *RECOMP_CTX c) {
    {   /* 009bbbe0 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bbbe5u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9bbbe0u; recomp_jump(c, 0x9bbbe5u); return;
}
__attribute__((noinline)) void fn_009bbbe5(X86 *RECOMP_CTX c) {
    wr32(0xae2aacu, (uint32_t)(c->r[0]));  /* 009bbbe5 MOV dword ptr [0xae2aac],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bbbea RET */
}
__attribute__((noinline)) void fn_009bbbf0(X86 *RECOMP_CTX c) {
    {   /* 009bbbf0 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bbbf5u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9bbbf0u; recomp_jump(c, 0x9bbbf5u); return;
}
__attribute__((noinline)) void fn_009bbbf5(X86 *RECOMP_CTX c) {
    wr32(0xae2aecu, (uint32_t)(c->r[0]));  /* 009bbbf5 MOV dword ptr [0xae2aec],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bbbfa RET */
}
__attribute__((noinline)) void fn_009bbc00(X86 *RECOMP_CTX c) {
    {   /* 009bbc00 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bbc05u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9bbc00u; recomp_jump(c, 0x9bbc05u); return;
}
__attribute__((noinline)) void fn_009bbc05(X86 *RECOMP_CTX c) {
    wr32(0xae2ad4u, (uint32_t)(c->r[0]));  /* 009bbc05 MOV dword ptr [0xae2ad4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bbc0a RET */
}
__attribute__((noinline)) void fn_009bbc10(X86 *RECOMP_CTX c) {
    {   /* 009bbc10 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bbc15u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9bbc10u; recomp_jump(c, 0x9bbc15u); return;
}
__attribute__((noinline)) void fn_009bbc15(X86 *RECOMP_CTX c) {
    wr32(0xae2aa8u, (uint32_t)(c->r[0]));  /* 009bbc15 MOV dword ptr [0xae2aa8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bbc1a RET */
}
__attribute__((noinline)) void fn_009bbc20(X86 *RECOMP_CTX c) {
    {   /* 009bbc20 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bbc25u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9bbc20u; recomp_jump(c, 0x9bbc25u); return;
}
__attribute__((noinline)) void fn_009bbc25(X86 *RECOMP_CTX c) {
    wr32(0xae2ae4u, (uint32_t)(c->r[0]));  /* 009bbc25 MOV dword ptr [0xae2ae4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bbc2a RET */
}
__attribute__((noinline)) void fn_009bbc30(X86 *RECOMP_CTX c) {
    {   /* 009bbc30 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bbc35u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9bbc30u; recomp_jump(c, 0x9bbc35u); return;
}
__attribute__((noinline)) void fn_009bbc35(X86 *RECOMP_CTX c) {
    wr32(0xae2aa0u, (uint32_t)(c->r[0]));  /* 009bbc35 MOV dword ptr [0xae2aa0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bbc3a RET */
}
__attribute__((noinline)) void fn_009bbc40(X86 *RECOMP_CTX c) {
    {   /* 009bbc40 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bbc45u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9bbc40u; recomp_jump(c, 0x9bbc45u); return;
}
__attribute__((noinline)) void fn_009bbc45(X86 *RECOMP_CTX c) {
    wr32(0xae2abcu, (uint32_t)(c->r[0]));  /* 009bbc45 MOV dword ptr [0xae2abc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bbc4a RET */
}
__attribute__((noinline)) void fn_009bbc50(X86 *RECOMP_CTX c) {
    {   /* 009bbc50 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bbc55u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9bbc50u; recomp_jump(c, 0x9bbc55u); return;
}
__attribute__((noinline)) void fn_009bbc55(X86 *RECOMP_CTX c) {
    wr32(0xae2accu, (uint32_t)(c->r[0]));  /* 009bbc55 MOV dword ptr [0xae2acc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bbc5a RET */
}
__attribute__((noinline)) void fn_009bbc60(X86 *RECOMP_CTX c) {
    {   /* 009bbc60 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bbc65u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9bbc60u; recomp_jump(c, 0x9bbc65u); return;
}
__attribute__((noinline)) void fn_009bbc65(X86 *RECOMP_CTX c) {
    wr32(0xae2ac8u, (uint32_t)(c->r[0]));  /* 009bbc65 MOV dword ptr [0xae2ac8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bbc6a RET */
}
__attribute__((noinline)) void fn_009bbc70(X86 *RECOMP_CTX c) {
    {   /* 009bbc70 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bbc75u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9bbc70u; recomp_jump(c, 0x9bbc75u); return;
}
__attribute__((noinline)) void fn_009bbc75(X86 *RECOMP_CTX c) {
    wr32(0xae2ad0u, (uint32_t)(c->r[0]));  /* 009bbc75 MOV dword ptr [0xae2ad0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bbc7a RET */
}
__attribute__((noinline)) void fn_009bbc80(X86 *RECOMP_CTX c) {
    {   /* 009bbc80 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bbc85u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9bbc80u; recomp_jump(c, 0x9bbc85u); return;
}
__attribute__((noinline)) void fn_009bbc85(X86 *RECOMP_CTX c) {
    wr32(0xae2ac4u, (uint32_t)(c->r[0]));  /* 009bbc85 MOV dword ptr [0xae2ac4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bbc8a RET */
}
__attribute__((noinline)) void fn_009bbc90(X86 *RECOMP_CTX c) {
    {   /* 009bbc90 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bbc95u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9bbc90u; recomp_jump(c, 0x9bbc95u); return;
}
__attribute__((noinline)) void fn_009bbc95(X86 *RECOMP_CTX c) {
    wr32(0xae2ab0u, (uint32_t)(c->r[0]));  /* 009bbc95 MOV dword ptr [0xae2ab0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bbc9a RET */
}
__attribute__((noinline)) void fn_009bbca0(X86 *RECOMP_CTX c) {
    {   /* 009bbca0 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bbca5u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9bbca0u; recomp_jump(c, 0x9bbca5u); return;
}
__attribute__((noinline)) void fn_009bbca5(X86 *RECOMP_CTX c) {
    wr32(0xae2ad8u, (uint32_t)(c->r[0]));  /* 009bbca5 MOV dword ptr [0xae2ad8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bbcaa RET */
}
__attribute__((noinline)) void fn_009bbcb0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae2ae0u;  /* 009bbcb0 MOV ECX,0xae2ae0 */
    c->eip = 0x9bbcb5u; recomp_jump(c, 0x6f0c20u); return;  /* 009bbcb5 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009bbcc0(X86 *RECOMP_CTX c) {
    {   /* 009bbcc0 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bbcc5u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9bbcc0u; recomp_jump(c, 0x9bbcc5u); return;
}
__attribute__((noinline)) void fn_009bbcc5(X86 *RECOMP_CTX c) {
    wr32(0xae2b18u, (uint32_t)(c->r[0]));  /* 009bbcc5 MOV dword ptr [0xae2b18],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bbcca RET */
}
__attribute__((noinline)) void fn_009bbcd0(X86 *RECOMP_CTX c) {
    {   /* 009bbcd0 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bbcd5u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9bbcd0u; recomp_jump(c, 0x9bbcd5u); return;
}
__attribute__((noinline)) void fn_009bbcd5(X86 *RECOMP_CTX c) {
    wr32(0xae2afcu, (uint32_t)(c->r[0]));  /* 009bbcd5 MOV dword ptr [0xae2afc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bbcda RET */
}
__attribute__((noinline)) void fn_009bbce0(X86 *RECOMP_CTX c) {
    {   /* 009bbce0 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bbce5u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9bbce0u; recomp_jump(c, 0x9bbce5u); return;
}
__attribute__((noinline)) void fn_009bbce5(X86 *RECOMP_CTX c) {
    wr32(0xae2b14u, (uint32_t)(c->r[0]));  /* 009bbce5 MOV dword ptr [0xae2b14],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bbcea RET */
}
__attribute__((noinline)) void fn_009bbcf0(X86 *RECOMP_CTX c) {
    {   /* 009bbcf0 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bbcf5u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9bbcf0u; recomp_jump(c, 0x9bbcf5u); return;
}
__attribute__((noinline)) void fn_009bbcf5(X86 *RECOMP_CTX c) {
    wr32(0xae2b4cu, (uint32_t)(c->r[0]));  /* 009bbcf5 MOV dword ptr [0xae2b4c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bbcfa RET */
}
__attribute__((noinline)) void fn_009bbd00(X86 *RECOMP_CTX c) {
    {   /* 009bbd00 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bbd05u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9bbd00u; recomp_jump(c, 0x9bbd05u); return;
}
__attribute__((noinline)) void fn_009bbd05(X86 *RECOMP_CTX c) {
    wr32(0xae2b28u, (uint32_t)(c->r[0]));  /* 009bbd05 MOV dword ptr [0xae2b28],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bbd0a RET */
}
__attribute__((noinline)) void fn_009bbd10(X86 *RECOMP_CTX c) {
    {   /* 009bbd10 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bbd15u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9bbd10u; recomp_jump(c, 0x9bbd15u); return;
}
__attribute__((noinline)) void fn_009bbd15(X86 *RECOMP_CTX c) {
    wr32(0xae2af8u, (uint32_t)(c->r[0]));  /* 009bbd15 MOV dword ptr [0xae2af8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bbd1a RET */
}
__attribute__((noinline)) void fn_009bbd20(X86 *RECOMP_CTX c) {
    {   /* 009bbd20 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bbd25u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9bbd20u; recomp_jump(c, 0x9bbd25u); return;
}
__attribute__((noinline)) void fn_009bbd25(X86 *RECOMP_CTX c) {
    wr32(0xae2b58u, (uint32_t)(c->r[0]));  /* 009bbd25 MOV dword ptr [0xae2b58],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bbd2a RET */
}
__attribute__((noinline)) void fn_009bbd30(X86 *RECOMP_CTX c) {
    {   /* 009bbd30 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bbd35u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9bbd30u; recomp_jump(c, 0x9bbd35u); return;
}
__attribute__((noinline)) void fn_009bbd35(X86 *RECOMP_CTX c) {
    wr32(0xae2b04u, (uint32_t)(c->r[0]));  /* 009bbd35 MOV dword ptr [0xae2b04],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bbd3a RET */
}
__attribute__((noinline)) void fn_009bbd40(X86 *RECOMP_CTX c) {
    {   /* 009bbd40 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bbd45u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9bbd40u; recomp_jump(c, 0x9bbd45u); return;
}
__attribute__((noinline)) void fn_009bbd45(X86 *RECOMP_CTX c) {
    wr32(0xae2b0cu, (uint32_t)(c->r[0]));  /* 009bbd45 MOV dword ptr [0xae2b0c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bbd4a RET */
}
__attribute__((noinline)) void fn_009bbd50(X86 *RECOMP_CTX c) {
    {   /* 009bbd50 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bbd55u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9bbd50u; recomp_jump(c, 0x9bbd55u); return;
}
__attribute__((noinline)) void fn_009bbd55(X86 *RECOMP_CTX c) {
    wr32(0xae2b5cu, (uint32_t)(c->r[0]));  /* 009bbd55 MOV dword ptr [0xae2b5c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bbd5a RET */
}
__attribute__((noinline)) void fn_009bbd60(X86 *RECOMP_CTX c) {
    {   /* 009bbd60 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bbd65u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9bbd60u; recomp_jump(c, 0x9bbd65u); return;
}
__attribute__((noinline)) void fn_009bbd65(X86 *RECOMP_CTX c) {
    wr32(0xae2b44u, (uint32_t)(c->r[0]));  /* 009bbd65 MOV dword ptr [0xae2b44],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bbd6a RET */
}
__attribute__((noinline)) void fn_009bbd70(X86 *RECOMP_CTX c) {
    {   /* 009bbd70 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bbd75u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9bbd70u; recomp_jump(c, 0x9bbd75u); return;
}
__attribute__((noinline)) void fn_009bbd75(X86 *RECOMP_CTX c) {
    wr32(0xae2b08u, (uint32_t)(c->r[0]));  /* 009bbd75 MOV dword ptr [0xae2b08],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bbd7a RET */
}
__attribute__((noinline)) void fn_009bbd80(X86 *RECOMP_CTX c) {
    {   /* 009bbd80 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bbd85u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9bbd80u; recomp_jump(c, 0x9bbd85u); return;
}
__attribute__((noinline)) void fn_009bbd85(X86 *RECOMP_CTX c) {
    wr32(0xae2b54u, (uint32_t)(c->r[0]));  /* 009bbd85 MOV dword ptr [0xae2b54],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bbd8a RET */
}
__attribute__((noinline)) void fn_009bbd90(X86 *RECOMP_CTX c) {
    {   /* 009bbd90 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bbd95u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9bbd90u; recomp_jump(c, 0x9bbd95u); return;
}
__attribute__((noinline)) void fn_009bbd95(X86 *RECOMP_CTX c) {
    wr32(0xae2b00u, (uint32_t)(c->r[0]));  /* 009bbd95 MOV dword ptr [0xae2b00],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bbd9a RET */
}
__attribute__((noinline)) void fn_009bbda0(X86 *RECOMP_CTX c) {
    {   /* 009bbda0 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bbda5u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9bbda0u; recomp_jump(c, 0x9bbda5u); return;
}
__attribute__((noinline)) void fn_009bbda5(X86 *RECOMP_CTX c) {
    wr32(0xae2b1cu, (uint32_t)(c->r[0]));  /* 009bbda5 MOV dword ptr [0xae2b1c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bbdaa RET */
}
__attribute__((noinline)) void fn_009bbdb0(X86 *RECOMP_CTX c) {
    {   /* 009bbdb0 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bbdb5u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9bbdb0u; recomp_jump(c, 0x9bbdb5u); return;
}
__attribute__((noinline)) void fn_009bbdb5(X86 *RECOMP_CTX c) {
    wr32(0xae2b34u, (uint32_t)(c->r[0]));  /* 009bbdb5 MOV dword ptr [0xae2b34],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bbdba RET */
}
__attribute__((noinline)) void fn_009bbdc0(X86 *RECOMP_CTX c) {
    {   /* 009bbdc0 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bbdc5u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9bbdc0u; recomp_jump(c, 0x9bbdc5u); return;
}
__attribute__((noinline)) void fn_009bbdc5(X86 *RECOMP_CTX c) {
    wr32(0xae2b30u, (uint32_t)(c->r[0]));  /* 009bbdc5 MOV dword ptr [0xae2b30],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bbdca RET */
}
__attribute__((noinline)) void fn_009bbdd0(X86 *RECOMP_CTX c) {
    {   /* 009bbdd0 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bbdd5u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9bbdd0u; recomp_jump(c, 0x9bbdd5u); return;
}
__attribute__((noinline)) void fn_009bbdd5(X86 *RECOMP_CTX c) {
    wr32(0xae2b40u, (uint32_t)(c->r[0]));  /* 009bbdd5 MOV dword ptr [0xae2b40],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bbdda RET */
}
__attribute__((noinline)) void fn_009bbde0(X86 *RECOMP_CTX c) {
    {   /* 009bbde0 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bbde5u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9bbde0u; recomp_jump(c, 0x9bbde5u); return;
}
__attribute__((noinline)) void fn_009bbde5(X86 *RECOMP_CTX c) {
    wr32(0xae2b2cu, (uint32_t)(c->r[0]));  /* 009bbde5 MOV dword ptr [0xae2b2c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bbdea RET */
}
__attribute__((noinline)) void fn_009bbdf0(X86 *RECOMP_CTX c) {
    {   /* 009bbdf0 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bbdf5u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9bbdf0u; recomp_jump(c, 0x9bbdf5u); return;
}
__attribute__((noinline)) void fn_009bbdf5(X86 *RECOMP_CTX c) {
    wr32(0xae2b10u, (uint32_t)(c->r[0]));  /* 009bbdf5 MOV dword ptr [0xae2b10],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bbdfa RET */
}
__attribute__((noinline)) void fn_009bbe00(X86 *RECOMP_CTX c) {
    {   /* 009bbe00 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bbe05u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9bbe00u; recomp_jump(c, 0x9bbe05u); return;
}
__attribute__((noinline)) void fn_009bbe05(X86 *RECOMP_CTX c) {
    wr32(0xae2b48u, (uint32_t)(c->r[0]));  /* 009bbe05 MOV dword ptr [0xae2b48],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bbe0a RET */
}
__attribute__((noinline)) void fn_009bbe10(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae2b50u;  /* 009bbe10 MOV ECX,0xae2b50 */
    c->eip = 0x9bbe15u; recomp_jump(c, 0x6f0c20u); return;  /* 009bbe15 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009bbe20(X86 *RECOMP_CTX c) {
    {   /* 009bbe20 PUSH 0x453b8000 */
        uint32_t v_ = 0x453b8000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009bbe25 PUSH 0xa28594 */
        uint32_t v_ = 0xa28594u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae2b38u;  /* 009bbe2a MOV ECX,0xae2b38 */
    {   /* 009bbe2f CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bbe34u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9bbe2fu; recomp_jump(c, 0x9bbe34u); return;
}
__attribute__((noinline)) void fn_009bbe34(X86 *RECOMP_CTX c) {
    {   /* 009bbe34 PUSH 0x9e82a0 */
        uint32_t v_ = 0x9e82a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009bbe39 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9bbe3eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9bbe39u; recomp_jump(c, 0x9bbe3eu); return;
}
__attribute__((noinline)) void fn_009bbe3e(X86 *RECOMP_CTX c) {
    {   /* 009bbe3e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bbe3f RET */
}
__attribute__((noinline)) void fn_009bbe40(X86 *RECOMP_CTX c) {
    {   /* 009bbe40 PUSH 0x42700000 */
        uint32_t v_ = 0x42700000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009bbe45 PUSH 0xa285c0 */
        uint32_t v_ = 0xa285c0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae2b20u;  /* 009bbe4a MOV ECX,0xae2b20 */
    {   /* 009bbe4f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bbe54u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9bbe4fu; recomp_jump(c, 0x9bbe54u); return;
}
__attribute__((noinline)) void fn_009bbe54(X86 *RECOMP_CTX c) {
    {   /* 009bbe54 PUSH 0x9e82b0 */
        uint32_t v_ = 0x9e82b0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009bbe59 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9bbe5eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9bbe59u; recomp_jump(c, 0x9bbe5eu); return;
}
__attribute__((noinline)) void fn_009bbe5e(X86 *RECOMP_CTX c) {
    {   /* 009bbe5e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bbe5f RET */
}
__attribute__((noinline)) void fn_009bbe60(X86 *RECOMP_CTX c) {
    {   /* 009bbe60 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bbe65u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9bbe60u; recomp_jump(c, 0x9bbe65u); return;
}
__attribute__((noinline)) void fn_009bbe65(X86 *RECOMP_CTX c) {
    wr32(0xae2ba0u, (uint32_t)(c->r[0]));  /* 009bbe65 MOV dword ptr [0xae2ba0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bbe6a RET */
}
__attribute__((noinline)) void fn_009bbe70(X86 *RECOMP_CTX c) {
    {   /* 009bbe70 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bbe75u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9bbe70u; recomp_jump(c, 0x9bbe75u); return;
}
__attribute__((noinline)) void fn_009bbe75(X86 *RECOMP_CTX c) {
    wr32(0xae2b84u, (uint32_t)(c->r[0]));  /* 009bbe75 MOV dword ptr [0xae2b84],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bbe7a RET */
}
__attribute__((noinline)) void fn_009bbe80(X86 *RECOMP_CTX c) {
    {   /* 009bbe80 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bbe85u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9bbe80u; recomp_jump(c, 0x9bbe85u); return;
}
__attribute__((noinline)) void fn_009bbe85(X86 *RECOMP_CTX c) {
    wr32(0xae2b9cu, (uint32_t)(c->r[0]));  /* 009bbe85 MOV dword ptr [0xae2b9c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bbe8a RET */
}
__attribute__((noinline)) void fn_009bbe90(X86 *RECOMP_CTX c) {
    {   /* 009bbe90 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bbe95u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9bbe90u; recomp_jump(c, 0x9bbe95u); return;
}
__attribute__((noinline)) void fn_009bbe95(X86 *RECOMP_CTX c) {
    wr32(0xae2c24u, (uint32_t)(c->r[0]));  /* 009bbe95 MOV dword ptr [0xae2c24],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bbe9a RET */
}
__attribute__((noinline)) void fn_009bbea0(X86 *RECOMP_CTX c) {
    {   /* 009bbea0 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bbea5u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9bbea0u; recomp_jump(c, 0x9bbea5u); return;
}
__attribute__((noinline)) void fn_009bbea5(X86 *RECOMP_CTX c) {
    wr32(0xae2ba8u, (uint32_t)(c->r[0]));  /* 009bbea5 MOV dword ptr [0xae2ba8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bbeaa RET */
}
__attribute__((noinline)) void fn_009bbeb0(X86 *RECOMP_CTX c) {
    {   /* 009bbeb0 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bbeb5u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9bbeb0u; recomp_jump(c, 0x9bbeb5u); return;
}
__attribute__((noinline)) void fn_009bbeb5(X86 *RECOMP_CTX c) {
    wr32(0xae2b80u, (uint32_t)(c->r[0]));  /* 009bbeb5 MOV dword ptr [0xae2b80],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bbeba RET */
}
__attribute__((noinline)) void fn_009bbec0(X86 *RECOMP_CTX c) {
    {   /* 009bbec0 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bbec5u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9bbec0u; recomp_jump(c, 0x9bbec5u); return;
}
__attribute__((noinline)) void fn_009bbec5(X86 *RECOMP_CTX c) {
    wr32(0xae2c30u, (uint32_t)(c->r[0]));  /* 009bbec5 MOV dword ptr [0xae2c30],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bbeca RET */
}
__attribute__((noinline)) void fn_009bbed0(X86 *RECOMP_CTX c) {
    {   /* 009bbed0 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bbed5u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9bbed0u; recomp_jump(c, 0x9bbed5u); return;
}
__attribute__((noinline)) void fn_009bbed5(X86 *RECOMP_CTX c) {
    wr32(0xae2b8cu, (uint32_t)(c->r[0]));  /* 009bbed5 MOV dword ptr [0xae2b8c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bbeda RET */
}
__attribute__((noinline)) void fn_009bbee0(X86 *RECOMP_CTX c) {
    {   /* 009bbee0 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bbee5u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9bbee0u; recomp_jump(c, 0x9bbee5u); return;
}
__attribute__((noinline)) void fn_009bbee5(X86 *RECOMP_CTX c) {
    wr32(0xae2b94u, (uint32_t)(c->r[0]));  /* 009bbee5 MOV dword ptr [0xae2b94],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bbeea RET */
}
__attribute__((noinline)) void fn_009bbef0(X86 *RECOMP_CTX c) {
    {   /* 009bbef0 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bbef5u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9bbef0u; recomp_jump(c, 0x9bbef5u); return;
}
__attribute__((noinline)) void fn_009bbef5(X86 *RECOMP_CTX c) {
    wr32(0xae2c34u, (uint32_t)(c->r[0]));  /* 009bbef5 MOV dword ptr [0xae2c34],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bbefa RET */
}
__attribute__((noinline)) void fn_009bbf00(X86 *RECOMP_CTX c) {
    {   /* 009bbf00 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bbf05u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9bbf00u; recomp_jump(c, 0x9bbf05u); return;
}
__attribute__((noinline)) void fn_009bbf05(X86 *RECOMP_CTX c) {
    wr32(0xae2c1cu, (uint32_t)(c->r[0]));  /* 009bbf05 MOV dword ptr [0xae2c1c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bbf0a RET */
}
__attribute__((noinline)) void fn_009bbf10(X86 *RECOMP_CTX c) {
    {   /* 009bbf10 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bbf15u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9bbf10u; recomp_jump(c, 0x9bbf15u); return;
}
__attribute__((noinline)) void fn_009bbf15(X86 *RECOMP_CTX c) {
    wr32(0xae2b90u, (uint32_t)(c->r[0]));  /* 009bbf15 MOV dword ptr [0xae2b90],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bbf1a RET */
}
__attribute__((noinline)) void fn_009bbf20(X86 *RECOMP_CTX c) {
    {   /* 009bbf20 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bbf25u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9bbf20u; recomp_jump(c, 0x9bbf25u); return;
}
__attribute__((noinline)) void fn_009bbf25(X86 *RECOMP_CTX c) {
    wr32(0xae2c2cu, (uint32_t)(c->r[0]));  /* 009bbf25 MOV dword ptr [0xae2c2c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bbf2a RET */
}
__attribute__((noinline)) void fn_009bbf30(X86 *RECOMP_CTX c) {
    {   /* 009bbf30 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bbf35u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9bbf30u; recomp_jump(c, 0x9bbf35u); return;
}
__attribute__((noinline)) void fn_009bbf35(X86 *RECOMP_CTX c) {
    wr32(0xae2b88u, (uint32_t)(c->r[0]));  /* 009bbf35 MOV dword ptr [0xae2b88],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bbf3a RET */
}
__attribute__((noinline)) void fn_009bbf40(X86 *RECOMP_CTX c) {
    {   /* 009bbf40 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bbf45u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9bbf40u; recomp_jump(c, 0x9bbf45u); return;
}
__attribute__((noinline)) void fn_009bbf45(X86 *RECOMP_CTX c) {
    wr32(0xae2ba4u, (uint32_t)(c->r[0]));  /* 009bbf45 MOV dword ptr [0xae2ba4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bbf4a RET */
}
__attribute__((noinline)) void fn_009bbf50(X86 *RECOMP_CTX c) {
    {   /* 009bbf50 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bbf55u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9bbf50u; recomp_jump(c, 0x9bbf55u); return;
}
__attribute__((noinline)) void fn_009bbf55(X86 *RECOMP_CTX c) {
    wr32(0xae2bb4u, (uint32_t)(c->r[0]));  /* 009bbf55 MOV dword ptr [0xae2bb4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bbf5a RET */
}
__attribute__((noinline)) void fn_009bbf60(X86 *RECOMP_CTX c) {
    {   /* 009bbf60 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bbf65u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9bbf60u; recomp_jump(c, 0x9bbf65u); return;
}
__attribute__((noinline)) void fn_009bbf65(X86 *RECOMP_CTX c) {
    wr32(0xae2bb0u, (uint32_t)(c->r[0]));  /* 009bbf65 MOV dword ptr [0xae2bb0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bbf6a RET */
}
__attribute__((noinline)) void fn_009bbf70(X86 *RECOMP_CTX c) {
    {   /* 009bbf70 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bbf75u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9bbf70u; recomp_jump(c, 0x9bbf75u); return;
}
__attribute__((noinline)) void fn_009bbf75(X86 *RECOMP_CTX c) {
    wr32(0xae2c18u, (uint32_t)(c->r[0]));  /* 009bbf75 MOV dword ptr [0xae2c18],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bbf7a RET */
}
__attribute__((noinline)) void fn_009bbf80(X86 *RECOMP_CTX c) {
    {   /* 009bbf80 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bbf85u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9bbf80u; recomp_jump(c, 0x9bbf85u); return;
}
__attribute__((noinline)) void fn_009bbf85(X86 *RECOMP_CTX c) {
    wr32(0xae2bacu, (uint32_t)(c->r[0]));  /* 009bbf85 MOV dword ptr [0xae2bac],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bbf8a RET */
}
__attribute__((noinline)) void fn_009bbf90(X86 *RECOMP_CTX c) {
    {   /* 009bbf90 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bbf95u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9bbf90u; recomp_jump(c, 0x9bbf95u); return;
}
__attribute__((noinline)) void fn_009bbf95(X86 *RECOMP_CTX c) {
    wr32(0xae2b98u, (uint32_t)(c->r[0]));  /* 009bbf95 MOV dword ptr [0xae2b98],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bbf9a RET */
}
__attribute__((noinline)) void fn_009bbfa0(X86 *RECOMP_CTX c) {
    {   /* 009bbfa0 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bbfa5u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9bbfa0u; recomp_jump(c, 0x9bbfa5u); return;
}
__attribute__((noinline)) void fn_009bbfa5(X86 *RECOMP_CTX c) {
    wr32(0xae2c20u, (uint32_t)(c->r[0]));  /* 009bbfa5 MOV dword ptr [0xae2c20],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bbfaa RET */
}
__attribute__((noinline)) void fn_009bbfb0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae2c28u;  /* 009bbfb0 MOV ECX,0xae2c28 */
    c->eip = 0x9bbfb5u; recomp_jump(c, 0x6f0c20u); return;  /* 009bbfb5 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009bbfc0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->fs_base);  /* 009bbfc0 MOV EAX,dword ptr FS:[0x0] */
    {   /* 009bbfc6 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009bbfc8 PUSH 0x98278e */
        uint32_t v_ = 0x98278eu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009bbfcd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 009bbfce MOV dword ptr FS:[0x0],ESP */
    {   /* 009bbfd5 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009bbfd6 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 009bbfd8 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009bbfd9 PUSH 0x9eb416 */
        uint32_t v_ = 0x9eb416u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae2bb8u;  /* 009bbfde MOV ECX,0xae2bb8 */
    {   /* 009bbfe3 CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bbfe8u);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x9bbfe3u; recomp_jump(c, 0x9bbfe8u); return;
}
__attribute__((noinline)) void fn_009bbfe8(X86 *RECOMP_CTX c) {
    {   /* 009bbfe8 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009bbfe9 PUSH 0xa286ac */
        uint32_t v_ = 0xa286acu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae2bc0u;  /* 009bbfee MOV ECX,0xae2bc0 */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[6]));  /* 009bbff3 MOV dword ptr [ESP + 0x14],ESI */
    wr32(0xae2bc0u, (uint32_t)(c->r[6]));  /* 009bbff7 MOV dword ptr [0xae2bc0],ESI */
    wr16(0xae2bc4u, (uint16_t)((uint16_t)c->r[6]));  /* 009bbffd MOV word ptr [0xae2bc4],SI */
    wr16(0xae2bc6u, (uint16_t)((uint16_t)c->r[6]));  /* 009bc004 MOV word ptr [0xae2bc6],SI */
    {   /* 009bc00b CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bc010u);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x9bc00bu; recomp_jump(c, 0x9bc010u); return;
}
__attribute__((noinline)) void fn_009bc010(X86 *RECOMP_CTX c) {
    {   /* 009bc010 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009bc011 PUSH 0xa2869c */
        uint32_t v_ = 0xa2869cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae2bc8u;  /* 009bc016 MOV ECX,0xae2bc8 */
    wr8((c->r[4] + 0x14u), (uint8_t)(0x1u));  /* 009bc01b MOV byte ptr [ESP + 0x14],0x1 */
    wr32(0xae2bc8u, (uint32_t)(c->r[6]));  /* 009bc020 MOV dword ptr [0xae2bc8],ESI */
    wr16(0xae2bccu, (uint16_t)((uint16_t)c->r[6]));  /* 009bc026 MOV word ptr [0xae2bcc],SI */
    wr16(0xae2bceu, (uint16_t)((uint16_t)c->r[6]));  /* 009bc02d MOV word ptr [0xae2bce],SI */
    {   /* 009bc034 CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bc039u);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x9bc034u; recomp_jump(c, 0x9bc039u); return;
}
__attribute__((noinline)) void fn_009bc039(X86 *RECOMP_CTX c) {
    {   /* 009bc039 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009bc03a PUSH 0xa28690 */
        uint32_t v_ = 0xa28690u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae2bd0u;  /* 009bc03f MOV ECX,0xae2bd0 */
    wr8((c->r[4] + 0x14u), (uint8_t)(0x2u));  /* 009bc044 MOV byte ptr [ESP + 0x14],0x2 */
    wr32(0xae2bd0u, (uint32_t)(c->r[6]));  /* 009bc049 MOV dword ptr [0xae2bd0],ESI */
    wr16(0xae2bd4u, (uint16_t)((uint16_t)c->r[6]));  /* 009bc04f MOV word ptr [0xae2bd4],SI */
    wr16(0xae2bd6u, (uint16_t)((uint16_t)c->r[6]));  /* 009bc056 MOV word ptr [0xae2bd6],SI */
    {   /* 009bc05d CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bc062u);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x9bc05du; recomp_jump(c, 0x9bc062u); return;
}
__attribute__((noinline)) void fn_009bc062(X86 *RECOMP_CTX c) {
    {   /* 009bc062 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009bc063 PUSH 0xa2867c */
        uint32_t v_ = 0xa2867cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae2bd8u;  /* 009bc068 MOV ECX,0xae2bd8 */
    wr8((c->r[4] + 0x14u), (uint8_t)(0x3u));  /* 009bc06d MOV byte ptr [ESP + 0x14],0x3 */
    wr32(0xae2bd8u, (uint32_t)(c->r[6]));  /* 009bc072 MOV dword ptr [0xae2bd8],ESI */
    wr16(0xae2bdcu, (uint16_t)((uint16_t)c->r[6]));  /* 009bc078 MOV word ptr [0xae2bdc],SI */
    wr16(0xae2bdeu, (uint16_t)((uint16_t)c->r[6]));  /* 009bc07f MOV word ptr [0xae2bde],SI */
    {   /* 009bc086 CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bc08bu);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x9bc086u; recomp_jump(c, 0x9bc08bu); return;
}
__attribute__((noinline)) void fn_009bc08b(X86 *RECOMP_CTX c) {
    {   /* 009bc08b PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009bc08c PUSH 0xa28670 */
        uint32_t v_ = 0xa28670u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae2be0u;  /* 009bc091 MOV ECX,0xae2be0 */
    wr8((c->r[4] + 0x14u), (uint8_t)(0x4u));  /* 009bc096 MOV byte ptr [ESP + 0x14],0x4 */
    wr32(0xae2be0u, (uint32_t)(c->r[6]));  /* 009bc09b MOV dword ptr [0xae2be0],ESI */
    wr16(0xae2be4u, (uint16_t)((uint16_t)c->r[6]));  /* 009bc0a1 MOV word ptr [0xae2be4],SI */
    wr16(0xae2be6u, (uint16_t)((uint16_t)c->r[6]));  /* 009bc0a8 MOV word ptr [0xae2be6],SI */
    {   /* 009bc0af CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bc0b4u);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x9bc0afu; recomp_jump(c, 0x9bc0b4u); return;
}
__attribute__((noinline)) void fn_009bc0b4(X86 *RECOMP_CTX c) {
    {   /* 009bc0b4 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009bc0b5 PUSH 0xa2865c */
        uint32_t v_ = 0xa2865cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae2be8u;  /* 009bc0ba MOV ECX,0xae2be8 */
    wr8((c->r[4] + 0x14u), (uint8_t)(0x5u));  /* 009bc0bf MOV byte ptr [ESP + 0x14],0x5 */
    wr32(0xae2be8u, (uint32_t)(c->r[6]));  /* 009bc0c4 MOV dword ptr [0xae2be8],ESI */
    wr16(0xae2becu, (uint16_t)((uint16_t)c->r[6]));  /* 009bc0ca MOV word ptr [0xae2bec],SI */
    wr16(0xae2beeu, (uint16_t)((uint16_t)c->r[6]));  /* 009bc0d1 MOV word ptr [0xae2bee],SI */
    {   /* 009bc0d8 CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bc0ddu);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x9bc0d8u; recomp_jump(c, 0x9bc0ddu); return;
}
__attribute__((noinline)) void fn_009bc0dd(X86 *RECOMP_CTX c) {
    {   /* 009bc0dd PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009bc0de PUSH 0xa28650 */
        uint32_t v_ = 0xa28650u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae2bf0u;  /* 009bc0e3 MOV ECX,0xae2bf0 */
    wr8((c->r[4] + 0x14u), (uint8_t)(0x6u));  /* 009bc0e8 MOV byte ptr [ESP + 0x14],0x6 */
    wr32(0xae2bf0u, (uint32_t)(c->r[6]));  /* 009bc0ed MOV dword ptr [0xae2bf0],ESI */
    wr16(0xae2bf4u, (uint16_t)((uint16_t)c->r[6]));  /* 009bc0f3 MOV word ptr [0xae2bf4],SI */
    wr16(0xae2bf6u, (uint16_t)((uint16_t)c->r[6]));  /* 009bc0fa MOV word ptr [0xae2bf6],SI */
    {   /* 009bc101 CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bc106u);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x9bc101u; recomp_jump(c, 0x9bc106u); return;
}
__attribute__((noinline)) void fn_009bc106(X86 *RECOMP_CTX c) {
    {   /* 009bc106 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr8((c->r[4] + 0x10u), (uint8_t)(0x7u));  /* 009bc107 MOV byte ptr [ESP + 0x10],0x7 */
    wr32(0xae2bf8u, (uint32_t)(c->r[6]));  /* 009bc10c MOV dword ptr [0xae2bf8],ESI */
    wr16(0xae2bfcu, (uint16_t)((uint16_t)c->r[6]));  /* 009bc112 MOV word ptr [0xae2bfc],SI */
    wr16(0xae2bfeu, (uint16_t)((uint16_t)c->r[6]));  /* 009bc119 MOV word ptr [0xae2bfe],SI */
    {   /* 009bc120 PUSH 0xa28644 */
        uint32_t v_ = 0xa28644u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae2bf8u;  /* 009bc125 MOV ECX,0xae2bf8 */
    {   /* 009bc12a CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bc12fu);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x9bc12au; recomp_jump(c, 0x9bc12fu); return;
}
__attribute__((noinline)) void fn_009bc12f(X86 *RECOMP_CTX c) {
    {   /* 009bc12f PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009bc130 PUSH 0xa2863c */
        uint32_t v_ = 0xa2863cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae2c00u;  /* 009bc135 MOV ECX,0xae2c00 */
    wr8((c->r[4] + 0x14u), (uint8_t)(0x8u));  /* 009bc13a MOV byte ptr [ESP + 0x14],0x8 */
    wr32(0xae2c00u, (uint32_t)(c->r[6]));  /* 009bc13f MOV dword ptr [0xae2c00],ESI */
    wr16(0xae2c04u, (uint16_t)((uint16_t)c->r[6]));  /* 009bc145 MOV word ptr [0xae2c04],SI */
    wr16(0xae2c06u, (uint16_t)((uint16_t)c->r[6]));  /* 009bc14c MOV word ptr [0xae2c06],SI */
    {   /* 009bc153 CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bc158u);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x9bc153u; recomp_jump(c, 0x9bc158u); return;
}
__attribute__((noinline)) void fn_009bc158(X86 *RECOMP_CTX c) {
    {   /* 009bc158 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009bc159 PUSH 0xa28634 */
        uint32_t v_ = 0xa28634u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae2c08u;  /* 009bc15e MOV ECX,0xae2c08 */
    wr8((c->r[4] + 0x14u), (uint8_t)(0x9u));  /* 009bc163 MOV byte ptr [ESP + 0x14],0x9 */
    wr32(0xae2c08u, (uint32_t)(c->r[6]));  /* 009bc168 MOV dword ptr [0xae2c08],ESI */
    wr16(0xae2c0cu, (uint16_t)((uint16_t)c->r[6]));  /* 009bc16e MOV word ptr [0xae2c0c],SI */
    wr16(0xae2c0eu, (uint16_t)((uint16_t)c->r[6]));  /* 009bc175 MOV word ptr [0xae2c0e],SI */
    {   /* 009bc17c CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bc181u);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x9bc17cu; recomp_jump(c, 0x9bc181u); return;
}
__attribute__((noinline)) void fn_009bc181(X86 *RECOMP_CTX c) {
    {   /* 009bc181 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009bc182 PUSH 0xa2862c */
        uint32_t v_ = 0xa2862cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae2c10u;  /* 009bc187 MOV ECX,0xae2c10 */
    wr8((c->r[4] + 0x14u), (uint8_t)(0xau));  /* 009bc18c MOV byte ptr [ESP + 0x14],0xa */
    wr32(0xae2c10u, (uint32_t)(c->r[6]));  /* 009bc191 MOV dword ptr [0xae2c10],ESI */
    wr16(0xae2c14u, (uint16_t)((uint16_t)c->r[6]));  /* 009bc197 MOV word ptr [0xae2c14],SI */
    wr16(0xae2c16u, (uint16_t)((uint16_t)c->r[6]));  /* 009bc19e MOV word ptr [0xae2c16],SI */
    {   /* 009bc1a5 CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bc1aau);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x9bc1a5u; recomp_jump(c, 0x9bc1aau); return;
}
__attribute__((noinline)) void fn_009bc1aa(X86 *RECOMP_CTX c) {
    {   /* 009bc1aa PUSH 0x9e82c0 */
        uint32_t v_ = 0x9e82c0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009bc1af CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9bc1b4u);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9bc1afu; recomp_jump(c, 0x9bc1b4u); return;
}
__attribute__((noinline)) void fn_009bc1b4(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 009bc1b4 MOV ECX,dword ptr [ESP + 0x8] */
    {   /* 009bc1b8 ADD ESP,0x4 */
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
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 009bc1bb MOV dword ptr FS:[0x0],ECX */
    {   /* 009bc1c2 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 009bc1c3 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bc1c6 RET */
}
__attribute__((noinline)) void fn_009bc1d0(X86 *RECOMP_CTX c) {
    {   /* 009bc1d0 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bc1d5u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9bc1d0u; recomp_jump(c, 0x9bc1d5u); return;
}
__attribute__((noinline)) void fn_009bc1d5(X86 *RECOMP_CTX c) {
    wr32(0xae2c58u, (uint32_t)(c->r[0]));  /* 009bc1d5 MOV dword ptr [0xae2c58],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bc1da RET */
}
__attribute__((noinline)) void fn_009bc1e0(X86 *RECOMP_CTX c) {
    {   /* 009bc1e0 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bc1e5u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9bc1e0u; recomp_jump(c, 0x9bc1e5u); return;
}
__attribute__((noinline)) void fn_009bc1e5(X86 *RECOMP_CTX c) {
    wr32(0xae2c3cu, (uint32_t)(c->r[0]));  /* 009bc1e5 MOV dword ptr [0xae2c3c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bc1ea RET */
}
__attribute__((noinline)) void fn_009bc1f0(X86 *RECOMP_CTX c) {
    {   /* 009bc1f0 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bc1f5u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9bc1f0u; recomp_jump(c, 0x9bc1f5u); return;
}
__attribute__((noinline)) void fn_009bc1f5(X86 *RECOMP_CTX c) {
    wr32(0xae2c54u, (uint32_t)(c->r[0]));  /* 009bc1f5 MOV dword ptr [0xae2c54],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bc1fa RET */
}
__attribute__((noinline)) void fn_009bc200(X86 *RECOMP_CTX c) {
    {   /* 009bc200 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bc205u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9bc200u; recomp_jump(c, 0x9bc205u); return;
}
__attribute__((noinline)) void fn_009bc205(X86 *RECOMP_CTX c) {
    wr32(0xae2c84u, (uint32_t)(c->r[0]));  /* 009bc205 MOV dword ptr [0xae2c84],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bc20a RET */
}
__attribute__((noinline)) void fn_009bc210(X86 *RECOMP_CTX c) {
    {   /* 009bc210 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bc215u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9bc210u; recomp_jump(c, 0x9bc215u); return;
}
__attribute__((noinline)) void fn_009bc215(X86 *RECOMP_CTX c) {
    wr32(0xae2c60u, (uint32_t)(c->r[0]));  /* 009bc215 MOV dword ptr [0xae2c60],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bc21a RET */
}
__attribute__((noinline)) void fn_009bc220(X86 *RECOMP_CTX c) {
    {   /* 009bc220 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bc225u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9bc220u; recomp_jump(c, 0x9bc225u); return;
}
__attribute__((noinline)) void fn_009bc225(X86 *RECOMP_CTX c) {
    wr32(0xae2c38u, (uint32_t)(c->r[0]));  /* 009bc225 MOV dword ptr [0xae2c38],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bc22a RET */
}
__attribute__((noinline)) void fn_009bc230(X86 *RECOMP_CTX c) {
    {   /* 009bc230 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bc235u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9bc230u; recomp_jump(c, 0x9bc235u); return;
}
__attribute__((noinline)) void fn_009bc235(X86 *RECOMP_CTX c) {
    wr32(0xae2c90u, (uint32_t)(c->r[0]));  /* 009bc235 MOV dword ptr [0xae2c90],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bc23a RET */
}
__attribute__((noinline)) void fn_009bc240(X86 *RECOMP_CTX c) {
    {   /* 009bc240 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bc245u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9bc240u; recomp_jump(c, 0x9bc245u); return;
}
__attribute__((noinline)) void fn_009bc245(X86 *RECOMP_CTX c) {
    wr32(0xae2c44u, (uint32_t)(c->r[0]));  /* 009bc245 MOV dword ptr [0xae2c44],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bc24a RET */
}
__attribute__((noinline)) void fn_009bc250(X86 *RECOMP_CTX c) {
    {   /* 009bc250 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bc255u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9bc250u; recomp_jump(c, 0x9bc255u); return;
}
__attribute__((noinline)) void fn_009bc255(X86 *RECOMP_CTX c) {
    wr32(0xae2c4cu, (uint32_t)(c->r[0]));  /* 009bc255 MOV dword ptr [0xae2c4c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bc25a RET */
}
__attribute__((noinline)) void fn_009bc260(X86 *RECOMP_CTX c) {
    {   /* 009bc260 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bc265u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9bc260u; recomp_jump(c, 0x9bc265u); return;
}
__attribute__((noinline)) void fn_009bc265(X86 *RECOMP_CTX c) {
    wr32(0xae2c94u, (uint32_t)(c->r[0]));  /* 009bc265 MOV dword ptr [0xae2c94],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bc26a RET */
}
__attribute__((noinline)) void fn_009bc270(X86 *RECOMP_CTX c) {
    {   /* 009bc270 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bc275u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9bc270u; recomp_jump(c, 0x9bc275u); return;
}
__attribute__((noinline)) void fn_009bc275(X86 *RECOMP_CTX c) {
    wr32(0xae2c7cu, (uint32_t)(c->r[0]));  /* 009bc275 MOV dword ptr [0xae2c7c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bc27a RET */
}
__attribute__((noinline)) void fn_009bc280(X86 *RECOMP_CTX c) {
    {   /* 009bc280 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bc285u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9bc280u; recomp_jump(c, 0x9bc285u); return;
}
__attribute__((noinline)) void fn_009bc285(X86 *RECOMP_CTX c) {
    wr32(0xae2c48u, (uint32_t)(c->r[0]));  /* 009bc285 MOV dword ptr [0xae2c48],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bc28a RET */
}
__attribute__((noinline)) void fn_009bc290(X86 *RECOMP_CTX c) {
    {   /* 009bc290 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bc295u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9bc290u; recomp_jump(c, 0x9bc295u); return;
}
__attribute__((noinline)) void fn_009bc295(X86 *RECOMP_CTX c) {
    wr32(0xae2c8cu, (uint32_t)(c->r[0]));  /* 009bc295 MOV dword ptr [0xae2c8c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bc29a RET */
}
__attribute__((noinline)) void fn_009bc2a0(X86 *RECOMP_CTX c) {
    {   /* 009bc2a0 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bc2a5u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9bc2a0u; recomp_jump(c, 0x9bc2a5u); return;
}
__attribute__((noinline)) void fn_009bc2a5(X86 *RECOMP_CTX c) {
    wr32(0xae2c40u, (uint32_t)(c->r[0]));  /* 009bc2a5 MOV dword ptr [0xae2c40],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bc2aa RET */
}
__attribute__((noinline)) void fn_009bc2b0(X86 *RECOMP_CTX c) {
    {   /* 009bc2b0 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bc2b5u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9bc2b0u; recomp_jump(c, 0x9bc2b5u); return;
}
__attribute__((noinline)) void fn_009bc2b5(X86 *RECOMP_CTX c) {
    wr32(0xae2c5cu, (uint32_t)(c->r[0]));  /* 009bc2b5 MOV dword ptr [0xae2c5c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bc2ba RET */
}
__attribute__((noinline)) void fn_009bc2c0(X86 *RECOMP_CTX c) {
    {   /* 009bc2c0 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bc2c5u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9bc2c0u; recomp_jump(c, 0x9bc2c5u); return;
}
__attribute__((noinline)) void fn_009bc2c5(X86 *RECOMP_CTX c) {
    wr32(0xae2c6cu, (uint32_t)(c->r[0]));  /* 009bc2c5 MOV dword ptr [0xae2c6c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bc2ca RET */
}
__attribute__((noinline)) void fn_009bc2d0(X86 *RECOMP_CTX c) {
    {   /* 009bc2d0 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bc2d5u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9bc2d0u; recomp_jump(c, 0x9bc2d5u); return;
}
__attribute__((noinline)) void fn_009bc2d5(X86 *RECOMP_CTX c) {
    wr32(0xae2c68u, (uint32_t)(c->r[0]));  /* 009bc2d5 MOV dword ptr [0xae2c68],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bc2da RET */
}
__attribute__((noinline)) void fn_009bc2e0(X86 *RECOMP_CTX c) {
    {   /* 009bc2e0 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bc2e5u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9bc2e0u; recomp_jump(c, 0x9bc2e5u); return;
}
__attribute__((noinline)) void fn_009bc2e5(X86 *RECOMP_CTX c) {
    wr32(0xae2c78u, (uint32_t)(c->r[0]));  /* 009bc2e5 MOV dword ptr [0xae2c78],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bc2ea RET */
}
__attribute__((noinline)) void fn_009bc2f0(X86 *RECOMP_CTX c) {
    {   /* 009bc2f0 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bc2f5u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9bc2f0u; recomp_jump(c, 0x9bc2f5u); return;
}
__attribute__((noinline)) void fn_009bc2f5(X86 *RECOMP_CTX c) {
    wr32(0xae2c64u, (uint32_t)(c->r[0]));  /* 009bc2f5 MOV dword ptr [0xae2c64],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bc2fa RET */
}
__attribute__((noinline)) void fn_009bc300(X86 *RECOMP_CTX c) {
    {   /* 009bc300 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bc305u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9bc300u; recomp_jump(c, 0x9bc305u); return;
}
__attribute__((noinline)) void fn_009bc305(X86 *RECOMP_CTX c) {
    wr32(0xae2c50u, (uint32_t)(c->r[0]));  /* 009bc305 MOV dword ptr [0xae2c50],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bc30a RET */
}
__attribute__((noinline)) void fn_009bc310(X86 *RECOMP_CTX c) {
    {   /* 009bc310 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bc315u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9bc310u; recomp_jump(c, 0x9bc315u); return;
}
__attribute__((noinline)) void fn_009bc315(X86 *RECOMP_CTX c) {
    wr32(0xae2c80u, (uint32_t)(c->r[0]));  /* 009bc315 MOV dword ptr [0xae2c80],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bc31a RET */
}
__attribute__((noinline)) void fn_009bc320(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae2c88u;  /* 009bc320 MOV ECX,0xae2c88 */
    c->eip = 0x9bc325u; recomp_jump(c, 0x6f0c20u); return;  /* 009bc325 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009bc330(X86 *RECOMP_CTX c) {
    {   /* 009bc330 PUSH 0x3e19999a */
        uint32_t v_ = 0x3e19999au;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009bc335 PUSH 0xa28768 */
        uint32_t v_ = 0xa28768u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae2c70u;  /* 009bc33a MOV ECX,0xae2c70 */
    {   /* 009bc33f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bc344u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9bc33fu; recomp_jump(c, 0x9bc344u); return;
}
__attribute__((noinline)) void fn_009bc344(X86 *RECOMP_CTX c) {
    {   /* 009bc344 PUSH 0x9e82e0 */
        uint32_t v_ = 0x9e82e0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009bc349 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9bc34eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9bc349u; recomp_jump(c, 0x9bc34eu); return;
}
__attribute__((noinline)) void fn_009bc34e(X86 *RECOMP_CTX c) {
    {   /* 009bc34e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bc34f RET */
}
__attribute__((noinline)) void fn_009bc350(X86 *RECOMP_CTX c) {
    {   /* 009bc350 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bc355u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9bc350u; recomp_jump(c, 0x9bc355u); return;
}
__attribute__((noinline)) void fn_009bc355(X86 *RECOMP_CTX c) {
    wr32(0xae2cbcu, (uint32_t)(c->r[0]));  /* 009bc355 MOV dword ptr [0xae2cbc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bc35a RET */
}
__attribute__((noinline)) void fn_009bc360(X86 *RECOMP_CTX c) {
    {   /* 009bc360 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bc365u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9bc360u; recomp_jump(c, 0x9bc365u); return;
}
__attribute__((noinline)) void fn_009bc365(X86 *RECOMP_CTX c) {
    wr32(0xae2ca0u, (uint32_t)(c->r[0]));  /* 009bc365 MOV dword ptr [0xae2ca0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bc36a RET */
}
__attribute__((noinline)) void fn_009bc370(X86 *RECOMP_CTX c) {
    {   /* 009bc370 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bc375u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9bc370u; recomp_jump(c, 0x9bc375u); return;
}
__attribute__((noinline)) void fn_009bc375(X86 *RECOMP_CTX c) {
    wr32(0xae2cb8u, (uint32_t)(c->r[0]));  /* 009bc375 MOV dword ptr [0xae2cb8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bc37a RET */
}
__attribute__((noinline)) void fn_009bc380(X86 *RECOMP_CTX c) {
    {   /* 009bc380 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bc385u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9bc380u; recomp_jump(c, 0x9bc385u); return;
}
__attribute__((noinline)) void fn_009bc385(X86 *RECOMP_CTX c) {
    wr32(0xae2ce0u, (uint32_t)(c->r[0]));  /* 009bc385 MOV dword ptr [0xae2ce0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bc38a RET */
}
__attribute__((noinline)) void fn_009bc390(X86 *RECOMP_CTX c) {
    {   /* 009bc390 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bc395u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9bc390u; recomp_jump(c, 0x9bc395u); return;
}
__attribute__((noinline)) void fn_009bc395(X86 *RECOMP_CTX c) {
    wr32(0xae2cc4u, (uint32_t)(c->r[0]));  /* 009bc395 MOV dword ptr [0xae2cc4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bc39a RET */
}
__attribute__((noinline)) void fn_009bc3a0(X86 *RECOMP_CTX c) {
    {   /* 009bc3a0 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bc3a5u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9bc3a0u; recomp_jump(c, 0x9bc3a5u); return;
}
__attribute__((noinline)) void fn_009bc3a5(X86 *RECOMP_CTX c) {
    wr32(0xae2c9cu, (uint32_t)(c->r[0]));  /* 009bc3a5 MOV dword ptr [0xae2c9c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bc3aa RET */
}
__attribute__((noinline)) void fn_009bc3b0(X86 *RECOMP_CTX c) {
    {   /* 009bc3b0 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bc3b5u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9bc3b0u; recomp_jump(c, 0x9bc3b5u); return;
}
__attribute__((noinline)) void fn_009bc3b5(X86 *RECOMP_CTX c) {
    wr32(0xae2cecu, (uint32_t)(c->r[0]));  /* 009bc3b5 MOV dword ptr [0xae2cec],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bc3ba RET */
}
__attribute__((noinline)) void fn_009bc3c0(X86 *RECOMP_CTX c) {
    {   /* 009bc3c0 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bc3c5u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9bc3c0u; recomp_jump(c, 0x9bc3c5u); return;
}
__attribute__((noinline)) void fn_009bc3c5(X86 *RECOMP_CTX c) {
    wr32(0xae2ca8u, (uint32_t)(c->r[0]));  /* 009bc3c5 MOV dword ptr [0xae2ca8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bc3ca RET */
}
__attribute__((noinline)) void fn_009bc3d0(X86 *RECOMP_CTX c) {
    {   /* 009bc3d0 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bc3d5u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9bc3d0u; recomp_jump(c, 0x9bc3d5u); return;
}
__attribute__((noinline)) void fn_009bc3d5(X86 *RECOMP_CTX c) {
    wr32(0xae2cb0u, (uint32_t)(c->r[0]));  /* 009bc3d5 MOV dword ptr [0xae2cb0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bc3da RET */
}
__attribute__((noinline)) void fn_009bc3e0(X86 *RECOMP_CTX c) {
    {   /* 009bc3e0 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bc3e5u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9bc3e0u; recomp_jump(c, 0x9bc3e5u); return;
}
__attribute__((noinline)) void fn_009bc3e5(X86 *RECOMP_CTX c) {
    wr32(0xae2cf0u, (uint32_t)(c->r[0]));  /* 009bc3e5 MOV dword ptr [0xae2cf0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bc3ea RET */
}
__attribute__((noinline)) void fn_009bc3f0(X86 *RECOMP_CTX c) {
    {   /* 009bc3f0 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bc3f5u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9bc3f0u; recomp_jump(c, 0x9bc3f5u); return;
}
__attribute__((noinline)) void fn_009bc3f5(X86 *RECOMP_CTX c) {
    wr32(0xae2cd8u, (uint32_t)(c->r[0]));  /* 009bc3f5 MOV dword ptr [0xae2cd8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bc3fa RET */
}
__attribute__((noinline)) void fn_009bc400(X86 *RECOMP_CTX c) {
    {   /* 009bc400 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bc405u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9bc400u; recomp_jump(c, 0x9bc405u); return;
}
__attribute__((noinline)) void fn_009bc405(X86 *RECOMP_CTX c) {
    wr32(0xae2cacu, (uint32_t)(c->r[0]));  /* 009bc405 MOV dword ptr [0xae2cac],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bc40a RET */
}
__attribute__((noinline)) void fn_009bc410(X86 *RECOMP_CTX c) {
    {   /* 009bc410 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bc415u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9bc410u; recomp_jump(c, 0x9bc415u); return;
}
__attribute__((noinline)) void fn_009bc415(X86 *RECOMP_CTX c) {
    wr32(0xae2ce8u, (uint32_t)(c->r[0]));  /* 009bc415 MOV dword ptr [0xae2ce8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bc41a RET */
}
__attribute__((noinline)) void fn_009bc420(X86 *RECOMP_CTX c) {
    {   /* 009bc420 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bc425u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9bc420u; recomp_jump(c, 0x9bc425u); return;
}
__attribute__((noinline)) void fn_009bc425(X86 *RECOMP_CTX c) {
    wr32(0xae2ca4u, (uint32_t)(c->r[0]));  /* 009bc425 MOV dword ptr [0xae2ca4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bc42a RET */
}
__attribute__((noinline)) void fn_009bc430(X86 *RECOMP_CTX c) {
    {   /* 009bc430 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bc435u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9bc430u; recomp_jump(c, 0x9bc435u); return;
}
__attribute__((noinline)) void fn_009bc435(X86 *RECOMP_CTX c) {
    wr32(0xae2cc0u, (uint32_t)(c->r[0]));  /* 009bc435 MOV dword ptr [0xae2cc0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bc43a RET */
}
__attribute__((noinline)) void fn_009bc440(X86 *RECOMP_CTX c) {
    {   /* 009bc440 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bc445u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9bc440u; recomp_jump(c, 0x9bc445u); return;
}
__attribute__((noinline)) void fn_009bc445(X86 *RECOMP_CTX c) {
    wr32(0xae2cd0u, (uint32_t)(c->r[0]));  /* 009bc445 MOV dword ptr [0xae2cd0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bc44a RET */
}
__attribute__((noinline)) void fn_009bc450(X86 *RECOMP_CTX c) {
    {   /* 009bc450 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bc455u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9bc450u; recomp_jump(c, 0x9bc455u); return;
}
__attribute__((noinline)) void fn_009bc455(X86 *RECOMP_CTX c) {
    wr32(0xae2cccu, (uint32_t)(c->r[0]));  /* 009bc455 MOV dword ptr [0xae2ccc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bc45a RET */
}
__attribute__((noinline)) void fn_009bc460(X86 *RECOMP_CTX c) {
    {   /* 009bc460 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bc465u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9bc460u; recomp_jump(c, 0x9bc465u); return;
}
__attribute__((noinline)) void fn_009bc465(X86 *RECOMP_CTX c) {
    wr32(0xae2cd4u, (uint32_t)(c->r[0]));  /* 009bc465 MOV dword ptr [0xae2cd4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bc46a RET */
}
__attribute__((noinline)) void fn_009bc470(X86 *RECOMP_CTX c) {
    {   /* 009bc470 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bc475u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9bc470u; recomp_jump(c, 0x9bc475u); return;
}
__attribute__((noinline)) void fn_009bc475(X86 *RECOMP_CTX c) {
    wr32(0xae2cc8u, (uint32_t)(c->r[0]));  /* 009bc475 MOV dword ptr [0xae2cc8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bc47a RET */
}
__attribute__((noinline)) void fn_009bc480(X86 *RECOMP_CTX c) {
    {   /* 009bc480 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bc485u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9bc480u; recomp_jump(c, 0x9bc485u); return;
}
__attribute__((noinline)) void fn_009bc485(X86 *RECOMP_CTX c) {
    wr32(0xae2cb4u, (uint32_t)(c->r[0]));  /* 009bc485 MOV dword ptr [0xae2cb4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bc48a RET */
}
__attribute__((noinline)) void fn_009bc490(X86 *RECOMP_CTX c) {
    {   /* 009bc490 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bc495u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9bc490u; recomp_jump(c, 0x9bc495u); return;
}
__attribute__((noinline)) void fn_009bc495(X86 *RECOMP_CTX c) {
    wr32(0xae2cdcu, (uint32_t)(c->r[0]));  /* 009bc495 MOV dword ptr [0xae2cdc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bc49a RET */
}
__attribute__((noinline)) void fn_009bc4a0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae2ce4u;  /* 009bc4a0 MOV ECX,0xae2ce4 */
    c->eip = 0x9bc4a5u; recomp_jump(c, 0x6f0c20u); return;  /* 009bc4a5 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009bc4b0(X86 *RECOMP_CTX c) {
    {   /* 009bc4b0 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bc4b5u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9bc4b0u; recomp_jump(c, 0x9bc4b5u); return;
}
__attribute__((noinline)) void fn_009bc4b5(X86 *RECOMP_CTX c) {
    wr32(0xae2d14u, (uint32_t)(c->r[0]));  /* 009bc4b5 MOV dword ptr [0xae2d14],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bc4ba RET */
}
__attribute__((noinline)) void fn_009bc4c0(X86 *RECOMP_CTX c) {
    {   /* 009bc4c0 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bc4c5u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9bc4c0u; recomp_jump(c, 0x9bc4c5u); return;
}
__attribute__((noinline)) void fn_009bc4c5(X86 *RECOMP_CTX c) {
    wr32(0xae2cf8u, (uint32_t)(c->r[0]));  /* 009bc4c5 MOV dword ptr [0xae2cf8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bc4ca RET */
}
__attribute__((noinline)) void fn_009bc4d0(X86 *RECOMP_CTX c) {
    {   /* 009bc4d0 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bc4d5u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9bc4d0u; recomp_jump(c, 0x9bc4d5u); return;
}
__attribute__((noinline)) void fn_009bc4d5(X86 *RECOMP_CTX c) {
    wr32(0xae2d10u, (uint32_t)(c->r[0]));  /* 009bc4d5 MOV dword ptr [0xae2d10],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bc4da RET */
}
__attribute__((noinline)) void fn_009bc4e0(X86 *RECOMP_CTX c) {
    {   /* 009bc4e0 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bc4e5u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9bc4e0u; recomp_jump(c, 0x9bc4e5u); return;
}
__attribute__((noinline)) void fn_009bc4e5(X86 *RECOMP_CTX c) {
    wr32(0xae2d38u, (uint32_t)(c->r[0]));  /* 009bc4e5 MOV dword ptr [0xae2d38],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bc4ea RET */
}
__attribute__((noinline)) void fn_009bc4f0(X86 *RECOMP_CTX c) {
    {   /* 009bc4f0 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bc4f5u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9bc4f0u; recomp_jump(c, 0x9bc4f5u); return;
}
__attribute__((noinline)) void fn_009bc4f5(X86 *RECOMP_CTX c) {
    wr32(0xae2d1cu, (uint32_t)(c->r[0]));  /* 009bc4f5 MOV dword ptr [0xae2d1c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bc4fa RET */
}
__attribute__((noinline)) void fn_009bc500(X86 *RECOMP_CTX c) {
    {   /* 009bc500 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bc505u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9bc500u; recomp_jump(c, 0x9bc505u); return;
}
__attribute__((noinline)) void fn_009bc505(X86 *RECOMP_CTX c) {
    wr32(0xae2cf4u, (uint32_t)(c->r[0]));  /* 009bc505 MOV dword ptr [0xae2cf4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bc50a RET */
}
__attribute__((noinline)) void fn_009bc510(X86 *RECOMP_CTX c) {
    {   /* 009bc510 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bc515u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9bc510u; recomp_jump(c, 0x9bc515u); return;
}
__attribute__((noinline)) void fn_009bc515(X86 *RECOMP_CTX c) {
    wr32(0xae2d44u, (uint32_t)(c->r[0]));  /* 009bc515 MOV dword ptr [0xae2d44],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bc51a RET */
}
__attribute__((noinline)) void fn_009bc520(X86 *RECOMP_CTX c) {
    {   /* 009bc520 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bc525u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9bc520u; recomp_jump(c, 0x9bc525u); return;
}
__attribute__((noinline)) void fn_009bc525(X86 *RECOMP_CTX c) {
    wr32(0xae2d00u, (uint32_t)(c->r[0]));  /* 009bc525 MOV dword ptr [0xae2d00],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bc52a RET */
}
__attribute__((noinline)) void fn_009bc530(X86 *RECOMP_CTX c) {
    {   /* 009bc530 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bc535u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9bc530u; recomp_jump(c, 0x9bc535u); return;
}
__attribute__((noinline)) void fn_009bc535(X86 *RECOMP_CTX c) {
    wr32(0xae2d08u, (uint32_t)(c->r[0]));  /* 009bc535 MOV dword ptr [0xae2d08],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bc53a RET */
}
__attribute__((noinline)) void fn_009bc540(X86 *RECOMP_CTX c) {
    {   /* 009bc540 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bc545u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9bc540u; recomp_jump(c, 0x9bc545u); return;
}
__attribute__((noinline)) void fn_009bc545(X86 *RECOMP_CTX c) {
    wr32(0xae2d48u, (uint32_t)(c->r[0]));  /* 009bc545 MOV dword ptr [0xae2d48],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bc54a RET */
}
__attribute__((noinline)) void fn_009bc550(X86 *RECOMP_CTX c) {
    {   /* 009bc550 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bc555u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9bc550u; recomp_jump(c, 0x9bc555u); return;
}
__attribute__((noinline)) void fn_009bc555(X86 *RECOMP_CTX c) {
    wr32(0xae2d30u, (uint32_t)(c->r[0]));  /* 009bc555 MOV dword ptr [0xae2d30],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bc55a RET */
}
__attribute__((noinline)) void fn_009bc560(X86 *RECOMP_CTX c) {
    {   /* 009bc560 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bc565u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9bc560u; recomp_jump(c, 0x9bc565u); return;
}
__attribute__((noinline)) void fn_009bc565(X86 *RECOMP_CTX c) {
    wr32(0xae2d04u, (uint32_t)(c->r[0]));  /* 009bc565 MOV dword ptr [0xae2d04],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bc56a RET */
}
__attribute__((noinline)) void fn_009bc570(X86 *RECOMP_CTX c) {
    {   /* 009bc570 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bc575u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9bc570u; recomp_jump(c, 0x9bc575u); return;
}
__attribute__((noinline)) void fn_009bc575(X86 *RECOMP_CTX c) {
    wr32(0xae2d40u, (uint32_t)(c->r[0]));  /* 009bc575 MOV dword ptr [0xae2d40],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bc57a RET */
}
__attribute__((noinline)) void fn_009bc580(X86 *RECOMP_CTX c) {
    {   /* 009bc580 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bc585u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9bc580u; recomp_jump(c, 0x9bc585u); return;
}
__attribute__((noinline)) void fn_009bc585(X86 *RECOMP_CTX c) {
    wr32(0xae2cfcu, (uint32_t)(c->r[0]));  /* 009bc585 MOV dword ptr [0xae2cfc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bc58a RET */
}
__attribute__((noinline)) void fn_009bc590(X86 *RECOMP_CTX c) {
    {   /* 009bc590 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bc595u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9bc590u; recomp_jump(c, 0x9bc595u); return;
}
__attribute__((noinline)) void fn_009bc595(X86 *RECOMP_CTX c) {
    wr32(0xae2d18u, (uint32_t)(c->r[0]));  /* 009bc595 MOV dword ptr [0xae2d18],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bc59a RET */
}
__attribute__((noinline)) void fn_009bc5a0(X86 *RECOMP_CTX c) {
    {   /* 009bc5a0 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bc5a5u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9bc5a0u; recomp_jump(c, 0x9bc5a5u); return;
}
__attribute__((noinline)) void fn_009bc5a5(X86 *RECOMP_CTX c) {
    wr32(0xae2d28u, (uint32_t)(c->r[0]));  /* 009bc5a5 MOV dword ptr [0xae2d28],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bc5aa RET */
}
__attribute__((noinline)) void fn_009bc5b0(X86 *RECOMP_CTX c) {
    {   /* 009bc5b0 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bc5b5u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9bc5b0u; recomp_jump(c, 0x9bc5b5u); return;
}
__attribute__((noinline)) void fn_009bc5b5(X86 *RECOMP_CTX c) {
    wr32(0xae2d24u, (uint32_t)(c->r[0]));  /* 009bc5b5 MOV dword ptr [0xae2d24],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bc5ba RET */
}
__attribute__((noinline)) void fn_009bc5c0(X86 *RECOMP_CTX c) {
    {   /* 009bc5c0 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bc5c5u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9bc5c0u; recomp_jump(c, 0x9bc5c5u); return;
}
__attribute__((noinline)) void fn_009bc5c5(X86 *RECOMP_CTX c) {
    wr32(0xae2d2cu, (uint32_t)(c->r[0]));  /* 009bc5c5 MOV dword ptr [0xae2d2c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bc5ca RET */
}
__attribute__((noinline)) void fn_009bc5d0(X86 *RECOMP_CTX c) {
    {   /* 009bc5d0 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bc5d5u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9bc5d0u; recomp_jump(c, 0x9bc5d5u); return;
}
__attribute__((noinline)) void fn_009bc5d5(X86 *RECOMP_CTX c) {
    wr32(0xae2d20u, (uint32_t)(c->r[0]));  /* 009bc5d5 MOV dword ptr [0xae2d20],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bc5da RET */
}
__attribute__((noinline)) void fn_009bc5e0(X86 *RECOMP_CTX c) {
    {   /* 009bc5e0 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bc5e5u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9bc5e0u; recomp_jump(c, 0x9bc5e5u); return;
}
__attribute__((noinline)) void fn_009bc5e5(X86 *RECOMP_CTX c) {
    wr32(0xae2d0cu, (uint32_t)(c->r[0]));  /* 009bc5e5 MOV dword ptr [0xae2d0c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bc5ea RET */
}
__attribute__((noinline)) void fn_009bc5f0(X86 *RECOMP_CTX c) {
    {   /* 009bc5f0 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bc5f5u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9bc5f0u; recomp_jump(c, 0x9bc5f5u); return;
}
__attribute__((noinline)) void fn_009bc5f5(X86 *RECOMP_CTX c) {
    wr32(0xae2d34u, (uint32_t)(c->r[0]));  /* 009bc5f5 MOV dword ptr [0xae2d34],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bc5fa RET */
}
__attribute__((noinline)) void fn_009bc600(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae2d3cu;  /* 009bc600 MOV ECX,0xae2d3c */
    c->eip = 0x9bc605u; recomp_jump(c, 0x6f0c20u); return;  /* 009bc605 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009bc610(X86 *RECOMP_CTX c) {
    {   /* 009bc610 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bc615u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9bc610u; recomp_jump(c, 0x9bc615u); return;
}
__attribute__((noinline)) void fn_009bc615(X86 *RECOMP_CTX c) {
    wr32(0xae2d9cu, (uint32_t)(c->r[0]));  /* 009bc615 MOV dword ptr [0xae2d9c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bc61a RET */
}
__attribute__((noinline)) void fn_009bc620(X86 *RECOMP_CTX c) {
    {   /* 009bc620 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bc625u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9bc620u; recomp_jump(c, 0x9bc625u); return;
}
__attribute__((noinline)) void fn_009bc625(X86 *RECOMP_CTX c) {
    wr32(0xae2d78u, (uint32_t)(c->r[0]));  /* 009bc625 MOV dword ptr [0xae2d78],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bc62a RET */
}
__attribute__((noinline)) void fn_009bc630(X86 *RECOMP_CTX c) {
    {   /* 009bc630 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bc635u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9bc630u; recomp_jump(c, 0x9bc635u); return;
}
__attribute__((noinline)) void fn_009bc635(X86 *RECOMP_CTX c) {
    wr32(0xae2d90u, (uint32_t)(c->r[0]));  /* 009bc635 MOV dword ptr [0xae2d90],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bc63a RET */
}
__attribute__((noinline)) void fn_009bc640(X86 *RECOMP_CTX c) {
    {   /* 009bc640 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bc645u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9bc640u; recomp_jump(c, 0x9bc645u); return;
}
__attribute__((noinline)) void fn_009bc645(X86 *RECOMP_CTX c) {
    wr32(0xae2de0u, (uint32_t)(c->r[0]));  /* 009bc645 MOV dword ptr [0xae2de0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bc64a RET */
}
__attribute__((noinline)) void fn_009bc650(X86 *RECOMP_CTX c) {
    {   /* 009bc650 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bc655u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9bc650u; recomp_jump(c, 0x9bc655u); return;
}
__attribute__((noinline)) void fn_009bc655(X86 *RECOMP_CTX c) {
    wr32(0xae2dacu, (uint32_t)(c->r[0]));  /* 009bc655 MOV dword ptr [0xae2dac],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bc65a RET */
}
__attribute__((noinline)) void fn_009bc660(X86 *RECOMP_CTX c) {
    {   /* 009bc660 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bc665u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9bc660u; recomp_jump(c, 0x9bc665u); return;
}
__attribute__((noinline)) void fn_009bc665(X86 *RECOMP_CTX c) {
    wr32(0xae2d6cu, (uint32_t)(c->r[0]));  /* 009bc665 MOV dword ptr [0xae2d6c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bc66a RET */
}
__attribute__((noinline)) void fn_009bc670(X86 *RECOMP_CTX c) {
    {   /* 009bc670 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bc675u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9bc670u; recomp_jump(c, 0x9bc675u); return;
}
__attribute__((noinline)) void fn_009bc675(X86 *RECOMP_CTX c) {
    wr32(0xae2df4u, (uint32_t)(c->r[0]));  /* 009bc675 MOV dword ptr [0xae2df4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bc67a RET */
}
__attribute__((noinline)) void fn_009bc680(X86 *RECOMP_CTX c) {
    {   /* 009bc680 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bc685u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9bc680u; recomp_jump(c, 0x9bc685u); return;
}
__attribute__((noinline)) void fn_009bc685(X86 *RECOMP_CTX c) {
    wr32(0xae2d80u, (uint32_t)(c->r[0]));  /* 009bc685 MOV dword ptr [0xae2d80],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bc68a RET */
}
__attribute__((noinline)) void fn_009bc690(X86 *RECOMP_CTX c) {
    {   /* 009bc690 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bc695u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9bc690u; recomp_jump(c, 0x9bc695u); return;
}
__attribute__((noinline)) void fn_009bc695(X86 *RECOMP_CTX c) {
    wr32(0xae2d88u, (uint32_t)(c->r[0]));  /* 009bc695 MOV dword ptr [0xae2d88],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bc69a RET */
}
__attribute__((noinline)) void fn_009bc6a0(X86 *RECOMP_CTX c) {
    {   /* 009bc6a0 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bc6a5u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9bc6a0u; recomp_jump(c, 0x9bc6a5u); return;
}
__attribute__((noinline)) void fn_009bc6a5(X86 *RECOMP_CTX c) {
    wr32(0xae2df8u, (uint32_t)(c->r[0]));  /* 009bc6a5 MOV dword ptr [0xae2df8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bc6aa RET */
}
__attribute__((noinline)) void fn_009bc6b0(X86 *RECOMP_CTX c) {
    {   /* 009bc6b0 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bc6b5u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9bc6b0u; recomp_jump(c, 0x9bc6b5u); return;
}
__attribute__((noinline)) void fn_009bc6b5(X86 *RECOMP_CTX c) {
    wr32(0xae2dd0u, (uint32_t)(c->r[0]));  /* 009bc6b5 MOV dword ptr [0xae2dd0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bc6ba RET */
}
__attribute__((noinline)) void fn_009bc6c0(X86 *RECOMP_CTX c) {
    {   /* 009bc6c0 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bc6c5u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9bc6c0u; recomp_jump(c, 0x9bc6c5u); return;
}
__attribute__((noinline)) void fn_009bc6c5(X86 *RECOMP_CTX c) {
    wr32(0xae2d84u, (uint32_t)(c->r[0]));  /* 009bc6c5 MOV dword ptr [0xae2d84],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bc6ca RET */
}
__attribute__((noinline)) void fn_009bc6d0(X86 *RECOMP_CTX c) {
    {   /* 009bc6d0 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bc6d5u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9bc6d0u; recomp_jump(c, 0x9bc6d5u); return;
}
__attribute__((noinline)) void fn_009bc6d5(X86 *RECOMP_CTX c) {
    wr32(0xae2df0u, (uint32_t)(c->r[0]));  /* 009bc6d5 MOV dword ptr [0xae2df0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bc6da RET */
}
__attribute__((noinline)) void fn_009bc6e0(X86 *RECOMP_CTX c) {
    {   /* 009bc6e0 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bc6e5u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9bc6e0u; recomp_jump(c, 0x9bc6e5u); return;
}
__attribute__((noinline)) void fn_009bc6e5(X86 *RECOMP_CTX c) {
    wr32(0xae2d7cu, (uint32_t)(c->r[0]));  /* 009bc6e5 MOV dword ptr [0xae2d7c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bc6ea RET */
}
__attribute__((noinline)) void fn_009bc6f0(X86 *RECOMP_CTX c) {
    {   /* 009bc6f0 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bc6f5u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9bc6f0u; recomp_jump(c, 0x9bc6f5u); return;
}
__attribute__((noinline)) void fn_009bc6f5(X86 *RECOMP_CTX c) {
    wr32(0xae2da0u, (uint32_t)(c->r[0]));  /* 009bc6f5 MOV dword ptr [0xae2da0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bc6fa RET */
}
__attribute__((noinline)) void fn_009bc700(X86 *RECOMP_CTX c) {
    {   /* 009bc700 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bc705u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9bc700u; recomp_jump(c, 0x9bc705u); return;
}
__attribute__((noinline)) void fn_009bc705(X86 *RECOMP_CTX c) {
    wr32(0xae2dc0u, (uint32_t)(c->r[0]));  /* 009bc705 MOV dword ptr [0xae2dc0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bc70a RET */
}
__attribute__((noinline)) void fn_009bc710(X86 *RECOMP_CTX c) {
    {   /* 009bc710 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bc715u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9bc710u; recomp_jump(c, 0x9bc715u); return;
}
__attribute__((noinline)) void fn_009bc715(X86 *RECOMP_CTX c) {
    wr32(0xae2dbcu, (uint32_t)(c->r[0]));  /* 009bc715 MOV dword ptr [0xae2dbc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bc71a RET */
}
__attribute__((noinline)) void fn_009bc720(X86 *RECOMP_CTX c) {
    {   /* 009bc720 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bc725u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9bc720u; recomp_jump(c, 0x9bc725u); return;
}
__attribute__((noinline)) void fn_009bc725(X86 *RECOMP_CTX c) {
    wr32(0xae2dccu, (uint32_t)(c->r[0]));  /* 009bc725 MOV dword ptr [0xae2dcc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bc72a RET */
}
__attribute__((noinline)) void fn_009bc730(X86 *RECOMP_CTX c) {
    {   /* 009bc730 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bc735u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9bc730u; recomp_jump(c, 0x9bc735u); return;
}
__attribute__((noinline)) void fn_009bc735(X86 *RECOMP_CTX c) {
    wr32(0xae2db0u, (uint32_t)(c->r[0]));  /* 009bc735 MOV dword ptr [0xae2db0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bc73a RET */
}
__attribute__((noinline)) void fn_009bc740(X86 *RECOMP_CTX c) {
    {   /* 009bc740 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bc745u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9bc740u; recomp_jump(c, 0x9bc745u); return;
}
__attribute__((noinline)) void fn_009bc745(X86 *RECOMP_CTX c) {
    wr32(0xae2d8cu, (uint32_t)(c->r[0]));  /* 009bc745 MOV dword ptr [0xae2d8c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bc74a RET */
}
__attribute__((noinline)) void fn_009bc750(X86 *RECOMP_CTX c) {
    {   /* 009bc750 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bc755u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9bc750u; recomp_jump(c, 0x9bc755u); return;
}
__attribute__((noinline)) void fn_009bc755(X86 *RECOMP_CTX c) {
    wr32(0xae2dd4u, (uint32_t)(c->r[0]));  /* 009bc755 MOV dword ptr [0xae2dd4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bc75a RET */
}
__attribute__((noinline)) void fn_009bc760(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae2decu;  /* 009bc760 MOV ECX,0xae2dec */
    c->eip = 0x9bc765u; recomp_jump(c, 0x6f0c20u); return;  /* 009bc765 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009bc770(X86 *RECOMP_CTX c) {
    {   /* 009bc770 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009bc772 PUSH 0xa28bc8 */
        uint32_t v_ = 0xa28bc8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae2dc4u;  /* 009bc777 MOV ECX,0xae2dc4 */
    {   /* 009bc77c CALL 0x4042f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bc781u);
        recomp_call(c, 0x4042f0u);
    }
    c->eip = 0x9bc77cu; recomp_jump(c, 0x9bc781u); return;
}
__attribute__((noinline)) void fn_009bc781(X86 *RECOMP_CTX c) {
    {   /* 009bc781 PUSH 0x9e82f0 */
        uint32_t v_ = 0x9e82f0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009bc786 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9bc78bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9bc786u; recomp_jump(c, 0x9bc78bu); return;
}
__attribute__((noinline)) void fn_009bc78b(X86 *RECOMP_CTX c) {
    {   /* 009bc78b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bc78c RET */
}
__attribute__((noinline)) void fn_009bc790(X86 *RECOMP_CTX c) {
    {   /* 009bc790 PUSH 0x3d75c28f */
        uint32_t v_ = 0x3d75c28fu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009bc795 PUSH 0xa28be8 */
        uint32_t v_ = 0xa28be8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae2de4u;  /* 009bc79a MOV ECX,0xae2de4 */
    {   /* 009bc79f CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bc7a4u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9bc79fu; recomp_jump(c, 0x9bc7a4u); return;
}
__attribute__((noinline)) void fn_009bc7a4(X86 *RECOMP_CTX c) {
    {   /* 009bc7a4 PUSH 0x9e8300 */
        uint32_t v_ = 0x9e8300u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009bc7a9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9bc7aeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9bc7a9u; recomp_jump(c, 0x9bc7aeu); return;
}
__attribute__((noinline)) void fn_009bc7ae(X86 *RECOMP_CTX c) {
    {   /* 009bc7ae POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bc7af RET */
}
__attribute__((noinline)) void fn_009bc7b0(X86 *RECOMP_CTX c) {
    {   /* 009bc7b0 PUSH 0x3eb33333 */
        uint32_t v_ = 0x3eb33333u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009bc7b5 PUSH 0xa28c08 */
        uint32_t v_ = 0xa28c08u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae2dd8u;  /* 009bc7ba MOV ECX,0xae2dd8 */
    {   /* 009bc7bf CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bc7c4u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9bc7bfu; recomp_jump(c, 0x9bc7c4u); return;
}
__attribute__((noinline)) void fn_009bc7c4(X86 *RECOMP_CTX c) {
    {   /* 009bc7c4 PUSH 0x9e8310 */
        uint32_t v_ = 0x9e8310u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009bc7c9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9bc7ceu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9bc7c9u; recomp_jump(c, 0x9bc7ceu); return;
}
__attribute__((noinline)) void fn_009bc7ce(X86 *RECOMP_CTX c) {
    {   /* 009bc7ce POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bc7cf RET */
}
__attribute__((noinline)) void fn_009bc7d0(X86 *RECOMP_CTX c) {
    {   /* 009bc7d0 PUSH 0x3ee147ae */
        uint32_t v_ = 0x3ee147aeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009bc7d5 PUSH 0xa28c28 */
        uint32_t v_ = 0xa28c28u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae2d94u;  /* 009bc7da MOV ECX,0xae2d94 */
    {   /* 009bc7df CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bc7e4u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9bc7dfu; recomp_jump(c, 0x9bc7e4u); return;
}
__attribute__((noinline)) void fn_009bc7e4(X86 *RECOMP_CTX c) {
    {   /* 009bc7e4 PUSH 0x9e8320 */
        uint32_t v_ = 0x9e8320u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009bc7e9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9bc7eeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9bc7e9u; recomp_jump(c, 0x9bc7eeu); return;
}
__attribute__((noinline)) void fn_009bc7ee(X86 *RECOMP_CTX c) {
    {   /* 009bc7ee POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bc7ef RET */
}
__attribute__((noinline)) void fn_009bc7f0(X86 *RECOMP_CTX c) {
    {   /* 009bc7f0 PUSH 0x3e19999a */
        uint32_t v_ = 0x3e19999au;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009bc7f5 PUSH 0xa28c48 */
        uint32_t v_ = 0xa28c48u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae2d5cu;  /* 009bc7fa MOV ECX,0xae2d5c */
    {   /* 009bc7ff CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bc804u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9bc7ffu; recomp_jump(c, 0x9bc804u); return;
}
__attribute__((noinline)) void fn_009bc804(X86 *RECOMP_CTX c) {
    {   /* 009bc804 PUSH 0x9e8330 */
        uint32_t v_ = 0x9e8330u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009bc809 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9bc80eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9bc809u; recomp_jump(c, 0x9bc80eu); return;
}
__attribute__((noinline)) void fn_009bc80e(X86 *RECOMP_CTX c) {
    {   /* 009bc80e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bc80f RET */
}
__attribute__((noinline)) void fn_009bc810(X86 *RECOMP_CTX c) {
    {   /* 009bc810 PUSH 0x41700000 */
        uint32_t v_ = 0x41700000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009bc815 PUSH 0xa28c68 */
        uint32_t v_ = 0xa28c68u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae2da4u;  /* 009bc81a MOV ECX,0xae2da4 */
    {   /* 009bc81f CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bc824u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9bc81fu; recomp_jump(c, 0x9bc824u); return;
}
__attribute__((noinline)) void fn_009bc824(X86 *RECOMP_CTX c) {
    {   /* 009bc824 PUSH 0x9e8340 */
        uint32_t v_ = 0x9e8340u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009bc829 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9bc82eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9bc829u; recomp_jump(c, 0x9bc82eu); return;
}
__attribute__((noinline)) void fn_009bc82e(X86 *RECOMP_CTX c) {
    {   /* 009bc82e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bc82f RET */
}
__attribute__((noinline)) void fn_009bc830(X86 *RECOMP_CTX c) {
    {   /* 009bc830 PUSH 0x9c4 */
        uint32_t v_ = 0x9c4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009bc835 PUSH 0xa28c88 */
        uint32_t v_ = 0xa28c88u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae2d70u;  /* 009bc83a MOV ECX,0xae2d70 */
    {   /* 009bc83f CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bc844u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9bc83fu; recomp_jump(c, 0x9bc844u); return;
}
__attribute__((noinline)) void fn_009bc844(X86 *RECOMP_CTX c) {
    {   /* 009bc844 PUSH 0x9e8350 */
        uint32_t v_ = 0x9e8350u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009bc849 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9bc84eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9bc849u; recomp_jump(c, 0x9bc84eu); return;
}
__attribute__((noinline)) void fn_009bc84e(X86 *RECOMP_CTX c) {
    {   /* 009bc84e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bc84f RET */
}
__attribute__((noinline)) void fn_009bc850(X86 *RECOMP_CTX c) {
    {   /* 009bc850 PUSH 0x64 */
        uint32_t v_ = 0x64u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009bc852 PUSH 0xa28cac */
        uint32_t v_ = 0xa28cacu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae2db4u;  /* 009bc857 MOV ECX,0xae2db4 */
    {   /* 009bc85c CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bc861u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9bc85cu; recomp_jump(c, 0x9bc861u); return;
}
__attribute__((noinline)) void fn_009bc861(X86 *RECOMP_CTX c) {
    {   /* 009bc861 PUSH 0x9e8360 */
        uint32_t v_ = 0x9e8360u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009bc866 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9bc86bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9bc866u; recomp_jump(c, 0x9bc86bu); return;
}
__attribute__((noinline)) void fn_009bc86b(X86 *RECOMP_CTX c) {
    {   /* 009bc86b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bc86c RET */
}
__attribute__((noinline)) void fn_009bc870(X86 *RECOMP_CTX c) {
    {   /* 009bc870 PUSH 0xa */
        uint32_t v_ = 0xau;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009bc872 PUSH 0xa28cd4 */
        uint32_t v_ = 0xa28cd4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae2d64u;  /* 009bc877 MOV ECX,0xae2d64 */
    {   /* 009bc87c CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bc881u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9bc87cu; recomp_jump(c, 0x9bc881u); return;
}
__attribute__((noinline)) void fn_009bc881(X86 *RECOMP_CTX c) {
    {   /* 009bc881 PUSH 0x9e8370 */
        uint32_t v_ = 0x9e8370u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009bc886 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9bc88bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9bc886u; recomp_jump(c, 0x9bc88bu); return;
}
__attribute__((noinline)) void fn_009bc88b(X86 *RECOMP_CTX c) {
    {   /* 009bc88b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bc88c RET */
}
__attribute__((noinline)) void fn_009bc890(X86 *RECOMP_CTX c) {
    {   /* 009bc890 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bc895u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9bc890u; recomp_jump(c, 0x9bc895u); return;
}
__attribute__((noinline)) void fn_009bc895(X86 *RECOMP_CTX c) {
    wr32(0xae2e24u, (uint32_t)(c->r[0]));  /* 009bc895 MOV dword ptr [0xae2e24],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bc89a RET */
}
__attribute__((noinline)) void fn_009bc8a0(X86 *RECOMP_CTX c) {
    {   /* 009bc8a0 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bc8a5u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9bc8a0u; recomp_jump(c, 0x9bc8a5u); return;
}
__attribute__((noinline)) void fn_009bc8a5(X86 *RECOMP_CTX c) {
    wr32(0xae2e08u, (uint32_t)(c->r[0]));  /* 009bc8a5 MOV dword ptr [0xae2e08],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bc8aa RET */
}
__attribute__((noinline)) void fn_009bc8b0(X86 *RECOMP_CTX c) {
    {   /* 009bc8b0 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bc8b5u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9bc8b0u; recomp_jump(c, 0x9bc8b5u); return;
}
__attribute__((noinline)) void fn_009bc8b5(X86 *RECOMP_CTX c) {
    wr32(0xae2e20u, (uint32_t)(c->r[0]));  /* 009bc8b5 MOV dword ptr [0xae2e20],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bc8ba RET */
}
__attribute__((noinline)) void fn_009bc8c0(X86 *RECOMP_CTX c) {
    {   /* 009bc8c0 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bc8c5u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9bc8c0u; recomp_jump(c, 0x9bc8c5u); return;
}
__attribute__((noinline)) void fn_009bc8c5(X86 *RECOMP_CTX c) {
    wr32(0xae2e48u, (uint32_t)(c->r[0]));  /* 009bc8c5 MOV dword ptr [0xae2e48],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bc8ca RET */
}
__attribute__((noinline)) void fn_009bc8d0(X86 *RECOMP_CTX c) {
    {   /* 009bc8d0 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bc8d5u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9bc8d0u; recomp_jump(c, 0x9bc8d5u); return;
}
__attribute__((noinline)) void fn_009bc8d5(X86 *RECOMP_CTX c) {
    wr32(0xae2e2cu, (uint32_t)(c->r[0]));  /* 009bc8d5 MOV dword ptr [0xae2e2c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bc8da RET */
}
__attribute__((noinline)) void fn_009bc8e0(X86 *RECOMP_CTX c) {
    {   /* 009bc8e0 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bc8e5u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9bc8e0u; recomp_jump(c, 0x9bc8e5u); return;
}
__attribute__((noinline)) void fn_009bc8e5(X86 *RECOMP_CTX c) {
    wr32(0xae2e04u, (uint32_t)(c->r[0]));  /* 009bc8e5 MOV dword ptr [0xae2e04],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bc8ea RET */
}
__attribute__((noinline)) void fn_009bc8f0(X86 *RECOMP_CTX c) {
    {   /* 009bc8f0 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bc8f5u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9bc8f0u; recomp_jump(c, 0x9bc8f5u); return;
}
__attribute__((noinline)) void fn_009bc8f5(X86 *RECOMP_CTX c) {
    wr32(0xae2e54u, (uint32_t)(c->r[0]));  /* 009bc8f5 MOV dword ptr [0xae2e54],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bc8fa RET */
}
__attribute__((noinline)) void fn_009bc900(X86 *RECOMP_CTX c) {
    {   /* 009bc900 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bc905u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9bc900u; recomp_jump(c, 0x9bc905u); return;
}
__attribute__((noinline)) void fn_009bc905(X86 *RECOMP_CTX c) {
    wr32(0xae2e10u, (uint32_t)(c->r[0]));  /* 009bc905 MOV dword ptr [0xae2e10],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bc90a RET */
}
__attribute__((noinline)) void fn_009bc910(X86 *RECOMP_CTX c) {
    {   /* 009bc910 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bc915u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9bc910u; recomp_jump(c, 0x9bc915u); return;
}
__attribute__((noinline)) void fn_009bc915(X86 *RECOMP_CTX c) {
    wr32(0xae2e18u, (uint32_t)(c->r[0]));  /* 009bc915 MOV dword ptr [0xae2e18],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bc91a RET */
}
__attribute__((noinline)) void fn_009bc920(X86 *RECOMP_CTX c) {
    {   /* 009bc920 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bc925u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9bc920u; recomp_jump(c, 0x9bc925u); return;
}
__attribute__((noinline)) void fn_009bc925(X86 *RECOMP_CTX c) {
    wr32(0xae2e58u, (uint32_t)(c->r[0]));  /* 009bc925 MOV dword ptr [0xae2e58],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bc92a RET */
}
__attribute__((noinline)) void fn_009bc930(X86 *RECOMP_CTX c) {
    {   /* 009bc930 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bc935u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9bc930u; recomp_jump(c, 0x9bc935u); return;
}
__attribute__((noinline)) void fn_009bc935(X86 *RECOMP_CTX c) {
    wr32(0xae2e40u, (uint32_t)(c->r[0]));  /* 009bc935 MOV dword ptr [0xae2e40],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bc93a RET */
}
__attribute__((noinline)) void fn_009bc940(X86 *RECOMP_CTX c) {
    {   /* 009bc940 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bc945u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9bc940u; recomp_jump(c, 0x9bc945u); return;
}
__attribute__((noinline)) void fn_009bc945(X86 *RECOMP_CTX c) {
    wr32(0xae2e14u, (uint32_t)(c->r[0]));  /* 009bc945 MOV dword ptr [0xae2e14],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bc94a RET */
}
__attribute__((noinline)) void fn_009bc950(X86 *RECOMP_CTX c) {
    {   /* 009bc950 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bc955u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9bc950u; recomp_jump(c, 0x9bc955u); return;
}
__attribute__((noinline)) void fn_009bc955(X86 *RECOMP_CTX c) {
    wr32(0xae2e50u, (uint32_t)(c->r[0]));  /* 009bc955 MOV dword ptr [0xae2e50],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bc95a RET */
}
__attribute__((noinline)) void fn_009bc960(X86 *RECOMP_CTX c) {
    {   /* 009bc960 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bc965u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9bc960u; recomp_jump(c, 0x9bc965u); return;
}
__attribute__((noinline)) void fn_009bc965(X86 *RECOMP_CTX c) {
    wr32(0xae2e0cu, (uint32_t)(c->r[0]));  /* 009bc965 MOV dword ptr [0xae2e0c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bc96a RET */
}
__attribute__((noinline)) void fn_009bc970(X86 *RECOMP_CTX c) {
    {   /* 009bc970 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bc975u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9bc970u; recomp_jump(c, 0x9bc975u); return;
}
__attribute__((noinline)) void fn_009bc975(X86 *RECOMP_CTX c) {
    wr32(0xae2e28u, (uint32_t)(c->r[0]));  /* 009bc975 MOV dword ptr [0xae2e28],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bc97a RET */
}
__attribute__((noinline)) void fn_009bc980(X86 *RECOMP_CTX c) {
    {   /* 009bc980 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bc985u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9bc980u; recomp_jump(c, 0x9bc985u); return;
}
__attribute__((noinline)) void fn_009bc985(X86 *RECOMP_CTX c) {
    wr32(0xae2e38u, (uint32_t)(c->r[0]));  /* 009bc985 MOV dword ptr [0xae2e38],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bc98a RET */
}
__attribute__((noinline)) void fn_009bc990(X86 *RECOMP_CTX c) {
    {   /* 009bc990 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bc995u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9bc990u; recomp_jump(c, 0x9bc995u); return;
}
__attribute__((noinline)) void fn_009bc995(X86 *RECOMP_CTX c) {
    wr32(0xae2e34u, (uint32_t)(c->r[0]));  /* 009bc995 MOV dword ptr [0xae2e34],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bc99a RET */
}
__attribute__((noinline)) void fn_009bc9a0(X86 *RECOMP_CTX c) {
    {   /* 009bc9a0 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bc9a5u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9bc9a0u; recomp_jump(c, 0x9bc9a5u); return;
}
__attribute__((noinline)) void fn_009bc9a5(X86 *RECOMP_CTX c) {
    wr32(0xae2e3cu, (uint32_t)(c->r[0]));  /* 009bc9a5 MOV dword ptr [0xae2e3c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bc9aa RET */
}
__attribute__((noinline)) void fn_009bc9b0(X86 *RECOMP_CTX c) {
    {   /* 009bc9b0 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bc9b5u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9bc9b0u; recomp_jump(c, 0x9bc9b5u); return;
}
__attribute__((noinline)) void fn_009bc9b5(X86 *RECOMP_CTX c) {
    wr32(0xae2e30u, (uint32_t)(c->r[0]));  /* 009bc9b5 MOV dword ptr [0xae2e30],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bc9ba RET */
}
__attribute__((noinline)) void fn_009bc9c0(X86 *RECOMP_CTX c) {
    {   /* 009bc9c0 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bc9c5u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9bc9c0u; recomp_jump(c, 0x9bc9c5u); return;
}
__attribute__((noinline)) void fn_009bc9c5(X86 *RECOMP_CTX c) {
    wr32(0xae2e1cu, (uint32_t)(c->r[0]));  /* 009bc9c5 MOV dword ptr [0xae2e1c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bc9ca RET */
}
__attribute__((noinline)) void fn_009bc9d0(X86 *RECOMP_CTX c) {
    {   /* 009bc9d0 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bc9d5u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9bc9d0u; recomp_jump(c, 0x9bc9d5u); return;
}
__attribute__((noinline)) void fn_009bc9d5(X86 *RECOMP_CTX c) {
    wr32(0xae2e44u, (uint32_t)(c->r[0]));  /* 009bc9d5 MOV dword ptr [0xae2e44],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bc9da RET */
}
__attribute__((noinline)) void fn_009bc9e0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae2e4cu;  /* 009bc9e0 MOV ECX,0xae2e4c */
    c->eip = 0x9bc9e5u; recomp_jump(c, 0x6f0c20u); return;  /* 009bc9e5 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009bc9f0(X86 *RECOMP_CTX c) {
    {   /* 009bc9f0 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bc9f5u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9bc9f0u; recomp_jump(c, 0x9bc9f5u); return;
}
__attribute__((noinline)) void fn_009bc9f5(X86 *RECOMP_CTX c) {
    wr32(0xae2e8cu, (uint32_t)(c->r[0]));  /* 009bc9f5 MOV dword ptr [0xae2e8c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bc9fa RET */
}
__attribute__((noinline)) void fn_009bca00(X86 *RECOMP_CTX c) {
    {   /* 009bca00 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bca05u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9bca00u; recomp_jump(c, 0x9bca05u); return;
}
__attribute__((noinline)) void fn_009bca05(X86 *RECOMP_CTX c) {
    wr32(0xae2e70u, (uint32_t)(c->r[0]));  /* 009bca05 MOV dword ptr [0xae2e70],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bca0a RET */
}
__attribute__((noinline)) void fn_009bca10(X86 *RECOMP_CTX c) {
    {   /* 009bca10 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bca15u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9bca10u; recomp_jump(c, 0x9bca15u); return;
}
__attribute__((noinline)) void fn_009bca15(X86 *RECOMP_CTX c) {
    wr32(0xae2e88u, (uint32_t)(c->r[0]));  /* 009bca15 MOV dword ptr [0xae2e88],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bca1a RET */
}
__attribute__((noinline)) void fn_009bca20(X86 *RECOMP_CTX c) {
    {   /* 009bca20 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bca25u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9bca20u; recomp_jump(c, 0x9bca25u); return;
}
__attribute__((noinline)) void fn_009bca25(X86 *RECOMP_CTX c) {
    wr32(0xae2eb0u, (uint32_t)(c->r[0]));  /* 009bca25 MOV dword ptr [0xae2eb0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bca2a RET */
}
__attribute__((noinline)) void fn_009bca30(X86 *RECOMP_CTX c) {
    {   /* 009bca30 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bca35u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9bca30u; recomp_jump(c, 0x9bca35u); return;
}
__attribute__((noinline)) void fn_009bca35(X86 *RECOMP_CTX c) {
    wr32(0xae2e94u, (uint32_t)(c->r[0]));  /* 009bca35 MOV dword ptr [0xae2e94],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bca3a RET */
}
__attribute__((noinline)) void fn_009bca40(X86 *RECOMP_CTX c) {
    {   /* 009bca40 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bca45u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9bca40u; recomp_jump(c, 0x9bca45u); return;
}
__attribute__((noinline)) void fn_009bca45(X86 *RECOMP_CTX c) {
    wr32(0xae2e6cu, (uint32_t)(c->r[0]));  /* 009bca45 MOV dword ptr [0xae2e6c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bca4a RET */
}
__attribute__((noinline)) void fn_009bca50(X86 *RECOMP_CTX c) {
    {   /* 009bca50 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bca55u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9bca50u; recomp_jump(c, 0x9bca55u); return;
}
__attribute__((noinline)) void fn_009bca55(X86 *RECOMP_CTX c) {
    wr32(0xae2ebcu, (uint32_t)(c->r[0]));  /* 009bca55 MOV dword ptr [0xae2ebc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bca5a RET */
}
__attribute__((noinline)) void fn_009bca60(X86 *RECOMP_CTX c) {
    {   /* 009bca60 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bca65u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9bca60u; recomp_jump(c, 0x9bca65u); return;
}
__attribute__((noinline)) void fn_009bca65(X86 *RECOMP_CTX c) {
    wr32(0xae2e78u, (uint32_t)(c->r[0]));  /* 009bca65 MOV dword ptr [0xae2e78],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bca6a RET */
}
__attribute__((noinline)) void fn_009bca70(X86 *RECOMP_CTX c) {
    {   /* 009bca70 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bca75u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9bca70u; recomp_jump(c, 0x9bca75u); return;
}
__attribute__((noinline)) void fn_009bca75(X86 *RECOMP_CTX c) {
    wr32(0xae2e80u, (uint32_t)(c->r[0]));  /* 009bca75 MOV dword ptr [0xae2e80],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bca7a RET */
}
__attribute__((noinline)) void fn_009bca80(X86 *RECOMP_CTX c) {
    {   /* 009bca80 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bca85u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9bca80u; recomp_jump(c, 0x9bca85u); return;
}
__attribute__((noinline)) void fn_009bca85(X86 *RECOMP_CTX c) {
    wr32(0xae2ec0u, (uint32_t)(c->r[0]));  /* 009bca85 MOV dword ptr [0xae2ec0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bca8a RET */
}
__attribute__((noinline)) void fn_009bca90(X86 *RECOMP_CTX c) {
    {   /* 009bca90 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bca95u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9bca90u; recomp_jump(c, 0x9bca95u); return;
}
__attribute__((noinline)) void fn_009bca95(X86 *RECOMP_CTX c) {
    wr32(0xae2ea8u, (uint32_t)(c->r[0]));  /* 009bca95 MOV dword ptr [0xae2ea8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bca9a RET */
}
__attribute__((noinline)) void fn_009bcaa0(X86 *RECOMP_CTX c) {
    {   /* 009bcaa0 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bcaa5u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9bcaa0u; recomp_jump(c, 0x9bcaa5u); return;
}
__attribute__((noinline)) void fn_009bcaa5(X86 *RECOMP_CTX c) {
    wr32(0xae2e7cu, (uint32_t)(c->r[0]));  /* 009bcaa5 MOV dword ptr [0xae2e7c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bcaaa RET */
}
__attribute__((noinline)) void fn_009bcab0(X86 *RECOMP_CTX c) {
    {   /* 009bcab0 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bcab5u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9bcab0u; recomp_jump(c, 0x9bcab5u); return;
}
__attribute__((noinline)) void fn_009bcab5(X86 *RECOMP_CTX c) {
    wr32(0xae2eb8u, (uint32_t)(c->r[0]));  /* 009bcab5 MOV dword ptr [0xae2eb8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bcaba RET */
}
__attribute__((noinline)) void fn_009bcac0(X86 *RECOMP_CTX c) {
    {   /* 009bcac0 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bcac5u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9bcac0u; recomp_jump(c, 0x9bcac5u); return;
}
__attribute__((noinline)) void fn_009bcac5(X86 *RECOMP_CTX c) {
    wr32(0xae2e74u, (uint32_t)(c->r[0]));  /* 009bcac5 MOV dword ptr [0xae2e74],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bcaca RET */
}
__attribute__((noinline)) void fn_009bcad0(X86 *RECOMP_CTX c) {
    {   /* 009bcad0 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bcad5u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9bcad0u; recomp_jump(c, 0x9bcad5u); return;
}
__attribute__((noinline)) void fn_009bcad5(X86 *RECOMP_CTX c) {
    wr32(0xae2e90u, (uint32_t)(c->r[0]));  /* 009bcad5 MOV dword ptr [0xae2e90],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bcada RET */
}
__attribute__((noinline)) void fn_009bcae0(X86 *RECOMP_CTX c) {
    {   /* 009bcae0 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bcae5u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9bcae0u; recomp_jump(c, 0x9bcae5u); return;
}
__attribute__((noinline)) void fn_009bcae5(X86 *RECOMP_CTX c) {
    wr32(0xae2ea0u, (uint32_t)(c->r[0]));  /* 009bcae5 MOV dword ptr [0xae2ea0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bcaea RET */
}
__attribute__((noinline)) void fn_009bcaf0(X86 *RECOMP_CTX c) {
    {   /* 009bcaf0 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bcaf5u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9bcaf0u; recomp_jump(c, 0x9bcaf5u); return;
}
__attribute__((noinline)) void fn_009bcaf5(X86 *RECOMP_CTX c) {
    wr32(0xae2e9cu, (uint32_t)(c->r[0]));  /* 009bcaf5 MOV dword ptr [0xae2e9c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bcafa RET */
}
__attribute__((noinline)) void fn_009bcb00(X86 *RECOMP_CTX c) {
    {   /* 009bcb00 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bcb05u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9bcb00u; recomp_jump(c, 0x9bcb05u); return;
}
__attribute__((noinline)) void fn_009bcb05(X86 *RECOMP_CTX c) {
    wr32(0xae2ea4u, (uint32_t)(c->r[0]));  /* 009bcb05 MOV dword ptr [0xae2ea4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bcb0a RET */
}
__attribute__((noinline)) void fn_009bcb10(X86 *RECOMP_CTX c) {
    {   /* 009bcb10 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bcb15u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9bcb10u; recomp_jump(c, 0x9bcb15u); return;
}
__attribute__((noinline)) void fn_009bcb15(X86 *RECOMP_CTX c) {
    wr32(0xae2e98u, (uint32_t)(c->r[0]));  /* 009bcb15 MOV dword ptr [0xae2e98],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bcb1a RET */
}
__attribute__((noinline)) void fn_009bcb20(X86 *RECOMP_CTX c) {
    {   /* 009bcb20 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bcb25u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9bcb20u; recomp_jump(c, 0x9bcb25u); return;
}
__attribute__((noinline)) void fn_009bcb25(X86 *RECOMP_CTX c) {
    wr32(0xae2e84u, (uint32_t)(c->r[0]));  /* 009bcb25 MOV dword ptr [0xae2e84],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bcb2a RET */
}
__attribute__((noinline)) void fn_009bcb30(X86 *RECOMP_CTX c) {
    {   /* 009bcb30 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bcb35u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9bcb30u; recomp_jump(c, 0x9bcb35u); return;
}
__attribute__((noinline)) void fn_009bcb35(X86 *RECOMP_CTX c) {
    wr32(0xae2eacu, (uint32_t)(c->r[0]));  /* 009bcb35 MOV dword ptr [0xae2eac],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bcb3a RET */
}
__attribute__((noinline)) void fn_009bcb40(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae2eb4u;  /* 009bcb40 MOV ECX,0xae2eb4 */
    c->eip = 0x9bcb45u; recomp_jump(c, 0x6f0c20u); return;  /* 009bcb45 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009bcb50(X86 *RECOMP_CTX c) {
    {   /* 009bcb50 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bcb55u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9bcb50u; recomp_jump(c, 0x9bcb55u); return;
}
__attribute__((noinline)) void fn_009bcb55(X86 *RECOMP_CTX c) {
    wr32(0xae2eecu, (uint32_t)(c->r[0]));  /* 009bcb55 MOV dword ptr [0xae2eec],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bcb5a RET */
}
__attribute__((noinline)) void fn_009bcb60(X86 *RECOMP_CTX c) {
    {   /* 009bcb60 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bcb65u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9bcb60u; recomp_jump(c, 0x9bcb65u); return;
}
__attribute__((noinline)) void fn_009bcb65(X86 *RECOMP_CTX c) {
    wr32(0xae2ed0u, (uint32_t)(c->r[0]));  /* 009bcb65 MOV dword ptr [0xae2ed0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bcb6a RET */
}
__attribute__((noinline)) void fn_009bcb70(X86 *RECOMP_CTX c) {
    {   /* 009bcb70 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bcb75u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9bcb70u; recomp_jump(c, 0x9bcb75u); return;
}
__attribute__((noinline)) void fn_009bcb75(X86 *RECOMP_CTX c) {
    wr32(0xae2ee8u, (uint32_t)(c->r[0]));  /* 009bcb75 MOV dword ptr [0xae2ee8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bcb7a RET */
}
__attribute__((noinline)) void fn_009bcb80(X86 *RECOMP_CTX c) {
    {   /* 009bcb80 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bcb85u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9bcb80u; recomp_jump(c, 0x9bcb85u); return;
}
__attribute__((noinline)) void fn_009bcb85(X86 *RECOMP_CTX c) {
    wr32(0xae2f20u, (uint32_t)(c->r[0]));  /* 009bcb85 MOV dword ptr [0xae2f20],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bcb8a RET */
}
__attribute__((noinline)) void fn_009bcb90(X86 *RECOMP_CTX c) {
    {   /* 009bcb90 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bcb95u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9bcb90u; recomp_jump(c, 0x9bcb95u); return;
}
__attribute__((noinline)) void fn_009bcb95(X86 *RECOMP_CTX c) {
    wr32(0xae2ef4u, (uint32_t)(c->r[0]));  /* 009bcb95 MOV dword ptr [0xae2ef4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bcb9a RET */
}
__attribute__((noinline)) void fn_009bcba0(X86 *RECOMP_CTX c) {
    {   /* 009bcba0 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bcba5u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9bcba0u; recomp_jump(c, 0x9bcba5u); return;
}
__attribute__((noinline)) void fn_009bcba5(X86 *RECOMP_CTX c) {
    wr32(0xae2eccu, (uint32_t)(c->r[0]));  /* 009bcba5 MOV dword ptr [0xae2ecc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bcbaa RET */
}
__attribute__((noinline)) void fn_009bcbb0(X86 *RECOMP_CTX c) {
    {   /* 009bcbb0 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bcbb5u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9bcbb0u; recomp_jump(c, 0x9bcbb5u); return;
}
__attribute__((noinline)) void fn_009bcbb5(X86 *RECOMP_CTX c) {
    wr32(0xae2f2cu, (uint32_t)(c->r[0]));  /* 009bcbb5 MOV dword ptr [0xae2f2c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bcbba RET */
}
__attribute__((noinline)) void fn_009bcbc0(X86 *RECOMP_CTX c) {
    {   /* 009bcbc0 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bcbc5u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9bcbc0u; recomp_jump(c, 0x9bcbc5u); return;
}
__attribute__((noinline)) void fn_009bcbc5(X86 *RECOMP_CTX c) {
    wr32(0xae2ed8u, (uint32_t)(c->r[0]));  /* 009bcbc5 MOV dword ptr [0xae2ed8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bcbca RET */
}
__attribute__((noinline)) void fn_009bcbd0(X86 *RECOMP_CTX c) {
    {   /* 009bcbd0 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bcbd5u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9bcbd0u; recomp_jump(c, 0x9bcbd5u); return;
}
__attribute__((noinline)) void fn_009bcbd5(X86 *RECOMP_CTX c) {
    wr32(0xae2ee0u, (uint32_t)(c->r[0]));  /* 009bcbd5 MOV dword ptr [0xae2ee0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bcbda RET */
}
__attribute__((noinline)) void fn_009bcbe0(X86 *RECOMP_CTX c) {
    {   /* 009bcbe0 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bcbe5u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9bcbe0u; recomp_jump(c, 0x9bcbe5u); return;
}
__attribute__((noinline)) void fn_009bcbe5(X86 *RECOMP_CTX c) {
    wr32(0xae2f30u, (uint32_t)(c->r[0]));  /* 009bcbe5 MOV dword ptr [0xae2f30],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bcbea RET */
}
__attribute__((noinline)) void fn_009bcbf0(X86 *RECOMP_CTX c) {
    {   /* 009bcbf0 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bcbf5u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9bcbf0u; recomp_jump(c, 0x9bcbf5u); return;
}
__attribute__((noinline)) void fn_009bcbf5(X86 *RECOMP_CTX c) {
    wr32(0xae2f18u, (uint32_t)(c->r[0]));  /* 009bcbf5 MOV dword ptr [0xae2f18],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bcbfa RET */
}
__attribute__((noinline)) void fn_009bcc00(X86 *RECOMP_CTX c) {
    {   /* 009bcc00 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bcc05u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9bcc00u; recomp_jump(c, 0x9bcc05u); return;
}
__attribute__((noinline)) void fn_009bcc05(X86 *RECOMP_CTX c) {
    wr32(0xae2edcu, (uint32_t)(c->r[0]));  /* 009bcc05 MOV dword ptr [0xae2edc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bcc0a RET */
}
__attribute__((noinline)) void fn_009bcc10(X86 *RECOMP_CTX c) {
    {   /* 009bcc10 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bcc15u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9bcc10u; recomp_jump(c, 0x9bcc15u); return;
}
__attribute__((noinline)) void fn_009bcc15(X86 *RECOMP_CTX c) {
    wr32(0xae2f28u, (uint32_t)(c->r[0]));  /* 009bcc15 MOV dword ptr [0xae2f28],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bcc1a RET */
}
__attribute__((noinline)) void fn_009bcc20(X86 *RECOMP_CTX c) {
    {   /* 009bcc20 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bcc25u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9bcc20u; recomp_jump(c, 0x9bcc25u); return;
}
__attribute__((noinline)) void fn_009bcc25(X86 *RECOMP_CTX c) {
    wr32(0xae2ed4u, (uint32_t)(c->r[0]));  /* 009bcc25 MOV dword ptr [0xae2ed4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bcc2a RET */
}
__attribute__((noinline)) void fn_009bcc30(X86 *RECOMP_CTX c) {
    {   /* 009bcc30 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bcc35u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9bcc30u; recomp_jump(c, 0x9bcc35u); return;
}
__attribute__((noinline)) void fn_009bcc35(X86 *RECOMP_CTX c) {
    wr32(0xae2ef0u, (uint32_t)(c->r[0]));  /* 009bcc35 MOV dword ptr [0xae2ef0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bcc3a RET */
}
__attribute__((noinline)) void fn_009bcc40(X86 *RECOMP_CTX c) {
    {   /* 009bcc40 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bcc45u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9bcc40u; recomp_jump(c, 0x9bcc45u); return;
}
__attribute__((noinline)) void fn_009bcc45(X86 *RECOMP_CTX c) {
    wr32(0xae2f00u, (uint32_t)(c->r[0]));  /* 009bcc45 MOV dword ptr [0xae2f00],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bcc4a RET */
}
__attribute__((noinline)) void fn_009bcc50(X86 *RECOMP_CTX c) {
    {   /* 009bcc50 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bcc55u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9bcc50u; recomp_jump(c, 0x9bcc55u); return;
}
__attribute__((noinline)) void fn_009bcc55(X86 *RECOMP_CTX c) {
    wr32(0xae2efcu, (uint32_t)(c->r[0]));  /* 009bcc55 MOV dword ptr [0xae2efc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bcc5a RET */
}
__attribute__((noinline)) void fn_009bcc60(X86 *RECOMP_CTX c) {
    {   /* 009bcc60 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bcc65u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9bcc60u; recomp_jump(c, 0x9bcc65u); return;
}
__attribute__((noinline)) void fn_009bcc65(X86 *RECOMP_CTX c) {
    wr32(0xae2f14u, (uint32_t)(c->r[0]));  /* 009bcc65 MOV dword ptr [0xae2f14],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bcc6a RET */
}
__attribute__((noinline)) void fn_009bcc70(X86 *RECOMP_CTX c) {
    {   /* 009bcc70 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bcc75u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9bcc70u; recomp_jump(c, 0x9bcc75u); return;
}
__attribute__((noinline)) void fn_009bcc75(X86 *RECOMP_CTX c) {
    wr32(0xae2ef8u, (uint32_t)(c->r[0]));  /* 009bcc75 MOV dword ptr [0xae2ef8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bcc7a RET */
}
__attribute__((noinline)) void fn_009bcc80(X86 *RECOMP_CTX c) {
    {   /* 009bcc80 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bcc85u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9bcc80u; recomp_jump(c, 0x9bcc85u); return;
}
__attribute__((noinline)) void fn_009bcc85(X86 *RECOMP_CTX c) {
    wr32(0xae2ee4u, (uint32_t)(c->r[0]));  /* 009bcc85 MOV dword ptr [0xae2ee4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bcc8a RET */
}
__attribute__((noinline)) void fn_009bcc90(X86 *RECOMP_CTX c) {
    {   /* 009bcc90 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bcc95u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9bcc90u; recomp_jump(c, 0x9bcc95u); return;
}
__attribute__((noinline)) void fn_009bcc95(X86 *RECOMP_CTX c) {
    wr32(0xae2f1cu, (uint32_t)(c->r[0]));  /* 009bcc95 MOV dword ptr [0xae2f1c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bcc9a RET */
}
__attribute__((noinline)) void fn_009bcca0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae2f24u;  /* 009bcca0 MOV ECX,0xae2f24 */
    c->eip = 0x9bcca5u; recomp_jump(c, 0x6f0c20u); return;  /* 009bcca5 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009bccb0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae2f04u;  /* 009bccb0 MOV ECX,0xae2f04 */
    {   /* 009bccb5 CALL 0x5a4420 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bccbau);
        recomp_call(c, 0x5a4420u);
    }
    c->eip = 0x9bccb5u; recomp_jump(c, 0x9bccbau); return;
}
__attribute__((noinline)) void fn_009bccba(X86 *RECOMP_CTX c) {
    {   /* 009bccba PUSH 0x9e8380 */
        uint32_t v_ = 0x9e8380u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009bccbf CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9bccc4u);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9bccbfu; recomp_jump(c, 0x9bccc4u); return;
}
__attribute__((noinline)) void fn_009bccc4(X86 *RECOMP_CTX c) {
    {   /* 009bccc4 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bccc5 RET */
}
__attribute__((noinline)) void fn_009bccd0(X86 *RECOMP_CTX c) {
    {   /* 009bccd0 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bccd5u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9bccd0u; recomp_jump(c, 0x9bccd5u); return;
}
__attribute__((noinline)) void fn_009bccd5(X86 *RECOMP_CTX c) {
    wr32(0xae2f54u, (uint32_t)(c->r[0]));  /* 009bccd5 MOV dword ptr [0xae2f54],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bccda RET */
}
__attribute__((noinline)) void fn_009bcce0(X86 *RECOMP_CTX c) {
    {   /* 009bcce0 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bcce5u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9bcce0u; recomp_jump(c, 0x9bcce5u); return;
}
__attribute__((noinline)) void fn_009bcce5(X86 *RECOMP_CTX c) {
    wr32(0xae2f38u, (uint32_t)(c->r[0]));  /* 009bcce5 MOV dword ptr [0xae2f38],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bccea RET */
}
__attribute__((noinline)) void fn_009bccf0(X86 *RECOMP_CTX c) {
    {   /* 009bccf0 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bccf5u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9bccf0u; recomp_jump(c, 0x9bccf5u); return;
}
__attribute__((noinline)) void fn_009bccf5(X86 *RECOMP_CTX c) {
    wr32(0xae2f50u, (uint32_t)(c->r[0]));  /* 009bccf5 MOV dword ptr [0xae2f50],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bccfa RET */
}
__attribute__((noinline)) void fn_009bcd00(X86 *RECOMP_CTX c) {
    {   /* 009bcd00 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bcd05u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9bcd00u; recomp_jump(c, 0x9bcd05u); return;
}
__attribute__((noinline)) void fn_009bcd05(X86 *RECOMP_CTX c) {
    wr32(0xae2f78u, (uint32_t)(c->r[0]));  /* 009bcd05 MOV dword ptr [0xae2f78],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bcd0a RET */
}
__attribute__((noinline)) void fn_009bcd10(X86 *RECOMP_CTX c) {
    {   /* 009bcd10 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bcd15u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9bcd10u; recomp_jump(c, 0x9bcd15u); return;
}
__attribute__((noinline)) void fn_009bcd15(X86 *RECOMP_CTX c) {
    wr32(0xae2f5cu, (uint32_t)(c->r[0]));  /* 009bcd15 MOV dword ptr [0xae2f5c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bcd1a RET */
}
__attribute__((noinline)) void fn_009bcd20(X86 *RECOMP_CTX c) {
    {   /* 009bcd20 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bcd25u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9bcd20u; recomp_jump(c, 0x9bcd25u); return;
}
__attribute__((noinline)) void fn_009bcd25(X86 *RECOMP_CTX c) {
    wr32(0xae2f34u, (uint32_t)(c->r[0]));  /* 009bcd25 MOV dword ptr [0xae2f34],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bcd2a RET */
}
__attribute__((noinline)) void fn_009bcd30(X86 *RECOMP_CTX c) {
    {   /* 009bcd30 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bcd35u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9bcd30u; recomp_jump(c, 0x9bcd35u); return;
}
__attribute__((noinline)) void fn_009bcd35(X86 *RECOMP_CTX c) {
    wr32(0xae2f84u, (uint32_t)(c->r[0]));  /* 009bcd35 MOV dword ptr [0xae2f84],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bcd3a RET */
}
__attribute__((noinline)) void fn_009bcd40(X86 *RECOMP_CTX c) {
    {   /* 009bcd40 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bcd45u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9bcd40u; recomp_jump(c, 0x9bcd45u); return;
}
__attribute__((noinline)) void fn_009bcd45(X86 *RECOMP_CTX c) {
    wr32(0xae2f40u, (uint32_t)(c->r[0]));  /* 009bcd45 MOV dword ptr [0xae2f40],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bcd4a RET */
}
__attribute__((noinline)) void fn_009bcd50(X86 *RECOMP_CTX c) {
    {   /* 009bcd50 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bcd55u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9bcd50u; recomp_jump(c, 0x9bcd55u); return;
}
__attribute__((noinline)) void fn_009bcd55(X86 *RECOMP_CTX c) {
    wr32(0xae2f48u, (uint32_t)(c->r[0]));  /* 009bcd55 MOV dword ptr [0xae2f48],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bcd5a RET */
}
__attribute__((noinline)) void fn_009bcd60(X86 *RECOMP_CTX c) {
    {   /* 009bcd60 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bcd65u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9bcd60u; recomp_jump(c, 0x9bcd65u); return;
}
__attribute__((noinline)) void fn_009bcd65(X86 *RECOMP_CTX c) {
    wr32(0xae2f88u, (uint32_t)(c->r[0]));  /* 009bcd65 MOV dword ptr [0xae2f88],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bcd6a RET */
}
__attribute__((noinline)) void fn_009bcd70(X86 *RECOMP_CTX c) {
    {   /* 009bcd70 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bcd75u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9bcd70u; recomp_jump(c, 0x9bcd75u); return;
}
__attribute__((noinline)) void fn_009bcd75(X86 *RECOMP_CTX c) {
    wr32(0xae2f70u, (uint32_t)(c->r[0]));  /* 009bcd75 MOV dword ptr [0xae2f70],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bcd7a RET */
}
__attribute__((noinline)) void fn_009bcd80(X86 *RECOMP_CTX c) {
    {   /* 009bcd80 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bcd85u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9bcd80u; recomp_jump(c, 0x9bcd85u); return;
}
__attribute__((noinline)) void fn_009bcd85(X86 *RECOMP_CTX c) {
    wr32(0xae2f44u, (uint32_t)(c->r[0]));  /* 009bcd85 MOV dword ptr [0xae2f44],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bcd8a RET */
}
__attribute__((noinline)) void fn_009bcd90(X86 *RECOMP_CTX c) {
    {   /* 009bcd90 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bcd95u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9bcd90u; recomp_jump(c, 0x9bcd95u); return;
}
__attribute__((noinline)) void fn_009bcd95(X86 *RECOMP_CTX c) {
    wr32(0xae2f80u, (uint32_t)(c->r[0]));  /* 009bcd95 MOV dword ptr [0xae2f80],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bcd9a RET */
}
__attribute__((noinline)) void fn_009bcda0(X86 *RECOMP_CTX c) {
    {   /* 009bcda0 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bcda5u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9bcda0u; recomp_jump(c, 0x9bcda5u); return;
}
__attribute__((noinline)) void fn_009bcda5(X86 *RECOMP_CTX c) {
    wr32(0xae2f3cu, (uint32_t)(c->r[0]));  /* 009bcda5 MOV dword ptr [0xae2f3c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bcdaa RET */
}
__attribute__((noinline)) void fn_009bcdb0(X86 *RECOMP_CTX c) {
    {   /* 009bcdb0 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bcdb5u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9bcdb0u; recomp_jump(c, 0x9bcdb5u); return;
}
__attribute__((noinline)) void fn_009bcdb5(X86 *RECOMP_CTX c) {
    wr32(0xae2f58u, (uint32_t)(c->r[0]));  /* 009bcdb5 MOV dword ptr [0xae2f58],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bcdba RET */
}
__attribute__((noinline)) void fn_009bcdc0(X86 *RECOMP_CTX c) {
    {   /* 009bcdc0 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bcdc5u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9bcdc0u; recomp_jump(c, 0x9bcdc5u); return;
}
__attribute__((noinline)) void fn_009bcdc5(X86 *RECOMP_CTX c) {
    wr32(0xae2f68u, (uint32_t)(c->r[0]));  /* 009bcdc5 MOV dword ptr [0xae2f68],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bcdca RET */
}
__attribute__((noinline)) void fn_009bcdd0(X86 *RECOMP_CTX c) {
    {   /* 009bcdd0 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bcdd5u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9bcdd0u; recomp_jump(c, 0x9bcdd5u); return;
}
__attribute__((noinline)) void fn_009bcdd5(X86 *RECOMP_CTX c) {
    wr32(0xae2f64u, (uint32_t)(c->r[0]));  /* 009bcdd5 MOV dword ptr [0xae2f64],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bcdda RET */
}
__attribute__((noinline)) void fn_009bcde0(X86 *RECOMP_CTX c) {
    {   /* 009bcde0 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bcde5u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9bcde0u; recomp_jump(c, 0x9bcde5u); return;
}
__attribute__((noinline)) void fn_009bcde5(X86 *RECOMP_CTX c) {
    wr32(0xae2f6cu, (uint32_t)(c->r[0]));  /* 009bcde5 MOV dword ptr [0xae2f6c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bcdea RET */
}
__attribute__((noinline)) void fn_009bcdf0(X86 *RECOMP_CTX c) {
    {   /* 009bcdf0 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bcdf5u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9bcdf0u; recomp_jump(c, 0x9bcdf5u); return;
}
__attribute__((noinline)) void fn_009bcdf5(X86 *RECOMP_CTX c) {
    wr32(0xae2f60u, (uint32_t)(c->r[0]));  /* 009bcdf5 MOV dword ptr [0xae2f60],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bcdfa RET */
}
__attribute__((noinline)) void fn_009bce00(X86 *RECOMP_CTX c) {
    {   /* 009bce00 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bce05u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9bce00u; recomp_jump(c, 0x9bce05u); return;
}
__attribute__((noinline)) void fn_009bce05(X86 *RECOMP_CTX c) {
    wr32(0xae2f4cu, (uint32_t)(c->r[0]));  /* 009bce05 MOV dword ptr [0xae2f4c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bce0a RET */
}
__attribute__((noinline)) void fn_009bce10(X86 *RECOMP_CTX c) {
    {   /* 009bce10 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bce15u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9bce10u; recomp_jump(c, 0x9bce15u); return;
}
__attribute__((noinline)) void fn_009bce15(X86 *RECOMP_CTX c) {
    wr32(0xae2f74u, (uint32_t)(c->r[0]));  /* 009bce15 MOV dword ptr [0xae2f74],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bce1a RET */
}
__attribute__((noinline)) void fn_009bce20(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae2f7cu;  /* 009bce20 MOV ECX,0xae2f7c */
    c->eip = 0x9bce25u; recomp_jump(c, 0x6f0c20u); return;  /* 009bce25 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009bce30(X86 *RECOMP_CTX c) {
    {   /* 009bce30 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bce35u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9bce30u; recomp_jump(c, 0x9bce35u); return;
}
__attribute__((noinline)) void fn_009bce35(X86 *RECOMP_CTX c) {
    wr32(0xae2fb4u, (uint32_t)(c->r[0]));  /* 009bce35 MOV dword ptr [0xae2fb4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bce3a RET */
}
__attribute__((noinline)) void fn_009bce40(X86 *RECOMP_CTX c) {
    {   /* 009bce40 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bce45u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9bce40u; recomp_jump(c, 0x9bce45u); return;
}
__attribute__((noinline)) void fn_009bce45(X86 *RECOMP_CTX c) {
    wr32(0xae2f98u, (uint32_t)(c->r[0]));  /* 009bce45 MOV dword ptr [0xae2f98],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bce4a RET */
}
__attribute__((noinline)) void fn_009bce50(X86 *RECOMP_CTX c) {
    {   /* 009bce50 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bce55u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9bce50u; recomp_jump(c, 0x9bce55u); return;
}
__attribute__((noinline)) void fn_009bce55(X86 *RECOMP_CTX c) {
    wr32(0xae2fb0u, (uint32_t)(c->r[0]));  /* 009bce55 MOV dword ptr [0xae2fb0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bce5a RET */
}
__attribute__((noinline)) void fn_009bce60(X86 *RECOMP_CTX c) {
    {   /* 009bce60 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bce65u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9bce60u; recomp_jump(c, 0x9bce65u); return;
}
__attribute__((noinline)) void fn_009bce65(X86 *RECOMP_CTX c) {
    wr32(0xae2fe8u, (uint32_t)(c->r[0]));  /* 009bce65 MOV dword ptr [0xae2fe8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bce6a RET */
}
__attribute__((noinline)) void fn_009bce70(X86 *RECOMP_CTX c) {
    {   /* 009bce70 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bce75u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9bce70u; recomp_jump(c, 0x9bce75u); return;
}
__attribute__((noinline)) void fn_009bce75(X86 *RECOMP_CTX c) {
    wr32(0xae2fbcu, (uint32_t)(c->r[0]));  /* 009bce75 MOV dword ptr [0xae2fbc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bce7a RET */
}
__attribute__((noinline)) void fn_009bce80(X86 *RECOMP_CTX c) {
    {   /* 009bce80 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bce85u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9bce80u; recomp_jump(c, 0x9bce85u); return;
}
__attribute__((noinline)) void fn_009bce85(X86 *RECOMP_CTX c) {
    wr32(0xae2f94u, (uint32_t)(c->r[0]));  /* 009bce85 MOV dword ptr [0xae2f94],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bce8a RET */
}
__attribute__((noinline)) void fn_009bce90(X86 *RECOMP_CTX c) {
    {   /* 009bce90 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bce95u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9bce90u; recomp_jump(c, 0x9bce95u); return;
}
__attribute__((noinline)) void fn_009bce95(X86 *RECOMP_CTX c) {
    wr32(0xae2ff4u, (uint32_t)(c->r[0]));  /* 009bce95 MOV dword ptr [0xae2ff4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bce9a RET */
}
__attribute__((noinline)) void fn_009bcea0(X86 *RECOMP_CTX c) {
    {   /* 009bcea0 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bcea5u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9bcea0u; recomp_jump(c, 0x9bcea5u); return;
}
__attribute__((noinline)) void fn_009bcea5(X86 *RECOMP_CTX c) {
    wr32(0xae2fa0u, (uint32_t)(c->r[0]));  /* 009bcea5 MOV dword ptr [0xae2fa0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bceaa RET */
}
__attribute__((noinline)) void fn_009bceb0(X86 *RECOMP_CTX c) {
    {   /* 009bceb0 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bceb5u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9bceb0u; recomp_jump(c, 0x9bceb5u); return;
}
__attribute__((noinline)) void fn_009bceb5(X86 *RECOMP_CTX c) {
    wr32(0xae2fa8u, (uint32_t)(c->r[0]));  /* 009bceb5 MOV dword ptr [0xae2fa8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bceba RET */
}
__attribute__((noinline)) void fn_009bcec0(X86 *RECOMP_CTX c) {
    {   /* 009bcec0 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bcec5u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9bcec0u; recomp_jump(c, 0x9bcec5u); return;
}
__attribute__((noinline)) void fn_009bcec5(X86 *RECOMP_CTX c) {
    wr32(0xae2ff8u, (uint32_t)(c->r[0]));  /* 009bcec5 MOV dword ptr [0xae2ff8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bceca RET */
}
__attribute__((noinline)) void fn_009bced0(X86 *RECOMP_CTX c) {
    {   /* 009bced0 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bced5u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9bced0u; recomp_jump(c, 0x9bced5u); return;
}
__attribute__((noinline)) void fn_009bced5(X86 *RECOMP_CTX c) {
    wr32(0xae2fe0u, (uint32_t)(c->r[0]));  /* 009bced5 MOV dword ptr [0xae2fe0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bceda RET */
}
__attribute__((noinline)) void fn_009bcee0(X86 *RECOMP_CTX c) {
    {   /* 009bcee0 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bcee5u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9bcee0u; recomp_jump(c, 0x9bcee5u); return;
}
__attribute__((noinline)) void fn_009bcee5(X86 *RECOMP_CTX c) {
    wr32(0xae2fa4u, (uint32_t)(c->r[0]));  /* 009bcee5 MOV dword ptr [0xae2fa4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bceea RET */
}
__attribute__((noinline)) void fn_009bcef0(X86 *RECOMP_CTX c) {
    {   /* 009bcef0 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bcef5u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9bcef0u; recomp_jump(c, 0x9bcef5u); return;
}
__attribute__((noinline)) void fn_009bcef5(X86 *RECOMP_CTX c) {
    wr32(0xae2ff0u, (uint32_t)(c->r[0]));  /* 009bcef5 MOV dword ptr [0xae2ff0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bcefa RET */
}
__attribute__((noinline)) void fn_009bcf00(X86 *RECOMP_CTX c) {
    {   /* 009bcf00 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bcf05u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9bcf00u; recomp_jump(c, 0x9bcf05u); return;
}
__attribute__((noinline)) void fn_009bcf05(X86 *RECOMP_CTX c) {
    wr32(0xae2f9cu, (uint32_t)(c->r[0]));  /* 009bcf05 MOV dword ptr [0xae2f9c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bcf0a RET */
}
__attribute__((noinline)) void fn_009bcf10(X86 *RECOMP_CTX c) {
    {   /* 009bcf10 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bcf15u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9bcf10u; recomp_jump(c, 0x9bcf15u); return;
}
__attribute__((noinline)) void fn_009bcf15(X86 *RECOMP_CTX c) {
    wr32(0xae2fb8u, (uint32_t)(c->r[0]));  /* 009bcf15 MOV dword ptr [0xae2fb8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bcf1a RET */
}
__attribute__((noinline)) void fn_009bcf20(X86 *RECOMP_CTX c) {
    {   /* 009bcf20 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bcf25u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9bcf20u; recomp_jump(c, 0x9bcf25u); return;
}
__attribute__((noinline)) void fn_009bcf25(X86 *RECOMP_CTX c) {
    wr32(0xae2fc8u, (uint32_t)(c->r[0]));  /* 009bcf25 MOV dword ptr [0xae2fc8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bcf2a RET */
}
__attribute__((noinline)) void fn_009bcf30(X86 *RECOMP_CTX c) {
    {   /* 009bcf30 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bcf35u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9bcf30u; recomp_jump(c, 0x9bcf35u); return;
}
__attribute__((noinline)) void fn_009bcf35(X86 *RECOMP_CTX c) {
    wr32(0xae2fc4u, (uint32_t)(c->r[0]));  /* 009bcf35 MOV dword ptr [0xae2fc4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bcf3a RET */
}
__attribute__((noinline)) void fn_009bcf40(X86 *RECOMP_CTX c) {
    {   /* 009bcf40 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bcf45u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9bcf40u; recomp_jump(c, 0x9bcf45u); return;
}
__attribute__((noinline)) void fn_009bcf45(X86 *RECOMP_CTX c) {
    wr32(0xae2fdcu, (uint32_t)(c->r[0]));  /* 009bcf45 MOV dword ptr [0xae2fdc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bcf4a RET */
}
__attribute__((noinline)) void fn_009bcf50(X86 *RECOMP_CTX c) {
    {   /* 009bcf50 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bcf55u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9bcf50u; recomp_jump(c, 0x9bcf55u); return;
}
__attribute__((noinline)) void fn_009bcf55(X86 *RECOMP_CTX c) {
    wr32(0xae2fc0u, (uint32_t)(c->r[0]));  /* 009bcf55 MOV dword ptr [0xae2fc0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bcf5a RET */
}
__attribute__((noinline)) void fn_009bcf60(X86 *RECOMP_CTX c) {
    {   /* 009bcf60 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bcf65u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9bcf60u; recomp_jump(c, 0x9bcf65u); return;
}
__attribute__((noinline)) void fn_009bcf65(X86 *RECOMP_CTX c) {
    wr32(0xae2facu, (uint32_t)(c->r[0]));  /* 009bcf65 MOV dword ptr [0xae2fac],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bcf6a RET */
}
__attribute__((noinline)) void fn_009bcf70(X86 *RECOMP_CTX c) {
    {   /* 009bcf70 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bcf75u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9bcf70u; recomp_jump(c, 0x9bcf75u); return;
}
__attribute__((noinline)) void fn_009bcf75(X86 *RECOMP_CTX c) {
    wr32(0xae2fe4u, (uint32_t)(c->r[0]));  /* 009bcf75 MOV dword ptr [0xae2fe4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bcf7a RET */
}
__attribute__((noinline)) void fn_009bcf80(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae2fecu;  /* 009bcf80 MOV ECX,0xae2fec */
    c->eip = 0x9bcf85u; recomp_jump(c, 0x6f0c20u); return;  /* 009bcf85 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009bcf90(X86 *RECOMP_CTX c) {
    {   /* 009bcf90 PUSH 0xa292d4 */
        uint32_t v_ = 0xa292d4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009bcf95 PUSH 0xa292bc */
        uint32_t v_ = 0xa292bcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae2fccu;  /* 009bcf9a MOV ECX,0xae2fcc */
    {   /* 009bcf9f CALL 0x40d140 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bcfa4u);
        recomp_call(c, 0x40d140u);
    }
    c->eip = 0x9bcf9fu; recomp_jump(c, 0x9bcfa4u); return;
}
__attribute__((noinline)) void fn_009bcfa4(X86 *RECOMP_CTX c) {
    {   /* 009bcfa4 PUSH 0x9e8390 */
        uint32_t v_ = 0x9e8390u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009bcfa9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9bcfaeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9bcfa9u; recomp_jump(c, 0x9bcfaeu); return;
}
__attribute__((noinline)) void fn_009bcfae(X86 *RECOMP_CTX c) {
    {   /* 009bcfae POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bcfaf RET */
}
__attribute__((noinline)) void fn_009bcfb0(X86 *RECOMP_CTX c) {
    {   /* 009bcfb0 PUSH 0xa292f8 */
        uint32_t v_ = 0xa292f8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009bcfb5 PUSH 0xa292e0 */
        uint32_t v_ = 0xa292e0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae2fd4u;  /* 009bcfba MOV ECX,0xae2fd4 */
    {   /* 009bcfbf CALL 0x40d140 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bcfc4u);
        recomp_call(c, 0x40d140u);
    }
    c->eip = 0x9bcfbfu; recomp_jump(c, 0x9bcfc4u); return;
}
__attribute__((noinline)) void fn_009bcfc4(X86 *RECOMP_CTX c) {
    {   /* 009bcfc4 PUSH 0x9e83a0 */
        uint32_t v_ = 0x9e83a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009bcfc9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9bcfceu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9bcfc9u; recomp_jump(c, 0x9bcfceu); return;
}
__attribute__((noinline)) void fn_009bcfce(X86 *RECOMP_CTX c) {
    {   /* 009bcfce POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bcfcf RET */
}
__attribute__((noinline)) void fn_009bcfd0(X86 *RECOMP_CTX c) {
    {   /* 009bcfd0 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bcfd5u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9bcfd0u; recomp_jump(c, 0x9bcfd5u); return;
}
__attribute__((noinline)) void fn_009bcfd5(X86 *RECOMP_CTX c) {
    wr32(0xae301cu, (uint32_t)(c->r[0]));  /* 009bcfd5 MOV dword ptr [0xae301c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bcfda RET */
}
__attribute__((noinline)) void fn_009bcfe0(X86 *RECOMP_CTX c) {
    {   /* 009bcfe0 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bcfe5u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9bcfe0u; recomp_jump(c, 0x9bcfe5u); return;
}
__attribute__((noinline)) void fn_009bcfe5(X86 *RECOMP_CTX c) {
    wr32(0xae3000u, (uint32_t)(c->r[0]));  /* 009bcfe5 MOV dword ptr [0xae3000],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bcfea RET */
}
__attribute__((noinline)) void fn_009bcff0(X86 *RECOMP_CTX c) {
    {   /* 009bcff0 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bcff5u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9bcff0u; recomp_jump(c, 0x9bcff5u); return;
}
__attribute__((noinline)) void fn_009bcff5(X86 *RECOMP_CTX c) {
    wr32(0xae3018u, (uint32_t)(c->r[0]));  /* 009bcff5 MOV dword ptr [0xae3018],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bcffa RET */
}
__attribute__((noinline)) void fn_009bd000(X86 *RECOMP_CTX c) {
    {   /* 009bd000 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bd005u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9bd000u; recomp_jump(c, 0x9bd005u); return;
}
__attribute__((noinline)) void fn_009bd005(X86 *RECOMP_CTX c) {
    wr32(0xae3050u, (uint32_t)(c->r[0]));  /* 009bd005 MOV dword ptr [0xae3050],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bd00a RET */
}
__attribute__((noinline)) void fn_009bd010(X86 *RECOMP_CTX c) {
    {   /* 009bd010 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bd015u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9bd010u; recomp_jump(c, 0x9bd015u); return;
}
__attribute__((noinline)) void fn_009bd015(X86 *RECOMP_CTX c) {
    wr32(0xae302cu, (uint32_t)(c->r[0]));  /* 009bd015 MOV dword ptr [0xae302c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bd01a RET */
}
__attribute__((noinline)) void fn_009bd020(X86 *RECOMP_CTX c) {
    {   /* 009bd020 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bd025u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9bd020u; recomp_jump(c, 0x9bd025u); return;
}
__attribute__((noinline)) void fn_009bd025(X86 *RECOMP_CTX c) {
    wr32(0xae2ffcu, (uint32_t)(c->r[0]));  /* 009bd025 MOV dword ptr [0xae2ffc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bd02a RET */
}
__attribute__((noinline)) void fn_009bd030(X86 *RECOMP_CTX c) {
    {   /* 009bd030 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bd035u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9bd030u; recomp_jump(c, 0x9bd035u); return;
}
__attribute__((noinline)) void fn_009bd035(X86 *RECOMP_CTX c) {
    wr32(0xae305cu, (uint32_t)(c->r[0]));  /* 009bd035 MOV dword ptr [0xae305c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bd03a RET */
}
__attribute__((noinline)) void fn_009bd040(X86 *RECOMP_CTX c) {
    {   /* 009bd040 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bd045u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9bd040u; recomp_jump(c, 0x9bd045u); return;
}
__attribute__((noinline)) void fn_009bd045(X86 *RECOMP_CTX c) {
    wr32(0xae3008u, (uint32_t)(c->r[0]));  /* 009bd045 MOV dword ptr [0xae3008],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bd04a RET */
}
__attribute__((noinline)) void fn_009bd050(X86 *RECOMP_CTX c) {
    {   /* 009bd050 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bd055u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9bd050u; recomp_jump(c, 0x9bd055u); return;
}
__attribute__((noinline)) void fn_009bd055(X86 *RECOMP_CTX c) {
    wr32(0xae3010u, (uint32_t)(c->r[0]));  /* 009bd055 MOV dword ptr [0xae3010],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bd05a RET */
}
__attribute__((noinline)) void fn_009bd060(X86 *RECOMP_CTX c) {
    {   /* 009bd060 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bd065u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9bd060u; recomp_jump(c, 0x9bd065u); return;
}
__attribute__((noinline)) void fn_009bd065(X86 *RECOMP_CTX c) {
    wr32(0xae3068u, (uint32_t)(c->r[0]));  /* 009bd065 MOV dword ptr [0xae3068],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bd06a RET */
}
__attribute__((noinline)) void fn_009bd070(X86 *RECOMP_CTX c) {
    {   /* 009bd070 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bd075u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9bd070u; recomp_jump(c, 0x9bd075u); return;
}
__attribute__((noinline)) void fn_009bd075(X86 *RECOMP_CTX c) {
    wr32(0xae3048u, (uint32_t)(c->r[0]));  /* 009bd075 MOV dword ptr [0xae3048],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bd07a RET */
}
__attribute__((noinline)) void fn_009bd080(X86 *RECOMP_CTX c) {
    {   /* 009bd080 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bd085u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9bd080u; recomp_jump(c, 0x9bd085u); return;
}
__attribute__((noinline)) void fn_009bd085(X86 *RECOMP_CTX c) {
    wr32(0xae300cu, (uint32_t)(c->r[0]));  /* 009bd085 MOV dword ptr [0xae300c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bd08a RET */
}
__attribute__((noinline)) void fn_009bd090(X86 *RECOMP_CTX c) {
    {   /* 009bd090 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bd095u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9bd090u; recomp_jump(c, 0x9bd095u); return;
}
__attribute__((noinline)) void fn_009bd095(X86 *RECOMP_CTX c) {
    wr32(0xae3058u, (uint32_t)(c->r[0]));  /* 009bd095 MOV dword ptr [0xae3058],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bd09a RET */
}
__attribute__((noinline)) void fn_009bd0a0(X86 *RECOMP_CTX c) {
    {   /* 009bd0a0 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bd0a5u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9bd0a0u; recomp_jump(c, 0x9bd0a5u); return;
}
__attribute__((noinline)) void fn_009bd0a5(X86 *RECOMP_CTX c) {
    wr32(0xae3004u, (uint32_t)(c->r[0]));  /* 009bd0a5 MOV dword ptr [0xae3004],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bd0aa RET */
}
__attribute__((noinline)) void fn_009bd0b0(X86 *RECOMP_CTX c) {
    {   /* 009bd0b0 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bd0b5u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9bd0b0u; recomp_jump(c, 0x9bd0b5u); return;
}
__attribute__((noinline)) void fn_009bd0b5(X86 *RECOMP_CTX c) {
    wr32(0xae3020u, (uint32_t)(c->r[0]));  /* 009bd0b5 MOV dword ptr [0xae3020],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bd0ba RET */
}
__attribute__((noinline)) void fn_009bd0c0(X86 *RECOMP_CTX c) {
    {   /* 009bd0c0 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bd0c5u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9bd0c0u; recomp_jump(c, 0x9bd0c5u); return;
}
__attribute__((noinline)) void fn_009bd0c5(X86 *RECOMP_CTX c) {
    wr32(0xae3038u, (uint32_t)(c->r[0]));  /* 009bd0c5 MOV dword ptr [0xae3038],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bd0ca RET */
}
__attribute__((noinline)) void fn_009bd0d0(X86 *RECOMP_CTX c) {
    {   /* 009bd0d0 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bd0d5u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9bd0d0u; recomp_jump(c, 0x9bd0d5u); return;
}
__attribute__((noinline)) void fn_009bd0d5(X86 *RECOMP_CTX c) {
    wr32(0xae3034u, (uint32_t)(c->r[0]));  /* 009bd0d5 MOV dword ptr [0xae3034],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bd0da RET */
}
__attribute__((noinline)) void fn_009bd0e0(X86 *RECOMP_CTX c) {
    {   /* 009bd0e0 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bd0e5u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9bd0e0u; recomp_jump(c, 0x9bd0e5u); return;
}
__attribute__((noinline)) void fn_009bd0e5(X86 *RECOMP_CTX c) {
    wr32(0xae3044u, (uint32_t)(c->r[0]));  /* 009bd0e5 MOV dword ptr [0xae3044],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bd0ea RET */
}
__attribute__((noinline)) void fn_009bd0f0(X86 *RECOMP_CTX c) {
    {   /* 009bd0f0 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bd0f5u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9bd0f0u; recomp_jump(c, 0x9bd0f5u); return;
}
__attribute__((noinline)) void fn_009bd0f5(X86 *RECOMP_CTX c) {
    wr32(0xae3030u, (uint32_t)(c->r[0]));  /* 009bd0f5 MOV dword ptr [0xae3030],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bd0fa RET */
}
__attribute__((noinline)) void fn_009bd100(X86 *RECOMP_CTX c) {
    {   /* 009bd100 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bd105u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9bd100u; recomp_jump(c, 0x9bd105u); return;
}
__attribute__((noinline)) void fn_009bd105(X86 *RECOMP_CTX c) {
    wr32(0xae3014u, (uint32_t)(c->r[0]));  /* 009bd105 MOV dword ptr [0xae3014],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bd10a RET */
}
__attribute__((noinline)) void fn_009bd110(X86 *RECOMP_CTX c) {
    {   /* 009bd110 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bd115u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9bd110u; recomp_jump(c, 0x9bd115u); return;
}
__attribute__((noinline)) void fn_009bd115(X86 *RECOMP_CTX c) {
    wr32(0xae304cu, (uint32_t)(c->r[0]));  /* 009bd115 MOV dword ptr [0xae304c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bd11a RET */
}
__attribute__((noinline)) void fn_009bd120(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae3054u;  /* 009bd120 MOV ECX,0xae3054 */
    c->eip = 0x9bd125u; recomp_jump(c, 0x6f0c20u); return;  /* 009bd125 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009bd130(X86 *RECOMP_CTX c) {
    {   /* 009bd130 PUSH 0x3e2e147b */
        uint32_t v_ = 0x3e2e147bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009bd135 PUSH 0xa2949c */
        uint32_t v_ = 0xa2949cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae303cu;  /* 009bd13a MOV ECX,0xae303c */
    {   /* 009bd13f CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bd144u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9bd13fu; recomp_jump(c, 0x9bd144u); return;
}
__attribute__((noinline)) void fn_009bd144(X86 *RECOMP_CTX c) {
    {   /* 009bd144 PUSH 0x9e83b0 */
        uint32_t v_ = 0x9e83b0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009bd149 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9bd14eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9bd149u; recomp_jump(c, 0x9bd14eu); return;
}
__attribute__((noinline)) void fn_009bd14e(X86 *RECOMP_CTX c) {
    {   /* 009bd14e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bd14f RET */
}
__attribute__((noinline)) void fn_009bd150(X86 *RECOMP_CTX c) {
    {   /* 009bd150 PUSH 0x41700000 */
        uint32_t v_ = 0x41700000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009bd155 PUSH 0xa294c4 */
        uint32_t v_ = 0xa294c4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae3060u;  /* 009bd15a MOV ECX,0xae3060 */
    {   /* 009bd15f CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bd164u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9bd15fu; recomp_jump(c, 0x9bd164u); return;
}
__attribute__((noinline)) void fn_009bd164(X86 *RECOMP_CTX c) {
    {   /* 009bd164 PUSH 0x9e83c0 */
        uint32_t v_ = 0x9e83c0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009bd169 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9bd16eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9bd169u; recomp_jump(c, 0x9bd16eu); return;
}
__attribute__((noinline)) void fn_009bd16e(X86 *RECOMP_CTX c) {
    {   /* 009bd16e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bd16f RET */
}
__attribute__((noinline)) void fn_009bd170(X86 *RECOMP_CTX c) {
    {   /* 009bd170 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009bd175 PUSH 0xa294f0 */
        uint32_t v_ = 0xa294f0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae3024u;  /* 009bd17a MOV ECX,0xae3024 */
    {   /* 009bd17f CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bd184u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9bd17fu; recomp_jump(c, 0x9bd184u); return;
}
__attribute__((noinline)) void fn_009bd184(X86 *RECOMP_CTX c) {
    {   /* 009bd184 PUSH 0x9e83d0 */
        uint32_t v_ = 0x9e83d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009bd189 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9bd18eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9bd189u; recomp_jump(c, 0x9bd18eu); return;
}
__attribute__((noinline)) void fn_009bd18e(X86 *RECOMP_CTX c) {
    {   /* 009bd18e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bd18f RET */
}
__attribute__((noinline)) void fn_009bd190(X86 *RECOMP_CTX c) {
    {   /* 009bd190 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bd195u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9bd190u; recomp_jump(c, 0x9bd195u); return;
}
__attribute__((noinline)) void fn_009bd195(X86 *RECOMP_CTX c) {
    wr32(0xae308cu, (uint32_t)(c->r[0]));  /* 009bd195 MOV dword ptr [0xae308c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bd19a RET */
}
__attribute__((noinline)) void fn_009bd1a0(X86 *RECOMP_CTX c) {
    {   /* 009bd1a0 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bd1a5u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9bd1a0u; recomp_jump(c, 0x9bd1a5u); return;
}
__attribute__((noinline)) void fn_009bd1a5(X86 *RECOMP_CTX c) {
    wr32(0xae3070u, (uint32_t)(c->r[0]));  /* 009bd1a5 MOV dword ptr [0xae3070],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bd1aa RET */
}
__attribute__((noinline)) void fn_009bd1b0(X86 *RECOMP_CTX c) {
    {   /* 009bd1b0 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bd1b5u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9bd1b0u; recomp_jump(c, 0x9bd1b5u); return;
}
__attribute__((noinline)) void fn_009bd1b5(X86 *RECOMP_CTX c) {
    wr32(0xae3088u, (uint32_t)(c->r[0]));  /* 009bd1b5 MOV dword ptr [0xae3088],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bd1ba RET */
}
__attribute__((noinline)) void fn_009bd1c0(X86 *RECOMP_CTX c) {
    {   /* 009bd1c0 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bd1c5u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9bd1c0u; recomp_jump(c, 0x9bd1c5u); return;
}
__attribute__((noinline)) void fn_009bd1c5(X86 *RECOMP_CTX c) {
    wr32(0xae30b0u, (uint32_t)(c->r[0]));  /* 009bd1c5 MOV dword ptr [0xae30b0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bd1ca RET */
}
__attribute__((noinline)) void fn_009bd1d0(X86 *RECOMP_CTX c) {
    {   /* 009bd1d0 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bd1d5u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9bd1d0u; recomp_jump(c, 0x9bd1d5u); return;
}
__attribute__((noinline)) void fn_009bd1d5(X86 *RECOMP_CTX c) {
    wr32(0xae3094u, (uint32_t)(c->r[0]));  /* 009bd1d5 MOV dword ptr [0xae3094],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bd1da RET */
}
__attribute__((noinline)) void fn_009bd1e0(X86 *RECOMP_CTX c) {
    {   /* 009bd1e0 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bd1e5u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9bd1e0u; recomp_jump(c, 0x9bd1e5u); return;
}
__attribute__((noinline)) void fn_009bd1e5(X86 *RECOMP_CTX c) {
    wr32(0xae306cu, (uint32_t)(c->r[0]));  /* 009bd1e5 MOV dword ptr [0xae306c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bd1ea RET */
}
__attribute__((noinline)) void fn_009bd1f0(X86 *RECOMP_CTX c) {
    {   /* 009bd1f0 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bd1f5u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9bd1f0u; recomp_jump(c, 0x9bd1f5u); return;
}
__attribute__((noinline)) void fn_009bd1f5(X86 *RECOMP_CTX c) {
    wr32(0xae30bcu, (uint32_t)(c->r[0]));  /* 009bd1f5 MOV dword ptr [0xae30bc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bd1fa RET */
}
__attribute__((noinline)) void fn_009bd200(X86 *RECOMP_CTX c) {
    {   /* 009bd200 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bd205u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9bd200u; recomp_jump(c, 0x9bd205u); return;
}
__attribute__((noinline)) void fn_009bd205(X86 *RECOMP_CTX c) {
    wr32(0xae3078u, (uint32_t)(c->r[0]));  /* 009bd205 MOV dword ptr [0xae3078],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bd20a RET */
}
__attribute__((noinline)) void fn_009bd210(X86 *RECOMP_CTX c) {
    {   /* 009bd210 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bd215u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9bd210u; recomp_jump(c, 0x9bd215u); return;
}
__attribute__((noinline)) void fn_009bd215(X86 *RECOMP_CTX c) {
    wr32(0xae3080u, (uint32_t)(c->r[0]));  /* 009bd215 MOV dword ptr [0xae3080],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bd21a RET */
}
__attribute__((noinline)) void fn_009bd220(X86 *RECOMP_CTX c) {
    {   /* 009bd220 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bd225u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9bd220u; recomp_jump(c, 0x9bd225u); return;
}
__attribute__((noinline)) void fn_009bd225(X86 *RECOMP_CTX c) {
    wr32(0xae30c0u, (uint32_t)(c->r[0]));  /* 009bd225 MOV dword ptr [0xae30c0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bd22a RET */
}
__attribute__((noinline)) void fn_009bd230(X86 *RECOMP_CTX c) {
    {   /* 009bd230 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bd235u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9bd230u; recomp_jump(c, 0x9bd235u); return;
}
__attribute__((noinline)) void fn_009bd235(X86 *RECOMP_CTX c) {
    wr32(0xae30a8u, (uint32_t)(c->r[0]));  /* 009bd235 MOV dword ptr [0xae30a8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bd23a RET */
}
__attribute__((noinline)) void fn_009bd240(X86 *RECOMP_CTX c) {
    {   /* 009bd240 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bd245u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9bd240u; recomp_jump(c, 0x9bd245u); return;
}
__attribute__((noinline)) void fn_009bd245(X86 *RECOMP_CTX c) {
    wr32(0xae307cu, (uint32_t)(c->r[0]));  /* 009bd245 MOV dword ptr [0xae307c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bd24a RET */
}
__attribute__((noinline)) void fn_009bd250(X86 *RECOMP_CTX c) {
    {   /* 009bd250 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bd255u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9bd250u; recomp_jump(c, 0x9bd255u); return;
}
__attribute__((noinline)) void fn_009bd255(X86 *RECOMP_CTX c) {
    wr32(0xae30b8u, (uint32_t)(c->r[0]));  /* 009bd255 MOV dword ptr [0xae30b8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bd25a RET */
}
__attribute__((noinline)) void fn_009bd260(X86 *RECOMP_CTX c) {
    {   /* 009bd260 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bd265u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9bd260u; recomp_jump(c, 0x9bd265u); return;
}
__attribute__((noinline)) void fn_009bd265(X86 *RECOMP_CTX c) {
    wr32(0xae3074u, (uint32_t)(c->r[0]));  /* 009bd265 MOV dword ptr [0xae3074],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bd26a RET */
}
__attribute__((noinline)) void fn_009bd270(X86 *RECOMP_CTX c) {
    {   /* 009bd270 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bd275u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9bd270u; recomp_jump(c, 0x9bd275u); return;
}
__attribute__((noinline)) void fn_009bd275(X86 *RECOMP_CTX c) {
    wr32(0xae3090u, (uint32_t)(c->r[0]));  /* 009bd275 MOV dword ptr [0xae3090],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bd27a RET */
}
__attribute__((noinline)) void fn_009bd280(X86 *RECOMP_CTX c) {
    {   /* 009bd280 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bd285u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9bd280u; recomp_jump(c, 0x9bd285u); return;
}
__attribute__((noinline)) void fn_009bd285(X86 *RECOMP_CTX c) {
    wr32(0xae30a0u, (uint32_t)(c->r[0]));  /* 009bd285 MOV dword ptr [0xae30a0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bd28a RET */
}
__attribute__((noinline)) void fn_009bd290(X86 *RECOMP_CTX c) {
    {   /* 009bd290 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bd295u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9bd290u; recomp_jump(c, 0x9bd295u); return;
}
__attribute__((noinline)) void fn_009bd295(X86 *RECOMP_CTX c) {
    wr32(0xae309cu, (uint32_t)(c->r[0]));  /* 009bd295 MOV dword ptr [0xae309c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bd29a RET */
}
__attribute__((noinline)) void fn_009bd2a0(X86 *RECOMP_CTX c) {
    {   /* 009bd2a0 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bd2a5u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9bd2a0u; recomp_jump(c, 0x9bd2a5u); return;
}
__attribute__((noinline)) void fn_009bd2a5(X86 *RECOMP_CTX c) {
    wr32(0xae30a4u, (uint32_t)(c->r[0]));  /* 009bd2a5 MOV dword ptr [0xae30a4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bd2aa RET */
}
__attribute__((noinline)) void fn_009bd2b0(X86 *RECOMP_CTX c) {
    {   /* 009bd2b0 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bd2b5u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9bd2b0u; recomp_jump(c, 0x9bd2b5u); return;
}
__attribute__((noinline)) void fn_009bd2b5(X86 *RECOMP_CTX c) {
    wr32(0xae3098u, (uint32_t)(c->r[0]));  /* 009bd2b5 MOV dword ptr [0xae3098],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bd2ba RET */
}
__attribute__((noinline)) void fn_009bd2c0(X86 *RECOMP_CTX c) {
    {   /* 009bd2c0 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bd2c5u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9bd2c0u; recomp_jump(c, 0x9bd2c5u); return;
}
__attribute__((noinline)) void fn_009bd2c5(X86 *RECOMP_CTX c) {
    wr32(0xae3084u, (uint32_t)(c->r[0]));  /* 009bd2c5 MOV dword ptr [0xae3084],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bd2ca RET */
}
__attribute__((noinline)) void fn_009bd2d0(X86 *RECOMP_CTX c) {
    {   /* 009bd2d0 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bd2d5u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9bd2d0u; recomp_jump(c, 0x9bd2d5u); return;
}
__attribute__((noinline)) void fn_009bd2d5(X86 *RECOMP_CTX c) {
    wr32(0xae30acu, (uint32_t)(c->r[0]));  /* 009bd2d5 MOV dword ptr [0xae30ac],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bd2da RET */
}
__attribute__((noinline)) void fn_009bd2e0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae30b4u;  /* 009bd2e0 MOV ECX,0xae30b4 */
    c->eip = 0x9bd2e5u; recomp_jump(c, 0x6f0c20u); return;  /* 009bd2e5 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009bd2f0(X86 *RECOMP_CTX c) {
    {   /* 009bd2f0 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bd2f5u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9bd2f0u; recomp_jump(c, 0x9bd2f5u); return;
}
__attribute__((noinline)) void fn_009bd2f5(X86 *RECOMP_CTX c) {
    wr32(0xae30e8u, (uint32_t)(c->r[0]));  /* 009bd2f5 MOV dword ptr [0xae30e8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bd2fa RET */
}
__attribute__((noinline)) void fn_009bd300(X86 *RECOMP_CTX c) {
    {   /* 009bd300 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bd305u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9bd300u; recomp_jump(c, 0x9bd305u); return;
}
__attribute__((noinline)) void fn_009bd305(X86 *RECOMP_CTX c) {
    wr32(0xae30ccu, (uint32_t)(c->r[0]));  /* 009bd305 MOV dword ptr [0xae30cc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bd30a RET */
}
__attribute__((noinline)) void fn_009bd310(X86 *RECOMP_CTX c) {
    {   /* 009bd310 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bd315u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9bd310u; recomp_jump(c, 0x9bd315u); return;
}
__attribute__((noinline)) void fn_009bd315(X86 *RECOMP_CTX c) {
    wr32(0xae30e4u, (uint32_t)(c->r[0]));  /* 009bd315 MOV dword ptr [0xae30e4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bd31a RET */
}
__attribute__((noinline)) void fn_009bd320(X86 *RECOMP_CTX c) {
    {   /* 009bd320 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bd325u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9bd320u; recomp_jump(c, 0x9bd325u); return;
}
__attribute__((noinline)) void fn_009bd325(X86 *RECOMP_CTX c) {
    wr32(0xae310cu, (uint32_t)(c->r[0]));  /* 009bd325 MOV dword ptr [0xae310c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bd32a RET */
}
__attribute__((noinline)) void fn_009bd330(X86 *RECOMP_CTX c) {
    {   /* 009bd330 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bd335u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9bd330u; recomp_jump(c, 0x9bd335u); return;
}
__attribute__((noinline)) void fn_009bd335(X86 *RECOMP_CTX c) {
    wr32(0xae30f0u, (uint32_t)(c->r[0]));  /* 009bd335 MOV dword ptr [0xae30f0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bd33a RET */
}
__attribute__((noinline)) void fn_009bd340(X86 *RECOMP_CTX c) {
    {   /* 009bd340 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bd345u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9bd340u; recomp_jump(c, 0x9bd345u); return;
}
__attribute__((noinline)) void fn_009bd345(X86 *RECOMP_CTX c) {
    wr32(0xae30c8u, (uint32_t)(c->r[0]));  /* 009bd345 MOV dword ptr [0xae30c8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bd34a RET */
}
__attribute__((noinline)) void fn_009bd350(X86 *RECOMP_CTX c) {
    {   /* 009bd350 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bd355u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9bd350u; recomp_jump(c, 0x9bd355u); return;
}
__attribute__((noinline)) void fn_009bd355(X86 *RECOMP_CTX c) {
    wr32(0xae3118u, (uint32_t)(c->r[0]));  /* 009bd355 MOV dword ptr [0xae3118],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bd35a RET */
}
__attribute__((noinline)) void fn_009bd360(X86 *RECOMP_CTX c) {
    {   /* 009bd360 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bd365u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9bd360u; recomp_jump(c, 0x9bd365u); return;
}
__attribute__((noinline)) void fn_009bd365(X86 *RECOMP_CTX c) {
    wr32(0xae30d4u, (uint32_t)(c->r[0]));  /* 009bd365 MOV dword ptr [0xae30d4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bd36a RET */
}
__attribute__((noinline)) void fn_009bd370(X86 *RECOMP_CTX c) {
    {   /* 009bd370 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bd375u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9bd370u; recomp_jump(c, 0x9bd375u); return;
}
__attribute__((noinline)) void fn_009bd375(X86 *RECOMP_CTX c) {
    wr32(0xae30dcu, (uint32_t)(c->r[0]));  /* 009bd375 MOV dword ptr [0xae30dc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bd37a RET */
}
__attribute__((noinline)) void fn_009bd380(X86 *RECOMP_CTX c) {
    {   /* 009bd380 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bd385u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9bd380u; recomp_jump(c, 0x9bd385u); return;
}
__attribute__((noinline)) void fn_009bd385(X86 *RECOMP_CTX c) {
    wr32(0xae311cu, (uint32_t)(c->r[0]));  /* 009bd385 MOV dword ptr [0xae311c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bd38a RET */
}
__attribute__((noinline)) void fn_009bd390(X86 *RECOMP_CTX c) {
    {   /* 009bd390 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bd395u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9bd390u; recomp_jump(c, 0x9bd395u); return;
}
__attribute__((noinline)) void fn_009bd395(X86 *RECOMP_CTX c) {
    wr32(0xae3104u, (uint32_t)(c->r[0]));  /* 009bd395 MOV dword ptr [0xae3104],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bd39a RET */
}
__attribute__((noinline)) void fn_009bd3a0(X86 *RECOMP_CTX c) {
    {   /* 009bd3a0 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bd3a5u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9bd3a0u; recomp_jump(c, 0x9bd3a5u); return;
}
__attribute__((noinline)) void fn_009bd3a5(X86 *RECOMP_CTX c) {
    wr32(0xae30d8u, (uint32_t)(c->r[0]));  /* 009bd3a5 MOV dword ptr [0xae30d8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bd3aa RET */
}
__attribute__((noinline)) void fn_009bd3b0(X86 *RECOMP_CTX c) {
    {   /* 009bd3b0 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bd3b5u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9bd3b0u; recomp_jump(c, 0x9bd3b5u); return;
}
__attribute__((noinline)) void fn_009bd3b5(X86 *RECOMP_CTX c) {
    wr32(0xae3114u, (uint32_t)(c->r[0]));  /* 009bd3b5 MOV dword ptr [0xae3114],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bd3ba RET */
}
__attribute__((noinline)) void fn_009bd3c0(X86 *RECOMP_CTX c) {
    {   /* 009bd3c0 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bd3c5u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9bd3c0u; recomp_jump(c, 0x9bd3c5u); return;
}
__attribute__((noinline)) void fn_009bd3c5(X86 *RECOMP_CTX c) {
    wr32(0xae30d0u, (uint32_t)(c->r[0]));  /* 009bd3c5 MOV dword ptr [0xae30d0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bd3ca RET */
}
__attribute__((noinline)) void fn_009bd3d0(X86 *RECOMP_CTX c) {
    {   /* 009bd3d0 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bd3d5u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9bd3d0u; recomp_jump(c, 0x9bd3d5u); return;
}
__attribute__((noinline)) void fn_009bd3d5(X86 *RECOMP_CTX c) {
    wr32(0xae30ecu, (uint32_t)(c->r[0]));  /* 009bd3d5 MOV dword ptr [0xae30ec],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bd3da RET */
}
__attribute__((noinline)) void fn_009bd3e0(X86 *RECOMP_CTX c) {
    {   /* 009bd3e0 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bd3e5u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9bd3e0u; recomp_jump(c, 0x9bd3e5u); return;
}
__attribute__((noinline)) void fn_009bd3e5(X86 *RECOMP_CTX c) {
    wr32(0xae30fcu, (uint32_t)(c->r[0]));  /* 009bd3e5 MOV dword ptr [0xae30fc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bd3ea RET */
}
__attribute__((noinline)) void fn_009bd3f0(X86 *RECOMP_CTX c) {
    {   /* 009bd3f0 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bd3f5u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9bd3f0u; recomp_jump(c, 0x9bd3f5u); return;
}
__attribute__((noinline)) void fn_009bd3f5(X86 *RECOMP_CTX c) {
    wr32(0xae30f8u, (uint32_t)(c->r[0]));  /* 009bd3f5 MOV dword ptr [0xae30f8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bd3fa RET */
}
__attribute__((noinline)) void fn_009bd400(X86 *RECOMP_CTX c) {
    {   /* 009bd400 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bd405u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9bd400u; recomp_jump(c, 0x9bd405u); return;
}
__attribute__((noinline)) void fn_009bd405(X86 *RECOMP_CTX c) {
    wr32(0xae3100u, (uint32_t)(c->r[0]));  /* 009bd405 MOV dword ptr [0xae3100],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bd40a RET */
}
__attribute__((noinline)) void fn_009bd410(X86 *RECOMP_CTX c) {
    {   /* 009bd410 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bd415u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9bd410u; recomp_jump(c, 0x9bd415u); return;
}
__attribute__((noinline)) void fn_009bd415(X86 *RECOMP_CTX c) {
    wr32(0xae30f4u, (uint32_t)(c->r[0]));  /* 009bd415 MOV dword ptr [0xae30f4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bd41a RET */
}
__attribute__((noinline)) void fn_009bd420(X86 *RECOMP_CTX c) {
    {   /* 009bd420 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bd425u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9bd420u; recomp_jump(c, 0x9bd425u); return;
}
__attribute__((noinline)) void fn_009bd425(X86 *RECOMP_CTX c) {
    wr32(0xae30e0u, (uint32_t)(c->r[0]));  /* 009bd425 MOV dword ptr [0xae30e0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bd42a RET */
}
__attribute__((noinline)) void fn_009bd430(X86 *RECOMP_CTX c) {
    {   /* 009bd430 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bd435u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9bd430u; recomp_jump(c, 0x9bd435u); return;
}
__attribute__((noinline)) void fn_009bd435(X86 *RECOMP_CTX c) {
    wr32(0xae3108u, (uint32_t)(c->r[0]));  /* 009bd435 MOV dword ptr [0xae3108],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bd43a RET */
}
__attribute__((noinline)) void fn_009bd440(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae3110u;  /* 009bd440 MOV ECX,0xae3110 */
    c->eip = 0x9bd445u; recomp_jump(c, 0x6f0c20u); return;  /* 009bd445 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009bd450(X86 *RECOMP_CTX c) {
    {   /* 009bd450 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bd455u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9bd450u; recomp_jump(c, 0x9bd455u); return;
}
__attribute__((noinline)) void fn_009bd455(X86 *RECOMP_CTX c) {
    wr32(0xae3140u, (uint32_t)(c->r[0]));  /* 009bd455 MOV dword ptr [0xae3140],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bd45a RET */
}
__attribute__((noinline)) void fn_009bd460(X86 *RECOMP_CTX c) {
    {   /* 009bd460 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bd465u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9bd460u; recomp_jump(c, 0x9bd465u); return;
}
__attribute__((noinline)) void fn_009bd465(X86 *RECOMP_CTX c) {
    wr32(0xae3124u, (uint32_t)(c->r[0]));  /* 009bd465 MOV dword ptr [0xae3124],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bd46a RET */
}
__attribute__((noinline)) void fn_009bd470(X86 *RECOMP_CTX c) {
    {   /* 009bd470 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bd475u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9bd470u; recomp_jump(c, 0x9bd475u); return;
}
__attribute__((noinline)) void fn_009bd475(X86 *RECOMP_CTX c) {
    wr32(0xae313cu, (uint32_t)(c->r[0]));  /* 009bd475 MOV dword ptr [0xae313c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bd47a RET */
}
__attribute__((noinline)) void fn_009bd480(X86 *RECOMP_CTX c) {
    {   /* 009bd480 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bd485u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9bd480u; recomp_jump(c, 0x9bd485u); return;
}
__attribute__((noinline)) void fn_009bd485(X86 *RECOMP_CTX c) {
    wr32(0xae3164u, (uint32_t)(c->r[0]));  /* 009bd485 MOV dword ptr [0xae3164],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bd48a RET */
}
__attribute__((noinline)) void fn_009bd490(X86 *RECOMP_CTX c) {
    {   /* 009bd490 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bd495u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9bd490u; recomp_jump(c, 0x9bd495u); return;
}
__attribute__((noinline)) void fn_009bd495(X86 *RECOMP_CTX c) {
    wr32(0xae3148u, (uint32_t)(c->r[0]));  /* 009bd495 MOV dword ptr [0xae3148],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bd49a RET */
}
__attribute__((noinline)) void fn_009bd4a0(X86 *RECOMP_CTX c) {
    {   /* 009bd4a0 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bd4a5u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9bd4a0u; recomp_jump(c, 0x9bd4a5u); return;
}
__attribute__((noinline)) void fn_009bd4a5(X86 *RECOMP_CTX c) {
    wr32(0xae3120u, (uint32_t)(c->r[0]));  /* 009bd4a5 MOV dword ptr [0xae3120],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bd4aa RET */
}
__attribute__((noinline)) void fn_009bd4b0(X86 *RECOMP_CTX c) {
    {   /* 009bd4b0 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bd4b5u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9bd4b0u; recomp_jump(c, 0x9bd4b5u); return;
}
__attribute__((noinline)) void fn_009bd4b5(X86 *RECOMP_CTX c) {
    wr32(0xae3170u, (uint32_t)(c->r[0]));  /* 009bd4b5 MOV dword ptr [0xae3170],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bd4ba RET */
}
__attribute__((noinline)) void fn_009bd4c0(X86 *RECOMP_CTX c) {
    {   /* 009bd4c0 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bd4c5u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9bd4c0u; recomp_jump(c, 0x9bd4c5u); return;
}
__attribute__((noinline)) void fn_009bd4c5(X86 *RECOMP_CTX c) {
    wr32(0xae312cu, (uint32_t)(c->r[0]));  /* 009bd4c5 MOV dword ptr [0xae312c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bd4ca RET */
}
__attribute__((noinline)) void fn_009bd4d0(X86 *RECOMP_CTX c) {
    {   /* 009bd4d0 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bd4d5u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9bd4d0u; recomp_jump(c, 0x9bd4d5u); return;
}
__attribute__((noinline)) void fn_009bd4d5(X86 *RECOMP_CTX c) {
    wr32(0xae3134u, (uint32_t)(c->r[0]));  /* 009bd4d5 MOV dword ptr [0xae3134],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bd4da RET */
}
__attribute__((noinline)) void fn_009bd4e0(X86 *RECOMP_CTX c) {
    {   /* 009bd4e0 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bd4e5u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9bd4e0u; recomp_jump(c, 0x9bd4e5u); return;
}
__attribute__((noinline)) void fn_009bd4e5(X86 *RECOMP_CTX c) {
    wr32(0xae3174u, (uint32_t)(c->r[0]));  /* 009bd4e5 MOV dword ptr [0xae3174],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bd4ea RET */
}
__attribute__((noinline)) void fn_009bd4f0(X86 *RECOMP_CTX c) {
    {   /* 009bd4f0 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bd4f5u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9bd4f0u; recomp_jump(c, 0x9bd4f5u); return;
}
__attribute__((noinline)) void fn_009bd4f5(X86 *RECOMP_CTX c) {
    wr32(0xae315cu, (uint32_t)(c->r[0]));  /* 009bd4f5 MOV dword ptr [0xae315c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bd4fa RET */
}
__attribute__((noinline)) void fn_009bd500(X86 *RECOMP_CTX c) {
    {   /* 009bd500 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bd505u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9bd500u; recomp_jump(c, 0x9bd505u); return;
}
__attribute__((noinline)) void fn_009bd505(X86 *RECOMP_CTX c) {
    wr32(0xae3130u, (uint32_t)(c->r[0]));  /* 009bd505 MOV dword ptr [0xae3130],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bd50a RET */
}
__attribute__((noinline)) void fn_009bd510(X86 *RECOMP_CTX c) {
    {   /* 009bd510 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bd515u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9bd510u; recomp_jump(c, 0x9bd515u); return;
}
__attribute__((noinline)) void fn_009bd515(X86 *RECOMP_CTX c) {
    wr32(0xae316cu, (uint32_t)(c->r[0]));  /* 009bd515 MOV dword ptr [0xae316c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bd51a RET */
}
__attribute__((noinline)) void fn_009bd520(X86 *RECOMP_CTX c) {
    {   /* 009bd520 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bd525u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9bd520u; recomp_jump(c, 0x9bd525u); return;
}
__attribute__((noinline)) void fn_009bd525(X86 *RECOMP_CTX c) {
    wr32(0xae3128u, (uint32_t)(c->r[0]));  /* 009bd525 MOV dword ptr [0xae3128],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bd52a RET */
}
__attribute__((noinline)) void fn_009bd530(X86 *RECOMP_CTX c) {
    {   /* 009bd530 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bd535u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9bd530u; recomp_jump(c, 0x9bd535u); return;
}
__attribute__((noinline)) void fn_009bd535(X86 *RECOMP_CTX c) {
    wr32(0xae3144u, (uint32_t)(c->r[0]));  /* 009bd535 MOV dword ptr [0xae3144],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bd53a RET */
}
__attribute__((noinline)) void fn_009bd540(X86 *RECOMP_CTX c) {
    {   /* 009bd540 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bd545u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9bd540u; recomp_jump(c, 0x9bd545u); return;
}
__attribute__((noinline)) void fn_009bd545(X86 *RECOMP_CTX c) {
    wr32(0xae3154u, (uint32_t)(c->r[0]));  /* 009bd545 MOV dword ptr [0xae3154],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bd54a RET */
}
__attribute__((noinline)) void fn_009bd550(X86 *RECOMP_CTX c) {
    {   /* 009bd550 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bd555u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9bd550u; recomp_jump(c, 0x9bd555u); return;
}
__attribute__((noinline)) void fn_009bd555(X86 *RECOMP_CTX c) {
    wr32(0xae3150u, (uint32_t)(c->r[0]));  /* 009bd555 MOV dword ptr [0xae3150],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bd55a RET */
}
__attribute__((noinline)) void fn_009bd560(X86 *RECOMP_CTX c) {
    {   /* 009bd560 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bd565u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9bd560u; recomp_jump(c, 0x9bd565u); return;
}
__attribute__((noinline)) void fn_009bd565(X86 *RECOMP_CTX c) {
    wr32(0xae3158u, (uint32_t)(c->r[0]));  /* 009bd565 MOV dword ptr [0xae3158],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bd56a RET */
}
__attribute__((noinline)) void fn_009bd570(X86 *RECOMP_CTX c) {
    {   /* 009bd570 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bd575u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9bd570u; recomp_jump(c, 0x9bd575u); return;
}
__attribute__((noinline)) void fn_009bd575(X86 *RECOMP_CTX c) {
    wr32(0xae314cu, (uint32_t)(c->r[0]));  /* 009bd575 MOV dword ptr [0xae314c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bd57a RET */
}
__attribute__((noinline)) void fn_009bd580(X86 *RECOMP_CTX c) {
    {   /* 009bd580 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bd585u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9bd580u; recomp_jump(c, 0x9bd585u); return;
}
__attribute__((noinline)) void fn_009bd585(X86 *RECOMP_CTX c) {
    wr32(0xae3138u, (uint32_t)(c->r[0]));  /* 009bd585 MOV dword ptr [0xae3138],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bd58a RET */
}
__attribute__((noinline)) void fn_009bd590(X86 *RECOMP_CTX c) {
    {   /* 009bd590 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bd595u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9bd590u; recomp_jump(c, 0x9bd595u); return;
}
__attribute__((noinline)) void fn_009bd595(X86 *RECOMP_CTX c) {
    wr32(0xae3160u, (uint32_t)(c->r[0]));  /* 009bd595 MOV dword ptr [0xae3160],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bd59a RET */
}
__attribute__((noinline)) void fn_009bd5a0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae3168u;  /* 009bd5a0 MOV ECX,0xae3168 */
    c->eip = 0x9bd5a5u; recomp_jump(c, 0x6f0c20u); return;  /* 009bd5a5 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009bd5b0(X86 *RECOMP_CTX c) {
    {   /* 009bd5b0 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bd5b5u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9bd5b0u; recomp_jump(c, 0x9bd5b5u); return;
}
__attribute__((noinline)) void fn_009bd5b5(X86 *RECOMP_CTX c) {
    wr32(0xae3198u, (uint32_t)(c->r[0]));  /* 009bd5b5 MOV dword ptr [0xae3198],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bd5ba RET */
}
__attribute__((noinline)) void fn_009bd5c0(X86 *RECOMP_CTX c) {
    {   /* 009bd5c0 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bd5c5u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9bd5c0u; recomp_jump(c, 0x9bd5c5u); return;
}
__attribute__((noinline)) void fn_009bd5c5(X86 *RECOMP_CTX c) {
    wr32(0xae317cu, (uint32_t)(c->r[0]));  /* 009bd5c5 MOV dword ptr [0xae317c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bd5ca RET */
}
__attribute__((noinline)) void fn_009bd5d0(X86 *RECOMP_CTX c) {
    {   /* 009bd5d0 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bd5d5u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9bd5d0u; recomp_jump(c, 0x9bd5d5u); return;
}
__attribute__((noinline)) void fn_009bd5d5(X86 *RECOMP_CTX c) {
    wr32(0xae3194u, (uint32_t)(c->r[0]));  /* 009bd5d5 MOV dword ptr [0xae3194],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bd5da RET */
}
__attribute__((noinline)) void fn_009bd5e0(X86 *RECOMP_CTX c) {
    {   /* 009bd5e0 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bd5e5u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9bd5e0u; recomp_jump(c, 0x9bd5e5u); return;
}
__attribute__((noinline)) void fn_009bd5e5(X86 *RECOMP_CTX c) {
    wr32(0xae31bcu, (uint32_t)(c->r[0]));  /* 009bd5e5 MOV dword ptr [0xae31bc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bd5ea RET */
}
__attribute__((noinline)) void fn_009bd5f0(X86 *RECOMP_CTX c) {
    {   /* 009bd5f0 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bd5f5u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9bd5f0u; recomp_jump(c, 0x9bd5f5u); return;
}
__attribute__((noinline)) void fn_009bd5f5(X86 *RECOMP_CTX c) {
    wr32(0xae31a0u, (uint32_t)(c->r[0]));  /* 009bd5f5 MOV dword ptr [0xae31a0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bd5fa RET */
}
__attribute__((noinline)) void fn_009bd600(X86 *RECOMP_CTX c) {
    {   /* 009bd600 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bd605u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9bd600u; recomp_jump(c, 0x9bd605u); return;
}
__attribute__((noinline)) void fn_009bd605(X86 *RECOMP_CTX c) {
    wr32(0xae3178u, (uint32_t)(c->r[0]));  /* 009bd605 MOV dword ptr [0xae3178],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bd60a RET */
}
__attribute__((noinline)) void fn_009bd610(X86 *RECOMP_CTX c) {
    {   /* 009bd610 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bd615u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9bd610u; recomp_jump(c, 0x9bd615u); return;
}
__attribute__((noinline)) void fn_009bd615(X86 *RECOMP_CTX c) {
    wr32(0xae31c8u, (uint32_t)(c->r[0]));  /* 009bd615 MOV dword ptr [0xae31c8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bd61a RET */
}
__attribute__((noinline)) void fn_009bd620(X86 *RECOMP_CTX c) {
    {   /* 009bd620 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bd625u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9bd620u; recomp_jump(c, 0x9bd625u); return;
}
__attribute__((noinline)) void fn_009bd625(X86 *RECOMP_CTX c) {
    wr32(0xae3184u, (uint32_t)(c->r[0]));  /* 009bd625 MOV dword ptr [0xae3184],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bd62a RET */
}
__attribute__((noinline)) void fn_009bd630(X86 *RECOMP_CTX c) {
    {   /* 009bd630 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bd635u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9bd630u; recomp_jump(c, 0x9bd635u); return;
}
__attribute__((noinline)) void fn_009bd635(X86 *RECOMP_CTX c) {
    wr32(0xae318cu, (uint32_t)(c->r[0]));  /* 009bd635 MOV dword ptr [0xae318c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bd63a RET */
}
__attribute__((noinline)) void fn_009bd640(X86 *RECOMP_CTX c) {
    {   /* 009bd640 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bd645u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9bd640u; recomp_jump(c, 0x9bd645u); return;
}
__attribute__((noinline)) void fn_009bd645(X86 *RECOMP_CTX c) {
    wr32(0xae31ccu, (uint32_t)(c->r[0]));  /* 009bd645 MOV dword ptr [0xae31cc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bd64a RET */
}
__attribute__((noinline)) void fn_009bd650(X86 *RECOMP_CTX c) {
    {   /* 009bd650 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bd655u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9bd650u; recomp_jump(c, 0x9bd655u); return;
}
__attribute__((noinline)) void fn_009bd655(X86 *RECOMP_CTX c) {
    wr32(0xae31b4u, (uint32_t)(c->r[0]));  /* 009bd655 MOV dword ptr [0xae31b4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bd65a RET */
}
__attribute__((noinline)) void fn_009bd660(X86 *RECOMP_CTX c) {
    {   /* 009bd660 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bd665u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9bd660u; recomp_jump(c, 0x9bd665u); return;
}
__attribute__((noinline)) void fn_009bd665(X86 *RECOMP_CTX c) {
    wr32(0xae3188u, (uint32_t)(c->r[0]));  /* 009bd665 MOV dword ptr [0xae3188],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bd66a RET */
}
__attribute__((noinline)) void fn_009bd670(X86 *RECOMP_CTX c) {
    {   /* 009bd670 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bd675u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9bd670u; recomp_jump(c, 0x9bd675u); return;
}
__attribute__((noinline)) void fn_009bd675(X86 *RECOMP_CTX c) {
    wr32(0xae31c4u, (uint32_t)(c->r[0]));  /* 009bd675 MOV dword ptr [0xae31c4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bd67a RET */
}
__attribute__((noinline)) void fn_009bd680(X86 *RECOMP_CTX c) {
    {   /* 009bd680 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bd685u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9bd680u; recomp_jump(c, 0x9bd685u); return;
}
__attribute__((noinline)) void fn_009bd685(X86 *RECOMP_CTX c) {
    wr32(0xae3180u, (uint32_t)(c->r[0]));  /* 009bd685 MOV dword ptr [0xae3180],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bd68a RET */
}
__attribute__((noinline)) void fn_009bd690(X86 *RECOMP_CTX c) {
    {   /* 009bd690 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bd695u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9bd690u; recomp_jump(c, 0x9bd695u); return;
}
__attribute__((noinline)) void fn_009bd695(X86 *RECOMP_CTX c) {
    wr32(0xae319cu, (uint32_t)(c->r[0]));  /* 009bd695 MOV dword ptr [0xae319c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bd69a RET */
}
__attribute__((noinline)) void fn_009bd6a0(X86 *RECOMP_CTX c) {
    {   /* 009bd6a0 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bd6a5u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9bd6a0u; recomp_jump(c, 0x9bd6a5u); return;
}
__attribute__((noinline)) void fn_009bd6a5(X86 *RECOMP_CTX c) {
    wr32(0xae31acu, (uint32_t)(c->r[0]));  /* 009bd6a5 MOV dword ptr [0xae31ac],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bd6aa RET */
}
__attribute__((noinline)) void fn_009bd6b0(X86 *RECOMP_CTX c) {
    {   /* 009bd6b0 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bd6b5u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9bd6b0u; recomp_jump(c, 0x9bd6b5u); return;
}
__attribute__((noinline)) void fn_009bd6b5(X86 *RECOMP_CTX c) {
    wr32(0xae31a8u, (uint32_t)(c->r[0]));  /* 009bd6b5 MOV dword ptr [0xae31a8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bd6ba RET */
}
__attribute__((noinline)) void fn_009bd6c0(X86 *RECOMP_CTX c) {
    {   /* 009bd6c0 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bd6c5u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9bd6c0u; recomp_jump(c, 0x9bd6c5u); return;
}
__attribute__((noinline)) void fn_009bd6c5(X86 *RECOMP_CTX c) {
    wr32(0xae31b0u, (uint32_t)(c->r[0]));  /* 009bd6c5 MOV dword ptr [0xae31b0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bd6ca RET */
}
__attribute__((noinline)) void fn_009bd6d0(X86 *RECOMP_CTX c) {
    {   /* 009bd6d0 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bd6d5u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9bd6d0u; recomp_jump(c, 0x9bd6d5u); return;
}
__attribute__((noinline)) void fn_009bd6d5(X86 *RECOMP_CTX c) {
    wr32(0xae31a4u, (uint32_t)(c->r[0]));  /* 009bd6d5 MOV dword ptr [0xae31a4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bd6da RET */
}
__attribute__((noinline)) void fn_009bd6e0(X86 *RECOMP_CTX c) {
    {   /* 009bd6e0 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bd6e5u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9bd6e0u; recomp_jump(c, 0x9bd6e5u); return;
}
__attribute__((noinline)) void fn_009bd6e5(X86 *RECOMP_CTX c) {
    wr32(0xae3190u, (uint32_t)(c->r[0]));  /* 009bd6e5 MOV dword ptr [0xae3190],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bd6ea RET */
}
__attribute__((noinline)) void fn_009bd6f0(X86 *RECOMP_CTX c) {
    {   /* 009bd6f0 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bd6f5u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9bd6f0u; recomp_jump(c, 0x9bd6f5u); return;
}
__attribute__((noinline)) void fn_009bd6f5(X86 *RECOMP_CTX c) {
    wr32(0xae31b8u, (uint32_t)(c->r[0]));  /* 009bd6f5 MOV dword ptr [0xae31b8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bd6fa RET */
}
__attribute__((noinline)) void fn_009bd700(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae31c0u;  /* 009bd700 MOV ECX,0xae31c0 */
    c->eip = 0x9bd705u; recomp_jump(c, 0x6f0c20u); return;  /* 009bd705 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009bd710(X86 *RECOMP_CTX c) {
    {   /* 009bd710 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bd715u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9bd710u; recomp_jump(c, 0x9bd715u); return;
}
__attribute__((noinline)) void fn_009bd715(X86 *RECOMP_CTX c) {
    wr32(0xae31f0u, (uint32_t)(c->r[0]));  /* 009bd715 MOV dword ptr [0xae31f0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bd71a RET */
}
__attribute__((noinline)) void fn_009bd720(X86 *RECOMP_CTX c) {
    {   /* 009bd720 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bd725u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9bd720u; recomp_jump(c, 0x9bd725u); return;
}
__attribute__((noinline)) void fn_009bd725(X86 *RECOMP_CTX c) {
    wr32(0xae31d4u, (uint32_t)(c->r[0]));  /* 009bd725 MOV dword ptr [0xae31d4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bd72a RET */
}
__attribute__((noinline)) void fn_009bd730(X86 *RECOMP_CTX c) {
    {   /* 009bd730 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bd735u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9bd730u; recomp_jump(c, 0x9bd735u); return;
}
__attribute__((noinline)) void fn_009bd735(X86 *RECOMP_CTX c) {
    wr32(0xae31ecu, (uint32_t)(c->r[0]));  /* 009bd735 MOV dword ptr [0xae31ec],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bd73a RET */
}
__attribute__((noinline)) void fn_009bd740(X86 *RECOMP_CTX c) {
    {   /* 009bd740 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bd745u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9bd740u; recomp_jump(c, 0x9bd745u); return;
}
__attribute__((noinline)) void fn_009bd745(X86 *RECOMP_CTX c) {
    wr32(0xae3214u, (uint32_t)(c->r[0]));  /* 009bd745 MOV dword ptr [0xae3214],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bd74a RET */
}
__attribute__((noinline)) void fn_009bd750(X86 *RECOMP_CTX c) {
    {   /* 009bd750 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bd755u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9bd750u; recomp_jump(c, 0x9bd755u); return;
}
__attribute__((noinline)) void fn_009bd755(X86 *RECOMP_CTX c) {
    wr32(0xae31f8u, (uint32_t)(c->r[0]));  /* 009bd755 MOV dword ptr [0xae31f8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bd75a RET */
}
__attribute__((noinline)) void fn_009bd760(X86 *RECOMP_CTX c) {
    {   /* 009bd760 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bd765u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9bd760u; recomp_jump(c, 0x9bd765u); return;
}
__attribute__((noinline)) void fn_009bd765(X86 *RECOMP_CTX c) {
    wr32(0xae31d0u, (uint32_t)(c->r[0]));  /* 009bd765 MOV dword ptr [0xae31d0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bd76a RET */
}
__attribute__((noinline)) void fn_009bd770(X86 *RECOMP_CTX c) {
    {   /* 009bd770 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bd775u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9bd770u; recomp_jump(c, 0x9bd775u); return;
}
__attribute__((noinline)) void fn_009bd775(X86 *RECOMP_CTX c) {
    wr32(0xae3220u, (uint32_t)(c->r[0]));  /* 009bd775 MOV dword ptr [0xae3220],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bd77a RET */
}
__attribute__((noinline)) void fn_009bd780(X86 *RECOMP_CTX c) {
    {   /* 009bd780 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bd785u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9bd780u; recomp_jump(c, 0x9bd785u); return;
}
__attribute__((noinline)) void fn_009bd785(X86 *RECOMP_CTX c) {
    wr32(0xae31dcu, (uint32_t)(c->r[0]));  /* 009bd785 MOV dword ptr [0xae31dc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bd78a RET */
}
__attribute__((noinline)) void fn_009bd790(X86 *RECOMP_CTX c) {
    {   /* 009bd790 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bd795u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9bd790u; recomp_jump(c, 0x9bd795u); return;
}
__attribute__((noinline)) void fn_009bd795(X86 *RECOMP_CTX c) {
    wr32(0xae31e4u, (uint32_t)(c->r[0]));  /* 009bd795 MOV dword ptr [0xae31e4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bd79a RET */
}
__attribute__((noinline)) void fn_009bd7a0(X86 *RECOMP_CTX c) {
    {   /* 009bd7a0 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bd7a5u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9bd7a0u; recomp_jump(c, 0x9bd7a5u); return;
}
__attribute__((noinline)) void fn_009bd7a5(X86 *RECOMP_CTX c) {
    wr32(0xae3224u, (uint32_t)(c->r[0]));  /* 009bd7a5 MOV dword ptr [0xae3224],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bd7aa RET */
}
__attribute__((noinline)) void fn_009bd7b0(X86 *RECOMP_CTX c) {
    {   /* 009bd7b0 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bd7b5u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9bd7b0u; recomp_jump(c, 0x9bd7b5u); return;
}
__attribute__((noinline)) void fn_009bd7b5(X86 *RECOMP_CTX c) {
    wr32(0xae320cu, (uint32_t)(c->r[0]));  /* 009bd7b5 MOV dword ptr [0xae320c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bd7ba RET */
}
__attribute__((noinline)) void fn_009bd7c0(X86 *RECOMP_CTX c) {
    {   /* 009bd7c0 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bd7c5u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9bd7c0u; recomp_jump(c, 0x9bd7c5u); return;
}
__attribute__((noinline)) void fn_009bd7c5(X86 *RECOMP_CTX c) {
    wr32(0xae31e0u, (uint32_t)(c->r[0]));  /* 009bd7c5 MOV dword ptr [0xae31e0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bd7ca RET */
}
__attribute__((noinline)) void fn_009bd7d0(X86 *RECOMP_CTX c) {
    {   /* 009bd7d0 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bd7d5u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9bd7d0u; recomp_jump(c, 0x9bd7d5u); return;
}
__attribute__((noinline)) void fn_009bd7d5(X86 *RECOMP_CTX c) {
    wr32(0xae321cu, (uint32_t)(c->r[0]));  /* 009bd7d5 MOV dword ptr [0xae321c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bd7da RET */
}
__attribute__((noinline)) void fn_009bd7e0(X86 *RECOMP_CTX c) {
    {   /* 009bd7e0 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bd7e5u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9bd7e0u; recomp_jump(c, 0x9bd7e5u); return;
}
__attribute__((noinline)) void fn_009bd7e5(X86 *RECOMP_CTX c) {
    wr32(0xae31d8u, (uint32_t)(c->r[0]));  /* 009bd7e5 MOV dword ptr [0xae31d8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bd7ea RET */
}
__attribute__((noinline)) void fn_009bd7f0(X86 *RECOMP_CTX c) {
    {   /* 009bd7f0 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bd7f5u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9bd7f0u; recomp_jump(c, 0x9bd7f5u); return;
}
__attribute__((noinline)) void fn_009bd7f5(X86 *RECOMP_CTX c) {
    wr32(0xae31f4u, (uint32_t)(c->r[0]));  /* 009bd7f5 MOV dword ptr [0xae31f4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bd7fa RET */
}
__attribute__((noinline)) void fn_009bd800(X86 *RECOMP_CTX c) {
    {   /* 009bd800 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bd805u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9bd800u; recomp_jump(c, 0x9bd805u); return;
}
__attribute__((noinline)) void fn_009bd805(X86 *RECOMP_CTX c) {
    wr32(0xae3204u, (uint32_t)(c->r[0]));  /* 009bd805 MOV dword ptr [0xae3204],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bd80a RET */
}
__attribute__((noinline)) void fn_009bd810(X86 *RECOMP_CTX c) {
    {   /* 009bd810 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bd815u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9bd810u; recomp_jump(c, 0x9bd815u); return;
}
__attribute__((noinline)) void fn_009bd815(X86 *RECOMP_CTX c) {
    wr32(0xae3200u, (uint32_t)(c->r[0]));  /* 009bd815 MOV dword ptr [0xae3200],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bd81a RET */
}
__attribute__((noinline)) void fn_009bd820(X86 *RECOMP_CTX c) {
    {   /* 009bd820 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bd825u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9bd820u; recomp_jump(c, 0x9bd825u); return;
}
__attribute__((noinline)) void fn_009bd825(X86 *RECOMP_CTX c) {
    wr32(0xae3208u, (uint32_t)(c->r[0]));  /* 009bd825 MOV dword ptr [0xae3208],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bd82a RET */
}
__attribute__((noinline)) void fn_009bd830(X86 *RECOMP_CTX c) {
    {   /* 009bd830 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bd835u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9bd830u; recomp_jump(c, 0x9bd835u); return;
}
__attribute__((noinline)) void fn_009bd835(X86 *RECOMP_CTX c) {
    wr32(0xae31fcu, (uint32_t)(c->r[0]));  /* 009bd835 MOV dword ptr [0xae31fc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bd83a RET */
}
__attribute__((noinline)) void fn_009bd840(X86 *RECOMP_CTX c) {
    {   /* 009bd840 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bd845u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9bd840u; recomp_jump(c, 0x9bd845u); return;
}
__attribute__((noinline)) void fn_009bd845(X86 *RECOMP_CTX c) {
    wr32(0xae31e8u, (uint32_t)(c->r[0]));  /* 009bd845 MOV dword ptr [0xae31e8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bd84a RET */
}
__attribute__((noinline)) void fn_009bd850(X86 *RECOMP_CTX c) {
    {   /* 009bd850 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bd855u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9bd850u; recomp_jump(c, 0x9bd855u); return;
}
__attribute__((noinline)) void fn_009bd855(X86 *RECOMP_CTX c) {
    wr32(0xae3210u, (uint32_t)(c->r[0]));  /* 009bd855 MOV dword ptr [0xae3210],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bd85a RET */
}
__attribute__((noinline)) void fn_009bd860(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae3218u;  /* 009bd860 MOV ECX,0xae3218 */
    c->eip = 0x9bd865u; recomp_jump(c, 0x6f0c20u); return;  /* 009bd865 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009bd870(X86 *RECOMP_CTX c) {
    {   /* 009bd870 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bd875u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9bd870u; recomp_jump(c, 0x9bd875u); return;
}
__attribute__((noinline)) void fn_009bd875(X86 *RECOMP_CTX c) {
    wr32(0xae3248u, (uint32_t)(c->r[0]));  /* 009bd875 MOV dword ptr [0xae3248],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bd87a RET */
}
__attribute__((noinline)) void fn_009bd880(X86 *RECOMP_CTX c) {
    {   /* 009bd880 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bd885u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9bd880u; recomp_jump(c, 0x9bd885u); return;
}
__attribute__((noinline)) void fn_009bd885(X86 *RECOMP_CTX c) {
    wr32(0xae322cu, (uint32_t)(c->r[0]));  /* 009bd885 MOV dword ptr [0xae322c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bd88a RET */
}
__attribute__((noinline)) void fn_009bd890(X86 *RECOMP_CTX c) {
    {   /* 009bd890 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bd895u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9bd890u; recomp_jump(c, 0x9bd895u); return;
}
__attribute__((noinline)) void fn_009bd895(X86 *RECOMP_CTX c) {
    wr32(0xae3244u, (uint32_t)(c->r[0]));  /* 009bd895 MOV dword ptr [0xae3244],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bd89a RET */
}
__attribute__((noinline)) void fn_009bd8a0(X86 *RECOMP_CTX c) {
    {   /* 009bd8a0 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bd8a5u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9bd8a0u; recomp_jump(c, 0x9bd8a5u); return;
}
__attribute__((noinline)) void fn_009bd8a5(X86 *RECOMP_CTX c) {
    wr32(0xae326cu, (uint32_t)(c->r[0]));  /* 009bd8a5 MOV dword ptr [0xae326c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bd8aa RET */
}
__attribute__((noinline)) void fn_009bd8b0(X86 *RECOMP_CTX c) {
    {   /* 009bd8b0 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bd8b5u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9bd8b0u; recomp_jump(c, 0x9bd8b5u); return;
}
__attribute__((noinline)) void fn_009bd8b5(X86 *RECOMP_CTX c) {
    wr32(0xae3250u, (uint32_t)(c->r[0]));  /* 009bd8b5 MOV dword ptr [0xae3250],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bd8ba RET */
}
__attribute__((noinline)) void fn_009bd8c0(X86 *RECOMP_CTX c) {
    {   /* 009bd8c0 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bd8c5u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9bd8c0u; recomp_jump(c, 0x9bd8c5u); return;
}
__attribute__((noinline)) void fn_009bd8c5(X86 *RECOMP_CTX c) {
    wr32(0xae3228u, (uint32_t)(c->r[0]));  /* 009bd8c5 MOV dword ptr [0xae3228],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bd8ca RET */
}
__attribute__((noinline)) void fn_009bd8d0(X86 *RECOMP_CTX c) {
    {   /* 009bd8d0 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bd8d5u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9bd8d0u; recomp_jump(c, 0x9bd8d5u); return;
}
__attribute__((noinline)) void fn_009bd8d5(X86 *RECOMP_CTX c) {
    wr32(0xae3278u, (uint32_t)(c->r[0]));  /* 009bd8d5 MOV dword ptr [0xae3278],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bd8da RET */
}
__attribute__((noinline)) void fn_009bd8e0(X86 *RECOMP_CTX c) {
    {   /* 009bd8e0 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bd8e5u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9bd8e0u; recomp_jump(c, 0x9bd8e5u); return;
}
__attribute__((noinline)) void fn_009bd8e5(X86 *RECOMP_CTX c) {
    wr32(0xae3234u, (uint32_t)(c->r[0]));  /* 009bd8e5 MOV dword ptr [0xae3234],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bd8ea RET */
}
__attribute__((noinline)) void fn_009bd8f0(X86 *RECOMP_CTX c) {
    {   /* 009bd8f0 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bd8f5u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9bd8f0u; recomp_jump(c, 0x9bd8f5u); return;
}
__attribute__((noinline)) void fn_009bd8f5(X86 *RECOMP_CTX c) {
    wr32(0xae323cu, (uint32_t)(c->r[0]));  /* 009bd8f5 MOV dword ptr [0xae323c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bd8fa RET */
}
__attribute__((noinline)) void fn_009bd900(X86 *RECOMP_CTX c) {
    {   /* 009bd900 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bd905u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9bd900u; recomp_jump(c, 0x9bd905u); return;
}
__attribute__((noinline)) void fn_009bd905(X86 *RECOMP_CTX c) {
    wr32(0xae327cu, (uint32_t)(c->r[0]));  /* 009bd905 MOV dword ptr [0xae327c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bd90a RET */
}
__attribute__((noinline)) void fn_009bd910(X86 *RECOMP_CTX c) {
    {   /* 009bd910 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bd915u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9bd910u; recomp_jump(c, 0x9bd915u); return;
}
__attribute__((noinline)) void fn_009bd915(X86 *RECOMP_CTX c) {
    wr32(0xae3264u, (uint32_t)(c->r[0]));  /* 009bd915 MOV dword ptr [0xae3264],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bd91a RET */
}
__attribute__((noinline)) void fn_009bd920(X86 *RECOMP_CTX c) {
    {   /* 009bd920 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bd925u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9bd920u; recomp_jump(c, 0x9bd925u); return;
}
__attribute__((noinline)) void fn_009bd925(X86 *RECOMP_CTX c) {
    wr32(0xae3238u, (uint32_t)(c->r[0]));  /* 009bd925 MOV dword ptr [0xae3238],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bd92a RET */
}
__attribute__((noinline)) void fn_009bd930(X86 *RECOMP_CTX c) {
    {   /* 009bd930 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bd935u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9bd930u; recomp_jump(c, 0x9bd935u); return;
}
__attribute__((noinline)) void fn_009bd935(X86 *RECOMP_CTX c) {
    wr32(0xae3274u, (uint32_t)(c->r[0]));  /* 009bd935 MOV dword ptr [0xae3274],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bd93a RET */
}
__attribute__((noinline)) void fn_009bd940(X86 *RECOMP_CTX c) {
    {   /* 009bd940 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bd945u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9bd940u; recomp_jump(c, 0x9bd945u); return;
}
__attribute__((noinline)) void fn_009bd945(X86 *RECOMP_CTX c) {
    wr32(0xae3230u, (uint32_t)(c->r[0]));  /* 009bd945 MOV dword ptr [0xae3230],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bd94a RET */
}
__attribute__((noinline)) void fn_009bd950(X86 *RECOMP_CTX c) {
    {   /* 009bd950 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bd955u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9bd950u; recomp_jump(c, 0x9bd955u); return;
}
__attribute__((noinline)) void fn_009bd955(X86 *RECOMP_CTX c) {
    wr32(0xae324cu, (uint32_t)(c->r[0]));  /* 009bd955 MOV dword ptr [0xae324c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bd95a RET */
}
__attribute__((noinline)) void fn_009bd960(X86 *RECOMP_CTX c) {
    {   /* 009bd960 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bd965u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9bd960u; recomp_jump(c, 0x9bd965u); return;
}
__attribute__((noinline)) void fn_009bd965(X86 *RECOMP_CTX c) {
    wr32(0xae325cu, (uint32_t)(c->r[0]));  /* 009bd965 MOV dword ptr [0xae325c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bd96a RET */
}
__attribute__((noinline)) void fn_009bd970(X86 *RECOMP_CTX c) {
    {   /* 009bd970 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bd975u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9bd970u; recomp_jump(c, 0x9bd975u); return;
}
__attribute__((noinline)) void fn_009bd975(X86 *RECOMP_CTX c) {
    wr32(0xae3258u, (uint32_t)(c->r[0]));  /* 009bd975 MOV dword ptr [0xae3258],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bd97a RET */
}
__attribute__((noinline)) void fn_009bd980(X86 *RECOMP_CTX c) {
    {   /* 009bd980 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bd985u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9bd980u; recomp_jump(c, 0x9bd985u); return;
}
__attribute__((noinline)) void fn_009bd985(X86 *RECOMP_CTX c) {
    wr32(0xae3260u, (uint32_t)(c->r[0]));  /* 009bd985 MOV dword ptr [0xae3260],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bd98a RET */
}
__attribute__((noinline)) void fn_009bd990(X86 *RECOMP_CTX c) {
    {   /* 009bd990 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bd995u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9bd990u; recomp_jump(c, 0x9bd995u); return;
}
__attribute__((noinline)) void fn_009bd995(X86 *RECOMP_CTX c) {
    wr32(0xae3254u, (uint32_t)(c->r[0]));  /* 009bd995 MOV dword ptr [0xae3254],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bd99a RET */
}
__attribute__((noinline)) void fn_009bd9a0(X86 *RECOMP_CTX c) {
    {   /* 009bd9a0 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bd9a5u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9bd9a0u; recomp_jump(c, 0x9bd9a5u); return;
}
__attribute__((noinline)) void fn_009bd9a5(X86 *RECOMP_CTX c) {
    wr32(0xae3240u, (uint32_t)(c->r[0]));  /* 009bd9a5 MOV dword ptr [0xae3240],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bd9aa RET */
}
__attribute__((noinline)) void fn_009bd9b0(X86 *RECOMP_CTX c) {
    {   /* 009bd9b0 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bd9b5u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9bd9b0u; recomp_jump(c, 0x9bd9b5u); return;
}
__attribute__((noinline)) void fn_009bd9b5(X86 *RECOMP_CTX c) {
    wr32(0xae3268u, (uint32_t)(c->r[0]));  /* 009bd9b5 MOV dword ptr [0xae3268],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bd9ba RET */
}
__attribute__((noinline)) void fn_009bd9c0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae3270u;  /* 009bd9c0 MOV ECX,0xae3270 */
    c->eip = 0x9bd9c5u; recomp_jump(c, 0x6f0c20u); return;  /* 009bd9c5 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009bd9d0(X86 *RECOMP_CTX c) {
    {   /* 009bd9d0 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bd9d5u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9bd9d0u; recomp_jump(c, 0x9bd9d5u); return;
}
__attribute__((noinline)) void fn_009bd9d5(X86 *RECOMP_CTX c) {
    wr32(0xae32c8u, (uint32_t)(c->r[0]));  /* 009bd9d5 MOV dword ptr [0xae32c8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bd9da RET */
}
__attribute__((noinline)) void fn_009bd9e0(X86 *RECOMP_CTX c) {
    {   /* 009bd9e0 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bd9e5u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9bd9e0u; recomp_jump(c, 0x9bd9e5u); return;
}
__attribute__((noinline)) void fn_009bd9e5(X86 *RECOMP_CTX c) {
    wr32(0xae32acu, (uint32_t)(c->r[0]));  /* 009bd9e5 MOV dword ptr [0xae32ac],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bd9ea RET */
}
__attribute__((noinline)) void fn_009bd9f0(X86 *RECOMP_CTX c) {
    {   /* 009bd9f0 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bd9f5u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9bd9f0u; recomp_jump(c, 0x9bd9f5u); return;
}
__attribute__((noinline)) void fn_009bd9f5(X86 *RECOMP_CTX c) {
    wr32(0xae32c4u, (uint32_t)(c->r[0]));  /* 009bd9f5 MOV dword ptr [0xae32c4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bd9fa RET */
}
__attribute__((noinline)) void fn_009bda00(X86 *RECOMP_CTX c) {
    {   /* 009bda00 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bda05u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9bda00u; recomp_jump(c, 0x9bda05u); return;
}
__attribute__((noinline)) void fn_009bda05(X86 *RECOMP_CTX c) {
    wr32(0xae336cu, (uint32_t)(c->r[0]));  /* 009bda05 MOV dword ptr [0xae336c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bda0a RET */
}
__attribute__((noinline)) void fn_009bda10(X86 *RECOMP_CTX c) {
    {   /* 009bda10 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bda15u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9bda10u; recomp_jump(c, 0x9bda15u); return;
}
__attribute__((noinline)) void fn_009bda15(X86 *RECOMP_CTX c) {
    wr32(0xae32d0u, (uint32_t)(c->r[0]));  /* 009bda15 MOV dword ptr [0xae32d0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bda1a RET */
}
__attribute__((noinline)) void fn_009bda20(X86 *RECOMP_CTX c) {
    {   /* 009bda20 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bda25u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9bda20u; recomp_jump(c, 0x9bda25u); return;
}
__attribute__((noinline)) void fn_009bda25(X86 *RECOMP_CTX c) {
    wr32(0xae32a8u, (uint32_t)(c->r[0]));  /* 009bda25 MOV dword ptr [0xae32a8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bda2a RET */
}
__attribute__((noinline)) void fn_009bda30(X86 *RECOMP_CTX c) {
    {   /* 009bda30 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bda35u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9bda30u; recomp_jump(c, 0x9bda35u); return;
}
__attribute__((noinline)) void fn_009bda35(X86 *RECOMP_CTX c) {
    wr32(0xae3378u, (uint32_t)(c->r[0]));  /* 009bda35 MOV dword ptr [0xae3378],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bda3a RET */
}
__attribute__((noinline)) void fn_009bda40(X86 *RECOMP_CTX c) {
    {   /* 009bda40 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bda45u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9bda40u; recomp_jump(c, 0x9bda45u); return;
}
__attribute__((noinline)) void fn_009bda45(X86 *RECOMP_CTX c) {
    wr32(0xae32b4u, (uint32_t)(c->r[0]));  /* 009bda45 MOV dword ptr [0xae32b4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bda4a RET */
}
__attribute__((noinline)) void fn_009bda50(X86 *RECOMP_CTX c) {
    {   /* 009bda50 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bda55u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9bda50u; recomp_jump(c, 0x9bda55u); return;
}
__attribute__((noinline)) void fn_009bda55(X86 *RECOMP_CTX c) {
    wr32(0xae32bcu, (uint32_t)(c->r[0]));  /* 009bda55 MOV dword ptr [0xae32bc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bda5a RET */
}
__attribute__((noinline)) void fn_009bda60(X86 *RECOMP_CTX c) {
    {   /* 009bda60 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bda65u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9bda60u; recomp_jump(c, 0x9bda65u); return;
}
__attribute__((noinline)) void fn_009bda65(X86 *RECOMP_CTX c) {
    wr32(0xae337cu, (uint32_t)(c->r[0]));  /* 009bda65 MOV dword ptr [0xae337c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bda6a RET */
}
__attribute__((noinline)) void fn_009bda70(X86 *RECOMP_CTX c) {
    {   /* 009bda70 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bda75u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9bda70u; recomp_jump(c, 0x9bda75u); return;
}
__attribute__((noinline)) void fn_009bda75(X86 *RECOMP_CTX c) {
    wr32(0xae3364u, (uint32_t)(c->r[0]));  /* 009bda75 MOV dword ptr [0xae3364],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bda7a RET */
}
__attribute__((noinline)) void fn_009bda80(X86 *RECOMP_CTX c) {
    {   /* 009bda80 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bda85u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9bda80u; recomp_jump(c, 0x9bda85u); return;
}
__attribute__((noinline)) void fn_009bda85(X86 *RECOMP_CTX c) {
    wr32(0xae32b8u, (uint32_t)(c->r[0]));  /* 009bda85 MOV dword ptr [0xae32b8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bda8a RET */
}
__attribute__((noinline)) void fn_009bda90(X86 *RECOMP_CTX c) {
    {   /* 009bda90 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bda95u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9bda90u; recomp_jump(c, 0x9bda95u); return;
}
__attribute__((noinline)) void fn_009bda95(X86 *RECOMP_CTX c) {
    wr32(0xae3374u, (uint32_t)(c->r[0]));  /* 009bda95 MOV dword ptr [0xae3374],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bda9a RET */
}
__attribute__((noinline)) void fn_009bdaa0(X86 *RECOMP_CTX c) {
    {   /* 009bdaa0 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bdaa5u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9bdaa0u; recomp_jump(c, 0x9bdaa5u); return;
}
__attribute__((noinline)) void fn_009bdaa5(X86 *RECOMP_CTX c) {
    wr32(0xae32b0u, (uint32_t)(c->r[0]));  /* 009bdaa5 MOV dword ptr [0xae32b0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bdaaa RET */
}
__attribute__((noinline)) void fn_009bdab0(X86 *RECOMP_CTX c) {
    {   /* 009bdab0 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bdab5u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9bdab0u; recomp_jump(c, 0x9bdab5u); return;
}
__attribute__((noinline)) void fn_009bdab5(X86 *RECOMP_CTX c) {
    wr32(0xae32ccu, (uint32_t)(c->r[0]));  /* 009bdab5 MOV dword ptr [0xae32cc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bdaba RET */
}
__attribute__((noinline)) void fn_009bdac0(X86 *RECOMP_CTX c) {
    {   /* 009bdac0 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bdac5u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9bdac0u; recomp_jump(c, 0x9bdac5u); return;
}
__attribute__((noinline)) void fn_009bdac5(X86 *RECOMP_CTX c) {
    wr32(0xae32dcu, (uint32_t)(c->r[0]));  /* 009bdac5 MOV dword ptr [0xae32dc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bdaca RET */
}
__attribute__((noinline)) void fn_009bdad0(X86 *RECOMP_CTX c) {
    {   /* 009bdad0 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bdad5u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9bdad0u; recomp_jump(c, 0x9bdad5u); return;
}
__attribute__((noinline)) void fn_009bdad5(X86 *RECOMP_CTX c) {
    wr32(0xae32d8u, (uint32_t)(c->r[0]));  /* 009bdad5 MOV dword ptr [0xae32d8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bdada RET */
}
__attribute__((noinline)) void fn_009bdae0(X86 *RECOMP_CTX c) {
    {   /* 009bdae0 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bdae5u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9bdae0u; recomp_jump(c, 0x9bdae5u); return;
}
__attribute__((noinline)) void fn_009bdae5(X86 *RECOMP_CTX c) {
    wr32(0xae3360u, (uint32_t)(c->r[0]));  /* 009bdae5 MOV dword ptr [0xae3360],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bdaea RET */
}
__attribute__((noinline)) void fn_009bdaf0(X86 *RECOMP_CTX c) {
    {   /* 009bdaf0 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bdaf5u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9bdaf0u; recomp_jump(c, 0x9bdaf5u); return;
}
__attribute__((noinline)) void fn_009bdaf5(X86 *RECOMP_CTX c) {
    wr32(0xae32d4u, (uint32_t)(c->r[0]));  /* 009bdaf5 MOV dword ptr [0xae32d4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bdafa RET */
}
__attribute__((noinline)) void fn_009bdb00(X86 *RECOMP_CTX c) {
    {   /* 009bdb00 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bdb05u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9bdb00u; recomp_jump(c, 0x9bdb05u); return;
}
__attribute__((noinline)) void fn_009bdb05(X86 *RECOMP_CTX c) {
    wr32(0xae32c0u, (uint32_t)(c->r[0]));  /* 009bdb05 MOV dword ptr [0xae32c0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bdb0a RET */
}
__attribute__((noinline)) void fn_009bdb10(X86 *RECOMP_CTX c) {
    {   /* 009bdb10 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bdb15u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9bdb10u; recomp_jump(c, 0x9bdb15u); return;
}
__attribute__((noinline)) void fn_009bdb15(X86 *RECOMP_CTX c) {
    wr32(0xae3368u, (uint32_t)(c->r[0]));  /* 009bdb15 MOV dword ptr [0xae3368],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bdb1a RET */
}
__attribute__((noinline)) void fn_009bdb20(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae3370u;  /* 009bdb20 MOV ECX,0xae3370 */
    c->eip = 0x9bdb25u; recomp_jump(c, 0x6f0c20u); return;  /* 009bdb25 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009bdb30(X86 *RECOMP_CTX c) {
    {   /* 009bdb30 PUSH 0x5b2300 */
        uint32_t v_ = 0x5b2300u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009bdb35 PUSH 0x5b29d0 */
        uint32_t v_ = 0x5b29d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009bdb3a PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009bdb3c PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009bdb3e PUSH 0xae32e0 */
        uint32_t v_ = 0xae32e0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009bdb43 CALL 0x962f5b */
        c->r[4] -= 4; wr32(c->r[4], 0x9bdb48u);
        recomp_call(c, 0x962f5bu);
    }
    c->eip = 0x9bdb43u; recomp_jump(c, 0x9bdb48u); return;
}
__attribute__((noinline)) void fn_009bdb48(X86 *RECOMP_CTX c) {
    {   /* 009bdb48 PUSH 0x9e83e0 */
        uint32_t v_ = 0x9e83e0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009bdb4d CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9bdb52u);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9bdb4du; recomp_jump(c, 0x9bdb52u); return;
}
__attribute__((noinline)) void fn_009bdb52(X86 *RECOMP_CTX c) {
    {   /* 009bdb52 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bdb53 RET */
}
__attribute__((noinline)) void fn_009bdb60(X86 *RECOMP_CTX c) {
    {   /* 009bdb60 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bdb65u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9bdb60u; recomp_jump(c, 0x9bdb65u); return;
}
__attribute__((noinline)) void fn_009bdb65(X86 *RECOMP_CTX c) {
    wr32(0xae34c0u, (uint32_t)(c->r[0]));  /* 009bdb65 MOV dword ptr [0xae34c0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bdb6a RET */
}
__attribute__((noinline)) void fn_009bdb70(X86 *RECOMP_CTX c) {
    {   /* 009bdb70 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bdb75u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9bdb70u; recomp_jump(c, 0x9bdb75u); return;
}
__attribute__((noinline)) void fn_009bdb75(X86 *RECOMP_CTX c) {
    wr32(0xae34a4u, (uint32_t)(c->r[0]));  /* 009bdb75 MOV dword ptr [0xae34a4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bdb7a RET */
}
__attribute__((noinline)) void fn_009bdb80(X86 *RECOMP_CTX c) {
    {   /* 009bdb80 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bdb85u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9bdb80u; recomp_jump(c, 0x9bdb85u); return;
}
__attribute__((noinline)) void fn_009bdb85(X86 *RECOMP_CTX c) {
    wr32(0xae34bcu, (uint32_t)(c->r[0]));  /* 009bdb85 MOV dword ptr [0xae34bc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bdb8a RET */
}
__attribute__((noinline)) void fn_009bdb90(X86 *RECOMP_CTX c) {
    {   /* 009bdb90 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bdb95u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9bdb90u; recomp_jump(c, 0x9bdb95u); return;
}
__attribute__((noinline)) void fn_009bdb95(X86 *RECOMP_CTX c) {
    wr32(0xae34e4u, (uint32_t)(c->r[0]));  /* 009bdb95 MOV dword ptr [0xae34e4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bdb9a RET */
}
__attribute__((noinline)) void fn_009bdba0(X86 *RECOMP_CTX c) {
    {   /* 009bdba0 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bdba5u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9bdba0u; recomp_jump(c, 0x9bdba5u); return;
}
__attribute__((noinline)) void fn_009bdba5(X86 *RECOMP_CTX c) {
    wr32(0xae34c8u, (uint32_t)(c->r[0]));  /* 009bdba5 MOV dword ptr [0xae34c8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bdbaa RET */
}
__attribute__((noinline)) void fn_009bdbb0(X86 *RECOMP_CTX c) {
    {   /* 009bdbb0 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bdbb5u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9bdbb0u; recomp_jump(c, 0x9bdbb5u); return;
}
__attribute__((noinline)) void fn_009bdbb5(X86 *RECOMP_CTX c) {
    wr32(0xae34a0u, (uint32_t)(c->r[0]));  /* 009bdbb5 MOV dword ptr [0xae34a0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bdbba RET */
}
__attribute__((noinline)) void fn_009bdbc0(X86 *RECOMP_CTX c) {
    {   /* 009bdbc0 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bdbc5u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9bdbc0u; recomp_jump(c, 0x9bdbc5u); return;
}
__attribute__((noinline)) void fn_009bdbc5(X86 *RECOMP_CTX c) {
    wr32(0xae34f0u, (uint32_t)(c->r[0]));  /* 009bdbc5 MOV dword ptr [0xae34f0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bdbca RET */
}
__attribute__((noinline)) void fn_009bdbd0(X86 *RECOMP_CTX c) {
    {   /* 009bdbd0 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bdbd5u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9bdbd0u; recomp_jump(c, 0x9bdbd5u); return;
}
__attribute__((noinline)) void fn_009bdbd5(X86 *RECOMP_CTX c) {
    wr32(0xae34acu, (uint32_t)(c->r[0]));  /* 009bdbd5 MOV dword ptr [0xae34ac],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bdbda RET */
}
__attribute__((noinline)) void fn_009bdbe0(X86 *RECOMP_CTX c) {
    {   /* 009bdbe0 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bdbe5u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9bdbe0u; recomp_jump(c, 0x9bdbe5u); return;
}
__attribute__((noinline)) void fn_009bdbe5(X86 *RECOMP_CTX c) {
    wr32(0xae34b4u, (uint32_t)(c->r[0]));  /* 009bdbe5 MOV dword ptr [0xae34b4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bdbea RET */
}
__attribute__((noinline)) void fn_009bdbf0(X86 *RECOMP_CTX c) {
    {   /* 009bdbf0 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bdbf5u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9bdbf0u; recomp_jump(c, 0x9bdbf5u); return;
}
__attribute__((noinline)) void fn_009bdbf5(X86 *RECOMP_CTX c) {
    wr32(0xae34f4u, (uint32_t)(c->r[0]));  /* 009bdbf5 MOV dword ptr [0xae34f4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bdbfa RET */
}
__attribute__((noinline)) void fn_009bdc00(X86 *RECOMP_CTX c) {
    {   /* 009bdc00 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bdc05u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9bdc00u; recomp_jump(c, 0x9bdc05u); return;
}
__attribute__((noinline)) void fn_009bdc05(X86 *RECOMP_CTX c) {
    wr32(0xae34dcu, (uint32_t)(c->r[0]));  /* 009bdc05 MOV dword ptr [0xae34dc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bdc0a RET */
}
__attribute__((noinline)) void fn_009bdc10(X86 *RECOMP_CTX c) {
    {   /* 009bdc10 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bdc15u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9bdc10u; recomp_jump(c, 0x9bdc15u); return;
}
__attribute__((noinline)) void fn_009bdc15(X86 *RECOMP_CTX c) {
    wr32(0xae34b0u, (uint32_t)(c->r[0]));  /* 009bdc15 MOV dword ptr [0xae34b0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bdc1a RET */
}
__attribute__((noinline)) void fn_009bdc20(X86 *RECOMP_CTX c) {
    {   /* 009bdc20 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bdc25u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9bdc20u; recomp_jump(c, 0x9bdc25u); return;
}
__attribute__((noinline)) void fn_009bdc25(X86 *RECOMP_CTX c) {
    wr32(0xae34ecu, (uint32_t)(c->r[0]));  /* 009bdc25 MOV dword ptr [0xae34ec],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bdc2a RET */
}
__attribute__((noinline)) void fn_009bdc30(X86 *RECOMP_CTX c) {
    {   /* 009bdc30 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bdc35u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9bdc30u; recomp_jump(c, 0x9bdc35u); return;
}
__attribute__((noinline)) void fn_009bdc35(X86 *RECOMP_CTX c) {
    wr32(0xae34a8u, (uint32_t)(c->r[0]));  /* 009bdc35 MOV dword ptr [0xae34a8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bdc3a RET */
}
__attribute__((noinline)) void fn_009bdc40(X86 *RECOMP_CTX c) {
    {   /* 009bdc40 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bdc45u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9bdc40u; recomp_jump(c, 0x9bdc45u); return;
}
__attribute__((noinline)) void fn_009bdc45(X86 *RECOMP_CTX c) {
    wr32(0xae34c4u, (uint32_t)(c->r[0]));  /* 009bdc45 MOV dword ptr [0xae34c4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bdc4a RET */
}
__attribute__((noinline)) void fn_009bdc50(X86 *RECOMP_CTX c) {
    {   /* 009bdc50 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bdc55u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9bdc50u; recomp_jump(c, 0x9bdc55u); return;
}
__attribute__((noinline)) void fn_009bdc55(X86 *RECOMP_CTX c) {
    wr32(0xae34d4u, (uint32_t)(c->r[0]));  /* 009bdc55 MOV dword ptr [0xae34d4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bdc5a RET */
}
__attribute__((noinline)) void fn_009bdc60(X86 *RECOMP_CTX c) {
    {   /* 009bdc60 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bdc65u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9bdc60u; recomp_jump(c, 0x9bdc65u); return;
}
__attribute__((noinline)) void fn_009bdc65(X86 *RECOMP_CTX c) {
    wr32(0xae34d0u, (uint32_t)(c->r[0]));  /* 009bdc65 MOV dword ptr [0xae34d0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bdc6a RET */
}
__attribute__((noinline)) void fn_009bdc70(X86 *RECOMP_CTX c) {
    {   /* 009bdc70 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bdc75u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9bdc70u; recomp_jump(c, 0x9bdc75u); return;
}
__attribute__((noinline)) void fn_009bdc75(X86 *RECOMP_CTX c) {
    wr32(0xae34d8u, (uint32_t)(c->r[0]));  /* 009bdc75 MOV dword ptr [0xae34d8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bdc7a RET */
}
__attribute__((noinline)) void fn_009bdc80(X86 *RECOMP_CTX c) {
    {   /* 009bdc80 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bdc85u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9bdc80u; recomp_jump(c, 0x9bdc85u); return;
}
__attribute__((noinline)) void fn_009bdc85(X86 *RECOMP_CTX c) {
    wr32(0xae34ccu, (uint32_t)(c->r[0]));  /* 009bdc85 MOV dword ptr [0xae34cc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bdc8a RET */
}
__attribute__((noinline)) void fn_009bdc90(X86 *RECOMP_CTX c) {
    {   /* 009bdc90 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bdc95u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9bdc90u; recomp_jump(c, 0x9bdc95u); return;
}
__attribute__((noinline)) void fn_009bdc95(X86 *RECOMP_CTX c) {
    wr32(0xae34b8u, (uint32_t)(c->r[0]));  /* 009bdc95 MOV dword ptr [0xae34b8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bdc9a RET */
}
__attribute__((noinline)) void fn_009bdca0(X86 *RECOMP_CTX c) {
    {   /* 009bdca0 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bdca5u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9bdca0u; recomp_jump(c, 0x9bdca5u); return;
}
__attribute__((noinline)) void fn_009bdca5(X86 *RECOMP_CTX c) {
    wr32(0xae34e0u, (uint32_t)(c->r[0]));  /* 009bdca5 MOV dword ptr [0xae34e0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bdcaa RET */
}
__attribute__((noinline)) void fn_009bdcb0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae34e8u;  /* 009bdcb0 MOV ECX,0xae34e8 */
    c->eip = 0x9bdcb5u; recomp_jump(c, 0x6f0c20u); return;  /* 009bdcb5 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009bdcc0(X86 *RECOMP_CTX c) {
    {   /* 009bdcc0 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bdcc5u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9bdcc0u; recomp_jump(c, 0x9bdcc5u); return;
}
__attribute__((noinline)) void fn_009bdcc5(X86 *RECOMP_CTX c) {
    wr32(0xae37acu, (uint32_t)(c->r[0]));  /* 009bdcc5 MOV dword ptr [0xae37ac],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bdcca RET */
}
__attribute__((noinline)) void fn_009bdcd0(X86 *RECOMP_CTX c) {
    {   /* 009bdcd0 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bdcd5u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9bdcd0u; recomp_jump(c, 0x9bdcd5u); return;
}
__attribute__((noinline)) void fn_009bdcd5(X86 *RECOMP_CTX c) {
    wr32(0xae3790u, (uint32_t)(c->r[0]));  /* 009bdcd5 MOV dword ptr [0xae3790],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bdcda RET */
}
__attribute__((noinline)) void fn_009bdce0(X86 *RECOMP_CTX c) {
    {   /* 009bdce0 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bdce5u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9bdce0u; recomp_jump(c, 0x9bdce5u); return;
}
__attribute__((noinline)) void fn_009bdce5(X86 *RECOMP_CTX c) {
    wr32(0xae37a8u, (uint32_t)(c->r[0]));  /* 009bdce5 MOV dword ptr [0xae37a8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bdcea RET */
}
__attribute__((noinline)) void fn_009bdcf0(X86 *RECOMP_CTX c) {
    {   /* 009bdcf0 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bdcf5u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9bdcf0u; recomp_jump(c, 0x9bdcf5u); return;
}
__attribute__((noinline)) void fn_009bdcf5(X86 *RECOMP_CTX c) {
    wr32(0xae37d0u, (uint32_t)(c->r[0]));  /* 009bdcf5 MOV dword ptr [0xae37d0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bdcfa RET */
}
__attribute__((noinline)) void fn_009bdd00(X86 *RECOMP_CTX c) {
    {   /* 009bdd00 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bdd05u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9bdd00u; recomp_jump(c, 0x9bdd05u); return;
}
__attribute__((noinline)) void fn_009bdd05(X86 *RECOMP_CTX c) {
    wr32(0xae37b4u, (uint32_t)(c->r[0]));  /* 009bdd05 MOV dword ptr [0xae37b4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bdd0a RET */
}
__attribute__((noinline)) void fn_009bdd10(X86 *RECOMP_CTX c) {
    {   /* 009bdd10 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bdd15u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9bdd10u; recomp_jump(c, 0x9bdd15u); return;
}
__attribute__((noinline)) void fn_009bdd15(X86 *RECOMP_CTX c) {
    wr32(0xae378cu, (uint32_t)(c->r[0]));  /* 009bdd15 MOV dword ptr [0xae378c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bdd1a RET */
}
__attribute__((noinline)) void fn_009bdd20(X86 *RECOMP_CTX c) {
    {   /* 009bdd20 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bdd25u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9bdd20u; recomp_jump(c, 0x9bdd25u); return;
}
__attribute__((noinline)) void fn_009bdd25(X86 *RECOMP_CTX c) {
    wr32(0xae37dcu, (uint32_t)(c->r[0]));  /* 009bdd25 MOV dword ptr [0xae37dc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bdd2a RET */
}
__attribute__((noinline)) void fn_009bdd30(X86 *RECOMP_CTX c) {
    {   /* 009bdd30 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bdd35u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9bdd30u; recomp_jump(c, 0x9bdd35u); return;
}
__attribute__((noinline)) void fn_009bdd35(X86 *RECOMP_CTX c) {
    wr32(0xae3798u, (uint32_t)(c->r[0]));  /* 009bdd35 MOV dword ptr [0xae3798],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bdd3a RET */
}
__attribute__((noinline)) void fn_009bdd40(X86 *RECOMP_CTX c) {
    {   /* 009bdd40 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bdd45u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9bdd40u; recomp_jump(c, 0x9bdd45u); return;
}
__attribute__((noinline)) void fn_009bdd45(X86 *RECOMP_CTX c) {
    wr32(0xae37a0u, (uint32_t)(c->r[0]));  /* 009bdd45 MOV dword ptr [0xae37a0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bdd4a RET */
}
__attribute__((noinline)) void fn_009bdd50(X86 *RECOMP_CTX c) {
    {   /* 009bdd50 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bdd55u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9bdd50u; recomp_jump(c, 0x9bdd55u); return;
}
__attribute__((noinline)) void fn_009bdd55(X86 *RECOMP_CTX c) {
    wr32(0xae37e0u, (uint32_t)(c->r[0]));  /* 009bdd55 MOV dword ptr [0xae37e0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bdd5a RET */
}
__attribute__((noinline)) void fn_009bdd60(X86 *RECOMP_CTX c) {
    {   /* 009bdd60 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bdd65u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9bdd60u; recomp_jump(c, 0x9bdd65u); return;
}
__attribute__((noinline)) void fn_009bdd65(X86 *RECOMP_CTX c) {
    wr32(0xae37c8u, (uint32_t)(c->r[0]));  /* 009bdd65 MOV dword ptr [0xae37c8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bdd6a RET */
}
__attribute__((noinline)) void fn_009bdd70(X86 *RECOMP_CTX c) {
    {   /* 009bdd70 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bdd75u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9bdd70u; recomp_jump(c, 0x9bdd75u); return;
}
__attribute__((noinline)) void fn_009bdd75(X86 *RECOMP_CTX c) {
    wr32(0xae379cu, (uint32_t)(c->r[0]));  /* 009bdd75 MOV dword ptr [0xae379c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bdd7a RET */
}
__attribute__((noinline)) void fn_009bdd80(X86 *RECOMP_CTX c) {
    {   /* 009bdd80 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bdd85u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9bdd80u; recomp_jump(c, 0x9bdd85u); return;
}
__attribute__((noinline)) void fn_009bdd85(X86 *RECOMP_CTX c) {
    wr32(0xae37d8u, (uint32_t)(c->r[0]));  /* 009bdd85 MOV dword ptr [0xae37d8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bdd8a RET */
}
__attribute__((noinline)) void fn_009bdd90(X86 *RECOMP_CTX c) {
    {   /* 009bdd90 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bdd95u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9bdd90u; recomp_jump(c, 0x9bdd95u); return;
}
__attribute__((noinline)) void fn_009bdd95(X86 *RECOMP_CTX c) {
    wr32(0xae3794u, (uint32_t)(c->r[0]));  /* 009bdd95 MOV dword ptr [0xae3794],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bdd9a RET */
}
__attribute__((noinline)) void fn_009bdda0(X86 *RECOMP_CTX c) {
    {   /* 009bdda0 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bdda5u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9bdda0u; recomp_jump(c, 0x9bdda5u); return;
}
__attribute__((noinline)) void fn_009bdda5(X86 *RECOMP_CTX c) {
    wr32(0xae37b0u, (uint32_t)(c->r[0]));  /* 009bdda5 MOV dword ptr [0xae37b0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bddaa RET */
}
__attribute__((noinline)) void fn_009bddb0(X86 *RECOMP_CTX c) {
    {   /* 009bddb0 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bddb5u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9bddb0u; recomp_jump(c, 0x9bddb5u); return;
}
__attribute__((noinline)) void fn_009bddb5(X86 *RECOMP_CTX c) {
    wr32(0xae37c0u, (uint32_t)(c->r[0]));  /* 009bddb5 MOV dword ptr [0xae37c0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bddba RET */
}
__attribute__((noinline)) void fn_009bddc0(X86 *RECOMP_CTX c) {
    {   /* 009bddc0 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bddc5u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9bddc0u; recomp_jump(c, 0x9bddc5u); return;
}
__attribute__((noinline)) void fn_009bddc5(X86 *RECOMP_CTX c) {
    wr32(0xae37bcu, (uint32_t)(c->r[0]));  /* 009bddc5 MOV dword ptr [0xae37bc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bddca RET */
}
__attribute__((noinline)) void fn_009bddd0(X86 *RECOMP_CTX c) {
    {   /* 009bddd0 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bddd5u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9bddd0u; recomp_jump(c, 0x9bddd5u); return;
}
__attribute__((noinline)) void fn_009bddd5(X86 *RECOMP_CTX c) {
    wr32(0xae37c4u, (uint32_t)(c->r[0]));  /* 009bddd5 MOV dword ptr [0xae37c4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bddda RET */
}
__attribute__((noinline)) void fn_009bdde0(X86 *RECOMP_CTX c) {
    {   /* 009bdde0 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bdde5u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9bdde0u; recomp_jump(c, 0x9bdde5u); return;
}
__attribute__((noinline)) void fn_009bdde5(X86 *RECOMP_CTX c) {
    wr32(0xae37b8u, (uint32_t)(c->r[0]));  /* 009bdde5 MOV dword ptr [0xae37b8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bddea RET */
}
__attribute__((noinline)) void fn_009bddf0(X86 *RECOMP_CTX c) {
    {   /* 009bddf0 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bddf5u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9bddf0u; recomp_jump(c, 0x9bddf5u); return;
}
__attribute__((noinline)) void fn_009bddf5(X86 *RECOMP_CTX c) {
    wr32(0xae37a4u, (uint32_t)(c->r[0]));  /* 009bddf5 MOV dword ptr [0xae37a4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bddfa RET */
}
__attribute__((noinline)) void fn_009bde00(X86 *RECOMP_CTX c) {
    {   /* 009bde00 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bde05u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9bde00u; recomp_jump(c, 0x9bde05u); return;
}
__attribute__((noinline)) void fn_009bde05(X86 *RECOMP_CTX c) {
    wr32(0xae37ccu, (uint32_t)(c->r[0]));  /* 009bde05 MOV dword ptr [0xae37cc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bde0a RET */
}
__attribute__((noinline)) void fn_009bde10(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae37d4u;  /* 009bde10 MOV ECX,0xae37d4 */
    c->eip = 0x9bde15u; recomp_jump(c, 0x6f0c20u); return;  /* 009bde15 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009bde20(X86 *RECOMP_CTX c) {
    {   /* 009bde20 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bde25u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9bde20u; recomp_jump(c, 0x9bde25u); return;
}
__attribute__((noinline)) void fn_009bde25(X86 *RECOMP_CTX c) {
    wr32(0xae3810u, (uint32_t)(c->r[0]));  /* 009bde25 MOV dword ptr [0xae3810],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bde2a RET */
}
__attribute__((noinline)) void fn_009bde30(X86 *RECOMP_CTX c) {
    {   /* 009bde30 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bde35u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9bde30u; recomp_jump(c, 0x9bde35u); return;
}
__attribute__((noinline)) void fn_009bde35(X86 *RECOMP_CTX c) {
    wr32(0xae37f4u, (uint32_t)(c->r[0]));  /* 009bde35 MOV dword ptr [0xae37f4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bde3a RET */
}
__attribute__((noinline)) void fn_009bde40(X86 *RECOMP_CTX c) {
    {   /* 009bde40 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bde45u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9bde40u; recomp_jump(c, 0x9bde45u); return;
}
__attribute__((noinline)) void fn_009bde45(X86 *RECOMP_CTX c) {
    wr32(0xae380cu, (uint32_t)(c->r[0]));  /* 009bde45 MOV dword ptr [0xae380c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bde4a RET */
}
__attribute__((noinline)) void fn_009bde50(X86 *RECOMP_CTX c) {
    {   /* 009bde50 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bde55u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9bde50u; recomp_jump(c, 0x9bde55u); return;
}
__attribute__((noinline)) void fn_009bde55(X86 *RECOMP_CTX c) {
    wr32(0xae3834u, (uint32_t)(c->r[0]));  /* 009bde55 MOV dword ptr [0xae3834],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bde5a RET */
}
__attribute__((noinline)) void fn_009bde60(X86 *RECOMP_CTX c) {
    {   /* 009bde60 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bde65u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9bde60u; recomp_jump(c, 0x9bde65u); return;
}
__attribute__((noinline)) void fn_009bde65(X86 *RECOMP_CTX c) {
    wr32(0xae3818u, (uint32_t)(c->r[0]));  /* 009bde65 MOV dword ptr [0xae3818],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bde6a RET */
}
__attribute__((noinline)) void fn_009bde70(X86 *RECOMP_CTX c) {
    {   /* 009bde70 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bde75u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9bde70u; recomp_jump(c, 0x9bde75u); return;
}
__attribute__((noinline)) void fn_009bde75(X86 *RECOMP_CTX c) {
    wr32(0xae37f0u, (uint32_t)(c->r[0]));  /* 009bde75 MOV dword ptr [0xae37f0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bde7a RET */
}
__attribute__((noinline)) void fn_009bde80(X86 *RECOMP_CTX c) {
    {   /* 009bde80 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bde85u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9bde80u; recomp_jump(c, 0x9bde85u); return;
}
__attribute__((noinline)) void fn_009bde85(X86 *RECOMP_CTX c) {
    wr32(0xae3840u, (uint32_t)(c->r[0]));  /* 009bde85 MOV dword ptr [0xae3840],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bde8a RET */
}
__attribute__((noinline)) void fn_009bde90(X86 *RECOMP_CTX c) {
    {   /* 009bde90 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bde95u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9bde90u; recomp_jump(c, 0x9bde95u); return;
}
__attribute__((noinline)) void fn_009bde95(X86 *RECOMP_CTX c) {
    wr32(0xae37fcu, (uint32_t)(c->r[0]));  /* 009bde95 MOV dword ptr [0xae37fc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bde9a RET */
}
__attribute__((noinline)) void fn_009bdea0(X86 *RECOMP_CTX c) {
    {   /* 009bdea0 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bdea5u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9bdea0u; recomp_jump(c, 0x9bdea5u); return;
}
__attribute__((noinline)) void fn_009bdea5(X86 *RECOMP_CTX c) {
    wr32(0xae3804u, (uint32_t)(c->r[0]));  /* 009bdea5 MOV dword ptr [0xae3804],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bdeaa RET */
}
__attribute__((noinline)) void fn_009bdeb0(X86 *RECOMP_CTX c) {
    {   /* 009bdeb0 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bdeb5u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9bdeb0u; recomp_jump(c, 0x9bdeb5u); return;
}
__attribute__((noinline)) void fn_009bdeb5(X86 *RECOMP_CTX c) {
    wr32(0xae3844u, (uint32_t)(c->r[0]));  /* 009bdeb5 MOV dword ptr [0xae3844],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bdeba RET */
}
__attribute__((noinline)) void fn_009bdec0(X86 *RECOMP_CTX c) {
    {   /* 009bdec0 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bdec5u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9bdec0u; recomp_jump(c, 0x9bdec5u); return;
}
__attribute__((noinline)) void fn_009bdec5(X86 *RECOMP_CTX c) {
    wr32(0xae382cu, (uint32_t)(c->r[0]));  /* 009bdec5 MOV dword ptr [0xae382c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bdeca RET */
}
__attribute__((noinline)) void fn_009bded0(X86 *RECOMP_CTX c) {
    {   /* 009bded0 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bded5u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9bded0u; recomp_jump(c, 0x9bded5u); return;
}
__attribute__((noinline)) void fn_009bded5(X86 *RECOMP_CTX c) {
    wr32(0xae3800u, (uint32_t)(c->r[0]));  /* 009bded5 MOV dword ptr [0xae3800],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bdeda RET */
}
__attribute__((noinline)) void fn_009bdee0(X86 *RECOMP_CTX c) {
    {   /* 009bdee0 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bdee5u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9bdee0u; recomp_jump(c, 0x9bdee5u); return;
}
__attribute__((noinline)) void fn_009bdee5(X86 *RECOMP_CTX c) {
    wr32(0xae383cu, (uint32_t)(c->r[0]));  /* 009bdee5 MOV dword ptr [0xae383c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bdeea RET */
}
__attribute__((noinline)) void fn_009bdef0(X86 *RECOMP_CTX c) {
    {   /* 009bdef0 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bdef5u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9bdef0u; recomp_jump(c, 0x9bdef5u); return;
}
__attribute__((noinline)) void fn_009bdef5(X86 *RECOMP_CTX c) {
    wr32(0xae37f8u, (uint32_t)(c->r[0]));  /* 009bdef5 MOV dword ptr [0xae37f8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bdefa RET */
}
__attribute__((noinline)) void fn_009bdf00(X86 *RECOMP_CTX c) {
    {   /* 009bdf00 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bdf05u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9bdf00u; recomp_jump(c, 0x9bdf05u); return;
}
__attribute__((noinline)) void fn_009bdf05(X86 *RECOMP_CTX c) {
    wr32(0xae3814u, (uint32_t)(c->r[0]));  /* 009bdf05 MOV dword ptr [0xae3814],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bdf0a RET */
}
__attribute__((noinline)) void fn_009bdf10(X86 *RECOMP_CTX c) {
    {   /* 009bdf10 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bdf15u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9bdf10u; recomp_jump(c, 0x9bdf15u); return;
}
__attribute__((noinline)) void fn_009bdf15(X86 *RECOMP_CTX c) {
    wr32(0xae3824u, (uint32_t)(c->r[0]));  /* 009bdf15 MOV dword ptr [0xae3824],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bdf1a RET */
}
__attribute__((noinline)) void fn_009bdf20(X86 *RECOMP_CTX c) {
    {   /* 009bdf20 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bdf25u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9bdf20u; recomp_jump(c, 0x9bdf25u); return;
}
__attribute__((noinline)) void fn_009bdf25(X86 *RECOMP_CTX c) {
    wr32(0xae3820u, (uint32_t)(c->r[0]));  /* 009bdf25 MOV dword ptr [0xae3820],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bdf2a RET */
}
__attribute__((noinline)) void fn_009bdf30(X86 *RECOMP_CTX c) {
    {   /* 009bdf30 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bdf35u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9bdf30u; recomp_jump(c, 0x9bdf35u); return;
}
__attribute__((noinline)) void fn_009bdf35(X86 *RECOMP_CTX c) {
    wr32(0xae3828u, (uint32_t)(c->r[0]));  /* 009bdf35 MOV dword ptr [0xae3828],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bdf3a RET */
}
__attribute__((noinline)) void fn_009bdf40(X86 *RECOMP_CTX c) {
    {   /* 009bdf40 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bdf45u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9bdf40u; recomp_jump(c, 0x9bdf45u); return;
}
__attribute__((noinline)) void fn_009bdf45(X86 *RECOMP_CTX c) {
    wr32(0xae381cu, (uint32_t)(c->r[0]));  /* 009bdf45 MOV dword ptr [0xae381c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bdf4a RET */
}
__attribute__((noinline)) void fn_009bdf50(X86 *RECOMP_CTX c) {
    {   /* 009bdf50 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bdf55u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9bdf50u; recomp_jump(c, 0x9bdf55u); return;
}
__attribute__((noinline)) void fn_009bdf55(X86 *RECOMP_CTX c) {
    wr32(0xae3808u, (uint32_t)(c->r[0]));  /* 009bdf55 MOV dword ptr [0xae3808],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bdf5a RET */
}
__attribute__((noinline)) void fn_009bdf60(X86 *RECOMP_CTX c) {
    {   /* 009bdf60 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bdf65u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9bdf60u; recomp_jump(c, 0x9bdf65u); return;
}
__attribute__((noinline)) void fn_009bdf65(X86 *RECOMP_CTX c) {
    wr32(0xae3830u, (uint32_t)(c->r[0]));  /* 009bdf65 MOV dword ptr [0xae3830],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bdf6a RET */
}
__attribute__((noinline)) void fn_009bdf70(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae3838u;  /* 009bdf70 MOV ECX,0xae3838 */
    c->eip = 0x9bdf75u; recomp_jump(c, 0x6f0c20u); return;  /* 009bdf75 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009bdf80(X86 *RECOMP_CTX c) {
    {   /* 009bdf80 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bdf85u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9bdf80u; recomp_jump(c, 0x9bdf85u); return;
}
__attribute__((noinline)) void fn_009bdf85(X86 *RECOMP_CTX c) {
    wr32(0xae386cu, (uint32_t)(c->r[0]));  /* 009bdf85 MOV dword ptr [0xae386c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bdf8a RET */
}
__attribute__((noinline)) void fn_009bdf90(X86 *RECOMP_CTX c) {
    {   /* 009bdf90 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bdf95u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9bdf90u; recomp_jump(c, 0x9bdf95u); return;
}
__attribute__((noinline)) void fn_009bdf95(X86 *RECOMP_CTX c) {
    wr32(0xae3850u, (uint32_t)(c->r[0]));  /* 009bdf95 MOV dword ptr [0xae3850],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bdf9a RET */
}
__attribute__((noinline)) void fn_009bdfa0(X86 *RECOMP_CTX c) {
    {   /* 009bdfa0 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bdfa5u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9bdfa0u; recomp_jump(c, 0x9bdfa5u); return;
}
__attribute__((noinline)) void fn_009bdfa5(X86 *RECOMP_CTX c) {
    wr32(0xae3868u, (uint32_t)(c->r[0]));  /* 009bdfa5 MOV dword ptr [0xae3868],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bdfaa RET */
}
__attribute__((noinline)) void fn_009bdfb0(X86 *RECOMP_CTX c) {
    {   /* 009bdfb0 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bdfb5u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9bdfb0u; recomp_jump(c, 0x9bdfb5u); return;
}
__attribute__((noinline)) void fn_009bdfb5(X86 *RECOMP_CTX c) {
    wr32(0xae3890u, (uint32_t)(c->r[0]));  /* 009bdfb5 MOV dword ptr [0xae3890],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bdfba RET */
}
__attribute__((noinline)) void fn_009bdfc0(X86 *RECOMP_CTX c) {
    {   /* 009bdfc0 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bdfc5u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9bdfc0u; recomp_jump(c, 0x9bdfc5u); return;
}
__attribute__((noinline)) void fn_009bdfc5(X86 *RECOMP_CTX c) {
    wr32(0xae3874u, (uint32_t)(c->r[0]));  /* 009bdfc5 MOV dword ptr [0xae3874],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bdfca RET */
}
__attribute__((noinline)) void fn_009bdfd0(X86 *RECOMP_CTX c) {
    {   /* 009bdfd0 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bdfd5u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9bdfd0u; recomp_jump(c, 0x9bdfd5u); return;
}
__attribute__((noinline)) void fn_009bdfd5(X86 *RECOMP_CTX c) {
    wr32(0xae384cu, (uint32_t)(c->r[0]));  /* 009bdfd5 MOV dword ptr [0xae384c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bdfda RET */
}
__attribute__((noinline)) void fn_009bdfe0(X86 *RECOMP_CTX c) {
    {   /* 009bdfe0 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bdfe5u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9bdfe0u; recomp_jump(c, 0x9bdfe5u); return;
}
__attribute__((noinline)) void fn_009bdfe5(X86 *RECOMP_CTX c) {
    wr32(0xae389cu, (uint32_t)(c->r[0]));  /* 009bdfe5 MOV dword ptr [0xae389c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bdfea RET */
}
__attribute__((noinline)) void fn_009bdff0(X86 *RECOMP_CTX c) {
    {   /* 009bdff0 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bdff5u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9bdff0u; recomp_jump(c, 0x9bdff5u); return;
}
__attribute__((noinline)) void fn_009bdff5(X86 *RECOMP_CTX c) {
    wr32(0xae3858u, (uint32_t)(c->r[0]));  /* 009bdff5 MOV dword ptr [0xae3858],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bdffa RET */
}
__attribute__((noinline)) void fn_009be000(X86 *RECOMP_CTX c) {
    {   /* 009be000 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9be005u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9be000u; recomp_jump(c, 0x9be005u); return;
}
__attribute__((noinline)) void fn_009be005(X86 *RECOMP_CTX c) {
    wr32(0xae3860u, (uint32_t)(c->r[0]));  /* 009be005 MOV dword ptr [0xae3860],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009be00a RET */
}
__attribute__((noinline)) void fn_009be010(X86 *RECOMP_CTX c) {
    {   /* 009be010 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9be015u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9be010u; recomp_jump(c, 0x9be015u); return;
}
__attribute__((noinline)) void fn_009be015(X86 *RECOMP_CTX c) {
    wr32(0xae38a0u, (uint32_t)(c->r[0]));  /* 009be015 MOV dword ptr [0xae38a0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009be01a RET */
}
__attribute__((noinline)) void fn_009be020(X86 *RECOMP_CTX c) {
    {   /* 009be020 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9be025u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9be020u; recomp_jump(c, 0x9be025u); return;
}
__attribute__((noinline)) void fn_009be025(X86 *RECOMP_CTX c) {
    wr32(0xae3888u, (uint32_t)(c->r[0]));  /* 009be025 MOV dword ptr [0xae3888],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009be02a RET */
}
__attribute__((noinline)) void fn_009be030(X86 *RECOMP_CTX c) {
    {   /* 009be030 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9be035u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9be030u; recomp_jump(c, 0x9be035u); return;
}
__attribute__((noinline)) void fn_009be035(X86 *RECOMP_CTX c) {
    wr32(0xae385cu, (uint32_t)(c->r[0]));  /* 009be035 MOV dword ptr [0xae385c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009be03a RET */
}
__attribute__((noinline)) void fn_009be040(X86 *RECOMP_CTX c) {
    {   /* 009be040 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9be045u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9be040u; recomp_jump(c, 0x9be045u); return;
}
__attribute__((noinline)) void fn_009be045(X86 *RECOMP_CTX c) {
    wr32(0xae3898u, (uint32_t)(c->r[0]));  /* 009be045 MOV dword ptr [0xae3898],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009be04a RET */
}
__attribute__((noinline)) void fn_009be050(X86 *RECOMP_CTX c) {
    {   /* 009be050 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9be055u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9be050u; recomp_jump(c, 0x9be055u); return;
}
__attribute__((noinline)) void fn_009be055(X86 *RECOMP_CTX c) {
    wr32(0xae3854u, (uint32_t)(c->r[0]));  /* 009be055 MOV dword ptr [0xae3854],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009be05a RET */
}
__attribute__((noinline)) void fn_009be060(X86 *RECOMP_CTX c) {
    {   /* 009be060 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9be065u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9be060u; recomp_jump(c, 0x9be065u); return;
}
__attribute__((noinline)) void fn_009be065(X86 *RECOMP_CTX c) {
    wr32(0xae3870u, (uint32_t)(c->r[0]));  /* 009be065 MOV dword ptr [0xae3870],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009be06a RET */
}
__attribute__((noinline)) void fn_009be070(X86 *RECOMP_CTX c) {
    {   /* 009be070 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9be075u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9be070u; recomp_jump(c, 0x9be075u); return;
}
__attribute__((noinline)) void fn_009be075(X86 *RECOMP_CTX c) {
    wr32(0xae3880u, (uint32_t)(c->r[0]));  /* 009be075 MOV dword ptr [0xae3880],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009be07a RET */
}
__attribute__((noinline)) void fn_009be080(X86 *RECOMP_CTX c) {
    {   /* 009be080 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9be085u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9be080u; recomp_jump(c, 0x9be085u); return;
}
__attribute__((noinline)) void fn_009be085(X86 *RECOMP_CTX c) {
    wr32(0xae387cu, (uint32_t)(c->r[0]));  /* 009be085 MOV dword ptr [0xae387c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009be08a RET */
}
__attribute__((noinline)) void fn_009be090(X86 *RECOMP_CTX c) {
    {   /* 009be090 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9be095u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9be090u; recomp_jump(c, 0x9be095u); return;
}
__attribute__((noinline)) void fn_009be095(X86 *RECOMP_CTX c) {
    wr32(0xae3884u, (uint32_t)(c->r[0]));  /* 009be095 MOV dword ptr [0xae3884],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009be09a RET */
}
__attribute__((noinline)) void fn_009be0a0(X86 *RECOMP_CTX c) {
    {   /* 009be0a0 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9be0a5u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9be0a0u; recomp_jump(c, 0x9be0a5u); return;
}
__attribute__((noinline)) void fn_009be0a5(X86 *RECOMP_CTX c) {
    wr32(0xae3878u, (uint32_t)(c->r[0]));  /* 009be0a5 MOV dword ptr [0xae3878],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009be0aa RET */
}
__attribute__((noinline)) void fn_009be0b0(X86 *RECOMP_CTX c) {
    {   /* 009be0b0 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9be0b5u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9be0b0u; recomp_jump(c, 0x9be0b5u); return;
}
__attribute__((noinline)) void fn_009be0b5(X86 *RECOMP_CTX c) {
    wr32(0xae3864u, (uint32_t)(c->r[0]));  /* 009be0b5 MOV dword ptr [0xae3864],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009be0ba RET */
}
__attribute__((noinline)) void fn_009be0c0(X86 *RECOMP_CTX c) {
    {   /* 009be0c0 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9be0c5u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9be0c0u; recomp_jump(c, 0x9be0c5u); return;
}
__attribute__((noinline)) void fn_009be0c5(X86 *RECOMP_CTX c) {
    wr32(0xae388cu, (uint32_t)(c->r[0]));  /* 009be0c5 MOV dword ptr [0xae388c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009be0ca RET */
}
__attribute__((noinline)) void fn_009be0d0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae3894u;  /* 009be0d0 MOV ECX,0xae3894 */
    c->eip = 0x9be0d5u; recomp_jump(c, 0x6f0c20u); return;  /* 009be0d5 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009be0e0(X86 *RECOMP_CTX c) {
    {   /* 009be0e0 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9be0e5u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9be0e0u; recomp_jump(c, 0x9be0e5u); return;
}
__attribute__((noinline)) void fn_009be0e5(X86 *RECOMP_CTX c) {
    wr32(0xae38c8u, (uint32_t)(c->r[0]));  /* 009be0e5 MOV dword ptr [0xae38c8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009be0ea RET */
}
__attribute__((noinline)) void fn_009be0f0(X86 *RECOMP_CTX c) {
    {   /* 009be0f0 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9be0f5u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9be0f0u; recomp_jump(c, 0x9be0f5u); return;
}
__attribute__((noinline)) void fn_009be0f5(X86 *RECOMP_CTX c) {
    wr32(0xae38acu, (uint32_t)(c->r[0]));  /* 009be0f5 MOV dword ptr [0xae38ac],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009be0fa RET */
}
__attribute__((noinline)) void fn_009be100(X86 *RECOMP_CTX c) {
    {   /* 009be100 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9be105u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9be100u; recomp_jump(c, 0x9be105u); return;
}
__attribute__((noinline)) void fn_009be105(X86 *RECOMP_CTX c) {
    wr32(0xae38c4u, (uint32_t)(c->r[0]));  /* 009be105 MOV dword ptr [0xae38c4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009be10a RET */
}
__attribute__((noinline)) void fn_009be110(X86 *RECOMP_CTX c) {
    {   /* 009be110 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9be115u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9be110u; recomp_jump(c, 0x9be115u); return;
}
__attribute__((noinline)) void fn_009be115(X86 *RECOMP_CTX c) {
    wr32(0xae38ecu, (uint32_t)(c->r[0]));  /* 009be115 MOV dword ptr [0xae38ec],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009be11a RET */
}
__attribute__((noinline)) void fn_009be120(X86 *RECOMP_CTX c) {
    {   /* 009be120 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9be125u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9be120u; recomp_jump(c, 0x9be125u); return;
}
__attribute__((noinline)) void fn_009be125(X86 *RECOMP_CTX c) {
    wr32(0xae38d0u, (uint32_t)(c->r[0]));  /* 009be125 MOV dword ptr [0xae38d0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009be12a RET */
}
__attribute__((noinline)) void fn_009be130(X86 *RECOMP_CTX c) {
    {   /* 009be130 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9be135u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9be130u; recomp_jump(c, 0x9be135u); return;
}
__attribute__((noinline)) void fn_009be135(X86 *RECOMP_CTX c) {
    wr32(0xae38a8u, (uint32_t)(c->r[0]));  /* 009be135 MOV dword ptr [0xae38a8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009be13a RET */
}
__attribute__((noinline)) void fn_009be140(X86 *RECOMP_CTX c) {
    {   /* 009be140 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9be145u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9be140u; recomp_jump(c, 0x9be145u); return;
}
__attribute__((noinline)) void fn_009be145(X86 *RECOMP_CTX c) {
    wr32(0xae38f8u, (uint32_t)(c->r[0]));  /* 009be145 MOV dword ptr [0xae38f8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009be14a RET */
}
__attribute__((noinline)) void fn_009be150(X86 *RECOMP_CTX c) {
    {   /* 009be150 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9be155u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9be150u; recomp_jump(c, 0x9be155u); return;
}
__attribute__((noinline)) void fn_009be155(X86 *RECOMP_CTX c) {
    wr32(0xae38b4u, (uint32_t)(c->r[0]));  /* 009be155 MOV dword ptr [0xae38b4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009be15a RET */
}
__attribute__((noinline)) void fn_009be160(X86 *RECOMP_CTX c) {
    {   /* 009be160 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9be165u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9be160u; recomp_jump(c, 0x9be165u); return;
}
__attribute__((noinline)) void fn_009be165(X86 *RECOMP_CTX c) {
    wr32(0xae38bcu, (uint32_t)(c->r[0]));  /* 009be165 MOV dword ptr [0xae38bc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009be16a RET */
}
__attribute__((noinline)) void fn_009be170(X86 *RECOMP_CTX c) {
    {   /* 009be170 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9be175u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9be170u; recomp_jump(c, 0x9be175u); return;
}
__attribute__((noinline)) void fn_009be175(X86 *RECOMP_CTX c) {
    wr32(0xae38fcu, (uint32_t)(c->r[0]));  /* 009be175 MOV dword ptr [0xae38fc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009be17a RET */
}
__attribute__((noinline)) void fn_009be180(X86 *RECOMP_CTX c) {
    {   /* 009be180 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9be185u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9be180u; recomp_jump(c, 0x9be185u); return;
}
__attribute__((noinline)) void fn_009be185(X86 *RECOMP_CTX c) {
    wr32(0xae38e4u, (uint32_t)(c->r[0]));  /* 009be185 MOV dword ptr [0xae38e4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009be18a RET */
}
__attribute__((noinline)) void fn_009be190(X86 *RECOMP_CTX c) {
    {   /* 009be190 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9be195u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9be190u; recomp_jump(c, 0x9be195u); return;
}
__attribute__((noinline)) void fn_009be195(X86 *RECOMP_CTX c) {
    wr32(0xae38b8u, (uint32_t)(c->r[0]));  /* 009be195 MOV dword ptr [0xae38b8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009be19a RET */
}
__attribute__((noinline)) void fn_009be1a0(X86 *RECOMP_CTX c) {
    {   /* 009be1a0 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9be1a5u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9be1a0u; recomp_jump(c, 0x9be1a5u); return;
}
__attribute__((noinline)) void fn_009be1a5(X86 *RECOMP_CTX c) {
    wr32(0xae38f4u, (uint32_t)(c->r[0]));  /* 009be1a5 MOV dword ptr [0xae38f4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009be1aa RET */
}
__attribute__((noinline)) void fn_009be1b0(X86 *RECOMP_CTX c) {
    {   /* 009be1b0 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9be1b5u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9be1b0u; recomp_jump(c, 0x9be1b5u); return;
}
__attribute__((noinline)) void fn_009be1b5(X86 *RECOMP_CTX c) {
    wr32(0xae38b0u, (uint32_t)(c->r[0]));  /* 009be1b5 MOV dword ptr [0xae38b0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009be1ba RET */
}
__attribute__((noinline)) void fn_009be1c0(X86 *RECOMP_CTX c) {
    {   /* 009be1c0 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9be1c5u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9be1c0u; recomp_jump(c, 0x9be1c5u); return;
}
__attribute__((noinline)) void fn_009be1c5(X86 *RECOMP_CTX c) {
    wr32(0xae38ccu, (uint32_t)(c->r[0]));  /* 009be1c5 MOV dword ptr [0xae38cc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009be1ca RET */
}
__attribute__((noinline)) void fn_009be1d0(X86 *RECOMP_CTX c) {
    {   /* 009be1d0 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9be1d5u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9be1d0u; recomp_jump(c, 0x9be1d5u); return;
}
__attribute__((noinline)) void fn_009be1d5(X86 *RECOMP_CTX c) {
    wr32(0xae38dcu, (uint32_t)(c->r[0]));  /* 009be1d5 MOV dword ptr [0xae38dc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009be1da RET */
}
__attribute__((noinline)) void fn_009be1e0(X86 *RECOMP_CTX c) {
    {   /* 009be1e0 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9be1e5u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9be1e0u; recomp_jump(c, 0x9be1e5u); return;
}
__attribute__((noinline)) void fn_009be1e5(X86 *RECOMP_CTX c) {
    wr32(0xae38d8u, (uint32_t)(c->r[0]));  /* 009be1e5 MOV dword ptr [0xae38d8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009be1ea RET */
}
__attribute__((noinline)) void fn_009be1f0(X86 *RECOMP_CTX c) {
    {   /* 009be1f0 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9be1f5u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9be1f0u; recomp_jump(c, 0x9be1f5u); return;
}
__attribute__((noinline)) void fn_009be1f5(X86 *RECOMP_CTX c) {
    wr32(0xae38e0u, (uint32_t)(c->r[0]));  /* 009be1f5 MOV dword ptr [0xae38e0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009be1fa RET */
}
__attribute__((noinline)) void fn_009be200(X86 *RECOMP_CTX c) {
    {   /* 009be200 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9be205u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9be200u; recomp_jump(c, 0x9be205u); return;
}
__attribute__((noinline)) void fn_009be205(X86 *RECOMP_CTX c) {
    wr32(0xae38d4u, (uint32_t)(c->r[0]));  /* 009be205 MOV dword ptr [0xae38d4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009be20a RET */
}
__attribute__((noinline)) void fn_009be210(X86 *RECOMP_CTX c) {
    {   /* 009be210 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9be215u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9be210u; recomp_jump(c, 0x9be215u); return;
}
__attribute__((noinline)) void fn_009be215(X86 *RECOMP_CTX c) {
    wr32(0xae38c0u, (uint32_t)(c->r[0]));  /* 009be215 MOV dword ptr [0xae38c0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009be21a RET */
}
__attribute__((noinline)) void fn_009be220(X86 *RECOMP_CTX c) {
    {   /* 009be220 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9be225u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9be220u; recomp_jump(c, 0x9be225u); return;
}
__attribute__((noinline)) void fn_009be225(X86 *RECOMP_CTX c) {
    wr32(0xae38e8u, (uint32_t)(c->r[0]));  /* 009be225 MOV dword ptr [0xae38e8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009be22a RET */
}
__attribute__((noinline)) void fn_009be230(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae38f0u;  /* 009be230 MOV ECX,0xae38f0 */
    c->eip = 0x9be235u; recomp_jump(c, 0x6f0c20u); return;  /* 009be235 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009be240(X86 *RECOMP_CTX c) {
    {   /* 009be240 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9be245u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9be240u; recomp_jump(c, 0x9be245u); return;
}
__attribute__((noinline)) void fn_009be245(X86 *RECOMP_CTX c) {
    wr32(0xae3920u, (uint32_t)(c->r[0]));  /* 009be245 MOV dword ptr [0xae3920],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009be24a RET */
}
__attribute__((noinline)) void fn_009be250(X86 *RECOMP_CTX c) {
    {   /* 009be250 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9be255u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9be250u; recomp_jump(c, 0x9be255u); return;
}
__attribute__((noinline)) void fn_009be255(X86 *RECOMP_CTX c) {
    wr32(0xae3904u, (uint32_t)(c->r[0]));  /* 009be255 MOV dword ptr [0xae3904],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009be25a RET */
}
__attribute__((noinline)) void fn_009be260(X86 *RECOMP_CTX c) {
    {   /* 009be260 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9be265u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9be260u; recomp_jump(c, 0x9be265u); return;
}
__attribute__((noinline)) void fn_009be265(X86 *RECOMP_CTX c) {
    wr32(0xae391cu, (uint32_t)(c->r[0]));  /* 009be265 MOV dword ptr [0xae391c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009be26a RET */
}
__attribute__((noinline)) void fn_009be270(X86 *RECOMP_CTX c) {
    {   /* 009be270 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9be275u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9be270u; recomp_jump(c, 0x9be275u); return;
}
__attribute__((noinline)) void fn_009be275(X86 *RECOMP_CTX c) {
    wr32(0xae3944u, (uint32_t)(c->r[0]));  /* 009be275 MOV dword ptr [0xae3944],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009be27a RET */
}
__attribute__((noinline)) void fn_009be280(X86 *RECOMP_CTX c) {
    {   /* 009be280 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9be285u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9be280u; recomp_jump(c, 0x9be285u); return;
}
__attribute__((noinline)) void fn_009be285(X86 *RECOMP_CTX c) {
    wr32(0xae3928u, (uint32_t)(c->r[0]));  /* 009be285 MOV dword ptr [0xae3928],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009be28a RET */
}
__attribute__((noinline)) void fn_009be290(X86 *RECOMP_CTX c) {
    {   /* 009be290 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9be295u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9be290u; recomp_jump(c, 0x9be295u); return;
}
__attribute__((noinline)) void fn_009be295(X86 *RECOMP_CTX c) {
    wr32(0xae3900u, (uint32_t)(c->r[0]));  /* 009be295 MOV dword ptr [0xae3900],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009be29a RET */
}
__attribute__((noinline)) void fn_009be2a0(X86 *RECOMP_CTX c) {
    {   /* 009be2a0 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9be2a5u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9be2a0u; recomp_jump(c, 0x9be2a5u); return;
}
__attribute__((noinline)) void fn_009be2a5(X86 *RECOMP_CTX c) {
    wr32(0xae3950u, (uint32_t)(c->r[0]));  /* 009be2a5 MOV dword ptr [0xae3950],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009be2aa RET */
}
__attribute__((noinline)) void fn_009be2b0(X86 *RECOMP_CTX c) {
    {   /* 009be2b0 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9be2b5u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9be2b0u; recomp_jump(c, 0x9be2b5u); return;
}
__attribute__((noinline)) void fn_009be2b5(X86 *RECOMP_CTX c) {
    wr32(0xae390cu, (uint32_t)(c->r[0]));  /* 009be2b5 MOV dword ptr [0xae390c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009be2ba RET */
}
__attribute__((noinline)) void fn_009be2c0(X86 *RECOMP_CTX c) {
    {   /* 009be2c0 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9be2c5u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9be2c0u; recomp_jump(c, 0x9be2c5u); return;
}
__attribute__((noinline)) void fn_009be2c5(X86 *RECOMP_CTX c) {
    wr32(0xae3914u, (uint32_t)(c->r[0]));  /* 009be2c5 MOV dword ptr [0xae3914],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009be2ca RET */
}
__attribute__((noinline)) void fn_009be2d0(X86 *RECOMP_CTX c) {
    {   /* 009be2d0 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9be2d5u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9be2d0u; recomp_jump(c, 0x9be2d5u); return;
}
__attribute__((noinline)) void fn_009be2d5(X86 *RECOMP_CTX c) {
    wr32(0xae3954u, (uint32_t)(c->r[0]));  /* 009be2d5 MOV dword ptr [0xae3954],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009be2da RET */
}
__attribute__((noinline)) void fn_009be2e0(X86 *RECOMP_CTX c) {
    {   /* 009be2e0 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9be2e5u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9be2e0u; recomp_jump(c, 0x9be2e5u); return;
}
__attribute__((noinline)) void fn_009be2e5(X86 *RECOMP_CTX c) {
    wr32(0xae393cu, (uint32_t)(c->r[0]));  /* 009be2e5 MOV dword ptr [0xae393c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009be2ea RET */
}
__attribute__((noinline)) void fn_009be2f0(X86 *RECOMP_CTX c) {
    {   /* 009be2f0 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9be2f5u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9be2f0u; recomp_jump(c, 0x9be2f5u); return;
}
__attribute__((noinline)) void fn_009be2f5(X86 *RECOMP_CTX c) {
    wr32(0xae3910u, (uint32_t)(c->r[0]));  /* 009be2f5 MOV dword ptr [0xae3910],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009be2fa RET */
}
__attribute__((noinline)) void fn_009be300(X86 *RECOMP_CTX c) {
    {   /* 009be300 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9be305u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9be300u; recomp_jump(c, 0x9be305u); return;
}
__attribute__((noinline)) void fn_009be305(X86 *RECOMP_CTX c) {
    wr32(0xae394cu, (uint32_t)(c->r[0]));  /* 009be305 MOV dword ptr [0xae394c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009be30a RET */
}
__attribute__((noinline)) void fn_009be310(X86 *RECOMP_CTX c) {
    {   /* 009be310 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9be315u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9be310u; recomp_jump(c, 0x9be315u); return;
}
__attribute__((noinline)) void fn_009be315(X86 *RECOMP_CTX c) {
    wr32(0xae3908u, (uint32_t)(c->r[0]));  /* 009be315 MOV dword ptr [0xae3908],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009be31a RET */
}
__attribute__((noinline)) void fn_009be320(X86 *RECOMP_CTX c) {
    {   /* 009be320 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9be325u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9be320u; recomp_jump(c, 0x9be325u); return;
}
__attribute__((noinline)) void fn_009be325(X86 *RECOMP_CTX c) {
    wr32(0xae3924u, (uint32_t)(c->r[0]));  /* 009be325 MOV dword ptr [0xae3924],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009be32a RET */
}
__attribute__((noinline)) void fn_009be330(X86 *RECOMP_CTX c) {
    {   /* 009be330 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9be335u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9be330u; recomp_jump(c, 0x9be335u); return;
}
__attribute__((noinline)) void fn_009be335(X86 *RECOMP_CTX c) {
    wr32(0xae3934u, (uint32_t)(c->r[0]));  /* 009be335 MOV dword ptr [0xae3934],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009be33a RET */
}
__attribute__((noinline)) void fn_009be340(X86 *RECOMP_CTX c) {
    {   /* 009be340 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9be345u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9be340u; recomp_jump(c, 0x9be345u); return;
}
__attribute__((noinline)) void fn_009be345(X86 *RECOMP_CTX c) {
    wr32(0xae3930u, (uint32_t)(c->r[0]));  /* 009be345 MOV dword ptr [0xae3930],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009be34a RET */
}
__attribute__((noinline)) void fn_009be350(X86 *RECOMP_CTX c) {
    {   /* 009be350 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9be355u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9be350u; recomp_jump(c, 0x9be355u); return;
}
__attribute__((noinline)) void fn_009be355(X86 *RECOMP_CTX c) {
    wr32(0xae3938u, (uint32_t)(c->r[0]));  /* 009be355 MOV dword ptr [0xae3938],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009be35a RET */
}
__attribute__((noinline)) void fn_009be360(X86 *RECOMP_CTX c) {
    {   /* 009be360 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9be365u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9be360u; recomp_jump(c, 0x9be365u); return;
}
__attribute__((noinline)) void fn_009be365(X86 *RECOMP_CTX c) {
    wr32(0xae392cu, (uint32_t)(c->r[0]));  /* 009be365 MOV dword ptr [0xae392c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009be36a RET */
}
__attribute__((noinline)) void fn_009be370(X86 *RECOMP_CTX c) {
    {   /* 009be370 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9be375u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9be370u; recomp_jump(c, 0x9be375u); return;
}
__attribute__((noinline)) void fn_009be375(X86 *RECOMP_CTX c) {
    wr32(0xae3918u, (uint32_t)(c->r[0]));  /* 009be375 MOV dword ptr [0xae3918],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009be37a RET */
}
__attribute__((noinline)) void fn_009be380(X86 *RECOMP_CTX c) {
    {   /* 009be380 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9be385u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9be380u; recomp_jump(c, 0x9be385u); return;
}
__attribute__((noinline)) void fn_009be385(X86 *RECOMP_CTX c) {
    wr32(0xae3940u, (uint32_t)(c->r[0]));  /* 009be385 MOV dword ptr [0xae3940],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009be38a RET */
}
__attribute__((noinline)) void fn_009be390(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae3948u;  /* 009be390 MOV ECX,0xae3948 */
    c->eip = 0x9be395u; recomp_jump(c, 0x6f0c20u); return;  /* 009be395 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009be3a0(X86 *RECOMP_CTX c) {
    {   /* 009be3a0 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9be3a5u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9be3a0u; recomp_jump(c, 0x9be3a5u); return;
}
__attribute__((noinline)) void fn_009be3a5(X86 *RECOMP_CTX c) {
    wr32(0xae3980u, (uint32_t)(c->r[0]));  /* 009be3a5 MOV dword ptr [0xae3980],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009be3aa RET */
}
__attribute__((noinline)) void fn_009be3b0(X86 *RECOMP_CTX c) {
    {   /* 009be3b0 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9be3b5u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9be3b0u; recomp_jump(c, 0x9be3b5u); return;
}
__attribute__((noinline)) void fn_009be3b5(X86 *RECOMP_CTX c) {
    wr32(0xae3964u, (uint32_t)(c->r[0]));  /* 009be3b5 MOV dword ptr [0xae3964],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009be3ba RET */
}
__attribute__((noinline)) void fn_009be3c0(X86 *RECOMP_CTX c) {
    {   /* 009be3c0 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9be3c5u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9be3c0u; recomp_jump(c, 0x9be3c5u); return;
}
__attribute__((noinline)) void fn_009be3c5(X86 *RECOMP_CTX c) {
    wr32(0xae397cu, (uint32_t)(c->r[0]));  /* 009be3c5 MOV dword ptr [0xae397c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009be3ca RET */
}
__attribute__((noinline)) void fn_009be3d0(X86 *RECOMP_CTX c) {
    {   /* 009be3d0 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9be3d5u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9be3d0u; recomp_jump(c, 0x9be3d5u); return;
}
__attribute__((noinline)) void fn_009be3d5(X86 *RECOMP_CTX c) {
    wr32(0xae39a4u, (uint32_t)(c->r[0]));  /* 009be3d5 MOV dword ptr [0xae39a4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009be3da RET */
}
__attribute__((noinline)) void fn_009be3e0(X86 *RECOMP_CTX c) {
    {   /* 009be3e0 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9be3e5u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9be3e0u; recomp_jump(c, 0x9be3e5u); return;
}
__attribute__((noinline)) void fn_009be3e5(X86 *RECOMP_CTX c) {
    wr32(0xae3988u, (uint32_t)(c->r[0]));  /* 009be3e5 MOV dword ptr [0xae3988],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009be3ea RET */
}
__attribute__((noinline)) void fn_009be3f0(X86 *RECOMP_CTX c) {
    {   /* 009be3f0 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9be3f5u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9be3f0u; recomp_jump(c, 0x9be3f5u); return;
}
__attribute__((noinline)) void fn_009be3f5(X86 *RECOMP_CTX c) {
    wr32(0xae3960u, (uint32_t)(c->r[0]));  /* 009be3f5 MOV dword ptr [0xae3960],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009be3fa RET */
}
__attribute__((noinline)) void fn_009be400(X86 *RECOMP_CTX c) {
    {   /* 009be400 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9be405u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9be400u; recomp_jump(c, 0x9be405u); return;
}
__attribute__((noinline)) void fn_009be405(X86 *RECOMP_CTX c) {
    wr32(0xae39b0u, (uint32_t)(c->r[0]));  /* 009be405 MOV dword ptr [0xae39b0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009be40a RET */
}
__attribute__((noinline)) void fn_009be410(X86 *RECOMP_CTX c) {
    {   /* 009be410 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9be415u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9be410u; recomp_jump(c, 0x9be415u); return;
}
__attribute__((noinline)) void fn_009be415(X86 *RECOMP_CTX c) {
    wr32(0xae396cu, (uint32_t)(c->r[0]));  /* 009be415 MOV dword ptr [0xae396c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009be41a RET */
}
__attribute__((noinline)) void fn_009be420(X86 *RECOMP_CTX c) {
    {   /* 009be420 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9be425u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9be420u; recomp_jump(c, 0x9be425u); return;
}
__attribute__((noinline)) void fn_009be425(X86 *RECOMP_CTX c) {
    wr32(0xae3974u, (uint32_t)(c->r[0]));  /* 009be425 MOV dword ptr [0xae3974],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009be42a RET */
}
__attribute__((noinline)) void fn_009be430(X86 *RECOMP_CTX c) {
    {   /* 009be430 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9be435u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9be430u; recomp_jump(c, 0x9be435u); return;
}
__attribute__((noinline)) void fn_009be435(X86 *RECOMP_CTX c) {
    wr32(0xae39b4u, (uint32_t)(c->r[0]));  /* 009be435 MOV dword ptr [0xae39b4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009be43a RET */
}
__attribute__((noinline)) void fn_009be440(X86 *RECOMP_CTX c) {
    {   /* 009be440 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9be445u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9be440u; recomp_jump(c, 0x9be445u); return;
}
__attribute__((noinline)) void fn_009be445(X86 *RECOMP_CTX c) {
    wr32(0xae399cu, (uint32_t)(c->r[0]));  /* 009be445 MOV dword ptr [0xae399c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009be44a RET */
}
__attribute__((noinline)) void fn_009be450(X86 *RECOMP_CTX c) {
    {   /* 009be450 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9be455u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9be450u; recomp_jump(c, 0x9be455u); return;
}
__attribute__((noinline)) void fn_009be455(X86 *RECOMP_CTX c) {
    wr32(0xae3970u, (uint32_t)(c->r[0]));  /* 009be455 MOV dword ptr [0xae3970],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009be45a RET */
}
__attribute__((noinline)) void fn_009be460(X86 *RECOMP_CTX c) {
    {   /* 009be460 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9be465u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9be460u; recomp_jump(c, 0x9be465u); return;
}
__attribute__((noinline)) void fn_009be465(X86 *RECOMP_CTX c) {
    wr32(0xae39acu, (uint32_t)(c->r[0]));  /* 009be465 MOV dword ptr [0xae39ac],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009be46a RET */
}
__attribute__((noinline)) void fn_009be470(X86 *RECOMP_CTX c) {
    {   /* 009be470 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9be475u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9be470u; recomp_jump(c, 0x9be475u); return;
}
__attribute__((noinline)) void fn_009be475(X86 *RECOMP_CTX c) {
    wr32(0xae3968u, (uint32_t)(c->r[0]));  /* 009be475 MOV dword ptr [0xae3968],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009be47a RET */
}
__attribute__((noinline)) void fn_009be480(X86 *RECOMP_CTX c) {
    {   /* 009be480 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9be485u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9be480u; recomp_jump(c, 0x9be485u); return;
}
__attribute__((noinline)) void fn_009be485(X86 *RECOMP_CTX c) {
    wr32(0xae3984u, (uint32_t)(c->r[0]));  /* 009be485 MOV dword ptr [0xae3984],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009be48a RET */
}
__attribute__((noinline)) void fn_009be490(X86 *RECOMP_CTX c) {
    {   /* 009be490 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9be495u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9be490u; recomp_jump(c, 0x9be495u); return;
}
__attribute__((noinline)) void fn_009be495(X86 *RECOMP_CTX c) {
    wr32(0xae3994u, (uint32_t)(c->r[0]));  /* 009be495 MOV dword ptr [0xae3994],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009be49a RET */
}
__attribute__((noinline)) void fn_009be4a0(X86 *RECOMP_CTX c) {
    {   /* 009be4a0 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9be4a5u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9be4a0u; recomp_jump(c, 0x9be4a5u); return;
}
__attribute__((noinline)) void fn_009be4a5(X86 *RECOMP_CTX c) {
    wr32(0xae3990u, (uint32_t)(c->r[0]));  /* 009be4a5 MOV dword ptr [0xae3990],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009be4aa RET */
}
__attribute__((noinline)) void fn_009be4b0(X86 *RECOMP_CTX c) {
    {   /* 009be4b0 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9be4b5u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9be4b0u; recomp_jump(c, 0x9be4b5u); return;
}
__attribute__((noinline)) void fn_009be4b5(X86 *RECOMP_CTX c) {
    wr32(0xae3998u, (uint32_t)(c->r[0]));  /* 009be4b5 MOV dword ptr [0xae3998],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009be4ba RET */
}
__attribute__((noinline)) void fn_009be4c0(X86 *RECOMP_CTX c) {
    {   /* 009be4c0 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9be4c5u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9be4c0u; recomp_jump(c, 0x9be4c5u); return;
}
__attribute__((noinline)) void fn_009be4c5(X86 *RECOMP_CTX c) {
    wr32(0xae398cu, (uint32_t)(c->r[0]));  /* 009be4c5 MOV dword ptr [0xae398c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009be4ca RET */
}
__attribute__((noinline)) void fn_009be4d0(X86 *RECOMP_CTX c) {
    {   /* 009be4d0 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9be4d5u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9be4d0u; recomp_jump(c, 0x9be4d5u); return;
}
__attribute__((noinline)) void fn_009be4d5(X86 *RECOMP_CTX c) {
    wr32(0xae3978u, (uint32_t)(c->r[0]));  /* 009be4d5 MOV dword ptr [0xae3978],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009be4da RET */
}
__attribute__((noinline)) void fn_009be4e0(X86 *RECOMP_CTX c) {
    {   /* 009be4e0 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9be4e5u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9be4e0u; recomp_jump(c, 0x9be4e5u); return;
}
__attribute__((noinline)) void fn_009be4e5(X86 *RECOMP_CTX c) {
    wr32(0xae39a0u, (uint32_t)(c->r[0]));  /* 009be4e5 MOV dword ptr [0xae39a0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009be4ea RET */
}
__attribute__((noinline)) void fn_009be4f0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae39a8u;  /* 009be4f0 MOV ECX,0xae39a8 */
    c->eip = 0x9be4f5u; recomp_jump(c, 0x6f0c20u); return;  /* 009be4f5 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009be500(X86 *RECOMP_CTX c) {
    {   /* 009be500 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9be505u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9be500u; recomp_jump(c, 0x9be505u); return;
}
__attribute__((noinline)) void fn_009be505(X86 *RECOMP_CTX c) {
    wr32(0xae39d8u, (uint32_t)(c->r[0]));  /* 009be505 MOV dword ptr [0xae39d8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009be50a RET */
}
__attribute__((noinline)) void fn_009be510(X86 *RECOMP_CTX c) {
    {   /* 009be510 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9be515u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9be510u; recomp_jump(c, 0x9be515u); return;
}
__attribute__((noinline)) void fn_009be515(X86 *RECOMP_CTX c) {
    wr32(0xae39bcu, (uint32_t)(c->r[0]));  /* 009be515 MOV dword ptr [0xae39bc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009be51a RET */
}
__attribute__((noinline)) void fn_009be520(X86 *RECOMP_CTX c) {
    {   /* 009be520 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9be525u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9be520u; recomp_jump(c, 0x9be525u); return;
}
__attribute__((noinline)) void fn_009be525(X86 *RECOMP_CTX c) {
    wr32(0xae39d4u, (uint32_t)(c->r[0]));  /* 009be525 MOV dword ptr [0xae39d4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009be52a RET */
}
__attribute__((noinline)) void fn_009be530(X86 *RECOMP_CTX c) {
    {   /* 009be530 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9be535u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9be530u; recomp_jump(c, 0x9be535u); return;
}
__attribute__((noinline)) void fn_009be535(X86 *RECOMP_CTX c) {
    wr32(0xae39fcu, (uint32_t)(c->r[0]));  /* 009be535 MOV dword ptr [0xae39fc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009be53a RET */
}
__attribute__((noinline)) void fn_009be540(X86 *RECOMP_CTX c) {
    {   /* 009be540 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9be545u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9be540u; recomp_jump(c, 0x9be545u); return;
}
__attribute__((noinline)) void fn_009be545(X86 *RECOMP_CTX c) {
    wr32(0xae39e0u, (uint32_t)(c->r[0]));  /* 009be545 MOV dword ptr [0xae39e0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009be54a RET */
}
__attribute__((noinline)) void fn_009be550(X86 *RECOMP_CTX c) {
    {   /* 009be550 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9be555u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9be550u; recomp_jump(c, 0x9be555u); return;
}
__attribute__((noinline)) void fn_009be555(X86 *RECOMP_CTX c) {
    wr32(0xae39b8u, (uint32_t)(c->r[0]));  /* 009be555 MOV dword ptr [0xae39b8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009be55a RET */
}
__attribute__((noinline)) void fn_009be560(X86 *RECOMP_CTX c) {
    {   /* 009be560 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9be565u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9be560u; recomp_jump(c, 0x9be565u); return;
}
__attribute__((noinline)) void fn_009be565(X86 *RECOMP_CTX c) {
    wr32(0xae3a08u, (uint32_t)(c->r[0]));  /* 009be565 MOV dword ptr [0xae3a08],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009be56a RET */
}
__attribute__((noinline)) void fn_009be570(X86 *RECOMP_CTX c) {
    {   /* 009be570 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9be575u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9be570u; recomp_jump(c, 0x9be575u); return;
}
__attribute__((noinline)) void fn_009be575(X86 *RECOMP_CTX c) {
    wr32(0xae39c4u, (uint32_t)(c->r[0]));  /* 009be575 MOV dword ptr [0xae39c4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009be57a RET */
}
__attribute__((noinline)) void fn_009be580(X86 *RECOMP_CTX c) {
    {   /* 009be580 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9be585u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9be580u; recomp_jump(c, 0x9be585u); return;
}
__attribute__((noinline)) void fn_009be585(X86 *RECOMP_CTX c) {
    wr32(0xae39ccu, (uint32_t)(c->r[0]));  /* 009be585 MOV dword ptr [0xae39cc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009be58a RET */
}
__attribute__((noinline)) void fn_009be590(X86 *RECOMP_CTX c) {
    {   /* 009be590 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9be595u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9be590u; recomp_jump(c, 0x9be595u); return;
}
__attribute__((noinline)) void fn_009be595(X86 *RECOMP_CTX c) {
    wr32(0xae3a0cu, (uint32_t)(c->r[0]));  /* 009be595 MOV dword ptr [0xae3a0c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009be59a RET */
}
__attribute__((noinline)) void fn_009be5a0(X86 *RECOMP_CTX c) {
    {   /* 009be5a0 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9be5a5u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9be5a0u; recomp_jump(c, 0x9be5a5u); return;
}
__attribute__((noinline)) void fn_009be5a5(X86 *RECOMP_CTX c) {
    wr32(0xae39f4u, (uint32_t)(c->r[0]));  /* 009be5a5 MOV dword ptr [0xae39f4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009be5aa RET */
}
__attribute__((noinline)) void fn_009be5b0(X86 *RECOMP_CTX c) {
    {   /* 009be5b0 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9be5b5u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9be5b0u; recomp_jump(c, 0x9be5b5u); return;
}
__attribute__((noinline)) void fn_009be5b5(X86 *RECOMP_CTX c) {
    wr32(0xae39c8u, (uint32_t)(c->r[0]));  /* 009be5b5 MOV dword ptr [0xae39c8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009be5ba RET */
}
__attribute__((noinline)) void fn_009be5c0(X86 *RECOMP_CTX c) {
    {   /* 009be5c0 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9be5c5u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9be5c0u; recomp_jump(c, 0x9be5c5u); return;
}
__attribute__((noinline)) void fn_009be5c5(X86 *RECOMP_CTX c) {
    wr32(0xae3a04u, (uint32_t)(c->r[0]));  /* 009be5c5 MOV dword ptr [0xae3a04],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009be5ca RET */
}
__attribute__((noinline)) void fn_009be5d0(X86 *RECOMP_CTX c) {
    {   /* 009be5d0 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9be5d5u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9be5d0u; recomp_jump(c, 0x9be5d5u); return;
}
__attribute__((noinline)) void fn_009be5d5(X86 *RECOMP_CTX c) {
    wr32(0xae39c0u, (uint32_t)(c->r[0]));  /* 009be5d5 MOV dword ptr [0xae39c0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009be5da RET */
}
__attribute__((noinline)) void fn_009be5e0(X86 *RECOMP_CTX c) {
    {   /* 009be5e0 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9be5e5u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9be5e0u; recomp_jump(c, 0x9be5e5u); return;
}
__attribute__((noinline)) void fn_009be5e5(X86 *RECOMP_CTX c) {
    wr32(0xae39dcu, (uint32_t)(c->r[0]));  /* 009be5e5 MOV dword ptr [0xae39dc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009be5ea RET */
}
__attribute__((noinline)) void fn_009be5f0(X86 *RECOMP_CTX c) {
    {   /* 009be5f0 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9be5f5u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9be5f0u; recomp_jump(c, 0x9be5f5u); return;
}
__attribute__((noinline)) void fn_009be5f5(X86 *RECOMP_CTX c) {
    wr32(0xae39ecu, (uint32_t)(c->r[0]));  /* 009be5f5 MOV dword ptr [0xae39ec],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009be5fa RET */
}
__attribute__((noinline)) void fn_009be600(X86 *RECOMP_CTX c) {
    {   /* 009be600 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9be605u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9be600u; recomp_jump(c, 0x9be605u); return;
}
__attribute__((noinline)) void fn_009be605(X86 *RECOMP_CTX c) {
    wr32(0xae39e8u, (uint32_t)(c->r[0]));  /* 009be605 MOV dword ptr [0xae39e8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009be60a RET */
}
__attribute__((noinline)) void fn_009be610(X86 *RECOMP_CTX c) {
    {   /* 009be610 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9be615u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9be610u; recomp_jump(c, 0x9be615u); return;
}
__attribute__((noinline)) void fn_009be615(X86 *RECOMP_CTX c) {
    wr32(0xae39f0u, (uint32_t)(c->r[0]));  /* 009be615 MOV dword ptr [0xae39f0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009be61a RET */
}
bool unit_009ba3b0(X86* c, uint32_t va) {
    switch (va) {
    case 0x9ba3b0: fn_009ba3b0(c); return true;
    case 0x9ba3b5: fn_009ba3b5(c); return true;
    case 0x9ba3c0: fn_009ba3c0(c); return true;
    case 0x9ba3c5: fn_009ba3c5(c); return true;
    case 0x9ba3d0: fn_009ba3d0(c); return true;
    case 0x9ba3d5: fn_009ba3d5(c); return true;
    case 0x9ba3e0: fn_009ba3e0(c); return true;
    case 0x9ba3e5: fn_009ba3e5(c); return true;
    case 0x9ba3f0: fn_009ba3f0(c); return true;
    case 0x9ba3f5: fn_009ba3f5(c); return true;
    case 0x9ba400: fn_009ba400(c); return true;
    case 0x9ba405: fn_009ba405(c); return true;
    case 0x9ba410: fn_009ba410(c); return true;
    case 0x9ba415: fn_009ba415(c); return true;
    case 0x9ba420: fn_009ba420(c); return true;
    case 0x9ba425: fn_009ba425(c); return true;
    case 0x9ba430: fn_009ba430(c); return true;
    case 0x9ba440: fn_009ba440(c); return true;
    case 0x9ba445: fn_009ba445(c); return true;
    case 0x9ba450: fn_009ba450(c); return true;
    case 0x9ba455: fn_009ba455(c); return true;
    case 0x9ba460: fn_009ba460(c); return true;
    case 0x9ba465: fn_009ba465(c); return true;
    case 0x9ba470: fn_009ba470(c); return true;
    case 0x9ba475: fn_009ba475(c); return true;
    case 0x9ba480: fn_009ba480(c); return true;
    case 0x9ba485: fn_009ba485(c); return true;
    case 0x9ba490: fn_009ba490(c); return true;
    case 0x9ba495: fn_009ba495(c); return true;
    case 0x9ba4a0: fn_009ba4a0(c); return true;
    case 0x9ba4a5: fn_009ba4a5(c); return true;
    case 0x9ba4b0: fn_009ba4b0(c); return true;
    case 0x9ba4b5: fn_009ba4b5(c); return true;
    case 0x9ba4c0: fn_009ba4c0(c); return true;
    case 0x9ba4c5: fn_009ba4c5(c); return true;
    case 0x9ba4d0: fn_009ba4d0(c); return true;
    case 0x9ba4d5: fn_009ba4d5(c); return true;
    case 0x9ba4e0: fn_009ba4e0(c); return true;
    case 0x9ba4e5: fn_009ba4e5(c); return true;
    case 0x9ba4f0: fn_009ba4f0(c); return true;
    case 0x9ba4f5: fn_009ba4f5(c); return true;
    case 0x9ba500: fn_009ba500(c); return true;
    case 0x9ba505: fn_009ba505(c); return true;
    case 0x9ba510: fn_009ba510(c); return true;
    case 0x9ba515: fn_009ba515(c); return true;
    case 0x9ba520: fn_009ba520(c); return true;
    case 0x9ba525: fn_009ba525(c); return true;
    case 0x9ba530: fn_009ba530(c); return true;
    case 0x9ba535: fn_009ba535(c); return true;
    case 0x9ba540: fn_009ba540(c); return true;
    case 0x9ba545: fn_009ba545(c); return true;
    case 0x9ba550: fn_009ba550(c); return true;
    case 0x9ba555: fn_009ba555(c); return true;
    case 0x9ba560: fn_009ba560(c); return true;
    case 0x9ba565: fn_009ba565(c); return true;
    case 0x9ba570: fn_009ba570(c); return true;
    case 0x9ba575: fn_009ba575(c); return true;
    case 0x9ba580: fn_009ba580(c); return true;
    case 0x9ba585: fn_009ba585(c); return true;
    case 0x9ba590: fn_009ba590(c); return true;
    case 0x9ba5a0: fn_009ba5a0(c); return true;
    case 0x9ba5a5: fn_009ba5a5(c); return true;
    case 0x9ba5b0: fn_009ba5b0(c); return true;
    case 0x9ba5b5: fn_009ba5b5(c); return true;
    case 0x9ba5c0: fn_009ba5c0(c); return true;
    case 0x9ba5c5: fn_009ba5c5(c); return true;
    case 0x9ba5d0: fn_009ba5d0(c); return true;
    case 0x9ba5d5: fn_009ba5d5(c); return true;
    case 0x9ba5e0: fn_009ba5e0(c); return true;
    case 0x9ba5e5: fn_009ba5e5(c); return true;
    case 0x9ba5f0: fn_009ba5f0(c); return true;
    case 0x9ba5f5: fn_009ba5f5(c); return true;
    case 0x9ba600: fn_009ba600(c); return true;
    case 0x9ba605: fn_009ba605(c); return true;
    case 0x9ba610: fn_009ba610(c); return true;
    case 0x9ba615: fn_009ba615(c); return true;
    case 0x9ba620: fn_009ba620(c); return true;
    case 0x9ba625: fn_009ba625(c); return true;
    case 0x9ba630: fn_009ba630(c); return true;
    case 0x9ba635: fn_009ba635(c); return true;
    case 0x9ba640: fn_009ba640(c); return true;
    case 0x9ba645: fn_009ba645(c); return true;
    case 0x9ba650: fn_009ba650(c); return true;
    case 0x9ba655: fn_009ba655(c); return true;
    case 0x9ba660: fn_009ba660(c); return true;
    case 0x9ba665: fn_009ba665(c); return true;
    case 0x9ba670: fn_009ba670(c); return true;
    case 0x9ba675: fn_009ba675(c); return true;
    case 0x9ba680: fn_009ba680(c); return true;
    case 0x9ba685: fn_009ba685(c); return true;
    case 0x9ba690: fn_009ba690(c); return true;
    case 0x9ba695: fn_009ba695(c); return true;
    case 0x9ba6a0: fn_009ba6a0(c); return true;
    case 0x9ba6a5: fn_009ba6a5(c); return true;
    case 0x9ba6b0: fn_009ba6b0(c); return true;
    case 0x9ba6b5: fn_009ba6b5(c); return true;
    case 0x9ba6c0: fn_009ba6c0(c); return true;
    case 0x9ba6c5: fn_009ba6c5(c); return true;
    case 0x9ba6d0: fn_009ba6d0(c); return true;
    case 0x9ba6d5: fn_009ba6d5(c); return true;
    case 0x9ba6e0: fn_009ba6e0(c); return true;
    case 0x9ba6e5: fn_009ba6e5(c); return true;
    case 0x9ba6f0: fn_009ba6f0(c); return true;
    case 0x9ba700: fn_009ba700(c); return true;
    case 0x9ba705: fn_009ba705(c); return true;
    case 0x9ba710: fn_009ba710(c); return true;
    case 0x9ba715: fn_009ba715(c); return true;
    case 0x9ba720: fn_009ba720(c); return true;
    case 0x9ba725: fn_009ba725(c); return true;
    case 0x9ba730: fn_009ba730(c); return true;
    case 0x9ba735: fn_009ba735(c); return true;
    case 0x9ba740: fn_009ba740(c); return true;
    case 0x9ba745: fn_009ba745(c); return true;
    case 0x9ba750: fn_009ba750(c); return true;
    case 0x9ba755: fn_009ba755(c); return true;
    case 0x9ba760: fn_009ba760(c); return true;
    case 0x9ba765: fn_009ba765(c); return true;
    case 0x9ba770: fn_009ba770(c); return true;
    case 0x9ba775: fn_009ba775(c); return true;
    case 0x9ba780: fn_009ba780(c); return true;
    case 0x9ba785: fn_009ba785(c); return true;
    case 0x9ba790: fn_009ba790(c); return true;
    case 0x9ba795: fn_009ba795(c); return true;
    case 0x9ba7a0: fn_009ba7a0(c); return true;
    case 0x9ba7a5: fn_009ba7a5(c); return true;
    case 0x9ba7b0: fn_009ba7b0(c); return true;
    case 0x9ba7b5: fn_009ba7b5(c); return true;
    case 0x9ba7c0: fn_009ba7c0(c); return true;
    case 0x9ba7c5: fn_009ba7c5(c); return true;
    case 0x9ba7d0: fn_009ba7d0(c); return true;
    case 0x9ba7d5: fn_009ba7d5(c); return true;
    case 0x9ba7e0: fn_009ba7e0(c); return true;
    case 0x9ba7e5: fn_009ba7e5(c); return true;
    case 0x9ba7f0: fn_009ba7f0(c); return true;
    case 0x9ba7f5: fn_009ba7f5(c); return true;
    case 0x9ba800: fn_009ba800(c); return true;
    case 0x9ba805: fn_009ba805(c); return true;
    case 0x9ba810: fn_009ba810(c); return true;
    case 0x9ba815: fn_009ba815(c); return true;
    case 0x9ba820: fn_009ba820(c); return true;
    case 0x9ba825: fn_009ba825(c); return true;
    case 0x9ba830: fn_009ba830(c); return true;
    case 0x9ba835: fn_009ba835(c); return true;
    case 0x9ba840: fn_009ba840(c); return true;
    case 0x9ba845: fn_009ba845(c); return true;
    case 0x9ba850: fn_009ba850(c); return true;
    case 0x9ba860: fn_009ba860(c); return true;
    case 0x9ba865: fn_009ba865(c); return true;
    case 0x9ba870: fn_009ba870(c); return true;
    case 0x9ba875: fn_009ba875(c); return true;
    case 0x9ba880: fn_009ba880(c); return true;
    case 0x9ba885: fn_009ba885(c); return true;
    case 0x9ba890: fn_009ba890(c); return true;
    case 0x9ba895: fn_009ba895(c); return true;
    case 0x9ba8a0: fn_009ba8a0(c); return true;
    case 0x9ba8a5: fn_009ba8a5(c); return true;
    case 0x9ba8b0: fn_009ba8b0(c); return true;
    case 0x9ba8b5: fn_009ba8b5(c); return true;
    case 0x9ba8c0: fn_009ba8c0(c); return true;
    case 0x9ba8c5: fn_009ba8c5(c); return true;
    case 0x9ba8d0: fn_009ba8d0(c); return true;
    case 0x9ba8d5: fn_009ba8d5(c); return true;
    case 0x9ba8e0: fn_009ba8e0(c); return true;
    case 0x9ba8e5: fn_009ba8e5(c); return true;
    case 0x9ba8f0: fn_009ba8f0(c); return true;
    case 0x9ba8f5: fn_009ba8f5(c); return true;
    case 0x9ba900: fn_009ba900(c); return true;
    case 0x9ba905: fn_009ba905(c); return true;
    case 0x9ba910: fn_009ba910(c); return true;
    case 0x9ba915: fn_009ba915(c); return true;
    case 0x9ba920: fn_009ba920(c); return true;
    case 0x9ba925: fn_009ba925(c); return true;
    case 0x9ba930: fn_009ba930(c); return true;
    case 0x9ba935: fn_009ba935(c); return true;
    case 0x9ba940: fn_009ba940(c); return true;
    case 0x9ba945: fn_009ba945(c); return true;
    case 0x9ba950: fn_009ba950(c); return true;
    case 0x9ba955: fn_009ba955(c); return true;
    case 0x9ba960: fn_009ba960(c); return true;
    case 0x9ba965: fn_009ba965(c); return true;
    case 0x9ba970: fn_009ba970(c); return true;
    case 0x9ba975: fn_009ba975(c); return true;
    case 0x9ba980: fn_009ba980(c); return true;
    case 0x9ba985: fn_009ba985(c); return true;
    case 0x9ba990: fn_009ba990(c); return true;
    case 0x9ba995: fn_009ba995(c); return true;
    case 0x9ba9a0: fn_009ba9a0(c); return true;
    case 0x9ba9a5: fn_009ba9a5(c); return true;
    case 0x9ba9b0: fn_009ba9b0(c); return true;
    case 0x9ba9c0: fn_009ba9c0(c); return true;
    case 0x9ba9c5: fn_009ba9c5(c); return true;
    case 0x9ba9d0: fn_009ba9d0(c); return true;
    case 0x9ba9d5: fn_009ba9d5(c); return true;
    case 0x9ba9e0: fn_009ba9e0(c); return true;
    case 0x9ba9e5: fn_009ba9e5(c); return true;
    case 0x9ba9f0: fn_009ba9f0(c); return true;
    case 0x9ba9f5: fn_009ba9f5(c); return true;
    case 0x9baa00: fn_009baa00(c); return true;
    case 0x9baa05: fn_009baa05(c); return true;
    case 0x9baa10: fn_009baa10(c); return true;
    case 0x9baa15: fn_009baa15(c); return true;
    case 0x9baa20: fn_009baa20(c); return true;
    case 0x9baa25: fn_009baa25(c); return true;
    case 0x9baa30: fn_009baa30(c); return true;
    case 0x9baa35: fn_009baa35(c); return true;
    case 0x9baa40: fn_009baa40(c); return true;
    case 0x9baa45: fn_009baa45(c); return true;
    case 0x9baa50: fn_009baa50(c); return true;
    case 0x9baa55: fn_009baa55(c); return true;
    case 0x9baa60: fn_009baa60(c); return true;
    case 0x9baa65: fn_009baa65(c); return true;
    case 0x9baa70: fn_009baa70(c); return true;
    case 0x9baa75: fn_009baa75(c); return true;
    case 0x9baa80: fn_009baa80(c); return true;
    case 0x9baa85: fn_009baa85(c); return true;
    case 0x9baa90: fn_009baa90(c); return true;
    case 0x9baa95: fn_009baa95(c); return true;
    case 0x9baaa0: fn_009baaa0(c); return true;
    case 0x9baaa5: fn_009baaa5(c); return true;
    case 0x9baab0: fn_009baab0(c); return true;
    case 0x9baab5: fn_009baab5(c); return true;
    case 0x9baac0: fn_009baac0(c); return true;
    case 0x9baac5: fn_009baac5(c); return true;
    case 0x9baad0: fn_009baad0(c); return true;
    case 0x9baad5: fn_009baad5(c); return true;
    case 0x9baae0: fn_009baae0(c); return true;
    case 0x9baae5: fn_009baae5(c); return true;
    case 0x9baaf0: fn_009baaf0(c); return true;
    case 0x9baaf5: fn_009baaf5(c); return true;
    case 0x9bab00: fn_009bab00(c); return true;
    case 0x9bab05: fn_009bab05(c); return true;
    case 0x9bab10: fn_009bab10(c); return true;
    case 0x9bab20: fn_009bab20(c); return true;
    case 0x9bab25: fn_009bab25(c); return true;
    case 0x9bab30: fn_009bab30(c); return true;
    case 0x9bab35: fn_009bab35(c); return true;
    case 0x9bab40: fn_009bab40(c); return true;
    case 0x9bab45: fn_009bab45(c); return true;
    case 0x9bab50: fn_009bab50(c); return true;
    case 0x9bab55: fn_009bab55(c); return true;
    case 0x9bab60: fn_009bab60(c); return true;
    case 0x9bab65: fn_009bab65(c); return true;
    case 0x9bab70: fn_009bab70(c); return true;
    case 0x9bab75: fn_009bab75(c); return true;
    case 0x9bab80: fn_009bab80(c); return true;
    case 0x9bab85: fn_009bab85(c); return true;
    case 0x9bab90: fn_009bab90(c); return true;
    case 0x9bab95: fn_009bab95(c); return true;
    case 0x9baba0: fn_009baba0(c); return true;
    case 0x9baba5: fn_009baba5(c); return true;
    case 0x9babb0: fn_009babb0(c); return true;
    case 0x9babb5: fn_009babb5(c); return true;
    case 0x9babc0: fn_009babc0(c); return true;
    case 0x9babc5: fn_009babc5(c); return true;
    case 0x9babd0: fn_009babd0(c); return true;
    case 0x9babd5: fn_009babd5(c); return true;
    case 0x9babe0: fn_009babe0(c); return true;
    case 0x9babe5: fn_009babe5(c); return true;
    case 0x9babf0: fn_009babf0(c); return true;
    case 0x9babf5: fn_009babf5(c); return true;
    case 0x9bac00: fn_009bac00(c); return true;
    case 0x9bac05: fn_009bac05(c); return true;
    case 0x9bac10: fn_009bac10(c); return true;
    case 0x9bac15: fn_009bac15(c); return true;
    case 0x9bac20: fn_009bac20(c); return true;
    case 0x9bac25: fn_009bac25(c); return true;
    case 0x9bac30: fn_009bac30(c); return true;
    case 0x9bac35: fn_009bac35(c); return true;
    case 0x9bac40: fn_009bac40(c); return true;
    case 0x9bac45: fn_009bac45(c); return true;
    case 0x9bac50: fn_009bac50(c); return true;
    case 0x9bac55: fn_009bac55(c); return true;
    case 0x9bac60: fn_009bac60(c); return true;
    case 0x9bac65: fn_009bac65(c); return true;
    case 0x9bac70: fn_009bac70(c); return true;
    case 0x9bac80: fn_009bac80(c); return true;
    case 0x9bac85: fn_009bac85(c); return true;
    case 0x9bac90: fn_009bac90(c); return true;
    case 0x9bac95: fn_009bac95(c); return true;
    case 0x9baca0: fn_009baca0(c); return true;
    case 0x9baca5: fn_009baca5(c); return true;
    case 0x9bacb0: fn_009bacb0(c); return true;
    case 0x9bacb5: fn_009bacb5(c); return true;
    case 0x9bacc0: fn_009bacc0(c); return true;
    case 0x9bacc5: fn_009bacc5(c); return true;
    case 0x9bacd0: fn_009bacd0(c); return true;
    case 0x9bacd5: fn_009bacd5(c); return true;
    case 0x9bace0: fn_009bace0(c); return true;
    case 0x9bace5: fn_009bace5(c); return true;
    case 0x9bacf0: fn_009bacf0(c); return true;
    case 0x9bacf5: fn_009bacf5(c); return true;
    case 0x9bad00: fn_009bad00(c); return true;
    case 0x9bad05: fn_009bad05(c); return true;
    case 0x9bad10: fn_009bad10(c); return true;
    case 0x9bad15: fn_009bad15(c); return true;
    case 0x9bad20: fn_009bad20(c); return true;
    case 0x9bad25: fn_009bad25(c); return true;
    case 0x9bad30: fn_009bad30(c); return true;
    case 0x9bad35: fn_009bad35(c); return true;
    case 0x9bad40: fn_009bad40(c); return true;
    case 0x9bad45: fn_009bad45(c); return true;
    case 0x9bad50: fn_009bad50(c); return true;
    case 0x9bad55: fn_009bad55(c); return true;
    case 0x9bad60: fn_009bad60(c); return true;
    case 0x9bad65: fn_009bad65(c); return true;
    case 0x9bad70: fn_009bad70(c); return true;
    case 0x9bad75: fn_009bad75(c); return true;
    case 0x9bad80: fn_009bad80(c); return true;
    case 0x9bad85: fn_009bad85(c); return true;
    case 0x9bad90: fn_009bad90(c); return true;
    case 0x9bad95: fn_009bad95(c); return true;
    case 0x9bada0: fn_009bada0(c); return true;
    case 0x9bada5: fn_009bada5(c); return true;
    case 0x9badb0: fn_009badb0(c); return true;
    case 0x9badb5: fn_009badb5(c); return true;
    case 0x9badc0: fn_009badc0(c); return true;
    case 0x9badc5: fn_009badc5(c); return true;
    case 0x9badd0: fn_009badd0(c); return true;
    case 0x9bade0: fn_009bade0(c); return true;
    case 0x9bade5: fn_009bade5(c); return true;
    case 0x9badf0: fn_009badf0(c); return true;
    case 0x9badf5: fn_009badf5(c); return true;
    case 0x9bae00: fn_009bae00(c); return true;
    case 0x9bae05: fn_009bae05(c); return true;
    case 0x9bae10: fn_009bae10(c); return true;
    case 0x9bae15: fn_009bae15(c); return true;
    case 0x9bae20: fn_009bae20(c); return true;
    case 0x9bae25: fn_009bae25(c); return true;
    case 0x9bae30: fn_009bae30(c); return true;
    case 0x9bae35: fn_009bae35(c); return true;
    case 0x9bae40: fn_009bae40(c); return true;
    case 0x9bae45: fn_009bae45(c); return true;
    case 0x9bae50: fn_009bae50(c); return true;
    case 0x9bae55: fn_009bae55(c); return true;
    case 0x9bae60: fn_009bae60(c); return true;
    case 0x9bae65: fn_009bae65(c); return true;
    case 0x9bae70: fn_009bae70(c); return true;
    case 0x9bae75: fn_009bae75(c); return true;
    case 0x9bae80: fn_009bae80(c); return true;
    case 0x9bae85: fn_009bae85(c); return true;
    case 0x9bae90: fn_009bae90(c); return true;
    case 0x9bae95: fn_009bae95(c); return true;
    case 0x9baea0: fn_009baea0(c); return true;
    case 0x9baea5: fn_009baea5(c); return true;
    case 0x9baeb0: fn_009baeb0(c); return true;
    case 0x9baeb5: fn_009baeb5(c); return true;
    case 0x9baec0: fn_009baec0(c); return true;
    case 0x9baec5: fn_009baec5(c); return true;
    case 0x9baed0: fn_009baed0(c); return true;
    case 0x9baed5: fn_009baed5(c); return true;
    case 0x9baee0: fn_009baee0(c); return true;
    case 0x9baee5: fn_009baee5(c); return true;
    case 0x9baef0: fn_009baef0(c); return true;
    case 0x9baef5: fn_009baef5(c); return true;
    case 0x9baf00: fn_009baf00(c); return true;
    case 0x9baf05: fn_009baf05(c); return true;
    case 0x9baf10: fn_009baf10(c); return true;
    case 0x9baf15: fn_009baf15(c); return true;
    case 0x9baf20: fn_009baf20(c); return true;
    case 0x9baf25: fn_009baf25(c); return true;
    case 0x9baf30: fn_009baf30(c); return true;
    case 0x9baf40: fn_009baf40(c); return true;
    case 0x9baf45: fn_009baf45(c); return true;
    case 0x9baf50: fn_009baf50(c); return true;
    case 0x9baf55: fn_009baf55(c); return true;
    case 0x9baf60: fn_009baf60(c); return true;
    case 0x9baf65: fn_009baf65(c); return true;
    case 0x9baf70: fn_009baf70(c); return true;
    case 0x9baf75: fn_009baf75(c); return true;
    case 0x9baf80: fn_009baf80(c); return true;
    case 0x9baf85: fn_009baf85(c); return true;
    case 0x9baf90: fn_009baf90(c); return true;
    case 0x9baf95: fn_009baf95(c); return true;
    case 0x9bafa0: fn_009bafa0(c); return true;
    case 0x9bafa5: fn_009bafa5(c); return true;
    case 0x9bafb0: fn_009bafb0(c); return true;
    case 0x9bafb5: fn_009bafb5(c); return true;
    case 0x9bafc0: fn_009bafc0(c); return true;
    case 0x9bafc5: fn_009bafc5(c); return true;
    case 0x9bafd0: fn_009bafd0(c); return true;
    case 0x9bafd5: fn_009bafd5(c); return true;
    case 0x9bafe0: fn_009bafe0(c); return true;
    case 0x9bafe5: fn_009bafe5(c); return true;
    case 0x9baff0: fn_009baff0(c); return true;
    case 0x9baff5: fn_009baff5(c); return true;
    case 0x9bb000: fn_009bb000(c); return true;
    case 0x9bb005: fn_009bb005(c); return true;
    case 0x9bb010: fn_009bb010(c); return true;
    case 0x9bb015: fn_009bb015(c); return true;
    case 0x9bb020: fn_009bb020(c); return true;
    case 0x9bb025: fn_009bb025(c); return true;
    case 0x9bb030: fn_009bb030(c); return true;
    case 0x9bb035: fn_009bb035(c); return true;
    case 0x9bb040: fn_009bb040(c); return true;
    case 0x9bb045: fn_009bb045(c); return true;
    case 0x9bb050: fn_009bb050(c); return true;
    case 0x9bb055: fn_009bb055(c); return true;
    case 0x9bb060: fn_009bb060(c); return true;
    case 0x9bb065: fn_009bb065(c); return true;
    case 0x9bb070: fn_009bb070(c); return true;
    case 0x9bb075: fn_009bb075(c); return true;
    case 0x9bb080: fn_009bb080(c); return true;
    case 0x9bb085: fn_009bb085(c); return true;
    case 0x9bb090: fn_009bb090(c); return true;
    case 0x9bb0a0: fn_009bb0a0(c); return true;
    case 0x9bb0a5: fn_009bb0a5(c); return true;
    case 0x9bb0b0: fn_009bb0b0(c); return true;
    case 0x9bb0b5: fn_009bb0b5(c); return true;
    case 0x9bb0c0: fn_009bb0c0(c); return true;
    case 0x9bb0c5: fn_009bb0c5(c); return true;
    case 0x9bb0d0: fn_009bb0d0(c); return true;
    case 0x9bb0d5: fn_009bb0d5(c); return true;
    case 0x9bb0e0: fn_009bb0e0(c); return true;
    case 0x9bb0e5: fn_009bb0e5(c); return true;
    case 0x9bb0f0: fn_009bb0f0(c); return true;
    case 0x9bb0f5: fn_009bb0f5(c); return true;
    case 0x9bb100: fn_009bb100(c); return true;
    case 0x9bb105: fn_009bb105(c); return true;
    case 0x9bb110: fn_009bb110(c); return true;
    case 0x9bb115: fn_009bb115(c); return true;
    case 0x9bb120: fn_009bb120(c); return true;
    case 0x9bb125: fn_009bb125(c); return true;
    case 0x9bb130: fn_009bb130(c); return true;
    case 0x9bb135: fn_009bb135(c); return true;
    case 0x9bb140: fn_009bb140(c); return true;
    case 0x9bb145: fn_009bb145(c); return true;
    case 0x9bb150: fn_009bb150(c); return true;
    case 0x9bb155: fn_009bb155(c); return true;
    case 0x9bb160: fn_009bb160(c); return true;
    case 0x9bb165: fn_009bb165(c); return true;
    case 0x9bb170: fn_009bb170(c); return true;
    case 0x9bb175: fn_009bb175(c); return true;
    case 0x9bb180: fn_009bb180(c); return true;
    case 0x9bb185: fn_009bb185(c); return true;
    case 0x9bb190: fn_009bb190(c); return true;
    case 0x9bb195: fn_009bb195(c); return true;
    case 0x9bb1a0: fn_009bb1a0(c); return true;
    case 0x9bb1a5: fn_009bb1a5(c); return true;
    case 0x9bb1b0: fn_009bb1b0(c); return true;
    case 0x9bb1b5: fn_009bb1b5(c); return true;
    case 0x9bb1c0: fn_009bb1c0(c); return true;
    case 0x9bb1c5: fn_009bb1c5(c); return true;
    case 0x9bb1d0: fn_009bb1d0(c); return true;
    case 0x9bb1d5: fn_009bb1d5(c); return true;
    case 0x9bb1e0: fn_009bb1e0(c); return true;
    case 0x9bb1e5: fn_009bb1e5(c); return true;
    case 0x9bb1f0: fn_009bb1f0(c); return true;
    case 0x9bb200: fn_009bb200(c); return true;
    case 0x9bb205: fn_009bb205(c); return true;
    case 0x9bb210: fn_009bb210(c); return true;
    case 0x9bb215: fn_009bb215(c); return true;
    case 0x9bb220: fn_009bb220(c); return true;
    case 0x9bb225: fn_009bb225(c); return true;
    case 0x9bb230: fn_009bb230(c); return true;
    case 0x9bb235: fn_009bb235(c); return true;
    case 0x9bb240: fn_009bb240(c); return true;
    case 0x9bb245: fn_009bb245(c); return true;
    case 0x9bb250: fn_009bb250(c); return true;
    case 0x9bb255: fn_009bb255(c); return true;
    case 0x9bb260: fn_009bb260(c); return true;
    case 0x9bb265: fn_009bb265(c); return true;
    case 0x9bb270: fn_009bb270(c); return true;
    case 0x9bb275: fn_009bb275(c); return true;
    case 0x9bb280: fn_009bb280(c); return true;
    case 0x9bb285: fn_009bb285(c); return true;
    case 0x9bb290: fn_009bb290(c); return true;
    case 0x9bb295: fn_009bb295(c); return true;
    case 0x9bb2a0: fn_009bb2a0(c); return true;
    case 0x9bb2a5: fn_009bb2a5(c); return true;
    case 0x9bb2b0: fn_009bb2b0(c); return true;
    case 0x9bb2b5: fn_009bb2b5(c); return true;
    case 0x9bb2c0: fn_009bb2c0(c); return true;
    case 0x9bb2c5: fn_009bb2c5(c); return true;
    case 0x9bb2d0: fn_009bb2d0(c); return true;
    case 0x9bb2d5: fn_009bb2d5(c); return true;
    case 0x9bb2e0: fn_009bb2e0(c); return true;
    case 0x9bb2e5: fn_009bb2e5(c); return true;
    case 0x9bb2f0: fn_009bb2f0(c); return true;
    case 0x9bb2f5: fn_009bb2f5(c); return true;
    case 0x9bb300: fn_009bb300(c); return true;
    case 0x9bb305: fn_009bb305(c); return true;
    case 0x9bb310: fn_009bb310(c); return true;
    case 0x9bb315: fn_009bb315(c); return true;
    case 0x9bb320: fn_009bb320(c); return true;
    case 0x9bb325: fn_009bb325(c); return true;
    case 0x9bb330: fn_009bb330(c); return true;
    case 0x9bb335: fn_009bb335(c); return true;
    case 0x9bb340: fn_009bb340(c); return true;
    case 0x9bb345: fn_009bb345(c); return true;
    case 0x9bb350: fn_009bb350(c); return true;
    case 0x9bb360: fn_009bb360(c); return true;
    case 0x9bb374: fn_009bb374(c); return true;
    case 0x9bb37e: fn_009bb37e(c); return true;
    case 0x9bb380: fn_009bb380(c); return true;
    case 0x9bb385: fn_009bb385(c); return true;
    case 0x9bb390: fn_009bb390(c); return true;
    case 0x9bb395: fn_009bb395(c); return true;
    case 0x9bb3a0: fn_009bb3a0(c); return true;
    case 0x9bb3a5: fn_009bb3a5(c); return true;
    case 0x9bb3b0: fn_009bb3b0(c); return true;
    case 0x9bb3b5: fn_009bb3b5(c); return true;
    case 0x9bb3c0: fn_009bb3c0(c); return true;
    case 0x9bb3c5: fn_009bb3c5(c); return true;
    case 0x9bb3d0: fn_009bb3d0(c); return true;
    case 0x9bb3d5: fn_009bb3d5(c); return true;
    case 0x9bb3e0: fn_009bb3e0(c); return true;
    case 0x9bb3e5: fn_009bb3e5(c); return true;
    case 0x9bb3f0: fn_009bb3f0(c); return true;
    case 0x9bb3f5: fn_009bb3f5(c); return true;
    case 0x9bb400: fn_009bb400(c); return true;
    case 0x9bb405: fn_009bb405(c); return true;
    case 0x9bb410: fn_009bb410(c); return true;
    case 0x9bb415: fn_009bb415(c); return true;
    case 0x9bb420: fn_009bb420(c); return true;
    case 0x9bb425: fn_009bb425(c); return true;
    case 0x9bb430: fn_009bb430(c); return true;
    case 0x9bb435: fn_009bb435(c); return true;
    case 0x9bb440: fn_009bb440(c); return true;
    case 0x9bb445: fn_009bb445(c); return true;
    case 0x9bb450: fn_009bb450(c); return true;
    case 0x9bb455: fn_009bb455(c); return true;
    case 0x9bb460: fn_009bb460(c); return true;
    case 0x9bb465: fn_009bb465(c); return true;
    case 0x9bb470: fn_009bb470(c); return true;
    case 0x9bb475: fn_009bb475(c); return true;
    case 0x9bb480: fn_009bb480(c); return true;
    case 0x9bb485: fn_009bb485(c); return true;
    case 0x9bb490: fn_009bb490(c); return true;
    case 0x9bb495: fn_009bb495(c); return true;
    case 0x9bb4a0: fn_009bb4a0(c); return true;
    case 0x9bb4a5: fn_009bb4a5(c); return true;
    case 0x9bb4b0: fn_009bb4b0(c); return true;
    case 0x9bb4b5: fn_009bb4b5(c); return true;
    case 0x9bb4c0: fn_009bb4c0(c); return true;
    case 0x9bb4c5: fn_009bb4c5(c); return true;
    case 0x9bb4d0: fn_009bb4d0(c); return true;
    case 0x9bb4e0: fn_009bb4e0(c); return true;
    case 0x9bb4f4: fn_009bb4f4(c); return true;
    case 0x9bb4fe: fn_009bb4fe(c); return true;
    case 0x9bb500: fn_009bb500(c); return true;
    case 0x9bb505: fn_009bb505(c); return true;
    case 0x9bb510: fn_009bb510(c); return true;
    case 0x9bb515: fn_009bb515(c); return true;
    case 0x9bb520: fn_009bb520(c); return true;
    case 0x9bb525: fn_009bb525(c); return true;
    case 0x9bb530: fn_009bb530(c); return true;
    case 0x9bb535: fn_009bb535(c); return true;
    case 0x9bb540: fn_009bb540(c); return true;
    case 0x9bb545: fn_009bb545(c); return true;
    case 0x9bb550: fn_009bb550(c); return true;
    case 0x9bb555: fn_009bb555(c); return true;
    case 0x9bb560: fn_009bb560(c); return true;
    case 0x9bb565: fn_009bb565(c); return true;
    case 0x9bb570: fn_009bb570(c); return true;
    case 0x9bb575: fn_009bb575(c); return true;
    case 0x9bb580: fn_009bb580(c); return true;
    case 0x9bb585: fn_009bb585(c); return true;
    case 0x9bb590: fn_009bb590(c); return true;
    case 0x9bb595: fn_009bb595(c); return true;
    case 0x9bb5a0: fn_009bb5a0(c); return true;
    case 0x9bb5a5: fn_009bb5a5(c); return true;
    case 0x9bb5b0: fn_009bb5b0(c); return true;
    case 0x9bb5b5: fn_009bb5b5(c); return true;
    case 0x9bb5c0: fn_009bb5c0(c); return true;
    case 0x9bb5c5: fn_009bb5c5(c); return true;
    case 0x9bb5d0: fn_009bb5d0(c); return true;
    case 0x9bb5d5: fn_009bb5d5(c); return true;
    case 0x9bb5e0: fn_009bb5e0(c); return true;
    case 0x9bb5e5: fn_009bb5e5(c); return true;
    case 0x9bb5f0: fn_009bb5f0(c); return true;
    case 0x9bb5f5: fn_009bb5f5(c); return true;
    case 0x9bb600: fn_009bb600(c); return true;
    case 0x9bb605: fn_009bb605(c); return true;
    case 0x9bb610: fn_009bb610(c); return true;
    case 0x9bb615: fn_009bb615(c); return true;
    case 0x9bb620: fn_009bb620(c); return true;
    case 0x9bb625: fn_009bb625(c); return true;
    case 0x9bb630: fn_009bb630(c); return true;
    case 0x9bb635: fn_009bb635(c); return true;
    case 0x9bb640: fn_009bb640(c); return true;
    case 0x9bb645: fn_009bb645(c); return true;
    case 0x9bb650: fn_009bb650(c); return true;
    case 0x9bb660: fn_009bb660(c); return true;
    case 0x9bb674: fn_009bb674(c); return true;
    case 0x9bb67e: fn_009bb67e(c); return true;
    case 0x9bb680: fn_009bb680(c); return true;
    case 0x9bb694: fn_009bb694(c); return true;
    case 0x9bb69e: fn_009bb69e(c); return true;
    case 0x9bb6a0: fn_009bb6a0(c); return true;
    case 0x9bb6b4: fn_009bb6b4(c); return true;
    case 0x9bb6be: fn_009bb6be(c); return true;
    case 0x9bb6c0: fn_009bb6c0(c); return true;
    case 0x9bb6d4: fn_009bb6d4(c); return true;
    case 0x9bb6de: fn_009bb6de(c); return true;
    case 0x9bb6e0: fn_009bb6e0(c); return true;
    case 0x9bb6f4: fn_009bb6f4(c); return true;
    case 0x9bb6fe: fn_009bb6fe(c); return true;
    case 0x9bb700: fn_009bb700(c); return true;
    case 0x9bb714: fn_009bb714(c); return true;
    case 0x9bb71e: fn_009bb71e(c); return true;
    case 0x9bb720: fn_009bb720(c); return true;
    case 0x9bb725: fn_009bb725(c); return true;
    case 0x9bb730: fn_009bb730(c); return true;
    case 0x9bb735: fn_009bb735(c); return true;
    case 0x9bb740: fn_009bb740(c); return true;
    case 0x9bb745: fn_009bb745(c); return true;
    case 0x9bb750: fn_009bb750(c); return true;
    case 0x9bb755: fn_009bb755(c); return true;
    case 0x9bb760: fn_009bb760(c); return true;
    case 0x9bb765: fn_009bb765(c); return true;
    case 0x9bb770: fn_009bb770(c); return true;
    case 0x9bb775: fn_009bb775(c); return true;
    case 0x9bb780: fn_009bb780(c); return true;
    case 0x9bb785: fn_009bb785(c); return true;
    case 0x9bb790: fn_009bb790(c); return true;
    case 0x9bb795: fn_009bb795(c); return true;
    case 0x9bb7a0: fn_009bb7a0(c); return true;
    case 0x9bb7a5: fn_009bb7a5(c); return true;
    case 0x9bb7b0: fn_009bb7b0(c); return true;
    case 0x9bb7b5: fn_009bb7b5(c); return true;
    case 0x9bb7c0: fn_009bb7c0(c); return true;
    case 0x9bb7c5: fn_009bb7c5(c); return true;
    case 0x9bb7d0: fn_009bb7d0(c); return true;
    case 0x9bb7d5: fn_009bb7d5(c); return true;
    case 0x9bb7e0: fn_009bb7e0(c); return true;
    case 0x9bb7e5: fn_009bb7e5(c); return true;
    case 0x9bb7f0: fn_009bb7f0(c); return true;
    case 0x9bb7f5: fn_009bb7f5(c); return true;
    case 0x9bb800: fn_009bb800(c); return true;
    case 0x9bb805: fn_009bb805(c); return true;
    case 0x9bb810: fn_009bb810(c); return true;
    case 0x9bb815: fn_009bb815(c); return true;
    case 0x9bb820: fn_009bb820(c); return true;
    case 0x9bb825: fn_009bb825(c); return true;
    case 0x9bb830: fn_009bb830(c); return true;
    case 0x9bb835: fn_009bb835(c); return true;
    case 0x9bb840: fn_009bb840(c); return true;
    case 0x9bb845: fn_009bb845(c); return true;
    case 0x9bb850: fn_009bb850(c); return true;
    case 0x9bb855: fn_009bb855(c); return true;
    case 0x9bb860: fn_009bb860(c); return true;
    case 0x9bb865: fn_009bb865(c); return true;
    case 0x9bb870: fn_009bb870(c); return true;
    case 0x9bb880: fn_009bb880(c); return true;
    case 0x9bb894: fn_009bb894(c); return true;
    case 0x9bb89e: fn_009bb89e(c); return true;
    case 0x9bb8a0: fn_009bb8a0(c); return true;
    case 0x9bb8a5: fn_009bb8a5(c); return true;
    case 0x9bb8b0: fn_009bb8b0(c); return true;
    case 0x9bb8b5: fn_009bb8b5(c); return true;
    case 0x9bb8c0: fn_009bb8c0(c); return true;
    case 0x9bb8c5: fn_009bb8c5(c); return true;
    case 0x9bb8d0: fn_009bb8d0(c); return true;
    case 0x9bb8d5: fn_009bb8d5(c); return true;
    case 0x9bb8e0: fn_009bb8e0(c); return true;
    case 0x9bb8e5: fn_009bb8e5(c); return true;
    case 0x9bb8f0: fn_009bb8f0(c); return true;
    case 0x9bb8f5: fn_009bb8f5(c); return true;
    case 0x9bb900: fn_009bb900(c); return true;
    case 0x9bb905: fn_009bb905(c); return true;
    case 0x9bb910: fn_009bb910(c); return true;
    case 0x9bb915: fn_009bb915(c); return true;
    case 0x9bb920: fn_009bb920(c); return true;
    case 0x9bb925: fn_009bb925(c); return true;
    case 0x9bb930: fn_009bb930(c); return true;
    case 0x9bb935: fn_009bb935(c); return true;
    case 0x9bb940: fn_009bb940(c); return true;
    case 0x9bb945: fn_009bb945(c); return true;
    case 0x9bb950: fn_009bb950(c); return true;
    case 0x9bb955: fn_009bb955(c); return true;
    case 0x9bb960: fn_009bb960(c); return true;
    case 0x9bb965: fn_009bb965(c); return true;
    case 0x9bb970: fn_009bb970(c); return true;
    case 0x9bb975: fn_009bb975(c); return true;
    case 0x9bb980: fn_009bb980(c); return true;
    case 0x9bb985: fn_009bb985(c); return true;
    case 0x9bb990: fn_009bb990(c); return true;
    case 0x9bb995: fn_009bb995(c); return true;
    case 0x9bb9a0: fn_009bb9a0(c); return true;
    case 0x9bb9a5: fn_009bb9a5(c); return true;
    case 0x9bb9b0: fn_009bb9b0(c); return true;
    case 0x9bb9b5: fn_009bb9b5(c); return true;
    case 0x9bb9c0: fn_009bb9c0(c); return true;
    case 0x9bb9c5: fn_009bb9c5(c); return true;
    case 0x9bb9d0: fn_009bb9d0(c); return true;
    case 0x9bb9d5: fn_009bb9d5(c); return true;
    case 0x9bb9e0: fn_009bb9e0(c); return true;
    case 0x9bb9e5: fn_009bb9e5(c); return true;
    case 0x9bb9f0: fn_009bb9f0(c); return true;
    case 0x9bba00: fn_009bba00(c); return true;
    case 0x9bba05: fn_009bba05(c); return true;
    case 0x9bba10: fn_009bba10(c); return true;
    case 0x9bba15: fn_009bba15(c); return true;
    case 0x9bba20: fn_009bba20(c); return true;
    case 0x9bba25: fn_009bba25(c); return true;
    case 0x9bba30: fn_009bba30(c); return true;
    case 0x9bba35: fn_009bba35(c); return true;
    case 0x9bba40: fn_009bba40(c); return true;
    case 0x9bba45: fn_009bba45(c); return true;
    case 0x9bba50: fn_009bba50(c); return true;
    case 0x9bba55: fn_009bba55(c); return true;
    case 0x9bba60: fn_009bba60(c); return true;
    case 0x9bba65: fn_009bba65(c); return true;
    case 0x9bba70: fn_009bba70(c); return true;
    case 0x9bba75: fn_009bba75(c); return true;
    case 0x9bba80: fn_009bba80(c); return true;
    case 0x9bba85: fn_009bba85(c); return true;
    case 0x9bba90: fn_009bba90(c); return true;
    case 0x9bba95: fn_009bba95(c); return true;
    case 0x9bbaa0: fn_009bbaa0(c); return true;
    case 0x9bbaa5: fn_009bbaa5(c); return true;
    case 0x9bbab0: fn_009bbab0(c); return true;
    case 0x9bbab5: fn_009bbab5(c); return true;
    case 0x9bbac0: fn_009bbac0(c); return true;
    case 0x9bbac5: fn_009bbac5(c); return true;
    case 0x9bbad0: fn_009bbad0(c); return true;
    case 0x9bbad5: fn_009bbad5(c); return true;
    case 0x9bbae0: fn_009bbae0(c); return true;
    case 0x9bbae5: fn_009bbae5(c); return true;
    case 0x9bbaf0: fn_009bbaf0(c); return true;
    case 0x9bbaf5: fn_009bbaf5(c); return true;
    case 0x9bbb00: fn_009bbb00(c); return true;
    case 0x9bbb05: fn_009bbb05(c); return true;
    case 0x9bbb10: fn_009bbb10(c); return true;
    case 0x9bbb15: fn_009bbb15(c); return true;
    case 0x9bbb20: fn_009bbb20(c); return true;
    case 0x9bbb25: fn_009bbb25(c); return true;
    case 0x9bbb30: fn_009bbb30(c); return true;
    case 0x9bbb35: fn_009bbb35(c); return true;
    case 0x9bbb40: fn_009bbb40(c); return true;
    case 0x9bbb45: fn_009bbb45(c); return true;
    case 0x9bbb50: fn_009bbb50(c); return true;
    case 0x9bbb60: fn_009bbb60(c); return true;
    case 0x9bbb65: fn_009bbb65(c); return true;
    case 0x9bbb70: fn_009bbb70(c); return true;
    case 0x9bbb75: fn_009bbb75(c); return true;
    case 0x9bbb80: fn_009bbb80(c); return true;
    case 0x9bbb85: fn_009bbb85(c); return true;
    case 0x9bbb90: fn_009bbb90(c); return true;
    case 0x9bbb95: fn_009bbb95(c); return true;
    case 0x9bbba0: fn_009bbba0(c); return true;
    case 0x9bbba5: fn_009bbba5(c); return true;
    case 0x9bbbb0: fn_009bbbb0(c); return true;
    case 0x9bbbb5: fn_009bbbb5(c); return true;
    case 0x9bbbc0: fn_009bbbc0(c); return true;
    case 0x9bbbc5: fn_009bbbc5(c); return true;
    case 0x9bbbd0: fn_009bbbd0(c); return true;
    case 0x9bbbd5: fn_009bbbd5(c); return true;
    case 0x9bbbe0: fn_009bbbe0(c); return true;
    case 0x9bbbe5: fn_009bbbe5(c); return true;
    case 0x9bbbf0: fn_009bbbf0(c); return true;
    case 0x9bbbf5: fn_009bbbf5(c); return true;
    case 0x9bbc00: fn_009bbc00(c); return true;
    case 0x9bbc05: fn_009bbc05(c); return true;
    case 0x9bbc10: fn_009bbc10(c); return true;
    case 0x9bbc15: fn_009bbc15(c); return true;
    case 0x9bbc20: fn_009bbc20(c); return true;
    case 0x9bbc25: fn_009bbc25(c); return true;
    case 0x9bbc30: fn_009bbc30(c); return true;
    case 0x9bbc35: fn_009bbc35(c); return true;
    case 0x9bbc40: fn_009bbc40(c); return true;
    case 0x9bbc45: fn_009bbc45(c); return true;
    case 0x9bbc50: fn_009bbc50(c); return true;
    case 0x9bbc55: fn_009bbc55(c); return true;
    case 0x9bbc60: fn_009bbc60(c); return true;
    case 0x9bbc65: fn_009bbc65(c); return true;
    case 0x9bbc70: fn_009bbc70(c); return true;
    case 0x9bbc75: fn_009bbc75(c); return true;
    case 0x9bbc80: fn_009bbc80(c); return true;
    case 0x9bbc85: fn_009bbc85(c); return true;
    case 0x9bbc90: fn_009bbc90(c); return true;
    case 0x9bbc95: fn_009bbc95(c); return true;
    case 0x9bbca0: fn_009bbca0(c); return true;
    case 0x9bbca5: fn_009bbca5(c); return true;
    case 0x9bbcb0: fn_009bbcb0(c); return true;
    case 0x9bbcc0: fn_009bbcc0(c); return true;
    case 0x9bbcc5: fn_009bbcc5(c); return true;
    case 0x9bbcd0: fn_009bbcd0(c); return true;
    case 0x9bbcd5: fn_009bbcd5(c); return true;
    case 0x9bbce0: fn_009bbce0(c); return true;
    case 0x9bbce5: fn_009bbce5(c); return true;
    case 0x9bbcf0: fn_009bbcf0(c); return true;
    case 0x9bbcf5: fn_009bbcf5(c); return true;
    case 0x9bbd00: fn_009bbd00(c); return true;
    case 0x9bbd05: fn_009bbd05(c); return true;
    case 0x9bbd10: fn_009bbd10(c); return true;
    case 0x9bbd15: fn_009bbd15(c); return true;
    case 0x9bbd20: fn_009bbd20(c); return true;
    case 0x9bbd25: fn_009bbd25(c); return true;
    case 0x9bbd30: fn_009bbd30(c); return true;
    case 0x9bbd35: fn_009bbd35(c); return true;
    case 0x9bbd40: fn_009bbd40(c); return true;
    case 0x9bbd45: fn_009bbd45(c); return true;
    case 0x9bbd50: fn_009bbd50(c); return true;
    case 0x9bbd55: fn_009bbd55(c); return true;
    case 0x9bbd60: fn_009bbd60(c); return true;
    case 0x9bbd65: fn_009bbd65(c); return true;
    case 0x9bbd70: fn_009bbd70(c); return true;
    case 0x9bbd75: fn_009bbd75(c); return true;
    case 0x9bbd80: fn_009bbd80(c); return true;
    case 0x9bbd85: fn_009bbd85(c); return true;
    case 0x9bbd90: fn_009bbd90(c); return true;
    case 0x9bbd95: fn_009bbd95(c); return true;
    case 0x9bbda0: fn_009bbda0(c); return true;
    case 0x9bbda5: fn_009bbda5(c); return true;
    case 0x9bbdb0: fn_009bbdb0(c); return true;
    case 0x9bbdb5: fn_009bbdb5(c); return true;
    case 0x9bbdc0: fn_009bbdc0(c); return true;
    case 0x9bbdc5: fn_009bbdc5(c); return true;
    case 0x9bbdd0: fn_009bbdd0(c); return true;
    case 0x9bbdd5: fn_009bbdd5(c); return true;
    case 0x9bbde0: fn_009bbde0(c); return true;
    case 0x9bbde5: fn_009bbde5(c); return true;
    case 0x9bbdf0: fn_009bbdf0(c); return true;
    case 0x9bbdf5: fn_009bbdf5(c); return true;
    case 0x9bbe00: fn_009bbe00(c); return true;
    case 0x9bbe05: fn_009bbe05(c); return true;
    case 0x9bbe10: fn_009bbe10(c); return true;
    case 0x9bbe20: fn_009bbe20(c); return true;
    case 0x9bbe34: fn_009bbe34(c); return true;
    case 0x9bbe3e: fn_009bbe3e(c); return true;
    case 0x9bbe40: fn_009bbe40(c); return true;
    case 0x9bbe54: fn_009bbe54(c); return true;
    case 0x9bbe5e: fn_009bbe5e(c); return true;
    case 0x9bbe60: fn_009bbe60(c); return true;
    case 0x9bbe65: fn_009bbe65(c); return true;
    case 0x9bbe70: fn_009bbe70(c); return true;
    case 0x9bbe75: fn_009bbe75(c); return true;
    case 0x9bbe80: fn_009bbe80(c); return true;
    case 0x9bbe85: fn_009bbe85(c); return true;
    case 0x9bbe90: fn_009bbe90(c); return true;
    case 0x9bbe95: fn_009bbe95(c); return true;
    case 0x9bbea0: fn_009bbea0(c); return true;
    case 0x9bbea5: fn_009bbea5(c); return true;
    case 0x9bbeb0: fn_009bbeb0(c); return true;
    case 0x9bbeb5: fn_009bbeb5(c); return true;
    case 0x9bbec0: fn_009bbec0(c); return true;
    case 0x9bbec5: fn_009bbec5(c); return true;
    case 0x9bbed0: fn_009bbed0(c); return true;
    case 0x9bbed5: fn_009bbed5(c); return true;
    case 0x9bbee0: fn_009bbee0(c); return true;
    case 0x9bbee5: fn_009bbee5(c); return true;
    case 0x9bbef0: fn_009bbef0(c); return true;
    case 0x9bbef5: fn_009bbef5(c); return true;
    case 0x9bbf00: fn_009bbf00(c); return true;
    case 0x9bbf05: fn_009bbf05(c); return true;
    case 0x9bbf10: fn_009bbf10(c); return true;
    case 0x9bbf15: fn_009bbf15(c); return true;
    case 0x9bbf20: fn_009bbf20(c); return true;
    case 0x9bbf25: fn_009bbf25(c); return true;
    case 0x9bbf30: fn_009bbf30(c); return true;
    case 0x9bbf35: fn_009bbf35(c); return true;
    case 0x9bbf40: fn_009bbf40(c); return true;
    case 0x9bbf45: fn_009bbf45(c); return true;
    case 0x9bbf50: fn_009bbf50(c); return true;
    case 0x9bbf55: fn_009bbf55(c); return true;
    case 0x9bbf60: fn_009bbf60(c); return true;
    case 0x9bbf65: fn_009bbf65(c); return true;
    case 0x9bbf70: fn_009bbf70(c); return true;
    case 0x9bbf75: fn_009bbf75(c); return true;
    case 0x9bbf80: fn_009bbf80(c); return true;
    case 0x9bbf85: fn_009bbf85(c); return true;
    case 0x9bbf90: fn_009bbf90(c); return true;
    case 0x9bbf95: fn_009bbf95(c); return true;
    case 0x9bbfa0: fn_009bbfa0(c); return true;
    case 0x9bbfa5: fn_009bbfa5(c); return true;
    case 0x9bbfb0: fn_009bbfb0(c); return true;
    case 0x9bbfc0: fn_009bbfc0(c); return true;
    case 0x9bbfe8: fn_009bbfe8(c); return true;
    case 0x9bc010: fn_009bc010(c); return true;
    case 0x9bc039: fn_009bc039(c); return true;
    case 0x9bc062: fn_009bc062(c); return true;
    case 0x9bc08b: fn_009bc08b(c); return true;
    case 0x9bc0b4: fn_009bc0b4(c); return true;
    case 0x9bc0dd: fn_009bc0dd(c); return true;
    case 0x9bc106: fn_009bc106(c); return true;
    case 0x9bc12f: fn_009bc12f(c); return true;
    case 0x9bc158: fn_009bc158(c); return true;
    case 0x9bc181: fn_009bc181(c); return true;
    case 0x9bc1aa: fn_009bc1aa(c); return true;
    case 0x9bc1b4: fn_009bc1b4(c); return true;
    case 0x9bc1d0: fn_009bc1d0(c); return true;
    case 0x9bc1d5: fn_009bc1d5(c); return true;
    case 0x9bc1e0: fn_009bc1e0(c); return true;
    case 0x9bc1e5: fn_009bc1e5(c); return true;
    case 0x9bc1f0: fn_009bc1f0(c); return true;
    case 0x9bc1f5: fn_009bc1f5(c); return true;
    case 0x9bc200: fn_009bc200(c); return true;
    case 0x9bc205: fn_009bc205(c); return true;
    case 0x9bc210: fn_009bc210(c); return true;
    case 0x9bc215: fn_009bc215(c); return true;
    case 0x9bc220: fn_009bc220(c); return true;
    case 0x9bc225: fn_009bc225(c); return true;
    case 0x9bc230: fn_009bc230(c); return true;
    case 0x9bc235: fn_009bc235(c); return true;
    case 0x9bc240: fn_009bc240(c); return true;
    case 0x9bc245: fn_009bc245(c); return true;
    case 0x9bc250: fn_009bc250(c); return true;
    case 0x9bc255: fn_009bc255(c); return true;
    case 0x9bc260: fn_009bc260(c); return true;
    case 0x9bc265: fn_009bc265(c); return true;
    case 0x9bc270: fn_009bc270(c); return true;
    case 0x9bc275: fn_009bc275(c); return true;
    case 0x9bc280: fn_009bc280(c); return true;
    case 0x9bc285: fn_009bc285(c); return true;
    case 0x9bc290: fn_009bc290(c); return true;
    case 0x9bc295: fn_009bc295(c); return true;
    case 0x9bc2a0: fn_009bc2a0(c); return true;
    case 0x9bc2a5: fn_009bc2a5(c); return true;
    case 0x9bc2b0: fn_009bc2b0(c); return true;
    case 0x9bc2b5: fn_009bc2b5(c); return true;
    case 0x9bc2c0: fn_009bc2c0(c); return true;
    case 0x9bc2c5: fn_009bc2c5(c); return true;
    case 0x9bc2d0: fn_009bc2d0(c); return true;
    case 0x9bc2d5: fn_009bc2d5(c); return true;
    case 0x9bc2e0: fn_009bc2e0(c); return true;
    case 0x9bc2e5: fn_009bc2e5(c); return true;
    case 0x9bc2f0: fn_009bc2f0(c); return true;
    case 0x9bc2f5: fn_009bc2f5(c); return true;
    case 0x9bc300: fn_009bc300(c); return true;
    case 0x9bc305: fn_009bc305(c); return true;
    case 0x9bc310: fn_009bc310(c); return true;
    case 0x9bc315: fn_009bc315(c); return true;
    case 0x9bc320: fn_009bc320(c); return true;
    case 0x9bc330: fn_009bc330(c); return true;
    case 0x9bc344: fn_009bc344(c); return true;
    case 0x9bc34e: fn_009bc34e(c); return true;
    case 0x9bc350: fn_009bc350(c); return true;
    case 0x9bc355: fn_009bc355(c); return true;
    case 0x9bc360: fn_009bc360(c); return true;
    case 0x9bc365: fn_009bc365(c); return true;
    case 0x9bc370: fn_009bc370(c); return true;
    case 0x9bc375: fn_009bc375(c); return true;
    case 0x9bc380: fn_009bc380(c); return true;
    case 0x9bc385: fn_009bc385(c); return true;
    case 0x9bc390: fn_009bc390(c); return true;
    case 0x9bc395: fn_009bc395(c); return true;
    case 0x9bc3a0: fn_009bc3a0(c); return true;
    case 0x9bc3a5: fn_009bc3a5(c); return true;
    case 0x9bc3b0: fn_009bc3b0(c); return true;
    case 0x9bc3b5: fn_009bc3b5(c); return true;
    case 0x9bc3c0: fn_009bc3c0(c); return true;
    case 0x9bc3c5: fn_009bc3c5(c); return true;
    case 0x9bc3d0: fn_009bc3d0(c); return true;
    case 0x9bc3d5: fn_009bc3d5(c); return true;
    case 0x9bc3e0: fn_009bc3e0(c); return true;
    case 0x9bc3e5: fn_009bc3e5(c); return true;
    case 0x9bc3f0: fn_009bc3f0(c); return true;
    case 0x9bc3f5: fn_009bc3f5(c); return true;
    case 0x9bc400: fn_009bc400(c); return true;
    case 0x9bc405: fn_009bc405(c); return true;
    case 0x9bc410: fn_009bc410(c); return true;
    case 0x9bc415: fn_009bc415(c); return true;
    case 0x9bc420: fn_009bc420(c); return true;
    case 0x9bc425: fn_009bc425(c); return true;
    case 0x9bc430: fn_009bc430(c); return true;
    case 0x9bc435: fn_009bc435(c); return true;
    case 0x9bc440: fn_009bc440(c); return true;
    case 0x9bc445: fn_009bc445(c); return true;
    case 0x9bc450: fn_009bc450(c); return true;
    case 0x9bc455: fn_009bc455(c); return true;
    case 0x9bc460: fn_009bc460(c); return true;
    case 0x9bc465: fn_009bc465(c); return true;
    case 0x9bc470: fn_009bc470(c); return true;
    case 0x9bc475: fn_009bc475(c); return true;
    case 0x9bc480: fn_009bc480(c); return true;
    case 0x9bc485: fn_009bc485(c); return true;
    case 0x9bc490: fn_009bc490(c); return true;
    case 0x9bc495: fn_009bc495(c); return true;
    case 0x9bc4a0: fn_009bc4a0(c); return true;
    case 0x9bc4b0: fn_009bc4b0(c); return true;
    case 0x9bc4b5: fn_009bc4b5(c); return true;
    case 0x9bc4c0: fn_009bc4c0(c); return true;
    case 0x9bc4c5: fn_009bc4c5(c); return true;
    case 0x9bc4d0: fn_009bc4d0(c); return true;
    case 0x9bc4d5: fn_009bc4d5(c); return true;
    case 0x9bc4e0: fn_009bc4e0(c); return true;
    case 0x9bc4e5: fn_009bc4e5(c); return true;
    case 0x9bc4f0: fn_009bc4f0(c); return true;
    case 0x9bc4f5: fn_009bc4f5(c); return true;
    case 0x9bc500: fn_009bc500(c); return true;
    case 0x9bc505: fn_009bc505(c); return true;
    case 0x9bc510: fn_009bc510(c); return true;
    case 0x9bc515: fn_009bc515(c); return true;
    case 0x9bc520: fn_009bc520(c); return true;
    case 0x9bc525: fn_009bc525(c); return true;
    case 0x9bc530: fn_009bc530(c); return true;
    case 0x9bc535: fn_009bc535(c); return true;
    case 0x9bc540: fn_009bc540(c); return true;
    case 0x9bc545: fn_009bc545(c); return true;
    case 0x9bc550: fn_009bc550(c); return true;
    case 0x9bc555: fn_009bc555(c); return true;
    case 0x9bc560: fn_009bc560(c); return true;
    case 0x9bc565: fn_009bc565(c); return true;
    case 0x9bc570: fn_009bc570(c); return true;
    case 0x9bc575: fn_009bc575(c); return true;
    case 0x9bc580: fn_009bc580(c); return true;
    case 0x9bc585: fn_009bc585(c); return true;
    case 0x9bc590: fn_009bc590(c); return true;
    case 0x9bc595: fn_009bc595(c); return true;
    case 0x9bc5a0: fn_009bc5a0(c); return true;
    case 0x9bc5a5: fn_009bc5a5(c); return true;
    case 0x9bc5b0: fn_009bc5b0(c); return true;
    case 0x9bc5b5: fn_009bc5b5(c); return true;
    case 0x9bc5c0: fn_009bc5c0(c); return true;
    case 0x9bc5c5: fn_009bc5c5(c); return true;
    case 0x9bc5d0: fn_009bc5d0(c); return true;
    case 0x9bc5d5: fn_009bc5d5(c); return true;
    case 0x9bc5e0: fn_009bc5e0(c); return true;
    case 0x9bc5e5: fn_009bc5e5(c); return true;
    case 0x9bc5f0: fn_009bc5f0(c); return true;
    case 0x9bc5f5: fn_009bc5f5(c); return true;
    case 0x9bc600: fn_009bc600(c); return true;
    case 0x9bc610: fn_009bc610(c); return true;
    case 0x9bc615: fn_009bc615(c); return true;
    case 0x9bc620: fn_009bc620(c); return true;
    case 0x9bc625: fn_009bc625(c); return true;
    case 0x9bc630: fn_009bc630(c); return true;
    case 0x9bc635: fn_009bc635(c); return true;
    case 0x9bc640: fn_009bc640(c); return true;
    case 0x9bc645: fn_009bc645(c); return true;
    case 0x9bc650: fn_009bc650(c); return true;
    case 0x9bc655: fn_009bc655(c); return true;
    case 0x9bc660: fn_009bc660(c); return true;
    case 0x9bc665: fn_009bc665(c); return true;
    case 0x9bc670: fn_009bc670(c); return true;
    case 0x9bc675: fn_009bc675(c); return true;
    case 0x9bc680: fn_009bc680(c); return true;
    case 0x9bc685: fn_009bc685(c); return true;
    case 0x9bc690: fn_009bc690(c); return true;
    case 0x9bc695: fn_009bc695(c); return true;
    case 0x9bc6a0: fn_009bc6a0(c); return true;
    case 0x9bc6a5: fn_009bc6a5(c); return true;
    case 0x9bc6b0: fn_009bc6b0(c); return true;
    case 0x9bc6b5: fn_009bc6b5(c); return true;
    case 0x9bc6c0: fn_009bc6c0(c); return true;
    case 0x9bc6c5: fn_009bc6c5(c); return true;
    case 0x9bc6d0: fn_009bc6d0(c); return true;
    case 0x9bc6d5: fn_009bc6d5(c); return true;
    case 0x9bc6e0: fn_009bc6e0(c); return true;
    case 0x9bc6e5: fn_009bc6e5(c); return true;
    case 0x9bc6f0: fn_009bc6f0(c); return true;
    case 0x9bc6f5: fn_009bc6f5(c); return true;
    case 0x9bc700: fn_009bc700(c); return true;
    case 0x9bc705: fn_009bc705(c); return true;
    case 0x9bc710: fn_009bc710(c); return true;
    case 0x9bc715: fn_009bc715(c); return true;
    case 0x9bc720: fn_009bc720(c); return true;
    case 0x9bc725: fn_009bc725(c); return true;
    case 0x9bc730: fn_009bc730(c); return true;
    case 0x9bc735: fn_009bc735(c); return true;
    case 0x9bc740: fn_009bc740(c); return true;
    case 0x9bc745: fn_009bc745(c); return true;
    case 0x9bc750: fn_009bc750(c); return true;
    case 0x9bc755: fn_009bc755(c); return true;
    case 0x9bc760: fn_009bc760(c); return true;
    case 0x9bc770: fn_009bc770(c); return true;
    case 0x9bc781: fn_009bc781(c); return true;
    case 0x9bc78b: fn_009bc78b(c); return true;
    case 0x9bc790: fn_009bc790(c); return true;
    case 0x9bc7a4: fn_009bc7a4(c); return true;
    case 0x9bc7ae: fn_009bc7ae(c); return true;
    case 0x9bc7b0: fn_009bc7b0(c); return true;
    case 0x9bc7c4: fn_009bc7c4(c); return true;
    case 0x9bc7ce: fn_009bc7ce(c); return true;
    case 0x9bc7d0: fn_009bc7d0(c); return true;
    case 0x9bc7e4: fn_009bc7e4(c); return true;
    case 0x9bc7ee: fn_009bc7ee(c); return true;
    case 0x9bc7f0: fn_009bc7f0(c); return true;
    case 0x9bc804: fn_009bc804(c); return true;
    case 0x9bc80e: fn_009bc80e(c); return true;
    case 0x9bc810: fn_009bc810(c); return true;
    case 0x9bc824: fn_009bc824(c); return true;
    case 0x9bc82e: fn_009bc82e(c); return true;
    case 0x9bc830: fn_009bc830(c); return true;
    case 0x9bc844: fn_009bc844(c); return true;
    case 0x9bc84e: fn_009bc84e(c); return true;
    case 0x9bc850: fn_009bc850(c); return true;
    case 0x9bc861: fn_009bc861(c); return true;
    case 0x9bc86b: fn_009bc86b(c); return true;
    case 0x9bc870: fn_009bc870(c); return true;
    case 0x9bc881: fn_009bc881(c); return true;
    case 0x9bc88b: fn_009bc88b(c); return true;
    case 0x9bc890: fn_009bc890(c); return true;
    case 0x9bc895: fn_009bc895(c); return true;
    case 0x9bc8a0: fn_009bc8a0(c); return true;
    case 0x9bc8a5: fn_009bc8a5(c); return true;
    case 0x9bc8b0: fn_009bc8b0(c); return true;
    case 0x9bc8b5: fn_009bc8b5(c); return true;
    case 0x9bc8c0: fn_009bc8c0(c); return true;
    case 0x9bc8c5: fn_009bc8c5(c); return true;
    case 0x9bc8d0: fn_009bc8d0(c); return true;
    case 0x9bc8d5: fn_009bc8d5(c); return true;
    case 0x9bc8e0: fn_009bc8e0(c); return true;
    case 0x9bc8e5: fn_009bc8e5(c); return true;
    case 0x9bc8f0: fn_009bc8f0(c); return true;
    case 0x9bc8f5: fn_009bc8f5(c); return true;
    case 0x9bc900: fn_009bc900(c); return true;
    case 0x9bc905: fn_009bc905(c); return true;
    case 0x9bc910: fn_009bc910(c); return true;
    case 0x9bc915: fn_009bc915(c); return true;
    case 0x9bc920: fn_009bc920(c); return true;
    case 0x9bc925: fn_009bc925(c); return true;
    case 0x9bc930: fn_009bc930(c); return true;
    case 0x9bc935: fn_009bc935(c); return true;
    case 0x9bc940: fn_009bc940(c); return true;
    case 0x9bc945: fn_009bc945(c); return true;
    case 0x9bc950: fn_009bc950(c); return true;
    case 0x9bc955: fn_009bc955(c); return true;
    case 0x9bc960: fn_009bc960(c); return true;
    case 0x9bc965: fn_009bc965(c); return true;
    case 0x9bc970: fn_009bc970(c); return true;
    case 0x9bc975: fn_009bc975(c); return true;
    case 0x9bc980: fn_009bc980(c); return true;
    case 0x9bc985: fn_009bc985(c); return true;
    case 0x9bc990: fn_009bc990(c); return true;
    case 0x9bc995: fn_009bc995(c); return true;
    case 0x9bc9a0: fn_009bc9a0(c); return true;
    case 0x9bc9a5: fn_009bc9a5(c); return true;
    case 0x9bc9b0: fn_009bc9b0(c); return true;
    case 0x9bc9b5: fn_009bc9b5(c); return true;
    case 0x9bc9c0: fn_009bc9c0(c); return true;
    case 0x9bc9c5: fn_009bc9c5(c); return true;
    case 0x9bc9d0: fn_009bc9d0(c); return true;
    case 0x9bc9d5: fn_009bc9d5(c); return true;
    case 0x9bc9e0: fn_009bc9e0(c); return true;
    case 0x9bc9f0: fn_009bc9f0(c); return true;
    case 0x9bc9f5: fn_009bc9f5(c); return true;
    case 0x9bca00: fn_009bca00(c); return true;
    case 0x9bca05: fn_009bca05(c); return true;
    case 0x9bca10: fn_009bca10(c); return true;
    case 0x9bca15: fn_009bca15(c); return true;
    case 0x9bca20: fn_009bca20(c); return true;
    case 0x9bca25: fn_009bca25(c); return true;
    case 0x9bca30: fn_009bca30(c); return true;
    case 0x9bca35: fn_009bca35(c); return true;
    case 0x9bca40: fn_009bca40(c); return true;
    case 0x9bca45: fn_009bca45(c); return true;
    case 0x9bca50: fn_009bca50(c); return true;
    case 0x9bca55: fn_009bca55(c); return true;
    case 0x9bca60: fn_009bca60(c); return true;
    case 0x9bca65: fn_009bca65(c); return true;
    case 0x9bca70: fn_009bca70(c); return true;
    case 0x9bca75: fn_009bca75(c); return true;
    case 0x9bca80: fn_009bca80(c); return true;
    case 0x9bca85: fn_009bca85(c); return true;
    case 0x9bca90: fn_009bca90(c); return true;
    case 0x9bca95: fn_009bca95(c); return true;
    case 0x9bcaa0: fn_009bcaa0(c); return true;
    case 0x9bcaa5: fn_009bcaa5(c); return true;
    case 0x9bcab0: fn_009bcab0(c); return true;
    case 0x9bcab5: fn_009bcab5(c); return true;
    case 0x9bcac0: fn_009bcac0(c); return true;
    case 0x9bcac5: fn_009bcac5(c); return true;
    case 0x9bcad0: fn_009bcad0(c); return true;
    case 0x9bcad5: fn_009bcad5(c); return true;
    case 0x9bcae0: fn_009bcae0(c); return true;
    case 0x9bcae5: fn_009bcae5(c); return true;
    case 0x9bcaf0: fn_009bcaf0(c); return true;
    case 0x9bcaf5: fn_009bcaf5(c); return true;
    case 0x9bcb00: fn_009bcb00(c); return true;
    case 0x9bcb05: fn_009bcb05(c); return true;
    case 0x9bcb10: fn_009bcb10(c); return true;
    case 0x9bcb15: fn_009bcb15(c); return true;
    case 0x9bcb20: fn_009bcb20(c); return true;
    case 0x9bcb25: fn_009bcb25(c); return true;
    case 0x9bcb30: fn_009bcb30(c); return true;
    case 0x9bcb35: fn_009bcb35(c); return true;
    case 0x9bcb40: fn_009bcb40(c); return true;
    case 0x9bcb50: fn_009bcb50(c); return true;
    case 0x9bcb55: fn_009bcb55(c); return true;
    case 0x9bcb60: fn_009bcb60(c); return true;
    case 0x9bcb65: fn_009bcb65(c); return true;
    case 0x9bcb70: fn_009bcb70(c); return true;
    case 0x9bcb75: fn_009bcb75(c); return true;
    case 0x9bcb80: fn_009bcb80(c); return true;
    case 0x9bcb85: fn_009bcb85(c); return true;
    case 0x9bcb90: fn_009bcb90(c); return true;
    case 0x9bcb95: fn_009bcb95(c); return true;
    case 0x9bcba0: fn_009bcba0(c); return true;
    case 0x9bcba5: fn_009bcba5(c); return true;
    case 0x9bcbb0: fn_009bcbb0(c); return true;
    case 0x9bcbb5: fn_009bcbb5(c); return true;
    case 0x9bcbc0: fn_009bcbc0(c); return true;
    case 0x9bcbc5: fn_009bcbc5(c); return true;
    case 0x9bcbd0: fn_009bcbd0(c); return true;
    case 0x9bcbd5: fn_009bcbd5(c); return true;
    case 0x9bcbe0: fn_009bcbe0(c); return true;
    case 0x9bcbe5: fn_009bcbe5(c); return true;
    case 0x9bcbf0: fn_009bcbf0(c); return true;
    case 0x9bcbf5: fn_009bcbf5(c); return true;
    case 0x9bcc00: fn_009bcc00(c); return true;
    case 0x9bcc05: fn_009bcc05(c); return true;
    case 0x9bcc10: fn_009bcc10(c); return true;
    case 0x9bcc15: fn_009bcc15(c); return true;
    case 0x9bcc20: fn_009bcc20(c); return true;
    case 0x9bcc25: fn_009bcc25(c); return true;
    case 0x9bcc30: fn_009bcc30(c); return true;
    case 0x9bcc35: fn_009bcc35(c); return true;
    case 0x9bcc40: fn_009bcc40(c); return true;
    case 0x9bcc45: fn_009bcc45(c); return true;
    case 0x9bcc50: fn_009bcc50(c); return true;
    case 0x9bcc55: fn_009bcc55(c); return true;
    case 0x9bcc60: fn_009bcc60(c); return true;
    case 0x9bcc65: fn_009bcc65(c); return true;
    case 0x9bcc70: fn_009bcc70(c); return true;
    case 0x9bcc75: fn_009bcc75(c); return true;
    case 0x9bcc80: fn_009bcc80(c); return true;
    case 0x9bcc85: fn_009bcc85(c); return true;
    case 0x9bcc90: fn_009bcc90(c); return true;
    case 0x9bcc95: fn_009bcc95(c); return true;
    case 0x9bcca0: fn_009bcca0(c); return true;
    case 0x9bccb0: fn_009bccb0(c); return true;
    case 0x9bccba: fn_009bccba(c); return true;
    case 0x9bccc4: fn_009bccc4(c); return true;
    case 0x9bccd0: fn_009bccd0(c); return true;
    case 0x9bccd5: fn_009bccd5(c); return true;
    case 0x9bcce0: fn_009bcce0(c); return true;
    case 0x9bcce5: fn_009bcce5(c); return true;
    case 0x9bccf0: fn_009bccf0(c); return true;
    case 0x9bccf5: fn_009bccf5(c); return true;
    case 0x9bcd00: fn_009bcd00(c); return true;
    case 0x9bcd05: fn_009bcd05(c); return true;
    case 0x9bcd10: fn_009bcd10(c); return true;
    case 0x9bcd15: fn_009bcd15(c); return true;
    case 0x9bcd20: fn_009bcd20(c); return true;
    case 0x9bcd25: fn_009bcd25(c); return true;
    case 0x9bcd30: fn_009bcd30(c); return true;
    case 0x9bcd35: fn_009bcd35(c); return true;
    case 0x9bcd40: fn_009bcd40(c); return true;
    case 0x9bcd45: fn_009bcd45(c); return true;
    case 0x9bcd50: fn_009bcd50(c); return true;
    case 0x9bcd55: fn_009bcd55(c); return true;
    case 0x9bcd60: fn_009bcd60(c); return true;
    case 0x9bcd65: fn_009bcd65(c); return true;
    case 0x9bcd70: fn_009bcd70(c); return true;
    case 0x9bcd75: fn_009bcd75(c); return true;
    case 0x9bcd80: fn_009bcd80(c); return true;
    case 0x9bcd85: fn_009bcd85(c); return true;
    case 0x9bcd90: fn_009bcd90(c); return true;
    case 0x9bcd95: fn_009bcd95(c); return true;
    case 0x9bcda0: fn_009bcda0(c); return true;
    case 0x9bcda5: fn_009bcda5(c); return true;
    case 0x9bcdb0: fn_009bcdb0(c); return true;
    case 0x9bcdb5: fn_009bcdb5(c); return true;
    case 0x9bcdc0: fn_009bcdc0(c); return true;
    case 0x9bcdc5: fn_009bcdc5(c); return true;
    case 0x9bcdd0: fn_009bcdd0(c); return true;
    case 0x9bcdd5: fn_009bcdd5(c); return true;
    case 0x9bcde0: fn_009bcde0(c); return true;
    case 0x9bcde5: fn_009bcde5(c); return true;
    case 0x9bcdf0: fn_009bcdf0(c); return true;
    case 0x9bcdf5: fn_009bcdf5(c); return true;
    case 0x9bce00: fn_009bce00(c); return true;
    case 0x9bce05: fn_009bce05(c); return true;
    case 0x9bce10: fn_009bce10(c); return true;
    case 0x9bce15: fn_009bce15(c); return true;
    case 0x9bce20: fn_009bce20(c); return true;
    case 0x9bce30: fn_009bce30(c); return true;
    case 0x9bce35: fn_009bce35(c); return true;
    case 0x9bce40: fn_009bce40(c); return true;
    case 0x9bce45: fn_009bce45(c); return true;
    case 0x9bce50: fn_009bce50(c); return true;
    case 0x9bce55: fn_009bce55(c); return true;
    case 0x9bce60: fn_009bce60(c); return true;
    case 0x9bce65: fn_009bce65(c); return true;
    case 0x9bce70: fn_009bce70(c); return true;
    case 0x9bce75: fn_009bce75(c); return true;
    case 0x9bce80: fn_009bce80(c); return true;
    case 0x9bce85: fn_009bce85(c); return true;
    case 0x9bce90: fn_009bce90(c); return true;
    case 0x9bce95: fn_009bce95(c); return true;
    case 0x9bcea0: fn_009bcea0(c); return true;
    case 0x9bcea5: fn_009bcea5(c); return true;
    case 0x9bceb0: fn_009bceb0(c); return true;
    case 0x9bceb5: fn_009bceb5(c); return true;
    case 0x9bcec0: fn_009bcec0(c); return true;
    case 0x9bcec5: fn_009bcec5(c); return true;
    case 0x9bced0: fn_009bced0(c); return true;
    case 0x9bced5: fn_009bced5(c); return true;
    case 0x9bcee0: fn_009bcee0(c); return true;
    case 0x9bcee5: fn_009bcee5(c); return true;
    case 0x9bcef0: fn_009bcef0(c); return true;
    case 0x9bcef5: fn_009bcef5(c); return true;
    case 0x9bcf00: fn_009bcf00(c); return true;
    case 0x9bcf05: fn_009bcf05(c); return true;
    case 0x9bcf10: fn_009bcf10(c); return true;
    case 0x9bcf15: fn_009bcf15(c); return true;
    case 0x9bcf20: fn_009bcf20(c); return true;
    case 0x9bcf25: fn_009bcf25(c); return true;
    case 0x9bcf30: fn_009bcf30(c); return true;
    case 0x9bcf35: fn_009bcf35(c); return true;
    case 0x9bcf40: fn_009bcf40(c); return true;
    case 0x9bcf45: fn_009bcf45(c); return true;
    case 0x9bcf50: fn_009bcf50(c); return true;
    case 0x9bcf55: fn_009bcf55(c); return true;
    case 0x9bcf60: fn_009bcf60(c); return true;
    case 0x9bcf65: fn_009bcf65(c); return true;
    case 0x9bcf70: fn_009bcf70(c); return true;
    case 0x9bcf75: fn_009bcf75(c); return true;
    case 0x9bcf80: fn_009bcf80(c); return true;
    case 0x9bcf90: fn_009bcf90(c); return true;
    case 0x9bcfa4: fn_009bcfa4(c); return true;
    case 0x9bcfae: fn_009bcfae(c); return true;
    case 0x9bcfb0: fn_009bcfb0(c); return true;
    case 0x9bcfc4: fn_009bcfc4(c); return true;
    case 0x9bcfce: fn_009bcfce(c); return true;
    case 0x9bcfd0: fn_009bcfd0(c); return true;
    case 0x9bcfd5: fn_009bcfd5(c); return true;
    case 0x9bcfe0: fn_009bcfe0(c); return true;
    case 0x9bcfe5: fn_009bcfe5(c); return true;
    case 0x9bcff0: fn_009bcff0(c); return true;
    case 0x9bcff5: fn_009bcff5(c); return true;
    case 0x9bd000: fn_009bd000(c); return true;
    case 0x9bd005: fn_009bd005(c); return true;
    case 0x9bd010: fn_009bd010(c); return true;
    case 0x9bd015: fn_009bd015(c); return true;
    case 0x9bd020: fn_009bd020(c); return true;
    case 0x9bd025: fn_009bd025(c); return true;
    case 0x9bd030: fn_009bd030(c); return true;
    case 0x9bd035: fn_009bd035(c); return true;
    case 0x9bd040: fn_009bd040(c); return true;
    case 0x9bd045: fn_009bd045(c); return true;
    case 0x9bd050: fn_009bd050(c); return true;
    case 0x9bd055: fn_009bd055(c); return true;
    case 0x9bd060: fn_009bd060(c); return true;
    case 0x9bd065: fn_009bd065(c); return true;
    case 0x9bd070: fn_009bd070(c); return true;
    case 0x9bd075: fn_009bd075(c); return true;
    case 0x9bd080: fn_009bd080(c); return true;
    case 0x9bd085: fn_009bd085(c); return true;
    case 0x9bd090: fn_009bd090(c); return true;
    case 0x9bd095: fn_009bd095(c); return true;
    case 0x9bd0a0: fn_009bd0a0(c); return true;
    case 0x9bd0a5: fn_009bd0a5(c); return true;
    case 0x9bd0b0: fn_009bd0b0(c); return true;
    case 0x9bd0b5: fn_009bd0b5(c); return true;
    case 0x9bd0c0: fn_009bd0c0(c); return true;
    case 0x9bd0c5: fn_009bd0c5(c); return true;
    case 0x9bd0d0: fn_009bd0d0(c); return true;
    case 0x9bd0d5: fn_009bd0d5(c); return true;
    case 0x9bd0e0: fn_009bd0e0(c); return true;
    case 0x9bd0e5: fn_009bd0e5(c); return true;
    case 0x9bd0f0: fn_009bd0f0(c); return true;
    case 0x9bd0f5: fn_009bd0f5(c); return true;
    case 0x9bd100: fn_009bd100(c); return true;
    case 0x9bd105: fn_009bd105(c); return true;
    case 0x9bd110: fn_009bd110(c); return true;
    case 0x9bd115: fn_009bd115(c); return true;
    case 0x9bd120: fn_009bd120(c); return true;
    case 0x9bd130: fn_009bd130(c); return true;
    case 0x9bd144: fn_009bd144(c); return true;
    case 0x9bd14e: fn_009bd14e(c); return true;
    case 0x9bd150: fn_009bd150(c); return true;
    case 0x9bd164: fn_009bd164(c); return true;
    case 0x9bd16e: fn_009bd16e(c); return true;
    case 0x9bd170: fn_009bd170(c); return true;
    case 0x9bd184: fn_009bd184(c); return true;
    case 0x9bd18e: fn_009bd18e(c); return true;
    case 0x9bd190: fn_009bd190(c); return true;
    case 0x9bd195: fn_009bd195(c); return true;
    case 0x9bd1a0: fn_009bd1a0(c); return true;
    case 0x9bd1a5: fn_009bd1a5(c); return true;
    case 0x9bd1b0: fn_009bd1b0(c); return true;
    case 0x9bd1b5: fn_009bd1b5(c); return true;
    case 0x9bd1c0: fn_009bd1c0(c); return true;
    case 0x9bd1c5: fn_009bd1c5(c); return true;
    case 0x9bd1d0: fn_009bd1d0(c); return true;
    case 0x9bd1d5: fn_009bd1d5(c); return true;
    case 0x9bd1e0: fn_009bd1e0(c); return true;
    case 0x9bd1e5: fn_009bd1e5(c); return true;
    case 0x9bd1f0: fn_009bd1f0(c); return true;
    case 0x9bd1f5: fn_009bd1f5(c); return true;
    case 0x9bd200: fn_009bd200(c); return true;
    case 0x9bd205: fn_009bd205(c); return true;
    case 0x9bd210: fn_009bd210(c); return true;
    case 0x9bd215: fn_009bd215(c); return true;
    case 0x9bd220: fn_009bd220(c); return true;
    case 0x9bd225: fn_009bd225(c); return true;
    case 0x9bd230: fn_009bd230(c); return true;
    case 0x9bd235: fn_009bd235(c); return true;
    case 0x9bd240: fn_009bd240(c); return true;
    case 0x9bd245: fn_009bd245(c); return true;
    case 0x9bd250: fn_009bd250(c); return true;
    case 0x9bd255: fn_009bd255(c); return true;
    case 0x9bd260: fn_009bd260(c); return true;
    case 0x9bd265: fn_009bd265(c); return true;
    case 0x9bd270: fn_009bd270(c); return true;
    case 0x9bd275: fn_009bd275(c); return true;
    case 0x9bd280: fn_009bd280(c); return true;
    case 0x9bd285: fn_009bd285(c); return true;
    case 0x9bd290: fn_009bd290(c); return true;
    case 0x9bd295: fn_009bd295(c); return true;
    case 0x9bd2a0: fn_009bd2a0(c); return true;
    case 0x9bd2a5: fn_009bd2a5(c); return true;
    case 0x9bd2b0: fn_009bd2b0(c); return true;
    case 0x9bd2b5: fn_009bd2b5(c); return true;
    case 0x9bd2c0: fn_009bd2c0(c); return true;
    case 0x9bd2c5: fn_009bd2c5(c); return true;
    case 0x9bd2d0: fn_009bd2d0(c); return true;
    case 0x9bd2d5: fn_009bd2d5(c); return true;
    case 0x9bd2e0: fn_009bd2e0(c); return true;
    case 0x9bd2f0: fn_009bd2f0(c); return true;
    case 0x9bd2f5: fn_009bd2f5(c); return true;
    case 0x9bd300: fn_009bd300(c); return true;
    case 0x9bd305: fn_009bd305(c); return true;
    case 0x9bd310: fn_009bd310(c); return true;
    case 0x9bd315: fn_009bd315(c); return true;
    case 0x9bd320: fn_009bd320(c); return true;
    case 0x9bd325: fn_009bd325(c); return true;
    case 0x9bd330: fn_009bd330(c); return true;
    case 0x9bd335: fn_009bd335(c); return true;
    case 0x9bd340: fn_009bd340(c); return true;
    case 0x9bd345: fn_009bd345(c); return true;
    case 0x9bd350: fn_009bd350(c); return true;
    case 0x9bd355: fn_009bd355(c); return true;
    case 0x9bd360: fn_009bd360(c); return true;
    case 0x9bd365: fn_009bd365(c); return true;
    case 0x9bd370: fn_009bd370(c); return true;
    case 0x9bd375: fn_009bd375(c); return true;
    case 0x9bd380: fn_009bd380(c); return true;
    case 0x9bd385: fn_009bd385(c); return true;
    case 0x9bd390: fn_009bd390(c); return true;
    case 0x9bd395: fn_009bd395(c); return true;
    case 0x9bd3a0: fn_009bd3a0(c); return true;
    case 0x9bd3a5: fn_009bd3a5(c); return true;
    case 0x9bd3b0: fn_009bd3b0(c); return true;
    case 0x9bd3b5: fn_009bd3b5(c); return true;
    case 0x9bd3c0: fn_009bd3c0(c); return true;
    case 0x9bd3c5: fn_009bd3c5(c); return true;
    case 0x9bd3d0: fn_009bd3d0(c); return true;
    case 0x9bd3d5: fn_009bd3d5(c); return true;
    case 0x9bd3e0: fn_009bd3e0(c); return true;
    case 0x9bd3e5: fn_009bd3e5(c); return true;
    case 0x9bd3f0: fn_009bd3f0(c); return true;
    case 0x9bd3f5: fn_009bd3f5(c); return true;
    case 0x9bd400: fn_009bd400(c); return true;
    case 0x9bd405: fn_009bd405(c); return true;
    case 0x9bd410: fn_009bd410(c); return true;
    case 0x9bd415: fn_009bd415(c); return true;
    case 0x9bd420: fn_009bd420(c); return true;
    case 0x9bd425: fn_009bd425(c); return true;
    case 0x9bd430: fn_009bd430(c); return true;
    case 0x9bd435: fn_009bd435(c); return true;
    case 0x9bd440: fn_009bd440(c); return true;
    case 0x9bd450: fn_009bd450(c); return true;
    case 0x9bd455: fn_009bd455(c); return true;
    case 0x9bd460: fn_009bd460(c); return true;
    case 0x9bd465: fn_009bd465(c); return true;
    case 0x9bd470: fn_009bd470(c); return true;
    case 0x9bd475: fn_009bd475(c); return true;
    case 0x9bd480: fn_009bd480(c); return true;
    case 0x9bd485: fn_009bd485(c); return true;
    case 0x9bd490: fn_009bd490(c); return true;
    case 0x9bd495: fn_009bd495(c); return true;
    case 0x9bd4a0: fn_009bd4a0(c); return true;
    case 0x9bd4a5: fn_009bd4a5(c); return true;
    case 0x9bd4b0: fn_009bd4b0(c); return true;
    case 0x9bd4b5: fn_009bd4b5(c); return true;
    case 0x9bd4c0: fn_009bd4c0(c); return true;
    case 0x9bd4c5: fn_009bd4c5(c); return true;
    case 0x9bd4d0: fn_009bd4d0(c); return true;
    case 0x9bd4d5: fn_009bd4d5(c); return true;
    case 0x9bd4e0: fn_009bd4e0(c); return true;
    case 0x9bd4e5: fn_009bd4e5(c); return true;
    case 0x9bd4f0: fn_009bd4f0(c); return true;
    case 0x9bd4f5: fn_009bd4f5(c); return true;
    case 0x9bd500: fn_009bd500(c); return true;
    case 0x9bd505: fn_009bd505(c); return true;
    case 0x9bd510: fn_009bd510(c); return true;
    case 0x9bd515: fn_009bd515(c); return true;
    case 0x9bd520: fn_009bd520(c); return true;
    case 0x9bd525: fn_009bd525(c); return true;
    case 0x9bd530: fn_009bd530(c); return true;
    case 0x9bd535: fn_009bd535(c); return true;
    case 0x9bd540: fn_009bd540(c); return true;
    case 0x9bd545: fn_009bd545(c); return true;
    case 0x9bd550: fn_009bd550(c); return true;
    case 0x9bd555: fn_009bd555(c); return true;
    case 0x9bd560: fn_009bd560(c); return true;
    case 0x9bd565: fn_009bd565(c); return true;
    case 0x9bd570: fn_009bd570(c); return true;
    case 0x9bd575: fn_009bd575(c); return true;
    case 0x9bd580: fn_009bd580(c); return true;
    case 0x9bd585: fn_009bd585(c); return true;
    case 0x9bd590: fn_009bd590(c); return true;
    case 0x9bd595: fn_009bd595(c); return true;
    case 0x9bd5a0: fn_009bd5a0(c); return true;
    case 0x9bd5b0: fn_009bd5b0(c); return true;
    case 0x9bd5b5: fn_009bd5b5(c); return true;
    case 0x9bd5c0: fn_009bd5c0(c); return true;
    case 0x9bd5c5: fn_009bd5c5(c); return true;
    case 0x9bd5d0: fn_009bd5d0(c); return true;
    case 0x9bd5d5: fn_009bd5d5(c); return true;
    case 0x9bd5e0: fn_009bd5e0(c); return true;
    case 0x9bd5e5: fn_009bd5e5(c); return true;
    case 0x9bd5f0: fn_009bd5f0(c); return true;
    case 0x9bd5f5: fn_009bd5f5(c); return true;
    case 0x9bd600: fn_009bd600(c); return true;
    case 0x9bd605: fn_009bd605(c); return true;
    case 0x9bd610: fn_009bd610(c); return true;
    case 0x9bd615: fn_009bd615(c); return true;
    case 0x9bd620: fn_009bd620(c); return true;
    case 0x9bd625: fn_009bd625(c); return true;
    case 0x9bd630: fn_009bd630(c); return true;
    case 0x9bd635: fn_009bd635(c); return true;
    case 0x9bd640: fn_009bd640(c); return true;
    case 0x9bd645: fn_009bd645(c); return true;
    case 0x9bd650: fn_009bd650(c); return true;
    case 0x9bd655: fn_009bd655(c); return true;
    case 0x9bd660: fn_009bd660(c); return true;
    case 0x9bd665: fn_009bd665(c); return true;
    case 0x9bd670: fn_009bd670(c); return true;
    case 0x9bd675: fn_009bd675(c); return true;
    case 0x9bd680: fn_009bd680(c); return true;
    case 0x9bd685: fn_009bd685(c); return true;
    case 0x9bd690: fn_009bd690(c); return true;
    case 0x9bd695: fn_009bd695(c); return true;
    case 0x9bd6a0: fn_009bd6a0(c); return true;
    case 0x9bd6a5: fn_009bd6a5(c); return true;
    case 0x9bd6b0: fn_009bd6b0(c); return true;
    case 0x9bd6b5: fn_009bd6b5(c); return true;
    case 0x9bd6c0: fn_009bd6c0(c); return true;
    case 0x9bd6c5: fn_009bd6c5(c); return true;
    case 0x9bd6d0: fn_009bd6d0(c); return true;
    case 0x9bd6d5: fn_009bd6d5(c); return true;
    case 0x9bd6e0: fn_009bd6e0(c); return true;
    case 0x9bd6e5: fn_009bd6e5(c); return true;
    case 0x9bd6f0: fn_009bd6f0(c); return true;
    case 0x9bd6f5: fn_009bd6f5(c); return true;
    case 0x9bd700: fn_009bd700(c); return true;
    case 0x9bd710: fn_009bd710(c); return true;
    case 0x9bd715: fn_009bd715(c); return true;
    case 0x9bd720: fn_009bd720(c); return true;
    case 0x9bd725: fn_009bd725(c); return true;
    case 0x9bd730: fn_009bd730(c); return true;
    case 0x9bd735: fn_009bd735(c); return true;
    case 0x9bd740: fn_009bd740(c); return true;
    case 0x9bd745: fn_009bd745(c); return true;
    case 0x9bd750: fn_009bd750(c); return true;
    case 0x9bd755: fn_009bd755(c); return true;
    case 0x9bd760: fn_009bd760(c); return true;
    case 0x9bd765: fn_009bd765(c); return true;
    case 0x9bd770: fn_009bd770(c); return true;
    case 0x9bd775: fn_009bd775(c); return true;
    case 0x9bd780: fn_009bd780(c); return true;
    case 0x9bd785: fn_009bd785(c); return true;
    case 0x9bd790: fn_009bd790(c); return true;
    case 0x9bd795: fn_009bd795(c); return true;
    case 0x9bd7a0: fn_009bd7a0(c); return true;
    case 0x9bd7a5: fn_009bd7a5(c); return true;
    case 0x9bd7b0: fn_009bd7b0(c); return true;
    case 0x9bd7b5: fn_009bd7b5(c); return true;
    case 0x9bd7c0: fn_009bd7c0(c); return true;
    case 0x9bd7c5: fn_009bd7c5(c); return true;
    case 0x9bd7d0: fn_009bd7d0(c); return true;
    case 0x9bd7d5: fn_009bd7d5(c); return true;
    case 0x9bd7e0: fn_009bd7e0(c); return true;
    case 0x9bd7e5: fn_009bd7e5(c); return true;
    case 0x9bd7f0: fn_009bd7f0(c); return true;
    case 0x9bd7f5: fn_009bd7f5(c); return true;
    case 0x9bd800: fn_009bd800(c); return true;
    case 0x9bd805: fn_009bd805(c); return true;
    case 0x9bd810: fn_009bd810(c); return true;
    case 0x9bd815: fn_009bd815(c); return true;
    case 0x9bd820: fn_009bd820(c); return true;
    case 0x9bd825: fn_009bd825(c); return true;
    case 0x9bd830: fn_009bd830(c); return true;
    case 0x9bd835: fn_009bd835(c); return true;
    case 0x9bd840: fn_009bd840(c); return true;
    case 0x9bd845: fn_009bd845(c); return true;
    case 0x9bd850: fn_009bd850(c); return true;
    case 0x9bd855: fn_009bd855(c); return true;
    case 0x9bd860: fn_009bd860(c); return true;
    case 0x9bd870: fn_009bd870(c); return true;
    case 0x9bd875: fn_009bd875(c); return true;
    case 0x9bd880: fn_009bd880(c); return true;
    case 0x9bd885: fn_009bd885(c); return true;
    case 0x9bd890: fn_009bd890(c); return true;
    case 0x9bd895: fn_009bd895(c); return true;
    case 0x9bd8a0: fn_009bd8a0(c); return true;
    case 0x9bd8a5: fn_009bd8a5(c); return true;
    case 0x9bd8b0: fn_009bd8b0(c); return true;
    case 0x9bd8b5: fn_009bd8b5(c); return true;
    case 0x9bd8c0: fn_009bd8c0(c); return true;
    case 0x9bd8c5: fn_009bd8c5(c); return true;
    case 0x9bd8d0: fn_009bd8d0(c); return true;
    case 0x9bd8d5: fn_009bd8d5(c); return true;
    case 0x9bd8e0: fn_009bd8e0(c); return true;
    case 0x9bd8e5: fn_009bd8e5(c); return true;
    case 0x9bd8f0: fn_009bd8f0(c); return true;
    case 0x9bd8f5: fn_009bd8f5(c); return true;
    case 0x9bd900: fn_009bd900(c); return true;
    case 0x9bd905: fn_009bd905(c); return true;
    case 0x9bd910: fn_009bd910(c); return true;
    case 0x9bd915: fn_009bd915(c); return true;
    case 0x9bd920: fn_009bd920(c); return true;
    case 0x9bd925: fn_009bd925(c); return true;
    case 0x9bd930: fn_009bd930(c); return true;
    case 0x9bd935: fn_009bd935(c); return true;
    case 0x9bd940: fn_009bd940(c); return true;
    case 0x9bd945: fn_009bd945(c); return true;
    case 0x9bd950: fn_009bd950(c); return true;
    case 0x9bd955: fn_009bd955(c); return true;
    case 0x9bd960: fn_009bd960(c); return true;
    case 0x9bd965: fn_009bd965(c); return true;
    case 0x9bd970: fn_009bd970(c); return true;
    case 0x9bd975: fn_009bd975(c); return true;
    case 0x9bd980: fn_009bd980(c); return true;
    case 0x9bd985: fn_009bd985(c); return true;
    case 0x9bd990: fn_009bd990(c); return true;
    case 0x9bd995: fn_009bd995(c); return true;
    case 0x9bd9a0: fn_009bd9a0(c); return true;
    case 0x9bd9a5: fn_009bd9a5(c); return true;
    case 0x9bd9b0: fn_009bd9b0(c); return true;
    case 0x9bd9b5: fn_009bd9b5(c); return true;
    case 0x9bd9c0: fn_009bd9c0(c); return true;
    case 0x9bd9d0: fn_009bd9d0(c); return true;
    case 0x9bd9d5: fn_009bd9d5(c); return true;
    case 0x9bd9e0: fn_009bd9e0(c); return true;
    case 0x9bd9e5: fn_009bd9e5(c); return true;
    case 0x9bd9f0: fn_009bd9f0(c); return true;
    case 0x9bd9f5: fn_009bd9f5(c); return true;
    case 0x9bda00: fn_009bda00(c); return true;
    case 0x9bda05: fn_009bda05(c); return true;
    case 0x9bda10: fn_009bda10(c); return true;
    case 0x9bda15: fn_009bda15(c); return true;
    case 0x9bda20: fn_009bda20(c); return true;
    case 0x9bda25: fn_009bda25(c); return true;
    case 0x9bda30: fn_009bda30(c); return true;
    case 0x9bda35: fn_009bda35(c); return true;
    case 0x9bda40: fn_009bda40(c); return true;
    case 0x9bda45: fn_009bda45(c); return true;
    case 0x9bda50: fn_009bda50(c); return true;
    case 0x9bda55: fn_009bda55(c); return true;
    case 0x9bda60: fn_009bda60(c); return true;
    case 0x9bda65: fn_009bda65(c); return true;
    case 0x9bda70: fn_009bda70(c); return true;
    case 0x9bda75: fn_009bda75(c); return true;
    case 0x9bda80: fn_009bda80(c); return true;
    case 0x9bda85: fn_009bda85(c); return true;
    case 0x9bda90: fn_009bda90(c); return true;
    case 0x9bda95: fn_009bda95(c); return true;
    case 0x9bdaa0: fn_009bdaa0(c); return true;
    case 0x9bdaa5: fn_009bdaa5(c); return true;
    case 0x9bdab0: fn_009bdab0(c); return true;
    case 0x9bdab5: fn_009bdab5(c); return true;
    case 0x9bdac0: fn_009bdac0(c); return true;
    case 0x9bdac5: fn_009bdac5(c); return true;
    case 0x9bdad0: fn_009bdad0(c); return true;
    case 0x9bdad5: fn_009bdad5(c); return true;
    case 0x9bdae0: fn_009bdae0(c); return true;
    case 0x9bdae5: fn_009bdae5(c); return true;
    case 0x9bdaf0: fn_009bdaf0(c); return true;
    case 0x9bdaf5: fn_009bdaf5(c); return true;
    case 0x9bdb00: fn_009bdb00(c); return true;
    case 0x9bdb05: fn_009bdb05(c); return true;
    case 0x9bdb10: fn_009bdb10(c); return true;
    case 0x9bdb15: fn_009bdb15(c); return true;
    case 0x9bdb20: fn_009bdb20(c); return true;
    case 0x9bdb30: fn_009bdb30(c); return true;
    case 0x9bdb48: fn_009bdb48(c); return true;
    case 0x9bdb52: fn_009bdb52(c); return true;
    case 0x9bdb60: fn_009bdb60(c); return true;
    case 0x9bdb65: fn_009bdb65(c); return true;
    case 0x9bdb70: fn_009bdb70(c); return true;
    case 0x9bdb75: fn_009bdb75(c); return true;
    case 0x9bdb80: fn_009bdb80(c); return true;
    case 0x9bdb85: fn_009bdb85(c); return true;
    case 0x9bdb90: fn_009bdb90(c); return true;
    case 0x9bdb95: fn_009bdb95(c); return true;
    case 0x9bdba0: fn_009bdba0(c); return true;
    case 0x9bdba5: fn_009bdba5(c); return true;
    case 0x9bdbb0: fn_009bdbb0(c); return true;
    case 0x9bdbb5: fn_009bdbb5(c); return true;
    case 0x9bdbc0: fn_009bdbc0(c); return true;
    case 0x9bdbc5: fn_009bdbc5(c); return true;
    case 0x9bdbd0: fn_009bdbd0(c); return true;
    case 0x9bdbd5: fn_009bdbd5(c); return true;
    case 0x9bdbe0: fn_009bdbe0(c); return true;
    case 0x9bdbe5: fn_009bdbe5(c); return true;
    case 0x9bdbf0: fn_009bdbf0(c); return true;
    case 0x9bdbf5: fn_009bdbf5(c); return true;
    case 0x9bdc00: fn_009bdc00(c); return true;
    case 0x9bdc05: fn_009bdc05(c); return true;
    case 0x9bdc10: fn_009bdc10(c); return true;
    case 0x9bdc15: fn_009bdc15(c); return true;
    case 0x9bdc20: fn_009bdc20(c); return true;
    case 0x9bdc25: fn_009bdc25(c); return true;
    case 0x9bdc30: fn_009bdc30(c); return true;
    case 0x9bdc35: fn_009bdc35(c); return true;
    case 0x9bdc40: fn_009bdc40(c); return true;
    case 0x9bdc45: fn_009bdc45(c); return true;
    case 0x9bdc50: fn_009bdc50(c); return true;
    case 0x9bdc55: fn_009bdc55(c); return true;
    case 0x9bdc60: fn_009bdc60(c); return true;
    case 0x9bdc65: fn_009bdc65(c); return true;
    case 0x9bdc70: fn_009bdc70(c); return true;
    case 0x9bdc75: fn_009bdc75(c); return true;
    case 0x9bdc80: fn_009bdc80(c); return true;
    case 0x9bdc85: fn_009bdc85(c); return true;
    case 0x9bdc90: fn_009bdc90(c); return true;
    case 0x9bdc95: fn_009bdc95(c); return true;
    case 0x9bdca0: fn_009bdca0(c); return true;
    case 0x9bdca5: fn_009bdca5(c); return true;
    case 0x9bdcb0: fn_009bdcb0(c); return true;
    case 0x9bdcc0: fn_009bdcc0(c); return true;
    case 0x9bdcc5: fn_009bdcc5(c); return true;
    case 0x9bdcd0: fn_009bdcd0(c); return true;
    case 0x9bdcd5: fn_009bdcd5(c); return true;
    case 0x9bdce0: fn_009bdce0(c); return true;
    case 0x9bdce5: fn_009bdce5(c); return true;
    case 0x9bdcf0: fn_009bdcf0(c); return true;
    case 0x9bdcf5: fn_009bdcf5(c); return true;
    case 0x9bdd00: fn_009bdd00(c); return true;
    case 0x9bdd05: fn_009bdd05(c); return true;
    case 0x9bdd10: fn_009bdd10(c); return true;
    case 0x9bdd15: fn_009bdd15(c); return true;
    case 0x9bdd20: fn_009bdd20(c); return true;
    case 0x9bdd25: fn_009bdd25(c); return true;
    case 0x9bdd30: fn_009bdd30(c); return true;
    case 0x9bdd35: fn_009bdd35(c); return true;
    case 0x9bdd40: fn_009bdd40(c); return true;
    case 0x9bdd45: fn_009bdd45(c); return true;
    case 0x9bdd50: fn_009bdd50(c); return true;
    case 0x9bdd55: fn_009bdd55(c); return true;
    case 0x9bdd60: fn_009bdd60(c); return true;
    case 0x9bdd65: fn_009bdd65(c); return true;
    case 0x9bdd70: fn_009bdd70(c); return true;
    case 0x9bdd75: fn_009bdd75(c); return true;
    case 0x9bdd80: fn_009bdd80(c); return true;
    case 0x9bdd85: fn_009bdd85(c); return true;
    case 0x9bdd90: fn_009bdd90(c); return true;
    case 0x9bdd95: fn_009bdd95(c); return true;
    case 0x9bdda0: fn_009bdda0(c); return true;
    case 0x9bdda5: fn_009bdda5(c); return true;
    case 0x9bddb0: fn_009bddb0(c); return true;
    case 0x9bddb5: fn_009bddb5(c); return true;
    case 0x9bddc0: fn_009bddc0(c); return true;
    case 0x9bddc5: fn_009bddc5(c); return true;
    case 0x9bddd0: fn_009bddd0(c); return true;
    case 0x9bddd5: fn_009bddd5(c); return true;
    case 0x9bdde0: fn_009bdde0(c); return true;
    case 0x9bdde5: fn_009bdde5(c); return true;
    case 0x9bddf0: fn_009bddf0(c); return true;
    case 0x9bddf5: fn_009bddf5(c); return true;
    case 0x9bde00: fn_009bde00(c); return true;
    case 0x9bde05: fn_009bde05(c); return true;
    case 0x9bde10: fn_009bde10(c); return true;
    case 0x9bde20: fn_009bde20(c); return true;
    case 0x9bde25: fn_009bde25(c); return true;
    case 0x9bde30: fn_009bde30(c); return true;
    case 0x9bde35: fn_009bde35(c); return true;
    case 0x9bde40: fn_009bde40(c); return true;
    case 0x9bde45: fn_009bde45(c); return true;
    case 0x9bde50: fn_009bde50(c); return true;
    case 0x9bde55: fn_009bde55(c); return true;
    case 0x9bde60: fn_009bde60(c); return true;
    case 0x9bde65: fn_009bde65(c); return true;
    case 0x9bde70: fn_009bde70(c); return true;
    case 0x9bde75: fn_009bde75(c); return true;
    case 0x9bde80: fn_009bde80(c); return true;
    case 0x9bde85: fn_009bde85(c); return true;
    case 0x9bde90: fn_009bde90(c); return true;
    case 0x9bde95: fn_009bde95(c); return true;
    case 0x9bdea0: fn_009bdea0(c); return true;
    case 0x9bdea5: fn_009bdea5(c); return true;
    case 0x9bdeb0: fn_009bdeb0(c); return true;
    case 0x9bdeb5: fn_009bdeb5(c); return true;
    case 0x9bdec0: fn_009bdec0(c); return true;
    case 0x9bdec5: fn_009bdec5(c); return true;
    case 0x9bded0: fn_009bded0(c); return true;
    case 0x9bded5: fn_009bded5(c); return true;
    case 0x9bdee0: fn_009bdee0(c); return true;
    case 0x9bdee5: fn_009bdee5(c); return true;
    case 0x9bdef0: fn_009bdef0(c); return true;
    case 0x9bdef5: fn_009bdef5(c); return true;
    case 0x9bdf00: fn_009bdf00(c); return true;
    case 0x9bdf05: fn_009bdf05(c); return true;
    case 0x9bdf10: fn_009bdf10(c); return true;
    case 0x9bdf15: fn_009bdf15(c); return true;
    case 0x9bdf20: fn_009bdf20(c); return true;
    case 0x9bdf25: fn_009bdf25(c); return true;
    case 0x9bdf30: fn_009bdf30(c); return true;
    case 0x9bdf35: fn_009bdf35(c); return true;
    case 0x9bdf40: fn_009bdf40(c); return true;
    case 0x9bdf45: fn_009bdf45(c); return true;
    case 0x9bdf50: fn_009bdf50(c); return true;
    case 0x9bdf55: fn_009bdf55(c); return true;
    case 0x9bdf60: fn_009bdf60(c); return true;
    case 0x9bdf65: fn_009bdf65(c); return true;
    case 0x9bdf70: fn_009bdf70(c); return true;
    case 0x9bdf80: fn_009bdf80(c); return true;
    case 0x9bdf85: fn_009bdf85(c); return true;
    case 0x9bdf90: fn_009bdf90(c); return true;
    case 0x9bdf95: fn_009bdf95(c); return true;
    case 0x9bdfa0: fn_009bdfa0(c); return true;
    case 0x9bdfa5: fn_009bdfa5(c); return true;
    case 0x9bdfb0: fn_009bdfb0(c); return true;
    case 0x9bdfb5: fn_009bdfb5(c); return true;
    case 0x9bdfc0: fn_009bdfc0(c); return true;
    case 0x9bdfc5: fn_009bdfc5(c); return true;
    case 0x9bdfd0: fn_009bdfd0(c); return true;
    case 0x9bdfd5: fn_009bdfd5(c); return true;
    case 0x9bdfe0: fn_009bdfe0(c); return true;
    case 0x9bdfe5: fn_009bdfe5(c); return true;
    case 0x9bdff0: fn_009bdff0(c); return true;
    case 0x9bdff5: fn_009bdff5(c); return true;
    case 0x9be000: fn_009be000(c); return true;
    case 0x9be005: fn_009be005(c); return true;
    case 0x9be010: fn_009be010(c); return true;
    case 0x9be015: fn_009be015(c); return true;
    case 0x9be020: fn_009be020(c); return true;
    case 0x9be025: fn_009be025(c); return true;
    case 0x9be030: fn_009be030(c); return true;
    case 0x9be035: fn_009be035(c); return true;
    case 0x9be040: fn_009be040(c); return true;
    case 0x9be045: fn_009be045(c); return true;
    case 0x9be050: fn_009be050(c); return true;
    case 0x9be055: fn_009be055(c); return true;
    case 0x9be060: fn_009be060(c); return true;
    case 0x9be065: fn_009be065(c); return true;
    case 0x9be070: fn_009be070(c); return true;
    case 0x9be075: fn_009be075(c); return true;
    case 0x9be080: fn_009be080(c); return true;
    case 0x9be085: fn_009be085(c); return true;
    case 0x9be090: fn_009be090(c); return true;
    case 0x9be095: fn_009be095(c); return true;
    case 0x9be0a0: fn_009be0a0(c); return true;
    case 0x9be0a5: fn_009be0a5(c); return true;
    case 0x9be0b0: fn_009be0b0(c); return true;
    case 0x9be0b5: fn_009be0b5(c); return true;
    case 0x9be0c0: fn_009be0c0(c); return true;
    case 0x9be0c5: fn_009be0c5(c); return true;
    case 0x9be0d0: fn_009be0d0(c); return true;
    case 0x9be0e0: fn_009be0e0(c); return true;
    case 0x9be0e5: fn_009be0e5(c); return true;
    case 0x9be0f0: fn_009be0f0(c); return true;
    case 0x9be0f5: fn_009be0f5(c); return true;
    case 0x9be100: fn_009be100(c); return true;
    case 0x9be105: fn_009be105(c); return true;
    case 0x9be110: fn_009be110(c); return true;
    case 0x9be115: fn_009be115(c); return true;
    case 0x9be120: fn_009be120(c); return true;
    case 0x9be125: fn_009be125(c); return true;
    case 0x9be130: fn_009be130(c); return true;
    case 0x9be135: fn_009be135(c); return true;
    case 0x9be140: fn_009be140(c); return true;
    case 0x9be145: fn_009be145(c); return true;
    case 0x9be150: fn_009be150(c); return true;
    case 0x9be155: fn_009be155(c); return true;
    case 0x9be160: fn_009be160(c); return true;
    case 0x9be165: fn_009be165(c); return true;
    case 0x9be170: fn_009be170(c); return true;
    case 0x9be175: fn_009be175(c); return true;
    case 0x9be180: fn_009be180(c); return true;
    case 0x9be185: fn_009be185(c); return true;
    case 0x9be190: fn_009be190(c); return true;
    case 0x9be195: fn_009be195(c); return true;
    case 0x9be1a0: fn_009be1a0(c); return true;
    case 0x9be1a5: fn_009be1a5(c); return true;
    case 0x9be1b0: fn_009be1b0(c); return true;
    case 0x9be1b5: fn_009be1b5(c); return true;
    case 0x9be1c0: fn_009be1c0(c); return true;
    case 0x9be1c5: fn_009be1c5(c); return true;
    case 0x9be1d0: fn_009be1d0(c); return true;
    case 0x9be1d5: fn_009be1d5(c); return true;
    case 0x9be1e0: fn_009be1e0(c); return true;
    case 0x9be1e5: fn_009be1e5(c); return true;
    case 0x9be1f0: fn_009be1f0(c); return true;
    case 0x9be1f5: fn_009be1f5(c); return true;
    case 0x9be200: fn_009be200(c); return true;
    case 0x9be205: fn_009be205(c); return true;
    case 0x9be210: fn_009be210(c); return true;
    case 0x9be215: fn_009be215(c); return true;
    case 0x9be220: fn_009be220(c); return true;
    case 0x9be225: fn_009be225(c); return true;
    case 0x9be230: fn_009be230(c); return true;
    case 0x9be240: fn_009be240(c); return true;
    case 0x9be245: fn_009be245(c); return true;
    case 0x9be250: fn_009be250(c); return true;
    case 0x9be255: fn_009be255(c); return true;
    case 0x9be260: fn_009be260(c); return true;
    case 0x9be265: fn_009be265(c); return true;
    case 0x9be270: fn_009be270(c); return true;
    case 0x9be275: fn_009be275(c); return true;
    case 0x9be280: fn_009be280(c); return true;
    case 0x9be285: fn_009be285(c); return true;
    case 0x9be290: fn_009be290(c); return true;
    case 0x9be295: fn_009be295(c); return true;
    case 0x9be2a0: fn_009be2a0(c); return true;
    case 0x9be2a5: fn_009be2a5(c); return true;
    case 0x9be2b0: fn_009be2b0(c); return true;
    case 0x9be2b5: fn_009be2b5(c); return true;
    case 0x9be2c0: fn_009be2c0(c); return true;
    case 0x9be2c5: fn_009be2c5(c); return true;
    case 0x9be2d0: fn_009be2d0(c); return true;
    case 0x9be2d5: fn_009be2d5(c); return true;
    case 0x9be2e0: fn_009be2e0(c); return true;
    case 0x9be2e5: fn_009be2e5(c); return true;
    case 0x9be2f0: fn_009be2f0(c); return true;
    case 0x9be2f5: fn_009be2f5(c); return true;
    case 0x9be300: fn_009be300(c); return true;
    case 0x9be305: fn_009be305(c); return true;
    case 0x9be310: fn_009be310(c); return true;
    case 0x9be315: fn_009be315(c); return true;
    case 0x9be320: fn_009be320(c); return true;
    case 0x9be325: fn_009be325(c); return true;
    case 0x9be330: fn_009be330(c); return true;
    case 0x9be335: fn_009be335(c); return true;
    case 0x9be340: fn_009be340(c); return true;
    case 0x9be345: fn_009be345(c); return true;
    case 0x9be350: fn_009be350(c); return true;
    case 0x9be355: fn_009be355(c); return true;
    case 0x9be360: fn_009be360(c); return true;
    case 0x9be365: fn_009be365(c); return true;
    case 0x9be370: fn_009be370(c); return true;
    case 0x9be375: fn_009be375(c); return true;
    case 0x9be380: fn_009be380(c); return true;
    case 0x9be385: fn_009be385(c); return true;
    case 0x9be390: fn_009be390(c); return true;
    case 0x9be3a0: fn_009be3a0(c); return true;
    case 0x9be3a5: fn_009be3a5(c); return true;
    case 0x9be3b0: fn_009be3b0(c); return true;
    case 0x9be3b5: fn_009be3b5(c); return true;
    case 0x9be3c0: fn_009be3c0(c); return true;
    case 0x9be3c5: fn_009be3c5(c); return true;
    case 0x9be3d0: fn_009be3d0(c); return true;
    case 0x9be3d5: fn_009be3d5(c); return true;
    case 0x9be3e0: fn_009be3e0(c); return true;
    case 0x9be3e5: fn_009be3e5(c); return true;
    case 0x9be3f0: fn_009be3f0(c); return true;
    case 0x9be3f5: fn_009be3f5(c); return true;
    case 0x9be400: fn_009be400(c); return true;
    case 0x9be405: fn_009be405(c); return true;
    case 0x9be410: fn_009be410(c); return true;
    case 0x9be415: fn_009be415(c); return true;
    case 0x9be420: fn_009be420(c); return true;
    case 0x9be425: fn_009be425(c); return true;
    case 0x9be430: fn_009be430(c); return true;
    case 0x9be435: fn_009be435(c); return true;
    case 0x9be440: fn_009be440(c); return true;
    case 0x9be445: fn_009be445(c); return true;
    case 0x9be450: fn_009be450(c); return true;
    case 0x9be455: fn_009be455(c); return true;
    case 0x9be460: fn_009be460(c); return true;
    case 0x9be465: fn_009be465(c); return true;
    case 0x9be470: fn_009be470(c); return true;
    case 0x9be475: fn_009be475(c); return true;
    case 0x9be480: fn_009be480(c); return true;
    case 0x9be485: fn_009be485(c); return true;
    case 0x9be490: fn_009be490(c); return true;
    case 0x9be495: fn_009be495(c); return true;
    case 0x9be4a0: fn_009be4a0(c); return true;
    case 0x9be4a5: fn_009be4a5(c); return true;
    case 0x9be4b0: fn_009be4b0(c); return true;
    case 0x9be4b5: fn_009be4b5(c); return true;
    case 0x9be4c0: fn_009be4c0(c); return true;
    case 0x9be4c5: fn_009be4c5(c); return true;
    case 0x9be4d0: fn_009be4d0(c); return true;
    case 0x9be4d5: fn_009be4d5(c); return true;
    case 0x9be4e0: fn_009be4e0(c); return true;
    case 0x9be4e5: fn_009be4e5(c); return true;
    case 0x9be4f0: fn_009be4f0(c); return true;
    case 0x9be500: fn_009be500(c); return true;
    case 0x9be505: fn_009be505(c); return true;
    case 0x9be510: fn_009be510(c); return true;
    case 0x9be515: fn_009be515(c); return true;
    case 0x9be520: fn_009be520(c); return true;
    case 0x9be525: fn_009be525(c); return true;
    case 0x9be530: fn_009be530(c); return true;
    case 0x9be535: fn_009be535(c); return true;
    case 0x9be540: fn_009be540(c); return true;
    case 0x9be545: fn_009be545(c); return true;
    case 0x9be550: fn_009be550(c); return true;
    case 0x9be555: fn_009be555(c); return true;
    case 0x9be560: fn_009be560(c); return true;
    case 0x9be565: fn_009be565(c); return true;
    case 0x9be570: fn_009be570(c); return true;
    case 0x9be575: fn_009be575(c); return true;
    case 0x9be580: fn_009be580(c); return true;
    case 0x9be585: fn_009be585(c); return true;
    case 0x9be590: fn_009be590(c); return true;
    case 0x9be595: fn_009be595(c); return true;
    case 0x9be5a0: fn_009be5a0(c); return true;
    case 0x9be5a5: fn_009be5a5(c); return true;
    case 0x9be5b0: fn_009be5b0(c); return true;
    case 0x9be5b5: fn_009be5b5(c); return true;
    case 0x9be5c0: fn_009be5c0(c); return true;
    case 0x9be5c5: fn_009be5c5(c); return true;
    case 0x9be5d0: fn_009be5d0(c); return true;
    case 0x9be5d5: fn_009be5d5(c); return true;
    case 0x9be5e0: fn_009be5e0(c); return true;
    case 0x9be5e5: fn_009be5e5(c); return true;
    case 0x9be5f0: fn_009be5f0(c); return true;
    case 0x9be5f5: fn_009be5f5(c); return true;
    case 0x9be600: fn_009be600(c); return true;
    case 0x9be605: fn_009be605(c); return true;
    case 0x9be610: fn_009be610(c); return true;
    case 0x9be615: fn_009be615(c); return true;
    default: return false;
    }
}
