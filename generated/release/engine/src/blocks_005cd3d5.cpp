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
__attribute__((noinline)) void fn_009cd3d5(X86 *RECOMP_CTX c) {
    wr32(0xb49bbcu, (uint32_t)(c->r[0]));  /* 009cd3d5 MOV dword ptr [0xb49bbc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cd3da RET */
}
__attribute__((noinline)) void fn_009cd3e0(X86 *RECOMP_CTX c) {
    {   /* 009cd3e0 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cd3e5u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9cd3e0u; recomp_jump(c, 0x9cd3e5u); return;
}
__attribute__((noinline)) void fn_009cd3e5(X86 *RECOMP_CTX c) {
    wr32(0xb49bc4u, (uint32_t)(c->r[0]));  /* 009cd3e5 MOV dword ptr [0xb49bc4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cd3ea RET */
}
__attribute__((noinline)) void fn_009cd3f0(X86 *RECOMP_CTX c) {
    {   /* 009cd3f0 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cd3f5u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9cd3f0u; recomp_jump(c, 0x9cd3f5u); return;
}
__attribute__((noinline)) void fn_009cd3f5(X86 *RECOMP_CTX c) {
    wr32(0xb49bb8u, (uint32_t)(c->r[0]));  /* 009cd3f5 MOV dword ptr [0xb49bb8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cd3fa RET */
}
__attribute__((noinline)) void fn_009cd400(X86 *RECOMP_CTX c) {
    {   /* 009cd400 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cd405u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9cd400u; recomp_jump(c, 0x9cd405u); return;
}
__attribute__((noinline)) void fn_009cd405(X86 *RECOMP_CTX c) {
    wr32(0xb49ba4u, (uint32_t)(c->r[0]));  /* 009cd405 MOV dword ptr [0xb49ba4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cd40a RET */
}
__attribute__((noinline)) void fn_009cd410(X86 *RECOMP_CTX c) {
    {   /* 009cd410 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cd415u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9cd410u; recomp_jump(c, 0x9cd415u); return;
}
__attribute__((noinline)) void fn_009cd415(X86 *RECOMP_CTX c) {
    wr32(0xb49bccu, (uint32_t)(c->r[0]));  /* 009cd415 MOV dword ptr [0xb49bcc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cd41a RET */
}
__attribute__((noinline)) void fn_009cd420(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb49bdcu;  /* 009cd420 MOV ECX,0xb49bdc */
    c->eip = 0x9cd425u; recomp_jump(c, 0x6f0c20u); return;  /* 009cd425 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009cd430(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb49b88u;  /* 009cd430 MOV ECX,0xb49b88 */
    c->eip = 0x9cd435u; recomp_jump(c, 0x721d00u); return;  /* 009cd435 JMP 0x721d00 */
}
__attribute__((noinline)) void fn_009cd440(X86 *RECOMP_CTX c) {
    {   /* 009cd440 PUSH 0xb48e98 */
        uint32_t v_ = 0xb48e98u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009cd445 PUSH 0xa3d79c */
        uint32_t v_ = 0xa3d79cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb49bd0u;  /* 009cd44a MOV ECX,0xb49bd0 */
    {   /* 009cd44f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cd454u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9cd44fu; recomp_jump(c, 0x9cd454u); return;
}
__attribute__((noinline)) void fn_009cd454(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cd454 RET */
}
__attribute__((noinline)) void fn_009cd460(X86 *RECOMP_CTX c) {
    {   /* 009cd460 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cd465u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9cd460u; recomp_jump(c, 0x9cd465u); return;
}
__attribute__((noinline)) void fn_009cd465(X86 *RECOMP_CTX c) {
    wr32(0xb49c10u, (uint32_t)(c->r[0]));  /* 009cd465 MOV dword ptr [0xb49c10],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cd46a RET */
}
__attribute__((noinline)) void fn_009cd470(X86 *RECOMP_CTX c) {
    {   /* 009cd470 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cd475u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9cd470u; recomp_jump(c, 0x9cd475u); return;
}
__attribute__((noinline)) void fn_009cd475(X86 *RECOMP_CTX c) {
    wr32(0xb49bf4u, (uint32_t)(c->r[0]));  /* 009cd475 MOV dword ptr [0xb49bf4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cd47a RET */
}
__attribute__((noinline)) void fn_009cd480(X86 *RECOMP_CTX c) {
    {   /* 009cd480 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cd485u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9cd480u; recomp_jump(c, 0x9cd485u); return;
}
__attribute__((noinline)) void fn_009cd485(X86 *RECOMP_CTX c) {
    wr32(0xb49c0cu, (uint32_t)(c->r[0]));  /* 009cd485 MOV dword ptr [0xb49c0c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cd48a RET */
}
__attribute__((noinline)) void fn_009cd490(X86 *RECOMP_CTX c) {
    {   /* 009cd490 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cd495u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9cd490u; recomp_jump(c, 0x9cd495u); return;
}
__attribute__((noinline)) void fn_009cd495(X86 *RECOMP_CTX c) {
    wr32(0xb49c3cu, (uint32_t)(c->r[0]));  /* 009cd495 MOV dword ptr [0xb49c3c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cd49a RET */
}
__attribute__((noinline)) void fn_009cd4a0(X86 *RECOMP_CTX c) {
    {   /* 009cd4a0 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cd4a5u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9cd4a0u; recomp_jump(c, 0x9cd4a5u); return;
}
__attribute__((noinline)) void fn_009cd4a5(X86 *RECOMP_CTX c) {
    wr32(0xb49c18u, (uint32_t)(c->r[0]));  /* 009cd4a5 MOV dword ptr [0xb49c18],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cd4aa RET */
}
__attribute__((noinline)) void fn_009cd4b0(X86 *RECOMP_CTX c) {
    {   /* 009cd4b0 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cd4b5u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9cd4b0u; recomp_jump(c, 0x9cd4b5u); return;
}
__attribute__((noinline)) void fn_009cd4b5(X86 *RECOMP_CTX c) {
    wr32(0xb49bf0u, (uint32_t)(c->r[0]));  /* 009cd4b5 MOV dword ptr [0xb49bf0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cd4ba RET */
}
__attribute__((noinline)) void fn_009cd4c0(X86 *RECOMP_CTX c) {
    {   /* 009cd4c0 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cd4c5u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9cd4c0u; recomp_jump(c, 0x9cd4c5u); return;
}
__attribute__((noinline)) void fn_009cd4c5(X86 *RECOMP_CTX c) {
    wr32(0xb49c48u, (uint32_t)(c->r[0]));  /* 009cd4c5 MOV dword ptr [0xb49c48],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cd4ca RET */
}
__attribute__((noinline)) void fn_009cd4d0(X86 *RECOMP_CTX c) {
    {   /* 009cd4d0 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cd4d5u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9cd4d0u; recomp_jump(c, 0x9cd4d5u); return;
}
__attribute__((noinline)) void fn_009cd4d5(X86 *RECOMP_CTX c) {
    wr32(0xb49bfcu, (uint32_t)(c->r[0]));  /* 009cd4d5 MOV dword ptr [0xb49bfc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cd4da RET */
}
__attribute__((noinline)) void fn_009cd4e0(X86 *RECOMP_CTX c) {
    {   /* 009cd4e0 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cd4e5u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9cd4e0u; recomp_jump(c, 0x9cd4e5u); return;
}
__attribute__((noinline)) void fn_009cd4e5(X86 *RECOMP_CTX c) {
    wr32(0xb49c04u, (uint32_t)(c->r[0]));  /* 009cd4e5 MOV dword ptr [0xb49c04],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cd4ea RET */
}
__attribute__((noinline)) void fn_009cd4f0(X86 *RECOMP_CTX c) {
    {   /* 009cd4f0 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cd4f5u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9cd4f0u; recomp_jump(c, 0x9cd4f5u); return;
}
__attribute__((noinline)) void fn_009cd4f5(X86 *RECOMP_CTX c) {
    wr32(0xb49c4cu, (uint32_t)(c->r[0]));  /* 009cd4f5 MOV dword ptr [0xb49c4c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cd4fa RET */
}
__attribute__((noinline)) void fn_009cd500(X86 *RECOMP_CTX c) {
    {   /* 009cd500 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cd505u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9cd500u; recomp_jump(c, 0x9cd505u); return;
}
__attribute__((noinline)) void fn_009cd505(X86 *RECOMP_CTX c) {
    wr32(0xb49c2cu, (uint32_t)(c->r[0]));  /* 009cd505 MOV dword ptr [0xb49c2c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cd50a RET */
}
__attribute__((noinline)) void fn_009cd510(X86 *RECOMP_CTX c) {
    {   /* 009cd510 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cd515u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9cd510u; recomp_jump(c, 0x9cd515u); return;
}
__attribute__((noinline)) void fn_009cd515(X86 *RECOMP_CTX c) {
    wr32(0xb49c00u, (uint32_t)(c->r[0]));  /* 009cd515 MOV dword ptr [0xb49c00],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cd51a RET */
}
__attribute__((noinline)) void fn_009cd520(X86 *RECOMP_CTX c) {
    {   /* 009cd520 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cd525u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9cd520u; recomp_jump(c, 0x9cd525u); return;
}
__attribute__((noinline)) void fn_009cd525(X86 *RECOMP_CTX c) {
    wr32(0xb49c44u, (uint32_t)(c->r[0]));  /* 009cd525 MOV dword ptr [0xb49c44],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cd52a RET */
}
__attribute__((noinline)) void fn_009cd530(X86 *RECOMP_CTX c) {
    {   /* 009cd530 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cd535u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9cd530u; recomp_jump(c, 0x9cd535u); return;
}
__attribute__((noinline)) void fn_009cd535(X86 *RECOMP_CTX c) {
    wr32(0xb49bf8u, (uint32_t)(c->r[0]));  /* 009cd535 MOV dword ptr [0xb49bf8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cd53a RET */
}
__attribute__((noinline)) void fn_009cd540(X86 *RECOMP_CTX c) {
    {   /* 009cd540 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cd545u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9cd540u; recomp_jump(c, 0x9cd545u); return;
}
__attribute__((noinline)) void fn_009cd545(X86 *RECOMP_CTX c) {
    wr32(0xb49c14u, (uint32_t)(c->r[0]));  /* 009cd545 MOV dword ptr [0xb49c14],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cd54a RET */
}
__attribute__((noinline)) void fn_009cd550(X86 *RECOMP_CTX c) {
    {   /* 009cd550 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cd555u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9cd550u; recomp_jump(c, 0x9cd555u); return;
}
__attribute__((noinline)) void fn_009cd555(X86 *RECOMP_CTX c) {
    wr32(0xb49c24u, (uint32_t)(c->r[0]));  /* 009cd555 MOV dword ptr [0xb49c24],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cd55a RET */
}
__attribute__((noinline)) void fn_009cd560(X86 *RECOMP_CTX c) {
    {   /* 009cd560 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cd565u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9cd560u; recomp_jump(c, 0x9cd565u); return;
}
__attribute__((noinline)) void fn_009cd565(X86 *RECOMP_CTX c) {
    wr32(0xb49c20u, (uint32_t)(c->r[0]));  /* 009cd565 MOV dword ptr [0xb49c20],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cd56a RET */
}
__attribute__((noinline)) void fn_009cd570(X86 *RECOMP_CTX c) {
    {   /* 009cd570 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cd575u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9cd570u; recomp_jump(c, 0x9cd575u); return;
}
__attribute__((noinline)) void fn_009cd575(X86 *RECOMP_CTX c) {
    wr32(0xb49c28u, (uint32_t)(c->r[0]));  /* 009cd575 MOV dword ptr [0xb49c28],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cd57a RET */
}
__attribute__((noinline)) void fn_009cd580(X86 *RECOMP_CTX c) {
    {   /* 009cd580 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cd585u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9cd580u; recomp_jump(c, 0x9cd585u); return;
}
__attribute__((noinline)) void fn_009cd585(X86 *RECOMP_CTX c) {
    wr32(0xb49c1cu, (uint32_t)(c->r[0]));  /* 009cd585 MOV dword ptr [0xb49c1c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cd58a RET */
}
__attribute__((noinline)) void fn_009cd590(X86 *RECOMP_CTX c) {
    {   /* 009cd590 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cd595u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9cd590u; recomp_jump(c, 0x9cd595u); return;
}
__attribute__((noinline)) void fn_009cd595(X86 *RECOMP_CTX c) {
    wr32(0xb49c08u, (uint32_t)(c->r[0]));  /* 009cd595 MOV dword ptr [0xb49c08],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cd59a RET */
}
__attribute__((noinline)) void fn_009cd5a0(X86 *RECOMP_CTX c) {
    {   /* 009cd5a0 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cd5a5u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9cd5a0u; recomp_jump(c, 0x9cd5a5u); return;
}
__attribute__((noinline)) void fn_009cd5a5(X86 *RECOMP_CTX c) {
    wr32(0xb49c30u, (uint32_t)(c->r[0]));  /* 009cd5a5 MOV dword ptr [0xb49c30],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cd5aa RET */
}
__attribute__((noinline)) void fn_009cd5b0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb49c40u;  /* 009cd5b0 MOV ECX,0xb49c40 */
    c->eip = 0x9cd5b5u; recomp_jump(c, 0x6f0c20u); return;  /* 009cd5b5 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009cd5c0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb49becu;  /* 009cd5c0 MOV ECX,0xb49bec */
    c->eip = 0x9cd5c5u; recomp_jump(c, 0x721d00u); return;  /* 009cd5c5 JMP 0x721d00 */
}
__attribute__((noinline)) void fn_009cd5d0(X86 *RECOMP_CTX c) {
    {   /* 009cd5d0 PUSH 0xb4bd74 */
        uint32_t v_ = 0xb4bd74u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009cd5d5 PUSH 0xa4158c */
        uint32_t v_ = 0xa4158cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb49c34u;  /* 009cd5da MOV ECX,0xb49c34 */
    {   /* 009cd5df CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cd5e4u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9cd5dfu; recomp_jump(c, 0x9cd5e4u); return;
}
__attribute__((noinline)) void fn_009cd5e4(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cd5e4 RET */
}
__attribute__((noinline)) void fn_009cd5f0(X86 *RECOMP_CTX c) {
    {   /* 009cd5f0 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cd5f5u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9cd5f0u; recomp_jump(c, 0x9cd5f5u); return;
}
__attribute__((noinline)) void fn_009cd5f5(X86 *RECOMP_CTX c) {
    wr32(0xb49c74u, (uint32_t)(c->r[0]));  /* 009cd5f5 MOV dword ptr [0xb49c74],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cd5fa RET */
}
__attribute__((noinline)) void fn_009cd600(X86 *RECOMP_CTX c) {
    {   /* 009cd600 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cd605u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9cd600u; recomp_jump(c, 0x9cd605u); return;
}
__attribute__((noinline)) void fn_009cd605(X86 *RECOMP_CTX c) {
    wr32(0xb49c58u, (uint32_t)(c->r[0]));  /* 009cd605 MOV dword ptr [0xb49c58],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cd60a RET */
}
__attribute__((noinline)) void fn_009cd610(X86 *RECOMP_CTX c) {
    {   /* 009cd610 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cd615u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9cd610u; recomp_jump(c, 0x9cd615u); return;
}
__attribute__((noinline)) void fn_009cd615(X86 *RECOMP_CTX c) {
    wr32(0xb49c70u, (uint32_t)(c->r[0]));  /* 009cd615 MOV dword ptr [0xb49c70],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cd61a RET */
}
__attribute__((noinline)) void fn_009cd620(X86 *RECOMP_CTX c) {
    {   /* 009cd620 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cd625u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9cd620u; recomp_jump(c, 0x9cd625u); return;
}
__attribute__((noinline)) void fn_009cd625(X86 *RECOMP_CTX c) {
    wr32(0xb49ca0u, (uint32_t)(c->r[0]));  /* 009cd625 MOV dword ptr [0xb49ca0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cd62a RET */
}
__attribute__((noinline)) void fn_009cd630(X86 *RECOMP_CTX c) {
    {   /* 009cd630 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cd635u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9cd630u; recomp_jump(c, 0x9cd635u); return;
}
__attribute__((noinline)) void fn_009cd635(X86 *RECOMP_CTX c) {
    wr32(0xb49c7cu, (uint32_t)(c->r[0]));  /* 009cd635 MOV dword ptr [0xb49c7c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cd63a RET */
}
__attribute__((noinline)) void fn_009cd640(X86 *RECOMP_CTX c) {
    {   /* 009cd640 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cd645u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9cd640u; recomp_jump(c, 0x9cd645u); return;
}
__attribute__((noinline)) void fn_009cd645(X86 *RECOMP_CTX c) {
    wr32(0xb49c54u, (uint32_t)(c->r[0]));  /* 009cd645 MOV dword ptr [0xb49c54],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cd64a RET */
}
__attribute__((noinline)) void fn_009cd650(X86 *RECOMP_CTX c) {
    {   /* 009cd650 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cd655u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9cd650u; recomp_jump(c, 0x9cd655u); return;
}
__attribute__((noinline)) void fn_009cd655(X86 *RECOMP_CTX c) {
    wr32(0xb49cacu, (uint32_t)(c->r[0]));  /* 009cd655 MOV dword ptr [0xb49cac],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cd65a RET */
}
__attribute__((noinline)) void fn_009cd660(X86 *RECOMP_CTX c) {
    {   /* 009cd660 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cd665u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9cd660u; recomp_jump(c, 0x9cd665u); return;
}
__attribute__((noinline)) void fn_009cd665(X86 *RECOMP_CTX c) {
    wr32(0xb49c60u, (uint32_t)(c->r[0]));  /* 009cd665 MOV dword ptr [0xb49c60],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cd66a RET */
}
__attribute__((noinline)) void fn_009cd670(X86 *RECOMP_CTX c) {
    {   /* 009cd670 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cd675u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9cd670u; recomp_jump(c, 0x9cd675u); return;
}
__attribute__((noinline)) void fn_009cd675(X86 *RECOMP_CTX c) {
    wr32(0xb49c68u, (uint32_t)(c->r[0]));  /* 009cd675 MOV dword ptr [0xb49c68],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cd67a RET */
}
__attribute__((noinline)) void fn_009cd680(X86 *RECOMP_CTX c) {
    {   /* 009cd680 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cd685u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9cd680u; recomp_jump(c, 0x9cd685u); return;
}
__attribute__((noinline)) void fn_009cd685(X86 *RECOMP_CTX c) {
    wr32(0xb49cb0u, (uint32_t)(c->r[0]));  /* 009cd685 MOV dword ptr [0xb49cb0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cd68a RET */
}
__attribute__((noinline)) void fn_009cd690(X86 *RECOMP_CTX c) {
    {   /* 009cd690 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cd695u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9cd690u; recomp_jump(c, 0x9cd695u); return;
}
__attribute__((noinline)) void fn_009cd695(X86 *RECOMP_CTX c) {
    wr32(0xb49c90u, (uint32_t)(c->r[0]));  /* 009cd695 MOV dword ptr [0xb49c90],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cd69a RET */
}
__attribute__((noinline)) void fn_009cd6a0(X86 *RECOMP_CTX c) {
    {   /* 009cd6a0 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cd6a5u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9cd6a0u; recomp_jump(c, 0x9cd6a5u); return;
}
__attribute__((noinline)) void fn_009cd6a5(X86 *RECOMP_CTX c) {
    wr32(0xb49c64u, (uint32_t)(c->r[0]));  /* 009cd6a5 MOV dword ptr [0xb49c64],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cd6aa RET */
}
__attribute__((noinline)) void fn_009cd6b0(X86 *RECOMP_CTX c) {
    {   /* 009cd6b0 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cd6b5u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9cd6b0u; recomp_jump(c, 0x9cd6b5u); return;
}
__attribute__((noinline)) void fn_009cd6b5(X86 *RECOMP_CTX c) {
    wr32(0xb49ca8u, (uint32_t)(c->r[0]));  /* 009cd6b5 MOV dword ptr [0xb49ca8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cd6ba RET */
}
__attribute__((noinline)) void fn_009cd6c0(X86 *RECOMP_CTX c) {
    {   /* 009cd6c0 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cd6c5u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9cd6c0u; recomp_jump(c, 0x9cd6c5u); return;
}
__attribute__((noinline)) void fn_009cd6c5(X86 *RECOMP_CTX c) {
    wr32(0xb49c5cu, (uint32_t)(c->r[0]));  /* 009cd6c5 MOV dword ptr [0xb49c5c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cd6ca RET */
}
__attribute__((noinline)) void fn_009cd6d0(X86 *RECOMP_CTX c) {
    {   /* 009cd6d0 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cd6d5u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9cd6d0u; recomp_jump(c, 0x9cd6d5u); return;
}
__attribute__((noinline)) void fn_009cd6d5(X86 *RECOMP_CTX c) {
    wr32(0xb49c78u, (uint32_t)(c->r[0]));  /* 009cd6d5 MOV dword ptr [0xb49c78],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cd6da RET */
}
__attribute__((noinline)) void fn_009cd6e0(X86 *RECOMP_CTX c) {
    {   /* 009cd6e0 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cd6e5u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9cd6e0u; recomp_jump(c, 0x9cd6e5u); return;
}
__attribute__((noinline)) void fn_009cd6e5(X86 *RECOMP_CTX c) {
    wr32(0xb49c88u, (uint32_t)(c->r[0]));  /* 009cd6e5 MOV dword ptr [0xb49c88],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cd6ea RET */
}
__attribute__((noinline)) void fn_009cd6f0(X86 *RECOMP_CTX c) {
    {   /* 009cd6f0 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cd6f5u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9cd6f0u; recomp_jump(c, 0x9cd6f5u); return;
}
__attribute__((noinline)) void fn_009cd6f5(X86 *RECOMP_CTX c) {
    wr32(0xb49c84u, (uint32_t)(c->r[0]));  /* 009cd6f5 MOV dword ptr [0xb49c84],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cd6fa RET */
}
__attribute__((noinline)) void fn_009cd700(X86 *RECOMP_CTX c) {
    {   /* 009cd700 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cd705u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9cd700u; recomp_jump(c, 0x9cd705u); return;
}
__attribute__((noinline)) void fn_009cd705(X86 *RECOMP_CTX c) {
    wr32(0xb49c8cu, (uint32_t)(c->r[0]));  /* 009cd705 MOV dword ptr [0xb49c8c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cd70a RET */
}
__attribute__((noinline)) void fn_009cd710(X86 *RECOMP_CTX c) {
    {   /* 009cd710 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cd715u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9cd710u; recomp_jump(c, 0x9cd715u); return;
}
__attribute__((noinline)) void fn_009cd715(X86 *RECOMP_CTX c) {
    wr32(0xb49c80u, (uint32_t)(c->r[0]));  /* 009cd715 MOV dword ptr [0xb49c80],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cd71a RET */
}
__attribute__((noinline)) void fn_009cd720(X86 *RECOMP_CTX c) {
    {   /* 009cd720 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cd725u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9cd720u; recomp_jump(c, 0x9cd725u); return;
}
__attribute__((noinline)) void fn_009cd725(X86 *RECOMP_CTX c) {
    wr32(0xb49c6cu, (uint32_t)(c->r[0]));  /* 009cd725 MOV dword ptr [0xb49c6c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cd72a RET */
}
__attribute__((noinline)) void fn_009cd730(X86 *RECOMP_CTX c) {
    {   /* 009cd730 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cd735u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9cd730u; recomp_jump(c, 0x9cd735u); return;
}
__attribute__((noinline)) void fn_009cd735(X86 *RECOMP_CTX c) {
    wr32(0xb49c94u, (uint32_t)(c->r[0]));  /* 009cd735 MOV dword ptr [0xb49c94],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cd73a RET */
}
__attribute__((noinline)) void fn_009cd740(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb49ca4u;  /* 009cd740 MOV ECX,0xb49ca4 */
    c->eip = 0x9cd745u; recomp_jump(c, 0x6f0c20u); return;  /* 009cd745 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009cd750(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb49c50u;  /* 009cd750 MOV ECX,0xb49c50 */
    c->eip = 0x9cd755u; recomp_jump(c, 0x721d00u); return;  /* 009cd755 JMP 0x721d00 */
}
__attribute__((noinline)) void fn_009cd760(X86 *RECOMP_CTX c) {
    {   /* 009cd760 PUSH 0xb4d070 */
        uint32_t v_ = 0xb4d070u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009cd765 PUSH 0xa3d614 */
        uint32_t v_ = 0xa3d614u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb49c98u;  /* 009cd76a MOV ECX,0xb49c98 */
    {   /* 009cd76f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cd774u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9cd76fu; recomp_jump(c, 0x9cd774u); return;
}
__attribute__((noinline)) void fn_009cd774(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cd774 RET */
}
__attribute__((noinline)) void fn_009cd780(X86 *RECOMP_CTX c) {
    {   /* 009cd780 PUSH 0xb49504 */
        uint32_t v_ = 0xb49504u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009cd785 PUSH 0xa41730 */
        uint32_t v_ = 0xa41730u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb49cb4u;  /* 009cd78a MOV ECX,0xb49cb4 */
    {   /* 009cd78f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cd794u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9cd78fu; recomp_jump(c, 0x9cd794u); return;
}
__attribute__((noinline)) void fn_009cd794(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cd794 RET */
}
__attribute__((noinline)) void fn_009cd7a0(X86 *RECOMP_CTX c) {
    {   /* 009cd7a0 PUSH 0xb48dd0 */
        uint32_t v_ = 0xb48dd0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009cd7a5 PUSH 0xa3a030 */
        uint32_t v_ = 0xa3a030u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb49cbcu;  /* 009cd7aa MOV ECX,0xb49cbc */
    {   /* 009cd7af CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cd7b4u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9cd7afu; recomp_jump(c, 0x9cd7b4u); return;
}
__attribute__((noinline)) void fn_009cd7b4(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cd7b4 RET */
}
__attribute__((noinline)) void fn_009cd7c0(X86 *RECOMP_CTX c) {
    {   /* 009cd7c0 PUSH 0xb497b8 */
        uint32_t v_ = 0xb497b8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009cd7c5 PUSH 0xa3a2a8 */
        uint32_t v_ = 0xa3a2a8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb49cc8u;  /* 009cd7ca MOV ECX,0xb49cc8 */
    {   /* 009cd7cf CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cd7d4u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9cd7cfu; recomp_jump(c, 0x9cd7d4u); return;
}
__attribute__((noinline)) void fn_009cd7d4(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cd7d4 RET */
}
__attribute__((noinline)) void fn_009cd7e0(X86 *RECOMP_CTX c) {
    {   /* 009cd7e0 PUSH 0xb497c4 */
        uint32_t v_ = 0xb497c4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009cd7e5 PUSH 0xa3a314 */
        uint32_t v_ = 0xa3a314u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb49cd4u;  /* 009cd7ea MOV ECX,0xb49cd4 */
    {   /* 009cd7ef CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cd7f4u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9cd7efu; recomp_jump(c, 0x9cd7f4u); return;
}
__attribute__((noinline)) void fn_009cd7f4(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cd7f4 RET */
}
__attribute__((noinline)) void fn_009cd800(X86 *RECOMP_CTX c) {
    {   /* 009cd800 PUSH 0xae7d38 */
        uint32_t v_ = 0xae7d38u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009cd805 PUSH 0xa4178c */
        uint32_t v_ = 0xa4178cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb49cdcu;  /* 009cd80a MOV ECX,0xb49cdc */
    {   /* 009cd80f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cd814u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9cd80fu; recomp_jump(c, 0x9cd814u); return;
}
__attribute__((noinline)) void fn_009cd814(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cd814 RET */
}
__attribute__((noinline)) void fn_009cd820(X86 *RECOMP_CTX c) {
    {   /* 009cd820 PUSH 0xae7d38 */
        uint32_t v_ = 0xae7d38u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009cd825 PUSH 0xa417d4 */
        uint32_t v_ = 0xa417d4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb49ce4u;  /* 009cd82a MOV ECX,0xb49ce4 */
    {   /* 009cd82f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cd834u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9cd82fu; recomp_jump(c, 0x9cd834u); return;
}
__attribute__((noinline)) void fn_009cd834(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cd834 RET */
}
__attribute__((noinline)) void fn_009cd840(X86 *RECOMP_CTX c) {
    {   /* 009cd840 PUSH 0xae7d38 */
        uint32_t v_ = 0xae7d38u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009cd845 PUSH 0xa4186c */
        uint32_t v_ = 0xa4186cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb49cecu;  /* 009cd84a MOV ECX,0xb49cec */
    {   /* 009cd84f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cd854u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9cd84fu; recomp_jump(c, 0x9cd854u); return;
}
__attribute__((noinline)) void fn_009cd854(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cd854 RET */
}
__attribute__((noinline)) void fn_009cd860(X86 *RECOMP_CTX c) {
    {   /* 009cd860 PUSH 0xae7d38 */
        uint32_t v_ = 0xae7d38u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009cd865 PUSH 0xa4196c */
        uint32_t v_ = 0xa4196cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb49cf4u;  /* 009cd86a MOV ECX,0xb49cf4 */
    {   /* 009cd86f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cd874u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9cd86fu; recomp_jump(c, 0x9cd874u); return;
}
__attribute__((noinline)) void fn_009cd874(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cd874 RET */
}
__attribute__((noinline)) void fn_009cd880(X86 *RECOMP_CTX c) {
    {   /* 009cd880 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cd885u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9cd880u; recomp_jump(c, 0x9cd885u); return;
}
__attribute__((noinline)) void fn_009cd885(X86 *RECOMP_CTX c) {
    wr32(0xb49d20u, (uint32_t)(c->r[0]));  /* 009cd885 MOV dword ptr [0xb49d20],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cd88a RET */
}
__attribute__((noinline)) void fn_009cd890(X86 *RECOMP_CTX c) {
    {   /* 009cd890 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cd895u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9cd890u; recomp_jump(c, 0x9cd895u); return;
}
__attribute__((noinline)) void fn_009cd895(X86 *RECOMP_CTX c) {
    wr32(0xb49d04u, (uint32_t)(c->r[0]));  /* 009cd895 MOV dword ptr [0xb49d04],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cd89a RET */
}
__attribute__((noinline)) void fn_009cd8a0(X86 *RECOMP_CTX c) {
    {   /* 009cd8a0 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cd8a5u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9cd8a0u; recomp_jump(c, 0x9cd8a5u); return;
}
__attribute__((noinline)) void fn_009cd8a5(X86 *RECOMP_CTX c) {
    wr32(0xb49d1cu, (uint32_t)(c->r[0]));  /* 009cd8a5 MOV dword ptr [0xb49d1c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cd8aa RET */
}
__attribute__((noinline)) void fn_009cd8b0(X86 *RECOMP_CTX c) {
    {   /* 009cd8b0 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cd8b5u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9cd8b0u; recomp_jump(c, 0x9cd8b5u); return;
}
__attribute__((noinline)) void fn_009cd8b5(X86 *RECOMP_CTX c) {
    wr32(0xb49d4cu, (uint32_t)(c->r[0]));  /* 009cd8b5 MOV dword ptr [0xb49d4c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cd8ba RET */
}
__attribute__((noinline)) void fn_009cd8c0(X86 *RECOMP_CTX c) {
    {   /* 009cd8c0 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cd8c5u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9cd8c0u; recomp_jump(c, 0x9cd8c5u); return;
}
__attribute__((noinline)) void fn_009cd8c5(X86 *RECOMP_CTX c) {
    wr32(0xb49d28u, (uint32_t)(c->r[0]));  /* 009cd8c5 MOV dword ptr [0xb49d28],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cd8ca RET */
}
__attribute__((noinline)) void fn_009cd8d0(X86 *RECOMP_CTX c) {
    {   /* 009cd8d0 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cd8d5u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9cd8d0u; recomp_jump(c, 0x9cd8d5u); return;
}
__attribute__((noinline)) void fn_009cd8d5(X86 *RECOMP_CTX c) {
    wr32(0xb49d00u, (uint32_t)(c->r[0]));  /* 009cd8d5 MOV dword ptr [0xb49d00],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cd8da RET */
}
__attribute__((noinline)) void fn_009cd8e0(X86 *RECOMP_CTX c) {
    {   /* 009cd8e0 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cd8e5u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9cd8e0u; recomp_jump(c, 0x9cd8e5u); return;
}
__attribute__((noinline)) void fn_009cd8e5(X86 *RECOMP_CTX c) {
    wr32(0xb49d58u, (uint32_t)(c->r[0]));  /* 009cd8e5 MOV dword ptr [0xb49d58],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cd8ea RET */
}
__attribute__((noinline)) void fn_009cd8f0(X86 *RECOMP_CTX c) {
    {   /* 009cd8f0 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cd8f5u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9cd8f0u; recomp_jump(c, 0x9cd8f5u); return;
}
__attribute__((noinline)) void fn_009cd8f5(X86 *RECOMP_CTX c) {
    wr32(0xb49d0cu, (uint32_t)(c->r[0]));  /* 009cd8f5 MOV dword ptr [0xb49d0c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cd8fa RET */
}
__attribute__((noinline)) void fn_009cd900(X86 *RECOMP_CTX c) {
    {   /* 009cd900 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cd905u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9cd900u; recomp_jump(c, 0x9cd905u); return;
}
__attribute__((noinline)) void fn_009cd905(X86 *RECOMP_CTX c) {
    wr32(0xb49d14u, (uint32_t)(c->r[0]));  /* 009cd905 MOV dword ptr [0xb49d14],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cd90a RET */
}
__attribute__((noinline)) void fn_009cd910(X86 *RECOMP_CTX c) {
    {   /* 009cd910 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cd915u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9cd910u; recomp_jump(c, 0x9cd915u); return;
}
__attribute__((noinline)) void fn_009cd915(X86 *RECOMP_CTX c) {
    wr32(0xb49d5cu, (uint32_t)(c->r[0]));  /* 009cd915 MOV dword ptr [0xb49d5c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cd91a RET */
}
__attribute__((noinline)) void fn_009cd920(X86 *RECOMP_CTX c) {
    {   /* 009cd920 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cd925u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9cd920u; recomp_jump(c, 0x9cd925u); return;
}
__attribute__((noinline)) void fn_009cd925(X86 *RECOMP_CTX c) {
    wr32(0xb49d3cu, (uint32_t)(c->r[0]));  /* 009cd925 MOV dword ptr [0xb49d3c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cd92a RET */
}
__attribute__((noinline)) void fn_009cd930(X86 *RECOMP_CTX c) {
    {   /* 009cd930 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cd935u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9cd930u; recomp_jump(c, 0x9cd935u); return;
}
__attribute__((noinline)) void fn_009cd935(X86 *RECOMP_CTX c) {
    wr32(0xb49d10u, (uint32_t)(c->r[0]));  /* 009cd935 MOV dword ptr [0xb49d10],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cd93a RET */
}
__attribute__((noinline)) void fn_009cd940(X86 *RECOMP_CTX c) {
    {   /* 009cd940 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cd945u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9cd940u; recomp_jump(c, 0x9cd945u); return;
}
__attribute__((noinline)) void fn_009cd945(X86 *RECOMP_CTX c) {
    wr32(0xb49d54u, (uint32_t)(c->r[0]));  /* 009cd945 MOV dword ptr [0xb49d54],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cd94a RET */
}
__attribute__((noinline)) void fn_009cd950(X86 *RECOMP_CTX c) {
    {   /* 009cd950 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cd955u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9cd950u; recomp_jump(c, 0x9cd955u); return;
}
__attribute__((noinline)) void fn_009cd955(X86 *RECOMP_CTX c) {
    wr32(0xb49d08u, (uint32_t)(c->r[0]));  /* 009cd955 MOV dword ptr [0xb49d08],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cd95a RET */
}
__attribute__((noinline)) void fn_009cd960(X86 *RECOMP_CTX c) {
    {   /* 009cd960 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cd965u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9cd960u; recomp_jump(c, 0x9cd965u); return;
}
__attribute__((noinline)) void fn_009cd965(X86 *RECOMP_CTX c) {
    wr32(0xb49d24u, (uint32_t)(c->r[0]));  /* 009cd965 MOV dword ptr [0xb49d24],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cd96a RET */
}
__attribute__((noinline)) void fn_009cd970(X86 *RECOMP_CTX c) {
    {   /* 009cd970 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cd975u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9cd970u; recomp_jump(c, 0x9cd975u); return;
}
__attribute__((noinline)) void fn_009cd975(X86 *RECOMP_CTX c) {
    wr32(0xb49d34u, (uint32_t)(c->r[0]));  /* 009cd975 MOV dword ptr [0xb49d34],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cd97a RET */
}
__attribute__((noinline)) void fn_009cd980(X86 *RECOMP_CTX c) {
    {   /* 009cd980 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cd985u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9cd980u; recomp_jump(c, 0x9cd985u); return;
}
__attribute__((noinline)) void fn_009cd985(X86 *RECOMP_CTX c) {
    wr32(0xb49d30u, (uint32_t)(c->r[0]));  /* 009cd985 MOV dword ptr [0xb49d30],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cd98a RET */
}
__attribute__((noinline)) void fn_009cd990(X86 *RECOMP_CTX c) {
    {   /* 009cd990 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cd995u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9cd990u; recomp_jump(c, 0x9cd995u); return;
}
__attribute__((noinline)) void fn_009cd995(X86 *RECOMP_CTX c) {
    wr32(0xb49d38u, (uint32_t)(c->r[0]));  /* 009cd995 MOV dword ptr [0xb49d38],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cd99a RET */
}
__attribute__((noinline)) void fn_009cd9a0(X86 *RECOMP_CTX c) {
    {   /* 009cd9a0 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cd9a5u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9cd9a0u; recomp_jump(c, 0x9cd9a5u); return;
}
__attribute__((noinline)) void fn_009cd9a5(X86 *RECOMP_CTX c) {
    wr32(0xb49d2cu, (uint32_t)(c->r[0]));  /* 009cd9a5 MOV dword ptr [0xb49d2c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cd9aa RET */
}
__attribute__((noinline)) void fn_009cd9b0(X86 *RECOMP_CTX c) {
    {   /* 009cd9b0 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cd9b5u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9cd9b0u; recomp_jump(c, 0x9cd9b5u); return;
}
__attribute__((noinline)) void fn_009cd9b5(X86 *RECOMP_CTX c) {
    wr32(0xb49d18u, (uint32_t)(c->r[0]));  /* 009cd9b5 MOV dword ptr [0xb49d18],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cd9ba RET */
}
__attribute__((noinline)) void fn_009cd9c0(X86 *RECOMP_CTX c) {
    {   /* 009cd9c0 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cd9c5u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9cd9c0u; recomp_jump(c, 0x9cd9c5u); return;
}
__attribute__((noinline)) void fn_009cd9c5(X86 *RECOMP_CTX c) {
    wr32(0xb49d40u, (uint32_t)(c->r[0]));  /* 009cd9c5 MOV dword ptr [0xb49d40],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cd9ca RET */
}
__attribute__((noinline)) void fn_009cd9d0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb49d50u;  /* 009cd9d0 MOV ECX,0xb49d50 */
    c->eip = 0x9cd9d5u; recomp_jump(c, 0x6f0c20u); return;  /* 009cd9d5 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009cd9e0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb49cfcu;  /* 009cd9e0 MOV ECX,0xb49cfc */
    c->eip = 0x9cd9e5u; recomp_jump(c, 0x721d00u); return;  /* 009cd9e5 JMP 0x721d00 */
}
__attribute__((noinline)) void fn_009cd9f0(X86 *RECOMP_CTX c) {
    {   /* 009cd9f0 PUSH 0xb4bd74 */
        uint32_t v_ = 0xb4bd74u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009cd9f5 PUSH 0xa3d4bc */
        uint32_t v_ = 0xa3d4bcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb49d44u;  /* 009cd9fa MOV ECX,0xb49d44 */
    {   /* 009cd9ff CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cda04u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9cd9ffu; recomp_jump(c, 0x9cda04u); return;
}
__attribute__((noinline)) void fn_009cda04(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cda04 RET */
}
__attribute__((noinline)) void fn_009cda10(X86 *RECOMP_CTX c) {
    {   /* 009cda10 PUSH 0xb48a0c */
        uint32_t v_ = 0xb48a0cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009cda15 PUSH 0xa41ad0 */
        uint32_t v_ = 0xa41ad0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb49d60u;  /* 009cda1a MOV ECX,0xb49d60 */
    {   /* 009cda1f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cda24u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9cda1fu; recomp_jump(c, 0x9cda24u); return;
}
__attribute__((noinline)) void fn_009cda24(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cda24 RET */
}
__attribute__((noinline)) void fn_009cda30(X86 *RECOMP_CTX c) {
    {   /* 009cda30 CALL 0x76e0e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cda35u);
        recomp_call(c, 0x76e0e0u);
    }
    c->eip = 0x9cda30u; recomp_jump(c, 0x9cda35u); return;
}
__attribute__((noinline)) void fn_009cda35(X86 *RECOMP_CTX c) {
    wr32(0xb49dccu, (uint32_t)(0xa41ba4u));  /* 009cda35 MOV dword ptr [0xb49dcc],0xa41ba4 */
    wr32(0xb49dd0u, (uint32_t)(0x76e0c0u));  /* 009cda3f MOV dword ptr [0xb49dd0],0x76e0c0 */
    wr32(0xb49dd4u, (uint32_t)(c->r[0]));  /* 009cda49 MOV dword ptr [0xb49dd4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cda4e RET */
}
__attribute__((noinline)) void fn_009cda50(X86 *RECOMP_CTX c) {
    {   /* 009cda50 PUSH 0xb492fc */
        uint32_t v_ = 0xb492fcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009cda55 PUSH 0xa39fe4 */
        uint32_t v_ = 0xa39fe4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb49ddcu;  /* 009cda5a MOV ECX,0xb49ddc */
    {   /* 009cda5f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cda64u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9cda5fu; recomp_jump(c, 0x9cda64u); return;
}
__attribute__((noinline)) void fn_009cda64(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cda64 RET */
}
__attribute__((noinline)) void fn_009cda70(X86 *RECOMP_CTX c) {
    {   /* 009cda70 PUSH 0xb48c80 */
        uint32_t v_ = 0xb48c80u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009cda75 PUSH 0xa41ce0 */
        uint32_t v_ = 0xa41ce0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb49de8u;  /* 009cda7a MOV ECX,0xb49de8 */
    {   /* 009cda7f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cda84u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9cda7fu; recomp_jump(c, 0x9cda84u); return;
}
__attribute__((noinline)) void fn_009cda84(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cda84 RET */
}
__attribute__((noinline)) void fn_009cda90(X86 *RECOMP_CTX c) {
    {   /* 009cda90 PUSH 0xb48a0c */
        uint32_t v_ = 0xb48a0cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009cda95 PUSH 0xa3b484 */
        uint32_t v_ = 0xa3b484u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb49df0u;  /* 009cda9a MOV ECX,0xb49df0 */
    {   /* 009cda9f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cdaa4u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9cda9fu; recomp_jump(c, 0x9cdaa4u); return;
}
__attribute__((noinline)) void fn_009cdaa4(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cdaa4 RET */
}
__attribute__((noinline)) void fn_009cdab0(X86 *RECOMP_CTX c) {
    {   /* 009cdab0 PUSH 0xb497d0 */
        uint32_t v_ = 0xb497d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009cdab5 PUSH 0xa3a070 */
        uint32_t v_ = 0xa3a070u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb49dfcu;  /* 009cdaba MOV ECX,0xb49dfc */
    {   /* 009cdabf CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cdac4u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9cdabfu; recomp_jump(c, 0x9cdac4u); return;
}
__attribute__((noinline)) void fn_009cdac4(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cdac4 RET */
}
__attribute__((noinline)) void fn_009cdad0(X86 *RECOMP_CTX c) {
    {   /* 009cdad0 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cdad5u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9cdad0u; recomp_jump(c, 0x9cdad5u); return;
}
__attribute__((noinline)) void fn_009cdad5(X86 *RECOMP_CTX c) {
    wr32(0xb49e28u, (uint32_t)(c->r[0]));  /* 009cdad5 MOV dword ptr [0xb49e28],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cdada RET */
}
__attribute__((noinline)) void fn_009cdae0(X86 *RECOMP_CTX c) {
    {   /* 009cdae0 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cdae5u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9cdae0u; recomp_jump(c, 0x9cdae5u); return;
}
__attribute__((noinline)) void fn_009cdae5(X86 *RECOMP_CTX c) {
    wr32(0xb49e0cu, (uint32_t)(c->r[0]));  /* 009cdae5 MOV dword ptr [0xb49e0c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cdaea RET */
}
__attribute__((noinline)) void fn_009cdaf0(X86 *RECOMP_CTX c) {
    {   /* 009cdaf0 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cdaf5u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9cdaf0u; recomp_jump(c, 0x9cdaf5u); return;
}
__attribute__((noinline)) void fn_009cdaf5(X86 *RECOMP_CTX c) {
    wr32(0xb49e24u, (uint32_t)(c->r[0]));  /* 009cdaf5 MOV dword ptr [0xb49e24],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cdafa RET */
}
__attribute__((noinline)) void fn_009cdb00(X86 *RECOMP_CTX c) {
    {   /* 009cdb00 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cdb05u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9cdb00u; recomp_jump(c, 0x9cdb05u); return;
}
__attribute__((noinline)) void fn_009cdb05(X86 *RECOMP_CTX c) {
    wr32(0xb49e54u, (uint32_t)(c->r[0]));  /* 009cdb05 MOV dword ptr [0xb49e54],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cdb0a RET */
}
__attribute__((noinline)) void fn_009cdb10(X86 *RECOMP_CTX c) {
    {   /* 009cdb10 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cdb15u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9cdb10u; recomp_jump(c, 0x9cdb15u); return;
}
__attribute__((noinline)) void fn_009cdb15(X86 *RECOMP_CTX c) {
    wr32(0xb49e30u, (uint32_t)(c->r[0]));  /* 009cdb15 MOV dword ptr [0xb49e30],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cdb1a RET */
}
__attribute__((noinline)) void fn_009cdb20(X86 *RECOMP_CTX c) {
    {   /* 009cdb20 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cdb25u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9cdb20u; recomp_jump(c, 0x9cdb25u); return;
}
__attribute__((noinline)) void fn_009cdb25(X86 *RECOMP_CTX c) {
    wr32(0xb49e08u, (uint32_t)(c->r[0]));  /* 009cdb25 MOV dword ptr [0xb49e08],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cdb2a RET */
}
__attribute__((noinline)) void fn_009cdb30(X86 *RECOMP_CTX c) {
    {   /* 009cdb30 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cdb35u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9cdb30u; recomp_jump(c, 0x9cdb35u); return;
}
__attribute__((noinline)) void fn_009cdb35(X86 *RECOMP_CTX c) {
    wr32(0xb49e60u, (uint32_t)(c->r[0]));  /* 009cdb35 MOV dword ptr [0xb49e60],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cdb3a RET */
}
__attribute__((noinline)) void fn_009cdb40(X86 *RECOMP_CTX c) {
    {   /* 009cdb40 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cdb45u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9cdb40u; recomp_jump(c, 0x9cdb45u); return;
}
__attribute__((noinline)) void fn_009cdb45(X86 *RECOMP_CTX c) {
    wr32(0xb49e14u, (uint32_t)(c->r[0]));  /* 009cdb45 MOV dword ptr [0xb49e14],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cdb4a RET */
}
__attribute__((noinline)) void fn_009cdb50(X86 *RECOMP_CTX c) {
    {   /* 009cdb50 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cdb55u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9cdb50u; recomp_jump(c, 0x9cdb55u); return;
}
__attribute__((noinline)) void fn_009cdb55(X86 *RECOMP_CTX c) {
    wr32(0xb49e1cu, (uint32_t)(c->r[0]));  /* 009cdb55 MOV dword ptr [0xb49e1c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cdb5a RET */
}
__attribute__((noinline)) void fn_009cdb60(X86 *RECOMP_CTX c) {
    {   /* 009cdb60 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cdb65u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9cdb60u; recomp_jump(c, 0x9cdb65u); return;
}
__attribute__((noinline)) void fn_009cdb65(X86 *RECOMP_CTX c) {
    wr32(0xb49e64u, (uint32_t)(c->r[0]));  /* 009cdb65 MOV dword ptr [0xb49e64],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cdb6a RET */
}
__attribute__((noinline)) void fn_009cdb70(X86 *RECOMP_CTX c) {
    {   /* 009cdb70 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cdb75u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9cdb70u; recomp_jump(c, 0x9cdb75u); return;
}
__attribute__((noinline)) void fn_009cdb75(X86 *RECOMP_CTX c) {
    wr32(0xb49e44u, (uint32_t)(c->r[0]));  /* 009cdb75 MOV dword ptr [0xb49e44],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cdb7a RET */
}
__attribute__((noinline)) void fn_009cdb80(X86 *RECOMP_CTX c) {
    {   /* 009cdb80 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cdb85u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9cdb80u; recomp_jump(c, 0x9cdb85u); return;
}
__attribute__((noinline)) void fn_009cdb85(X86 *RECOMP_CTX c) {
    wr32(0xb49e18u, (uint32_t)(c->r[0]));  /* 009cdb85 MOV dword ptr [0xb49e18],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cdb8a RET */
}
__attribute__((noinline)) void fn_009cdb90(X86 *RECOMP_CTX c) {
    {   /* 009cdb90 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cdb95u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9cdb90u; recomp_jump(c, 0x9cdb95u); return;
}
__attribute__((noinline)) void fn_009cdb95(X86 *RECOMP_CTX c) {
    wr32(0xb49e5cu, (uint32_t)(c->r[0]));  /* 009cdb95 MOV dword ptr [0xb49e5c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cdb9a RET */
}
__attribute__((noinline)) void fn_009cdba0(X86 *RECOMP_CTX c) {
    {   /* 009cdba0 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cdba5u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9cdba0u; recomp_jump(c, 0x9cdba5u); return;
}
__attribute__((noinline)) void fn_009cdba5(X86 *RECOMP_CTX c) {
    wr32(0xb49e10u, (uint32_t)(c->r[0]));  /* 009cdba5 MOV dword ptr [0xb49e10],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cdbaa RET */
}
__attribute__((noinline)) void fn_009cdbb0(X86 *RECOMP_CTX c) {
    {   /* 009cdbb0 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cdbb5u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9cdbb0u; recomp_jump(c, 0x9cdbb5u); return;
}
__attribute__((noinline)) void fn_009cdbb5(X86 *RECOMP_CTX c) {
    wr32(0xb49e2cu, (uint32_t)(c->r[0]));  /* 009cdbb5 MOV dword ptr [0xb49e2c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cdbba RET */
}
__attribute__((noinline)) void fn_009cdbc0(X86 *RECOMP_CTX c) {
    {   /* 009cdbc0 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cdbc5u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9cdbc0u; recomp_jump(c, 0x9cdbc5u); return;
}
__attribute__((noinline)) void fn_009cdbc5(X86 *RECOMP_CTX c) {
    wr32(0xb49e3cu, (uint32_t)(c->r[0]));  /* 009cdbc5 MOV dword ptr [0xb49e3c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cdbca RET */
}
__attribute__((noinline)) void fn_009cdbd0(X86 *RECOMP_CTX c) {
    {   /* 009cdbd0 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cdbd5u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9cdbd0u; recomp_jump(c, 0x9cdbd5u); return;
}
__attribute__((noinline)) void fn_009cdbd5(X86 *RECOMP_CTX c) {
    wr32(0xb49e38u, (uint32_t)(c->r[0]));  /* 009cdbd5 MOV dword ptr [0xb49e38],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cdbda RET */
}
__attribute__((noinline)) void fn_009cdbe0(X86 *RECOMP_CTX c) {
    {   /* 009cdbe0 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cdbe5u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9cdbe0u; recomp_jump(c, 0x9cdbe5u); return;
}
__attribute__((noinline)) void fn_009cdbe5(X86 *RECOMP_CTX c) {
    wr32(0xb49e40u, (uint32_t)(c->r[0]));  /* 009cdbe5 MOV dword ptr [0xb49e40],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cdbea RET */
}
__attribute__((noinline)) void fn_009cdbf0(X86 *RECOMP_CTX c) {
    {   /* 009cdbf0 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cdbf5u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9cdbf0u; recomp_jump(c, 0x9cdbf5u); return;
}
__attribute__((noinline)) void fn_009cdbf5(X86 *RECOMP_CTX c) {
    wr32(0xb49e34u, (uint32_t)(c->r[0]));  /* 009cdbf5 MOV dword ptr [0xb49e34],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cdbfa RET */
}
__attribute__((noinline)) void fn_009cdc00(X86 *RECOMP_CTX c) {
    {   /* 009cdc00 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cdc05u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9cdc00u; recomp_jump(c, 0x9cdc05u); return;
}
__attribute__((noinline)) void fn_009cdc05(X86 *RECOMP_CTX c) {
    wr32(0xb49e20u, (uint32_t)(c->r[0]));  /* 009cdc05 MOV dword ptr [0xb49e20],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cdc0a RET */
}
__attribute__((noinline)) void fn_009cdc10(X86 *RECOMP_CTX c) {
    {   /* 009cdc10 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cdc15u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9cdc10u; recomp_jump(c, 0x9cdc15u); return;
}
__attribute__((noinline)) void fn_009cdc15(X86 *RECOMP_CTX c) {
    wr32(0xb49e48u, (uint32_t)(c->r[0]));  /* 009cdc15 MOV dword ptr [0xb49e48],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cdc1a RET */
}
__attribute__((noinline)) void fn_009cdc20(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb49e58u;  /* 009cdc20 MOV ECX,0xb49e58 */
    c->eip = 0x9cdc25u; recomp_jump(c, 0x6f0c20u); return;  /* 009cdc25 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009cdc30(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb49e04u;  /* 009cdc30 MOV ECX,0xb49e04 */
    c->eip = 0x9cdc35u; recomp_jump(c, 0x721d00u); return;  /* 009cdc35 JMP 0x721d00 */
}
__attribute__((noinline)) void fn_009cdc40(X86 *RECOMP_CTX c) {
    {   /* 009cdc40 PUSH 0xb4bd74 */
        uint32_t v_ = 0xb4bd74u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009cdc45 PUSH 0xa3d318 */
        uint32_t v_ = 0xa3d318u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb49e4cu;  /* 009cdc4a MOV ECX,0xb49e4c */
    {   /* 009cdc4f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cdc54u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9cdc4fu; recomp_jump(c, 0x9cdc54u); return;
}
__attribute__((noinline)) void fn_009cdc54(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cdc54 RET */
}
__attribute__((noinline)) void fn_009cdc60(X86 *RECOMP_CTX c) {
    {   /* 009cdc60 PUSH 0xb493c0 */
        uint32_t v_ = 0xb493c0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009cdc65 PUSH 0xa41f30 */
        uint32_t v_ = 0xa41f30u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb49e78u;  /* 009cdc6a MOV ECX,0xb49e78 */
    {   /* 009cdc6f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cdc74u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9cdc6fu; recomp_jump(c, 0x9cdc74u); return;
}
__attribute__((noinline)) void fn_009cdc74(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cdc74 RET */
}
__attribute__((noinline)) void fn_009cdc80(X86 *RECOMP_CTX c) {
    {   /* 009cdc80 PUSH 0xb49790 */
        uint32_t v_ = 0xb49790u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009cdc85 PUSH 0xa41f98 */
        uint32_t v_ = 0xa41f98u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb49e80u;  /* 009cdc8a MOV ECX,0xb49e80 */
    {   /* 009cdc8f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cdc94u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9cdc8fu; recomp_jump(c, 0x9cdc94u); return;
}
__attribute__((noinline)) void fn_009cdc94(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cdc94 RET */
}
__attribute__((noinline)) void fn_009cdca0(X86 *RECOMP_CTX c) {
    {   /* 009cdca0 PUSH 0xae7d38 */
        uint32_t v_ = 0xae7d38u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009cdca5 PUSH 0xa42038 */
        uint32_t v_ = 0xa42038u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb49e88u;  /* 009cdcaa MOV ECX,0xb49e88 */
    {   /* 009cdcaf CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cdcb4u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9cdcafu; recomp_jump(c, 0x9cdcb4u); return;
}
__attribute__((noinline)) void fn_009cdcb4(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cdcb4 RET */
}
__attribute__((noinline)) void fn_009cdcc0(X86 *RECOMP_CTX c) {
    {   /* 009cdcc0 SUB ESP,0x18 */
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
    wr32((c->r[4] + 0x4u), (uint32_t)(0x0u));  /* 009cdcc3 MOV dword ptr [ESP + 0x4],0x0 */
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 009cdccb MOV ECX,dword ptr [ESP + 0x4] */
    wr32((c->r[4] + 0x8u), (uint32_t)(0x3f800000u));  /* 009cdccf MOV dword ptr [ESP + 0x8],0x3f800000 */
    c->r[2] = rd32((c->r[4] + 0x8u));  /* 009cdcd7 MOV EDX,dword ptr [ESP + 0x8] */
    wr32(c->r[4], (uint32_t)(0x0u));  /* 009cdcdb MOV dword ptr [ESP],0x0 */
    c->r[0] = rd32(c->r[4]);  /* 009cdce2 MOV EAX,dword ptr [ESP] */
    wr32(0xb49e9cu, (uint32_t)(c->r[1]));  /* 009cdce5 MOV dword ptr [0xb49e9c],ECX */
    wr32((c->r[4] + 0x10u), (uint32_t)(0x3f000000u));  /* 009cdceb MOV dword ptr [ESP + 0x10],0x3f000000 */
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 009cdcf3 MOV ECX,dword ptr [ESP + 0x10] */
    wr32((c->r[4] + 0x14u), (uint32_t)(0x3f000000u));  /* 009cdcf7 MOV dword ptr [ESP + 0x14],0x3f000000 */
    wr32((c->r[4] + 0xcu), (uint32_t)(0x3f800000u));  /* 009cdcff MOV dword ptr [ESP + 0xc],0x3f800000 */
    wr32(0xb49e98u, (uint32_t)(c->r[0]));  /* 009cdd07 MOV dword ptr [0xb49e98],EAX */
    c->r[0] = rd32((c->r[4] + 0xcu));  /* 009cdd0c MOV EAX,dword ptr [ESP + 0xc] */
    wr32(0xb49ea4u, (uint32_t)(c->r[2]));  /* 009cdd10 MOV dword ptr [0xb49ea4],EDX */
    c->r[2] = rd32((c->r[4] + 0x14u));  /* 009cdd16 MOV EDX,dword ptr [ESP + 0x14] */
    wr32(0xb49eacu, (uint32_t)(c->r[1]));  /* 009cdd1a MOV dword ptr [0xb49eac],ECX */
    wr32(0xb49ea8u, (uint32_t)(c->r[0]));  /* 009cdd20 MOV dword ptr [0xb49ea8],EAX */
    wr32(0xb49eb0u, (uint32_t)(c->r[2]));  /* 009cdd25 MOV dword ptr [0xb49eb0],EDX */
    c->r[1] = 0xb49e98u;  /* 009cdd2b MOV ECX,0xb49e98 */
    {   /* 009cdd30 ADD ESP,0x18 */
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
    c->eip = 0x9cdd33u; recomp_jump(c, 0x7728e0u); return;  /* 009cdd33 JMP 0x7728e0 */
}
__attribute__((noinline)) void fn_009cdd40(X86 *RECOMP_CTX c) {
    {   /* 009cdd40 PUSH 0xae7d38 */
        uint32_t v_ = 0xae7d38u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009cdd45 PUSH 0xa420a8 */
        uint32_t v_ = 0xa420a8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb49ee0u;  /* 009cdd4a MOV ECX,0xb49ee0 */
    {   /* 009cdd4f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cdd54u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9cdd4fu; recomp_jump(c, 0x9cdd54u); return;
}
__attribute__((noinline)) void fn_009cdd54(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cdd54 RET */
}
__attribute__((noinline)) void fn_009cdd60(X86 *RECOMP_CTX c) {
    {   /* 009cdd60 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009cdd62 PUSH 0xa42144 */
        uint32_t v_ = 0xa42144u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb49eecu;  /* 009cdd67 MOV ECX,0xb49eec */
    {   /* 009cdd6c CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cdd71u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9cdd6cu; recomp_jump(c, 0x9cdd71u); return;
}
__attribute__((noinline)) void fn_009cdd71(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cdd71 RET */
}
__attribute__((noinline)) void fn_009cdd80(X86 *RECOMP_CTX c) {
    {   /* 009cdd80 PUSH 0xb49394 */
        uint32_t v_ = 0xb49394u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009cdd85 PUSH 0xa421ac */
        uint32_t v_ = 0xa421acu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb49ef4u;  /* 009cdd8a MOV ECX,0xb49ef4 */
    {   /* 009cdd8f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cdd94u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9cdd8fu; recomp_jump(c, 0x9cdd94u); return;
}
__attribute__((noinline)) void fn_009cdd94(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cdd94 RET */
}
__attribute__((noinline)) void fn_009cdda0(X86 *RECOMP_CTX c) {
    {   /* 009cdda0 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cdda5u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9cdda0u; recomp_jump(c, 0x9cdda5u); return;
}
__attribute__((noinline)) void fn_009cdda5(X86 *RECOMP_CTX c) {
    wr32(0xb4a608u, (uint32_t)(c->r[0]));  /* 009cdda5 MOV dword ptr [0xb4a608],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cddaa RET */
}
__attribute__((noinline)) void fn_009cddb0(X86 *RECOMP_CTX c) {
    {   /* 009cddb0 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cddb5u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9cddb0u; recomp_jump(c, 0x9cddb5u); return;
}
__attribute__((noinline)) void fn_009cddb5(X86 *RECOMP_CTX c) {
    wr32(0xb4a5ecu, (uint32_t)(c->r[0]));  /* 009cddb5 MOV dword ptr [0xb4a5ec],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cddba RET */
}
__attribute__((noinline)) void fn_009cddc0(X86 *RECOMP_CTX c) {
    {   /* 009cddc0 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cddc5u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9cddc0u; recomp_jump(c, 0x9cddc5u); return;
}
__attribute__((noinline)) void fn_009cddc5(X86 *RECOMP_CTX c) {
    wr32(0xb4a604u, (uint32_t)(c->r[0]));  /* 009cddc5 MOV dword ptr [0xb4a604],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cddca RET */
}
__attribute__((noinline)) void fn_009cddd0(X86 *RECOMP_CTX c) {
    {   /* 009cddd0 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cddd5u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9cddd0u; recomp_jump(c, 0x9cddd5u); return;
}
__attribute__((noinline)) void fn_009cddd5(X86 *RECOMP_CTX c) {
    wr32(0xb4a62cu, (uint32_t)(c->r[0]));  /* 009cddd5 MOV dword ptr [0xb4a62c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cddda RET */
}
__attribute__((noinline)) void fn_009cdde0(X86 *RECOMP_CTX c) {
    {   /* 009cdde0 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cdde5u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9cdde0u; recomp_jump(c, 0x9cdde5u); return;
}
__attribute__((noinline)) void fn_009cdde5(X86 *RECOMP_CTX c) {
    wr32(0xb4a610u, (uint32_t)(c->r[0]));  /* 009cdde5 MOV dword ptr [0xb4a610],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cddea RET */
}
__attribute__((noinline)) void fn_009cddf0(X86 *RECOMP_CTX c) {
    {   /* 009cddf0 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cddf5u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9cddf0u; recomp_jump(c, 0x9cddf5u); return;
}
__attribute__((noinline)) void fn_009cddf5(X86 *RECOMP_CTX c) {
    wr32(0xb4a5e8u, (uint32_t)(c->r[0]));  /* 009cddf5 MOV dword ptr [0xb4a5e8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cddfa RET */
}
__attribute__((noinline)) void fn_009cde00(X86 *RECOMP_CTX c) {
    {   /* 009cde00 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cde05u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9cde00u; recomp_jump(c, 0x9cde05u); return;
}
__attribute__((noinline)) void fn_009cde05(X86 *RECOMP_CTX c) {
    wr32(0xb4a638u, (uint32_t)(c->r[0]));  /* 009cde05 MOV dword ptr [0xb4a638],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cde0a RET */
}
__attribute__((noinline)) void fn_009cde10(X86 *RECOMP_CTX c) {
    {   /* 009cde10 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cde15u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9cde10u; recomp_jump(c, 0x9cde15u); return;
}
__attribute__((noinline)) void fn_009cde15(X86 *RECOMP_CTX c) {
    wr32(0xb4a5f4u, (uint32_t)(c->r[0]));  /* 009cde15 MOV dword ptr [0xb4a5f4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cde1a RET */
}
__attribute__((noinline)) void fn_009cde20(X86 *RECOMP_CTX c) {
    {   /* 009cde20 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cde25u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9cde20u; recomp_jump(c, 0x9cde25u); return;
}
__attribute__((noinline)) void fn_009cde25(X86 *RECOMP_CTX c) {
    wr32(0xb4a5fcu, (uint32_t)(c->r[0]));  /* 009cde25 MOV dword ptr [0xb4a5fc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cde2a RET */
}
__attribute__((noinline)) void fn_009cde30(X86 *RECOMP_CTX c) {
    {   /* 009cde30 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cde35u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9cde30u; recomp_jump(c, 0x9cde35u); return;
}
__attribute__((noinline)) void fn_009cde35(X86 *RECOMP_CTX c) {
    wr32(0xb4a63cu, (uint32_t)(c->r[0]));  /* 009cde35 MOV dword ptr [0xb4a63c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cde3a RET */
}
__attribute__((noinline)) void fn_009cde40(X86 *RECOMP_CTX c) {
    {   /* 009cde40 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cde45u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9cde40u; recomp_jump(c, 0x9cde45u); return;
}
__attribute__((noinline)) void fn_009cde45(X86 *RECOMP_CTX c) {
    wr32(0xb4a624u, (uint32_t)(c->r[0]));  /* 009cde45 MOV dword ptr [0xb4a624],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cde4a RET */
}
__attribute__((noinline)) void fn_009cde50(X86 *RECOMP_CTX c) {
    {   /* 009cde50 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cde55u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9cde50u; recomp_jump(c, 0x9cde55u); return;
}
__attribute__((noinline)) void fn_009cde55(X86 *RECOMP_CTX c) {
    wr32(0xb4a5f8u, (uint32_t)(c->r[0]));  /* 009cde55 MOV dword ptr [0xb4a5f8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cde5a RET */
}
__attribute__((noinline)) void fn_009cde60(X86 *RECOMP_CTX c) {
    {   /* 009cde60 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cde65u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9cde60u; recomp_jump(c, 0x9cde65u); return;
}
__attribute__((noinline)) void fn_009cde65(X86 *RECOMP_CTX c) {
    wr32(0xb4a634u, (uint32_t)(c->r[0]));  /* 009cde65 MOV dword ptr [0xb4a634],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cde6a RET */
}
__attribute__((noinline)) void fn_009cde70(X86 *RECOMP_CTX c) {
    {   /* 009cde70 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cde75u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9cde70u; recomp_jump(c, 0x9cde75u); return;
}
__attribute__((noinline)) void fn_009cde75(X86 *RECOMP_CTX c) {
    wr32(0xb4a5f0u, (uint32_t)(c->r[0]));  /* 009cde75 MOV dword ptr [0xb4a5f0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cde7a RET */
}
__attribute__((noinline)) void fn_009cde80(X86 *RECOMP_CTX c) {
    {   /* 009cde80 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cde85u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9cde80u; recomp_jump(c, 0x9cde85u); return;
}
__attribute__((noinline)) void fn_009cde85(X86 *RECOMP_CTX c) {
    wr32(0xb4a60cu, (uint32_t)(c->r[0]));  /* 009cde85 MOV dword ptr [0xb4a60c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cde8a RET */
}
__attribute__((noinline)) void fn_009cde90(X86 *RECOMP_CTX c) {
    {   /* 009cde90 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cde95u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9cde90u; recomp_jump(c, 0x9cde95u); return;
}
__attribute__((noinline)) void fn_009cde95(X86 *RECOMP_CTX c) {
    wr32(0xb4a61cu, (uint32_t)(c->r[0]));  /* 009cde95 MOV dword ptr [0xb4a61c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cde9a RET */
}
__attribute__((noinline)) void fn_009cdea0(X86 *RECOMP_CTX c) {
    {   /* 009cdea0 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cdea5u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9cdea0u; recomp_jump(c, 0x9cdea5u); return;
}
__attribute__((noinline)) void fn_009cdea5(X86 *RECOMP_CTX c) {
    wr32(0xb4a618u, (uint32_t)(c->r[0]));  /* 009cdea5 MOV dword ptr [0xb4a618],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cdeaa RET */
}
__attribute__((noinline)) void fn_009cdeb0(X86 *RECOMP_CTX c) {
    {   /* 009cdeb0 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cdeb5u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9cdeb0u; recomp_jump(c, 0x9cdeb5u); return;
}
__attribute__((noinline)) void fn_009cdeb5(X86 *RECOMP_CTX c) {
    wr32(0xb4a620u, (uint32_t)(c->r[0]));  /* 009cdeb5 MOV dword ptr [0xb4a620],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cdeba RET */
}
__attribute__((noinline)) void fn_009cdec0(X86 *RECOMP_CTX c) {
    {   /* 009cdec0 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cdec5u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9cdec0u; recomp_jump(c, 0x9cdec5u); return;
}
__attribute__((noinline)) void fn_009cdec5(X86 *RECOMP_CTX c) {
    wr32(0xb4a614u, (uint32_t)(c->r[0]));  /* 009cdec5 MOV dword ptr [0xb4a614],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cdeca RET */
}
__attribute__((noinline)) void fn_009cded0(X86 *RECOMP_CTX c) {
    {   /* 009cded0 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cded5u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9cded0u; recomp_jump(c, 0x9cded5u); return;
}
__attribute__((noinline)) void fn_009cded5(X86 *RECOMP_CTX c) {
    wr32(0xb4a600u, (uint32_t)(c->r[0]));  /* 009cded5 MOV dword ptr [0xb4a600],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cdeda RET */
}
__attribute__((noinline)) void fn_009cdee0(X86 *RECOMP_CTX c) {
    {   /* 009cdee0 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cdee5u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9cdee0u; recomp_jump(c, 0x9cdee5u); return;
}
__attribute__((noinline)) void fn_009cdee5(X86 *RECOMP_CTX c) {
    wr32(0xb4a628u, (uint32_t)(c->r[0]));  /* 009cdee5 MOV dword ptr [0xb4a628],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cdeea RET */
}
__attribute__((noinline)) void fn_009cdef0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb4a630u;  /* 009cdef0 MOV ECX,0xb4a630 */
    c->eip = 0x9cdef5u; recomp_jump(c, 0x6f0c20u); return;  /* 009cdef5 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009cdf00(X86 *RECOMP_CTX c) {
    {   /* 009cdf00 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cdf05u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9cdf00u; recomp_jump(c, 0x9cdf05u); return;
}
__attribute__((noinline)) void fn_009cdf05(X86 *RECOMP_CTX c) {
    wr32(0xb4a660u, (uint32_t)(c->r[0]));  /* 009cdf05 MOV dword ptr [0xb4a660],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cdf0a RET */
}
__attribute__((noinline)) void fn_009cdf10(X86 *RECOMP_CTX c) {
    {   /* 009cdf10 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cdf15u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9cdf10u; recomp_jump(c, 0x9cdf15u); return;
}
__attribute__((noinline)) void fn_009cdf15(X86 *RECOMP_CTX c) {
    wr32(0xb4a644u, (uint32_t)(c->r[0]));  /* 009cdf15 MOV dword ptr [0xb4a644],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cdf1a RET */
}
__attribute__((noinline)) void fn_009cdf20(X86 *RECOMP_CTX c) {
    {   /* 009cdf20 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cdf25u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9cdf20u; recomp_jump(c, 0x9cdf25u); return;
}
__attribute__((noinline)) void fn_009cdf25(X86 *RECOMP_CTX c) {
    wr32(0xb4a65cu, (uint32_t)(c->r[0]));  /* 009cdf25 MOV dword ptr [0xb4a65c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cdf2a RET */
}
__attribute__((noinline)) void fn_009cdf30(X86 *RECOMP_CTX c) {
    {   /* 009cdf30 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cdf35u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9cdf30u; recomp_jump(c, 0x9cdf35u); return;
}
__attribute__((noinline)) void fn_009cdf35(X86 *RECOMP_CTX c) {
    wr32(0xb4a684u, (uint32_t)(c->r[0]));  /* 009cdf35 MOV dword ptr [0xb4a684],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cdf3a RET */
}
__attribute__((noinline)) void fn_009cdf40(X86 *RECOMP_CTX c) {
    {   /* 009cdf40 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cdf45u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9cdf40u; recomp_jump(c, 0x9cdf45u); return;
}
__attribute__((noinline)) void fn_009cdf45(X86 *RECOMP_CTX c) {
    wr32(0xb4a668u, (uint32_t)(c->r[0]));  /* 009cdf45 MOV dword ptr [0xb4a668],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cdf4a RET */
}
__attribute__((noinline)) void fn_009cdf50(X86 *RECOMP_CTX c) {
    {   /* 009cdf50 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cdf55u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9cdf50u; recomp_jump(c, 0x9cdf55u); return;
}
__attribute__((noinline)) void fn_009cdf55(X86 *RECOMP_CTX c) {
    wr32(0xb4a640u, (uint32_t)(c->r[0]));  /* 009cdf55 MOV dword ptr [0xb4a640],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cdf5a RET */
}
__attribute__((noinline)) void fn_009cdf60(X86 *RECOMP_CTX c) {
    {   /* 009cdf60 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cdf65u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9cdf60u; recomp_jump(c, 0x9cdf65u); return;
}
__attribute__((noinline)) void fn_009cdf65(X86 *RECOMP_CTX c) {
    wr32(0xb4a690u, (uint32_t)(c->r[0]));  /* 009cdf65 MOV dword ptr [0xb4a690],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cdf6a RET */
}
__attribute__((noinline)) void fn_009cdf70(X86 *RECOMP_CTX c) {
    {   /* 009cdf70 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cdf75u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9cdf70u; recomp_jump(c, 0x9cdf75u); return;
}
__attribute__((noinline)) void fn_009cdf75(X86 *RECOMP_CTX c) {
    wr32(0xb4a64cu, (uint32_t)(c->r[0]));  /* 009cdf75 MOV dword ptr [0xb4a64c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cdf7a RET */
}
__attribute__((noinline)) void fn_009cdf80(X86 *RECOMP_CTX c) {
    {   /* 009cdf80 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cdf85u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9cdf80u; recomp_jump(c, 0x9cdf85u); return;
}
__attribute__((noinline)) void fn_009cdf85(X86 *RECOMP_CTX c) {
    wr32(0xb4a654u, (uint32_t)(c->r[0]));  /* 009cdf85 MOV dword ptr [0xb4a654],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cdf8a RET */
}
__attribute__((noinline)) void fn_009cdf90(X86 *RECOMP_CTX c) {
    {   /* 009cdf90 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cdf95u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9cdf90u; recomp_jump(c, 0x9cdf95u); return;
}
__attribute__((noinline)) void fn_009cdf95(X86 *RECOMP_CTX c) {
    wr32(0xb4a694u, (uint32_t)(c->r[0]));  /* 009cdf95 MOV dword ptr [0xb4a694],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cdf9a RET */
}
__attribute__((noinline)) void fn_009cdfa0(X86 *RECOMP_CTX c) {
    {   /* 009cdfa0 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cdfa5u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9cdfa0u; recomp_jump(c, 0x9cdfa5u); return;
}
__attribute__((noinline)) void fn_009cdfa5(X86 *RECOMP_CTX c) {
    wr32(0xb4a67cu, (uint32_t)(c->r[0]));  /* 009cdfa5 MOV dword ptr [0xb4a67c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cdfaa RET */
}
__attribute__((noinline)) void fn_009cdfb0(X86 *RECOMP_CTX c) {
    {   /* 009cdfb0 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cdfb5u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9cdfb0u; recomp_jump(c, 0x9cdfb5u); return;
}
__attribute__((noinline)) void fn_009cdfb5(X86 *RECOMP_CTX c) {
    wr32(0xb4a650u, (uint32_t)(c->r[0]));  /* 009cdfb5 MOV dword ptr [0xb4a650],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cdfba RET */
}
__attribute__((noinline)) void fn_009cdfc0(X86 *RECOMP_CTX c) {
    {   /* 009cdfc0 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cdfc5u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9cdfc0u; recomp_jump(c, 0x9cdfc5u); return;
}
__attribute__((noinline)) void fn_009cdfc5(X86 *RECOMP_CTX c) {
    wr32(0xb4a68cu, (uint32_t)(c->r[0]));  /* 009cdfc5 MOV dword ptr [0xb4a68c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cdfca RET */
}
__attribute__((noinline)) void fn_009cdfd0(X86 *RECOMP_CTX c) {
    {   /* 009cdfd0 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cdfd5u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9cdfd0u; recomp_jump(c, 0x9cdfd5u); return;
}
__attribute__((noinline)) void fn_009cdfd5(X86 *RECOMP_CTX c) {
    wr32(0xb4a648u, (uint32_t)(c->r[0]));  /* 009cdfd5 MOV dword ptr [0xb4a648],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cdfda RET */
}
__attribute__((noinline)) void fn_009cdfe0(X86 *RECOMP_CTX c) {
    {   /* 009cdfe0 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cdfe5u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9cdfe0u; recomp_jump(c, 0x9cdfe5u); return;
}
__attribute__((noinline)) void fn_009cdfe5(X86 *RECOMP_CTX c) {
    wr32(0xb4a664u, (uint32_t)(c->r[0]));  /* 009cdfe5 MOV dword ptr [0xb4a664],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cdfea RET */
}
__attribute__((noinline)) void fn_009cdff0(X86 *RECOMP_CTX c) {
    {   /* 009cdff0 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cdff5u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9cdff0u; recomp_jump(c, 0x9cdff5u); return;
}
__attribute__((noinline)) void fn_009cdff5(X86 *RECOMP_CTX c) {
    wr32(0xb4a674u, (uint32_t)(c->r[0]));  /* 009cdff5 MOV dword ptr [0xb4a674],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cdffa RET */
}
__attribute__((noinline)) void fn_009ce000(X86 *RECOMP_CTX c) {
    {   /* 009ce000 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ce005u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9ce000u; recomp_jump(c, 0x9ce005u); return;
}
__attribute__((noinline)) void fn_009ce005(X86 *RECOMP_CTX c) {
    wr32(0xb4a670u, (uint32_t)(c->r[0]));  /* 009ce005 MOV dword ptr [0xb4a670],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ce00a RET */
}
__attribute__((noinline)) void fn_009ce010(X86 *RECOMP_CTX c) {
    {   /* 009ce010 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ce015u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9ce010u; recomp_jump(c, 0x9ce015u); return;
}
__attribute__((noinline)) void fn_009ce015(X86 *RECOMP_CTX c) {
    wr32(0xb4a678u, (uint32_t)(c->r[0]));  /* 009ce015 MOV dword ptr [0xb4a678],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ce01a RET */
}
__attribute__((noinline)) void fn_009ce020(X86 *RECOMP_CTX c) {
    {   /* 009ce020 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ce025u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9ce020u; recomp_jump(c, 0x9ce025u); return;
}
__attribute__((noinline)) void fn_009ce025(X86 *RECOMP_CTX c) {
    wr32(0xb4a66cu, (uint32_t)(c->r[0]));  /* 009ce025 MOV dword ptr [0xb4a66c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ce02a RET */
}
__attribute__((noinline)) void fn_009ce030(X86 *RECOMP_CTX c) {
    {   /* 009ce030 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ce035u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9ce030u; recomp_jump(c, 0x9ce035u); return;
}
__attribute__((noinline)) void fn_009ce035(X86 *RECOMP_CTX c) {
    wr32(0xb4a658u, (uint32_t)(c->r[0]));  /* 009ce035 MOV dword ptr [0xb4a658],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ce03a RET */
}
__attribute__((noinline)) void fn_009ce040(X86 *RECOMP_CTX c) {
    {   /* 009ce040 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ce045u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9ce040u; recomp_jump(c, 0x9ce045u); return;
}
__attribute__((noinline)) void fn_009ce045(X86 *RECOMP_CTX c) {
    wr32(0xb4a680u, (uint32_t)(c->r[0]));  /* 009ce045 MOV dword ptr [0xb4a680],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ce04a RET */
}
__attribute__((noinline)) void fn_009ce050(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb4a688u;  /* 009ce050 MOV ECX,0xb4a688 */
    c->eip = 0x9ce055u; recomp_jump(c, 0x6f0c20u); return;  /* 009ce055 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009ce060(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0xa421d8u));  /* 009ce060 FLD double ptr [0xa421d8] */
    fset(c, 0, fx87(c, sqrt(ST(c, 0))));  /* 009ce066 FSQRT */
    {   /* 009ce068 FDIVR float ptr [0xa421c0] */
        double v_ = (double)rdf32(0xa421c0u);
        fset(c, 0, fx87(c, fdivz(c, v_, ST(c, 0))));
    }
    {   /* 009ce06e FSTP float ptr [0xb4a69c] */
        wrf32(0xb4a69cu, fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ce074 RET */
}
__attribute__((noinline)) void fn_009ce080(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0xa421d8u));  /* 009ce080 FLD double ptr [0xa421d8] */
    fset(c, 0, fx87(c, sqrt(ST(c, 0))));  /* 009ce086 FSQRT */
    {   /* 009ce088 FMUL float ptr [0xa421bc] */
        double v_ = (double)rdf32(0xa421bcu);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 009ce08e FDIVR float ptr [0xa01cf4] */
        double v_ = (double)rdf32(0xa01cf4u);
        fset(c, 0, fx87(c, fdivz(c, v_, ST(c, 0))));
    }
    {   /* 009ce094 FMUL float ptr [0xa421c0] */
        double v_ = (double)rdf32(0xa421c0u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 009ce09a FSTP float ptr [0xb4a698] */
        wrf32(0xb4a698u, fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ce0a0 RET */
}
__attribute__((noinline)) void fn_009ce0b0(X86 *RECOMP_CTX c) {
    {   /* 009ce0b0 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ce0b5u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9ce0b0u; recomp_jump(c, 0x9ce0b5u); return;
}
__attribute__((noinline)) void fn_009ce0b5(X86 *RECOMP_CTX c) {
    wr32(0xb4a6c0u, (uint32_t)(c->r[0]));  /* 009ce0b5 MOV dword ptr [0xb4a6c0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ce0ba RET */
}
__attribute__((noinline)) void fn_009ce0c0(X86 *RECOMP_CTX c) {
    {   /* 009ce0c0 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ce0c5u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9ce0c0u; recomp_jump(c, 0x9ce0c5u); return;
}
__attribute__((noinline)) void fn_009ce0c5(X86 *RECOMP_CTX c) {
    wr32(0xb4a6a4u, (uint32_t)(c->r[0]));  /* 009ce0c5 MOV dword ptr [0xb4a6a4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ce0ca RET */
}
__attribute__((noinline)) void fn_009ce0d0(X86 *RECOMP_CTX c) {
    {   /* 009ce0d0 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ce0d5u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9ce0d0u; recomp_jump(c, 0x9ce0d5u); return;
}
__attribute__((noinline)) void fn_009ce0d5(X86 *RECOMP_CTX c) {
    wr32(0xb4a6bcu, (uint32_t)(c->r[0]));  /* 009ce0d5 MOV dword ptr [0xb4a6bc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ce0da RET */
}
__attribute__((noinline)) void fn_009ce0e0(X86 *RECOMP_CTX c) {
    {   /* 009ce0e0 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ce0e5u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9ce0e0u; recomp_jump(c, 0x9ce0e5u); return;
}
__attribute__((noinline)) void fn_009ce0e5(X86 *RECOMP_CTX c) {
    wr32(0xb4a6e4u, (uint32_t)(c->r[0]));  /* 009ce0e5 MOV dword ptr [0xb4a6e4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ce0ea RET */
}
__attribute__((noinline)) void fn_009ce0f0(X86 *RECOMP_CTX c) {
    {   /* 009ce0f0 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ce0f5u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9ce0f0u; recomp_jump(c, 0x9ce0f5u); return;
}
__attribute__((noinline)) void fn_009ce0f5(X86 *RECOMP_CTX c) {
    wr32(0xb4a6c8u, (uint32_t)(c->r[0]));  /* 009ce0f5 MOV dword ptr [0xb4a6c8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ce0fa RET */
}
__attribute__((noinline)) void fn_009ce100(X86 *RECOMP_CTX c) {
    {   /* 009ce100 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ce105u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9ce100u; recomp_jump(c, 0x9ce105u); return;
}
__attribute__((noinline)) void fn_009ce105(X86 *RECOMP_CTX c) {
    wr32(0xb4a6a0u, (uint32_t)(c->r[0]));  /* 009ce105 MOV dword ptr [0xb4a6a0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ce10a RET */
}
__attribute__((noinline)) void fn_009ce110(X86 *RECOMP_CTX c) {
    {   /* 009ce110 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ce115u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9ce110u; recomp_jump(c, 0x9ce115u); return;
}
__attribute__((noinline)) void fn_009ce115(X86 *RECOMP_CTX c) {
    wr32(0xb4a6f0u, (uint32_t)(c->r[0]));  /* 009ce115 MOV dword ptr [0xb4a6f0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ce11a RET */
}
__attribute__((noinline)) void fn_009ce120(X86 *RECOMP_CTX c) {
    {   /* 009ce120 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ce125u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9ce120u; recomp_jump(c, 0x9ce125u); return;
}
__attribute__((noinline)) void fn_009ce125(X86 *RECOMP_CTX c) {
    wr32(0xb4a6acu, (uint32_t)(c->r[0]));  /* 009ce125 MOV dword ptr [0xb4a6ac],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ce12a RET */
}
__attribute__((noinline)) void fn_009ce130(X86 *RECOMP_CTX c) {
    {   /* 009ce130 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ce135u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9ce130u; recomp_jump(c, 0x9ce135u); return;
}
__attribute__((noinline)) void fn_009ce135(X86 *RECOMP_CTX c) {
    wr32(0xb4a6b4u, (uint32_t)(c->r[0]));  /* 009ce135 MOV dword ptr [0xb4a6b4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ce13a RET */
}
__attribute__((noinline)) void fn_009ce140(X86 *RECOMP_CTX c) {
    {   /* 009ce140 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ce145u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9ce140u; recomp_jump(c, 0x9ce145u); return;
}
__attribute__((noinline)) void fn_009ce145(X86 *RECOMP_CTX c) {
    wr32(0xb4a6f4u, (uint32_t)(c->r[0]));  /* 009ce145 MOV dword ptr [0xb4a6f4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ce14a RET */
}
__attribute__((noinline)) void fn_009ce150(X86 *RECOMP_CTX c) {
    {   /* 009ce150 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ce155u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9ce150u; recomp_jump(c, 0x9ce155u); return;
}
__attribute__((noinline)) void fn_009ce155(X86 *RECOMP_CTX c) {
    wr32(0xb4a6dcu, (uint32_t)(c->r[0]));  /* 009ce155 MOV dword ptr [0xb4a6dc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ce15a RET */
}
__attribute__((noinline)) void fn_009ce160(X86 *RECOMP_CTX c) {
    {   /* 009ce160 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ce165u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9ce160u; recomp_jump(c, 0x9ce165u); return;
}
__attribute__((noinline)) void fn_009ce165(X86 *RECOMP_CTX c) {
    wr32(0xb4a6b0u, (uint32_t)(c->r[0]));  /* 009ce165 MOV dword ptr [0xb4a6b0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ce16a RET */
}
__attribute__((noinline)) void fn_009ce170(X86 *RECOMP_CTX c) {
    {   /* 009ce170 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ce175u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9ce170u; recomp_jump(c, 0x9ce175u); return;
}
__attribute__((noinline)) void fn_009ce175(X86 *RECOMP_CTX c) {
    wr32(0xb4a6ecu, (uint32_t)(c->r[0]));  /* 009ce175 MOV dword ptr [0xb4a6ec],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ce17a RET */
}
__attribute__((noinline)) void fn_009ce180(X86 *RECOMP_CTX c) {
    {   /* 009ce180 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ce185u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9ce180u; recomp_jump(c, 0x9ce185u); return;
}
__attribute__((noinline)) void fn_009ce185(X86 *RECOMP_CTX c) {
    wr32(0xb4a6a8u, (uint32_t)(c->r[0]));  /* 009ce185 MOV dword ptr [0xb4a6a8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ce18a RET */
}
__attribute__((noinline)) void fn_009ce190(X86 *RECOMP_CTX c) {
    {   /* 009ce190 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ce195u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9ce190u; recomp_jump(c, 0x9ce195u); return;
}
__attribute__((noinline)) void fn_009ce195(X86 *RECOMP_CTX c) {
    wr32(0xb4a6c4u, (uint32_t)(c->r[0]));  /* 009ce195 MOV dword ptr [0xb4a6c4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ce19a RET */
}
__attribute__((noinline)) void fn_009ce1a0(X86 *RECOMP_CTX c) {
    {   /* 009ce1a0 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ce1a5u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9ce1a0u; recomp_jump(c, 0x9ce1a5u); return;
}
__attribute__((noinline)) void fn_009ce1a5(X86 *RECOMP_CTX c) {
    wr32(0xb4a6d4u, (uint32_t)(c->r[0]));  /* 009ce1a5 MOV dword ptr [0xb4a6d4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ce1aa RET */
}
__attribute__((noinline)) void fn_009ce1b0(X86 *RECOMP_CTX c) {
    {   /* 009ce1b0 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ce1b5u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9ce1b0u; recomp_jump(c, 0x9ce1b5u); return;
}
__attribute__((noinline)) void fn_009ce1b5(X86 *RECOMP_CTX c) {
    wr32(0xb4a6d0u, (uint32_t)(c->r[0]));  /* 009ce1b5 MOV dword ptr [0xb4a6d0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ce1ba RET */
}
__attribute__((noinline)) void fn_009ce1c0(X86 *RECOMP_CTX c) {
    {   /* 009ce1c0 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ce1c5u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9ce1c0u; recomp_jump(c, 0x9ce1c5u); return;
}
__attribute__((noinline)) void fn_009ce1c5(X86 *RECOMP_CTX c) {
    wr32(0xb4a6d8u, (uint32_t)(c->r[0]));  /* 009ce1c5 MOV dword ptr [0xb4a6d8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ce1ca RET */
}
__attribute__((noinline)) void fn_009ce1d0(X86 *RECOMP_CTX c) {
    {   /* 009ce1d0 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ce1d5u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9ce1d0u; recomp_jump(c, 0x9ce1d5u); return;
}
__attribute__((noinline)) void fn_009ce1d5(X86 *RECOMP_CTX c) {
    wr32(0xb4a6ccu, (uint32_t)(c->r[0]));  /* 009ce1d5 MOV dword ptr [0xb4a6cc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ce1da RET */
}
__attribute__((noinline)) void fn_009ce1e0(X86 *RECOMP_CTX c) {
    {   /* 009ce1e0 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ce1e5u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9ce1e0u; recomp_jump(c, 0x9ce1e5u); return;
}
__attribute__((noinline)) void fn_009ce1e5(X86 *RECOMP_CTX c) {
    wr32(0xb4a6b8u, (uint32_t)(c->r[0]));  /* 009ce1e5 MOV dword ptr [0xb4a6b8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ce1ea RET */
}
__attribute__((noinline)) void fn_009ce1f0(X86 *RECOMP_CTX c) {
    {   /* 009ce1f0 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ce1f5u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9ce1f0u; recomp_jump(c, 0x9ce1f5u); return;
}
__attribute__((noinline)) void fn_009ce1f5(X86 *RECOMP_CTX c) {
    wr32(0xb4a6e0u, (uint32_t)(c->r[0]));  /* 009ce1f5 MOV dword ptr [0xb4a6e0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ce1fa RET */
}
__attribute__((noinline)) void fn_009ce200(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb4a6e8u;  /* 009ce200 MOV ECX,0xb4a6e8 */
    c->eip = 0x9ce205u; recomp_jump(c, 0x6f0c20u); return;  /* 009ce205 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009ce210(X86 *RECOMP_CTX c) {
    {   /* 009ce210 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ce215u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9ce210u; recomp_jump(c, 0x9ce215u); return;
}
__attribute__((noinline)) void fn_009ce215(X86 *RECOMP_CTX c) {
    wr32(0xb4a720u, (uint32_t)(c->r[0]));  /* 009ce215 MOV dword ptr [0xb4a720],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ce21a RET */
}
__attribute__((noinline)) void fn_009ce220(X86 *RECOMP_CTX c) {
    {   /* 009ce220 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ce225u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9ce220u; recomp_jump(c, 0x9ce225u); return;
}
__attribute__((noinline)) void fn_009ce225(X86 *RECOMP_CTX c) {
    wr32(0xb4a704u, (uint32_t)(c->r[0]));  /* 009ce225 MOV dword ptr [0xb4a704],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ce22a RET */
}
__attribute__((noinline)) void fn_009ce230(X86 *RECOMP_CTX c) {
    {   /* 009ce230 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ce235u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9ce230u; recomp_jump(c, 0x9ce235u); return;
}
__attribute__((noinline)) void fn_009ce235(X86 *RECOMP_CTX c) {
    wr32(0xb4a71cu, (uint32_t)(c->r[0]));  /* 009ce235 MOV dword ptr [0xb4a71c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ce23a RET */
}
__attribute__((noinline)) void fn_009ce240(X86 *RECOMP_CTX c) {
    {   /* 009ce240 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ce245u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9ce240u; recomp_jump(c, 0x9ce245u); return;
}
__attribute__((noinline)) void fn_009ce245(X86 *RECOMP_CTX c) {
    wr32(0xb4a744u, (uint32_t)(c->r[0]));  /* 009ce245 MOV dword ptr [0xb4a744],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ce24a RET */
}
__attribute__((noinline)) void fn_009ce250(X86 *RECOMP_CTX c) {
    {   /* 009ce250 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ce255u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9ce250u; recomp_jump(c, 0x9ce255u); return;
}
__attribute__((noinline)) void fn_009ce255(X86 *RECOMP_CTX c) {
    wr32(0xb4a728u, (uint32_t)(c->r[0]));  /* 009ce255 MOV dword ptr [0xb4a728],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ce25a RET */
}
__attribute__((noinline)) void fn_009ce260(X86 *RECOMP_CTX c) {
    {   /* 009ce260 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ce265u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9ce260u; recomp_jump(c, 0x9ce265u); return;
}
__attribute__((noinline)) void fn_009ce265(X86 *RECOMP_CTX c) {
    wr32(0xb4a700u, (uint32_t)(c->r[0]));  /* 009ce265 MOV dword ptr [0xb4a700],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ce26a RET */
}
__attribute__((noinline)) void fn_009ce270(X86 *RECOMP_CTX c) {
    {   /* 009ce270 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ce275u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9ce270u; recomp_jump(c, 0x9ce275u); return;
}
__attribute__((noinline)) void fn_009ce275(X86 *RECOMP_CTX c) {
    wr32(0xb4a750u, (uint32_t)(c->r[0]));  /* 009ce275 MOV dword ptr [0xb4a750],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ce27a RET */
}
__attribute__((noinline)) void fn_009ce280(X86 *RECOMP_CTX c) {
    {   /* 009ce280 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ce285u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9ce280u; recomp_jump(c, 0x9ce285u); return;
}
__attribute__((noinline)) void fn_009ce285(X86 *RECOMP_CTX c) {
    wr32(0xb4a70cu, (uint32_t)(c->r[0]));  /* 009ce285 MOV dword ptr [0xb4a70c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ce28a RET */
}
__attribute__((noinline)) void fn_009ce290(X86 *RECOMP_CTX c) {
    {   /* 009ce290 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ce295u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9ce290u; recomp_jump(c, 0x9ce295u); return;
}
__attribute__((noinline)) void fn_009ce295(X86 *RECOMP_CTX c) {
    wr32(0xb4a714u, (uint32_t)(c->r[0]));  /* 009ce295 MOV dword ptr [0xb4a714],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ce29a RET */
}
__attribute__((noinline)) void fn_009ce2a0(X86 *RECOMP_CTX c) {
    {   /* 009ce2a0 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ce2a5u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9ce2a0u; recomp_jump(c, 0x9ce2a5u); return;
}
__attribute__((noinline)) void fn_009ce2a5(X86 *RECOMP_CTX c) {
    wr32(0xb4a754u, (uint32_t)(c->r[0]));  /* 009ce2a5 MOV dword ptr [0xb4a754],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ce2aa RET */
}
__attribute__((noinline)) void fn_009ce2b0(X86 *RECOMP_CTX c) {
    {   /* 009ce2b0 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ce2b5u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9ce2b0u; recomp_jump(c, 0x9ce2b5u); return;
}
__attribute__((noinline)) void fn_009ce2b5(X86 *RECOMP_CTX c) {
    wr32(0xb4a73cu, (uint32_t)(c->r[0]));  /* 009ce2b5 MOV dword ptr [0xb4a73c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ce2ba RET */
}
__attribute__((noinline)) void fn_009ce2c0(X86 *RECOMP_CTX c) {
    {   /* 009ce2c0 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ce2c5u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9ce2c0u; recomp_jump(c, 0x9ce2c5u); return;
}
__attribute__((noinline)) void fn_009ce2c5(X86 *RECOMP_CTX c) {
    wr32(0xb4a710u, (uint32_t)(c->r[0]));  /* 009ce2c5 MOV dword ptr [0xb4a710],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ce2ca RET */
}
__attribute__((noinline)) void fn_009ce2d0(X86 *RECOMP_CTX c) {
    {   /* 009ce2d0 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ce2d5u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9ce2d0u; recomp_jump(c, 0x9ce2d5u); return;
}
__attribute__((noinline)) void fn_009ce2d5(X86 *RECOMP_CTX c) {
    wr32(0xb4a74cu, (uint32_t)(c->r[0]));  /* 009ce2d5 MOV dword ptr [0xb4a74c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ce2da RET */
}
__attribute__((noinline)) void fn_009ce2e0(X86 *RECOMP_CTX c) {
    {   /* 009ce2e0 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ce2e5u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9ce2e0u; recomp_jump(c, 0x9ce2e5u); return;
}
__attribute__((noinline)) void fn_009ce2e5(X86 *RECOMP_CTX c) {
    wr32(0xb4a708u, (uint32_t)(c->r[0]));  /* 009ce2e5 MOV dword ptr [0xb4a708],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ce2ea RET */
}
__attribute__((noinline)) void fn_009ce2f0(X86 *RECOMP_CTX c) {
    {   /* 009ce2f0 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ce2f5u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9ce2f0u; recomp_jump(c, 0x9ce2f5u); return;
}
__attribute__((noinline)) void fn_009ce2f5(X86 *RECOMP_CTX c) {
    wr32(0xb4a724u, (uint32_t)(c->r[0]));  /* 009ce2f5 MOV dword ptr [0xb4a724],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ce2fa RET */
}
__attribute__((noinline)) void fn_009ce300(X86 *RECOMP_CTX c) {
    {   /* 009ce300 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ce305u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9ce300u; recomp_jump(c, 0x9ce305u); return;
}
__attribute__((noinline)) void fn_009ce305(X86 *RECOMP_CTX c) {
    wr32(0xb4a734u, (uint32_t)(c->r[0]));  /* 009ce305 MOV dword ptr [0xb4a734],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ce30a RET */
}
__attribute__((noinline)) void fn_009ce310(X86 *RECOMP_CTX c) {
    {   /* 009ce310 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ce315u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9ce310u; recomp_jump(c, 0x9ce315u); return;
}
__attribute__((noinline)) void fn_009ce315(X86 *RECOMP_CTX c) {
    wr32(0xb4a730u, (uint32_t)(c->r[0]));  /* 009ce315 MOV dword ptr [0xb4a730],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ce31a RET */
}
__attribute__((noinline)) void fn_009ce320(X86 *RECOMP_CTX c) {
    {   /* 009ce320 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ce325u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9ce320u; recomp_jump(c, 0x9ce325u); return;
}
__attribute__((noinline)) void fn_009ce325(X86 *RECOMP_CTX c) {
    wr32(0xb4a738u, (uint32_t)(c->r[0]));  /* 009ce325 MOV dword ptr [0xb4a738],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ce32a RET */
}
__attribute__((noinline)) void fn_009ce330(X86 *RECOMP_CTX c) {
    {   /* 009ce330 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ce335u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9ce330u; recomp_jump(c, 0x9ce335u); return;
}
__attribute__((noinline)) void fn_009ce335(X86 *RECOMP_CTX c) {
    wr32(0xb4a72cu, (uint32_t)(c->r[0]));  /* 009ce335 MOV dword ptr [0xb4a72c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ce33a RET */
}
__attribute__((noinline)) void fn_009ce340(X86 *RECOMP_CTX c) {
    {   /* 009ce340 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ce345u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9ce340u; recomp_jump(c, 0x9ce345u); return;
}
__attribute__((noinline)) void fn_009ce345(X86 *RECOMP_CTX c) {
    wr32(0xb4a718u, (uint32_t)(c->r[0]));  /* 009ce345 MOV dword ptr [0xb4a718],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ce34a RET */
}
__attribute__((noinline)) void fn_009ce350(X86 *RECOMP_CTX c) {
    {   /* 009ce350 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ce355u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9ce350u; recomp_jump(c, 0x9ce355u); return;
}
__attribute__((noinline)) void fn_009ce355(X86 *RECOMP_CTX c) {
    wr32(0xb4a740u, (uint32_t)(c->r[0]));  /* 009ce355 MOV dword ptr [0xb4a740],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ce35a RET */
}
__attribute__((noinline)) void fn_009ce360(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb4a748u;  /* 009ce360 MOV ECX,0xb4a748 */
    c->eip = 0x9ce365u; recomp_jump(c, 0x6f0c20u); return;  /* 009ce365 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009ce370(X86 *RECOMP_CTX c) {
    {   /* 009ce370 PUSH 0xb4d204 */
        uint32_t v_ = 0xb4d204u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ce375 PUSH 0xa3953c */
        uint32_t v_ = 0xa3953cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4a6f8u;  /* 009ce37a MOV ECX,0xb4a6f8 */
    {   /* 009ce37f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ce384u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9ce37fu; recomp_jump(c, 0x9ce384u); return;
}
__attribute__((noinline)) void fn_009ce384(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ce384 RET */
}
__attribute__((noinline)) void fn_009ce390(X86 *RECOMP_CTX c) {
    {   /* 009ce390 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ce395u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9ce390u; recomp_jump(c, 0x9ce395u); return;
}
__attribute__((noinline)) void fn_009ce395(X86 *RECOMP_CTX c) {
    wr32(0xb4a780u, (uint32_t)(c->r[0]));  /* 009ce395 MOV dword ptr [0xb4a780],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ce39a RET */
}
__attribute__((noinline)) void fn_009ce3a0(X86 *RECOMP_CTX c) {
    {   /* 009ce3a0 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ce3a5u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9ce3a0u; recomp_jump(c, 0x9ce3a5u); return;
}
__attribute__((noinline)) void fn_009ce3a5(X86 *RECOMP_CTX c) {
    wr32(0xb4a75cu, (uint32_t)(c->r[0]));  /* 009ce3a5 MOV dword ptr [0xb4a75c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ce3aa RET */
}
__attribute__((noinline)) void fn_009ce3b0(X86 *RECOMP_CTX c) {
    {   /* 009ce3b0 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ce3b5u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9ce3b0u; recomp_jump(c, 0x9ce3b5u); return;
}
__attribute__((noinline)) void fn_009ce3b5(X86 *RECOMP_CTX c) {
    wr32(0xb4a77cu, (uint32_t)(c->r[0]));  /* 009ce3b5 MOV dword ptr [0xb4a77c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ce3ba RET */
}
__attribute__((noinline)) void fn_009ce3c0(X86 *RECOMP_CTX c) {
    {   /* 009ce3c0 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ce3c5u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9ce3c0u; recomp_jump(c, 0x9ce3c5u); return;
}
__attribute__((noinline)) void fn_009ce3c5(X86 *RECOMP_CTX c) {
    wr32(0xb4a7a4u, (uint32_t)(c->r[0]));  /* 009ce3c5 MOV dword ptr [0xb4a7a4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ce3ca RET */
}
__attribute__((noinline)) void fn_009ce3d0(X86 *RECOMP_CTX c) {
    {   /* 009ce3d0 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ce3d5u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9ce3d0u; recomp_jump(c, 0x9ce3d5u); return;
}
__attribute__((noinline)) void fn_009ce3d5(X86 *RECOMP_CTX c) {
    wr32(0xb4a788u, (uint32_t)(c->r[0]));  /* 009ce3d5 MOV dword ptr [0xb4a788],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ce3da RET */
}
__attribute__((noinline)) void fn_009ce3e0(X86 *RECOMP_CTX c) {
    {   /* 009ce3e0 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ce3e5u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9ce3e0u; recomp_jump(c, 0x9ce3e5u); return;
}
__attribute__((noinline)) void fn_009ce3e5(X86 *RECOMP_CTX c) {
    wr32(0xb4a758u, (uint32_t)(c->r[0]));  /* 009ce3e5 MOV dword ptr [0xb4a758],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ce3ea RET */
}
__attribute__((noinline)) void fn_009ce3f0(X86 *RECOMP_CTX c) {
    {   /* 009ce3f0 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ce3f5u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9ce3f0u; recomp_jump(c, 0x9ce3f5u); return;
}
__attribute__((noinline)) void fn_009ce3f5(X86 *RECOMP_CTX c) {
    wr32(0xb4a7b0u, (uint32_t)(c->r[0]));  /* 009ce3f5 MOV dword ptr [0xb4a7b0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ce3fa RET */
}
__attribute__((noinline)) void fn_009ce400(X86 *RECOMP_CTX c) {
    {   /* 009ce400 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ce405u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9ce400u; recomp_jump(c, 0x9ce405u); return;
}
__attribute__((noinline)) void fn_009ce405(X86 *RECOMP_CTX c) {
    wr32(0xb4a76cu, (uint32_t)(c->r[0]));  /* 009ce405 MOV dword ptr [0xb4a76c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ce40a RET */
}
__attribute__((noinline)) void fn_009ce410(X86 *RECOMP_CTX c) {
    {   /* 009ce410 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ce415u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9ce410u; recomp_jump(c, 0x9ce415u); return;
}
__attribute__((noinline)) void fn_009ce415(X86 *RECOMP_CTX c) {
    wr32(0xb4a774u, (uint32_t)(c->r[0]));  /* 009ce415 MOV dword ptr [0xb4a774],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ce41a RET */
}
__attribute__((noinline)) void fn_009ce420(X86 *RECOMP_CTX c) {
    {   /* 009ce420 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ce425u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9ce420u; recomp_jump(c, 0x9ce425u); return;
}
__attribute__((noinline)) void fn_009ce425(X86 *RECOMP_CTX c) {
    wr32(0xb4a7b4u, (uint32_t)(c->r[0]));  /* 009ce425 MOV dword ptr [0xb4a7b4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ce42a RET */
}
__attribute__((noinline)) void fn_009ce430(X86 *RECOMP_CTX c) {
    {   /* 009ce430 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ce435u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9ce430u; recomp_jump(c, 0x9ce435u); return;
}
__attribute__((noinline)) void fn_009ce435(X86 *RECOMP_CTX c) {
    wr32(0xb4a79cu, (uint32_t)(c->r[0]));  /* 009ce435 MOV dword ptr [0xb4a79c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ce43a RET */
}
__attribute__((noinline)) void fn_009ce440(X86 *RECOMP_CTX c) {
    {   /* 009ce440 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ce445u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9ce440u; recomp_jump(c, 0x9ce445u); return;
}
__attribute__((noinline)) void fn_009ce445(X86 *RECOMP_CTX c) {
    wr32(0xb4a770u, (uint32_t)(c->r[0]));  /* 009ce445 MOV dword ptr [0xb4a770],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ce44a RET */
}
__attribute__((noinline)) void fn_009ce450(X86 *RECOMP_CTX c) {
    {   /* 009ce450 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ce455u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9ce450u; recomp_jump(c, 0x9ce455u); return;
}
__attribute__((noinline)) void fn_009ce455(X86 *RECOMP_CTX c) {
    wr32(0xb4a7acu, (uint32_t)(c->r[0]));  /* 009ce455 MOV dword ptr [0xb4a7ac],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ce45a RET */
}
__attribute__((noinline)) void fn_009ce460(X86 *RECOMP_CTX c) {
    {   /* 009ce460 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ce465u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9ce460u; recomp_jump(c, 0x9ce465u); return;
}
__attribute__((noinline)) void fn_009ce465(X86 *RECOMP_CTX c) {
    wr32(0xb4a760u, (uint32_t)(c->r[0]));  /* 009ce465 MOV dword ptr [0xb4a760],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ce46a RET */
}
__attribute__((noinline)) void fn_009ce470(X86 *RECOMP_CTX c) {
    {   /* 009ce470 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ce475u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9ce470u; recomp_jump(c, 0x9ce475u); return;
}
__attribute__((noinline)) void fn_009ce475(X86 *RECOMP_CTX c) {
    wr32(0xb4a784u, (uint32_t)(c->r[0]));  /* 009ce475 MOV dword ptr [0xb4a784],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ce47a RET */
}
__attribute__((noinline)) void fn_009ce480(X86 *RECOMP_CTX c) {
    {   /* 009ce480 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ce485u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9ce480u; recomp_jump(c, 0x9ce485u); return;
}
__attribute__((noinline)) void fn_009ce485(X86 *RECOMP_CTX c) {
    wr32(0xb4a794u, (uint32_t)(c->r[0]));  /* 009ce485 MOV dword ptr [0xb4a794],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ce48a RET */
}
__attribute__((noinline)) void fn_009ce490(X86 *RECOMP_CTX c) {
    {   /* 009ce490 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ce495u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9ce490u; recomp_jump(c, 0x9ce495u); return;
}
__attribute__((noinline)) void fn_009ce495(X86 *RECOMP_CTX c) {
    wr32(0xb4a790u, (uint32_t)(c->r[0]));  /* 009ce495 MOV dword ptr [0xb4a790],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ce49a RET */
}
__attribute__((noinline)) void fn_009ce4a0(X86 *RECOMP_CTX c) {
    {   /* 009ce4a0 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ce4a5u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9ce4a0u; recomp_jump(c, 0x9ce4a5u); return;
}
__attribute__((noinline)) void fn_009ce4a5(X86 *RECOMP_CTX c) {
    wr32(0xb4a798u, (uint32_t)(c->r[0]));  /* 009ce4a5 MOV dword ptr [0xb4a798],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ce4aa RET */
}
__attribute__((noinline)) void fn_009ce4b0(X86 *RECOMP_CTX c) {
    {   /* 009ce4b0 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ce4b5u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9ce4b0u; recomp_jump(c, 0x9ce4b5u); return;
}
__attribute__((noinline)) void fn_009ce4b5(X86 *RECOMP_CTX c) {
    wr32(0xb4a78cu, (uint32_t)(c->r[0]));  /* 009ce4b5 MOV dword ptr [0xb4a78c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ce4ba RET */
}
__attribute__((noinline)) void fn_009ce4c0(X86 *RECOMP_CTX c) {
    {   /* 009ce4c0 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ce4c5u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9ce4c0u; recomp_jump(c, 0x9ce4c5u); return;
}
__attribute__((noinline)) void fn_009ce4c5(X86 *RECOMP_CTX c) {
    wr32(0xb4a778u, (uint32_t)(c->r[0]));  /* 009ce4c5 MOV dword ptr [0xb4a778],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ce4ca RET */
}
__attribute__((noinline)) void fn_009ce4d0(X86 *RECOMP_CTX c) {
    {   /* 009ce4d0 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ce4d5u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9ce4d0u; recomp_jump(c, 0x9ce4d5u); return;
}
__attribute__((noinline)) void fn_009ce4d5(X86 *RECOMP_CTX c) {
    wr32(0xb4a7a0u, (uint32_t)(c->r[0]));  /* 009ce4d5 MOV dword ptr [0xb4a7a0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ce4da RET */
}
__attribute__((noinline)) void fn_009ce4e0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb4a7a8u;  /* 009ce4e0 MOV ECX,0xb4a7a8 */
    c->eip = 0x9ce4e5u; recomp_jump(c, 0x6f0c20u); return;  /* 009ce4e5 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009ce4f0(X86 *RECOMP_CTX c) {
    {   /* 009ce4f0 PUSH 0xae7d38 */
        uint32_t v_ = 0xae7d38u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ce4f5 PUSH 0xa3954c */
        uint32_t v_ = 0xa3954cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4a764u;  /* 009ce4fa MOV ECX,0xb4a764 */
    {   /* 009ce4ff CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ce504u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9ce4ffu; recomp_jump(c, 0x9ce504u); return;
}
__attribute__((noinline)) void fn_009ce504(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ce504 RET */
}
__attribute__((noinline)) void fn_009ce510(X86 *RECOMP_CTX c) {
    {   /* 009ce510 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ce515u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9ce510u; recomp_jump(c, 0x9ce515u); return;
}
__attribute__((noinline)) void fn_009ce515(X86 *RECOMP_CTX c) {
    wr32(0xb4a7d8u, (uint32_t)(c->r[0]));  /* 009ce515 MOV dword ptr [0xb4a7d8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ce51a RET */
}
__attribute__((noinline)) void fn_009ce520(X86 *RECOMP_CTX c) {
    {   /* 009ce520 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ce525u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9ce520u; recomp_jump(c, 0x9ce525u); return;
}
__attribute__((noinline)) void fn_009ce525(X86 *RECOMP_CTX c) {
    wr32(0xb4a7bcu, (uint32_t)(c->r[0]));  /* 009ce525 MOV dword ptr [0xb4a7bc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ce52a RET */
}
__attribute__((noinline)) void fn_009ce530(X86 *RECOMP_CTX c) {
    {   /* 009ce530 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ce535u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9ce530u; recomp_jump(c, 0x9ce535u); return;
}
__attribute__((noinline)) void fn_009ce535(X86 *RECOMP_CTX c) {
    wr32(0xb4a7d4u, (uint32_t)(c->r[0]));  /* 009ce535 MOV dword ptr [0xb4a7d4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ce53a RET */
}
__attribute__((noinline)) void fn_009ce540(X86 *RECOMP_CTX c) {
    {   /* 009ce540 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ce545u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9ce540u; recomp_jump(c, 0x9ce545u); return;
}
__attribute__((noinline)) void fn_009ce545(X86 *RECOMP_CTX c) {
    wr32(0xb4a804u, (uint32_t)(c->r[0]));  /* 009ce545 MOV dword ptr [0xb4a804],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ce54a RET */
}
__attribute__((noinline)) void fn_009ce550(X86 *RECOMP_CTX c) {
    {   /* 009ce550 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ce555u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9ce550u; recomp_jump(c, 0x9ce555u); return;
}
__attribute__((noinline)) void fn_009ce555(X86 *RECOMP_CTX c) {
    wr32(0xb4a7e0u, (uint32_t)(c->r[0]));  /* 009ce555 MOV dword ptr [0xb4a7e0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ce55a RET */
}
__attribute__((noinline)) void fn_009ce560(X86 *RECOMP_CTX c) {
    {   /* 009ce560 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ce565u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9ce560u; recomp_jump(c, 0x9ce565u); return;
}
__attribute__((noinline)) void fn_009ce565(X86 *RECOMP_CTX c) {
    wr32(0xb4a7b8u, (uint32_t)(c->r[0]));  /* 009ce565 MOV dword ptr [0xb4a7b8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ce56a RET */
}
__attribute__((noinline)) void fn_009ce570(X86 *RECOMP_CTX c) {
    {   /* 009ce570 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ce575u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9ce570u; recomp_jump(c, 0x9ce575u); return;
}
__attribute__((noinline)) void fn_009ce575(X86 *RECOMP_CTX c) {
    wr32(0xb4a810u, (uint32_t)(c->r[0]));  /* 009ce575 MOV dword ptr [0xb4a810],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ce57a RET */
}
__attribute__((noinline)) void fn_009ce580(X86 *RECOMP_CTX c) {
    {   /* 009ce580 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ce585u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9ce580u; recomp_jump(c, 0x9ce585u); return;
}
__attribute__((noinline)) void fn_009ce585(X86 *RECOMP_CTX c) {
    wr32(0xb4a7c4u, (uint32_t)(c->r[0]));  /* 009ce585 MOV dword ptr [0xb4a7c4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ce58a RET */
}
__attribute__((noinline)) void fn_009ce590(X86 *RECOMP_CTX c) {
    {   /* 009ce590 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ce595u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9ce590u; recomp_jump(c, 0x9ce595u); return;
}
__attribute__((noinline)) void fn_009ce595(X86 *RECOMP_CTX c) {
    wr32(0xb4a7ccu, (uint32_t)(c->r[0]));  /* 009ce595 MOV dword ptr [0xb4a7cc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ce59a RET */
}
__attribute__((noinline)) void fn_009ce5a0(X86 *RECOMP_CTX c) {
    {   /* 009ce5a0 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ce5a5u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9ce5a0u; recomp_jump(c, 0x9ce5a5u); return;
}
__attribute__((noinline)) void fn_009ce5a5(X86 *RECOMP_CTX c) {
    wr32(0xb4a814u, (uint32_t)(c->r[0]));  /* 009ce5a5 MOV dword ptr [0xb4a814],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ce5aa RET */
}
__attribute__((noinline)) void fn_009ce5b0(X86 *RECOMP_CTX c) {
    {   /* 009ce5b0 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ce5b5u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9ce5b0u; recomp_jump(c, 0x9ce5b5u); return;
}
__attribute__((noinline)) void fn_009ce5b5(X86 *RECOMP_CTX c) {
    wr32(0xb4a7fcu, (uint32_t)(c->r[0]));  /* 009ce5b5 MOV dword ptr [0xb4a7fc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ce5ba RET */
}
__attribute__((noinline)) void fn_009ce5c0(X86 *RECOMP_CTX c) {
    {   /* 009ce5c0 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ce5c5u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9ce5c0u; recomp_jump(c, 0x9ce5c5u); return;
}
__attribute__((noinline)) void fn_009ce5c5(X86 *RECOMP_CTX c) {
    wr32(0xb4a7c8u, (uint32_t)(c->r[0]));  /* 009ce5c5 MOV dword ptr [0xb4a7c8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ce5ca RET */
}
__attribute__((noinline)) void fn_009ce5d0(X86 *RECOMP_CTX c) {
    {   /* 009ce5d0 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ce5d5u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9ce5d0u; recomp_jump(c, 0x9ce5d5u); return;
}
__attribute__((noinline)) void fn_009ce5d5(X86 *RECOMP_CTX c) {
    wr32(0xb4a80cu, (uint32_t)(c->r[0]));  /* 009ce5d5 MOV dword ptr [0xb4a80c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ce5da RET */
}
__attribute__((noinline)) void fn_009ce5e0(X86 *RECOMP_CTX c) {
    {   /* 009ce5e0 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ce5e5u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9ce5e0u; recomp_jump(c, 0x9ce5e5u); return;
}
__attribute__((noinline)) void fn_009ce5e5(X86 *RECOMP_CTX c) {
    wr32(0xb4a7c0u, (uint32_t)(c->r[0]));  /* 009ce5e5 MOV dword ptr [0xb4a7c0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ce5ea RET */
}
__attribute__((noinline)) void fn_009ce5f0(X86 *RECOMP_CTX c) {
    {   /* 009ce5f0 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ce5f5u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9ce5f0u; recomp_jump(c, 0x9ce5f5u); return;
}
__attribute__((noinline)) void fn_009ce5f5(X86 *RECOMP_CTX c) {
    wr32(0xb4a7dcu, (uint32_t)(c->r[0]));  /* 009ce5f5 MOV dword ptr [0xb4a7dc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ce5fa RET */
}
__attribute__((noinline)) void fn_009ce600(X86 *RECOMP_CTX c) {
    {   /* 009ce600 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ce605u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9ce600u; recomp_jump(c, 0x9ce605u); return;
}
__attribute__((noinline)) void fn_009ce605(X86 *RECOMP_CTX c) {
    wr32(0xb4a7ecu, (uint32_t)(c->r[0]));  /* 009ce605 MOV dword ptr [0xb4a7ec],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ce60a RET */
}
__attribute__((noinline)) void fn_009ce610(X86 *RECOMP_CTX c) {
    {   /* 009ce610 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ce615u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9ce610u; recomp_jump(c, 0x9ce615u); return;
}
__attribute__((noinline)) void fn_009ce615(X86 *RECOMP_CTX c) {
    wr32(0xb4a7e8u, (uint32_t)(c->r[0]));  /* 009ce615 MOV dword ptr [0xb4a7e8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ce61a RET */
}
__attribute__((noinline)) void fn_009ce620(X86 *RECOMP_CTX c) {
    {   /* 009ce620 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ce625u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9ce620u; recomp_jump(c, 0x9ce625u); return;
}
__attribute__((noinline)) void fn_009ce625(X86 *RECOMP_CTX c) {
    wr32(0xb4a7f8u, (uint32_t)(c->r[0]));  /* 009ce625 MOV dword ptr [0xb4a7f8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ce62a RET */
}
__attribute__((noinline)) void fn_009ce630(X86 *RECOMP_CTX c) {
    {   /* 009ce630 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ce635u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9ce630u; recomp_jump(c, 0x9ce635u); return;
}
__attribute__((noinline)) void fn_009ce635(X86 *RECOMP_CTX c) {
    wr32(0xb4a7e4u, (uint32_t)(c->r[0]));  /* 009ce635 MOV dword ptr [0xb4a7e4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ce63a RET */
}
__attribute__((noinline)) void fn_009ce640(X86 *RECOMP_CTX c) {
    {   /* 009ce640 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ce645u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9ce640u; recomp_jump(c, 0x9ce645u); return;
}
__attribute__((noinline)) void fn_009ce645(X86 *RECOMP_CTX c) {
    wr32(0xb4a7d0u, (uint32_t)(c->r[0]));  /* 009ce645 MOV dword ptr [0xb4a7d0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ce64a RET */
}
__attribute__((noinline)) void fn_009ce650(X86 *RECOMP_CTX c) {
    {   /* 009ce650 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ce655u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9ce650u; recomp_jump(c, 0x9ce655u); return;
}
__attribute__((noinline)) void fn_009ce655(X86 *RECOMP_CTX c) {
    wr32(0xb4a800u, (uint32_t)(c->r[0]));  /* 009ce655 MOV dword ptr [0xb4a800],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ce65a RET */
}
__attribute__((noinline)) void fn_009ce660(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb4a808u;  /* 009ce660 MOV ECX,0xb4a808 */
    c->eip = 0x9ce665u; recomp_jump(c, 0x6f0c20u); return;  /* 009ce665 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009ce670(X86 *RECOMP_CTX c) {
    {   /* 009ce670 PUSH 0xb48a0c */
        uint32_t v_ = 0xb48a0cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ce675 PUSH 0xa39558 */
        uint32_t v_ = 0xa39558u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4a7f0u;  /* 009ce67a MOV ECX,0xb4a7f0 */
    {   /* 009ce67f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ce684u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9ce67fu; recomp_jump(c, 0x9ce684u); return;
}
__attribute__((noinline)) void fn_009ce684(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ce684 RET */
}
__attribute__((noinline)) void fn_009ce690(X86 *RECOMP_CTX c) {
    {   /* 009ce690 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ce695u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9ce690u; recomp_jump(c, 0x9ce695u); return;
}
__attribute__((noinline)) void fn_009ce695(X86 *RECOMP_CTX c) {
    wr32(0xb4a840u, (uint32_t)(c->r[0]));  /* 009ce695 MOV dword ptr [0xb4a840],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ce69a RET */
}
__attribute__((noinline)) void fn_009ce6a0(X86 *RECOMP_CTX c) {
    {   /* 009ce6a0 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ce6a5u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9ce6a0u; recomp_jump(c, 0x9ce6a5u); return;
}
__attribute__((noinline)) void fn_009ce6a5(X86 *RECOMP_CTX c) {
    wr32(0xb4a824u, (uint32_t)(c->r[0]));  /* 009ce6a5 MOV dword ptr [0xb4a824],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ce6aa RET */
}
__attribute__((noinline)) void fn_009ce6b0(X86 *RECOMP_CTX c) {
    {   /* 009ce6b0 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ce6b5u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9ce6b0u; recomp_jump(c, 0x9ce6b5u); return;
}
__attribute__((noinline)) void fn_009ce6b5(X86 *RECOMP_CTX c) {
    wr32(0xb4a83cu, (uint32_t)(c->r[0]));  /* 009ce6b5 MOV dword ptr [0xb4a83c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ce6ba RET */
}
__attribute__((noinline)) void fn_009ce6c0(X86 *RECOMP_CTX c) {
    {   /* 009ce6c0 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ce6c5u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9ce6c0u; recomp_jump(c, 0x9ce6c5u); return;
}
__attribute__((noinline)) void fn_009ce6c5(X86 *RECOMP_CTX c) {
    wr32(0xb4a864u, (uint32_t)(c->r[0]));  /* 009ce6c5 MOV dword ptr [0xb4a864],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ce6ca RET */
}
__attribute__((noinline)) void fn_009ce6d0(X86 *RECOMP_CTX c) {
    {   /* 009ce6d0 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ce6d5u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9ce6d0u; recomp_jump(c, 0x9ce6d5u); return;
}
__attribute__((noinline)) void fn_009ce6d5(X86 *RECOMP_CTX c) {
    wr32(0xb4a848u, (uint32_t)(c->r[0]));  /* 009ce6d5 MOV dword ptr [0xb4a848],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ce6da RET */
}
__attribute__((noinline)) void fn_009ce6e0(X86 *RECOMP_CTX c) {
    {   /* 009ce6e0 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ce6e5u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9ce6e0u; recomp_jump(c, 0x9ce6e5u); return;
}
__attribute__((noinline)) void fn_009ce6e5(X86 *RECOMP_CTX c) {
    wr32(0xb4a820u, (uint32_t)(c->r[0]));  /* 009ce6e5 MOV dword ptr [0xb4a820],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ce6ea RET */
}
__attribute__((noinline)) void fn_009ce6f0(X86 *RECOMP_CTX c) {
    {   /* 009ce6f0 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ce6f5u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9ce6f0u; recomp_jump(c, 0x9ce6f5u); return;
}
__attribute__((noinline)) void fn_009ce6f5(X86 *RECOMP_CTX c) {
    wr32(0xb4a870u, (uint32_t)(c->r[0]));  /* 009ce6f5 MOV dword ptr [0xb4a870],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ce6fa RET */
}
__attribute__((noinline)) void fn_009ce700(X86 *RECOMP_CTX c) {
    {   /* 009ce700 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ce705u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9ce700u; recomp_jump(c, 0x9ce705u); return;
}
__attribute__((noinline)) void fn_009ce705(X86 *RECOMP_CTX c) {
    wr32(0xb4a82cu, (uint32_t)(c->r[0]));  /* 009ce705 MOV dword ptr [0xb4a82c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ce70a RET */
}
__attribute__((noinline)) void fn_009ce710(X86 *RECOMP_CTX c) {
    {   /* 009ce710 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ce715u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9ce710u; recomp_jump(c, 0x9ce715u); return;
}
__attribute__((noinline)) void fn_009ce715(X86 *RECOMP_CTX c) {
    wr32(0xb4a834u, (uint32_t)(c->r[0]));  /* 009ce715 MOV dword ptr [0xb4a834],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ce71a RET */
}
__attribute__((noinline)) void fn_009ce720(X86 *RECOMP_CTX c) {
    {   /* 009ce720 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ce725u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9ce720u; recomp_jump(c, 0x9ce725u); return;
}
__attribute__((noinline)) void fn_009ce725(X86 *RECOMP_CTX c) {
    wr32(0xb4a874u, (uint32_t)(c->r[0]));  /* 009ce725 MOV dword ptr [0xb4a874],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ce72a RET */
}
__attribute__((noinline)) void fn_009ce730(X86 *RECOMP_CTX c) {
    {   /* 009ce730 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ce735u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9ce730u; recomp_jump(c, 0x9ce735u); return;
}
__attribute__((noinline)) void fn_009ce735(X86 *RECOMP_CTX c) {
    wr32(0xb4a85cu, (uint32_t)(c->r[0]));  /* 009ce735 MOV dword ptr [0xb4a85c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ce73a RET */
}
__attribute__((noinline)) void fn_009ce740(X86 *RECOMP_CTX c) {
    {   /* 009ce740 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ce745u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9ce740u; recomp_jump(c, 0x9ce745u); return;
}
__attribute__((noinline)) void fn_009ce745(X86 *RECOMP_CTX c) {
    wr32(0xb4a830u, (uint32_t)(c->r[0]));  /* 009ce745 MOV dword ptr [0xb4a830],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ce74a RET */
}
__attribute__((noinline)) void fn_009ce750(X86 *RECOMP_CTX c) {
    {   /* 009ce750 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ce755u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9ce750u; recomp_jump(c, 0x9ce755u); return;
}
__attribute__((noinline)) void fn_009ce755(X86 *RECOMP_CTX c) {
    wr32(0xb4a86cu, (uint32_t)(c->r[0]));  /* 009ce755 MOV dword ptr [0xb4a86c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ce75a RET */
}
__attribute__((noinline)) void fn_009ce760(X86 *RECOMP_CTX c) {
    {   /* 009ce760 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ce765u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9ce760u; recomp_jump(c, 0x9ce765u); return;
}
__attribute__((noinline)) void fn_009ce765(X86 *RECOMP_CTX c) {
    wr32(0xb4a828u, (uint32_t)(c->r[0]));  /* 009ce765 MOV dword ptr [0xb4a828],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ce76a RET */
}
__attribute__((noinline)) void fn_009ce770(X86 *RECOMP_CTX c) {
    {   /* 009ce770 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ce775u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9ce770u; recomp_jump(c, 0x9ce775u); return;
}
__attribute__((noinline)) void fn_009ce775(X86 *RECOMP_CTX c) {
    wr32(0xb4a844u, (uint32_t)(c->r[0]));  /* 009ce775 MOV dword ptr [0xb4a844],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ce77a RET */
}
__attribute__((noinline)) void fn_009ce780(X86 *RECOMP_CTX c) {
    {   /* 009ce780 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ce785u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9ce780u; recomp_jump(c, 0x9ce785u); return;
}
__attribute__((noinline)) void fn_009ce785(X86 *RECOMP_CTX c) {
    wr32(0xb4a854u, (uint32_t)(c->r[0]));  /* 009ce785 MOV dword ptr [0xb4a854],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ce78a RET */
}
__attribute__((noinline)) void fn_009ce790(X86 *RECOMP_CTX c) {
    {   /* 009ce790 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ce795u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9ce790u; recomp_jump(c, 0x9ce795u); return;
}
__attribute__((noinline)) void fn_009ce795(X86 *RECOMP_CTX c) {
    wr32(0xb4a850u, (uint32_t)(c->r[0]));  /* 009ce795 MOV dword ptr [0xb4a850],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ce79a RET */
}
__attribute__((noinline)) void fn_009ce7a0(X86 *RECOMP_CTX c) {
    {   /* 009ce7a0 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ce7a5u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9ce7a0u; recomp_jump(c, 0x9ce7a5u); return;
}
__attribute__((noinline)) void fn_009ce7a5(X86 *RECOMP_CTX c) {
    wr32(0xb4a858u, (uint32_t)(c->r[0]));  /* 009ce7a5 MOV dword ptr [0xb4a858],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ce7aa RET */
}
__attribute__((noinline)) void fn_009ce7b0(X86 *RECOMP_CTX c) {
    {   /* 009ce7b0 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ce7b5u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9ce7b0u; recomp_jump(c, 0x9ce7b5u); return;
}
__attribute__((noinline)) void fn_009ce7b5(X86 *RECOMP_CTX c) {
    wr32(0xb4a84cu, (uint32_t)(c->r[0]));  /* 009ce7b5 MOV dword ptr [0xb4a84c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ce7ba RET */
}
__attribute__((noinline)) void fn_009ce7c0(X86 *RECOMP_CTX c) {
    {   /* 009ce7c0 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ce7c5u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9ce7c0u; recomp_jump(c, 0x9ce7c5u); return;
}
__attribute__((noinline)) void fn_009ce7c5(X86 *RECOMP_CTX c) {
    wr32(0xb4a838u, (uint32_t)(c->r[0]));  /* 009ce7c5 MOV dword ptr [0xb4a838],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ce7ca RET */
}
__attribute__((noinline)) void fn_009ce7d0(X86 *RECOMP_CTX c) {
    {   /* 009ce7d0 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ce7d5u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9ce7d0u; recomp_jump(c, 0x9ce7d5u); return;
}
__attribute__((noinline)) void fn_009ce7d5(X86 *RECOMP_CTX c) {
    wr32(0xb4a860u, (uint32_t)(c->r[0]));  /* 009ce7d5 MOV dword ptr [0xb4a860],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ce7da RET */
}
__attribute__((noinline)) void fn_009ce7e0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb4a868u;  /* 009ce7e0 MOV ECX,0xb4a868 */
    c->eip = 0x9ce7e5u; recomp_jump(c, 0x6f0c20u); return;  /* 009ce7e5 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009ce7f0(X86 *RECOMP_CTX c) {
    {   /* 009ce7f0 PUSH 0xb4d140 */
        uint32_t v_ = 0xb4d140u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ce7f5 PUSH 0xa39568 */
        uint32_t v_ = 0xa39568u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4a818u;  /* 009ce7fa MOV ECX,0xb4a818 */
    {   /* 009ce7ff CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ce804u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9ce7ffu; recomp_jump(c, 0x9ce804u); return;
}
__attribute__((noinline)) void fn_009ce804(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ce804 RET */
}
__attribute__((noinline)) void fn_009ce810(X86 *RECOMP_CTX c) {
    {   /* 009ce810 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ce815u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9ce810u; recomp_jump(c, 0x9ce815u); return;
}
__attribute__((noinline)) void fn_009ce815(X86 *RECOMP_CTX c) {
    wr32(0xb4a898u, (uint32_t)(c->r[0]));  /* 009ce815 MOV dword ptr [0xb4a898],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ce81a RET */
}
__attribute__((noinline)) void fn_009ce820(X86 *RECOMP_CTX c) {
    {   /* 009ce820 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ce825u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9ce820u; recomp_jump(c, 0x9ce825u); return;
}
__attribute__((noinline)) void fn_009ce825(X86 *RECOMP_CTX c) {
    wr32(0xb4a87cu, (uint32_t)(c->r[0]));  /* 009ce825 MOV dword ptr [0xb4a87c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ce82a RET */
}
__attribute__((noinline)) void fn_009ce830(X86 *RECOMP_CTX c) {
    {   /* 009ce830 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ce835u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9ce830u; recomp_jump(c, 0x9ce835u); return;
}
__attribute__((noinline)) void fn_009ce835(X86 *RECOMP_CTX c) {
    wr32(0xb4a894u, (uint32_t)(c->r[0]));  /* 009ce835 MOV dword ptr [0xb4a894],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ce83a RET */
}
__attribute__((noinline)) void fn_009ce840(X86 *RECOMP_CTX c) {
    {   /* 009ce840 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ce845u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9ce840u; recomp_jump(c, 0x9ce845u); return;
}
__attribute__((noinline)) void fn_009ce845(X86 *RECOMP_CTX c) {
    wr32(0xb4a8c4u, (uint32_t)(c->r[0]));  /* 009ce845 MOV dword ptr [0xb4a8c4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ce84a RET */
}
__attribute__((noinline)) void fn_009ce850(X86 *RECOMP_CTX c) {
    {   /* 009ce850 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ce855u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9ce850u; recomp_jump(c, 0x9ce855u); return;
}
__attribute__((noinline)) void fn_009ce855(X86 *RECOMP_CTX c) {
    wr32(0xb4a8a8u, (uint32_t)(c->r[0]));  /* 009ce855 MOV dword ptr [0xb4a8a8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ce85a RET */
}
__attribute__((noinline)) void fn_009ce860(X86 *RECOMP_CTX c) {
    {   /* 009ce860 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ce865u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9ce860u; recomp_jump(c, 0x9ce865u); return;
}
__attribute__((noinline)) void fn_009ce865(X86 *RECOMP_CTX c) {
    wr32(0xb4a878u, (uint32_t)(c->r[0]));  /* 009ce865 MOV dword ptr [0xb4a878],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ce86a RET */
}
__attribute__((noinline)) void fn_009ce870(X86 *RECOMP_CTX c) {
    {   /* 009ce870 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ce875u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9ce870u; recomp_jump(c, 0x9ce875u); return;
}
__attribute__((noinline)) void fn_009ce875(X86 *RECOMP_CTX c) {
    wr32(0xb4a8d0u, (uint32_t)(c->r[0]));  /* 009ce875 MOV dword ptr [0xb4a8d0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ce87a RET */
}
__attribute__((noinline)) void fn_009ce880(X86 *RECOMP_CTX c) {
    {   /* 009ce880 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ce885u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9ce880u; recomp_jump(c, 0x9ce885u); return;
}
__attribute__((noinline)) void fn_009ce885(X86 *RECOMP_CTX c) {
    wr32(0xb4a884u, (uint32_t)(c->r[0]));  /* 009ce885 MOV dword ptr [0xb4a884],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ce88a RET */
}
__attribute__((noinline)) void fn_009ce890(X86 *RECOMP_CTX c) {
    {   /* 009ce890 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ce895u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9ce890u; recomp_jump(c, 0x9ce895u); return;
}
__attribute__((noinline)) void fn_009ce895(X86 *RECOMP_CTX c) {
    wr32(0xb4a88cu, (uint32_t)(c->r[0]));  /* 009ce895 MOV dword ptr [0xb4a88c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ce89a RET */
}
__attribute__((noinline)) void fn_009ce8a0(X86 *RECOMP_CTX c) {
    {   /* 009ce8a0 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ce8a5u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9ce8a0u; recomp_jump(c, 0x9ce8a5u); return;
}
__attribute__((noinline)) void fn_009ce8a5(X86 *RECOMP_CTX c) {
    wr32(0xb4a8d4u, (uint32_t)(c->r[0]));  /* 009ce8a5 MOV dword ptr [0xb4a8d4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ce8aa RET */
}
__attribute__((noinline)) void fn_009ce8b0(X86 *RECOMP_CTX c) {
    {   /* 009ce8b0 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ce8b5u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9ce8b0u; recomp_jump(c, 0x9ce8b5u); return;
}
__attribute__((noinline)) void fn_009ce8b5(X86 *RECOMP_CTX c) {
    wr32(0xb4a8bcu, (uint32_t)(c->r[0]));  /* 009ce8b5 MOV dword ptr [0xb4a8bc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ce8ba RET */
}
__attribute__((noinline)) void fn_009ce8c0(X86 *RECOMP_CTX c) {
    {   /* 009ce8c0 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ce8c5u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9ce8c0u; recomp_jump(c, 0x9ce8c5u); return;
}
__attribute__((noinline)) void fn_009ce8c5(X86 *RECOMP_CTX c) {
    wr32(0xb4a888u, (uint32_t)(c->r[0]));  /* 009ce8c5 MOV dword ptr [0xb4a888],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ce8ca RET */
}
__attribute__((noinline)) void fn_009ce8d0(X86 *RECOMP_CTX c) {
    {   /* 009ce8d0 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ce8d5u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9ce8d0u; recomp_jump(c, 0x9ce8d5u); return;
}
__attribute__((noinline)) void fn_009ce8d5(X86 *RECOMP_CTX c) {
    wr32(0xb4a8ccu, (uint32_t)(c->r[0]));  /* 009ce8d5 MOV dword ptr [0xb4a8cc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ce8da RET */
}
__attribute__((noinline)) void fn_009ce8e0(X86 *RECOMP_CTX c) {
    {   /* 009ce8e0 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ce8e5u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9ce8e0u; recomp_jump(c, 0x9ce8e5u); return;
}
__attribute__((noinline)) void fn_009ce8e5(X86 *RECOMP_CTX c) {
    wr32(0xb4a880u, (uint32_t)(c->r[0]));  /* 009ce8e5 MOV dword ptr [0xb4a880],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ce8ea RET */
}
__attribute__((noinline)) void fn_009ce8f0(X86 *RECOMP_CTX c) {
    {   /* 009ce8f0 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ce8f5u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9ce8f0u; recomp_jump(c, 0x9ce8f5u); return;
}
__attribute__((noinline)) void fn_009ce8f5(X86 *RECOMP_CTX c) {
    wr32(0xb4a89cu, (uint32_t)(c->r[0]));  /* 009ce8f5 MOV dword ptr [0xb4a89c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ce8fa RET */
}
__attribute__((noinline)) void fn_009ce900(X86 *RECOMP_CTX c) {
    {   /* 009ce900 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ce905u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9ce900u; recomp_jump(c, 0x9ce905u); return;
}
__attribute__((noinline)) void fn_009ce905(X86 *RECOMP_CTX c) {
    wr32(0xb4a8b4u, (uint32_t)(c->r[0]));  /* 009ce905 MOV dword ptr [0xb4a8b4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ce90a RET */
}
__attribute__((noinline)) void fn_009ce910(X86 *RECOMP_CTX c) {
    {   /* 009ce910 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ce915u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9ce910u; recomp_jump(c, 0x9ce915u); return;
}
__attribute__((noinline)) void fn_009ce915(X86 *RECOMP_CTX c) {
    wr32(0xb4a8b0u, (uint32_t)(c->r[0]));  /* 009ce915 MOV dword ptr [0xb4a8b0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ce91a RET */
}
__attribute__((noinline)) void fn_009ce920(X86 *RECOMP_CTX c) {
    {   /* 009ce920 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ce925u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9ce920u; recomp_jump(c, 0x9ce925u); return;
}
__attribute__((noinline)) void fn_009ce925(X86 *RECOMP_CTX c) {
    wr32(0xb4a8b8u, (uint32_t)(c->r[0]));  /* 009ce925 MOV dword ptr [0xb4a8b8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ce92a RET */
}
__attribute__((noinline)) void fn_009ce930(X86 *RECOMP_CTX c) {
    {   /* 009ce930 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ce935u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9ce930u; recomp_jump(c, 0x9ce935u); return;
}
__attribute__((noinline)) void fn_009ce935(X86 *RECOMP_CTX c) {
    wr32(0xb4a8acu, (uint32_t)(c->r[0]));  /* 009ce935 MOV dword ptr [0xb4a8ac],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ce93a RET */
}
__attribute__((noinline)) void fn_009ce940(X86 *RECOMP_CTX c) {
    {   /* 009ce940 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ce945u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9ce940u; recomp_jump(c, 0x9ce945u); return;
}
__attribute__((noinline)) void fn_009ce945(X86 *RECOMP_CTX c) {
    wr32(0xb4a890u, (uint32_t)(c->r[0]));  /* 009ce945 MOV dword ptr [0xb4a890],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ce94a RET */
}
__attribute__((noinline)) void fn_009ce950(X86 *RECOMP_CTX c) {
    {   /* 009ce950 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ce955u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9ce950u; recomp_jump(c, 0x9ce955u); return;
}
__attribute__((noinline)) void fn_009ce955(X86 *RECOMP_CTX c) {
    wr32(0xb4a8c0u, (uint32_t)(c->r[0]));  /* 009ce955 MOV dword ptr [0xb4a8c0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ce95a RET */
}
__attribute__((noinline)) void fn_009ce960(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb4a8c8u;  /* 009ce960 MOV ECX,0xb4a8c8 */
    c->eip = 0x9ce965u; recomp_jump(c, 0x6f0c20u); return;  /* 009ce965 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009ce970(X86 *RECOMP_CTX c) {
    {   /* 009ce970 PUSH 0xb4d0bc */
        uint32_t v_ = 0xb4d0bcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ce975 PUSH 0xa395a8 */
        uint32_t v_ = 0xa395a8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4a8a0u;  /* 009ce97a MOV ECX,0xb4a8a0 */
    {   /* 009ce97f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ce984u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9ce97fu; recomp_jump(c, 0x9ce984u); return;
}
__attribute__((noinline)) void fn_009ce984(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ce984 RET */
}
__attribute__((noinline)) void fn_009ce990(X86 *RECOMP_CTX c) {
    {   /* 009ce990 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ce995u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9ce990u; recomp_jump(c, 0x9ce995u); return;
}
__attribute__((noinline)) void fn_009ce995(X86 *RECOMP_CTX c) {
    wr32(0xb4a900u, (uint32_t)(c->r[0]));  /* 009ce995 MOV dword ptr [0xb4a900],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ce99a RET */
}
__attribute__((noinline)) void fn_009ce9a0(X86 *RECOMP_CTX c) {
    {   /* 009ce9a0 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ce9a5u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9ce9a0u; recomp_jump(c, 0x9ce9a5u); return;
}
__attribute__((noinline)) void fn_009ce9a5(X86 *RECOMP_CTX c) {
    wr32(0xb4a8e4u, (uint32_t)(c->r[0]));  /* 009ce9a5 MOV dword ptr [0xb4a8e4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ce9aa RET */
}
__attribute__((noinline)) void fn_009ce9b0(X86 *RECOMP_CTX c) {
    {   /* 009ce9b0 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ce9b5u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9ce9b0u; recomp_jump(c, 0x9ce9b5u); return;
}
__attribute__((noinline)) void fn_009ce9b5(X86 *RECOMP_CTX c) {
    wr32(0xb4a8fcu, (uint32_t)(c->r[0]));  /* 009ce9b5 MOV dword ptr [0xb4a8fc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ce9ba RET */
}
__attribute__((noinline)) void fn_009ce9c0(X86 *RECOMP_CTX c) {
    {   /* 009ce9c0 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ce9c5u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9ce9c0u; recomp_jump(c, 0x9ce9c5u); return;
}
__attribute__((noinline)) void fn_009ce9c5(X86 *RECOMP_CTX c) {
    wr32(0xb4a924u, (uint32_t)(c->r[0]));  /* 009ce9c5 MOV dword ptr [0xb4a924],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ce9ca RET */
}
__attribute__((noinline)) void fn_009ce9d0(X86 *RECOMP_CTX c) {
    {   /* 009ce9d0 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ce9d5u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9ce9d0u; recomp_jump(c, 0x9ce9d5u); return;
}
__attribute__((noinline)) void fn_009ce9d5(X86 *RECOMP_CTX c) {
    wr32(0xb4a908u, (uint32_t)(c->r[0]));  /* 009ce9d5 MOV dword ptr [0xb4a908],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ce9da RET */
}
__attribute__((noinline)) void fn_009ce9e0(X86 *RECOMP_CTX c) {
    {   /* 009ce9e0 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ce9e5u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9ce9e0u; recomp_jump(c, 0x9ce9e5u); return;
}
__attribute__((noinline)) void fn_009ce9e5(X86 *RECOMP_CTX c) {
    wr32(0xb4a8e0u, (uint32_t)(c->r[0]));  /* 009ce9e5 MOV dword ptr [0xb4a8e0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ce9ea RET */
}
__attribute__((noinline)) void fn_009ce9f0(X86 *RECOMP_CTX c) {
    {   /* 009ce9f0 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ce9f5u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9ce9f0u; recomp_jump(c, 0x9ce9f5u); return;
}
__attribute__((noinline)) void fn_009ce9f5(X86 *RECOMP_CTX c) {
    wr32(0xb4a930u, (uint32_t)(c->r[0]));  /* 009ce9f5 MOV dword ptr [0xb4a930],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ce9fa RET */
}
__attribute__((noinline)) void fn_009cea00(X86 *RECOMP_CTX c) {
    {   /* 009cea00 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cea05u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9cea00u; recomp_jump(c, 0x9cea05u); return;
}
__attribute__((noinline)) void fn_009cea05(X86 *RECOMP_CTX c) {
    wr32(0xb4a8ecu, (uint32_t)(c->r[0]));  /* 009cea05 MOV dword ptr [0xb4a8ec],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cea0a RET */
}
__attribute__((noinline)) void fn_009cea10(X86 *RECOMP_CTX c) {
    {   /* 009cea10 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cea15u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9cea10u; recomp_jump(c, 0x9cea15u); return;
}
__attribute__((noinline)) void fn_009cea15(X86 *RECOMP_CTX c) {
    wr32(0xb4a8f4u, (uint32_t)(c->r[0]));  /* 009cea15 MOV dword ptr [0xb4a8f4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cea1a RET */
}
__attribute__((noinline)) void fn_009cea20(X86 *RECOMP_CTX c) {
    {   /* 009cea20 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cea25u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9cea20u; recomp_jump(c, 0x9cea25u); return;
}
__attribute__((noinline)) void fn_009cea25(X86 *RECOMP_CTX c) {
    wr32(0xb4a934u, (uint32_t)(c->r[0]));  /* 009cea25 MOV dword ptr [0xb4a934],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cea2a RET */
}
__attribute__((noinline)) void fn_009cea30(X86 *RECOMP_CTX c) {
    {   /* 009cea30 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cea35u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9cea30u; recomp_jump(c, 0x9cea35u); return;
}
__attribute__((noinline)) void fn_009cea35(X86 *RECOMP_CTX c) {
    wr32(0xb4a91cu, (uint32_t)(c->r[0]));  /* 009cea35 MOV dword ptr [0xb4a91c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cea3a RET */
}
__attribute__((noinline)) void fn_009cea40(X86 *RECOMP_CTX c) {
    {   /* 009cea40 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cea45u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9cea40u; recomp_jump(c, 0x9cea45u); return;
}
__attribute__((noinline)) void fn_009cea45(X86 *RECOMP_CTX c) {
    wr32(0xb4a8f0u, (uint32_t)(c->r[0]));  /* 009cea45 MOV dword ptr [0xb4a8f0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cea4a RET */
}
__attribute__((noinline)) void fn_009cea50(X86 *RECOMP_CTX c) {
    {   /* 009cea50 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cea55u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9cea50u; recomp_jump(c, 0x9cea55u); return;
}
__attribute__((noinline)) void fn_009cea55(X86 *RECOMP_CTX c) {
    wr32(0xb4a92cu, (uint32_t)(c->r[0]));  /* 009cea55 MOV dword ptr [0xb4a92c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cea5a RET */
}
__attribute__((noinline)) void fn_009cea60(X86 *RECOMP_CTX c) {
    {   /* 009cea60 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cea65u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9cea60u; recomp_jump(c, 0x9cea65u); return;
}
__attribute__((noinline)) void fn_009cea65(X86 *RECOMP_CTX c) {
    wr32(0xb4a8e8u, (uint32_t)(c->r[0]));  /* 009cea65 MOV dword ptr [0xb4a8e8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cea6a RET */
}
__attribute__((noinline)) void fn_009cea70(X86 *RECOMP_CTX c) {
    {   /* 009cea70 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cea75u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9cea70u; recomp_jump(c, 0x9cea75u); return;
}
__attribute__((noinline)) void fn_009cea75(X86 *RECOMP_CTX c) {
    wr32(0xb4a904u, (uint32_t)(c->r[0]));  /* 009cea75 MOV dword ptr [0xb4a904],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cea7a RET */
}
__attribute__((noinline)) void fn_009cea80(X86 *RECOMP_CTX c) {
    {   /* 009cea80 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cea85u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9cea80u; recomp_jump(c, 0x9cea85u); return;
}
__attribute__((noinline)) void fn_009cea85(X86 *RECOMP_CTX c) {
    wr32(0xb4a914u, (uint32_t)(c->r[0]));  /* 009cea85 MOV dword ptr [0xb4a914],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cea8a RET */
}
__attribute__((noinline)) void fn_009cea90(X86 *RECOMP_CTX c) {
    {   /* 009cea90 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cea95u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9cea90u; recomp_jump(c, 0x9cea95u); return;
}
__attribute__((noinline)) void fn_009cea95(X86 *RECOMP_CTX c) {
    wr32(0xb4a910u, (uint32_t)(c->r[0]));  /* 009cea95 MOV dword ptr [0xb4a910],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cea9a RET */
}
__attribute__((noinline)) void fn_009ceaa0(X86 *RECOMP_CTX c) {
    {   /* 009ceaa0 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ceaa5u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9ceaa0u; recomp_jump(c, 0x9ceaa5u); return;
}
__attribute__((noinline)) void fn_009ceaa5(X86 *RECOMP_CTX c) {
    wr32(0xb4a918u, (uint32_t)(c->r[0]));  /* 009ceaa5 MOV dword ptr [0xb4a918],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ceaaa RET */
}
__attribute__((noinline)) void fn_009ceab0(X86 *RECOMP_CTX c) {
    {   /* 009ceab0 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ceab5u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9ceab0u; recomp_jump(c, 0x9ceab5u); return;
}
__attribute__((noinline)) void fn_009ceab5(X86 *RECOMP_CTX c) {
    wr32(0xb4a90cu, (uint32_t)(c->r[0]));  /* 009ceab5 MOV dword ptr [0xb4a90c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ceaba RET */
}
__attribute__((noinline)) void fn_009ceac0(X86 *RECOMP_CTX c) {
    {   /* 009ceac0 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ceac5u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9ceac0u; recomp_jump(c, 0x9ceac5u); return;
}
__attribute__((noinline)) void fn_009ceac5(X86 *RECOMP_CTX c) {
    wr32(0xb4a8f8u, (uint32_t)(c->r[0]));  /* 009ceac5 MOV dword ptr [0xb4a8f8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ceaca RET */
}
__attribute__((noinline)) void fn_009cead0(X86 *RECOMP_CTX c) {
    {   /* 009cead0 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cead5u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9cead0u; recomp_jump(c, 0x9cead5u); return;
}
__attribute__((noinline)) void fn_009cead5(X86 *RECOMP_CTX c) {
    wr32(0xb4a920u, (uint32_t)(c->r[0]));  /* 009cead5 MOV dword ptr [0xb4a920],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ceada RET */
}
__attribute__((noinline)) void fn_009ceae0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb4a928u;  /* 009ceae0 MOV ECX,0xb4a928 */
    c->eip = 0x9ceae5u; recomp_jump(c, 0x6f0c20u); return;  /* 009ceae5 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009ceaf0(X86 *RECOMP_CTX c) {
    {   /* 009ceaf0 PUSH 0xb49394 */
        uint32_t v_ = 0xb49394u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ceaf5 PUSH 0xa395c8 */
        uint32_t v_ = 0xa395c8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4a8d8u;  /* 009ceafa MOV ECX,0xb4a8d8 */
    {   /* 009ceaff CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ceb04u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9ceaffu; recomp_jump(c, 0x9ceb04u); return;
}
__attribute__((noinline)) void fn_009ceb04(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ceb04 RET */
}
__attribute__((noinline)) void fn_009ceb10(X86 *RECOMP_CTX c) {
    {   /* 009ceb10 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ceb15u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9ceb10u; recomp_jump(c, 0x9ceb15u); return;
}
__attribute__((noinline)) void fn_009ceb15(X86 *RECOMP_CTX c) {
    wr32(0xb4a960u, (uint32_t)(c->r[0]));  /* 009ceb15 MOV dword ptr [0xb4a960],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ceb1a RET */
}
__attribute__((noinline)) void fn_009ceb20(X86 *RECOMP_CTX c) {
    {   /* 009ceb20 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ceb25u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9ceb20u; recomp_jump(c, 0x9ceb25u); return;
}
__attribute__((noinline)) void fn_009ceb25(X86 *RECOMP_CTX c) {
    wr32(0xb4a944u, (uint32_t)(c->r[0]));  /* 009ceb25 MOV dword ptr [0xb4a944],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ceb2a RET */
}
__attribute__((noinline)) void fn_009ceb30(X86 *RECOMP_CTX c) {
    {   /* 009ceb30 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ceb35u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9ceb30u; recomp_jump(c, 0x9ceb35u); return;
}
__attribute__((noinline)) void fn_009ceb35(X86 *RECOMP_CTX c) {
    wr32(0xb4a95cu, (uint32_t)(c->r[0]));  /* 009ceb35 MOV dword ptr [0xb4a95c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ceb3a RET */
}
__attribute__((noinline)) void fn_009ceb40(X86 *RECOMP_CTX c) {
    {   /* 009ceb40 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ceb45u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9ceb40u; recomp_jump(c, 0x9ceb45u); return;
}
__attribute__((noinline)) void fn_009ceb45(X86 *RECOMP_CTX c) {
    wr32(0xb4a984u, (uint32_t)(c->r[0]));  /* 009ceb45 MOV dword ptr [0xb4a984],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ceb4a RET */
}
__attribute__((noinline)) void fn_009ceb50(X86 *RECOMP_CTX c) {
    {   /* 009ceb50 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ceb55u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9ceb50u; recomp_jump(c, 0x9ceb55u); return;
}
__attribute__((noinline)) void fn_009ceb55(X86 *RECOMP_CTX c) {
    wr32(0xb4a968u, (uint32_t)(c->r[0]));  /* 009ceb55 MOV dword ptr [0xb4a968],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ceb5a RET */
}
__attribute__((noinline)) void fn_009ceb60(X86 *RECOMP_CTX c) {
    {   /* 009ceb60 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ceb65u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9ceb60u; recomp_jump(c, 0x9ceb65u); return;
}
__attribute__((noinline)) void fn_009ceb65(X86 *RECOMP_CTX c) {
    wr32(0xb4a940u, (uint32_t)(c->r[0]));  /* 009ceb65 MOV dword ptr [0xb4a940],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ceb6a RET */
}
__attribute__((noinline)) void fn_009ceb70(X86 *RECOMP_CTX c) {
    {   /* 009ceb70 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ceb75u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9ceb70u; recomp_jump(c, 0x9ceb75u); return;
}
__attribute__((noinline)) void fn_009ceb75(X86 *RECOMP_CTX c) {
    wr32(0xb4a990u, (uint32_t)(c->r[0]));  /* 009ceb75 MOV dword ptr [0xb4a990],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ceb7a RET */
}
__attribute__((noinline)) void fn_009ceb80(X86 *RECOMP_CTX c) {
    {   /* 009ceb80 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ceb85u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9ceb80u; recomp_jump(c, 0x9ceb85u); return;
}
__attribute__((noinline)) void fn_009ceb85(X86 *RECOMP_CTX c) {
    wr32(0xb4a94cu, (uint32_t)(c->r[0]));  /* 009ceb85 MOV dword ptr [0xb4a94c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ceb8a RET */
}
__attribute__((noinline)) void fn_009ceb90(X86 *RECOMP_CTX c) {
    {   /* 009ceb90 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ceb95u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9ceb90u; recomp_jump(c, 0x9ceb95u); return;
}
__attribute__((noinline)) void fn_009ceb95(X86 *RECOMP_CTX c) {
    wr32(0xb4a954u, (uint32_t)(c->r[0]));  /* 009ceb95 MOV dword ptr [0xb4a954],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ceb9a RET */
}
__attribute__((noinline)) void fn_009ceba0(X86 *RECOMP_CTX c) {
    {   /* 009ceba0 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ceba5u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9ceba0u; recomp_jump(c, 0x9ceba5u); return;
}
__attribute__((noinline)) void fn_009ceba5(X86 *RECOMP_CTX c) {
    wr32(0xb4a994u, (uint32_t)(c->r[0]));  /* 009ceba5 MOV dword ptr [0xb4a994],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cebaa RET */
}
__attribute__((noinline)) void fn_009cebb0(X86 *RECOMP_CTX c) {
    {   /* 009cebb0 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cebb5u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9cebb0u; recomp_jump(c, 0x9cebb5u); return;
}
__attribute__((noinline)) void fn_009cebb5(X86 *RECOMP_CTX c) {
    wr32(0xb4a97cu, (uint32_t)(c->r[0]));  /* 009cebb5 MOV dword ptr [0xb4a97c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cebba RET */
}
__attribute__((noinline)) void fn_009cebc0(X86 *RECOMP_CTX c) {
    {   /* 009cebc0 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cebc5u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9cebc0u; recomp_jump(c, 0x9cebc5u); return;
}
__attribute__((noinline)) void fn_009cebc5(X86 *RECOMP_CTX c) {
    wr32(0xb4a950u, (uint32_t)(c->r[0]));  /* 009cebc5 MOV dword ptr [0xb4a950],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cebca RET */
}
__attribute__((noinline)) void fn_009cebd0(X86 *RECOMP_CTX c) {
    {   /* 009cebd0 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cebd5u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9cebd0u; recomp_jump(c, 0x9cebd5u); return;
}
__attribute__((noinline)) void fn_009cebd5(X86 *RECOMP_CTX c) {
    wr32(0xb4a98cu, (uint32_t)(c->r[0]));  /* 009cebd5 MOV dword ptr [0xb4a98c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cebda RET */
}
__attribute__((noinline)) void fn_009cebe0(X86 *RECOMP_CTX c) {
    {   /* 009cebe0 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cebe5u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9cebe0u; recomp_jump(c, 0x9cebe5u); return;
}
__attribute__((noinline)) void fn_009cebe5(X86 *RECOMP_CTX c) {
    wr32(0xb4a948u, (uint32_t)(c->r[0]));  /* 009cebe5 MOV dword ptr [0xb4a948],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cebea RET */
}
__attribute__((noinline)) void fn_009cebf0(X86 *RECOMP_CTX c) {
    {   /* 009cebf0 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cebf5u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9cebf0u; recomp_jump(c, 0x9cebf5u); return;
}
__attribute__((noinline)) void fn_009cebf5(X86 *RECOMP_CTX c) {
    wr32(0xb4a964u, (uint32_t)(c->r[0]));  /* 009cebf5 MOV dword ptr [0xb4a964],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cebfa RET */
}
__attribute__((noinline)) void fn_009cec00(X86 *RECOMP_CTX c) {
    {   /* 009cec00 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cec05u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9cec00u; recomp_jump(c, 0x9cec05u); return;
}
__attribute__((noinline)) void fn_009cec05(X86 *RECOMP_CTX c) {
    wr32(0xb4a974u, (uint32_t)(c->r[0]));  /* 009cec05 MOV dword ptr [0xb4a974],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cec0a RET */
}
__attribute__((noinline)) void fn_009cec10(X86 *RECOMP_CTX c) {
    {   /* 009cec10 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cec15u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9cec10u; recomp_jump(c, 0x9cec15u); return;
}
__attribute__((noinline)) void fn_009cec15(X86 *RECOMP_CTX c) {
    wr32(0xb4a970u, (uint32_t)(c->r[0]));  /* 009cec15 MOV dword ptr [0xb4a970],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cec1a RET */
}
__attribute__((noinline)) void fn_009cec20(X86 *RECOMP_CTX c) {
    {   /* 009cec20 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cec25u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9cec20u; recomp_jump(c, 0x9cec25u); return;
}
__attribute__((noinline)) void fn_009cec25(X86 *RECOMP_CTX c) {
    wr32(0xb4a978u, (uint32_t)(c->r[0]));  /* 009cec25 MOV dword ptr [0xb4a978],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cec2a RET */
}
__attribute__((noinline)) void fn_009cec30(X86 *RECOMP_CTX c) {
    {   /* 009cec30 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cec35u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9cec30u; recomp_jump(c, 0x9cec35u); return;
}
__attribute__((noinline)) void fn_009cec35(X86 *RECOMP_CTX c) {
    wr32(0xb4a96cu, (uint32_t)(c->r[0]));  /* 009cec35 MOV dword ptr [0xb4a96c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cec3a RET */
}
__attribute__((noinline)) void fn_009cec40(X86 *RECOMP_CTX c) {
    {   /* 009cec40 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cec45u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9cec40u; recomp_jump(c, 0x9cec45u); return;
}
__attribute__((noinline)) void fn_009cec45(X86 *RECOMP_CTX c) {
    wr32(0xb4a958u, (uint32_t)(c->r[0]));  /* 009cec45 MOV dword ptr [0xb4a958],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cec4a RET */
}
__attribute__((noinline)) void fn_009cec50(X86 *RECOMP_CTX c) {
    {   /* 009cec50 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cec55u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9cec50u; recomp_jump(c, 0x9cec55u); return;
}
__attribute__((noinline)) void fn_009cec55(X86 *RECOMP_CTX c) {
    wr32(0xb4a980u, (uint32_t)(c->r[0]));  /* 009cec55 MOV dword ptr [0xb4a980],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cec5a RET */
}
__attribute__((noinline)) void fn_009cec60(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb4a988u;  /* 009cec60 MOV ECX,0xb4a988 */
    c->eip = 0x9cec65u; recomp_jump(c, 0x6f0c20u); return;  /* 009cec65 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009cec70(X86 *RECOMP_CTX c) {
    {   /* 009cec70 PUSH 0xae7d38 */
        uint32_t v_ = 0xae7d38u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009cec75 PUSH 0xa395dc */
        uint32_t v_ = 0xa395dcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4a938u;  /* 009cec7a MOV ECX,0xb4a938 */
    {   /* 009cec7f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cec84u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9cec7fu; recomp_jump(c, 0x9cec84u); return;
}
__attribute__((noinline)) void fn_009cec84(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cec84 RET */
}
__attribute__((noinline)) void fn_009cec90(X86 *RECOMP_CTX c) {
    {   /* 009cec90 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cec95u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9cec90u; recomp_jump(c, 0x9cec95u); return;
}
__attribute__((noinline)) void fn_009cec95(X86 *RECOMP_CTX c) {
    wr32(0xb4a9b8u, (uint32_t)(c->r[0]));  /* 009cec95 MOV dword ptr [0xb4a9b8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cec9a RET */
}
__attribute__((noinline)) void fn_009ceca0(X86 *RECOMP_CTX c) {
    {   /* 009ceca0 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ceca5u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9ceca0u; recomp_jump(c, 0x9ceca5u); return;
}
__attribute__((noinline)) void fn_009ceca5(X86 *RECOMP_CTX c) {
    wr32(0xb4a99cu, (uint32_t)(c->r[0]));  /* 009ceca5 MOV dword ptr [0xb4a99c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cecaa RET */
}
__attribute__((noinline)) void fn_009cecb0(X86 *RECOMP_CTX c) {
    {   /* 009cecb0 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cecb5u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9cecb0u; recomp_jump(c, 0x9cecb5u); return;
}
__attribute__((noinline)) void fn_009cecb5(X86 *RECOMP_CTX c) {
    wr32(0xb4a9b4u, (uint32_t)(c->r[0]));  /* 009cecb5 MOV dword ptr [0xb4a9b4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cecba RET */
}
__attribute__((noinline)) void fn_009cecc0(X86 *RECOMP_CTX c) {
    {   /* 009cecc0 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cecc5u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9cecc0u; recomp_jump(c, 0x9cecc5u); return;
}
__attribute__((noinline)) void fn_009cecc5(X86 *RECOMP_CTX c) {
    wr32(0xb4a9e4u, (uint32_t)(c->r[0]));  /* 009cecc5 MOV dword ptr [0xb4a9e4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cecca RET */
}
__attribute__((noinline)) void fn_009cecd0(X86 *RECOMP_CTX c) {
    {   /* 009cecd0 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cecd5u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9cecd0u; recomp_jump(c, 0x9cecd5u); return;
}
__attribute__((noinline)) void fn_009cecd5(X86 *RECOMP_CTX c) {
    wr32(0xb4a9c8u, (uint32_t)(c->r[0]));  /* 009cecd5 MOV dword ptr [0xb4a9c8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cecda RET */
}
__attribute__((noinline)) void fn_009cece0(X86 *RECOMP_CTX c) {
    {   /* 009cece0 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cece5u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9cece0u; recomp_jump(c, 0x9cece5u); return;
}
__attribute__((noinline)) void fn_009cece5(X86 *RECOMP_CTX c) {
    wr32(0xb4a998u, (uint32_t)(c->r[0]));  /* 009cece5 MOV dword ptr [0xb4a998],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cecea RET */
}
__attribute__((noinline)) void fn_009cecf0(X86 *RECOMP_CTX c) {
    {   /* 009cecf0 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cecf5u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9cecf0u; recomp_jump(c, 0x9cecf5u); return;
}
__attribute__((noinline)) void fn_009cecf5(X86 *RECOMP_CTX c) {
    wr32(0xb4a9f0u, (uint32_t)(c->r[0]));  /* 009cecf5 MOV dword ptr [0xb4a9f0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cecfa RET */
}
__attribute__((noinline)) void fn_009ced00(X86 *RECOMP_CTX c) {
    {   /* 009ced00 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ced05u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9ced00u; recomp_jump(c, 0x9ced05u); return;
}
__attribute__((noinline)) void fn_009ced05(X86 *RECOMP_CTX c) {
    wr32(0xb4a9a4u, (uint32_t)(c->r[0]));  /* 009ced05 MOV dword ptr [0xb4a9a4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ced0a RET */
}
__attribute__((noinline)) void fn_009ced10(X86 *RECOMP_CTX c) {
    {   /* 009ced10 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ced15u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9ced10u; recomp_jump(c, 0x9ced15u); return;
}
__attribute__((noinline)) void fn_009ced15(X86 *RECOMP_CTX c) {
    wr32(0xb4a9acu, (uint32_t)(c->r[0]));  /* 009ced15 MOV dword ptr [0xb4a9ac],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ced1a RET */
}
__attribute__((noinline)) void fn_009ced20(X86 *RECOMP_CTX c) {
    {   /* 009ced20 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ced25u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9ced20u; recomp_jump(c, 0x9ced25u); return;
}
__attribute__((noinline)) void fn_009ced25(X86 *RECOMP_CTX c) {
    wr32(0xb4a9f4u, (uint32_t)(c->r[0]));  /* 009ced25 MOV dword ptr [0xb4a9f4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ced2a RET */
}
__attribute__((noinline)) void fn_009ced30(X86 *RECOMP_CTX c) {
    {   /* 009ced30 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ced35u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9ced30u; recomp_jump(c, 0x9ced35u); return;
}
__attribute__((noinline)) void fn_009ced35(X86 *RECOMP_CTX c) {
    wr32(0xb4a9dcu, (uint32_t)(c->r[0]));  /* 009ced35 MOV dword ptr [0xb4a9dc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ced3a RET */
}
__attribute__((noinline)) void fn_009ced40(X86 *RECOMP_CTX c) {
    {   /* 009ced40 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ced45u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9ced40u; recomp_jump(c, 0x9ced45u); return;
}
__attribute__((noinline)) void fn_009ced45(X86 *RECOMP_CTX c) {
    wr32(0xb4a9a8u, (uint32_t)(c->r[0]));  /* 009ced45 MOV dword ptr [0xb4a9a8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ced4a RET */
}
__attribute__((noinline)) void fn_009ced50(X86 *RECOMP_CTX c) {
    {   /* 009ced50 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ced55u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9ced50u; recomp_jump(c, 0x9ced55u); return;
}
__attribute__((noinline)) void fn_009ced55(X86 *RECOMP_CTX c) {
    wr32(0xb4a9ecu, (uint32_t)(c->r[0]));  /* 009ced55 MOV dword ptr [0xb4a9ec],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ced5a RET */
}
__attribute__((noinline)) void fn_009ced60(X86 *RECOMP_CTX c) {
    {   /* 009ced60 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ced65u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9ced60u; recomp_jump(c, 0x9ced65u); return;
}
__attribute__((noinline)) void fn_009ced65(X86 *RECOMP_CTX c) {
    wr32(0xb4a9a0u, (uint32_t)(c->r[0]));  /* 009ced65 MOV dword ptr [0xb4a9a0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ced6a RET */
}
__attribute__((noinline)) void fn_009ced70(X86 *RECOMP_CTX c) {
    {   /* 009ced70 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ced75u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9ced70u; recomp_jump(c, 0x9ced75u); return;
}
__attribute__((noinline)) void fn_009ced75(X86 *RECOMP_CTX c) {
    wr32(0xb4a9c4u, (uint32_t)(c->r[0]));  /* 009ced75 MOV dword ptr [0xb4a9c4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ced7a RET */
}
__attribute__((noinline)) void fn_009ced80(X86 *RECOMP_CTX c) {
    {   /* 009ced80 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ced85u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9ced80u; recomp_jump(c, 0x9ced85u); return;
}
__attribute__((noinline)) void fn_009ced85(X86 *RECOMP_CTX c) {
    wr32(0xb4a9d4u, (uint32_t)(c->r[0]));  /* 009ced85 MOV dword ptr [0xb4a9d4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ced8a RET */
}
__attribute__((noinline)) void fn_009ced90(X86 *RECOMP_CTX c) {
    {   /* 009ced90 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ced95u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9ced90u; recomp_jump(c, 0x9ced95u); return;
}
__attribute__((noinline)) void fn_009ced95(X86 *RECOMP_CTX c) {
    wr32(0xb4a9d0u, (uint32_t)(c->r[0]));  /* 009ced95 MOV dword ptr [0xb4a9d0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ced9a RET */
}
__attribute__((noinline)) void fn_009ceda0(X86 *RECOMP_CTX c) {
    {   /* 009ceda0 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ceda5u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9ceda0u; recomp_jump(c, 0x9ceda5u); return;
}
__attribute__((noinline)) void fn_009ceda5(X86 *RECOMP_CTX c) {
    wr32(0xb4a9d8u, (uint32_t)(c->r[0]));  /* 009ceda5 MOV dword ptr [0xb4a9d8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cedaa RET */
}
__attribute__((noinline)) void fn_009cedb0(X86 *RECOMP_CTX c) {
    {   /* 009cedb0 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cedb5u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9cedb0u; recomp_jump(c, 0x9cedb5u); return;
}
__attribute__((noinline)) void fn_009cedb5(X86 *RECOMP_CTX c) {
    wr32(0xb4a9ccu, (uint32_t)(c->r[0]));  /* 009cedb5 MOV dword ptr [0xb4a9cc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cedba RET */
}
__attribute__((noinline)) void fn_009cedc0(X86 *RECOMP_CTX c) {
    {   /* 009cedc0 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cedc5u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9cedc0u; recomp_jump(c, 0x9cedc5u); return;
}
__attribute__((noinline)) void fn_009cedc5(X86 *RECOMP_CTX c) {
    wr32(0xb4a9b0u, (uint32_t)(c->r[0]));  /* 009cedc5 MOV dword ptr [0xb4a9b0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cedca RET */
}
__attribute__((noinline)) void fn_009cedd0(X86 *RECOMP_CTX c) {
    {   /* 009cedd0 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cedd5u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9cedd0u; recomp_jump(c, 0x9cedd5u); return;
}
__attribute__((noinline)) void fn_009cedd5(X86 *RECOMP_CTX c) {
    wr32(0xb4a9e0u, (uint32_t)(c->r[0]));  /* 009cedd5 MOV dword ptr [0xb4a9e0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cedda RET */
}
__attribute__((noinline)) void fn_009cede0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb4a9e8u;  /* 009cede0 MOV ECX,0xb4a9e8 */
    c->eip = 0x9cede5u; recomp_jump(c, 0x6f0c20u); return;  /* 009cede5 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009cedf0(X86 *RECOMP_CTX c) {
    {   /* 009cedf0 PUSH 0xae7d44 */
        uint32_t v_ = 0xae7d44u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009cedf5 PUSH 0xa395ec */
        uint32_t v_ = 0xa395ecu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4a9bcu;  /* 009cedfa MOV ECX,0xb4a9bc */
    {   /* 009cedff CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cee04u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9cedffu; recomp_jump(c, 0x9cee04u); return;
}
__attribute__((noinline)) void fn_009cee04(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cee04 RET */
}
__attribute__((noinline)) void fn_009cee10(X86 *RECOMP_CTX c) {
    {   /* 009cee10 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cee15u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9cee10u; recomp_jump(c, 0x9cee15u); return;
}
__attribute__((noinline)) void fn_009cee15(X86 *RECOMP_CTX c) {
    wr32(0xb4aa20u, (uint32_t)(c->r[0]));  /* 009cee15 MOV dword ptr [0xb4aa20],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cee1a RET */
}
__attribute__((noinline)) void fn_009cee20(X86 *RECOMP_CTX c) {
    {   /* 009cee20 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cee25u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9cee20u; recomp_jump(c, 0x9cee25u); return;
}
__attribute__((noinline)) void fn_009cee25(X86 *RECOMP_CTX c) {
    wr32(0xb4aa04u, (uint32_t)(c->r[0]));  /* 009cee25 MOV dword ptr [0xb4aa04],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cee2a RET */
}
__attribute__((noinline)) void fn_009cee30(X86 *RECOMP_CTX c) {
    {   /* 009cee30 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cee35u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9cee30u; recomp_jump(c, 0x9cee35u); return;
}
__attribute__((noinline)) void fn_009cee35(X86 *RECOMP_CTX c) {
    wr32(0xb4aa1cu, (uint32_t)(c->r[0]));  /* 009cee35 MOV dword ptr [0xb4aa1c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cee3a RET */
}
__attribute__((noinline)) void fn_009cee40(X86 *RECOMP_CTX c) {
    {   /* 009cee40 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cee45u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9cee40u; recomp_jump(c, 0x9cee45u); return;
}
__attribute__((noinline)) void fn_009cee45(X86 *RECOMP_CTX c) {
    wr32(0xb4aa4cu, (uint32_t)(c->r[0]));  /* 009cee45 MOV dword ptr [0xb4aa4c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cee4a RET */
}
__attribute__((noinline)) void fn_009cee50(X86 *RECOMP_CTX c) {
    {   /* 009cee50 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cee55u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9cee50u; recomp_jump(c, 0x9cee55u); return;
}
__attribute__((noinline)) void fn_009cee55(X86 *RECOMP_CTX c) {
    wr32(0xb4aa28u, (uint32_t)(c->r[0]));  /* 009cee55 MOV dword ptr [0xb4aa28],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cee5a RET */
}
__attribute__((noinline)) void fn_009cee60(X86 *RECOMP_CTX c) {
    {   /* 009cee60 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cee65u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9cee60u; recomp_jump(c, 0x9cee65u); return;
}
__attribute__((noinline)) void fn_009cee65(X86 *RECOMP_CTX c) {
    wr32(0xb4aa00u, (uint32_t)(c->r[0]));  /* 009cee65 MOV dword ptr [0xb4aa00],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cee6a RET */
}
__attribute__((noinline)) void fn_009cee70(X86 *RECOMP_CTX c) {
    {   /* 009cee70 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cee75u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9cee70u; recomp_jump(c, 0x9cee75u); return;
}
__attribute__((noinline)) void fn_009cee75(X86 *RECOMP_CTX c) {
    wr32(0xb4aa58u, (uint32_t)(c->r[0]));  /* 009cee75 MOV dword ptr [0xb4aa58],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cee7a RET */
}
__attribute__((noinline)) void fn_009cee80(X86 *RECOMP_CTX c) {
    {   /* 009cee80 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cee85u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9cee80u; recomp_jump(c, 0x9cee85u); return;
}
__attribute__((noinline)) void fn_009cee85(X86 *RECOMP_CTX c) {
    wr32(0xb4aa0cu, (uint32_t)(c->r[0]));  /* 009cee85 MOV dword ptr [0xb4aa0c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cee8a RET */
}
__attribute__((noinline)) void fn_009cee90(X86 *RECOMP_CTX c) {
    {   /* 009cee90 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cee95u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9cee90u; recomp_jump(c, 0x9cee95u); return;
}
__attribute__((noinline)) void fn_009cee95(X86 *RECOMP_CTX c) {
    wr32(0xb4aa14u, (uint32_t)(c->r[0]));  /* 009cee95 MOV dword ptr [0xb4aa14],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cee9a RET */
}
__attribute__((noinline)) void fn_009ceea0(X86 *RECOMP_CTX c) {
    {   /* 009ceea0 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ceea5u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9ceea0u; recomp_jump(c, 0x9ceea5u); return;
}
__attribute__((noinline)) void fn_009ceea5(X86 *RECOMP_CTX c) {
    wr32(0xb4aa5cu, (uint32_t)(c->r[0]));  /* 009ceea5 MOV dword ptr [0xb4aa5c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ceeaa RET */
}
__attribute__((noinline)) void fn_009ceeb0(X86 *RECOMP_CTX c) {
    {   /* 009ceeb0 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ceeb5u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9ceeb0u; recomp_jump(c, 0x9ceeb5u); return;
}
__attribute__((noinline)) void fn_009ceeb5(X86 *RECOMP_CTX c) {
    wr32(0xb4aa44u, (uint32_t)(c->r[0]));  /* 009ceeb5 MOV dword ptr [0xb4aa44],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ceeba RET */
}
__attribute__((noinline)) void fn_009ceec0(X86 *RECOMP_CTX c) {
    {   /* 009ceec0 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ceec5u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9ceec0u; recomp_jump(c, 0x9ceec5u); return;
}
__attribute__((noinline)) void fn_009ceec5(X86 *RECOMP_CTX c) {
    wr32(0xb4aa10u, (uint32_t)(c->r[0]));  /* 009ceec5 MOV dword ptr [0xb4aa10],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ceeca RET */
}
__attribute__((noinline)) void fn_009ceed0(X86 *RECOMP_CTX c) {
    {   /* 009ceed0 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ceed5u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9ceed0u; recomp_jump(c, 0x9ceed5u); return;
}
__attribute__((noinline)) void fn_009ceed5(X86 *RECOMP_CTX c) {
    wr32(0xb4aa54u, (uint32_t)(c->r[0]));  /* 009ceed5 MOV dword ptr [0xb4aa54],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ceeda RET */
}
__attribute__((noinline)) void fn_009ceee0(X86 *RECOMP_CTX c) {
    {   /* 009ceee0 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ceee5u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9ceee0u; recomp_jump(c, 0x9ceee5u); return;
}
__attribute__((noinline)) void fn_009ceee5(X86 *RECOMP_CTX c) {
    wr32(0xb4aa08u, (uint32_t)(c->r[0]));  /* 009ceee5 MOV dword ptr [0xb4aa08],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ceeea RET */
}
__attribute__((noinline)) void fn_009ceef0(X86 *RECOMP_CTX c) {
    {   /* 009ceef0 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ceef5u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9ceef0u; recomp_jump(c, 0x9ceef5u); return;
}
__attribute__((noinline)) void fn_009ceef5(X86 *RECOMP_CTX c) {
    wr32(0xb4aa24u, (uint32_t)(c->r[0]));  /* 009ceef5 MOV dword ptr [0xb4aa24],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ceefa RET */
}
__attribute__((noinline)) void fn_009cef00(X86 *RECOMP_CTX c) {
    {   /* 009cef00 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cef05u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9cef00u; recomp_jump(c, 0x9cef05u); return;
}
__attribute__((noinline)) void fn_009cef05(X86 *RECOMP_CTX c) {
    wr32(0xb4aa34u, (uint32_t)(c->r[0]));  /* 009cef05 MOV dword ptr [0xb4aa34],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cef0a RET */
}
__attribute__((noinline)) void fn_009cef10(X86 *RECOMP_CTX c) {
    {   /* 009cef10 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cef15u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9cef10u; recomp_jump(c, 0x9cef15u); return;
}
__attribute__((noinline)) void fn_009cef15(X86 *RECOMP_CTX c) {
    wr32(0xb4aa30u, (uint32_t)(c->r[0]));  /* 009cef15 MOV dword ptr [0xb4aa30],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cef1a RET */
}
__attribute__((noinline)) void fn_009cef20(X86 *RECOMP_CTX c) {
    {   /* 009cef20 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cef25u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9cef20u; recomp_jump(c, 0x9cef25u); return;
}
__attribute__((noinline)) void fn_009cef25(X86 *RECOMP_CTX c) {
    wr32(0xb4aa40u, (uint32_t)(c->r[0]));  /* 009cef25 MOV dword ptr [0xb4aa40],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cef2a RET */
}
__attribute__((noinline)) void fn_009cef30(X86 *RECOMP_CTX c) {
    {   /* 009cef30 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cef35u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9cef30u; recomp_jump(c, 0x9cef35u); return;
}
__attribute__((noinline)) void fn_009cef35(X86 *RECOMP_CTX c) {
    wr32(0xb4aa2cu, (uint32_t)(c->r[0]));  /* 009cef35 MOV dword ptr [0xb4aa2c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cef3a RET */
}
__attribute__((noinline)) void fn_009cef40(X86 *RECOMP_CTX c) {
    {   /* 009cef40 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cef45u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9cef40u; recomp_jump(c, 0x9cef45u); return;
}
__attribute__((noinline)) void fn_009cef45(X86 *RECOMP_CTX c) {
    wr32(0xb4aa18u, (uint32_t)(c->r[0]));  /* 009cef45 MOV dword ptr [0xb4aa18],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cef4a RET */
}
__attribute__((noinline)) void fn_009cef50(X86 *RECOMP_CTX c) {
    {   /* 009cef50 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cef55u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9cef50u; recomp_jump(c, 0x9cef55u); return;
}
__attribute__((noinline)) void fn_009cef55(X86 *RECOMP_CTX c) {
    wr32(0xb4aa48u, (uint32_t)(c->r[0]));  /* 009cef55 MOV dword ptr [0xb4aa48],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cef5a RET */
}
__attribute__((noinline)) void fn_009cef60(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb4aa50u;  /* 009cef60 MOV ECX,0xb4aa50 */
    c->eip = 0x9cef65u; recomp_jump(c, 0x6f0c20u); return;  /* 009cef65 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009cef70(X86 *RECOMP_CTX c) {
    {   /* 009cef70 PUSH 0xae7d38 */
        uint32_t v_ = 0xae7d38u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009cef75 PUSH 0xa39604 */
        uint32_t v_ = 0xa39604u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4aa38u;  /* 009cef7a MOV ECX,0xb4aa38 */
    {   /* 009cef7f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cef84u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9cef7fu; recomp_jump(c, 0x9cef84u); return;
}
__attribute__((noinline)) void fn_009cef84(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cef84 RET */
}
__attribute__((noinline)) void fn_009cef90(X86 *RECOMP_CTX c) {
    {   /* 009cef90 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cef95u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9cef90u; recomp_jump(c, 0x9cef95u); return;
}
__attribute__((noinline)) void fn_009cef95(X86 *RECOMP_CTX c) {
    wr32(0xb4aa88u, (uint32_t)(c->r[0]));  /* 009cef95 MOV dword ptr [0xb4aa88],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cef9a RET */
}
__attribute__((noinline)) void fn_009cefa0(X86 *RECOMP_CTX c) {
    {   /* 009cefa0 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cefa5u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9cefa0u; recomp_jump(c, 0x9cefa5u); return;
}
__attribute__((noinline)) void fn_009cefa5(X86 *RECOMP_CTX c) {
    wr32(0xb4aa6cu, (uint32_t)(c->r[0]));  /* 009cefa5 MOV dword ptr [0xb4aa6c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cefaa RET */
}
__attribute__((noinline)) void fn_009cefb0(X86 *RECOMP_CTX c) {
    {   /* 009cefb0 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cefb5u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9cefb0u; recomp_jump(c, 0x9cefb5u); return;
}
__attribute__((noinline)) void fn_009cefb5(X86 *RECOMP_CTX c) {
    wr32(0xb4aa84u, (uint32_t)(c->r[0]));  /* 009cefb5 MOV dword ptr [0xb4aa84],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cefba RET */
}
__attribute__((noinline)) void fn_009cefc0(X86 *RECOMP_CTX c) {
    {   /* 009cefc0 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cefc5u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9cefc0u; recomp_jump(c, 0x9cefc5u); return;
}
__attribute__((noinline)) void fn_009cefc5(X86 *RECOMP_CTX c) {
    wr32(0xb4aaacu, (uint32_t)(c->r[0]));  /* 009cefc5 MOV dword ptr [0xb4aaac],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cefca RET */
}
__attribute__((noinline)) void fn_009cefd0(X86 *RECOMP_CTX c) {
    {   /* 009cefd0 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cefd5u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9cefd0u; recomp_jump(c, 0x9cefd5u); return;
}
__attribute__((noinline)) void fn_009cefd5(X86 *RECOMP_CTX c) {
    wr32(0xb4aa90u, (uint32_t)(c->r[0]));  /* 009cefd5 MOV dword ptr [0xb4aa90],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cefda RET */
}
__attribute__((noinline)) void fn_009cefe0(X86 *RECOMP_CTX c) {
    {   /* 009cefe0 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cefe5u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9cefe0u; recomp_jump(c, 0x9cefe5u); return;
}
__attribute__((noinline)) void fn_009cefe5(X86 *RECOMP_CTX c) {
    wr32(0xb4aa68u, (uint32_t)(c->r[0]));  /* 009cefe5 MOV dword ptr [0xb4aa68],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cefea RET */
}
__attribute__((noinline)) void fn_009ceff0(X86 *RECOMP_CTX c) {
    {   /* 009ceff0 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ceff5u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9ceff0u; recomp_jump(c, 0x9ceff5u); return;
}
__attribute__((noinline)) void fn_009ceff5(X86 *RECOMP_CTX c) {
    wr32(0xb4aab8u, (uint32_t)(c->r[0]));  /* 009ceff5 MOV dword ptr [0xb4aab8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ceffa RET */
}
__attribute__((noinline)) void fn_009cf000(X86 *RECOMP_CTX c) {
    {   /* 009cf000 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cf005u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9cf000u; recomp_jump(c, 0x9cf005u); return;
}
__attribute__((noinline)) void fn_009cf005(X86 *RECOMP_CTX c) {
    wr32(0xb4aa74u, (uint32_t)(c->r[0]));  /* 009cf005 MOV dword ptr [0xb4aa74],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cf00a RET */
}
__attribute__((noinline)) void fn_009cf010(X86 *RECOMP_CTX c) {
    {   /* 009cf010 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cf015u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9cf010u; recomp_jump(c, 0x9cf015u); return;
}
__attribute__((noinline)) void fn_009cf015(X86 *RECOMP_CTX c) {
    wr32(0xb4aa7cu, (uint32_t)(c->r[0]));  /* 009cf015 MOV dword ptr [0xb4aa7c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cf01a RET */
}
__attribute__((noinline)) void fn_009cf020(X86 *RECOMP_CTX c) {
    {   /* 009cf020 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cf025u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9cf020u; recomp_jump(c, 0x9cf025u); return;
}
__attribute__((noinline)) void fn_009cf025(X86 *RECOMP_CTX c) {
    wr32(0xb4aabcu, (uint32_t)(c->r[0]));  /* 009cf025 MOV dword ptr [0xb4aabc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cf02a RET */
}
__attribute__((noinline)) void fn_009cf030(X86 *RECOMP_CTX c) {
    {   /* 009cf030 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cf035u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9cf030u; recomp_jump(c, 0x9cf035u); return;
}
__attribute__((noinline)) void fn_009cf035(X86 *RECOMP_CTX c) {
    wr32(0xb4aaa4u, (uint32_t)(c->r[0]));  /* 009cf035 MOV dword ptr [0xb4aaa4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cf03a RET */
}
__attribute__((noinline)) void fn_009cf040(X86 *RECOMP_CTX c) {
    {   /* 009cf040 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cf045u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9cf040u; recomp_jump(c, 0x9cf045u); return;
}
__attribute__((noinline)) void fn_009cf045(X86 *RECOMP_CTX c) {
    wr32(0xb4aa78u, (uint32_t)(c->r[0]));  /* 009cf045 MOV dword ptr [0xb4aa78],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cf04a RET */
}
__attribute__((noinline)) void fn_009cf050(X86 *RECOMP_CTX c) {
    {   /* 009cf050 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cf055u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9cf050u; recomp_jump(c, 0x9cf055u); return;
}
__attribute__((noinline)) void fn_009cf055(X86 *RECOMP_CTX c) {
    wr32(0xb4aab4u, (uint32_t)(c->r[0]));  /* 009cf055 MOV dword ptr [0xb4aab4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cf05a RET */
}
__attribute__((noinline)) void fn_009cf060(X86 *RECOMP_CTX c) {
    {   /* 009cf060 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cf065u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9cf060u; recomp_jump(c, 0x9cf065u); return;
}
__attribute__((noinline)) void fn_009cf065(X86 *RECOMP_CTX c) {
    wr32(0xb4aa70u, (uint32_t)(c->r[0]));  /* 009cf065 MOV dword ptr [0xb4aa70],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cf06a RET */
}
__attribute__((noinline)) void fn_009cf070(X86 *RECOMP_CTX c) {
    {   /* 009cf070 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cf075u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9cf070u; recomp_jump(c, 0x9cf075u); return;
}
__attribute__((noinline)) void fn_009cf075(X86 *RECOMP_CTX c) {
    wr32(0xb4aa8cu, (uint32_t)(c->r[0]));  /* 009cf075 MOV dword ptr [0xb4aa8c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cf07a RET */
}
__attribute__((noinline)) void fn_009cf080(X86 *RECOMP_CTX c) {
    {   /* 009cf080 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cf085u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9cf080u; recomp_jump(c, 0x9cf085u); return;
}
__attribute__((noinline)) void fn_009cf085(X86 *RECOMP_CTX c) {
    wr32(0xb4aa9cu, (uint32_t)(c->r[0]));  /* 009cf085 MOV dword ptr [0xb4aa9c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cf08a RET */
}
__attribute__((noinline)) void fn_009cf090(X86 *RECOMP_CTX c) {
    {   /* 009cf090 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cf095u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9cf090u; recomp_jump(c, 0x9cf095u); return;
}
__attribute__((noinline)) void fn_009cf095(X86 *RECOMP_CTX c) {
    wr32(0xb4aa98u, (uint32_t)(c->r[0]));  /* 009cf095 MOV dword ptr [0xb4aa98],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cf09a RET */
}
__attribute__((noinline)) void fn_009cf0a0(X86 *RECOMP_CTX c) {
    {   /* 009cf0a0 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cf0a5u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9cf0a0u; recomp_jump(c, 0x9cf0a5u); return;
}
__attribute__((noinline)) void fn_009cf0a5(X86 *RECOMP_CTX c) {
    wr32(0xb4aaa0u, (uint32_t)(c->r[0]));  /* 009cf0a5 MOV dword ptr [0xb4aaa0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cf0aa RET */
}
__attribute__((noinline)) void fn_009cf0b0(X86 *RECOMP_CTX c) {
    {   /* 009cf0b0 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cf0b5u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9cf0b0u; recomp_jump(c, 0x9cf0b5u); return;
}
__attribute__((noinline)) void fn_009cf0b5(X86 *RECOMP_CTX c) {
    wr32(0xb4aa94u, (uint32_t)(c->r[0]));  /* 009cf0b5 MOV dword ptr [0xb4aa94],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cf0ba RET */
}
__attribute__((noinline)) void fn_009cf0c0(X86 *RECOMP_CTX c) {
    {   /* 009cf0c0 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cf0c5u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9cf0c0u; recomp_jump(c, 0x9cf0c5u); return;
}
__attribute__((noinline)) void fn_009cf0c5(X86 *RECOMP_CTX c) {
    wr32(0xb4aa80u, (uint32_t)(c->r[0]));  /* 009cf0c5 MOV dword ptr [0xb4aa80],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cf0ca RET */
}
__attribute__((noinline)) void fn_009cf0d0(X86 *RECOMP_CTX c) {
    {   /* 009cf0d0 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cf0d5u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9cf0d0u; recomp_jump(c, 0x9cf0d5u); return;
}
__attribute__((noinline)) void fn_009cf0d5(X86 *RECOMP_CTX c) {
    wr32(0xb4aaa8u, (uint32_t)(c->r[0]));  /* 009cf0d5 MOV dword ptr [0xb4aaa8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cf0da RET */
}
__attribute__((noinline)) void fn_009cf0e0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb4aab0u;  /* 009cf0e0 MOV ECX,0xb4aab0 */
    c->eip = 0x9cf0e5u; recomp_jump(c, 0x6f0c20u); return;  /* 009cf0e5 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009cf0f0(X86 *RECOMP_CTX c) {
    {   /* 009cf0f0 PUSH 0xae7d38 */
        uint32_t v_ = 0xae7d38u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009cf0f5 PUSH 0xa39610 */
        uint32_t v_ = 0xa39610u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4aa60u;  /* 009cf0fa MOV ECX,0xb4aa60 */
    {   /* 009cf0ff CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cf104u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9cf0ffu; recomp_jump(c, 0x9cf104u); return;
}
__attribute__((noinline)) void fn_009cf104(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cf104 RET */
}
__attribute__((noinline)) void fn_009cf110(X86 *RECOMP_CTX c) {
    {   /* 009cf110 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cf115u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9cf110u; recomp_jump(c, 0x9cf115u); return;
}
__attribute__((noinline)) void fn_009cf115(X86 *RECOMP_CTX c) {
    wr32(0xb4aae0u, (uint32_t)(c->r[0]));  /* 009cf115 MOV dword ptr [0xb4aae0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cf11a RET */
}
__attribute__((noinline)) void fn_009cf120(X86 *RECOMP_CTX c) {
    {   /* 009cf120 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cf125u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9cf120u; recomp_jump(c, 0x9cf125u); return;
}
__attribute__((noinline)) void fn_009cf125(X86 *RECOMP_CTX c) {
    wr32(0xb4aac4u, (uint32_t)(c->r[0]));  /* 009cf125 MOV dword ptr [0xb4aac4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cf12a RET */
}
__attribute__((noinline)) void fn_009cf130(X86 *RECOMP_CTX c) {
    {   /* 009cf130 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cf135u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9cf130u; recomp_jump(c, 0x9cf135u); return;
}
__attribute__((noinline)) void fn_009cf135(X86 *RECOMP_CTX c) {
    wr32(0xb4aadcu, (uint32_t)(c->r[0]));  /* 009cf135 MOV dword ptr [0xb4aadc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cf13a RET */
}
__attribute__((noinline)) void fn_009cf140(X86 *RECOMP_CTX c) {
    {   /* 009cf140 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cf145u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9cf140u; recomp_jump(c, 0x9cf145u); return;
}
__attribute__((noinline)) void fn_009cf145(X86 *RECOMP_CTX c) {
    wr32(0xb4ab0cu, (uint32_t)(c->r[0]));  /* 009cf145 MOV dword ptr [0xb4ab0c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cf14a RET */
}
__attribute__((noinline)) void fn_009cf150(X86 *RECOMP_CTX c) {
    {   /* 009cf150 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cf155u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9cf150u; recomp_jump(c, 0x9cf155u); return;
}
__attribute__((noinline)) void fn_009cf155(X86 *RECOMP_CTX c) {
    wr32(0xb4aae8u, (uint32_t)(c->r[0]));  /* 009cf155 MOV dword ptr [0xb4aae8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cf15a RET */
}
__attribute__((noinline)) void fn_009cf160(X86 *RECOMP_CTX c) {
    {   /* 009cf160 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cf165u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9cf160u; recomp_jump(c, 0x9cf165u); return;
}
__attribute__((noinline)) void fn_009cf165(X86 *RECOMP_CTX c) {
    wr32(0xb4aac0u, (uint32_t)(c->r[0]));  /* 009cf165 MOV dword ptr [0xb4aac0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cf16a RET */
}
__attribute__((noinline)) void fn_009cf170(X86 *RECOMP_CTX c) {
    {   /* 009cf170 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cf175u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9cf170u; recomp_jump(c, 0x9cf175u); return;
}
__attribute__((noinline)) void fn_009cf175(X86 *RECOMP_CTX c) {
    wr32(0xb4ab18u, (uint32_t)(c->r[0]));  /* 009cf175 MOV dword ptr [0xb4ab18],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cf17a RET */
}
__attribute__((noinline)) void fn_009cf180(X86 *RECOMP_CTX c) {
    {   /* 009cf180 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cf185u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9cf180u; recomp_jump(c, 0x9cf185u); return;
}
__attribute__((noinline)) void fn_009cf185(X86 *RECOMP_CTX c) {
    wr32(0xb4aaccu, (uint32_t)(c->r[0]));  /* 009cf185 MOV dword ptr [0xb4aacc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cf18a RET */
}
__attribute__((noinline)) void fn_009cf190(X86 *RECOMP_CTX c) {
    {   /* 009cf190 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cf195u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9cf190u; recomp_jump(c, 0x9cf195u); return;
}
__attribute__((noinline)) void fn_009cf195(X86 *RECOMP_CTX c) {
    wr32(0xb4aad4u, (uint32_t)(c->r[0]));  /* 009cf195 MOV dword ptr [0xb4aad4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cf19a RET */
}
__attribute__((noinline)) void fn_009cf1a0(X86 *RECOMP_CTX c) {
    {   /* 009cf1a0 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cf1a5u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9cf1a0u; recomp_jump(c, 0x9cf1a5u); return;
}
__attribute__((noinline)) void fn_009cf1a5(X86 *RECOMP_CTX c) {
    wr32(0xb4ab1cu, (uint32_t)(c->r[0]));  /* 009cf1a5 MOV dword ptr [0xb4ab1c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cf1aa RET */
}
__attribute__((noinline)) void fn_009cf1b0(X86 *RECOMP_CTX c) {
    {   /* 009cf1b0 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cf1b5u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9cf1b0u; recomp_jump(c, 0x9cf1b5u); return;
}
__attribute__((noinline)) void fn_009cf1b5(X86 *RECOMP_CTX c) {
    wr32(0xb4ab04u, (uint32_t)(c->r[0]));  /* 009cf1b5 MOV dword ptr [0xb4ab04],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cf1ba RET */
}
__attribute__((noinline)) void fn_009cf1c0(X86 *RECOMP_CTX c) {
    {   /* 009cf1c0 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cf1c5u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9cf1c0u; recomp_jump(c, 0x9cf1c5u); return;
}
__attribute__((noinline)) void fn_009cf1c5(X86 *RECOMP_CTX c) {
    wr32(0xb4aad0u, (uint32_t)(c->r[0]));  /* 009cf1c5 MOV dword ptr [0xb4aad0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cf1ca RET */
}
__attribute__((noinline)) void fn_009cf1d0(X86 *RECOMP_CTX c) {
    {   /* 009cf1d0 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cf1d5u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9cf1d0u; recomp_jump(c, 0x9cf1d5u); return;
}
__attribute__((noinline)) void fn_009cf1d5(X86 *RECOMP_CTX c) {
    wr32(0xb4ab14u, (uint32_t)(c->r[0]));  /* 009cf1d5 MOV dword ptr [0xb4ab14],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cf1da RET */
}
__attribute__((noinline)) void fn_009cf1e0(X86 *RECOMP_CTX c) {
    {   /* 009cf1e0 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cf1e5u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9cf1e0u; recomp_jump(c, 0x9cf1e5u); return;
}
__attribute__((noinline)) void fn_009cf1e5(X86 *RECOMP_CTX c) {
    wr32(0xb4aac8u, (uint32_t)(c->r[0]));  /* 009cf1e5 MOV dword ptr [0xb4aac8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cf1ea RET */
}
__attribute__((noinline)) void fn_009cf1f0(X86 *RECOMP_CTX c) {
    {   /* 009cf1f0 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cf1f5u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9cf1f0u; recomp_jump(c, 0x9cf1f5u); return;
}
__attribute__((noinline)) void fn_009cf1f5(X86 *RECOMP_CTX c) {
    wr32(0xb4aae4u, (uint32_t)(c->r[0]));  /* 009cf1f5 MOV dword ptr [0xb4aae4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cf1fa RET */
}
__attribute__((noinline)) void fn_009cf200(X86 *RECOMP_CTX c) {
    {   /* 009cf200 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cf205u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9cf200u; recomp_jump(c, 0x9cf205u); return;
}
__attribute__((noinline)) void fn_009cf205(X86 *RECOMP_CTX c) {
    wr32(0xb4aaf4u, (uint32_t)(c->r[0]));  /* 009cf205 MOV dword ptr [0xb4aaf4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cf20a RET */
}
__attribute__((noinline)) void fn_009cf210(X86 *RECOMP_CTX c) {
    {   /* 009cf210 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cf215u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9cf210u; recomp_jump(c, 0x9cf215u); return;
}
__attribute__((noinline)) void fn_009cf215(X86 *RECOMP_CTX c) {
    wr32(0xb4aaf0u, (uint32_t)(c->r[0]));  /* 009cf215 MOV dword ptr [0xb4aaf0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cf21a RET */
}
__attribute__((noinline)) void fn_009cf220(X86 *RECOMP_CTX c) {
    {   /* 009cf220 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cf225u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9cf220u; recomp_jump(c, 0x9cf225u); return;
}
__attribute__((noinline)) void fn_009cf225(X86 *RECOMP_CTX c) {
    wr32(0xb4ab00u, (uint32_t)(c->r[0]));  /* 009cf225 MOV dword ptr [0xb4ab00],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cf22a RET */
}
__attribute__((noinline)) void fn_009cf230(X86 *RECOMP_CTX c) {
    {   /* 009cf230 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cf235u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9cf230u; recomp_jump(c, 0x9cf235u); return;
}
__attribute__((noinline)) void fn_009cf235(X86 *RECOMP_CTX c) {
    wr32(0xb4aaecu, (uint32_t)(c->r[0]));  /* 009cf235 MOV dword ptr [0xb4aaec],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cf23a RET */
}
__attribute__((noinline)) void fn_009cf240(X86 *RECOMP_CTX c) {
    {   /* 009cf240 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cf245u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9cf240u; recomp_jump(c, 0x9cf245u); return;
}
__attribute__((noinline)) void fn_009cf245(X86 *RECOMP_CTX c) {
    wr32(0xb4aad8u, (uint32_t)(c->r[0]));  /* 009cf245 MOV dword ptr [0xb4aad8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cf24a RET */
}
__attribute__((noinline)) void fn_009cf250(X86 *RECOMP_CTX c) {
    {   /* 009cf250 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cf255u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9cf250u; recomp_jump(c, 0x9cf255u); return;
}
__attribute__((noinline)) void fn_009cf255(X86 *RECOMP_CTX c) {
    wr32(0xb4ab08u, (uint32_t)(c->r[0]));  /* 009cf255 MOV dword ptr [0xb4ab08],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cf25a RET */
}
__attribute__((noinline)) void fn_009cf260(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb4ab10u;  /* 009cf260 MOV ECX,0xb4ab10 */
    c->eip = 0x9cf265u; recomp_jump(c, 0x6f0c20u); return;  /* 009cf265 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009cf270(X86 *RECOMP_CTX c) {
    {   /* 009cf270 PUSH 0xb4d2f4 */
        uint32_t v_ = 0xb4d2f4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009cf275 PUSH 0xa3961c */
        uint32_t v_ = 0xa3961cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4aaf8u;  /* 009cf27a MOV ECX,0xb4aaf8 */
    {   /* 009cf27f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cf284u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9cf27fu; recomp_jump(c, 0x9cf284u); return;
}
__attribute__((noinline)) void fn_009cf284(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cf284 RET */
}
__attribute__((noinline)) void fn_009cf290(X86 *RECOMP_CTX c) {
    {   /* 009cf290 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cf295u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9cf290u; recomp_jump(c, 0x9cf295u); return;
}
__attribute__((noinline)) void fn_009cf295(X86 *RECOMP_CTX c) {
    wr32(0xb4ab48u, (uint32_t)(c->r[0]));  /* 009cf295 MOV dword ptr [0xb4ab48],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cf29a RET */
}
__attribute__((noinline)) void fn_009cf2a0(X86 *RECOMP_CTX c) {
    {   /* 009cf2a0 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cf2a5u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9cf2a0u; recomp_jump(c, 0x9cf2a5u); return;
}
__attribute__((noinline)) void fn_009cf2a5(X86 *RECOMP_CTX c) {
    wr32(0xb4ab24u, (uint32_t)(c->r[0]));  /* 009cf2a5 MOV dword ptr [0xb4ab24],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cf2aa RET */
}
__attribute__((noinline)) void fn_009cf2b0(X86 *RECOMP_CTX c) {
    {   /* 009cf2b0 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cf2b5u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9cf2b0u; recomp_jump(c, 0x9cf2b5u); return;
}
__attribute__((noinline)) void fn_009cf2b5(X86 *RECOMP_CTX c) {
    wr32(0xb4ab3cu, (uint32_t)(c->r[0]));  /* 009cf2b5 MOV dword ptr [0xb4ab3c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cf2ba RET */
}
__attribute__((noinline)) void fn_009cf2c0(X86 *RECOMP_CTX c) {
    {   /* 009cf2c0 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cf2c5u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9cf2c0u; recomp_jump(c, 0x9cf2c5u); return;
}
__attribute__((noinline)) void fn_009cf2c5(X86 *RECOMP_CTX c) {
    wr32(0xb4ab6cu, (uint32_t)(c->r[0]));  /* 009cf2c5 MOV dword ptr [0xb4ab6c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cf2ca RET */
}
__attribute__((noinline)) void fn_009cf2d0(X86 *RECOMP_CTX c) {
    {   /* 009cf2d0 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cf2d5u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9cf2d0u; recomp_jump(c, 0x9cf2d5u); return;
}
__attribute__((noinline)) void fn_009cf2d5(X86 *RECOMP_CTX c) {
    wr32(0xb4ab50u, (uint32_t)(c->r[0]));  /* 009cf2d5 MOV dword ptr [0xb4ab50],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cf2da RET */
}
__attribute__((noinline)) void fn_009cf2e0(X86 *RECOMP_CTX c) {
    {   /* 009cf2e0 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cf2e5u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9cf2e0u; recomp_jump(c, 0x9cf2e5u); return;
}
__attribute__((noinline)) void fn_009cf2e5(X86 *RECOMP_CTX c) {
    wr32(0xb4ab20u, (uint32_t)(c->r[0]));  /* 009cf2e5 MOV dword ptr [0xb4ab20],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cf2ea RET */
}
__attribute__((noinline)) void fn_009cf2f0(X86 *RECOMP_CTX c) {
    {   /* 009cf2f0 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cf2f5u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9cf2f0u; recomp_jump(c, 0x9cf2f5u); return;
}
__attribute__((noinline)) void fn_009cf2f5(X86 *RECOMP_CTX c) {
    wr32(0xb4ab78u, (uint32_t)(c->r[0]));  /* 009cf2f5 MOV dword ptr [0xb4ab78],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cf2fa RET */
}
__attribute__((noinline)) void fn_009cf300(X86 *RECOMP_CTX c) {
    {   /* 009cf300 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cf305u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9cf300u; recomp_jump(c, 0x9cf305u); return;
}
__attribute__((noinline)) void fn_009cf305(X86 *RECOMP_CTX c) {
    wr32(0xb4ab2cu, (uint32_t)(c->r[0]));  /* 009cf305 MOV dword ptr [0xb4ab2c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cf30a RET */
}
__attribute__((noinline)) void fn_009cf310(X86 *RECOMP_CTX c) {
    {   /* 009cf310 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cf315u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9cf310u; recomp_jump(c, 0x9cf315u); return;
}
__attribute__((noinline)) void fn_009cf315(X86 *RECOMP_CTX c) {
    wr32(0xb4ab34u, (uint32_t)(c->r[0]));  /* 009cf315 MOV dword ptr [0xb4ab34],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cf31a RET */
}
__attribute__((noinline)) void fn_009cf320(X86 *RECOMP_CTX c) {
    {   /* 009cf320 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cf325u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9cf320u; recomp_jump(c, 0x9cf325u); return;
}
__attribute__((noinline)) void fn_009cf325(X86 *RECOMP_CTX c) {
    wr32(0xb4ab7cu, (uint32_t)(c->r[0]));  /* 009cf325 MOV dword ptr [0xb4ab7c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cf32a RET */
}
__attribute__((noinline)) void fn_009cf330(X86 *RECOMP_CTX c) {
    {   /* 009cf330 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cf335u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9cf330u; recomp_jump(c, 0x9cf335u); return;
}
__attribute__((noinline)) void fn_009cf335(X86 *RECOMP_CTX c) {
    wr32(0xb4ab64u, (uint32_t)(c->r[0]));  /* 009cf335 MOV dword ptr [0xb4ab64],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cf33a RET */
}
__attribute__((noinline)) void fn_009cf340(X86 *RECOMP_CTX c) {
    {   /* 009cf340 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cf345u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9cf340u; recomp_jump(c, 0x9cf345u); return;
}
__attribute__((noinline)) void fn_009cf345(X86 *RECOMP_CTX c) {
    wr32(0xb4ab30u, (uint32_t)(c->r[0]));  /* 009cf345 MOV dword ptr [0xb4ab30],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cf34a RET */
}
__attribute__((noinline)) void fn_009cf350(X86 *RECOMP_CTX c) {
    {   /* 009cf350 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cf355u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9cf350u; recomp_jump(c, 0x9cf355u); return;
}
__attribute__((noinline)) void fn_009cf355(X86 *RECOMP_CTX c) {
    wr32(0xb4ab74u, (uint32_t)(c->r[0]));  /* 009cf355 MOV dword ptr [0xb4ab74],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cf35a RET */
}
__attribute__((noinline)) void fn_009cf360(X86 *RECOMP_CTX c) {
    {   /* 009cf360 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cf365u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9cf360u; recomp_jump(c, 0x9cf365u); return;
}
__attribute__((noinline)) void fn_009cf365(X86 *RECOMP_CTX c) {
    wr32(0xb4ab28u, (uint32_t)(c->r[0]));  /* 009cf365 MOV dword ptr [0xb4ab28],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cf36a RET */
}
__attribute__((noinline)) void fn_009cf370(X86 *RECOMP_CTX c) {
    {   /* 009cf370 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cf375u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9cf370u; recomp_jump(c, 0x9cf375u); return;
}
__attribute__((noinline)) void fn_009cf375(X86 *RECOMP_CTX c) {
    wr32(0xb4ab4cu, (uint32_t)(c->r[0]));  /* 009cf375 MOV dword ptr [0xb4ab4c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cf37a RET */
}
__attribute__((noinline)) void fn_009cf380(X86 *RECOMP_CTX c) {
    {   /* 009cf380 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cf385u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9cf380u; recomp_jump(c, 0x9cf385u); return;
}
__attribute__((noinline)) void fn_009cf385(X86 *RECOMP_CTX c) {
    wr32(0xb4ab5cu, (uint32_t)(c->r[0]));  /* 009cf385 MOV dword ptr [0xb4ab5c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cf38a RET */
}
__attribute__((noinline)) void fn_009cf390(X86 *RECOMP_CTX c) {
    {   /* 009cf390 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cf395u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9cf390u; recomp_jump(c, 0x9cf395u); return;
}
__attribute__((noinline)) void fn_009cf395(X86 *RECOMP_CTX c) {
    wr32(0xb4ab58u, (uint32_t)(c->r[0]));  /* 009cf395 MOV dword ptr [0xb4ab58],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cf39a RET */
}
__attribute__((noinline)) void fn_009cf3a0(X86 *RECOMP_CTX c) {
    {   /* 009cf3a0 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cf3a5u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9cf3a0u; recomp_jump(c, 0x9cf3a5u); return;
}
__attribute__((noinline)) void fn_009cf3a5(X86 *RECOMP_CTX c) {
    wr32(0xb4ab60u, (uint32_t)(c->r[0]));  /* 009cf3a5 MOV dword ptr [0xb4ab60],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cf3aa RET */
}
__attribute__((noinline)) void fn_009cf3b0(X86 *RECOMP_CTX c) {
    {   /* 009cf3b0 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cf3b5u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9cf3b0u; recomp_jump(c, 0x9cf3b5u); return;
}
__attribute__((noinline)) void fn_009cf3b5(X86 *RECOMP_CTX c) {
    wr32(0xb4ab54u, (uint32_t)(c->r[0]));  /* 009cf3b5 MOV dword ptr [0xb4ab54],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cf3ba RET */
}
__attribute__((noinline)) void fn_009cf3c0(X86 *RECOMP_CTX c) {
    {   /* 009cf3c0 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cf3c5u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9cf3c0u; recomp_jump(c, 0x9cf3c5u); return;
}
__attribute__((noinline)) void fn_009cf3c5(X86 *RECOMP_CTX c) {
    wr32(0xb4ab38u, (uint32_t)(c->r[0]));  /* 009cf3c5 MOV dword ptr [0xb4ab38],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cf3ca RET */
}
__attribute__((noinline)) void fn_009cf3d0(X86 *RECOMP_CTX c) {
    {   /* 009cf3d0 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cf3d5u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9cf3d0u; recomp_jump(c, 0x9cf3d5u); return;
}
__attribute__((noinline)) void fn_009cf3d5(X86 *RECOMP_CTX c) {
    wr32(0xb4ab68u, (uint32_t)(c->r[0]));  /* 009cf3d5 MOV dword ptr [0xb4ab68],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cf3da RET */
}
__attribute__((noinline)) void fn_009cf3e0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb4ab70u;  /* 009cf3e0 MOV ECX,0xb4ab70 */
    c->eip = 0x9cf3e5u; recomp_jump(c, 0x6f0c20u); return;  /* 009cf3e5 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009cf3f0(X86 *RECOMP_CTX c) {
    {   /* 009cf3f0 PUSH 0xb4d140 */
        uint32_t v_ = 0xb4d140u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009cf3f5 PUSH 0xa39630 */
        uint32_t v_ = 0xa39630u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4ab40u;  /* 009cf3fa MOV ECX,0xb4ab40 */
    {   /* 009cf3ff CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cf404u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9cf3ffu; recomp_jump(c, 0x9cf404u); return;
}
__attribute__((noinline)) void fn_009cf404(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cf404 RET */
}
__attribute__((noinline)) void fn_009cf410(X86 *RECOMP_CTX c) {
    {   /* 009cf410 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cf415u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9cf410u; recomp_jump(c, 0x9cf415u); return;
}
__attribute__((noinline)) void fn_009cf415(X86 *RECOMP_CTX c) {
    wr32(0xb4aba8u, (uint32_t)(c->r[0]));  /* 009cf415 MOV dword ptr [0xb4aba8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cf41a RET */
}
__attribute__((noinline)) void fn_009cf420(X86 *RECOMP_CTX c) {
    {   /* 009cf420 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cf425u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9cf420u; recomp_jump(c, 0x9cf425u); return;
}
__attribute__((noinline)) void fn_009cf425(X86 *RECOMP_CTX c) {
    wr32(0xb4ab84u, (uint32_t)(c->r[0]));  /* 009cf425 MOV dword ptr [0xb4ab84],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cf42a RET */
}
__attribute__((noinline)) void fn_009cf430(X86 *RECOMP_CTX c) {
    {   /* 009cf430 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cf435u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9cf430u; recomp_jump(c, 0x9cf435u); return;
}
__attribute__((noinline)) void fn_009cf435(X86 *RECOMP_CTX c) {
    wr32(0xb4aba4u, (uint32_t)(c->r[0]));  /* 009cf435 MOV dword ptr [0xb4aba4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cf43a RET */
}
__attribute__((noinline)) void fn_009cf440(X86 *RECOMP_CTX c) {
    {   /* 009cf440 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cf445u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9cf440u; recomp_jump(c, 0x9cf445u); return;
}
__attribute__((noinline)) void fn_009cf445(X86 *RECOMP_CTX c) {
    wr32(0xb4abccu, (uint32_t)(c->r[0]));  /* 009cf445 MOV dword ptr [0xb4abcc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cf44a RET */
}
__attribute__((noinline)) void fn_009cf450(X86 *RECOMP_CTX c) {
    {   /* 009cf450 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cf455u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9cf450u; recomp_jump(c, 0x9cf455u); return;
}
__attribute__((noinline)) void fn_009cf455(X86 *RECOMP_CTX c) {
    wr32(0xb4abb0u, (uint32_t)(c->r[0]));  /* 009cf455 MOV dword ptr [0xb4abb0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cf45a RET */
}
__attribute__((noinline)) void fn_009cf460(X86 *RECOMP_CTX c) {
    {   /* 009cf460 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cf465u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9cf460u; recomp_jump(c, 0x9cf465u); return;
}
__attribute__((noinline)) void fn_009cf465(X86 *RECOMP_CTX c) {
    wr32(0xb4ab80u, (uint32_t)(c->r[0]));  /* 009cf465 MOV dword ptr [0xb4ab80],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cf46a RET */
}
__attribute__((noinline)) void fn_009cf470(X86 *RECOMP_CTX c) {
    {   /* 009cf470 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cf475u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9cf470u; recomp_jump(c, 0x9cf475u); return;
}
__attribute__((noinline)) void fn_009cf475(X86 *RECOMP_CTX c) {
    wr32(0xb4abd8u, (uint32_t)(c->r[0]));  /* 009cf475 MOV dword ptr [0xb4abd8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cf47a RET */
}
__attribute__((noinline)) void fn_009cf480(X86 *RECOMP_CTX c) {
    {   /* 009cf480 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cf485u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9cf480u; recomp_jump(c, 0x9cf485u); return;
}
__attribute__((noinline)) void fn_009cf485(X86 *RECOMP_CTX c) {
    wr32(0xb4ab94u, (uint32_t)(c->r[0]));  /* 009cf485 MOV dword ptr [0xb4ab94],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cf48a RET */
}
__attribute__((noinline)) void fn_009cf490(X86 *RECOMP_CTX c) {
    {   /* 009cf490 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cf495u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9cf490u; recomp_jump(c, 0x9cf495u); return;
}
__attribute__((noinline)) void fn_009cf495(X86 *RECOMP_CTX c) {
    wr32(0xb4ab9cu, (uint32_t)(c->r[0]));  /* 009cf495 MOV dword ptr [0xb4ab9c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cf49a RET */
}
__attribute__((noinline)) void fn_009cf4a0(X86 *RECOMP_CTX c) {
    {   /* 009cf4a0 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cf4a5u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9cf4a0u; recomp_jump(c, 0x9cf4a5u); return;
}
__attribute__((noinline)) void fn_009cf4a5(X86 *RECOMP_CTX c) {
    wr32(0xb4abdcu, (uint32_t)(c->r[0]));  /* 009cf4a5 MOV dword ptr [0xb4abdc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cf4aa RET */
}
__attribute__((noinline)) void fn_009cf4b0(X86 *RECOMP_CTX c) {
    {   /* 009cf4b0 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cf4b5u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9cf4b0u; recomp_jump(c, 0x9cf4b5u); return;
}
__attribute__((noinline)) void fn_009cf4b5(X86 *RECOMP_CTX c) {
    wr32(0xb4abc4u, (uint32_t)(c->r[0]));  /* 009cf4b5 MOV dword ptr [0xb4abc4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cf4ba RET */
}
__attribute__((noinline)) void fn_009cf4c0(X86 *RECOMP_CTX c) {
    {   /* 009cf4c0 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cf4c5u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9cf4c0u; recomp_jump(c, 0x9cf4c5u); return;
}
__attribute__((noinline)) void fn_009cf4c5(X86 *RECOMP_CTX c) {
    wr32(0xb4ab98u, (uint32_t)(c->r[0]));  /* 009cf4c5 MOV dword ptr [0xb4ab98],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cf4ca RET */
}
__attribute__((noinline)) void fn_009cf4d0(X86 *RECOMP_CTX c) {
    {   /* 009cf4d0 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cf4d5u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9cf4d0u; recomp_jump(c, 0x9cf4d5u); return;
}
__attribute__((noinline)) void fn_009cf4d5(X86 *RECOMP_CTX c) {
    wr32(0xb4abd4u, (uint32_t)(c->r[0]));  /* 009cf4d5 MOV dword ptr [0xb4abd4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cf4da RET */
}
__attribute__((noinline)) void fn_009cf4e0(X86 *RECOMP_CTX c) {
    {   /* 009cf4e0 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cf4e5u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9cf4e0u; recomp_jump(c, 0x9cf4e5u); return;
}
__attribute__((noinline)) void fn_009cf4e5(X86 *RECOMP_CTX c) {
    wr32(0xb4ab90u, (uint32_t)(c->r[0]));  /* 009cf4e5 MOV dword ptr [0xb4ab90],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cf4ea RET */
}
__attribute__((noinline)) void fn_009cf4f0(X86 *RECOMP_CTX c) {
    {   /* 009cf4f0 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cf4f5u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9cf4f0u; recomp_jump(c, 0x9cf4f5u); return;
}
__attribute__((noinline)) void fn_009cf4f5(X86 *RECOMP_CTX c) {
    wr32(0xb4abacu, (uint32_t)(c->r[0]));  /* 009cf4f5 MOV dword ptr [0xb4abac],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cf4fa RET */
}
__attribute__((noinline)) void fn_009cf500(X86 *RECOMP_CTX c) {
    {   /* 009cf500 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cf505u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9cf500u; recomp_jump(c, 0x9cf505u); return;
}
__attribute__((noinline)) void fn_009cf505(X86 *RECOMP_CTX c) {
    wr32(0xb4abbcu, (uint32_t)(c->r[0]));  /* 009cf505 MOV dword ptr [0xb4abbc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cf50a RET */
}
__attribute__((noinline)) void fn_009cf510(X86 *RECOMP_CTX c) {
    {   /* 009cf510 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cf515u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9cf510u; recomp_jump(c, 0x9cf515u); return;
}
__attribute__((noinline)) void fn_009cf515(X86 *RECOMP_CTX c) {
    wr32(0xb4abb8u, (uint32_t)(c->r[0]));  /* 009cf515 MOV dword ptr [0xb4abb8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cf51a RET */
}
__attribute__((noinline)) void fn_009cf520(X86 *RECOMP_CTX c) {
    {   /* 009cf520 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cf525u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9cf520u; recomp_jump(c, 0x9cf525u); return;
}
__attribute__((noinline)) void fn_009cf525(X86 *RECOMP_CTX c) {
    wr32(0xb4abc0u, (uint32_t)(c->r[0]));  /* 009cf525 MOV dword ptr [0xb4abc0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cf52a RET */
}
__attribute__((noinline)) void fn_009cf530(X86 *RECOMP_CTX c) {
    {   /* 009cf530 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cf535u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9cf530u; recomp_jump(c, 0x9cf535u); return;
}
__attribute__((noinline)) void fn_009cf535(X86 *RECOMP_CTX c) {
    wr32(0xb4abb4u, (uint32_t)(c->r[0]));  /* 009cf535 MOV dword ptr [0xb4abb4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cf53a RET */
}
__attribute__((noinline)) void fn_009cf540(X86 *RECOMP_CTX c) {
    {   /* 009cf540 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cf545u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9cf540u; recomp_jump(c, 0x9cf545u); return;
}
__attribute__((noinline)) void fn_009cf545(X86 *RECOMP_CTX c) {
    wr32(0xb4aba0u, (uint32_t)(c->r[0]));  /* 009cf545 MOV dword ptr [0xb4aba0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cf54a RET */
}
__attribute__((noinline)) void fn_009cf550(X86 *RECOMP_CTX c) {
    {   /* 009cf550 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cf555u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9cf550u; recomp_jump(c, 0x9cf555u); return;
}
__attribute__((noinline)) void fn_009cf555(X86 *RECOMP_CTX c) {
    wr32(0xb4abc8u, (uint32_t)(c->r[0]));  /* 009cf555 MOV dword ptr [0xb4abc8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cf55a RET */
}
__attribute__((noinline)) void fn_009cf560(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb4abd0u;  /* 009cf560 MOV ECX,0xb4abd0 */
    c->eip = 0x9cf565u; recomp_jump(c, 0x6f0c20u); return;  /* 009cf565 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009cf570(X86 *RECOMP_CTX c) {
    {   /* 009cf570 PUSH 0xae7d38 */
        uint32_t v_ = 0xae7d38u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009cf575 PUSH 0xa3964c */
        uint32_t v_ = 0xa3964cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4ab88u;  /* 009cf57a MOV ECX,0xb4ab88 */
    {   /* 009cf57f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cf584u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9cf57fu; recomp_jump(c, 0x9cf584u); return;
}
__attribute__((noinline)) void fn_009cf584(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cf584 RET */
}
__attribute__((noinline)) void fn_009cf590(X86 *RECOMP_CTX c) {
    {   /* 009cf590 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cf595u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9cf590u; recomp_jump(c, 0x9cf595u); return;
}
__attribute__((noinline)) void fn_009cf595(X86 *RECOMP_CTX c) {
    wr32(0xb4ac00u, (uint32_t)(c->r[0]));  /* 009cf595 MOV dword ptr [0xb4ac00],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cf59a RET */
}
__attribute__((noinline)) void fn_009cf5a0(X86 *RECOMP_CTX c) {
    {   /* 009cf5a0 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cf5a5u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9cf5a0u; recomp_jump(c, 0x9cf5a5u); return;
}
__attribute__((noinline)) void fn_009cf5a5(X86 *RECOMP_CTX c) {
    wr32(0xb4abe4u, (uint32_t)(c->r[0]));  /* 009cf5a5 MOV dword ptr [0xb4abe4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cf5aa RET */
}
__attribute__((noinline)) void fn_009cf5b0(X86 *RECOMP_CTX c) {
    {   /* 009cf5b0 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cf5b5u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9cf5b0u; recomp_jump(c, 0x9cf5b5u); return;
}
__attribute__((noinline)) void fn_009cf5b5(X86 *RECOMP_CTX c) {
    wr32(0xb4abfcu, (uint32_t)(c->r[0]));  /* 009cf5b5 MOV dword ptr [0xb4abfc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cf5ba RET */
}
__attribute__((noinline)) void fn_009cf5c0(X86 *RECOMP_CTX c) {
    {   /* 009cf5c0 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cf5c5u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9cf5c0u; recomp_jump(c, 0x9cf5c5u); return;
}
__attribute__((noinline)) void fn_009cf5c5(X86 *RECOMP_CTX c) {
    wr32(0xb4ac2cu, (uint32_t)(c->r[0]));  /* 009cf5c5 MOV dword ptr [0xb4ac2c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cf5ca RET */
}
__attribute__((noinline)) void fn_009cf5d0(X86 *RECOMP_CTX c) {
    {   /* 009cf5d0 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cf5d5u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9cf5d0u; recomp_jump(c, 0x9cf5d5u); return;
}
__attribute__((noinline)) void fn_009cf5d5(X86 *RECOMP_CTX c) {
    wr32(0xb4ac10u, (uint32_t)(c->r[0]));  /* 009cf5d5 MOV dword ptr [0xb4ac10],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cf5da RET */
}
__attribute__((noinline)) void fn_009cf5e0(X86 *RECOMP_CTX c) {
    {   /* 009cf5e0 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cf5e5u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9cf5e0u; recomp_jump(c, 0x9cf5e5u); return;
}
__attribute__((noinline)) void fn_009cf5e5(X86 *RECOMP_CTX c) {
    wr32(0xb4abe0u, (uint32_t)(c->r[0]));  /* 009cf5e5 MOV dword ptr [0xb4abe0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cf5ea RET */
}
__attribute__((noinline)) void fn_009cf5f0(X86 *RECOMP_CTX c) {
    {   /* 009cf5f0 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cf5f5u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9cf5f0u; recomp_jump(c, 0x9cf5f5u); return;
}
__attribute__((noinline)) void fn_009cf5f5(X86 *RECOMP_CTX c) {
    wr32(0xb4ac38u, (uint32_t)(c->r[0]));  /* 009cf5f5 MOV dword ptr [0xb4ac38],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cf5fa RET */
}
__attribute__((noinline)) void fn_009cf600(X86 *RECOMP_CTX c) {
    {   /* 009cf600 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cf605u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9cf600u; recomp_jump(c, 0x9cf605u); return;
}
__attribute__((noinline)) void fn_009cf605(X86 *RECOMP_CTX c) {
    wr32(0xb4abecu, (uint32_t)(c->r[0]));  /* 009cf605 MOV dword ptr [0xb4abec],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cf60a RET */
}
__attribute__((noinline)) void fn_009cf610(X86 *RECOMP_CTX c) {
    {   /* 009cf610 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cf615u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9cf610u; recomp_jump(c, 0x9cf615u); return;
}
__attribute__((noinline)) void fn_009cf615(X86 *RECOMP_CTX c) {
    wr32(0xb4abf4u, (uint32_t)(c->r[0]));  /* 009cf615 MOV dword ptr [0xb4abf4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cf61a RET */
}
__attribute__((noinline)) void fn_009cf620(X86 *RECOMP_CTX c) {
    {   /* 009cf620 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cf625u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9cf620u; recomp_jump(c, 0x9cf625u); return;
}
__attribute__((noinline)) void fn_009cf625(X86 *RECOMP_CTX c) {
    wr32(0xb4ac3cu, (uint32_t)(c->r[0]));  /* 009cf625 MOV dword ptr [0xb4ac3c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cf62a RET */
}
__attribute__((noinline)) void fn_009cf630(X86 *RECOMP_CTX c) {
    {   /* 009cf630 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cf635u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9cf630u; recomp_jump(c, 0x9cf635u); return;
}
__attribute__((noinline)) void fn_009cf635(X86 *RECOMP_CTX c) {
    wr32(0xb4ac24u, (uint32_t)(c->r[0]));  /* 009cf635 MOV dword ptr [0xb4ac24],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cf63a RET */
}
__attribute__((noinline)) void fn_009cf640(X86 *RECOMP_CTX c) {
    {   /* 009cf640 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cf645u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9cf640u; recomp_jump(c, 0x9cf645u); return;
}
__attribute__((noinline)) void fn_009cf645(X86 *RECOMP_CTX c) {
    wr32(0xb4abf0u, (uint32_t)(c->r[0]));  /* 009cf645 MOV dword ptr [0xb4abf0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cf64a RET */
}
__attribute__((noinline)) void fn_009cf650(X86 *RECOMP_CTX c) {
    {   /* 009cf650 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cf655u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9cf650u; recomp_jump(c, 0x9cf655u); return;
}
__attribute__((noinline)) void fn_009cf655(X86 *RECOMP_CTX c) {
    wr32(0xb4ac34u, (uint32_t)(c->r[0]));  /* 009cf655 MOV dword ptr [0xb4ac34],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cf65a RET */
}
__attribute__((noinline)) void fn_009cf660(X86 *RECOMP_CTX c) {
    {   /* 009cf660 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cf665u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9cf660u; recomp_jump(c, 0x9cf665u); return;
}
__attribute__((noinline)) void fn_009cf665(X86 *RECOMP_CTX c) {
    wr32(0xb4abe8u, (uint32_t)(c->r[0]));  /* 009cf665 MOV dword ptr [0xb4abe8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cf66a RET */
}
__attribute__((noinline)) void fn_009cf670(X86 *RECOMP_CTX c) {
    {   /* 009cf670 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cf675u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9cf670u; recomp_jump(c, 0x9cf675u); return;
}
__attribute__((noinline)) void fn_009cf675(X86 *RECOMP_CTX c) {
    wr32(0xb4ac0cu, (uint32_t)(c->r[0]));  /* 009cf675 MOV dword ptr [0xb4ac0c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cf67a RET */
}
__attribute__((noinline)) void fn_009cf680(X86 *RECOMP_CTX c) {
    {   /* 009cf680 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cf685u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9cf680u; recomp_jump(c, 0x9cf685u); return;
}
__attribute__((noinline)) void fn_009cf685(X86 *RECOMP_CTX c) {
    wr32(0xb4ac1cu, (uint32_t)(c->r[0]));  /* 009cf685 MOV dword ptr [0xb4ac1c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cf68a RET */
}
__attribute__((noinline)) void fn_009cf690(X86 *RECOMP_CTX c) {
    {   /* 009cf690 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cf695u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9cf690u; recomp_jump(c, 0x9cf695u); return;
}
__attribute__((noinline)) void fn_009cf695(X86 *RECOMP_CTX c) {
    wr32(0xb4ac18u, (uint32_t)(c->r[0]));  /* 009cf695 MOV dword ptr [0xb4ac18],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cf69a RET */
}
__attribute__((noinline)) void fn_009cf6a0(X86 *RECOMP_CTX c) {
    {   /* 009cf6a0 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cf6a5u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9cf6a0u; recomp_jump(c, 0x9cf6a5u); return;
}
__attribute__((noinline)) void fn_009cf6a5(X86 *RECOMP_CTX c) {
    wr32(0xb4ac20u, (uint32_t)(c->r[0]));  /* 009cf6a5 MOV dword ptr [0xb4ac20],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cf6aa RET */
}
__attribute__((noinline)) void fn_009cf6b0(X86 *RECOMP_CTX c) {
    {   /* 009cf6b0 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cf6b5u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9cf6b0u; recomp_jump(c, 0x9cf6b5u); return;
}
__attribute__((noinline)) void fn_009cf6b5(X86 *RECOMP_CTX c) {
    wr32(0xb4ac14u, (uint32_t)(c->r[0]));  /* 009cf6b5 MOV dword ptr [0xb4ac14],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cf6ba RET */
}
__attribute__((noinline)) void fn_009cf6c0(X86 *RECOMP_CTX c) {
    {   /* 009cf6c0 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cf6c5u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9cf6c0u; recomp_jump(c, 0x9cf6c5u); return;
}
__attribute__((noinline)) void fn_009cf6c5(X86 *RECOMP_CTX c) {
    wr32(0xb4abf8u, (uint32_t)(c->r[0]));  /* 009cf6c5 MOV dword ptr [0xb4abf8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cf6ca RET */
}
__attribute__((noinline)) void fn_009cf6d0(X86 *RECOMP_CTX c) {
    {   /* 009cf6d0 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cf6d5u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9cf6d0u; recomp_jump(c, 0x9cf6d5u); return;
}
__attribute__((noinline)) void fn_009cf6d5(X86 *RECOMP_CTX c) {
    wr32(0xb4ac28u, (uint32_t)(c->r[0]));  /* 009cf6d5 MOV dword ptr [0xb4ac28],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cf6da RET */
}
__attribute__((noinline)) void fn_009cf6e0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb4ac30u;  /* 009cf6e0 MOV ECX,0xb4ac30 */
    c->eip = 0x9cf6e5u; recomp_jump(c, 0x6f0c20u); return;  /* 009cf6e5 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009cf6f0(X86 *RECOMP_CTX c) {
    {   /* 009cf6f0 PUSH 0xb4d140 */
        uint32_t v_ = 0xb4d140u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009cf6f5 PUSH 0xa39658 */
        uint32_t v_ = 0xa39658u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4ac04u;  /* 009cf6fa MOV ECX,0xb4ac04 */
    {   /* 009cf6ff CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cf704u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9cf6ffu; recomp_jump(c, 0x9cf704u); return;
}
__attribute__((noinline)) void fn_009cf704(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cf704 RET */
}
__attribute__((noinline)) void fn_009cf710(X86 *RECOMP_CTX c) {
    {   /* 009cf710 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cf715u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9cf710u; recomp_jump(c, 0x9cf715u); return;
}
__attribute__((noinline)) void fn_009cf715(X86 *RECOMP_CTX c) {
    wr32(0xb4ac70u, (uint32_t)(c->r[0]));  /* 009cf715 MOV dword ptr [0xb4ac70],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cf71a RET */
}
__attribute__((noinline)) void fn_009cf720(X86 *RECOMP_CTX c) {
    {   /* 009cf720 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cf725u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9cf720u; recomp_jump(c, 0x9cf725u); return;
}
__attribute__((noinline)) void fn_009cf725(X86 *RECOMP_CTX c) {
    wr32(0xb4ac4cu, (uint32_t)(c->r[0]));  /* 009cf725 MOV dword ptr [0xb4ac4c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cf72a RET */
}
__attribute__((noinline)) void fn_009cf730(X86 *RECOMP_CTX c) {
    {   /* 009cf730 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cf735u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9cf730u; recomp_jump(c, 0x9cf735u); return;
}
__attribute__((noinline)) void fn_009cf735(X86 *RECOMP_CTX c) {
    wr32(0xb4ac6cu, (uint32_t)(c->r[0]));  /* 009cf735 MOV dword ptr [0xb4ac6c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cf73a RET */
}
__attribute__((noinline)) void fn_009cf740(X86 *RECOMP_CTX c) {
    {   /* 009cf740 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cf745u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9cf740u; recomp_jump(c, 0x9cf745u); return;
}
__attribute__((noinline)) void fn_009cf745(X86 *RECOMP_CTX c) {
    wr32(0xb4ac94u, (uint32_t)(c->r[0]));  /* 009cf745 MOV dword ptr [0xb4ac94],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cf74a RET */
}
__attribute__((noinline)) void fn_009cf750(X86 *RECOMP_CTX c) {
    {   /* 009cf750 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cf755u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9cf750u; recomp_jump(c, 0x9cf755u); return;
}
__attribute__((noinline)) void fn_009cf755(X86 *RECOMP_CTX c) {
    wr32(0xb4ac78u, (uint32_t)(c->r[0]));  /* 009cf755 MOV dword ptr [0xb4ac78],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cf75a RET */
}
__attribute__((noinline)) void fn_009cf760(X86 *RECOMP_CTX c) {
    {   /* 009cf760 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cf765u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9cf760u; recomp_jump(c, 0x9cf765u); return;
}
__attribute__((noinline)) void fn_009cf765(X86 *RECOMP_CTX c) {
    wr32(0xb4ac48u, (uint32_t)(c->r[0]));  /* 009cf765 MOV dword ptr [0xb4ac48],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cf76a RET */
}
__attribute__((noinline)) void fn_009cf770(X86 *RECOMP_CTX c) {
    {   /* 009cf770 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cf775u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9cf770u; recomp_jump(c, 0x9cf775u); return;
}
__attribute__((noinline)) void fn_009cf775(X86 *RECOMP_CTX c) {
    wr32(0xb4aca0u, (uint32_t)(c->r[0]));  /* 009cf775 MOV dword ptr [0xb4aca0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cf77a RET */
}
__attribute__((noinline)) void fn_009cf780(X86 *RECOMP_CTX c) {
    {   /* 009cf780 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cf785u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9cf780u; recomp_jump(c, 0x9cf785u); return;
}
__attribute__((noinline)) void fn_009cf785(X86 *RECOMP_CTX c) {
    wr32(0xb4ac54u, (uint32_t)(c->r[0]));  /* 009cf785 MOV dword ptr [0xb4ac54],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cf78a RET */
}
__attribute__((noinline)) void fn_009cf790(X86 *RECOMP_CTX c) {
    {   /* 009cf790 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cf795u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9cf790u; recomp_jump(c, 0x9cf795u); return;
}
__attribute__((noinline)) void fn_009cf795(X86 *RECOMP_CTX c) {
    wr32(0xb4ac64u, (uint32_t)(c->r[0]));  /* 009cf795 MOV dword ptr [0xb4ac64],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cf79a RET */
}
__attribute__((noinline)) void fn_009cf7a0(X86 *RECOMP_CTX c) {
    {   /* 009cf7a0 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cf7a5u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9cf7a0u; recomp_jump(c, 0x9cf7a5u); return;
}
__attribute__((noinline)) void fn_009cf7a5(X86 *RECOMP_CTX c) {
    wr32(0xb4aca4u, (uint32_t)(c->r[0]));  /* 009cf7a5 MOV dword ptr [0xb4aca4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cf7aa RET */
}
__attribute__((noinline)) void fn_009cf7b0(X86 *RECOMP_CTX c) {
    {   /* 009cf7b0 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cf7b5u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9cf7b0u; recomp_jump(c, 0x9cf7b5u); return;
}
__attribute__((noinline)) void fn_009cf7b5(X86 *RECOMP_CTX c) {
    wr32(0xb4ac8cu, (uint32_t)(c->r[0]));  /* 009cf7b5 MOV dword ptr [0xb4ac8c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cf7ba RET */
}
__attribute__((noinline)) void fn_009cf7c0(X86 *RECOMP_CTX c) {
    {   /* 009cf7c0 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cf7c5u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9cf7c0u; recomp_jump(c, 0x9cf7c5u); return;
}
__attribute__((noinline)) void fn_009cf7c5(X86 *RECOMP_CTX c) {
    wr32(0xb4ac58u, (uint32_t)(c->r[0]));  /* 009cf7c5 MOV dword ptr [0xb4ac58],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cf7ca RET */
}
__attribute__((noinline)) void fn_009cf7d0(X86 *RECOMP_CTX c) {
    {   /* 009cf7d0 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cf7d5u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9cf7d0u; recomp_jump(c, 0x9cf7d5u); return;
}
__attribute__((noinline)) void fn_009cf7d5(X86 *RECOMP_CTX c) {
    wr32(0xb4ac9cu, (uint32_t)(c->r[0]));  /* 009cf7d5 MOV dword ptr [0xb4ac9c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cf7da RET */
}
__attribute__((noinline)) void fn_009cf7e0(X86 *RECOMP_CTX c) {
    {   /* 009cf7e0 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cf7e5u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9cf7e0u; recomp_jump(c, 0x9cf7e5u); return;
}
__attribute__((noinline)) void fn_009cf7e5(X86 *RECOMP_CTX c) {
    wr32(0xb4ac50u, (uint32_t)(c->r[0]));  /* 009cf7e5 MOV dword ptr [0xb4ac50],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cf7ea RET */
}
__attribute__((noinline)) void fn_009cf7f0(X86 *RECOMP_CTX c) {
    {   /* 009cf7f0 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cf7f5u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9cf7f0u; recomp_jump(c, 0x9cf7f5u); return;
}
__attribute__((noinline)) void fn_009cf7f5(X86 *RECOMP_CTX c) {
    wr32(0xb4ac74u, (uint32_t)(c->r[0]));  /* 009cf7f5 MOV dword ptr [0xb4ac74],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cf7fa RET */
}
__attribute__((noinline)) void fn_009cf800(X86 *RECOMP_CTX c) {
    {   /* 009cf800 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cf805u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9cf800u; recomp_jump(c, 0x9cf805u); return;
}
__attribute__((noinline)) void fn_009cf805(X86 *RECOMP_CTX c) {
    wr32(0xb4ac84u, (uint32_t)(c->r[0]));  /* 009cf805 MOV dword ptr [0xb4ac84],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cf80a RET */
}
__attribute__((noinline)) void fn_009cf810(X86 *RECOMP_CTX c) {
    {   /* 009cf810 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cf815u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9cf810u; recomp_jump(c, 0x9cf815u); return;
}
__attribute__((noinline)) void fn_009cf815(X86 *RECOMP_CTX c) {
    wr32(0xb4ac80u, (uint32_t)(c->r[0]));  /* 009cf815 MOV dword ptr [0xb4ac80],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cf81a RET */
}
__attribute__((noinline)) void fn_009cf820(X86 *RECOMP_CTX c) {
    {   /* 009cf820 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cf825u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9cf820u; recomp_jump(c, 0x9cf825u); return;
}
__attribute__((noinline)) void fn_009cf825(X86 *RECOMP_CTX c) {
    wr32(0xb4ac88u, (uint32_t)(c->r[0]));  /* 009cf825 MOV dword ptr [0xb4ac88],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cf82a RET */
}
__attribute__((noinline)) void fn_009cf830(X86 *RECOMP_CTX c) {
    {   /* 009cf830 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cf835u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9cf830u; recomp_jump(c, 0x9cf835u); return;
}
__attribute__((noinline)) void fn_009cf835(X86 *RECOMP_CTX c) {
    wr32(0xb4ac7cu, (uint32_t)(c->r[0]));  /* 009cf835 MOV dword ptr [0xb4ac7c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cf83a RET */
}
__attribute__((noinline)) void fn_009cf840(X86 *RECOMP_CTX c) {
    {   /* 009cf840 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cf845u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9cf840u; recomp_jump(c, 0x9cf845u); return;
}
__attribute__((noinline)) void fn_009cf845(X86 *RECOMP_CTX c) {
    wr32(0xb4ac68u, (uint32_t)(c->r[0]));  /* 009cf845 MOV dword ptr [0xb4ac68],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cf84a RET */
}
__attribute__((noinline)) void fn_009cf850(X86 *RECOMP_CTX c) {
    {   /* 009cf850 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cf855u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9cf850u; recomp_jump(c, 0x9cf855u); return;
}
__attribute__((noinline)) void fn_009cf855(X86 *RECOMP_CTX c) {
    wr32(0xb4ac90u, (uint32_t)(c->r[0]));  /* 009cf855 MOV dword ptr [0xb4ac90],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cf85a RET */
}
__attribute__((noinline)) void fn_009cf860(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb4ac98u;  /* 009cf860 MOV ECX,0xb4ac98 */
    c->eip = 0x9cf865u; recomp_jump(c, 0x6f0c20u); return;  /* 009cf865 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009cf870(X86 *RECOMP_CTX c) {
    {   /* 009cf870 PUSH 0xb4d140 */
        uint32_t v_ = 0xb4d140u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009cf875 PUSH 0xa39670 */
        uint32_t v_ = 0xa39670u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4ac5cu;  /* 009cf87a MOV ECX,0xb4ac5c */
    {   /* 009cf87f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cf884u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9cf87fu; recomp_jump(c, 0x9cf884u); return;
}
__attribute__((noinline)) void fn_009cf884(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cf884 RET */
}
__attribute__((noinline)) void fn_009cf890(X86 *RECOMP_CTX c) {
    {   /* 009cf890 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cf895u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9cf890u; recomp_jump(c, 0x9cf895u); return;
}
__attribute__((noinline)) void fn_009cf895(X86 *RECOMP_CTX c) {
    wr32(0xb4acd8u, (uint32_t)(c->r[0]));  /* 009cf895 MOV dword ptr [0xb4acd8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cf89a RET */
}
__attribute__((noinline)) void fn_009cf8a0(X86 *RECOMP_CTX c) {
    {   /* 009cf8a0 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cf8a5u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9cf8a0u; recomp_jump(c, 0x9cf8a5u); return;
}
__attribute__((noinline)) void fn_009cf8a5(X86 *RECOMP_CTX c) {
    wr32(0xb4acb4u, (uint32_t)(c->r[0]));  /* 009cf8a5 MOV dword ptr [0xb4acb4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cf8aa RET */
}
__attribute__((noinline)) void fn_009cf8b0(X86 *RECOMP_CTX c) {
    {   /* 009cf8b0 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cf8b5u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9cf8b0u; recomp_jump(c, 0x9cf8b5u); return;
}
__attribute__((noinline)) void fn_009cf8b5(X86 *RECOMP_CTX c) {
    wr32(0xb4acd4u, (uint32_t)(c->r[0]));  /* 009cf8b5 MOV dword ptr [0xb4acd4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cf8ba RET */
}
__attribute__((noinline)) void fn_009cf8c0(X86 *RECOMP_CTX c) {
    {   /* 009cf8c0 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cf8c5u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9cf8c0u; recomp_jump(c, 0x9cf8c5u); return;
}
__attribute__((noinline)) void fn_009cf8c5(X86 *RECOMP_CTX c) {
    wr32(0xb4acfcu, (uint32_t)(c->r[0]));  /* 009cf8c5 MOV dword ptr [0xb4acfc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cf8ca RET */
}
__attribute__((noinline)) void fn_009cf8d0(X86 *RECOMP_CTX c) {
    {   /* 009cf8d0 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cf8d5u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9cf8d0u; recomp_jump(c, 0x9cf8d5u); return;
}
__attribute__((noinline)) void fn_009cf8d5(X86 *RECOMP_CTX c) {
    wr32(0xb4ace0u, (uint32_t)(c->r[0]));  /* 009cf8d5 MOV dword ptr [0xb4ace0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cf8da RET */
}
__attribute__((noinline)) void fn_009cf8e0(X86 *RECOMP_CTX c) {
    {   /* 009cf8e0 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cf8e5u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9cf8e0u; recomp_jump(c, 0x9cf8e5u); return;
}
__attribute__((noinline)) void fn_009cf8e5(X86 *RECOMP_CTX c) {
    wr32(0xb4acb0u, (uint32_t)(c->r[0]));  /* 009cf8e5 MOV dword ptr [0xb4acb0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cf8ea RET */
}
__attribute__((noinline)) void fn_009cf8f0(X86 *RECOMP_CTX c) {
    {   /* 009cf8f0 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cf8f5u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9cf8f0u; recomp_jump(c, 0x9cf8f5u); return;
}
__attribute__((noinline)) void fn_009cf8f5(X86 *RECOMP_CTX c) {
    wr32(0xb4ad08u, (uint32_t)(c->r[0]));  /* 009cf8f5 MOV dword ptr [0xb4ad08],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cf8fa RET */
}
__attribute__((noinline)) void fn_009cf900(X86 *RECOMP_CTX c) {
    {   /* 009cf900 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cf905u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9cf900u; recomp_jump(c, 0x9cf905u); return;
}
__attribute__((noinline)) void fn_009cf905(X86 *RECOMP_CTX c) {
    wr32(0xb4acc4u, (uint32_t)(c->r[0]));  /* 009cf905 MOV dword ptr [0xb4acc4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cf90a RET */
}
__attribute__((noinline)) void fn_009cf910(X86 *RECOMP_CTX c) {
    {   /* 009cf910 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cf915u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9cf910u; recomp_jump(c, 0x9cf915u); return;
}
__attribute__((noinline)) void fn_009cf915(X86 *RECOMP_CTX c) {
    wr32(0xb4acccu, (uint32_t)(c->r[0]));  /* 009cf915 MOV dword ptr [0xb4accc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cf91a RET */
}
__attribute__((noinline)) void fn_009cf920(X86 *RECOMP_CTX c) {
    {   /* 009cf920 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cf925u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9cf920u; recomp_jump(c, 0x9cf925u); return;
}
__attribute__((noinline)) void fn_009cf925(X86 *RECOMP_CTX c) {
    wr32(0xb4ad0cu, (uint32_t)(c->r[0]));  /* 009cf925 MOV dword ptr [0xb4ad0c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cf92a RET */
}
__attribute__((noinline)) void fn_009cf930(X86 *RECOMP_CTX c) {
    {   /* 009cf930 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cf935u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9cf930u; recomp_jump(c, 0x9cf935u); return;
}
__attribute__((noinline)) void fn_009cf935(X86 *RECOMP_CTX c) {
    wr32(0xb4acf4u, (uint32_t)(c->r[0]));  /* 009cf935 MOV dword ptr [0xb4acf4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cf93a RET */
}
__attribute__((noinline)) void fn_009cf940(X86 *RECOMP_CTX c) {
    {   /* 009cf940 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cf945u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9cf940u; recomp_jump(c, 0x9cf945u); return;
}
__attribute__((noinline)) void fn_009cf945(X86 *RECOMP_CTX c) {
    wr32(0xb4acc8u, (uint32_t)(c->r[0]));  /* 009cf945 MOV dword ptr [0xb4acc8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cf94a RET */
}
__attribute__((noinline)) void fn_009cf950(X86 *RECOMP_CTX c) {
    {   /* 009cf950 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cf955u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9cf950u; recomp_jump(c, 0x9cf955u); return;
}
__attribute__((noinline)) void fn_009cf955(X86 *RECOMP_CTX c) {
    wr32(0xb4ad04u, (uint32_t)(c->r[0]));  /* 009cf955 MOV dword ptr [0xb4ad04],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cf95a RET */
}
__attribute__((noinline)) void fn_009cf960(X86 *RECOMP_CTX c) {
    {   /* 009cf960 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cf965u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9cf960u; recomp_jump(c, 0x9cf965u); return;
}
__attribute__((noinline)) void fn_009cf965(X86 *RECOMP_CTX c) {
    wr32(0xb4acb8u, (uint32_t)(c->r[0]));  /* 009cf965 MOV dword ptr [0xb4acb8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cf96a RET */
}
__attribute__((noinline)) void fn_009cf970(X86 *RECOMP_CTX c) {
    {   /* 009cf970 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cf975u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9cf970u; recomp_jump(c, 0x9cf975u); return;
}
__attribute__((noinline)) void fn_009cf975(X86 *RECOMP_CTX c) {
    wr32(0xb4acdcu, (uint32_t)(c->r[0]));  /* 009cf975 MOV dword ptr [0xb4acdc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cf97a RET */
}
__attribute__((noinline)) void fn_009cf980(X86 *RECOMP_CTX c) {
    {   /* 009cf980 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cf985u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9cf980u; recomp_jump(c, 0x9cf985u); return;
}
__attribute__((noinline)) void fn_009cf985(X86 *RECOMP_CTX c) {
    wr32(0xb4acecu, (uint32_t)(c->r[0]));  /* 009cf985 MOV dword ptr [0xb4acec],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cf98a RET */
}
__attribute__((noinline)) void fn_009cf990(X86 *RECOMP_CTX c) {
    {   /* 009cf990 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cf995u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9cf990u; recomp_jump(c, 0x9cf995u); return;
}
__attribute__((noinline)) void fn_009cf995(X86 *RECOMP_CTX c) {
    wr32(0xb4ace8u, (uint32_t)(c->r[0]));  /* 009cf995 MOV dword ptr [0xb4ace8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cf99a RET */
}
__attribute__((noinline)) void fn_009cf9a0(X86 *RECOMP_CTX c) {
    {   /* 009cf9a0 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cf9a5u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9cf9a0u; recomp_jump(c, 0x9cf9a5u); return;
}
__attribute__((noinline)) void fn_009cf9a5(X86 *RECOMP_CTX c) {
    wr32(0xb4acf0u, (uint32_t)(c->r[0]));  /* 009cf9a5 MOV dword ptr [0xb4acf0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cf9aa RET */
}
__attribute__((noinline)) void fn_009cf9b0(X86 *RECOMP_CTX c) {
    {   /* 009cf9b0 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cf9b5u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9cf9b0u; recomp_jump(c, 0x9cf9b5u); return;
}
__attribute__((noinline)) void fn_009cf9b5(X86 *RECOMP_CTX c) {
    wr32(0xb4ace4u, (uint32_t)(c->r[0]));  /* 009cf9b5 MOV dword ptr [0xb4ace4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cf9ba RET */
}
__attribute__((noinline)) void fn_009cf9c0(X86 *RECOMP_CTX c) {
    {   /* 009cf9c0 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cf9c5u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9cf9c0u; recomp_jump(c, 0x9cf9c5u); return;
}
__attribute__((noinline)) void fn_009cf9c5(X86 *RECOMP_CTX c) {
    wr32(0xb4acd0u, (uint32_t)(c->r[0]));  /* 009cf9c5 MOV dword ptr [0xb4acd0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cf9ca RET */
}
__attribute__((noinline)) void fn_009cf9d0(X86 *RECOMP_CTX c) {
    {   /* 009cf9d0 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cf9d5u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9cf9d0u; recomp_jump(c, 0x9cf9d5u); return;
}
__attribute__((noinline)) void fn_009cf9d5(X86 *RECOMP_CTX c) {
    wr32(0xb4acf8u, (uint32_t)(c->r[0]));  /* 009cf9d5 MOV dword ptr [0xb4acf8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cf9da RET */
}
__attribute__((noinline)) void fn_009cf9e0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb4ad00u;  /* 009cf9e0 MOV ECX,0xb4ad00 */
    c->eip = 0x9cf9e5u; recomp_jump(c, 0x6f0c20u); return;  /* 009cf9e5 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009cf9f0(X86 *RECOMP_CTX c) {
    {   /* 009cf9f0 PUSH 0xb48a0c */
        uint32_t v_ = 0xb48a0cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009cf9f5 PUSH 0xa39684 */
        uint32_t v_ = 0xa39684u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4acbcu;  /* 009cf9fa MOV ECX,0xb4acbc */
    {   /* 009cf9ff CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cfa04u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9cf9ffu; recomp_jump(c, 0x9cfa04u); return;
}
__attribute__((noinline)) void fn_009cfa04(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cfa04 RET */
}
__attribute__((noinline)) void fn_009cfa10(X86 *RECOMP_CTX c) {
    {   /* 009cfa10 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cfa15u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9cfa10u; recomp_jump(c, 0x9cfa15u); return;
}
__attribute__((noinline)) void fn_009cfa15(X86 *RECOMP_CTX c) {
    wr32(0xb4ad38u, (uint32_t)(c->r[0]));  /* 009cfa15 MOV dword ptr [0xb4ad38],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cfa1a RET */
}
__attribute__((noinline)) void fn_009cfa20(X86 *RECOMP_CTX c) {
    {   /* 009cfa20 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cfa25u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9cfa20u; recomp_jump(c, 0x9cfa25u); return;
}
__attribute__((noinline)) void fn_009cfa25(X86 *RECOMP_CTX c) {
    wr32(0xb4ad1cu, (uint32_t)(c->r[0]));  /* 009cfa25 MOV dword ptr [0xb4ad1c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cfa2a RET */
}
__attribute__((noinline)) void fn_009cfa30(X86 *RECOMP_CTX c) {
    {   /* 009cfa30 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cfa35u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9cfa30u; recomp_jump(c, 0x9cfa35u); return;
}
__attribute__((noinline)) void fn_009cfa35(X86 *RECOMP_CTX c) {
    wr32(0xb4ad34u, (uint32_t)(c->r[0]));  /* 009cfa35 MOV dword ptr [0xb4ad34],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cfa3a RET */
}
__attribute__((noinline)) void fn_009cfa40(X86 *RECOMP_CTX c) {
    {   /* 009cfa40 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cfa45u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9cfa40u; recomp_jump(c, 0x9cfa45u); return;
}
__attribute__((noinline)) void fn_009cfa45(X86 *RECOMP_CTX c) {
    wr32(0xb4ad5cu, (uint32_t)(c->r[0]));  /* 009cfa45 MOV dword ptr [0xb4ad5c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cfa4a RET */
}
__attribute__((noinline)) void fn_009cfa50(X86 *RECOMP_CTX c) {
    {   /* 009cfa50 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cfa55u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9cfa50u; recomp_jump(c, 0x9cfa55u); return;
}
__attribute__((noinline)) void fn_009cfa55(X86 *RECOMP_CTX c) {
    wr32(0xb4ad40u, (uint32_t)(c->r[0]));  /* 009cfa55 MOV dword ptr [0xb4ad40],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cfa5a RET */
}
__attribute__((noinline)) void fn_009cfa60(X86 *RECOMP_CTX c) {
    {   /* 009cfa60 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cfa65u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9cfa60u; recomp_jump(c, 0x9cfa65u); return;
}
__attribute__((noinline)) void fn_009cfa65(X86 *RECOMP_CTX c) {
    wr32(0xb4ad18u, (uint32_t)(c->r[0]));  /* 009cfa65 MOV dword ptr [0xb4ad18],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cfa6a RET */
}
__attribute__((noinline)) void fn_009cfa70(X86 *RECOMP_CTX c) {
    {   /* 009cfa70 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cfa75u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9cfa70u; recomp_jump(c, 0x9cfa75u); return;
}
__attribute__((noinline)) void fn_009cfa75(X86 *RECOMP_CTX c) {
    wr32(0xb4ad68u, (uint32_t)(c->r[0]));  /* 009cfa75 MOV dword ptr [0xb4ad68],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cfa7a RET */
}
__attribute__((noinline)) void fn_009cfa80(X86 *RECOMP_CTX c) {
    {   /* 009cfa80 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cfa85u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9cfa80u; recomp_jump(c, 0x9cfa85u); return;
}
__attribute__((noinline)) void fn_009cfa85(X86 *RECOMP_CTX c) {
    wr32(0xb4ad24u, (uint32_t)(c->r[0]));  /* 009cfa85 MOV dword ptr [0xb4ad24],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cfa8a RET */
}
__attribute__((noinline)) void fn_009cfa90(X86 *RECOMP_CTX c) {
    {   /* 009cfa90 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cfa95u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9cfa90u; recomp_jump(c, 0x9cfa95u); return;
}
__attribute__((noinline)) void fn_009cfa95(X86 *RECOMP_CTX c) {
    wr32(0xb4ad2cu, (uint32_t)(c->r[0]));  /* 009cfa95 MOV dword ptr [0xb4ad2c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cfa9a RET */
}
__attribute__((noinline)) void fn_009cfaa0(X86 *RECOMP_CTX c) {
    {   /* 009cfaa0 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cfaa5u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9cfaa0u; recomp_jump(c, 0x9cfaa5u); return;
}
__attribute__((noinline)) void fn_009cfaa5(X86 *RECOMP_CTX c) {
    wr32(0xb4ad6cu, (uint32_t)(c->r[0]));  /* 009cfaa5 MOV dword ptr [0xb4ad6c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cfaaa RET */
}
__attribute__((noinline)) void fn_009cfab0(X86 *RECOMP_CTX c) {
    {   /* 009cfab0 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cfab5u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9cfab0u; recomp_jump(c, 0x9cfab5u); return;
}
__attribute__((noinline)) void fn_009cfab5(X86 *RECOMP_CTX c) {
    wr32(0xb4ad54u, (uint32_t)(c->r[0]));  /* 009cfab5 MOV dword ptr [0xb4ad54],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cfaba RET */
}
__attribute__((noinline)) void fn_009cfac0(X86 *RECOMP_CTX c) {
    {   /* 009cfac0 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cfac5u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9cfac0u; recomp_jump(c, 0x9cfac5u); return;
}
__attribute__((noinline)) void fn_009cfac5(X86 *RECOMP_CTX c) {
    wr32(0xb4ad28u, (uint32_t)(c->r[0]));  /* 009cfac5 MOV dword ptr [0xb4ad28],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cfaca RET */
}
__attribute__((noinline)) void fn_009cfad0(X86 *RECOMP_CTX c) {
    {   /* 009cfad0 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cfad5u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9cfad0u; recomp_jump(c, 0x9cfad5u); return;
}
__attribute__((noinline)) void fn_009cfad5(X86 *RECOMP_CTX c) {
    wr32(0xb4ad64u, (uint32_t)(c->r[0]));  /* 009cfad5 MOV dword ptr [0xb4ad64],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cfada RET */
}
__attribute__((noinline)) void fn_009cfae0(X86 *RECOMP_CTX c) {
    {   /* 009cfae0 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cfae5u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9cfae0u; recomp_jump(c, 0x9cfae5u); return;
}
__attribute__((noinline)) void fn_009cfae5(X86 *RECOMP_CTX c) {
    wr32(0xb4ad20u, (uint32_t)(c->r[0]));  /* 009cfae5 MOV dword ptr [0xb4ad20],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cfaea RET */
}
__attribute__((noinline)) void fn_009cfaf0(X86 *RECOMP_CTX c) {
    {   /* 009cfaf0 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cfaf5u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9cfaf0u; recomp_jump(c, 0x9cfaf5u); return;
}
__attribute__((noinline)) void fn_009cfaf5(X86 *RECOMP_CTX c) {
    wr32(0xb4ad3cu, (uint32_t)(c->r[0]));  /* 009cfaf5 MOV dword ptr [0xb4ad3c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cfafa RET */
}
__attribute__((noinline)) void fn_009cfb00(X86 *RECOMP_CTX c) {
    {   /* 009cfb00 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cfb05u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9cfb00u; recomp_jump(c, 0x9cfb05u); return;
}
__attribute__((noinline)) void fn_009cfb05(X86 *RECOMP_CTX c) {
    wr32(0xb4ad4cu, (uint32_t)(c->r[0]));  /* 009cfb05 MOV dword ptr [0xb4ad4c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cfb0a RET */
}
__attribute__((noinline)) void fn_009cfb10(X86 *RECOMP_CTX c) {
    {   /* 009cfb10 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cfb15u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9cfb10u; recomp_jump(c, 0x9cfb15u); return;
}
__attribute__((noinline)) void fn_009cfb15(X86 *RECOMP_CTX c) {
    wr32(0xb4ad48u, (uint32_t)(c->r[0]));  /* 009cfb15 MOV dword ptr [0xb4ad48],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cfb1a RET */
}
__attribute__((noinline)) void fn_009cfb20(X86 *RECOMP_CTX c) {
    {   /* 009cfb20 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cfb25u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9cfb20u; recomp_jump(c, 0x9cfb25u); return;
}
__attribute__((noinline)) void fn_009cfb25(X86 *RECOMP_CTX c) {
    wr32(0xb4ad50u, (uint32_t)(c->r[0]));  /* 009cfb25 MOV dword ptr [0xb4ad50],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cfb2a RET */
}
__attribute__((noinline)) void fn_009cfb30(X86 *RECOMP_CTX c) {
    {   /* 009cfb30 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cfb35u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9cfb30u; recomp_jump(c, 0x9cfb35u); return;
}
__attribute__((noinline)) void fn_009cfb35(X86 *RECOMP_CTX c) {
    wr32(0xb4ad44u, (uint32_t)(c->r[0]));  /* 009cfb35 MOV dword ptr [0xb4ad44],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cfb3a RET */
}
__attribute__((noinline)) void fn_009cfb40(X86 *RECOMP_CTX c) {
    {   /* 009cfb40 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cfb45u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9cfb40u; recomp_jump(c, 0x9cfb45u); return;
}
__attribute__((noinline)) void fn_009cfb45(X86 *RECOMP_CTX c) {
    wr32(0xb4ad30u, (uint32_t)(c->r[0]));  /* 009cfb45 MOV dword ptr [0xb4ad30],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cfb4a RET */
}
__attribute__((noinline)) void fn_009cfb50(X86 *RECOMP_CTX c) {
    {   /* 009cfb50 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cfb55u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9cfb50u; recomp_jump(c, 0x9cfb55u); return;
}
__attribute__((noinline)) void fn_009cfb55(X86 *RECOMP_CTX c) {
    wr32(0xb4ad58u, (uint32_t)(c->r[0]));  /* 009cfb55 MOV dword ptr [0xb4ad58],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cfb5a RET */
}
__attribute__((noinline)) void fn_009cfb60(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb4ad60u;  /* 009cfb60 MOV ECX,0xb4ad60 */
    c->eip = 0x9cfb65u; recomp_jump(c, 0x6f0c20u); return;  /* 009cfb65 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009cfb70(X86 *RECOMP_CTX c) {
    {   /* 009cfb70 PUSH 0xae7d38 */
        uint32_t v_ = 0xae7d38u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009cfb75 PUSH 0xa396bc */
        uint32_t v_ = 0xa396bcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4ad10u;  /* 009cfb7a MOV ECX,0xb4ad10 */
    {   /* 009cfb7f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cfb84u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9cfb7fu; recomp_jump(c, 0x9cfb84u); return;
}
__attribute__((noinline)) void fn_009cfb84(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cfb84 RET */
}
__attribute__((noinline)) void fn_009cfb90(X86 *RECOMP_CTX c) {
    {   /* 009cfb90 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cfb95u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9cfb90u; recomp_jump(c, 0x9cfb95u); return;
}
__attribute__((noinline)) void fn_009cfb95(X86 *RECOMP_CTX c) {
    wr32(0xb4ad98u, (uint32_t)(c->r[0]));  /* 009cfb95 MOV dword ptr [0xb4ad98],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cfb9a RET */
}
__attribute__((noinline)) void fn_009cfba0(X86 *RECOMP_CTX c) {
    {   /* 009cfba0 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cfba5u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9cfba0u; recomp_jump(c, 0x9cfba5u); return;
}
__attribute__((noinline)) void fn_009cfba5(X86 *RECOMP_CTX c) {
    wr32(0xb4ad7cu, (uint32_t)(c->r[0]));  /* 009cfba5 MOV dword ptr [0xb4ad7c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cfbaa RET */
}
__attribute__((noinline)) void fn_009cfbb0(X86 *RECOMP_CTX c) {
    {   /* 009cfbb0 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cfbb5u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9cfbb0u; recomp_jump(c, 0x9cfbb5u); return;
}
__attribute__((noinline)) void fn_009cfbb5(X86 *RECOMP_CTX c) {
    wr32(0xb4ad94u, (uint32_t)(c->r[0]));  /* 009cfbb5 MOV dword ptr [0xb4ad94],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cfbba RET */
}
__attribute__((noinline)) void fn_009cfbc0(X86 *RECOMP_CTX c) {
    {   /* 009cfbc0 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cfbc5u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9cfbc0u; recomp_jump(c, 0x9cfbc5u); return;
}
__attribute__((noinline)) void fn_009cfbc5(X86 *RECOMP_CTX c) {
    wr32(0xb4adbcu, (uint32_t)(c->r[0]));  /* 009cfbc5 MOV dword ptr [0xb4adbc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cfbca RET */
}
__attribute__((noinline)) void fn_009cfbd0(X86 *RECOMP_CTX c) {
    {   /* 009cfbd0 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cfbd5u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9cfbd0u; recomp_jump(c, 0x9cfbd5u); return;
}
__attribute__((noinline)) void fn_009cfbd5(X86 *RECOMP_CTX c) {
    wr32(0xb4ada0u, (uint32_t)(c->r[0]));  /* 009cfbd5 MOV dword ptr [0xb4ada0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cfbda RET */
}
__attribute__((noinline)) void fn_009cfbe0(X86 *RECOMP_CTX c) {
    {   /* 009cfbe0 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cfbe5u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9cfbe0u; recomp_jump(c, 0x9cfbe5u); return;
}
__attribute__((noinline)) void fn_009cfbe5(X86 *RECOMP_CTX c) {
    wr32(0xb4ad78u, (uint32_t)(c->r[0]));  /* 009cfbe5 MOV dword ptr [0xb4ad78],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cfbea RET */
}
__attribute__((noinline)) void fn_009cfbf0(X86 *RECOMP_CTX c) {
    {   /* 009cfbf0 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cfbf5u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9cfbf0u; recomp_jump(c, 0x9cfbf5u); return;
}
__attribute__((noinline)) void fn_009cfbf5(X86 *RECOMP_CTX c) {
    wr32(0xb4adc8u, (uint32_t)(c->r[0]));  /* 009cfbf5 MOV dword ptr [0xb4adc8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cfbfa RET */
}
__attribute__((noinline)) void fn_009cfc00(X86 *RECOMP_CTX c) {
    {   /* 009cfc00 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cfc05u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9cfc00u; recomp_jump(c, 0x9cfc05u); return;
}
__attribute__((noinline)) void fn_009cfc05(X86 *RECOMP_CTX c) {
    wr32(0xb4ad84u, (uint32_t)(c->r[0]));  /* 009cfc05 MOV dword ptr [0xb4ad84],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cfc0a RET */
}
__attribute__((noinline)) void fn_009cfc10(X86 *RECOMP_CTX c) {
    {   /* 009cfc10 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cfc15u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9cfc10u; recomp_jump(c, 0x9cfc15u); return;
}
__attribute__((noinline)) void fn_009cfc15(X86 *RECOMP_CTX c) {
    wr32(0xb4ad8cu, (uint32_t)(c->r[0]));  /* 009cfc15 MOV dword ptr [0xb4ad8c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cfc1a RET */
}
__attribute__((noinline)) void fn_009cfc20(X86 *RECOMP_CTX c) {
    {   /* 009cfc20 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cfc25u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9cfc20u; recomp_jump(c, 0x9cfc25u); return;
}
__attribute__((noinline)) void fn_009cfc25(X86 *RECOMP_CTX c) {
    wr32(0xb4adccu, (uint32_t)(c->r[0]));  /* 009cfc25 MOV dword ptr [0xb4adcc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cfc2a RET */
}
__attribute__((noinline)) void fn_009cfc30(X86 *RECOMP_CTX c) {
    {   /* 009cfc30 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cfc35u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9cfc30u; recomp_jump(c, 0x9cfc35u); return;
}
__attribute__((noinline)) void fn_009cfc35(X86 *RECOMP_CTX c) {
    wr32(0xb4adb4u, (uint32_t)(c->r[0]));  /* 009cfc35 MOV dword ptr [0xb4adb4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cfc3a RET */
}
__attribute__((noinline)) void fn_009cfc40(X86 *RECOMP_CTX c) {
    {   /* 009cfc40 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cfc45u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9cfc40u; recomp_jump(c, 0x9cfc45u); return;
}
__attribute__((noinline)) void fn_009cfc45(X86 *RECOMP_CTX c) {
    wr32(0xb4ad88u, (uint32_t)(c->r[0]));  /* 009cfc45 MOV dword ptr [0xb4ad88],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cfc4a RET */
}
__attribute__((noinline)) void fn_009cfc50(X86 *RECOMP_CTX c) {
    {   /* 009cfc50 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cfc55u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9cfc50u; recomp_jump(c, 0x9cfc55u); return;
}
__attribute__((noinline)) void fn_009cfc55(X86 *RECOMP_CTX c) {
    wr32(0xb4adc4u, (uint32_t)(c->r[0]));  /* 009cfc55 MOV dword ptr [0xb4adc4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cfc5a RET */
}
__attribute__((noinline)) void fn_009cfc60(X86 *RECOMP_CTX c) {
    {   /* 009cfc60 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cfc65u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9cfc60u; recomp_jump(c, 0x9cfc65u); return;
}
__attribute__((noinline)) void fn_009cfc65(X86 *RECOMP_CTX c) {
    wr32(0xb4ad80u, (uint32_t)(c->r[0]));  /* 009cfc65 MOV dword ptr [0xb4ad80],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cfc6a RET */
}
__attribute__((noinline)) void fn_009cfc70(X86 *RECOMP_CTX c) {
    {   /* 009cfc70 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cfc75u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9cfc70u; recomp_jump(c, 0x9cfc75u); return;
}
__attribute__((noinline)) void fn_009cfc75(X86 *RECOMP_CTX c) {
    wr32(0xb4ad9cu, (uint32_t)(c->r[0]));  /* 009cfc75 MOV dword ptr [0xb4ad9c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cfc7a RET */
}
__attribute__((noinline)) void fn_009cfc80(X86 *RECOMP_CTX c) {
    {   /* 009cfc80 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cfc85u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9cfc80u; recomp_jump(c, 0x9cfc85u); return;
}
__attribute__((noinline)) void fn_009cfc85(X86 *RECOMP_CTX c) {
    wr32(0xb4adacu, (uint32_t)(c->r[0]));  /* 009cfc85 MOV dword ptr [0xb4adac],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cfc8a RET */
}
__attribute__((noinline)) void fn_009cfc90(X86 *RECOMP_CTX c) {
    {   /* 009cfc90 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cfc95u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9cfc90u; recomp_jump(c, 0x9cfc95u); return;
}
__attribute__((noinline)) void fn_009cfc95(X86 *RECOMP_CTX c) {
    wr32(0xb4ada8u, (uint32_t)(c->r[0]));  /* 009cfc95 MOV dword ptr [0xb4ada8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cfc9a RET */
}
__attribute__((noinline)) void fn_009cfca0(X86 *RECOMP_CTX c) {
    {   /* 009cfca0 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cfca5u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9cfca0u; recomp_jump(c, 0x9cfca5u); return;
}
__attribute__((noinline)) void fn_009cfca5(X86 *RECOMP_CTX c) {
    wr32(0xb4adb0u, (uint32_t)(c->r[0]));  /* 009cfca5 MOV dword ptr [0xb4adb0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cfcaa RET */
}
__attribute__((noinline)) void fn_009cfcb0(X86 *RECOMP_CTX c) {
    {   /* 009cfcb0 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cfcb5u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9cfcb0u; recomp_jump(c, 0x9cfcb5u); return;
}
__attribute__((noinline)) void fn_009cfcb5(X86 *RECOMP_CTX c) {
    wr32(0xb4ada4u, (uint32_t)(c->r[0]));  /* 009cfcb5 MOV dword ptr [0xb4ada4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cfcba RET */
}
__attribute__((noinline)) void fn_009cfcc0(X86 *RECOMP_CTX c) {
    {   /* 009cfcc0 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cfcc5u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9cfcc0u; recomp_jump(c, 0x9cfcc5u); return;
}
__attribute__((noinline)) void fn_009cfcc5(X86 *RECOMP_CTX c) {
    wr32(0xb4ad90u, (uint32_t)(c->r[0]));  /* 009cfcc5 MOV dword ptr [0xb4ad90],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cfcca RET */
}
__attribute__((noinline)) void fn_009cfcd0(X86 *RECOMP_CTX c) {
    {   /* 009cfcd0 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cfcd5u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9cfcd0u; recomp_jump(c, 0x9cfcd5u); return;
}
__attribute__((noinline)) void fn_009cfcd5(X86 *RECOMP_CTX c) {
    wr32(0xb4adb8u, (uint32_t)(c->r[0]));  /* 009cfcd5 MOV dword ptr [0xb4adb8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cfcda RET */
}
__attribute__((noinline)) void fn_009cfce0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb4adc0u;  /* 009cfce0 MOV ECX,0xb4adc0 */
    c->eip = 0x9cfce5u; recomp_jump(c, 0x6f0c20u); return;  /* 009cfce5 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009cfcf0(X86 *RECOMP_CTX c) {
    {   /* 009cfcf0 PUSH 0xb4d31c */
        uint32_t v_ = 0xb4d31cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009cfcf5 PUSH 0xa396c8 */
        uint32_t v_ = 0xa396c8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4ad70u;  /* 009cfcfa MOV ECX,0xb4ad70 */
    {   /* 009cfcff CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cfd04u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9cfcffu; recomp_jump(c, 0x9cfd04u); return;
}
__attribute__((noinline)) void fn_009cfd04(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cfd04 RET */
}
__attribute__((noinline)) void fn_009cfd10(X86 *RECOMP_CTX c) {
    {   /* 009cfd10 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cfd15u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9cfd10u; recomp_jump(c, 0x9cfd15u); return;
}
__attribute__((noinline)) void fn_009cfd15(X86 *RECOMP_CTX c) {
    wr32(0xb4adf0u, (uint32_t)(c->r[0]));  /* 009cfd15 MOV dword ptr [0xb4adf0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cfd1a RET */
}
__attribute__((noinline)) void fn_009cfd20(X86 *RECOMP_CTX c) {
    {   /* 009cfd20 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cfd25u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9cfd20u; recomp_jump(c, 0x9cfd25u); return;
}
__attribute__((noinline)) void fn_009cfd25(X86 *RECOMP_CTX c) {
    wr32(0xb4add4u, (uint32_t)(c->r[0]));  /* 009cfd25 MOV dword ptr [0xb4add4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cfd2a RET */
}
__attribute__((noinline)) void fn_009cfd30(X86 *RECOMP_CTX c) {
    {   /* 009cfd30 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cfd35u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9cfd30u; recomp_jump(c, 0x9cfd35u); return;
}
__attribute__((noinline)) void fn_009cfd35(X86 *RECOMP_CTX c) {
    wr32(0xb4adecu, (uint32_t)(c->r[0]));  /* 009cfd35 MOV dword ptr [0xb4adec],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cfd3a RET */
}
__attribute__((noinline)) void fn_009cfd40(X86 *RECOMP_CTX c) {
    {   /* 009cfd40 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cfd45u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9cfd40u; recomp_jump(c, 0x9cfd45u); return;
}
__attribute__((noinline)) void fn_009cfd45(X86 *RECOMP_CTX c) {
    wr32(0xb4ae14u, (uint32_t)(c->r[0]));  /* 009cfd45 MOV dword ptr [0xb4ae14],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cfd4a RET */
}
__attribute__((noinline)) void fn_009cfd50(X86 *RECOMP_CTX c) {
    {   /* 009cfd50 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cfd55u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9cfd50u; recomp_jump(c, 0x9cfd55u); return;
}
__attribute__((noinline)) void fn_009cfd55(X86 *RECOMP_CTX c) {
    wr32(0xb4adf8u, (uint32_t)(c->r[0]));  /* 009cfd55 MOV dword ptr [0xb4adf8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cfd5a RET */
}
__attribute__((noinline)) void fn_009cfd60(X86 *RECOMP_CTX c) {
    {   /* 009cfd60 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cfd65u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9cfd60u; recomp_jump(c, 0x9cfd65u); return;
}
__attribute__((noinline)) void fn_009cfd65(X86 *RECOMP_CTX c) {
    wr32(0xb4add0u, (uint32_t)(c->r[0]));  /* 009cfd65 MOV dword ptr [0xb4add0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cfd6a RET */
}
__attribute__((noinline)) void fn_009cfd70(X86 *RECOMP_CTX c) {
    {   /* 009cfd70 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cfd75u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9cfd70u; recomp_jump(c, 0x9cfd75u); return;
}
__attribute__((noinline)) void fn_009cfd75(X86 *RECOMP_CTX c) {
    wr32(0xb4ae28u, (uint32_t)(c->r[0]));  /* 009cfd75 MOV dword ptr [0xb4ae28],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cfd7a RET */
}
__attribute__((noinline)) void fn_009cfd80(X86 *RECOMP_CTX c) {
    {   /* 009cfd80 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cfd85u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9cfd80u; recomp_jump(c, 0x9cfd85u); return;
}
__attribute__((noinline)) void fn_009cfd85(X86 *RECOMP_CTX c) {
    wr32(0xb4addcu, (uint32_t)(c->r[0]));  /* 009cfd85 MOV dword ptr [0xb4addc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cfd8a RET */
}
__attribute__((noinline)) void fn_009cfd90(X86 *RECOMP_CTX c) {
    {   /* 009cfd90 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cfd95u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9cfd90u; recomp_jump(c, 0x9cfd95u); return;
}
__attribute__((noinline)) void fn_009cfd95(X86 *RECOMP_CTX c) {
    wr32(0xb4ade4u, (uint32_t)(c->r[0]));  /* 009cfd95 MOV dword ptr [0xb4ade4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cfd9a RET */
}
__attribute__((noinline)) void fn_009cfda0(X86 *RECOMP_CTX c) {
    {   /* 009cfda0 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cfda5u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9cfda0u; recomp_jump(c, 0x9cfda5u); return;
}
__attribute__((noinline)) void fn_009cfda5(X86 *RECOMP_CTX c) {
    wr32(0xb4ae2cu, (uint32_t)(c->r[0]));  /* 009cfda5 MOV dword ptr [0xb4ae2c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cfdaa RET */
}
__attribute__((noinline)) void fn_009cfdb0(X86 *RECOMP_CTX c) {
    {   /* 009cfdb0 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cfdb5u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9cfdb0u; recomp_jump(c, 0x9cfdb5u); return;
}
__attribute__((noinline)) void fn_009cfdb5(X86 *RECOMP_CTX c) {
    wr32(0xb4ae0cu, (uint32_t)(c->r[0]));  /* 009cfdb5 MOV dword ptr [0xb4ae0c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cfdba RET */
}
__attribute__((noinline)) void fn_009cfdc0(X86 *RECOMP_CTX c) {
    {   /* 009cfdc0 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cfdc5u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9cfdc0u; recomp_jump(c, 0x9cfdc5u); return;
}
__attribute__((noinline)) void fn_009cfdc5(X86 *RECOMP_CTX c) {
    wr32(0xb4ade0u, (uint32_t)(c->r[0]));  /* 009cfdc5 MOV dword ptr [0xb4ade0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cfdca RET */
}
__attribute__((noinline)) void fn_009cfdd0(X86 *RECOMP_CTX c) {
    {   /* 009cfdd0 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cfdd5u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9cfdd0u; recomp_jump(c, 0x9cfdd5u); return;
}
__attribute__((noinline)) void fn_009cfdd5(X86 *RECOMP_CTX c) {
    wr32(0xb4ae24u, (uint32_t)(c->r[0]));  /* 009cfdd5 MOV dword ptr [0xb4ae24],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cfdda RET */
}
__attribute__((noinline)) void fn_009cfde0(X86 *RECOMP_CTX c) {
    {   /* 009cfde0 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cfde5u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9cfde0u; recomp_jump(c, 0x9cfde5u); return;
}
__attribute__((noinline)) void fn_009cfde5(X86 *RECOMP_CTX c) {
    wr32(0xb4add8u, (uint32_t)(c->r[0]));  /* 009cfde5 MOV dword ptr [0xb4add8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cfdea RET */
}
__attribute__((noinline)) void fn_009cfdf0(X86 *RECOMP_CTX c) {
    {   /* 009cfdf0 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cfdf5u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9cfdf0u; recomp_jump(c, 0x9cfdf5u); return;
}
__attribute__((noinline)) void fn_009cfdf5(X86 *RECOMP_CTX c) {
    wr32(0xb4adf4u, (uint32_t)(c->r[0]));  /* 009cfdf5 MOV dword ptr [0xb4adf4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cfdfa RET */
}
__attribute__((noinline)) void fn_009cfe00(X86 *RECOMP_CTX c) {
    {   /* 009cfe00 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cfe05u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9cfe00u; recomp_jump(c, 0x9cfe05u); return;
}
__attribute__((noinline)) void fn_009cfe05(X86 *RECOMP_CTX c) {
    wr32(0xb4ae04u, (uint32_t)(c->r[0]));  /* 009cfe05 MOV dword ptr [0xb4ae04],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cfe0a RET */
}
__attribute__((noinline)) void fn_009cfe10(X86 *RECOMP_CTX c) {
    {   /* 009cfe10 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cfe15u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9cfe10u; recomp_jump(c, 0x9cfe15u); return;
}
__attribute__((noinline)) void fn_009cfe15(X86 *RECOMP_CTX c) {
    wr32(0xb4ae00u, (uint32_t)(c->r[0]));  /* 009cfe15 MOV dword ptr [0xb4ae00],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cfe1a RET */
}
__attribute__((noinline)) void fn_009cfe20(X86 *RECOMP_CTX c) {
    {   /* 009cfe20 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cfe25u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9cfe20u; recomp_jump(c, 0x9cfe25u); return;
}
__attribute__((noinline)) void fn_009cfe25(X86 *RECOMP_CTX c) {
    wr32(0xb4ae08u, (uint32_t)(c->r[0]));  /* 009cfe25 MOV dword ptr [0xb4ae08],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cfe2a RET */
}
__attribute__((noinline)) void fn_009cfe30(X86 *RECOMP_CTX c) {
    {   /* 009cfe30 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cfe35u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9cfe30u; recomp_jump(c, 0x9cfe35u); return;
}
__attribute__((noinline)) void fn_009cfe35(X86 *RECOMP_CTX c) {
    wr32(0xb4adfcu, (uint32_t)(c->r[0]));  /* 009cfe35 MOV dword ptr [0xb4adfc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cfe3a RET */
}
__attribute__((noinline)) void fn_009cfe40(X86 *RECOMP_CTX c) {
    {   /* 009cfe40 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cfe45u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9cfe40u; recomp_jump(c, 0x9cfe45u); return;
}
__attribute__((noinline)) void fn_009cfe45(X86 *RECOMP_CTX c) {
    wr32(0xb4ade8u, (uint32_t)(c->r[0]));  /* 009cfe45 MOV dword ptr [0xb4ade8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cfe4a RET */
}
__attribute__((noinline)) void fn_009cfe50(X86 *RECOMP_CTX c) {
    {   /* 009cfe50 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cfe55u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9cfe50u; recomp_jump(c, 0x9cfe55u); return;
}
__attribute__((noinline)) void fn_009cfe55(X86 *RECOMP_CTX c) {
    wr32(0xb4ae10u, (uint32_t)(c->r[0]));  /* 009cfe55 MOV dword ptr [0xb4ae10],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cfe5a RET */
}
__attribute__((noinline)) void fn_009cfe60(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb4ae18u;  /* 009cfe60 MOV ECX,0xb4ae18 */
    c->eip = 0x9cfe65u; recomp_jump(c, 0x6f0c20u); return;  /* 009cfe65 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009cfe70(X86 *RECOMP_CTX c) {
    {   /* 009cfe70 PUSH 0xb4bb20 */
        uint32_t v_ = 0xb4bb20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009cfe75 PUSH 0xa396e4 */
        uint32_t v_ = 0xa396e4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4ae1cu;  /* 009cfe7a MOV ECX,0xb4ae1c */
    {   /* 009cfe7f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cfe84u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9cfe7fu; recomp_jump(c, 0x9cfe84u); return;
}
__attribute__((noinline)) void fn_009cfe84(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cfe84 RET */
}
__attribute__((noinline)) void fn_009cfe90(X86 *RECOMP_CTX c) {
    {   /* 009cfe90 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cfe95u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9cfe90u; recomp_jump(c, 0x9cfe95u); return;
}
__attribute__((noinline)) void fn_009cfe95(X86 *RECOMP_CTX c) {
    wr32(0xb4ae58u, (uint32_t)(c->r[0]));  /* 009cfe95 MOV dword ptr [0xb4ae58],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cfe9a RET */
}
__attribute__((noinline)) void fn_009cfea0(X86 *RECOMP_CTX c) {
    {   /* 009cfea0 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cfea5u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9cfea0u; recomp_jump(c, 0x9cfea5u); return;
}
__attribute__((noinline)) void fn_009cfea5(X86 *RECOMP_CTX c) {
    wr32(0xb4ae34u, (uint32_t)(c->r[0]));  /* 009cfea5 MOV dword ptr [0xb4ae34],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cfeaa RET */
}
__attribute__((noinline)) void fn_009cfeb0(X86 *RECOMP_CTX c) {
    {   /* 009cfeb0 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cfeb5u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9cfeb0u; recomp_jump(c, 0x9cfeb5u); return;
}
__attribute__((noinline)) void fn_009cfeb5(X86 *RECOMP_CTX c) {
    wr32(0xb4ae54u, (uint32_t)(c->r[0]));  /* 009cfeb5 MOV dword ptr [0xb4ae54],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cfeba RET */
}
__attribute__((noinline)) void fn_009cfec0(X86 *RECOMP_CTX c) {
    {   /* 009cfec0 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cfec5u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9cfec0u; recomp_jump(c, 0x9cfec5u); return;
}
__attribute__((noinline)) void fn_009cfec5(X86 *RECOMP_CTX c) {
    wr32(0xb4ae7cu, (uint32_t)(c->r[0]));  /* 009cfec5 MOV dword ptr [0xb4ae7c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cfeca RET */
}
__attribute__((noinline)) void fn_009cfed0(X86 *RECOMP_CTX c) {
    {   /* 009cfed0 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cfed5u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9cfed0u; recomp_jump(c, 0x9cfed5u); return;
}
__attribute__((noinline)) void fn_009cfed5(X86 *RECOMP_CTX c) {
    wr32(0xb4ae60u, (uint32_t)(c->r[0]));  /* 009cfed5 MOV dword ptr [0xb4ae60],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cfeda RET */
}
__attribute__((noinline)) void fn_009cfee0(X86 *RECOMP_CTX c) {
    {   /* 009cfee0 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cfee5u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9cfee0u; recomp_jump(c, 0x9cfee5u); return;
}
__attribute__((noinline)) void fn_009cfee5(X86 *RECOMP_CTX c) {
    wr32(0xb4ae30u, (uint32_t)(c->r[0]));  /* 009cfee5 MOV dword ptr [0xb4ae30],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cfeea RET */
}
__attribute__((noinline)) void fn_009cfef0(X86 *RECOMP_CTX c) {
    {   /* 009cfef0 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cfef5u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9cfef0u; recomp_jump(c, 0x9cfef5u); return;
}
__attribute__((noinline)) void fn_009cfef5(X86 *RECOMP_CTX c) {
    wr32(0xb4ae88u, (uint32_t)(c->r[0]));  /* 009cfef5 MOV dword ptr [0xb4ae88],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cfefa RET */
}
__attribute__((noinline)) void fn_009cff00(X86 *RECOMP_CTX c) {
    {   /* 009cff00 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cff05u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9cff00u; recomp_jump(c, 0x9cff05u); return;
}
__attribute__((noinline)) void fn_009cff05(X86 *RECOMP_CTX c) {
    wr32(0xb4ae3cu, (uint32_t)(c->r[0]));  /* 009cff05 MOV dword ptr [0xb4ae3c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cff0a RET */
}
__attribute__((noinline)) void fn_009cff10(X86 *RECOMP_CTX c) {
    {   /* 009cff10 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cff15u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9cff10u; recomp_jump(c, 0x9cff15u); return;
}
__attribute__((noinline)) void fn_009cff15(X86 *RECOMP_CTX c) {
    wr32(0xb4ae44u, (uint32_t)(c->r[0]));  /* 009cff15 MOV dword ptr [0xb4ae44],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cff1a RET */
}
__attribute__((noinline)) void fn_009cff20(X86 *RECOMP_CTX c) {
    {   /* 009cff20 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cff25u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9cff20u; recomp_jump(c, 0x9cff25u); return;
}
__attribute__((noinline)) void fn_009cff25(X86 *RECOMP_CTX c) {
    wr32(0xb4ae8cu, (uint32_t)(c->r[0]));  /* 009cff25 MOV dword ptr [0xb4ae8c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cff2a RET */
}
__attribute__((noinline)) void fn_009cff30(X86 *RECOMP_CTX c) {
    {   /* 009cff30 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cff35u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9cff30u; recomp_jump(c, 0x9cff35u); return;
}
__attribute__((noinline)) void fn_009cff35(X86 *RECOMP_CTX c) {
    wr32(0xb4ae74u, (uint32_t)(c->r[0]));  /* 009cff35 MOV dword ptr [0xb4ae74],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cff3a RET */
}
__attribute__((noinline)) void fn_009cff40(X86 *RECOMP_CTX c) {
    {   /* 009cff40 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cff45u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9cff40u; recomp_jump(c, 0x9cff45u); return;
}
__attribute__((noinline)) void fn_009cff45(X86 *RECOMP_CTX c) {
    wr32(0xb4ae40u, (uint32_t)(c->r[0]));  /* 009cff45 MOV dword ptr [0xb4ae40],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cff4a RET */
}
__attribute__((noinline)) void fn_009cff50(X86 *RECOMP_CTX c) {
    {   /* 009cff50 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cff55u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9cff50u; recomp_jump(c, 0x9cff55u); return;
}
__attribute__((noinline)) void fn_009cff55(X86 *RECOMP_CTX c) {
    wr32(0xb4ae84u, (uint32_t)(c->r[0]));  /* 009cff55 MOV dword ptr [0xb4ae84],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cff5a RET */
}
__attribute__((noinline)) void fn_009cff60(X86 *RECOMP_CTX c) {
    {   /* 009cff60 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cff65u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9cff60u; recomp_jump(c, 0x9cff65u); return;
}
__attribute__((noinline)) void fn_009cff65(X86 *RECOMP_CTX c) {
    wr32(0xb4ae38u, (uint32_t)(c->r[0]));  /* 009cff65 MOV dword ptr [0xb4ae38],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cff6a RET */
}
__attribute__((noinline)) void fn_009cff70(X86 *RECOMP_CTX c) {
    {   /* 009cff70 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cff75u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9cff70u; recomp_jump(c, 0x9cff75u); return;
}
__attribute__((noinline)) void fn_009cff75(X86 *RECOMP_CTX c) {
    wr32(0xb4ae5cu, (uint32_t)(c->r[0]));  /* 009cff75 MOV dword ptr [0xb4ae5c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cff7a RET */
}
__attribute__((noinline)) void fn_009cff80(X86 *RECOMP_CTX c) {
    {   /* 009cff80 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cff85u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9cff80u; recomp_jump(c, 0x9cff85u); return;
}
__attribute__((noinline)) void fn_009cff85(X86 *RECOMP_CTX c) {
    wr32(0xb4ae6cu, (uint32_t)(c->r[0]));  /* 009cff85 MOV dword ptr [0xb4ae6c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cff8a RET */
}
__attribute__((noinline)) void fn_009cff90(X86 *RECOMP_CTX c) {
    {   /* 009cff90 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cff95u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9cff90u; recomp_jump(c, 0x9cff95u); return;
}
__attribute__((noinline)) void fn_009cff95(X86 *RECOMP_CTX c) {
    wr32(0xb4ae68u, (uint32_t)(c->r[0]));  /* 009cff95 MOV dword ptr [0xb4ae68],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cff9a RET */
}
__attribute__((noinline)) void fn_009cffa0(X86 *RECOMP_CTX c) {
    {   /* 009cffa0 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cffa5u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9cffa0u; recomp_jump(c, 0x9cffa5u); return;
}
__attribute__((noinline)) void fn_009cffa5(X86 *RECOMP_CTX c) {
    wr32(0xb4ae70u, (uint32_t)(c->r[0]));  /* 009cffa5 MOV dword ptr [0xb4ae70],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cffaa RET */
}
__attribute__((noinline)) void fn_009cffb0(X86 *RECOMP_CTX c) {
    {   /* 009cffb0 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cffb5u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9cffb0u; recomp_jump(c, 0x9cffb5u); return;
}
__attribute__((noinline)) void fn_009cffb5(X86 *RECOMP_CTX c) {
    wr32(0xb4ae64u, (uint32_t)(c->r[0]));  /* 009cffb5 MOV dword ptr [0xb4ae64],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cffba RET */
}
__attribute__((noinline)) void fn_009cffc0(X86 *RECOMP_CTX c) {
    {   /* 009cffc0 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cffc5u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9cffc0u; recomp_jump(c, 0x9cffc5u); return;
}
__attribute__((noinline)) void fn_009cffc5(X86 *RECOMP_CTX c) {
    wr32(0xb4ae48u, (uint32_t)(c->r[0]));  /* 009cffc5 MOV dword ptr [0xb4ae48],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cffca RET */
}
__attribute__((noinline)) void fn_009cffd0(X86 *RECOMP_CTX c) {
    {   /* 009cffd0 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9cffd5u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9cffd0u; recomp_jump(c, 0x9cffd5u); return;
}
__attribute__((noinline)) void fn_009cffd5(X86 *RECOMP_CTX c) {
    wr32(0xb4ae78u, (uint32_t)(c->r[0]));  /* 009cffd5 MOV dword ptr [0xb4ae78],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009cffda RET */
}
__attribute__((noinline)) void fn_009cffe0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb4ae80u;  /* 009cffe0 MOV ECX,0xb4ae80 */
    c->eip = 0x9cffe5u; recomp_jump(c, 0x6f0c20u); return;  /* 009cffe5 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009cfff0(X86 *RECOMP_CTX c) {
    {   /* 009cfff0 PUSH 0xb48a0c */
        uint32_t v_ = 0xb48a0cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009cfff5 PUSH 0xa396fc */
        uint32_t v_ = 0xa396fcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4ae4cu;  /* 009cfffa MOV ECX,0xb4ae4c */
    {   /* 009cffff CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0004u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9cffffu; recomp_jump(c, 0x9d0004u); return;
}
bool unit_009cd3d5(X86* c, uint32_t va) {
    switch (va) {
    case 0x9cd3d5: fn_009cd3d5(c); return true;
    case 0x9cd3e0: fn_009cd3e0(c); return true;
    case 0x9cd3e5: fn_009cd3e5(c); return true;
    case 0x9cd3f0: fn_009cd3f0(c); return true;
    case 0x9cd3f5: fn_009cd3f5(c); return true;
    case 0x9cd400: fn_009cd400(c); return true;
    case 0x9cd405: fn_009cd405(c); return true;
    case 0x9cd410: fn_009cd410(c); return true;
    case 0x9cd415: fn_009cd415(c); return true;
    case 0x9cd420: fn_009cd420(c); return true;
    case 0x9cd430: fn_009cd430(c); return true;
    case 0x9cd440: fn_009cd440(c); return true;
    case 0x9cd454: fn_009cd454(c); return true;
    case 0x9cd460: fn_009cd460(c); return true;
    case 0x9cd465: fn_009cd465(c); return true;
    case 0x9cd470: fn_009cd470(c); return true;
    case 0x9cd475: fn_009cd475(c); return true;
    case 0x9cd480: fn_009cd480(c); return true;
    case 0x9cd485: fn_009cd485(c); return true;
    case 0x9cd490: fn_009cd490(c); return true;
    case 0x9cd495: fn_009cd495(c); return true;
    case 0x9cd4a0: fn_009cd4a0(c); return true;
    case 0x9cd4a5: fn_009cd4a5(c); return true;
    case 0x9cd4b0: fn_009cd4b0(c); return true;
    case 0x9cd4b5: fn_009cd4b5(c); return true;
    case 0x9cd4c0: fn_009cd4c0(c); return true;
    case 0x9cd4c5: fn_009cd4c5(c); return true;
    case 0x9cd4d0: fn_009cd4d0(c); return true;
    case 0x9cd4d5: fn_009cd4d5(c); return true;
    case 0x9cd4e0: fn_009cd4e0(c); return true;
    case 0x9cd4e5: fn_009cd4e5(c); return true;
    case 0x9cd4f0: fn_009cd4f0(c); return true;
    case 0x9cd4f5: fn_009cd4f5(c); return true;
    case 0x9cd500: fn_009cd500(c); return true;
    case 0x9cd505: fn_009cd505(c); return true;
    case 0x9cd510: fn_009cd510(c); return true;
    case 0x9cd515: fn_009cd515(c); return true;
    case 0x9cd520: fn_009cd520(c); return true;
    case 0x9cd525: fn_009cd525(c); return true;
    case 0x9cd530: fn_009cd530(c); return true;
    case 0x9cd535: fn_009cd535(c); return true;
    case 0x9cd540: fn_009cd540(c); return true;
    case 0x9cd545: fn_009cd545(c); return true;
    case 0x9cd550: fn_009cd550(c); return true;
    case 0x9cd555: fn_009cd555(c); return true;
    case 0x9cd560: fn_009cd560(c); return true;
    case 0x9cd565: fn_009cd565(c); return true;
    case 0x9cd570: fn_009cd570(c); return true;
    case 0x9cd575: fn_009cd575(c); return true;
    case 0x9cd580: fn_009cd580(c); return true;
    case 0x9cd585: fn_009cd585(c); return true;
    case 0x9cd590: fn_009cd590(c); return true;
    case 0x9cd595: fn_009cd595(c); return true;
    case 0x9cd5a0: fn_009cd5a0(c); return true;
    case 0x9cd5a5: fn_009cd5a5(c); return true;
    case 0x9cd5b0: fn_009cd5b0(c); return true;
    case 0x9cd5c0: fn_009cd5c0(c); return true;
    case 0x9cd5d0: fn_009cd5d0(c); return true;
    case 0x9cd5e4: fn_009cd5e4(c); return true;
    case 0x9cd5f0: fn_009cd5f0(c); return true;
    case 0x9cd5f5: fn_009cd5f5(c); return true;
    case 0x9cd600: fn_009cd600(c); return true;
    case 0x9cd605: fn_009cd605(c); return true;
    case 0x9cd610: fn_009cd610(c); return true;
    case 0x9cd615: fn_009cd615(c); return true;
    case 0x9cd620: fn_009cd620(c); return true;
    case 0x9cd625: fn_009cd625(c); return true;
    case 0x9cd630: fn_009cd630(c); return true;
    case 0x9cd635: fn_009cd635(c); return true;
    case 0x9cd640: fn_009cd640(c); return true;
    case 0x9cd645: fn_009cd645(c); return true;
    case 0x9cd650: fn_009cd650(c); return true;
    case 0x9cd655: fn_009cd655(c); return true;
    case 0x9cd660: fn_009cd660(c); return true;
    case 0x9cd665: fn_009cd665(c); return true;
    case 0x9cd670: fn_009cd670(c); return true;
    case 0x9cd675: fn_009cd675(c); return true;
    case 0x9cd680: fn_009cd680(c); return true;
    case 0x9cd685: fn_009cd685(c); return true;
    case 0x9cd690: fn_009cd690(c); return true;
    case 0x9cd695: fn_009cd695(c); return true;
    case 0x9cd6a0: fn_009cd6a0(c); return true;
    case 0x9cd6a5: fn_009cd6a5(c); return true;
    case 0x9cd6b0: fn_009cd6b0(c); return true;
    case 0x9cd6b5: fn_009cd6b5(c); return true;
    case 0x9cd6c0: fn_009cd6c0(c); return true;
    case 0x9cd6c5: fn_009cd6c5(c); return true;
    case 0x9cd6d0: fn_009cd6d0(c); return true;
    case 0x9cd6d5: fn_009cd6d5(c); return true;
    case 0x9cd6e0: fn_009cd6e0(c); return true;
    case 0x9cd6e5: fn_009cd6e5(c); return true;
    case 0x9cd6f0: fn_009cd6f0(c); return true;
    case 0x9cd6f5: fn_009cd6f5(c); return true;
    case 0x9cd700: fn_009cd700(c); return true;
    case 0x9cd705: fn_009cd705(c); return true;
    case 0x9cd710: fn_009cd710(c); return true;
    case 0x9cd715: fn_009cd715(c); return true;
    case 0x9cd720: fn_009cd720(c); return true;
    case 0x9cd725: fn_009cd725(c); return true;
    case 0x9cd730: fn_009cd730(c); return true;
    case 0x9cd735: fn_009cd735(c); return true;
    case 0x9cd740: fn_009cd740(c); return true;
    case 0x9cd750: fn_009cd750(c); return true;
    case 0x9cd760: fn_009cd760(c); return true;
    case 0x9cd774: fn_009cd774(c); return true;
    case 0x9cd780: fn_009cd780(c); return true;
    case 0x9cd794: fn_009cd794(c); return true;
    case 0x9cd7a0: fn_009cd7a0(c); return true;
    case 0x9cd7b4: fn_009cd7b4(c); return true;
    case 0x9cd7c0: fn_009cd7c0(c); return true;
    case 0x9cd7d4: fn_009cd7d4(c); return true;
    case 0x9cd7e0: fn_009cd7e0(c); return true;
    case 0x9cd7f4: fn_009cd7f4(c); return true;
    case 0x9cd800: fn_009cd800(c); return true;
    case 0x9cd814: fn_009cd814(c); return true;
    case 0x9cd820: fn_009cd820(c); return true;
    case 0x9cd834: fn_009cd834(c); return true;
    case 0x9cd840: fn_009cd840(c); return true;
    case 0x9cd854: fn_009cd854(c); return true;
    case 0x9cd860: fn_009cd860(c); return true;
    case 0x9cd874: fn_009cd874(c); return true;
    case 0x9cd880: fn_009cd880(c); return true;
    case 0x9cd885: fn_009cd885(c); return true;
    case 0x9cd890: fn_009cd890(c); return true;
    case 0x9cd895: fn_009cd895(c); return true;
    case 0x9cd8a0: fn_009cd8a0(c); return true;
    case 0x9cd8a5: fn_009cd8a5(c); return true;
    case 0x9cd8b0: fn_009cd8b0(c); return true;
    case 0x9cd8b5: fn_009cd8b5(c); return true;
    case 0x9cd8c0: fn_009cd8c0(c); return true;
    case 0x9cd8c5: fn_009cd8c5(c); return true;
    case 0x9cd8d0: fn_009cd8d0(c); return true;
    case 0x9cd8d5: fn_009cd8d5(c); return true;
    case 0x9cd8e0: fn_009cd8e0(c); return true;
    case 0x9cd8e5: fn_009cd8e5(c); return true;
    case 0x9cd8f0: fn_009cd8f0(c); return true;
    case 0x9cd8f5: fn_009cd8f5(c); return true;
    case 0x9cd900: fn_009cd900(c); return true;
    case 0x9cd905: fn_009cd905(c); return true;
    case 0x9cd910: fn_009cd910(c); return true;
    case 0x9cd915: fn_009cd915(c); return true;
    case 0x9cd920: fn_009cd920(c); return true;
    case 0x9cd925: fn_009cd925(c); return true;
    case 0x9cd930: fn_009cd930(c); return true;
    case 0x9cd935: fn_009cd935(c); return true;
    case 0x9cd940: fn_009cd940(c); return true;
    case 0x9cd945: fn_009cd945(c); return true;
    case 0x9cd950: fn_009cd950(c); return true;
    case 0x9cd955: fn_009cd955(c); return true;
    case 0x9cd960: fn_009cd960(c); return true;
    case 0x9cd965: fn_009cd965(c); return true;
    case 0x9cd970: fn_009cd970(c); return true;
    case 0x9cd975: fn_009cd975(c); return true;
    case 0x9cd980: fn_009cd980(c); return true;
    case 0x9cd985: fn_009cd985(c); return true;
    case 0x9cd990: fn_009cd990(c); return true;
    case 0x9cd995: fn_009cd995(c); return true;
    case 0x9cd9a0: fn_009cd9a0(c); return true;
    case 0x9cd9a5: fn_009cd9a5(c); return true;
    case 0x9cd9b0: fn_009cd9b0(c); return true;
    case 0x9cd9b5: fn_009cd9b5(c); return true;
    case 0x9cd9c0: fn_009cd9c0(c); return true;
    case 0x9cd9c5: fn_009cd9c5(c); return true;
    case 0x9cd9d0: fn_009cd9d0(c); return true;
    case 0x9cd9e0: fn_009cd9e0(c); return true;
    case 0x9cd9f0: fn_009cd9f0(c); return true;
    case 0x9cda04: fn_009cda04(c); return true;
    case 0x9cda10: fn_009cda10(c); return true;
    case 0x9cda24: fn_009cda24(c); return true;
    case 0x9cda30: fn_009cda30(c); return true;
    case 0x9cda35: fn_009cda35(c); return true;
    case 0x9cda50: fn_009cda50(c); return true;
    case 0x9cda64: fn_009cda64(c); return true;
    case 0x9cda70: fn_009cda70(c); return true;
    case 0x9cda84: fn_009cda84(c); return true;
    case 0x9cda90: fn_009cda90(c); return true;
    case 0x9cdaa4: fn_009cdaa4(c); return true;
    case 0x9cdab0: fn_009cdab0(c); return true;
    case 0x9cdac4: fn_009cdac4(c); return true;
    case 0x9cdad0: fn_009cdad0(c); return true;
    case 0x9cdad5: fn_009cdad5(c); return true;
    case 0x9cdae0: fn_009cdae0(c); return true;
    case 0x9cdae5: fn_009cdae5(c); return true;
    case 0x9cdaf0: fn_009cdaf0(c); return true;
    case 0x9cdaf5: fn_009cdaf5(c); return true;
    case 0x9cdb00: fn_009cdb00(c); return true;
    case 0x9cdb05: fn_009cdb05(c); return true;
    case 0x9cdb10: fn_009cdb10(c); return true;
    case 0x9cdb15: fn_009cdb15(c); return true;
    case 0x9cdb20: fn_009cdb20(c); return true;
    case 0x9cdb25: fn_009cdb25(c); return true;
    case 0x9cdb30: fn_009cdb30(c); return true;
    case 0x9cdb35: fn_009cdb35(c); return true;
    case 0x9cdb40: fn_009cdb40(c); return true;
    case 0x9cdb45: fn_009cdb45(c); return true;
    case 0x9cdb50: fn_009cdb50(c); return true;
    case 0x9cdb55: fn_009cdb55(c); return true;
    case 0x9cdb60: fn_009cdb60(c); return true;
    case 0x9cdb65: fn_009cdb65(c); return true;
    case 0x9cdb70: fn_009cdb70(c); return true;
    case 0x9cdb75: fn_009cdb75(c); return true;
    case 0x9cdb80: fn_009cdb80(c); return true;
    case 0x9cdb85: fn_009cdb85(c); return true;
    case 0x9cdb90: fn_009cdb90(c); return true;
    case 0x9cdb95: fn_009cdb95(c); return true;
    case 0x9cdba0: fn_009cdba0(c); return true;
    case 0x9cdba5: fn_009cdba5(c); return true;
    case 0x9cdbb0: fn_009cdbb0(c); return true;
    case 0x9cdbb5: fn_009cdbb5(c); return true;
    case 0x9cdbc0: fn_009cdbc0(c); return true;
    case 0x9cdbc5: fn_009cdbc5(c); return true;
    case 0x9cdbd0: fn_009cdbd0(c); return true;
    case 0x9cdbd5: fn_009cdbd5(c); return true;
    case 0x9cdbe0: fn_009cdbe0(c); return true;
    case 0x9cdbe5: fn_009cdbe5(c); return true;
    case 0x9cdbf0: fn_009cdbf0(c); return true;
    case 0x9cdbf5: fn_009cdbf5(c); return true;
    case 0x9cdc00: fn_009cdc00(c); return true;
    case 0x9cdc05: fn_009cdc05(c); return true;
    case 0x9cdc10: fn_009cdc10(c); return true;
    case 0x9cdc15: fn_009cdc15(c); return true;
    case 0x9cdc20: fn_009cdc20(c); return true;
    case 0x9cdc30: fn_009cdc30(c); return true;
    case 0x9cdc40: fn_009cdc40(c); return true;
    case 0x9cdc54: fn_009cdc54(c); return true;
    case 0x9cdc60: fn_009cdc60(c); return true;
    case 0x9cdc74: fn_009cdc74(c); return true;
    case 0x9cdc80: fn_009cdc80(c); return true;
    case 0x9cdc94: fn_009cdc94(c); return true;
    case 0x9cdca0: fn_009cdca0(c); return true;
    case 0x9cdcb4: fn_009cdcb4(c); return true;
    case 0x9cdcc0: fn_009cdcc0(c); return true;
    case 0x9cdd40: fn_009cdd40(c); return true;
    case 0x9cdd54: fn_009cdd54(c); return true;
    case 0x9cdd60: fn_009cdd60(c); return true;
    case 0x9cdd71: fn_009cdd71(c); return true;
    case 0x9cdd80: fn_009cdd80(c); return true;
    case 0x9cdd94: fn_009cdd94(c); return true;
    case 0x9cdda0: fn_009cdda0(c); return true;
    case 0x9cdda5: fn_009cdda5(c); return true;
    case 0x9cddb0: fn_009cddb0(c); return true;
    case 0x9cddb5: fn_009cddb5(c); return true;
    case 0x9cddc0: fn_009cddc0(c); return true;
    case 0x9cddc5: fn_009cddc5(c); return true;
    case 0x9cddd0: fn_009cddd0(c); return true;
    case 0x9cddd5: fn_009cddd5(c); return true;
    case 0x9cdde0: fn_009cdde0(c); return true;
    case 0x9cdde5: fn_009cdde5(c); return true;
    case 0x9cddf0: fn_009cddf0(c); return true;
    case 0x9cddf5: fn_009cddf5(c); return true;
    case 0x9cde00: fn_009cde00(c); return true;
    case 0x9cde05: fn_009cde05(c); return true;
    case 0x9cde10: fn_009cde10(c); return true;
    case 0x9cde15: fn_009cde15(c); return true;
    case 0x9cde20: fn_009cde20(c); return true;
    case 0x9cde25: fn_009cde25(c); return true;
    case 0x9cde30: fn_009cde30(c); return true;
    case 0x9cde35: fn_009cde35(c); return true;
    case 0x9cde40: fn_009cde40(c); return true;
    case 0x9cde45: fn_009cde45(c); return true;
    case 0x9cde50: fn_009cde50(c); return true;
    case 0x9cde55: fn_009cde55(c); return true;
    case 0x9cde60: fn_009cde60(c); return true;
    case 0x9cde65: fn_009cde65(c); return true;
    case 0x9cde70: fn_009cde70(c); return true;
    case 0x9cde75: fn_009cde75(c); return true;
    case 0x9cde80: fn_009cde80(c); return true;
    case 0x9cde85: fn_009cde85(c); return true;
    case 0x9cde90: fn_009cde90(c); return true;
    case 0x9cde95: fn_009cde95(c); return true;
    case 0x9cdea0: fn_009cdea0(c); return true;
    case 0x9cdea5: fn_009cdea5(c); return true;
    case 0x9cdeb0: fn_009cdeb0(c); return true;
    case 0x9cdeb5: fn_009cdeb5(c); return true;
    case 0x9cdec0: fn_009cdec0(c); return true;
    case 0x9cdec5: fn_009cdec5(c); return true;
    case 0x9cded0: fn_009cded0(c); return true;
    case 0x9cded5: fn_009cded5(c); return true;
    case 0x9cdee0: fn_009cdee0(c); return true;
    case 0x9cdee5: fn_009cdee5(c); return true;
    case 0x9cdef0: fn_009cdef0(c); return true;
    case 0x9cdf00: fn_009cdf00(c); return true;
    case 0x9cdf05: fn_009cdf05(c); return true;
    case 0x9cdf10: fn_009cdf10(c); return true;
    case 0x9cdf15: fn_009cdf15(c); return true;
    case 0x9cdf20: fn_009cdf20(c); return true;
    case 0x9cdf25: fn_009cdf25(c); return true;
    case 0x9cdf30: fn_009cdf30(c); return true;
    case 0x9cdf35: fn_009cdf35(c); return true;
    case 0x9cdf40: fn_009cdf40(c); return true;
    case 0x9cdf45: fn_009cdf45(c); return true;
    case 0x9cdf50: fn_009cdf50(c); return true;
    case 0x9cdf55: fn_009cdf55(c); return true;
    case 0x9cdf60: fn_009cdf60(c); return true;
    case 0x9cdf65: fn_009cdf65(c); return true;
    case 0x9cdf70: fn_009cdf70(c); return true;
    case 0x9cdf75: fn_009cdf75(c); return true;
    case 0x9cdf80: fn_009cdf80(c); return true;
    case 0x9cdf85: fn_009cdf85(c); return true;
    case 0x9cdf90: fn_009cdf90(c); return true;
    case 0x9cdf95: fn_009cdf95(c); return true;
    case 0x9cdfa0: fn_009cdfa0(c); return true;
    case 0x9cdfa5: fn_009cdfa5(c); return true;
    case 0x9cdfb0: fn_009cdfb0(c); return true;
    case 0x9cdfb5: fn_009cdfb5(c); return true;
    case 0x9cdfc0: fn_009cdfc0(c); return true;
    case 0x9cdfc5: fn_009cdfc5(c); return true;
    case 0x9cdfd0: fn_009cdfd0(c); return true;
    case 0x9cdfd5: fn_009cdfd5(c); return true;
    case 0x9cdfe0: fn_009cdfe0(c); return true;
    case 0x9cdfe5: fn_009cdfe5(c); return true;
    case 0x9cdff0: fn_009cdff0(c); return true;
    case 0x9cdff5: fn_009cdff5(c); return true;
    case 0x9ce000: fn_009ce000(c); return true;
    case 0x9ce005: fn_009ce005(c); return true;
    case 0x9ce010: fn_009ce010(c); return true;
    case 0x9ce015: fn_009ce015(c); return true;
    case 0x9ce020: fn_009ce020(c); return true;
    case 0x9ce025: fn_009ce025(c); return true;
    case 0x9ce030: fn_009ce030(c); return true;
    case 0x9ce035: fn_009ce035(c); return true;
    case 0x9ce040: fn_009ce040(c); return true;
    case 0x9ce045: fn_009ce045(c); return true;
    case 0x9ce050: fn_009ce050(c); return true;
    case 0x9ce060: fn_009ce060(c); return true;
    case 0x9ce080: fn_009ce080(c); return true;
    case 0x9ce0b0: fn_009ce0b0(c); return true;
    case 0x9ce0b5: fn_009ce0b5(c); return true;
    case 0x9ce0c0: fn_009ce0c0(c); return true;
    case 0x9ce0c5: fn_009ce0c5(c); return true;
    case 0x9ce0d0: fn_009ce0d0(c); return true;
    case 0x9ce0d5: fn_009ce0d5(c); return true;
    case 0x9ce0e0: fn_009ce0e0(c); return true;
    case 0x9ce0e5: fn_009ce0e5(c); return true;
    case 0x9ce0f0: fn_009ce0f0(c); return true;
    case 0x9ce0f5: fn_009ce0f5(c); return true;
    case 0x9ce100: fn_009ce100(c); return true;
    case 0x9ce105: fn_009ce105(c); return true;
    case 0x9ce110: fn_009ce110(c); return true;
    case 0x9ce115: fn_009ce115(c); return true;
    case 0x9ce120: fn_009ce120(c); return true;
    case 0x9ce125: fn_009ce125(c); return true;
    case 0x9ce130: fn_009ce130(c); return true;
    case 0x9ce135: fn_009ce135(c); return true;
    case 0x9ce140: fn_009ce140(c); return true;
    case 0x9ce145: fn_009ce145(c); return true;
    case 0x9ce150: fn_009ce150(c); return true;
    case 0x9ce155: fn_009ce155(c); return true;
    case 0x9ce160: fn_009ce160(c); return true;
    case 0x9ce165: fn_009ce165(c); return true;
    case 0x9ce170: fn_009ce170(c); return true;
    case 0x9ce175: fn_009ce175(c); return true;
    case 0x9ce180: fn_009ce180(c); return true;
    case 0x9ce185: fn_009ce185(c); return true;
    case 0x9ce190: fn_009ce190(c); return true;
    case 0x9ce195: fn_009ce195(c); return true;
    case 0x9ce1a0: fn_009ce1a0(c); return true;
    case 0x9ce1a5: fn_009ce1a5(c); return true;
    case 0x9ce1b0: fn_009ce1b0(c); return true;
    case 0x9ce1b5: fn_009ce1b5(c); return true;
    case 0x9ce1c0: fn_009ce1c0(c); return true;
    case 0x9ce1c5: fn_009ce1c5(c); return true;
    case 0x9ce1d0: fn_009ce1d0(c); return true;
    case 0x9ce1d5: fn_009ce1d5(c); return true;
    case 0x9ce1e0: fn_009ce1e0(c); return true;
    case 0x9ce1e5: fn_009ce1e5(c); return true;
    case 0x9ce1f0: fn_009ce1f0(c); return true;
    case 0x9ce1f5: fn_009ce1f5(c); return true;
    case 0x9ce200: fn_009ce200(c); return true;
    case 0x9ce210: fn_009ce210(c); return true;
    case 0x9ce215: fn_009ce215(c); return true;
    case 0x9ce220: fn_009ce220(c); return true;
    case 0x9ce225: fn_009ce225(c); return true;
    case 0x9ce230: fn_009ce230(c); return true;
    case 0x9ce235: fn_009ce235(c); return true;
    case 0x9ce240: fn_009ce240(c); return true;
    case 0x9ce245: fn_009ce245(c); return true;
    case 0x9ce250: fn_009ce250(c); return true;
    case 0x9ce255: fn_009ce255(c); return true;
    case 0x9ce260: fn_009ce260(c); return true;
    case 0x9ce265: fn_009ce265(c); return true;
    case 0x9ce270: fn_009ce270(c); return true;
    case 0x9ce275: fn_009ce275(c); return true;
    case 0x9ce280: fn_009ce280(c); return true;
    case 0x9ce285: fn_009ce285(c); return true;
    case 0x9ce290: fn_009ce290(c); return true;
    case 0x9ce295: fn_009ce295(c); return true;
    case 0x9ce2a0: fn_009ce2a0(c); return true;
    case 0x9ce2a5: fn_009ce2a5(c); return true;
    case 0x9ce2b0: fn_009ce2b0(c); return true;
    case 0x9ce2b5: fn_009ce2b5(c); return true;
    case 0x9ce2c0: fn_009ce2c0(c); return true;
    case 0x9ce2c5: fn_009ce2c5(c); return true;
    case 0x9ce2d0: fn_009ce2d0(c); return true;
    case 0x9ce2d5: fn_009ce2d5(c); return true;
    case 0x9ce2e0: fn_009ce2e0(c); return true;
    case 0x9ce2e5: fn_009ce2e5(c); return true;
    case 0x9ce2f0: fn_009ce2f0(c); return true;
    case 0x9ce2f5: fn_009ce2f5(c); return true;
    case 0x9ce300: fn_009ce300(c); return true;
    case 0x9ce305: fn_009ce305(c); return true;
    case 0x9ce310: fn_009ce310(c); return true;
    case 0x9ce315: fn_009ce315(c); return true;
    case 0x9ce320: fn_009ce320(c); return true;
    case 0x9ce325: fn_009ce325(c); return true;
    case 0x9ce330: fn_009ce330(c); return true;
    case 0x9ce335: fn_009ce335(c); return true;
    case 0x9ce340: fn_009ce340(c); return true;
    case 0x9ce345: fn_009ce345(c); return true;
    case 0x9ce350: fn_009ce350(c); return true;
    case 0x9ce355: fn_009ce355(c); return true;
    case 0x9ce360: fn_009ce360(c); return true;
    case 0x9ce370: fn_009ce370(c); return true;
    case 0x9ce384: fn_009ce384(c); return true;
    case 0x9ce390: fn_009ce390(c); return true;
    case 0x9ce395: fn_009ce395(c); return true;
    case 0x9ce3a0: fn_009ce3a0(c); return true;
    case 0x9ce3a5: fn_009ce3a5(c); return true;
    case 0x9ce3b0: fn_009ce3b0(c); return true;
    case 0x9ce3b5: fn_009ce3b5(c); return true;
    case 0x9ce3c0: fn_009ce3c0(c); return true;
    case 0x9ce3c5: fn_009ce3c5(c); return true;
    case 0x9ce3d0: fn_009ce3d0(c); return true;
    case 0x9ce3d5: fn_009ce3d5(c); return true;
    case 0x9ce3e0: fn_009ce3e0(c); return true;
    case 0x9ce3e5: fn_009ce3e5(c); return true;
    case 0x9ce3f0: fn_009ce3f0(c); return true;
    case 0x9ce3f5: fn_009ce3f5(c); return true;
    case 0x9ce400: fn_009ce400(c); return true;
    case 0x9ce405: fn_009ce405(c); return true;
    case 0x9ce410: fn_009ce410(c); return true;
    case 0x9ce415: fn_009ce415(c); return true;
    case 0x9ce420: fn_009ce420(c); return true;
    case 0x9ce425: fn_009ce425(c); return true;
    case 0x9ce430: fn_009ce430(c); return true;
    case 0x9ce435: fn_009ce435(c); return true;
    case 0x9ce440: fn_009ce440(c); return true;
    case 0x9ce445: fn_009ce445(c); return true;
    case 0x9ce450: fn_009ce450(c); return true;
    case 0x9ce455: fn_009ce455(c); return true;
    case 0x9ce460: fn_009ce460(c); return true;
    case 0x9ce465: fn_009ce465(c); return true;
    case 0x9ce470: fn_009ce470(c); return true;
    case 0x9ce475: fn_009ce475(c); return true;
    case 0x9ce480: fn_009ce480(c); return true;
    case 0x9ce485: fn_009ce485(c); return true;
    case 0x9ce490: fn_009ce490(c); return true;
    case 0x9ce495: fn_009ce495(c); return true;
    case 0x9ce4a0: fn_009ce4a0(c); return true;
    case 0x9ce4a5: fn_009ce4a5(c); return true;
    case 0x9ce4b0: fn_009ce4b0(c); return true;
    case 0x9ce4b5: fn_009ce4b5(c); return true;
    case 0x9ce4c0: fn_009ce4c0(c); return true;
    case 0x9ce4c5: fn_009ce4c5(c); return true;
    case 0x9ce4d0: fn_009ce4d0(c); return true;
    case 0x9ce4d5: fn_009ce4d5(c); return true;
    case 0x9ce4e0: fn_009ce4e0(c); return true;
    case 0x9ce4f0: fn_009ce4f0(c); return true;
    case 0x9ce504: fn_009ce504(c); return true;
    case 0x9ce510: fn_009ce510(c); return true;
    case 0x9ce515: fn_009ce515(c); return true;
    case 0x9ce520: fn_009ce520(c); return true;
    case 0x9ce525: fn_009ce525(c); return true;
    case 0x9ce530: fn_009ce530(c); return true;
    case 0x9ce535: fn_009ce535(c); return true;
    case 0x9ce540: fn_009ce540(c); return true;
    case 0x9ce545: fn_009ce545(c); return true;
    case 0x9ce550: fn_009ce550(c); return true;
    case 0x9ce555: fn_009ce555(c); return true;
    case 0x9ce560: fn_009ce560(c); return true;
    case 0x9ce565: fn_009ce565(c); return true;
    case 0x9ce570: fn_009ce570(c); return true;
    case 0x9ce575: fn_009ce575(c); return true;
    case 0x9ce580: fn_009ce580(c); return true;
    case 0x9ce585: fn_009ce585(c); return true;
    case 0x9ce590: fn_009ce590(c); return true;
    case 0x9ce595: fn_009ce595(c); return true;
    case 0x9ce5a0: fn_009ce5a0(c); return true;
    case 0x9ce5a5: fn_009ce5a5(c); return true;
    case 0x9ce5b0: fn_009ce5b0(c); return true;
    case 0x9ce5b5: fn_009ce5b5(c); return true;
    case 0x9ce5c0: fn_009ce5c0(c); return true;
    case 0x9ce5c5: fn_009ce5c5(c); return true;
    case 0x9ce5d0: fn_009ce5d0(c); return true;
    case 0x9ce5d5: fn_009ce5d5(c); return true;
    case 0x9ce5e0: fn_009ce5e0(c); return true;
    case 0x9ce5e5: fn_009ce5e5(c); return true;
    case 0x9ce5f0: fn_009ce5f0(c); return true;
    case 0x9ce5f5: fn_009ce5f5(c); return true;
    case 0x9ce600: fn_009ce600(c); return true;
    case 0x9ce605: fn_009ce605(c); return true;
    case 0x9ce610: fn_009ce610(c); return true;
    case 0x9ce615: fn_009ce615(c); return true;
    case 0x9ce620: fn_009ce620(c); return true;
    case 0x9ce625: fn_009ce625(c); return true;
    case 0x9ce630: fn_009ce630(c); return true;
    case 0x9ce635: fn_009ce635(c); return true;
    case 0x9ce640: fn_009ce640(c); return true;
    case 0x9ce645: fn_009ce645(c); return true;
    case 0x9ce650: fn_009ce650(c); return true;
    case 0x9ce655: fn_009ce655(c); return true;
    case 0x9ce660: fn_009ce660(c); return true;
    case 0x9ce670: fn_009ce670(c); return true;
    case 0x9ce684: fn_009ce684(c); return true;
    case 0x9ce690: fn_009ce690(c); return true;
    case 0x9ce695: fn_009ce695(c); return true;
    case 0x9ce6a0: fn_009ce6a0(c); return true;
    case 0x9ce6a5: fn_009ce6a5(c); return true;
    case 0x9ce6b0: fn_009ce6b0(c); return true;
    case 0x9ce6b5: fn_009ce6b5(c); return true;
    case 0x9ce6c0: fn_009ce6c0(c); return true;
    case 0x9ce6c5: fn_009ce6c5(c); return true;
    case 0x9ce6d0: fn_009ce6d0(c); return true;
    case 0x9ce6d5: fn_009ce6d5(c); return true;
    case 0x9ce6e0: fn_009ce6e0(c); return true;
    case 0x9ce6e5: fn_009ce6e5(c); return true;
    case 0x9ce6f0: fn_009ce6f0(c); return true;
    case 0x9ce6f5: fn_009ce6f5(c); return true;
    case 0x9ce700: fn_009ce700(c); return true;
    case 0x9ce705: fn_009ce705(c); return true;
    case 0x9ce710: fn_009ce710(c); return true;
    case 0x9ce715: fn_009ce715(c); return true;
    case 0x9ce720: fn_009ce720(c); return true;
    case 0x9ce725: fn_009ce725(c); return true;
    case 0x9ce730: fn_009ce730(c); return true;
    case 0x9ce735: fn_009ce735(c); return true;
    case 0x9ce740: fn_009ce740(c); return true;
    case 0x9ce745: fn_009ce745(c); return true;
    case 0x9ce750: fn_009ce750(c); return true;
    case 0x9ce755: fn_009ce755(c); return true;
    case 0x9ce760: fn_009ce760(c); return true;
    case 0x9ce765: fn_009ce765(c); return true;
    case 0x9ce770: fn_009ce770(c); return true;
    case 0x9ce775: fn_009ce775(c); return true;
    case 0x9ce780: fn_009ce780(c); return true;
    case 0x9ce785: fn_009ce785(c); return true;
    case 0x9ce790: fn_009ce790(c); return true;
    case 0x9ce795: fn_009ce795(c); return true;
    case 0x9ce7a0: fn_009ce7a0(c); return true;
    case 0x9ce7a5: fn_009ce7a5(c); return true;
    case 0x9ce7b0: fn_009ce7b0(c); return true;
    case 0x9ce7b5: fn_009ce7b5(c); return true;
    case 0x9ce7c0: fn_009ce7c0(c); return true;
    case 0x9ce7c5: fn_009ce7c5(c); return true;
    case 0x9ce7d0: fn_009ce7d0(c); return true;
    case 0x9ce7d5: fn_009ce7d5(c); return true;
    case 0x9ce7e0: fn_009ce7e0(c); return true;
    case 0x9ce7f0: fn_009ce7f0(c); return true;
    case 0x9ce804: fn_009ce804(c); return true;
    case 0x9ce810: fn_009ce810(c); return true;
    case 0x9ce815: fn_009ce815(c); return true;
    case 0x9ce820: fn_009ce820(c); return true;
    case 0x9ce825: fn_009ce825(c); return true;
    case 0x9ce830: fn_009ce830(c); return true;
    case 0x9ce835: fn_009ce835(c); return true;
    case 0x9ce840: fn_009ce840(c); return true;
    case 0x9ce845: fn_009ce845(c); return true;
    case 0x9ce850: fn_009ce850(c); return true;
    case 0x9ce855: fn_009ce855(c); return true;
    case 0x9ce860: fn_009ce860(c); return true;
    case 0x9ce865: fn_009ce865(c); return true;
    case 0x9ce870: fn_009ce870(c); return true;
    case 0x9ce875: fn_009ce875(c); return true;
    case 0x9ce880: fn_009ce880(c); return true;
    case 0x9ce885: fn_009ce885(c); return true;
    case 0x9ce890: fn_009ce890(c); return true;
    case 0x9ce895: fn_009ce895(c); return true;
    case 0x9ce8a0: fn_009ce8a0(c); return true;
    case 0x9ce8a5: fn_009ce8a5(c); return true;
    case 0x9ce8b0: fn_009ce8b0(c); return true;
    case 0x9ce8b5: fn_009ce8b5(c); return true;
    case 0x9ce8c0: fn_009ce8c0(c); return true;
    case 0x9ce8c5: fn_009ce8c5(c); return true;
    case 0x9ce8d0: fn_009ce8d0(c); return true;
    case 0x9ce8d5: fn_009ce8d5(c); return true;
    case 0x9ce8e0: fn_009ce8e0(c); return true;
    case 0x9ce8e5: fn_009ce8e5(c); return true;
    case 0x9ce8f0: fn_009ce8f0(c); return true;
    case 0x9ce8f5: fn_009ce8f5(c); return true;
    case 0x9ce900: fn_009ce900(c); return true;
    case 0x9ce905: fn_009ce905(c); return true;
    case 0x9ce910: fn_009ce910(c); return true;
    case 0x9ce915: fn_009ce915(c); return true;
    case 0x9ce920: fn_009ce920(c); return true;
    case 0x9ce925: fn_009ce925(c); return true;
    case 0x9ce930: fn_009ce930(c); return true;
    case 0x9ce935: fn_009ce935(c); return true;
    case 0x9ce940: fn_009ce940(c); return true;
    case 0x9ce945: fn_009ce945(c); return true;
    case 0x9ce950: fn_009ce950(c); return true;
    case 0x9ce955: fn_009ce955(c); return true;
    case 0x9ce960: fn_009ce960(c); return true;
    case 0x9ce970: fn_009ce970(c); return true;
    case 0x9ce984: fn_009ce984(c); return true;
    case 0x9ce990: fn_009ce990(c); return true;
    case 0x9ce995: fn_009ce995(c); return true;
    case 0x9ce9a0: fn_009ce9a0(c); return true;
    case 0x9ce9a5: fn_009ce9a5(c); return true;
    case 0x9ce9b0: fn_009ce9b0(c); return true;
    case 0x9ce9b5: fn_009ce9b5(c); return true;
    case 0x9ce9c0: fn_009ce9c0(c); return true;
    case 0x9ce9c5: fn_009ce9c5(c); return true;
    case 0x9ce9d0: fn_009ce9d0(c); return true;
    case 0x9ce9d5: fn_009ce9d5(c); return true;
    case 0x9ce9e0: fn_009ce9e0(c); return true;
    case 0x9ce9e5: fn_009ce9e5(c); return true;
    case 0x9ce9f0: fn_009ce9f0(c); return true;
    case 0x9ce9f5: fn_009ce9f5(c); return true;
    case 0x9cea00: fn_009cea00(c); return true;
    case 0x9cea05: fn_009cea05(c); return true;
    case 0x9cea10: fn_009cea10(c); return true;
    case 0x9cea15: fn_009cea15(c); return true;
    case 0x9cea20: fn_009cea20(c); return true;
    case 0x9cea25: fn_009cea25(c); return true;
    case 0x9cea30: fn_009cea30(c); return true;
    case 0x9cea35: fn_009cea35(c); return true;
    case 0x9cea40: fn_009cea40(c); return true;
    case 0x9cea45: fn_009cea45(c); return true;
    case 0x9cea50: fn_009cea50(c); return true;
    case 0x9cea55: fn_009cea55(c); return true;
    case 0x9cea60: fn_009cea60(c); return true;
    case 0x9cea65: fn_009cea65(c); return true;
    case 0x9cea70: fn_009cea70(c); return true;
    case 0x9cea75: fn_009cea75(c); return true;
    case 0x9cea80: fn_009cea80(c); return true;
    case 0x9cea85: fn_009cea85(c); return true;
    case 0x9cea90: fn_009cea90(c); return true;
    case 0x9cea95: fn_009cea95(c); return true;
    case 0x9ceaa0: fn_009ceaa0(c); return true;
    case 0x9ceaa5: fn_009ceaa5(c); return true;
    case 0x9ceab0: fn_009ceab0(c); return true;
    case 0x9ceab5: fn_009ceab5(c); return true;
    case 0x9ceac0: fn_009ceac0(c); return true;
    case 0x9ceac5: fn_009ceac5(c); return true;
    case 0x9cead0: fn_009cead0(c); return true;
    case 0x9cead5: fn_009cead5(c); return true;
    case 0x9ceae0: fn_009ceae0(c); return true;
    case 0x9ceaf0: fn_009ceaf0(c); return true;
    case 0x9ceb04: fn_009ceb04(c); return true;
    case 0x9ceb10: fn_009ceb10(c); return true;
    case 0x9ceb15: fn_009ceb15(c); return true;
    case 0x9ceb20: fn_009ceb20(c); return true;
    case 0x9ceb25: fn_009ceb25(c); return true;
    case 0x9ceb30: fn_009ceb30(c); return true;
    case 0x9ceb35: fn_009ceb35(c); return true;
    case 0x9ceb40: fn_009ceb40(c); return true;
    case 0x9ceb45: fn_009ceb45(c); return true;
    case 0x9ceb50: fn_009ceb50(c); return true;
    case 0x9ceb55: fn_009ceb55(c); return true;
    case 0x9ceb60: fn_009ceb60(c); return true;
    case 0x9ceb65: fn_009ceb65(c); return true;
    case 0x9ceb70: fn_009ceb70(c); return true;
    case 0x9ceb75: fn_009ceb75(c); return true;
    case 0x9ceb80: fn_009ceb80(c); return true;
    case 0x9ceb85: fn_009ceb85(c); return true;
    case 0x9ceb90: fn_009ceb90(c); return true;
    case 0x9ceb95: fn_009ceb95(c); return true;
    case 0x9ceba0: fn_009ceba0(c); return true;
    case 0x9ceba5: fn_009ceba5(c); return true;
    case 0x9cebb0: fn_009cebb0(c); return true;
    case 0x9cebb5: fn_009cebb5(c); return true;
    case 0x9cebc0: fn_009cebc0(c); return true;
    case 0x9cebc5: fn_009cebc5(c); return true;
    case 0x9cebd0: fn_009cebd0(c); return true;
    case 0x9cebd5: fn_009cebd5(c); return true;
    case 0x9cebe0: fn_009cebe0(c); return true;
    case 0x9cebe5: fn_009cebe5(c); return true;
    case 0x9cebf0: fn_009cebf0(c); return true;
    case 0x9cebf5: fn_009cebf5(c); return true;
    case 0x9cec00: fn_009cec00(c); return true;
    case 0x9cec05: fn_009cec05(c); return true;
    case 0x9cec10: fn_009cec10(c); return true;
    case 0x9cec15: fn_009cec15(c); return true;
    case 0x9cec20: fn_009cec20(c); return true;
    case 0x9cec25: fn_009cec25(c); return true;
    case 0x9cec30: fn_009cec30(c); return true;
    case 0x9cec35: fn_009cec35(c); return true;
    case 0x9cec40: fn_009cec40(c); return true;
    case 0x9cec45: fn_009cec45(c); return true;
    case 0x9cec50: fn_009cec50(c); return true;
    case 0x9cec55: fn_009cec55(c); return true;
    case 0x9cec60: fn_009cec60(c); return true;
    case 0x9cec70: fn_009cec70(c); return true;
    case 0x9cec84: fn_009cec84(c); return true;
    case 0x9cec90: fn_009cec90(c); return true;
    case 0x9cec95: fn_009cec95(c); return true;
    case 0x9ceca0: fn_009ceca0(c); return true;
    case 0x9ceca5: fn_009ceca5(c); return true;
    case 0x9cecb0: fn_009cecb0(c); return true;
    case 0x9cecb5: fn_009cecb5(c); return true;
    case 0x9cecc0: fn_009cecc0(c); return true;
    case 0x9cecc5: fn_009cecc5(c); return true;
    case 0x9cecd0: fn_009cecd0(c); return true;
    case 0x9cecd5: fn_009cecd5(c); return true;
    case 0x9cece0: fn_009cece0(c); return true;
    case 0x9cece5: fn_009cece5(c); return true;
    case 0x9cecf0: fn_009cecf0(c); return true;
    case 0x9cecf5: fn_009cecf5(c); return true;
    case 0x9ced00: fn_009ced00(c); return true;
    case 0x9ced05: fn_009ced05(c); return true;
    case 0x9ced10: fn_009ced10(c); return true;
    case 0x9ced15: fn_009ced15(c); return true;
    case 0x9ced20: fn_009ced20(c); return true;
    case 0x9ced25: fn_009ced25(c); return true;
    case 0x9ced30: fn_009ced30(c); return true;
    case 0x9ced35: fn_009ced35(c); return true;
    case 0x9ced40: fn_009ced40(c); return true;
    case 0x9ced45: fn_009ced45(c); return true;
    case 0x9ced50: fn_009ced50(c); return true;
    case 0x9ced55: fn_009ced55(c); return true;
    case 0x9ced60: fn_009ced60(c); return true;
    case 0x9ced65: fn_009ced65(c); return true;
    case 0x9ced70: fn_009ced70(c); return true;
    case 0x9ced75: fn_009ced75(c); return true;
    case 0x9ced80: fn_009ced80(c); return true;
    case 0x9ced85: fn_009ced85(c); return true;
    case 0x9ced90: fn_009ced90(c); return true;
    case 0x9ced95: fn_009ced95(c); return true;
    case 0x9ceda0: fn_009ceda0(c); return true;
    case 0x9ceda5: fn_009ceda5(c); return true;
    case 0x9cedb0: fn_009cedb0(c); return true;
    case 0x9cedb5: fn_009cedb5(c); return true;
    case 0x9cedc0: fn_009cedc0(c); return true;
    case 0x9cedc5: fn_009cedc5(c); return true;
    case 0x9cedd0: fn_009cedd0(c); return true;
    case 0x9cedd5: fn_009cedd5(c); return true;
    case 0x9cede0: fn_009cede0(c); return true;
    case 0x9cedf0: fn_009cedf0(c); return true;
    case 0x9cee04: fn_009cee04(c); return true;
    case 0x9cee10: fn_009cee10(c); return true;
    case 0x9cee15: fn_009cee15(c); return true;
    case 0x9cee20: fn_009cee20(c); return true;
    case 0x9cee25: fn_009cee25(c); return true;
    case 0x9cee30: fn_009cee30(c); return true;
    case 0x9cee35: fn_009cee35(c); return true;
    case 0x9cee40: fn_009cee40(c); return true;
    case 0x9cee45: fn_009cee45(c); return true;
    case 0x9cee50: fn_009cee50(c); return true;
    case 0x9cee55: fn_009cee55(c); return true;
    case 0x9cee60: fn_009cee60(c); return true;
    case 0x9cee65: fn_009cee65(c); return true;
    case 0x9cee70: fn_009cee70(c); return true;
    case 0x9cee75: fn_009cee75(c); return true;
    case 0x9cee80: fn_009cee80(c); return true;
    case 0x9cee85: fn_009cee85(c); return true;
    case 0x9cee90: fn_009cee90(c); return true;
    case 0x9cee95: fn_009cee95(c); return true;
    case 0x9ceea0: fn_009ceea0(c); return true;
    case 0x9ceea5: fn_009ceea5(c); return true;
    case 0x9ceeb0: fn_009ceeb0(c); return true;
    case 0x9ceeb5: fn_009ceeb5(c); return true;
    case 0x9ceec0: fn_009ceec0(c); return true;
    case 0x9ceec5: fn_009ceec5(c); return true;
    case 0x9ceed0: fn_009ceed0(c); return true;
    case 0x9ceed5: fn_009ceed5(c); return true;
    case 0x9ceee0: fn_009ceee0(c); return true;
    case 0x9ceee5: fn_009ceee5(c); return true;
    case 0x9ceef0: fn_009ceef0(c); return true;
    case 0x9ceef5: fn_009ceef5(c); return true;
    case 0x9cef00: fn_009cef00(c); return true;
    case 0x9cef05: fn_009cef05(c); return true;
    case 0x9cef10: fn_009cef10(c); return true;
    case 0x9cef15: fn_009cef15(c); return true;
    case 0x9cef20: fn_009cef20(c); return true;
    case 0x9cef25: fn_009cef25(c); return true;
    case 0x9cef30: fn_009cef30(c); return true;
    case 0x9cef35: fn_009cef35(c); return true;
    case 0x9cef40: fn_009cef40(c); return true;
    case 0x9cef45: fn_009cef45(c); return true;
    case 0x9cef50: fn_009cef50(c); return true;
    case 0x9cef55: fn_009cef55(c); return true;
    case 0x9cef60: fn_009cef60(c); return true;
    case 0x9cef70: fn_009cef70(c); return true;
    case 0x9cef84: fn_009cef84(c); return true;
    case 0x9cef90: fn_009cef90(c); return true;
    case 0x9cef95: fn_009cef95(c); return true;
    case 0x9cefa0: fn_009cefa0(c); return true;
    case 0x9cefa5: fn_009cefa5(c); return true;
    case 0x9cefb0: fn_009cefb0(c); return true;
    case 0x9cefb5: fn_009cefb5(c); return true;
    case 0x9cefc0: fn_009cefc0(c); return true;
    case 0x9cefc5: fn_009cefc5(c); return true;
    case 0x9cefd0: fn_009cefd0(c); return true;
    case 0x9cefd5: fn_009cefd5(c); return true;
    case 0x9cefe0: fn_009cefe0(c); return true;
    case 0x9cefe5: fn_009cefe5(c); return true;
    case 0x9ceff0: fn_009ceff0(c); return true;
    case 0x9ceff5: fn_009ceff5(c); return true;
    case 0x9cf000: fn_009cf000(c); return true;
    case 0x9cf005: fn_009cf005(c); return true;
    case 0x9cf010: fn_009cf010(c); return true;
    case 0x9cf015: fn_009cf015(c); return true;
    case 0x9cf020: fn_009cf020(c); return true;
    case 0x9cf025: fn_009cf025(c); return true;
    case 0x9cf030: fn_009cf030(c); return true;
    case 0x9cf035: fn_009cf035(c); return true;
    case 0x9cf040: fn_009cf040(c); return true;
    case 0x9cf045: fn_009cf045(c); return true;
    case 0x9cf050: fn_009cf050(c); return true;
    case 0x9cf055: fn_009cf055(c); return true;
    case 0x9cf060: fn_009cf060(c); return true;
    case 0x9cf065: fn_009cf065(c); return true;
    case 0x9cf070: fn_009cf070(c); return true;
    case 0x9cf075: fn_009cf075(c); return true;
    case 0x9cf080: fn_009cf080(c); return true;
    case 0x9cf085: fn_009cf085(c); return true;
    case 0x9cf090: fn_009cf090(c); return true;
    case 0x9cf095: fn_009cf095(c); return true;
    case 0x9cf0a0: fn_009cf0a0(c); return true;
    case 0x9cf0a5: fn_009cf0a5(c); return true;
    case 0x9cf0b0: fn_009cf0b0(c); return true;
    case 0x9cf0b5: fn_009cf0b5(c); return true;
    case 0x9cf0c0: fn_009cf0c0(c); return true;
    case 0x9cf0c5: fn_009cf0c5(c); return true;
    case 0x9cf0d0: fn_009cf0d0(c); return true;
    case 0x9cf0d5: fn_009cf0d5(c); return true;
    case 0x9cf0e0: fn_009cf0e0(c); return true;
    case 0x9cf0f0: fn_009cf0f0(c); return true;
    case 0x9cf104: fn_009cf104(c); return true;
    case 0x9cf110: fn_009cf110(c); return true;
    case 0x9cf115: fn_009cf115(c); return true;
    case 0x9cf120: fn_009cf120(c); return true;
    case 0x9cf125: fn_009cf125(c); return true;
    case 0x9cf130: fn_009cf130(c); return true;
    case 0x9cf135: fn_009cf135(c); return true;
    case 0x9cf140: fn_009cf140(c); return true;
    case 0x9cf145: fn_009cf145(c); return true;
    case 0x9cf150: fn_009cf150(c); return true;
    case 0x9cf155: fn_009cf155(c); return true;
    case 0x9cf160: fn_009cf160(c); return true;
    case 0x9cf165: fn_009cf165(c); return true;
    case 0x9cf170: fn_009cf170(c); return true;
    case 0x9cf175: fn_009cf175(c); return true;
    case 0x9cf180: fn_009cf180(c); return true;
    case 0x9cf185: fn_009cf185(c); return true;
    case 0x9cf190: fn_009cf190(c); return true;
    case 0x9cf195: fn_009cf195(c); return true;
    case 0x9cf1a0: fn_009cf1a0(c); return true;
    case 0x9cf1a5: fn_009cf1a5(c); return true;
    case 0x9cf1b0: fn_009cf1b0(c); return true;
    case 0x9cf1b5: fn_009cf1b5(c); return true;
    case 0x9cf1c0: fn_009cf1c0(c); return true;
    case 0x9cf1c5: fn_009cf1c5(c); return true;
    case 0x9cf1d0: fn_009cf1d0(c); return true;
    case 0x9cf1d5: fn_009cf1d5(c); return true;
    case 0x9cf1e0: fn_009cf1e0(c); return true;
    case 0x9cf1e5: fn_009cf1e5(c); return true;
    case 0x9cf1f0: fn_009cf1f0(c); return true;
    case 0x9cf1f5: fn_009cf1f5(c); return true;
    case 0x9cf200: fn_009cf200(c); return true;
    case 0x9cf205: fn_009cf205(c); return true;
    case 0x9cf210: fn_009cf210(c); return true;
    case 0x9cf215: fn_009cf215(c); return true;
    case 0x9cf220: fn_009cf220(c); return true;
    case 0x9cf225: fn_009cf225(c); return true;
    case 0x9cf230: fn_009cf230(c); return true;
    case 0x9cf235: fn_009cf235(c); return true;
    case 0x9cf240: fn_009cf240(c); return true;
    case 0x9cf245: fn_009cf245(c); return true;
    case 0x9cf250: fn_009cf250(c); return true;
    case 0x9cf255: fn_009cf255(c); return true;
    case 0x9cf260: fn_009cf260(c); return true;
    case 0x9cf270: fn_009cf270(c); return true;
    case 0x9cf284: fn_009cf284(c); return true;
    case 0x9cf290: fn_009cf290(c); return true;
    case 0x9cf295: fn_009cf295(c); return true;
    case 0x9cf2a0: fn_009cf2a0(c); return true;
    case 0x9cf2a5: fn_009cf2a5(c); return true;
    case 0x9cf2b0: fn_009cf2b0(c); return true;
    case 0x9cf2b5: fn_009cf2b5(c); return true;
    case 0x9cf2c0: fn_009cf2c0(c); return true;
    case 0x9cf2c5: fn_009cf2c5(c); return true;
    case 0x9cf2d0: fn_009cf2d0(c); return true;
    case 0x9cf2d5: fn_009cf2d5(c); return true;
    case 0x9cf2e0: fn_009cf2e0(c); return true;
    case 0x9cf2e5: fn_009cf2e5(c); return true;
    case 0x9cf2f0: fn_009cf2f0(c); return true;
    case 0x9cf2f5: fn_009cf2f5(c); return true;
    case 0x9cf300: fn_009cf300(c); return true;
    case 0x9cf305: fn_009cf305(c); return true;
    case 0x9cf310: fn_009cf310(c); return true;
    case 0x9cf315: fn_009cf315(c); return true;
    case 0x9cf320: fn_009cf320(c); return true;
    case 0x9cf325: fn_009cf325(c); return true;
    case 0x9cf330: fn_009cf330(c); return true;
    case 0x9cf335: fn_009cf335(c); return true;
    case 0x9cf340: fn_009cf340(c); return true;
    case 0x9cf345: fn_009cf345(c); return true;
    case 0x9cf350: fn_009cf350(c); return true;
    case 0x9cf355: fn_009cf355(c); return true;
    case 0x9cf360: fn_009cf360(c); return true;
    case 0x9cf365: fn_009cf365(c); return true;
    case 0x9cf370: fn_009cf370(c); return true;
    case 0x9cf375: fn_009cf375(c); return true;
    case 0x9cf380: fn_009cf380(c); return true;
    case 0x9cf385: fn_009cf385(c); return true;
    case 0x9cf390: fn_009cf390(c); return true;
    case 0x9cf395: fn_009cf395(c); return true;
    case 0x9cf3a0: fn_009cf3a0(c); return true;
    case 0x9cf3a5: fn_009cf3a5(c); return true;
    case 0x9cf3b0: fn_009cf3b0(c); return true;
    case 0x9cf3b5: fn_009cf3b5(c); return true;
    case 0x9cf3c0: fn_009cf3c0(c); return true;
    case 0x9cf3c5: fn_009cf3c5(c); return true;
    case 0x9cf3d0: fn_009cf3d0(c); return true;
    case 0x9cf3d5: fn_009cf3d5(c); return true;
    case 0x9cf3e0: fn_009cf3e0(c); return true;
    case 0x9cf3f0: fn_009cf3f0(c); return true;
    case 0x9cf404: fn_009cf404(c); return true;
    case 0x9cf410: fn_009cf410(c); return true;
    case 0x9cf415: fn_009cf415(c); return true;
    case 0x9cf420: fn_009cf420(c); return true;
    case 0x9cf425: fn_009cf425(c); return true;
    case 0x9cf430: fn_009cf430(c); return true;
    case 0x9cf435: fn_009cf435(c); return true;
    case 0x9cf440: fn_009cf440(c); return true;
    case 0x9cf445: fn_009cf445(c); return true;
    case 0x9cf450: fn_009cf450(c); return true;
    case 0x9cf455: fn_009cf455(c); return true;
    case 0x9cf460: fn_009cf460(c); return true;
    case 0x9cf465: fn_009cf465(c); return true;
    case 0x9cf470: fn_009cf470(c); return true;
    case 0x9cf475: fn_009cf475(c); return true;
    case 0x9cf480: fn_009cf480(c); return true;
    case 0x9cf485: fn_009cf485(c); return true;
    case 0x9cf490: fn_009cf490(c); return true;
    case 0x9cf495: fn_009cf495(c); return true;
    case 0x9cf4a0: fn_009cf4a0(c); return true;
    case 0x9cf4a5: fn_009cf4a5(c); return true;
    case 0x9cf4b0: fn_009cf4b0(c); return true;
    case 0x9cf4b5: fn_009cf4b5(c); return true;
    case 0x9cf4c0: fn_009cf4c0(c); return true;
    case 0x9cf4c5: fn_009cf4c5(c); return true;
    case 0x9cf4d0: fn_009cf4d0(c); return true;
    case 0x9cf4d5: fn_009cf4d5(c); return true;
    case 0x9cf4e0: fn_009cf4e0(c); return true;
    case 0x9cf4e5: fn_009cf4e5(c); return true;
    case 0x9cf4f0: fn_009cf4f0(c); return true;
    case 0x9cf4f5: fn_009cf4f5(c); return true;
    case 0x9cf500: fn_009cf500(c); return true;
    case 0x9cf505: fn_009cf505(c); return true;
    case 0x9cf510: fn_009cf510(c); return true;
    case 0x9cf515: fn_009cf515(c); return true;
    case 0x9cf520: fn_009cf520(c); return true;
    case 0x9cf525: fn_009cf525(c); return true;
    case 0x9cf530: fn_009cf530(c); return true;
    case 0x9cf535: fn_009cf535(c); return true;
    case 0x9cf540: fn_009cf540(c); return true;
    case 0x9cf545: fn_009cf545(c); return true;
    case 0x9cf550: fn_009cf550(c); return true;
    case 0x9cf555: fn_009cf555(c); return true;
    case 0x9cf560: fn_009cf560(c); return true;
    case 0x9cf570: fn_009cf570(c); return true;
    case 0x9cf584: fn_009cf584(c); return true;
    case 0x9cf590: fn_009cf590(c); return true;
    case 0x9cf595: fn_009cf595(c); return true;
    case 0x9cf5a0: fn_009cf5a0(c); return true;
    case 0x9cf5a5: fn_009cf5a5(c); return true;
    case 0x9cf5b0: fn_009cf5b0(c); return true;
    case 0x9cf5b5: fn_009cf5b5(c); return true;
    case 0x9cf5c0: fn_009cf5c0(c); return true;
    case 0x9cf5c5: fn_009cf5c5(c); return true;
    case 0x9cf5d0: fn_009cf5d0(c); return true;
    case 0x9cf5d5: fn_009cf5d5(c); return true;
    case 0x9cf5e0: fn_009cf5e0(c); return true;
    case 0x9cf5e5: fn_009cf5e5(c); return true;
    case 0x9cf5f0: fn_009cf5f0(c); return true;
    case 0x9cf5f5: fn_009cf5f5(c); return true;
    case 0x9cf600: fn_009cf600(c); return true;
    case 0x9cf605: fn_009cf605(c); return true;
    case 0x9cf610: fn_009cf610(c); return true;
    case 0x9cf615: fn_009cf615(c); return true;
    case 0x9cf620: fn_009cf620(c); return true;
    case 0x9cf625: fn_009cf625(c); return true;
    case 0x9cf630: fn_009cf630(c); return true;
    case 0x9cf635: fn_009cf635(c); return true;
    case 0x9cf640: fn_009cf640(c); return true;
    case 0x9cf645: fn_009cf645(c); return true;
    case 0x9cf650: fn_009cf650(c); return true;
    case 0x9cf655: fn_009cf655(c); return true;
    case 0x9cf660: fn_009cf660(c); return true;
    case 0x9cf665: fn_009cf665(c); return true;
    case 0x9cf670: fn_009cf670(c); return true;
    case 0x9cf675: fn_009cf675(c); return true;
    case 0x9cf680: fn_009cf680(c); return true;
    case 0x9cf685: fn_009cf685(c); return true;
    case 0x9cf690: fn_009cf690(c); return true;
    case 0x9cf695: fn_009cf695(c); return true;
    case 0x9cf6a0: fn_009cf6a0(c); return true;
    case 0x9cf6a5: fn_009cf6a5(c); return true;
    case 0x9cf6b0: fn_009cf6b0(c); return true;
    case 0x9cf6b5: fn_009cf6b5(c); return true;
    case 0x9cf6c0: fn_009cf6c0(c); return true;
    case 0x9cf6c5: fn_009cf6c5(c); return true;
    case 0x9cf6d0: fn_009cf6d0(c); return true;
    case 0x9cf6d5: fn_009cf6d5(c); return true;
    case 0x9cf6e0: fn_009cf6e0(c); return true;
    case 0x9cf6f0: fn_009cf6f0(c); return true;
    case 0x9cf704: fn_009cf704(c); return true;
    case 0x9cf710: fn_009cf710(c); return true;
    case 0x9cf715: fn_009cf715(c); return true;
    case 0x9cf720: fn_009cf720(c); return true;
    case 0x9cf725: fn_009cf725(c); return true;
    case 0x9cf730: fn_009cf730(c); return true;
    case 0x9cf735: fn_009cf735(c); return true;
    case 0x9cf740: fn_009cf740(c); return true;
    case 0x9cf745: fn_009cf745(c); return true;
    case 0x9cf750: fn_009cf750(c); return true;
    case 0x9cf755: fn_009cf755(c); return true;
    case 0x9cf760: fn_009cf760(c); return true;
    case 0x9cf765: fn_009cf765(c); return true;
    case 0x9cf770: fn_009cf770(c); return true;
    case 0x9cf775: fn_009cf775(c); return true;
    case 0x9cf780: fn_009cf780(c); return true;
    case 0x9cf785: fn_009cf785(c); return true;
    case 0x9cf790: fn_009cf790(c); return true;
    case 0x9cf795: fn_009cf795(c); return true;
    case 0x9cf7a0: fn_009cf7a0(c); return true;
    case 0x9cf7a5: fn_009cf7a5(c); return true;
    case 0x9cf7b0: fn_009cf7b0(c); return true;
    case 0x9cf7b5: fn_009cf7b5(c); return true;
    case 0x9cf7c0: fn_009cf7c0(c); return true;
    case 0x9cf7c5: fn_009cf7c5(c); return true;
    case 0x9cf7d0: fn_009cf7d0(c); return true;
    case 0x9cf7d5: fn_009cf7d5(c); return true;
    case 0x9cf7e0: fn_009cf7e0(c); return true;
    case 0x9cf7e5: fn_009cf7e5(c); return true;
    case 0x9cf7f0: fn_009cf7f0(c); return true;
    case 0x9cf7f5: fn_009cf7f5(c); return true;
    case 0x9cf800: fn_009cf800(c); return true;
    case 0x9cf805: fn_009cf805(c); return true;
    case 0x9cf810: fn_009cf810(c); return true;
    case 0x9cf815: fn_009cf815(c); return true;
    case 0x9cf820: fn_009cf820(c); return true;
    case 0x9cf825: fn_009cf825(c); return true;
    case 0x9cf830: fn_009cf830(c); return true;
    case 0x9cf835: fn_009cf835(c); return true;
    case 0x9cf840: fn_009cf840(c); return true;
    case 0x9cf845: fn_009cf845(c); return true;
    case 0x9cf850: fn_009cf850(c); return true;
    case 0x9cf855: fn_009cf855(c); return true;
    case 0x9cf860: fn_009cf860(c); return true;
    case 0x9cf870: fn_009cf870(c); return true;
    case 0x9cf884: fn_009cf884(c); return true;
    case 0x9cf890: fn_009cf890(c); return true;
    case 0x9cf895: fn_009cf895(c); return true;
    case 0x9cf8a0: fn_009cf8a0(c); return true;
    case 0x9cf8a5: fn_009cf8a5(c); return true;
    case 0x9cf8b0: fn_009cf8b0(c); return true;
    case 0x9cf8b5: fn_009cf8b5(c); return true;
    case 0x9cf8c0: fn_009cf8c0(c); return true;
    case 0x9cf8c5: fn_009cf8c5(c); return true;
    case 0x9cf8d0: fn_009cf8d0(c); return true;
    case 0x9cf8d5: fn_009cf8d5(c); return true;
    case 0x9cf8e0: fn_009cf8e0(c); return true;
    case 0x9cf8e5: fn_009cf8e5(c); return true;
    case 0x9cf8f0: fn_009cf8f0(c); return true;
    case 0x9cf8f5: fn_009cf8f5(c); return true;
    case 0x9cf900: fn_009cf900(c); return true;
    case 0x9cf905: fn_009cf905(c); return true;
    case 0x9cf910: fn_009cf910(c); return true;
    case 0x9cf915: fn_009cf915(c); return true;
    case 0x9cf920: fn_009cf920(c); return true;
    case 0x9cf925: fn_009cf925(c); return true;
    case 0x9cf930: fn_009cf930(c); return true;
    case 0x9cf935: fn_009cf935(c); return true;
    case 0x9cf940: fn_009cf940(c); return true;
    case 0x9cf945: fn_009cf945(c); return true;
    case 0x9cf950: fn_009cf950(c); return true;
    case 0x9cf955: fn_009cf955(c); return true;
    case 0x9cf960: fn_009cf960(c); return true;
    case 0x9cf965: fn_009cf965(c); return true;
    case 0x9cf970: fn_009cf970(c); return true;
    case 0x9cf975: fn_009cf975(c); return true;
    case 0x9cf980: fn_009cf980(c); return true;
    case 0x9cf985: fn_009cf985(c); return true;
    case 0x9cf990: fn_009cf990(c); return true;
    case 0x9cf995: fn_009cf995(c); return true;
    case 0x9cf9a0: fn_009cf9a0(c); return true;
    case 0x9cf9a5: fn_009cf9a5(c); return true;
    case 0x9cf9b0: fn_009cf9b0(c); return true;
    case 0x9cf9b5: fn_009cf9b5(c); return true;
    case 0x9cf9c0: fn_009cf9c0(c); return true;
    case 0x9cf9c5: fn_009cf9c5(c); return true;
    case 0x9cf9d0: fn_009cf9d0(c); return true;
    case 0x9cf9d5: fn_009cf9d5(c); return true;
    case 0x9cf9e0: fn_009cf9e0(c); return true;
    case 0x9cf9f0: fn_009cf9f0(c); return true;
    case 0x9cfa04: fn_009cfa04(c); return true;
    case 0x9cfa10: fn_009cfa10(c); return true;
    case 0x9cfa15: fn_009cfa15(c); return true;
    case 0x9cfa20: fn_009cfa20(c); return true;
    case 0x9cfa25: fn_009cfa25(c); return true;
    case 0x9cfa30: fn_009cfa30(c); return true;
    case 0x9cfa35: fn_009cfa35(c); return true;
    case 0x9cfa40: fn_009cfa40(c); return true;
    case 0x9cfa45: fn_009cfa45(c); return true;
    case 0x9cfa50: fn_009cfa50(c); return true;
    case 0x9cfa55: fn_009cfa55(c); return true;
    case 0x9cfa60: fn_009cfa60(c); return true;
    case 0x9cfa65: fn_009cfa65(c); return true;
    case 0x9cfa70: fn_009cfa70(c); return true;
    case 0x9cfa75: fn_009cfa75(c); return true;
    case 0x9cfa80: fn_009cfa80(c); return true;
    case 0x9cfa85: fn_009cfa85(c); return true;
    case 0x9cfa90: fn_009cfa90(c); return true;
    case 0x9cfa95: fn_009cfa95(c); return true;
    case 0x9cfaa0: fn_009cfaa0(c); return true;
    case 0x9cfaa5: fn_009cfaa5(c); return true;
    case 0x9cfab0: fn_009cfab0(c); return true;
    case 0x9cfab5: fn_009cfab5(c); return true;
    case 0x9cfac0: fn_009cfac0(c); return true;
    case 0x9cfac5: fn_009cfac5(c); return true;
    case 0x9cfad0: fn_009cfad0(c); return true;
    case 0x9cfad5: fn_009cfad5(c); return true;
    case 0x9cfae0: fn_009cfae0(c); return true;
    case 0x9cfae5: fn_009cfae5(c); return true;
    case 0x9cfaf0: fn_009cfaf0(c); return true;
    case 0x9cfaf5: fn_009cfaf5(c); return true;
    case 0x9cfb00: fn_009cfb00(c); return true;
    case 0x9cfb05: fn_009cfb05(c); return true;
    case 0x9cfb10: fn_009cfb10(c); return true;
    case 0x9cfb15: fn_009cfb15(c); return true;
    case 0x9cfb20: fn_009cfb20(c); return true;
    case 0x9cfb25: fn_009cfb25(c); return true;
    case 0x9cfb30: fn_009cfb30(c); return true;
    case 0x9cfb35: fn_009cfb35(c); return true;
    case 0x9cfb40: fn_009cfb40(c); return true;
    case 0x9cfb45: fn_009cfb45(c); return true;
    case 0x9cfb50: fn_009cfb50(c); return true;
    case 0x9cfb55: fn_009cfb55(c); return true;
    case 0x9cfb60: fn_009cfb60(c); return true;
    case 0x9cfb70: fn_009cfb70(c); return true;
    case 0x9cfb84: fn_009cfb84(c); return true;
    case 0x9cfb90: fn_009cfb90(c); return true;
    case 0x9cfb95: fn_009cfb95(c); return true;
    case 0x9cfba0: fn_009cfba0(c); return true;
    case 0x9cfba5: fn_009cfba5(c); return true;
    case 0x9cfbb0: fn_009cfbb0(c); return true;
    case 0x9cfbb5: fn_009cfbb5(c); return true;
    case 0x9cfbc0: fn_009cfbc0(c); return true;
    case 0x9cfbc5: fn_009cfbc5(c); return true;
    case 0x9cfbd0: fn_009cfbd0(c); return true;
    case 0x9cfbd5: fn_009cfbd5(c); return true;
    case 0x9cfbe0: fn_009cfbe0(c); return true;
    case 0x9cfbe5: fn_009cfbe5(c); return true;
    case 0x9cfbf0: fn_009cfbf0(c); return true;
    case 0x9cfbf5: fn_009cfbf5(c); return true;
    case 0x9cfc00: fn_009cfc00(c); return true;
    case 0x9cfc05: fn_009cfc05(c); return true;
    case 0x9cfc10: fn_009cfc10(c); return true;
    case 0x9cfc15: fn_009cfc15(c); return true;
    case 0x9cfc20: fn_009cfc20(c); return true;
    case 0x9cfc25: fn_009cfc25(c); return true;
    case 0x9cfc30: fn_009cfc30(c); return true;
    case 0x9cfc35: fn_009cfc35(c); return true;
    case 0x9cfc40: fn_009cfc40(c); return true;
    case 0x9cfc45: fn_009cfc45(c); return true;
    case 0x9cfc50: fn_009cfc50(c); return true;
    case 0x9cfc55: fn_009cfc55(c); return true;
    case 0x9cfc60: fn_009cfc60(c); return true;
    case 0x9cfc65: fn_009cfc65(c); return true;
    case 0x9cfc70: fn_009cfc70(c); return true;
    case 0x9cfc75: fn_009cfc75(c); return true;
    case 0x9cfc80: fn_009cfc80(c); return true;
    case 0x9cfc85: fn_009cfc85(c); return true;
    case 0x9cfc90: fn_009cfc90(c); return true;
    case 0x9cfc95: fn_009cfc95(c); return true;
    case 0x9cfca0: fn_009cfca0(c); return true;
    case 0x9cfca5: fn_009cfca5(c); return true;
    case 0x9cfcb0: fn_009cfcb0(c); return true;
    case 0x9cfcb5: fn_009cfcb5(c); return true;
    case 0x9cfcc0: fn_009cfcc0(c); return true;
    case 0x9cfcc5: fn_009cfcc5(c); return true;
    case 0x9cfcd0: fn_009cfcd0(c); return true;
    case 0x9cfcd5: fn_009cfcd5(c); return true;
    case 0x9cfce0: fn_009cfce0(c); return true;
    case 0x9cfcf0: fn_009cfcf0(c); return true;
    case 0x9cfd04: fn_009cfd04(c); return true;
    case 0x9cfd10: fn_009cfd10(c); return true;
    case 0x9cfd15: fn_009cfd15(c); return true;
    case 0x9cfd20: fn_009cfd20(c); return true;
    case 0x9cfd25: fn_009cfd25(c); return true;
    case 0x9cfd30: fn_009cfd30(c); return true;
    case 0x9cfd35: fn_009cfd35(c); return true;
    case 0x9cfd40: fn_009cfd40(c); return true;
    case 0x9cfd45: fn_009cfd45(c); return true;
    case 0x9cfd50: fn_009cfd50(c); return true;
    case 0x9cfd55: fn_009cfd55(c); return true;
    case 0x9cfd60: fn_009cfd60(c); return true;
    case 0x9cfd65: fn_009cfd65(c); return true;
    case 0x9cfd70: fn_009cfd70(c); return true;
    case 0x9cfd75: fn_009cfd75(c); return true;
    case 0x9cfd80: fn_009cfd80(c); return true;
    case 0x9cfd85: fn_009cfd85(c); return true;
    case 0x9cfd90: fn_009cfd90(c); return true;
    case 0x9cfd95: fn_009cfd95(c); return true;
    case 0x9cfda0: fn_009cfda0(c); return true;
    case 0x9cfda5: fn_009cfda5(c); return true;
    case 0x9cfdb0: fn_009cfdb0(c); return true;
    case 0x9cfdb5: fn_009cfdb5(c); return true;
    case 0x9cfdc0: fn_009cfdc0(c); return true;
    case 0x9cfdc5: fn_009cfdc5(c); return true;
    case 0x9cfdd0: fn_009cfdd0(c); return true;
    case 0x9cfdd5: fn_009cfdd5(c); return true;
    case 0x9cfde0: fn_009cfde0(c); return true;
    case 0x9cfde5: fn_009cfde5(c); return true;
    case 0x9cfdf0: fn_009cfdf0(c); return true;
    case 0x9cfdf5: fn_009cfdf5(c); return true;
    case 0x9cfe00: fn_009cfe00(c); return true;
    case 0x9cfe05: fn_009cfe05(c); return true;
    case 0x9cfe10: fn_009cfe10(c); return true;
    case 0x9cfe15: fn_009cfe15(c); return true;
    case 0x9cfe20: fn_009cfe20(c); return true;
    case 0x9cfe25: fn_009cfe25(c); return true;
    case 0x9cfe30: fn_009cfe30(c); return true;
    case 0x9cfe35: fn_009cfe35(c); return true;
    case 0x9cfe40: fn_009cfe40(c); return true;
    case 0x9cfe45: fn_009cfe45(c); return true;
    case 0x9cfe50: fn_009cfe50(c); return true;
    case 0x9cfe55: fn_009cfe55(c); return true;
    case 0x9cfe60: fn_009cfe60(c); return true;
    case 0x9cfe70: fn_009cfe70(c); return true;
    case 0x9cfe84: fn_009cfe84(c); return true;
    case 0x9cfe90: fn_009cfe90(c); return true;
    case 0x9cfe95: fn_009cfe95(c); return true;
    case 0x9cfea0: fn_009cfea0(c); return true;
    case 0x9cfea5: fn_009cfea5(c); return true;
    case 0x9cfeb0: fn_009cfeb0(c); return true;
    case 0x9cfeb5: fn_009cfeb5(c); return true;
    case 0x9cfec0: fn_009cfec0(c); return true;
    case 0x9cfec5: fn_009cfec5(c); return true;
    case 0x9cfed0: fn_009cfed0(c); return true;
    case 0x9cfed5: fn_009cfed5(c); return true;
    case 0x9cfee0: fn_009cfee0(c); return true;
    case 0x9cfee5: fn_009cfee5(c); return true;
    case 0x9cfef0: fn_009cfef0(c); return true;
    case 0x9cfef5: fn_009cfef5(c); return true;
    case 0x9cff00: fn_009cff00(c); return true;
    case 0x9cff05: fn_009cff05(c); return true;
    case 0x9cff10: fn_009cff10(c); return true;
    case 0x9cff15: fn_009cff15(c); return true;
    case 0x9cff20: fn_009cff20(c); return true;
    case 0x9cff25: fn_009cff25(c); return true;
    case 0x9cff30: fn_009cff30(c); return true;
    case 0x9cff35: fn_009cff35(c); return true;
    case 0x9cff40: fn_009cff40(c); return true;
    case 0x9cff45: fn_009cff45(c); return true;
    case 0x9cff50: fn_009cff50(c); return true;
    case 0x9cff55: fn_009cff55(c); return true;
    case 0x9cff60: fn_009cff60(c); return true;
    case 0x9cff65: fn_009cff65(c); return true;
    case 0x9cff70: fn_009cff70(c); return true;
    case 0x9cff75: fn_009cff75(c); return true;
    case 0x9cff80: fn_009cff80(c); return true;
    case 0x9cff85: fn_009cff85(c); return true;
    case 0x9cff90: fn_009cff90(c); return true;
    case 0x9cff95: fn_009cff95(c); return true;
    case 0x9cffa0: fn_009cffa0(c); return true;
    case 0x9cffa5: fn_009cffa5(c); return true;
    case 0x9cffb0: fn_009cffb0(c); return true;
    case 0x9cffb5: fn_009cffb5(c); return true;
    case 0x9cffc0: fn_009cffc0(c); return true;
    case 0x9cffc5: fn_009cffc5(c); return true;
    case 0x9cffd0: fn_009cffd0(c); return true;
    case 0x9cffd5: fn_009cffd5(c); return true;
    case 0x9cffe0: fn_009cffe0(c); return true;
    case 0x9cfff0: fn_009cfff0(c); return true;
    default: return false;
    }
}
