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
__attribute__((noinline)) void fn_009be620(X86 *RECOMP_CTX c) {
    {   /* 009be620 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9be625u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9be620u; recomp_jump(c, 0x9be625u); return;
}
__attribute__((noinline)) void fn_009be625(X86 *RECOMP_CTX c) {
    wr32(0xae39e4u, (uint32_t)(c->r[0]));  /* 009be625 MOV dword ptr [0xae39e4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009be62a RET */
}
__attribute__((noinline)) void fn_009be630(X86 *RECOMP_CTX c) {
    {   /* 009be630 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9be635u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9be630u; recomp_jump(c, 0x9be635u); return;
}
__attribute__((noinline)) void fn_009be635(X86 *RECOMP_CTX c) {
    wr32(0xae39d0u, (uint32_t)(c->r[0]));  /* 009be635 MOV dword ptr [0xae39d0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009be63a RET */
}
__attribute__((noinline)) void fn_009be640(X86 *RECOMP_CTX c) {
    {   /* 009be640 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9be645u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9be640u; recomp_jump(c, 0x9be645u); return;
}
__attribute__((noinline)) void fn_009be645(X86 *RECOMP_CTX c) {
    wr32(0xae39f8u, (uint32_t)(c->r[0]));  /* 009be645 MOV dword ptr [0xae39f8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009be64a RET */
}
__attribute__((noinline)) void fn_009be650(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae3a00u;  /* 009be650 MOV ECX,0xae3a00 */
    c->eip = 0x9be655u; recomp_jump(c, 0x6f0c20u); return;  /* 009be655 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009be660(X86 *RECOMP_CTX c) {
    {   /* 009be660 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9be665u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9be660u; recomp_jump(c, 0x9be665u); return;
}
__attribute__((noinline)) void fn_009be665(X86 *RECOMP_CTX c) {
    wr32(0xae3a30u, (uint32_t)(c->r[0]));  /* 009be665 MOV dword ptr [0xae3a30],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009be66a RET */
}
__attribute__((noinline)) void fn_009be670(X86 *RECOMP_CTX c) {
    {   /* 009be670 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9be675u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9be670u; recomp_jump(c, 0x9be675u); return;
}
__attribute__((noinline)) void fn_009be675(X86 *RECOMP_CTX c) {
    wr32(0xae3a14u, (uint32_t)(c->r[0]));  /* 009be675 MOV dword ptr [0xae3a14],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009be67a RET */
}
__attribute__((noinline)) void fn_009be680(X86 *RECOMP_CTX c) {
    {   /* 009be680 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9be685u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9be680u; recomp_jump(c, 0x9be685u); return;
}
__attribute__((noinline)) void fn_009be685(X86 *RECOMP_CTX c) {
    wr32(0xae3a2cu, (uint32_t)(c->r[0]));  /* 009be685 MOV dword ptr [0xae3a2c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009be68a RET */
}
__attribute__((noinline)) void fn_009be690(X86 *RECOMP_CTX c) {
    {   /* 009be690 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9be695u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9be690u; recomp_jump(c, 0x9be695u); return;
}
__attribute__((noinline)) void fn_009be695(X86 *RECOMP_CTX c) {
    wr32(0xae3a58u, (uint32_t)(c->r[0]));  /* 009be695 MOV dword ptr [0xae3a58],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009be69a RET */
}
__attribute__((noinline)) void fn_009be6a0(X86 *RECOMP_CTX c) {
    {   /* 009be6a0 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9be6a5u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9be6a0u; recomp_jump(c, 0x9be6a5u); return;
}
__attribute__((noinline)) void fn_009be6a5(X86 *RECOMP_CTX c) {
    wr32(0xae3a38u, (uint32_t)(c->r[0]));  /* 009be6a5 MOV dword ptr [0xae3a38],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009be6aa RET */
}
__attribute__((noinline)) void fn_009be6b0(X86 *RECOMP_CTX c) {
    {   /* 009be6b0 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9be6b5u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9be6b0u; recomp_jump(c, 0x9be6b5u); return;
}
__attribute__((noinline)) void fn_009be6b5(X86 *RECOMP_CTX c) {
    wr32(0xae3a10u, (uint32_t)(c->r[0]));  /* 009be6b5 MOV dword ptr [0xae3a10],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009be6ba RET */
}
__attribute__((noinline)) void fn_009be6c0(X86 *RECOMP_CTX c) {
    {   /* 009be6c0 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9be6c5u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9be6c0u; recomp_jump(c, 0x9be6c5u); return;
}
__attribute__((noinline)) void fn_009be6c5(X86 *RECOMP_CTX c) {
    wr32(0xae3a64u, (uint32_t)(c->r[0]));  /* 009be6c5 MOV dword ptr [0xae3a64],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009be6ca RET */
}
__attribute__((noinline)) void fn_009be6d0(X86 *RECOMP_CTX c) {
    {   /* 009be6d0 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9be6d5u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9be6d0u; recomp_jump(c, 0x9be6d5u); return;
}
__attribute__((noinline)) void fn_009be6d5(X86 *RECOMP_CTX c) {
    wr32(0xae3a1cu, (uint32_t)(c->r[0]));  /* 009be6d5 MOV dword ptr [0xae3a1c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009be6da RET */
}
__attribute__((noinline)) void fn_009be6e0(X86 *RECOMP_CTX c) {
    {   /* 009be6e0 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9be6e5u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9be6e0u; recomp_jump(c, 0x9be6e5u); return;
}
__attribute__((noinline)) void fn_009be6e5(X86 *RECOMP_CTX c) {
    wr32(0xae3a24u, (uint32_t)(c->r[0]));  /* 009be6e5 MOV dword ptr [0xae3a24],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009be6ea RET */
}
__attribute__((noinline)) void fn_009be6f0(X86 *RECOMP_CTX c) {
    {   /* 009be6f0 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9be6f5u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9be6f0u; recomp_jump(c, 0x9be6f5u); return;
}
__attribute__((noinline)) void fn_009be6f5(X86 *RECOMP_CTX c) {
    wr32(0xae3a68u, (uint32_t)(c->r[0]));  /* 009be6f5 MOV dword ptr [0xae3a68],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009be6fa RET */
}
__attribute__((noinline)) void fn_009be700(X86 *RECOMP_CTX c) {
    {   /* 009be700 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9be705u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9be700u; recomp_jump(c, 0x9be705u); return;
}
__attribute__((noinline)) void fn_009be705(X86 *RECOMP_CTX c) {
    wr32(0xae3a50u, (uint32_t)(c->r[0]));  /* 009be705 MOV dword ptr [0xae3a50],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009be70a RET */
}
__attribute__((noinline)) void fn_009be710(X86 *RECOMP_CTX c) {
    {   /* 009be710 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9be715u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9be710u; recomp_jump(c, 0x9be715u); return;
}
__attribute__((noinline)) void fn_009be715(X86 *RECOMP_CTX c) {
    wr32(0xae3a20u, (uint32_t)(c->r[0]));  /* 009be715 MOV dword ptr [0xae3a20],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009be71a RET */
}
__attribute__((noinline)) void fn_009be720(X86 *RECOMP_CTX c) {
    {   /* 009be720 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9be725u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9be720u; recomp_jump(c, 0x9be725u); return;
}
__attribute__((noinline)) void fn_009be725(X86 *RECOMP_CTX c) {
    wr32(0xae3a60u, (uint32_t)(c->r[0]));  /* 009be725 MOV dword ptr [0xae3a60],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009be72a RET */
}
__attribute__((noinline)) void fn_009be730(X86 *RECOMP_CTX c) {
    {   /* 009be730 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9be735u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9be730u; recomp_jump(c, 0x9be735u); return;
}
__attribute__((noinline)) void fn_009be735(X86 *RECOMP_CTX c) {
    wr32(0xae3a18u, (uint32_t)(c->r[0]));  /* 009be735 MOV dword ptr [0xae3a18],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009be73a RET */
}
__attribute__((noinline)) void fn_009be740(X86 *RECOMP_CTX c) {
    {   /* 009be740 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9be745u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9be740u; recomp_jump(c, 0x9be745u); return;
}
__attribute__((noinline)) void fn_009be745(X86 *RECOMP_CTX c) {
    wr32(0xae3a34u, (uint32_t)(c->r[0]));  /* 009be745 MOV dword ptr [0xae3a34],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009be74a RET */
}
__attribute__((noinline)) void fn_009be750(X86 *RECOMP_CTX c) {
    {   /* 009be750 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9be755u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9be750u; recomp_jump(c, 0x9be755u); return;
}
__attribute__((noinline)) void fn_009be755(X86 *RECOMP_CTX c) {
    wr32(0xae3a44u, (uint32_t)(c->r[0]));  /* 009be755 MOV dword ptr [0xae3a44],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009be75a RET */
}
__attribute__((noinline)) void fn_009be760(X86 *RECOMP_CTX c) {
    {   /* 009be760 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9be765u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9be760u; recomp_jump(c, 0x9be765u); return;
}
__attribute__((noinline)) void fn_009be765(X86 *RECOMP_CTX c) {
    wr32(0xae3a40u, (uint32_t)(c->r[0]));  /* 009be765 MOV dword ptr [0xae3a40],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009be76a RET */
}
__attribute__((noinline)) void fn_009be770(X86 *RECOMP_CTX c) {
    {   /* 009be770 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9be775u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9be770u; recomp_jump(c, 0x9be775u); return;
}
__attribute__((noinline)) void fn_009be775(X86 *RECOMP_CTX c) {
    wr32(0xae3a4cu, (uint32_t)(c->r[0]));  /* 009be775 MOV dword ptr [0xae3a4c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009be77a RET */
}
__attribute__((noinline)) void fn_009be780(X86 *RECOMP_CTX c) {
    {   /* 009be780 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9be785u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9be780u; recomp_jump(c, 0x9be785u); return;
}
__attribute__((noinline)) void fn_009be785(X86 *RECOMP_CTX c) {
    wr32(0xae3a3cu, (uint32_t)(c->r[0]));  /* 009be785 MOV dword ptr [0xae3a3c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009be78a RET */
}
__attribute__((noinline)) void fn_009be790(X86 *RECOMP_CTX c) {
    {   /* 009be790 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9be795u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9be790u; recomp_jump(c, 0x9be795u); return;
}
__attribute__((noinline)) void fn_009be795(X86 *RECOMP_CTX c) {
    wr32(0xae3a28u, (uint32_t)(c->r[0]));  /* 009be795 MOV dword ptr [0xae3a28],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009be79a RET */
}
__attribute__((noinline)) void fn_009be7a0(X86 *RECOMP_CTX c) {
    {   /* 009be7a0 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9be7a5u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9be7a0u; recomp_jump(c, 0x9be7a5u); return;
}
__attribute__((noinline)) void fn_009be7a5(X86 *RECOMP_CTX c) {
    wr32(0xae3a54u, (uint32_t)(c->r[0]));  /* 009be7a5 MOV dword ptr [0xae3a54],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009be7aa RET */
}
__attribute__((noinline)) void fn_009be7b0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae3a5cu;  /* 009be7b0 MOV ECX,0xae3a5c */
    c->eip = 0x9be7b5u; recomp_jump(c, 0x6f0c20u); return;  /* 009be7b5 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009be7c0(X86 *RECOMP_CTX c) {
    {   /* 009be7c0 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9be7c5u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9be7c0u; recomp_jump(c, 0x9be7c5u); return;
}
__attribute__((noinline)) void fn_009be7c5(X86 *RECOMP_CTX c) {
    wr32(0xae3a8cu, (uint32_t)(c->r[0]));  /* 009be7c5 MOV dword ptr [0xae3a8c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009be7ca RET */
}
__attribute__((noinline)) void fn_009be7d0(X86 *RECOMP_CTX c) {
    {   /* 009be7d0 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9be7d5u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9be7d0u; recomp_jump(c, 0x9be7d5u); return;
}
__attribute__((noinline)) void fn_009be7d5(X86 *RECOMP_CTX c) {
    wr32(0xae3a70u, (uint32_t)(c->r[0]));  /* 009be7d5 MOV dword ptr [0xae3a70],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009be7da RET */
}
__attribute__((noinline)) void fn_009be7e0(X86 *RECOMP_CTX c) {
    {   /* 009be7e0 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9be7e5u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9be7e0u; recomp_jump(c, 0x9be7e5u); return;
}
__attribute__((noinline)) void fn_009be7e5(X86 *RECOMP_CTX c) {
    wr32(0xae3a88u, (uint32_t)(c->r[0]));  /* 009be7e5 MOV dword ptr [0xae3a88],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009be7ea RET */
}
__attribute__((noinline)) void fn_009be7f0(X86 *RECOMP_CTX c) {
    {   /* 009be7f0 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9be7f5u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9be7f0u; recomp_jump(c, 0x9be7f5u); return;
}
__attribute__((noinline)) void fn_009be7f5(X86 *RECOMP_CTX c) {
    wr32(0xae3ab0u, (uint32_t)(c->r[0]));  /* 009be7f5 MOV dword ptr [0xae3ab0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009be7fa RET */
}
__attribute__((noinline)) void fn_009be800(X86 *RECOMP_CTX c) {
    {   /* 009be800 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9be805u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9be800u; recomp_jump(c, 0x9be805u); return;
}
__attribute__((noinline)) void fn_009be805(X86 *RECOMP_CTX c) {
    wr32(0xae3a94u, (uint32_t)(c->r[0]));  /* 009be805 MOV dword ptr [0xae3a94],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009be80a RET */
}
__attribute__((noinline)) void fn_009be810(X86 *RECOMP_CTX c) {
    {   /* 009be810 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9be815u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9be810u; recomp_jump(c, 0x9be815u); return;
}
__attribute__((noinline)) void fn_009be815(X86 *RECOMP_CTX c) {
    wr32(0xae3a6cu, (uint32_t)(c->r[0]));  /* 009be815 MOV dword ptr [0xae3a6c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009be81a RET */
}
__attribute__((noinline)) void fn_009be820(X86 *RECOMP_CTX c) {
    {   /* 009be820 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9be825u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9be820u; recomp_jump(c, 0x9be825u); return;
}
__attribute__((noinline)) void fn_009be825(X86 *RECOMP_CTX c) {
    wr32(0xae3abcu, (uint32_t)(c->r[0]));  /* 009be825 MOV dword ptr [0xae3abc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009be82a RET */
}
__attribute__((noinline)) void fn_009be830(X86 *RECOMP_CTX c) {
    {   /* 009be830 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9be835u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9be830u; recomp_jump(c, 0x9be835u); return;
}
__attribute__((noinline)) void fn_009be835(X86 *RECOMP_CTX c) {
    wr32(0xae3a78u, (uint32_t)(c->r[0]));  /* 009be835 MOV dword ptr [0xae3a78],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009be83a RET */
}
__attribute__((noinline)) void fn_009be840(X86 *RECOMP_CTX c) {
    {   /* 009be840 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9be845u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9be840u; recomp_jump(c, 0x9be845u); return;
}
__attribute__((noinline)) void fn_009be845(X86 *RECOMP_CTX c) {
    wr32(0xae3a80u, (uint32_t)(c->r[0]));  /* 009be845 MOV dword ptr [0xae3a80],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009be84a RET */
}
__attribute__((noinline)) void fn_009be850(X86 *RECOMP_CTX c) {
    {   /* 009be850 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9be855u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9be850u; recomp_jump(c, 0x9be855u); return;
}
__attribute__((noinline)) void fn_009be855(X86 *RECOMP_CTX c) {
    wr32(0xae3ac0u, (uint32_t)(c->r[0]));  /* 009be855 MOV dword ptr [0xae3ac0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009be85a RET */
}
__attribute__((noinline)) void fn_009be860(X86 *RECOMP_CTX c) {
    {   /* 009be860 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9be865u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9be860u; recomp_jump(c, 0x9be865u); return;
}
__attribute__((noinline)) void fn_009be865(X86 *RECOMP_CTX c) {
    wr32(0xae3aa8u, (uint32_t)(c->r[0]));  /* 009be865 MOV dword ptr [0xae3aa8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009be86a RET */
}
__attribute__((noinline)) void fn_009be870(X86 *RECOMP_CTX c) {
    {   /* 009be870 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9be875u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9be870u; recomp_jump(c, 0x9be875u); return;
}
__attribute__((noinline)) void fn_009be875(X86 *RECOMP_CTX c) {
    wr32(0xae3a7cu, (uint32_t)(c->r[0]));  /* 009be875 MOV dword ptr [0xae3a7c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009be87a RET */
}
__attribute__((noinline)) void fn_009be880(X86 *RECOMP_CTX c) {
    {   /* 009be880 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9be885u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9be880u; recomp_jump(c, 0x9be885u); return;
}
__attribute__((noinline)) void fn_009be885(X86 *RECOMP_CTX c) {
    wr32(0xae3ab8u, (uint32_t)(c->r[0]));  /* 009be885 MOV dword ptr [0xae3ab8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009be88a RET */
}
__attribute__((noinline)) void fn_009be890(X86 *RECOMP_CTX c) {
    {   /* 009be890 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9be895u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9be890u; recomp_jump(c, 0x9be895u); return;
}
__attribute__((noinline)) void fn_009be895(X86 *RECOMP_CTX c) {
    wr32(0xae3a74u, (uint32_t)(c->r[0]));  /* 009be895 MOV dword ptr [0xae3a74],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009be89a RET */
}
__attribute__((noinline)) void fn_009be8a0(X86 *RECOMP_CTX c) {
    {   /* 009be8a0 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9be8a5u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9be8a0u; recomp_jump(c, 0x9be8a5u); return;
}
__attribute__((noinline)) void fn_009be8a5(X86 *RECOMP_CTX c) {
    wr32(0xae3a90u, (uint32_t)(c->r[0]));  /* 009be8a5 MOV dword ptr [0xae3a90],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009be8aa RET */
}
__attribute__((noinline)) void fn_009be8b0(X86 *RECOMP_CTX c) {
    {   /* 009be8b0 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9be8b5u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9be8b0u; recomp_jump(c, 0x9be8b5u); return;
}
__attribute__((noinline)) void fn_009be8b5(X86 *RECOMP_CTX c) {
    wr32(0xae3aa0u, (uint32_t)(c->r[0]));  /* 009be8b5 MOV dword ptr [0xae3aa0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009be8ba RET */
}
__attribute__((noinline)) void fn_009be8c0(X86 *RECOMP_CTX c) {
    {   /* 009be8c0 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9be8c5u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9be8c0u; recomp_jump(c, 0x9be8c5u); return;
}
__attribute__((noinline)) void fn_009be8c5(X86 *RECOMP_CTX c) {
    wr32(0xae3a9cu, (uint32_t)(c->r[0]));  /* 009be8c5 MOV dword ptr [0xae3a9c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009be8ca RET */
}
__attribute__((noinline)) void fn_009be8d0(X86 *RECOMP_CTX c) {
    {   /* 009be8d0 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9be8d5u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9be8d0u; recomp_jump(c, 0x9be8d5u); return;
}
__attribute__((noinline)) void fn_009be8d5(X86 *RECOMP_CTX c) {
    wr32(0xae3aa4u, (uint32_t)(c->r[0]));  /* 009be8d5 MOV dword ptr [0xae3aa4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009be8da RET */
}
__attribute__((noinline)) void fn_009be8e0(X86 *RECOMP_CTX c) {
    {   /* 009be8e0 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9be8e5u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9be8e0u; recomp_jump(c, 0x9be8e5u); return;
}
__attribute__((noinline)) void fn_009be8e5(X86 *RECOMP_CTX c) {
    wr32(0xae3a98u, (uint32_t)(c->r[0]));  /* 009be8e5 MOV dword ptr [0xae3a98],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009be8ea RET */
}
__attribute__((noinline)) void fn_009be8f0(X86 *RECOMP_CTX c) {
    {   /* 009be8f0 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9be8f5u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9be8f0u; recomp_jump(c, 0x9be8f5u); return;
}
__attribute__((noinline)) void fn_009be8f5(X86 *RECOMP_CTX c) {
    wr32(0xae3a84u, (uint32_t)(c->r[0]));  /* 009be8f5 MOV dword ptr [0xae3a84],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009be8fa RET */
}
__attribute__((noinline)) void fn_009be900(X86 *RECOMP_CTX c) {
    {   /* 009be900 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9be905u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9be900u; recomp_jump(c, 0x9be905u); return;
}
__attribute__((noinline)) void fn_009be905(X86 *RECOMP_CTX c) {
    wr32(0xae3aacu, (uint32_t)(c->r[0]));  /* 009be905 MOV dword ptr [0xae3aac],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009be90a RET */
}
__attribute__((noinline)) void fn_009be910(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae3ab4u;  /* 009be910 MOV ECX,0xae3ab4 */
    c->eip = 0x9be915u; recomp_jump(c, 0x6f0c20u); return;  /* 009be915 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009be920(X86 *RECOMP_CTX c) {
    {   /* 009be920 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9be925u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9be920u; recomp_jump(c, 0x9be925u); return;
}
__attribute__((noinline)) void fn_009be925(X86 *RECOMP_CTX c) {
    wr32(0xae3ae4u, (uint32_t)(c->r[0]));  /* 009be925 MOV dword ptr [0xae3ae4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009be92a RET */
}
__attribute__((noinline)) void fn_009be930(X86 *RECOMP_CTX c) {
    {   /* 009be930 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9be935u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9be930u; recomp_jump(c, 0x9be935u); return;
}
__attribute__((noinline)) void fn_009be935(X86 *RECOMP_CTX c) {
    wr32(0xae3ac8u, (uint32_t)(c->r[0]));  /* 009be935 MOV dword ptr [0xae3ac8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009be93a RET */
}
__attribute__((noinline)) void fn_009be940(X86 *RECOMP_CTX c) {
    {   /* 009be940 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9be945u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9be940u; recomp_jump(c, 0x9be945u); return;
}
__attribute__((noinline)) void fn_009be945(X86 *RECOMP_CTX c) {
    wr32(0xae3ae0u, (uint32_t)(c->r[0]));  /* 009be945 MOV dword ptr [0xae3ae0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009be94a RET */
}
__attribute__((noinline)) void fn_009be950(X86 *RECOMP_CTX c) {
    {   /* 009be950 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9be955u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9be950u; recomp_jump(c, 0x9be955u); return;
}
__attribute__((noinline)) void fn_009be955(X86 *RECOMP_CTX c) {
    wr32(0xae3b10u, (uint32_t)(c->r[0]));  /* 009be955 MOV dword ptr [0xae3b10],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009be95a RET */
}
__attribute__((noinline)) void fn_009be960(X86 *RECOMP_CTX c) {
    {   /* 009be960 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9be965u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9be960u; recomp_jump(c, 0x9be965u); return;
}
__attribute__((noinline)) void fn_009be965(X86 *RECOMP_CTX c) {
    wr32(0xae3aecu, (uint32_t)(c->r[0]));  /* 009be965 MOV dword ptr [0xae3aec],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009be96a RET */
}
__attribute__((noinline)) void fn_009be970(X86 *RECOMP_CTX c) {
    {   /* 009be970 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9be975u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9be970u; recomp_jump(c, 0x9be975u); return;
}
__attribute__((noinline)) void fn_009be975(X86 *RECOMP_CTX c) {
    wr32(0xae3ac4u, (uint32_t)(c->r[0]));  /* 009be975 MOV dword ptr [0xae3ac4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009be97a RET */
}
__attribute__((noinline)) void fn_009be980(X86 *RECOMP_CTX c) {
    {   /* 009be980 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9be985u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9be980u; recomp_jump(c, 0x9be985u); return;
}
__attribute__((noinline)) void fn_009be985(X86 *RECOMP_CTX c) {
    wr32(0xae3b1cu, (uint32_t)(c->r[0]));  /* 009be985 MOV dword ptr [0xae3b1c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009be98a RET */
}
__attribute__((noinline)) void fn_009be990(X86 *RECOMP_CTX c) {
    {   /* 009be990 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9be995u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9be990u; recomp_jump(c, 0x9be995u); return;
}
__attribute__((noinline)) void fn_009be995(X86 *RECOMP_CTX c) {
    wr32(0xae3ad0u, (uint32_t)(c->r[0]));  /* 009be995 MOV dword ptr [0xae3ad0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009be99a RET */
}
__attribute__((noinline)) void fn_009be9a0(X86 *RECOMP_CTX c) {
    {   /* 009be9a0 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9be9a5u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9be9a0u; recomp_jump(c, 0x9be9a5u); return;
}
__attribute__((noinline)) void fn_009be9a5(X86 *RECOMP_CTX c) {
    wr32(0xae3ad8u, (uint32_t)(c->r[0]));  /* 009be9a5 MOV dword ptr [0xae3ad8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009be9aa RET */
}
__attribute__((noinline)) void fn_009be9b0(X86 *RECOMP_CTX c) {
    {   /* 009be9b0 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9be9b5u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9be9b0u; recomp_jump(c, 0x9be9b5u); return;
}
__attribute__((noinline)) void fn_009be9b5(X86 *RECOMP_CTX c) {
    wr32(0xae3b20u, (uint32_t)(c->r[0]));  /* 009be9b5 MOV dword ptr [0xae3b20],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009be9ba RET */
}
__attribute__((noinline)) void fn_009be9c0(X86 *RECOMP_CTX c) {
    {   /* 009be9c0 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9be9c5u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9be9c0u; recomp_jump(c, 0x9be9c5u); return;
}
__attribute__((noinline)) void fn_009be9c5(X86 *RECOMP_CTX c) {
    wr32(0xae3b08u, (uint32_t)(c->r[0]));  /* 009be9c5 MOV dword ptr [0xae3b08],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009be9ca RET */
}
__attribute__((noinline)) void fn_009be9d0(X86 *RECOMP_CTX c) {
    {   /* 009be9d0 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9be9d5u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9be9d0u; recomp_jump(c, 0x9be9d5u); return;
}
__attribute__((noinline)) void fn_009be9d5(X86 *RECOMP_CTX c) {
    wr32(0xae3ad4u, (uint32_t)(c->r[0]));  /* 009be9d5 MOV dword ptr [0xae3ad4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009be9da RET */
}
__attribute__((noinline)) void fn_009be9e0(X86 *RECOMP_CTX c) {
    {   /* 009be9e0 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9be9e5u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9be9e0u; recomp_jump(c, 0x9be9e5u); return;
}
__attribute__((noinline)) void fn_009be9e5(X86 *RECOMP_CTX c) {
    wr32(0xae3b18u, (uint32_t)(c->r[0]));  /* 009be9e5 MOV dword ptr [0xae3b18],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009be9ea RET */
}
__attribute__((noinline)) void fn_009be9f0(X86 *RECOMP_CTX c) {
    {   /* 009be9f0 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9be9f5u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9be9f0u; recomp_jump(c, 0x9be9f5u); return;
}
__attribute__((noinline)) void fn_009be9f5(X86 *RECOMP_CTX c) {
    wr32(0xae3accu, (uint32_t)(c->r[0]));  /* 009be9f5 MOV dword ptr [0xae3acc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009be9fa RET */
}
__attribute__((noinline)) void fn_009bea00(X86 *RECOMP_CTX c) {
    {   /* 009bea00 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bea05u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9bea00u; recomp_jump(c, 0x9bea05u); return;
}
__attribute__((noinline)) void fn_009bea05(X86 *RECOMP_CTX c) {
    wr32(0xae3ae8u, (uint32_t)(c->r[0]));  /* 009bea05 MOV dword ptr [0xae3ae8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bea0a RET */
}
__attribute__((noinline)) void fn_009bea10(X86 *RECOMP_CTX c) {
    {   /* 009bea10 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bea15u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9bea10u; recomp_jump(c, 0x9bea15u); return;
}
__attribute__((noinline)) void fn_009bea15(X86 *RECOMP_CTX c) {
    wr32(0xae3af8u, (uint32_t)(c->r[0]));  /* 009bea15 MOV dword ptr [0xae3af8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bea1a RET */
}
__attribute__((noinline)) void fn_009bea20(X86 *RECOMP_CTX c) {
    {   /* 009bea20 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bea25u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9bea20u; recomp_jump(c, 0x9bea25u); return;
}
__attribute__((noinline)) void fn_009bea25(X86 *RECOMP_CTX c) {
    wr32(0xae3af4u, (uint32_t)(c->r[0]));  /* 009bea25 MOV dword ptr [0xae3af4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bea2a RET */
}
__attribute__((noinline)) void fn_009bea30(X86 *RECOMP_CTX c) {
    {   /* 009bea30 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bea35u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9bea30u; recomp_jump(c, 0x9bea35u); return;
}
__attribute__((noinline)) void fn_009bea35(X86 *RECOMP_CTX c) {
    wr32(0xae3b04u, (uint32_t)(c->r[0]));  /* 009bea35 MOV dword ptr [0xae3b04],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bea3a RET */
}
__attribute__((noinline)) void fn_009bea40(X86 *RECOMP_CTX c) {
    {   /* 009bea40 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bea45u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9bea40u; recomp_jump(c, 0x9bea45u); return;
}
__attribute__((noinline)) void fn_009bea45(X86 *RECOMP_CTX c) {
    wr32(0xae3af0u, (uint32_t)(c->r[0]));  /* 009bea45 MOV dword ptr [0xae3af0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bea4a RET */
}
__attribute__((noinline)) void fn_009bea50(X86 *RECOMP_CTX c) {
    {   /* 009bea50 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bea55u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9bea50u; recomp_jump(c, 0x9bea55u); return;
}
__attribute__((noinline)) void fn_009bea55(X86 *RECOMP_CTX c) {
    wr32(0xae3adcu, (uint32_t)(c->r[0]));  /* 009bea55 MOV dword ptr [0xae3adc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bea5a RET */
}
__attribute__((noinline)) void fn_009bea60(X86 *RECOMP_CTX c) {
    {   /* 009bea60 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bea65u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9bea60u; recomp_jump(c, 0x9bea65u); return;
}
__attribute__((noinline)) void fn_009bea65(X86 *RECOMP_CTX c) {
    wr32(0xae3b0cu, (uint32_t)(c->r[0]));  /* 009bea65 MOV dword ptr [0xae3b0c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bea6a RET */
}
__attribute__((noinline)) void fn_009bea70(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae3b14u;  /* 009bea70 MOV ECX,0xae3b14 */
    c->eip = 0x9bea75u; recomp_jump(c, 0x6f0c20u); return;  /* 009bea75 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009bea80(X86 *RECOMP_CTX c) {
    {   /* 009bea80 PUSH 0x9e8410 */
        uint32_t v_ = 0x9e8410u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009bea85 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9bea8au);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9bea85u; recomp_jump(c, 0x9bea8au); return;
}
__attribute__((noinline)) void fn_009bea8a(X86 *RECOMP_CTX c) {
    {   /* 009bea8a POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bea8b RET */
}
__attribute__((noinline)) void fn_009bea90(X86 *RECOMP_CTX c) {
    {   /* 009bea90 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bea95u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9bea90u; recomp_jump(c, 0x9bea95u); return;
}
__attribute__((noinline)) void fn_009bea95(X86 *RECOMP_CTX c) {
    wr32(0xae3b44u, (uint32_t)(c->r[0]));  /* 009bea95 MOV dword ptr [0xae3b44],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bea9a RET */
}
__attribute__((noinline)) void fn_009beaa0(X86 *RECOMP_CTX c) {
    {   /* 009beaa0 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9beaa5u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9beaa0u; recomp_jump(c, 0x9beaa5u); return;
}
__attribute__((noinline)) void fn_009beaa5(X86 *RECOMP_CTX c) {
    wr32(0xae3b28u, (uint32_t)(c->r[0]));  /* 009beaa5 MOV dword ptr [0xae3b28],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009beaaa RET */
}
__attribute__((noinline)) void fn_009beab0(X86 *RECOMP_CTX c) {
    {   /* 009beab0 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9beab5u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9beab0u; recomp_jump(c, 0x9beab5u); return;
}
__attribute__((noinline)) void fn_009beab5(X86 *RECOMP_CTX c) {
    wr32(0xae3b40u, (uint32_t)(c->r[0]));  /* 009beab5 MOV dword ptr [0xae3b40],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009beaba RET */
}
__attribute__((noinline)) void fn_009beac0(X86 *RECOMP_CTX c) {
    {   /* 009beac0 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9beac5u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9beac0u; recomp_jump(c, 0x9beac5u); return;
}
__attribute__((noinline)) void fn_009beac5(X86 *RECOMP_CTX c) {
    wr32(0xae3b68u, (uint32_t)(c->r[0]));  /* 009beac5 MOV dword ptr [0xae3b68],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009beaca RET */
}
__attribute__((noinline)) void fn_009bead0(X86 *RECOMP_CTX c) {
    {   /* 009bead0 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bead5u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9bead0u; recomp_jump(c, 0x9bead5u); return;
}
__attribute__((noinline)) void fn_009bead5(X86 *RECOMP_CTX c) {
    wr32(0xae3b4cu, (uint32_t)(c->r[0]));  /* 009bead5 MOV dword ptr [0xae3b4c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009beada RET */
}
__attribute__((noinline)) void fn_009beae0(X86 *RECOMP_CTX c) {
    {   /* 009beae0 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9beae5u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9beae0u; recomp_jump(c, 0x9beae5u); return;
}
__attribute__((noinline)) void fn_009beae5(X86 *RECOMP_CTX c) {
    wr32(0xae3b24u, (uint32_t)(c->r[0]));  /* 009beae5 MOV dword ptr [0xae3b24],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009beaea RET */
}
__attribute__((noinline)) void fn_009beaf0(X86 *RECOMP_CTX c) {
    {   /* 009beaf0 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9beaf5u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9beaf0u; recomp_jump(c, 0x9beaf5u); return;
}
__attribute__((noinline)) void fn_009beaf5(X86 *RECOMP_CTX c) {
    wr32(0xae3b74u, (uint32_t)(c->r[0]));  /* 009beaf5 MOV dword ptr [0xae3b74],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009beafa RET */
}
__attribute__((noinline)) void fn_009beb00(X86 *RECOMP_CTX c) {
    {   /* 009beb00 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9beb05u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9beb00u; recomp_jump(c, 0x9beb05u); return;
}
__attribute__((noinline)) void fn_009beb05(X86 *RECOMP_CTX c) {
    wr32(0xae3b30u, (uint32_t)(c->r[0]));  /* 009beb05 MOV dword ptr [0xae3b30],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009beb0a RET */
}
__attribute__((noinline)) void fn_009beb10(X86 *RECOMP_CTX c) {
    {   /* 009beb10 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9beb15u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9beb10u; recomp_jump(c, 0x9beb15u); return;
}
__attribute__((noinline)) void fn_009beb15(X86 *RECOMP_CTX c) {
    wr32(0xae3b38u, (uint32_t)(c->r[0]));  /* 009beb15 MOV dword ptr [0xae3b38],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009beb1a RET */
}
__attribute__((noinline)) void fn_009beb20(X86 *RECOMP_CTX c) {
    {   /* 009beb20 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9beb25u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9beb20u; recomp_jump(c, 0x9beb25u); return;
}
__attribute__((noinline)) void fn_009beb25(X86 *RECOMP_CTX c) {
    wr32(0xae3b78u, (uint32_t)(c->r[0]));  /* 009beb25 MOV dword ptr [0xae3b78],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009beb2a RET */
}
__attribute__((noinline)) void fn_009beb30(X86 *RECOMP_CTX c) {
    {   /* 009beb30 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9beb35u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9beb30u; recomp_jump(c, 0x9beb35u); return;
}
__attribute__((noinline)) void fn_009beb35(X86 *RECOMP_CTX c) {
    wr32(0xae3b60u, (uint32_t)(c->r[0]));  /* 009beb35 MOV dword ptr [0xae3b60],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009beb3a RET */
}
__attribute__((noinline)) void fn_009beb40(X86 *RECOMP_CTX c) {
    {   /* 009beb40 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9beb45u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9beb40u; recomp_jump(c, 0x9beb45u); return;
}
__attribute__((noinline)) void fn_009beb45(X86 *RECOMP_CTX c) {
    wr32(0xae3b34u, (uint32_t)(c->r[0]));  /* 009beb45 MOV dword ptr [0xae3b34],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009beb4a RET */
}
__attribute__((noinline)) void fn_009beb50(X86 *RECOMP_CTX c) {
    {   /* 009beb50 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9beb55u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9beb50u; recomp_jump(c, 0x9beb55u); return;
}
__attribute__((noinline)) void fn_009beb55(X86 *RECOMP_CTX c) {
    wr32(0xae3b70u, (uint32_t)(c->r[0]));  /* 009beb55 MOV dword ptr [0xae3b70],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009beb5a RET */
}
__attribute__((noinline)) void fn_009beb60(X86 *RECOMP_CTX c) {
    {   /* 009beb60 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9beb65u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9beb60u; recomp_jump(c, 0x9beb65u); return;
}
__attribute__((noinline)) void fn_009beb65(X86 *RECOMP_CTX c) {
    wr32(0xae3b2cu, (uint32_t)(c->r[0]));  /* 009beb65 MOV dword ptr [0xae3b2c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009beb6a RET */
}
__attribute__((noinline)) void fn_009beb70(X86 *RECOMP_CTX c) {
    {   /* 009beb70 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9beb75u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9beb70u; recomp_jump(c, 0x9beb75u); return;
}
__attribute__((noinline)) void fn_009beb75(X86 *RECOMP_CTX c) {
    wr32(0xae3b48u, (uint32_t)(c->r[0]));  /* 009beb75 MOV dword ptr [0xae3b48],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009beb7a RET */
}
__attribute__((noinline)) void fn_009beb80(X86 *RECOMP_CTX c) {
    {   /* 009beb80 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9beb85u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9beb80u; recomp_jump(c, 0x9beb85u); return;
}
__attribute__((noinline)) void fn_009beb85(X86 *RECOMP_CTX c) {
    wr32(0xae3b58u, (uint32_t)(c->r[0]));  /* 009beb85 MOV dword ptr [0xae3b58],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009beb8a RET */
}
__attribute__((noinline)) void fn_009beb90(X86 *RECOMP_CTX c) {
    {   /* 009beb90 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9beb95u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9beb90u; recomp_jump(c, 0x9beb95u); return;
}
__attribute__((noinline)) void fn_009beb95(X86 *RECOMP_CTX c) {
    wr32(0xae3b54u, (uint32_t)(c->r[0]));  /* 009beb95 MOV dword ptr [0xae3b54],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009beb9a RET */
}
__attribute__((noinline)) void fn_009beba0(X86 *RECOMP_CTX c) {
    {   /* 009beba0 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9beba5u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9beba0u; recomp_jump(c, 0x9beba5u); return;
}
__attribute__((noinline)) void fn_009beba5(X86 *RECOMP_CTX c) {
    wr32(0xae3b5cu, (uint32_t)(c->r[0]));  /* 009beba5 MOV dword ptr [0xae3b5c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bebaa RET */
}
__attribute__((noinline)) void fn_009bebb0(X86 *RECOMP_CTX c) {
    {   /* 009bebb0 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bebb5u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9bebb0u; recomp_jump(c, 0x9bebb5u); return;
}
__attribute__((noinline)) void fn_009bebb5(X86 *RECOMP_CTX c) {
    wr32(0xae3b50u, (uint32_t)(c->r[0]));  /* 009bebb5 MOV dword ptr [0xae3b50],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bebba RET */
}
__attribute__((noinline)) void fn_009bebc0(X86 *RECOMP_CTX c) {
    {   /* 009bebc0 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bebc5u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9bebc0u; recomp_jump(c, 0x9bebc5u); return;
}
__attribute__((noinline)) void fn_009bebc5(X86 *RECOMP_CTX c) {
    wr32(0xae3b3cu, (uint32_t)(c->r[0]));  /* 009bebc5 MOV dword ptr [0xae3b3c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bebca RET */
}
__attribute__((noinline)) void fn_009bebd0(X86 *RECOMP_CTX c) {
    {   /* 009bebd0 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bebd5u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9bebd0u; recomp_jump(c, 0x9bebd5u); return;
}
__attribute__((noinline)) void fn_009bebd5(X86 *RECOMP_CTX c) {
    wr32(0xae3b64u, (uint32_t)(c->r[0]));  /* 009bebd5 MOV dword ptr [0xae3b64],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bebda RET */
}
__attribute__((noinline)) void fn_009bebe0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae3b6cu;  /* 009bebe0 MOV ECX,0xae3b6c */
    c->eip = 0x9bebe5u; recomp_jump(c, 0x6f0c20u); return;  /* 009bebe5 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009bebf0(X86 *RECOMP_CTX c) {
    {   /* 009bebf0 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bebf5u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9bebf0u; recomp_jump(c, 0x9bebf5u); return;
}
__attribute__((noinline)) void fn_009bebf5(X86 *RECOMP_CTX c) {
    wr32(0xae3b9cu, (uint32_t)(c->r[0]));  /* 009bebf5 MOV dword ptr [0xae3b9c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bebfa RET */
}
__attribute__((noinline)) void fn_009bec00(X86 *RECOMP_CTX c) {
    {   /* 009bec00 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bec05u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9bec00u; recomp_jump(c, 0x9bec05u); return;
}
__attribute__((noinline)) void fn_009bec05(X86 *RECOMP_CTX c) {
    wr32(0xae3b80u, (uint32_t)(c->r[0]));  /* 009bec05 MOV dword ptr [0xae3b80],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bec0a RET */
}
__attribute__((noinline)) void fn_009bec10(X86 *RECOMP_CTX c) {
    {   /* 009bec10 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bec15u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9bec10u; recomp_jump(c, 0x9bec15u); return;
}
__attribute__((noinline)) void fn_009bec15(X86 *RECOMP_CTX c) {
    wr32(0xae3b98u, (uint32_t)(c->r[0]));  /* 009bec15 MOV dword ptr [0xae3b98],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bec1a RET */
}
__attribute__((noinline)) void fn_009bec20(X86 *RECOMP_CTX c) {
    {   /* 009bec20 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bec25u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9bec20u; recomp_jump(c, 0x9bec25u); return;
}
__attribute__((noinline)) void fn_009bec25(X86 *RECOMP_CTX c) {
    wr32(0xae3bc0u, (uint32_t)(c->r[0]));  /* 009bec25 MOV dword ptr [0xae3bc0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bec2a RET */
}
__attribute__((noinline)) void fn_009bec30(X86 *RECOMP_CTX c) {
    {   /* 009bec30 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bec35u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9bec30u; recomp_jump(c, 0x9bec35u); return;
}
__attribute__((noinline)) void fn_009bec35(X86 *RECOMP_CTX c) {
    wr32(0xae3ba4u, (uint32_t)(c->r[0]));  /* 009bec35 MOV dword ptr [0xae3ba4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bec3a RET */
}
__attribute__((noinline)) void fn_009bec40(X86 *RECOMP_CTX c) {
    {   /* 009bec40 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bec45u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9bec40u; recomp_jump(c, 0x9bec45u); return;
}
__attribute__((noinline)) void fn_009bec45(X86 *RECOMP_CTX c) {
    wr32(0xae3b7cu, (uint32_t)(c->r[0]));  /* 009bec45 MOV dword ptr [0xae3b7c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bec4a RET */
}
__attribute__((noinline)) void fn_009bec50(X86 *RECOMP_CTX c) {
    {   /* 009bec50 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bec55u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9bec50u; recomp_jump(c, 0x9bec55u); return;
}
__attribute__((noinline)) void fn_009bec55(X86 *RECOMP_CTX c) {
    wr32(0xae3bccu, (uint32_t)(c->r[0]));  /* 009bec55 MOV dword ptr [0xae3bcc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bec5a RET */
}
__attribute__((noinline)) void fn_009bec60(X86 *RECOMP_CTX c) {
    {   /* 009bec60 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bec65u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9bec60u; recomp_jump(c, 0x9bec65u); return;
}
__attribute__((noinline)) void fn_009bec65(X86 *RECOMP_CTX c) {
    wr32(0xae3b88u, (uint32_t)(c->r[0]));  /* 009bec65 MOV dword ptr [0xae3b88],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bec6a RET */
}
__attribute__((noinline)) void fn_009bec70(X86 *RECOMP_CTX c) {
    {   /* 009bec70 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bec75u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9bec70u; recomp_jump(c, 0x9bec75u); return;
}
__attribute__((noinline)) void fn_009bec75(X86 *RECOMP_CTX c) {
    wr32(0xae3b90u, (uint32_t)(c->r[0]));  /* 009bec75 MOV dword ptr [0xae3b90],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bec7a RET */
}
__attribute__((noinline)) void fn_009bec80(X86 *RECOMP_CTX c) {
    {   /* 009bec80 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bec85u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9bec80u; recomp_jump(c, 0x9bec85u); return;
}
__attribute__((noinline)) void fn_009bec85(X86 *RECOMP_CTX c) {
    wr32(0xae3bd0u, (uint32_t)(c->r[0]));  /* 009bec85 MOV dword ptr [0xae3bd0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bec8a RET */
}
__attribute__((noinline)) void fn_009bec90(X86 *RECOMP_CTX c) {
    {   /* 009bec90 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bec95u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9bec90u; recomp_jump(c, 0x9bec95u); return;
}
__attribute__((noinline)) void fn_009bec95(X86 *RECOMP_CTX c) {
    wr32(0xae3bb8u, (uint32_t)(c->r[0]));  /* 009bec95 MOV dword ptr [0xae3bb8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bec9a RET */
}
__attribute__((noinline)) void fn_009beca0(X86 *RECOMP_CTX c) {
    {   /* 009beca0 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9beca5u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9beca0u; recomp_jump(c, 0x9beca5u); return;
}
__attribute__((noinline)) void fn_009beca5(X86 *RECOMP_CTX c) {
    wr32(0xae3b8cu, (uint32_t)(c->r[0]));  /* 009beca5 MOV dword ptr [0xae3b8c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009becaa RET */
}
__attribute__((noinline)) void fn_009becb0(X86 *RECOMP_CTX c) {
    {   /* 009becb0 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9becb5u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9becb0u; recomp_jump(c, 0x9becb5u); return;
}
__attribute__((noinline)) void fn_009becb5(X86 *RECOMP_CTX c) {
    wr32(0xae3bc8u, (uint32_t)(c->r[0]));  /* 009becb5 MOV dword ptr [0xae3bc8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009becba RET */
}
__attribute__((noinline)) void fn_009becc0(X86 *RECOMP_CTX c) {
    {   /* 009becc0 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9becc5u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9becc0u; recomp_jump(c, 0x9becc5u); return;
}
__attribute__((noinline)) void fn_009becc5(X86 *RECOMP_CTX c) {
    wr32(0xae3b84u, (uint32_t)(c->r[0]));  /* 009becc5 MOV dword ptr [0xae3b84],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009becca RET */
}
__attribute__((noinline)) void fn_009becd0(X86 *RECOMP_CTX c) {
    {   /* 009becd0 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9becd5u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9becd0u; recomp_jump(c, 0x9becd5u); return;
}
__attribute__((noinline)) void fn_009becd5(X86 *RECOMP_CTX c) {
    wr32(0xae3ba0u, (uint32_t)(c->r[0]));  /* 009becd5 MOV dword ptr [0xae3ba0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009becda RET */
}
__attribute__((noinline)) void fn_009bece0(X86 *RECOMP_CTX c) {
    {   /* 009bece0 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bece5u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9bece0u; recomp_jump(c, 0x9bece5u); return;
}
__attribute__((noinline)) void fn_009bece5(X86 *RECOMP_CTX c) {
    wr32(0xae3bb0u, (uint32_t)(c->r[0]));  /* 009bece5 MOV dword ptr [0xae3bb0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009becea RET */
}
__attribute__((noinline)) void fn_009becf0(X86 *RECOMP_CTX c) {
    {   /* 009becf0 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9becf5u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9becf0u; recomp_jump(c, 0x9becf5u); return;
}
__attribute__((noinline)) void fn_009becf5(X86 *RECOMP_CTX c) {
    wr32(0xae3bacu, (uint32_t)(c->r[0]));  /* 009becf5 MOV dword ptr [0xae3bac],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009becfa RET */
}
__attribute__((noinline)) void fn_009bed00(X86 *RECOMP_CTX c) {
    {   /* 009bed00 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bed05u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9bed00u; recomp_jump(c, 0x9bed05u); return;
}
__attribute__((noinline)) void fn_009bed05(X86 *RECOMP_CTX c) {
    wr32(0xae3bb4u, (uint32_t)(c->r[0]));  /* 009bed05 MOV dword ptr [0xae3bb4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bed0a RET */
}
__attribute__((noinline)) void fn_009bed10(X86 *RECOMP_CTX c) {
    {   /* 009bed10 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bed15u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9bed10u; recomp_jump(c, 0x9bed15u); return;
}
__attribute__((noinline)) void fn_009bed15(X86 *RECOMP_CTX c) {
    wr32(0xae3ba8u, (uint32_t)(c->r[0]));  /* 009bed15 MOV dword ptr [0xae3ba8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bed1a RET */
}
__attribute__((noinline)) void fn_009bed20(X86 *RECOMP_CTX c) {
    {   /* 009bed20 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bed25u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9bed20u; recomp_jump(c, 0x9bed25u); return;
}
__attribute__((noinline)) void fn_009bed25(X86 *RECOMP_CTX c) {
    wr32(0xae3b94u, (uint32_t)(c->r[0]));  /* 009bed25 MOV dword ptr [0xae3b94],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bed2a RET */
}
__attribute__((noinline)) void fn_009bed30(X86 *RECOMP_CTX c) {
    {   /* 009bed30 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bed35u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9bed30u; recomp_jump(c, 0x9bed35u); return;
}
__attribute__((noinline)) void fn_009bed35(X86 *RECOMP_CTX c) {
    wr32(0xae3bbcu, (uint32_t)(c->r[0]));  /* 009bed35 MOV dword ptr [0xae3bbc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bed3a RET */
}
__attribute__((noinline)) void fn_009bed40(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae3bc4u;  /* 009bed40 MOV ECX,0xae3bc4 */
    c->eip = 0x9bed45u; recomp_jump(c, 0x6f0c20u); return;  /* 009bed45 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009bed50(X86 *RECOMP_CTX c) {
    {   /* 009bed50 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bed55u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9bed50u; recomp_jump(c, 0x9bed55u); return;
}
__attribute__((noinline)) void fn_009bed55(X86 *RECOMP_CTX c) {
    wr32(0xae3c1cu, (uint32_t)(c->r[0]));  /* 009bed55 MOV dword ptr [0xae3c1c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bed5a RET */
}
__attribute__((noinline)) void fn_009bed60(X86 *RECOMP_CTX c) {
    {   /* 009bed60 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bed65u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9bed60u; recomp_jump(c, 0x9bed65u); return;
}
__attribute__((noinline)) void fn_009bed65(X86 *RECOMP_CTX c) {
    wr32(0xae3be8u, (uint32_t)(c->r[0]));  /* 009bed65 MOV dword ptr [0xae3be8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bed6a RET */
}
__attribute__((noinline)) void fn_009bed70(X86 *RECOMP_CTX c) {
    {   /* 009bed70 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bed75u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9bed70u; recomp_jump(c, 0x9bed75u); return;
}
__attribute__((noinline)) void fn_009bed75(X86 *RECOMP_CTX c) {
    wr32(0xae3c18u, (uint32_t)(c->r[0]));  /* 009bed75 MOV dword ptr [0xae3c18],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bed7a RET */
}
__attribute__((noinline)) void fn_009bed80(X86 *RECOMP_CTX c) {
    {   /* 009bed80 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bed85u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9bed80u; recomp_jump(c, 0x9bed85u); return;
}
__attribute__((noinline)) void fn_009bed85(X86 *RECOMP_CTX c) {
    wr32(0xae3cd8u, (uint32_t)(c->r[0]));  /* 009bed85 MOV dword ptr [0xae3cd8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bed8a RET */
}
__attribute__((noinline)) void fn_009bed90(X86 *RECOMP_CTX c) {
    {   /* 009bed90 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bed95u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9bed90u; recomp_jump(c, 0x9bed95u); return;
}
__attribute__((noinline)) void fn_009bed95(X86 *RECOMP_CTX c) {
    wr32(0xae3c74u, (uint32_t)(c->r[0]));  /* 009bed95 MOV dword ptr [0xae3c74],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bed9a RET */
}
__attribute__((noinline)) void fn_009beda0(X86 *RECOMP_CTX c) {
    {   /* 009beda0 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9beda5u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9beda0u; recomp_jump(c, 0x9beda5u); return;
}
__attribute__((noinline)) void fn_009beda5(X86 *RECOMP_CTX c) {
    wr32(0xae3be4u, (uint32_t)(c->r[0]));  /* 009beda5 MOV dword ptr [0xae3be4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bedaa RET */
}
__attribute__((noinline)) void fn_009bedb0(X86 *RECOMP_CTX c) {
    {   /* 009bedb0 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bedb5u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9bedb0u; recomp_jump(c, 0x9bedb5u); return;
}
__attribute__((noinline)) void fn_009bedb5(X86 *RECOMP_CTX c) {
    wr32(0xae3cfcu, (uint32_t)(c->r[0]));  /* 009bedb5 MOV dword ptr [0xae3cfc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bedba RET */
}
__attribute__((noinline)) void fn_009bedc0(X86 *RECOMP_CTX c) {
    {   /* 009bedc0 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bedc5u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9bedc0u; recomp_jump(c, 0x9bedc5u); return;
}
__attribute__((noinline)) void fn_009bedc5(X86 *RECOMP_CTX c) {
    wr32(0xae3c08u, (uint32_t)(c->r[0]));  /* 009bedc5 MOV dword ptr [0xae3c08],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bedca RET */
}
__attribute__((noinline)) void fn_009bedd0(X86 *RECOMP_CTX c) {
    {   /* 009bedd0 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bedd5u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9bedd0u; recomp_jump(c, 0x9bedd5u); return;
}
__attribute__((noinline)) void fn_009bedd5(X86 *RECOMP_CTX c) {
    wr32(0xae3c10u, (uint32_t)(c->r[0]));  /* 009bedd5 MOV dword ptr [0xae3c10],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bedda RET */
}
__attribute__((noinline)) void fn_009bede0(X86 *RECOMP_CTX c) {
    {   /* 009bede0 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bede5u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9bede0u; recomp_jump(c, 0x9bede5u); return;
}
__attribute__((noinline)) void fn_009bede5(X86 *RECOMP_CTX c) {
    wr32(0xae3d00u, (uint32_t)(c->r[0]));  /* 009bede5 MOV dword ptr [0xae3d00],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bedea RET */
}
__attribute__((noinline)) void fn_009bedf0(X86 *RECOMP_CTX c) {
    {   /* 009bedf0 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bedf5u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9bedf0u; recomp_jump(c, 0x9bedf5u); return;
}
__attribute__((noinline)) void fn_009bedf5(X86 *RECOMP_CTX c) {
    wr32(0xae3cd0u, (uint32_t)(c->r[0]));  /* 009bedf5 MOV dword ptr [0xae3cd0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bedfa RET */
}
__attribute__((noinline)) void fn_009bee00(X86 *RECOMP_CTX c) {
    {   /* 009bee00 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bee05u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9bee00u; recomp_jump(c, 0x9bee05u); return;
}
__attribute__((noinline)) void fn_009bee05(X86 *RECOMP_CTX c) {
    wr32(0xae3c0cu, (uint32_t)(c->r[0]));  /* 009bee05 MOV dword ptr [0xae3c0c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bee0a RET */
}
__attribute__((noinline)) void fn_009bee10(X86 *RECOMP_CTX c) {
    {   /* 009bee10 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bee15u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9bee10u; recomp_jump(c, 0x9bee15u); return;
}
__attribute__((noinline)) void fn_009bee15(X86 *RECOMP_CTX c) {
    wr32(0xae3cf8u, (uint32_t)(c->r[0]));  /* 009bee15 MOV dword ptr [0xae3cf8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bee1a RET */
}
__attribute__((noinline)) void fn_009bee20(X86 *RECOMP_CTX c) {
    {   /* 009bee20 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bee25u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9bee20u; recomp_jump(c, 0x9bee25u); return;
}
__attribute__((noinline)) void fn_009bee25(X86 *RECOMP_CTX c) {
    wr32(0xae3becu, (uint32_t)(c->r[0]));  /* 009bee25 MOV dword ptr [0xae3bec],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bee2a RET */
}
__attribute__((noinline)) void fn_009bee30(X86 *RECOMP_CTX c) {
    {   /* 009bee30 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bee35u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9bee30u; recomp_jump(c, 0x9bee35u); return;
}
__attribute__((noinline)) void fn_009bee35(X86 *RECOMP_CTX c) {
    wr32(0xae3c40u, (uint32_t)(c->r[0]));  /* 009bee35 MOV dword ptr [0xae3c40],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bee3a RET */
}
__attribute__((noinline)) void fn_009bee40(X86 *RECOMP_CTX c) {
    {   /* 009bee40 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bee45u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9bee40u; recomp_jump(c, 0x9bee45u); return;
}
__attribute__((noinline)) void fn_009bee45(X86 *RECOMP_CTX c) {
    wr32(0xae3c88u, (uint32_t)(c->r[0]));  /* 009bee45 MOV dword ptr [0xae3c88],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bee4a RET */
}
__attribute__((noinline)) void fn_009bee50(X86 *RECOMP_CTX c) {
    {   /* 009bee50 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bee55u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9bee50u; recomp_jump(c, 0x9bee55u); return;
}
__attribute__((noinline)) void fn_009bee55(X86 *RECOMP_CTX c) {
    wr32(0xae3c84u, (uint32_t)(c->r[0]));  /* 009bee55 MOV dword ptr [0xae3c84],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bee5a RET */
}
__attribute__((noinline)) void fn_009bee60(X86 *RECOMP_CTX c) {
    {   /* 009bee60 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bee65u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9bee60u; recomp_jump(c, 0x9bee65u); return;
}
__attribute__((noinline)) void fn_009bee65(X86 *RECOMP_CTX c) {
    wr32(0xae3cccu, (uint32_t)(c->r[0]));  /* 009bee65 MOV dword ptr [0xae3ccc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bee6a RET */
}
__attribute__((noinline)) void fn_009bee70(X86 *RECOMP_CTX c) {
    {   /* 009bee70 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bee75u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9bee70u; recomp_jump(c, 0x9bee75u); return;
}
__attribute__((noinline)) void fn_009bee75(X86 *RECOMP_CTX c) {
    wr32(0xae3c80u, (uint32_t)(c->r[0]));  /* 009bee75 MOV dword ptr [0xae3c80],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bee7a RET */
}
__attribute__((noinline)) void fn_009bee80(X86 *RECOMP_CTX c) {
    {   /* 009bee80 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bee85u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9bee80u; recomp_jump(c, 0x9bee85u); return;
}
__attribute__((noinline)) void fn_009bee85(X86 *RECOMP_CTX c) {
    wr32(0xae3c14u, (uint32_t)(c->r[0]));  /* 009bee85 MOV dword ptr [0xae3c14],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bee8a RET */
}
__attribute__((noinline)) void fn_009bee90(X86 *RECOMP_CTX c) {
    {   /* 009bee90 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bee95u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9bee90u; recomp_jump(c, 0x9bee95u); return;
}
__attribute__((noinline)) void fn_009bee95(X86 *RECOMP_CTX c) {
    wr32(0xae3cd4u, (uint32_t)(c->r[0]));  /* 009bee95 MOV dword ptr [0xae3cd4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bee9a RET */
}
__attribute__((noinline)) void fn_009beea0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae3cecu;  /* 009beea0 MOV ECX,0xae3cec */
    c->eip = 0x9beea5u; recomp_jump(c, 0x6f0c20u); return;  /* 009beea5 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009beeb0(X86 *RECOMP_CTX c) {
    {   /* 009beeb0 PUSH 0x3f99999a */
        uint32_t v_ = 0x3f99999au;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009beeb5 PUSH 0xa2a578 */
        uint32_t v_ = 0xa2a578u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae3cf0u;  /* 009beeba MOV ECX,0xae3cf0 */
    {   /* 009beebf CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9beec4u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9beebfu; recomp_jump(c, 0x9beec4u); return;
}
__attribute__((noinline)) void fn_009beec4(X86 *RECOMP_CTX c) {
    {   /* 009beec4 PUSH 0x9e8440 */
        uint32_t v_ = 0x9e8440u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009beec9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9beeceu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9beec9u; recomp_jump(c, 0x9beeceu); return;
}
__attribute__((noinline)) void fn_009beece(X86 *RECOMP_CTX c) {
    {   /* 009beece POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009beecf RET */
}
__attribute__((noinline)) void fn_009beed0(X86 *RECOMP_CTX c) {
    {   /* 009beed0 PUSH 0x3ca3d70a */
        uint32_t v_ = 0x3ca3d70au;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009beed5 PUSH 0xa2a58c */
        uint32_t v_ = 0xa2a58cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae3c54u;  /* 009beeda MOV ECX,0xae3c54 */
    {   /* 009beedf CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9beee4u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9beedfu; recomp_jump(c, 0x9beee4u); return;
}
__attribute__((noinline)) void fn_009beee4(X86 *RECOMP_CTX c) {
    {   /* 009beee4 PUSH 0x9e8450 */
        uint32_t v_ = 0x9e8450u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009beee9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9beeeeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9beee9u; recomp_jump(c, 0x9beeeeu); return;
}
__attribute__((noinline)) void fn_009beeee(X86 *RECOMP_CTX c) {
    {   /* 009beeee POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009beeef RET */
}
__attribute__((noinline)) void fn_009beef0(X86 *RECOMP_CTX c) {
    {   /* 009beef0 PUSH 0x40000000 */
        uint32_t v_ = 0x40000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009beef5 PUSH 0xa2a59c */
        uint32_t v_ = 0xa2a59cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae3c4cu;  /* 009beefa MOV ECX,0xae3c4c */
    {   /* 009beeff CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bef04u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9beeffu; recomp_jump(c, 0x9bef04u); return;
}
__attribute__((noinline)) void fn_009bef04(X86 *RECOMP_CTX c) {
    {   /* 009bef04 PUSH 0x9e8460 */
        uint32_t v_ = 0x9e8460u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009bef09 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9bef0eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9bef09u; recomp_jump(c, 0x9bef0eu); return;
}
__attribute__((noinline)) void fn_009bef0e(X86 *RECOMP_CTX c) {
    {   /* 009bef0e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bef0f RET */
}
__attribute__((noinline)) void fn_009bef10(X86 *RECOMP_CTX c) {
    {   /* 009bef10 PUSH 0x40a00000 */
        uint32_t v_ = 0x40a00000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009bef15 PUSH 0xa2a5ac */
        uint32_t v_ = 0xa2a5acu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae3cbcu;  /* 009bef1a MOV ECX,0xae3cbc */
    {   /* 009bef1f CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bef24u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9bef1fu; recomp_jump(c, 0x9bef24u); return;
}
__attribute__((noinline)) void fn_009bef24(X86 *RECOMP_CTX c) {
    {   /* 009bef24 PUSH 0x9e8470 */
        uint32_t v_ = 0x9e8470u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009bef29 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9bef2eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9bef29u; recomp_jump(c, 0x9bef2eu); return;
}
__attribute__((noinline)) void fn_009bef2e(X86 *RECOMP_CTX c) {
    {   /* 009bef2e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bef2f RET */
}
__attribute__((noinline)) void fn_009bef30(X86 *RECOMP_CTX c) {
    {   /* 009bef30 PUSH 0x40000000 */
        uint32_t v_ = 0x40000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009bef35 PUSH 0xa2a5c4 */
        uint32_t v_ = 0xa2a5c4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae3bf8u;  /* 009bef3a MOV ECX,0xae3bf8 */
    {   /* 009bef3f CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bef44u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9bef3fu; recomp_jump(c, 0x9bef44u); return;
}
__attribute__((noinline)) void fn_009bef44(X86 *RECOMP_CTX c) {
    {   /* 009bef44 PUSH 0x9e8480 */
        uint32_t v_ = 0x9e8480u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009bef49 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9bef4eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9bef49u; recomp_jump(c, 0x9bef4eu); return;
}
__attribute__((noinline)) void fn_009bef4e(X86 *RECOMP_CTX c) {
    {   /* 009bef4e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bef4f RET */
}
__attribute__((noinline)) void fn_009bef50(X86 *RECOMP_CTX c) {
    {   /* 009bef50 PUSH 0x41700000 */
        uint32_t v_ = 0x41700000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009bef55 PUSH 0xa2a5d8 */
        uint32_t v_ = 0xa2a5d8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae3c5cu;  /* 009bef5a MOV ECX,0xae3c5c */
    {   /* 009bef5f CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bef64u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9bef5fu; recomp_jump(c, 0x9bef64u); return;
}
__attribute__((noinline)) void fn_009bef64(X86 *RECOMP_CTX c) {
    {   /* 009bef64 PUSH 0x9e8490 */
        uint32_t v_ = 0x9e8490u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009bef69 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9bef6eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9bef69u; recomp_jump(c, 0x9bef6eu); return;
}
__attribute__((noinline)) void fn_009bef6e(X86 *RECOMP_CTX c) {
    {   /* 009bef6e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bef6f RET */
}
__attribute__((noinline)) void fn_009bef70(X86 *RECOMP_CTX c) {
    {   /* 009bef70 PUSH 0x40000000 */
        uint32_t v_ = 0x40000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009bef75 PUSH 0xa2a5ec */
        uint32_t v_ = 0xa2a5ecu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae3c94u;  /* 009bef7a MOV ECX,0xae3c94 */
    {   /* 009bef7f CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bef84u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9bef7fu; recomp_jump(c, 0x9bef84u); return;
}
__attribute__((noinline)) void fn_009bef84(X86 *RECOMP_CTX c) {
    {   /* 009bef84 PUSH 0x9e84a0 */
        uint32_t v_ = 0x9e84a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009bef89 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9bef8eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9bef89u; recomp_jump(c, 0x9bef8eu); return;
}
__attribute__((noinline)) void fn_009bef8e(X86 *RECOMP_CTX c) {
    {   /* 009bef8e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bef8f RET */
}
__attribute__((noinline)) void fn_009bef90(X86 *RECOMP_CTX c) {
    {   /* 009bef90 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009bef95 PUSH 0xa2a600 */
        uint32_t v_ = 0xa2a600u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae3cb4u;  /* 009bef9a MOV ECX,0xae3cb4 */
    {   /* 009bef9f CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9befa4u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9bef9fu; recomp_jump(c, 0x9befa4u); return;
}
__attribute__((noinline)) void fn_009befa4(X86 *RECOMP_CTX c) {
    {   /* 009befa4 PUSH 0x9e84b0 */
        uint32_t v_ = 0x9e84b0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009befa9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9befaeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9befa9u; recomp_jump(c, 0x9befaeu); return;
}
__attribute__((noinline)) void fn_009befae(X86 *RECOMP_CTX c) {
    {   /* 009befae POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009befaf RET */
}
__attribute__((noinline)) void fn_009befb0(X86 *RECOMP_CTX c) {
    {   /* 009befb0 PUSH 0x41700000 */
        uint32_t v_ = 0x41700000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009befb5 PUSH 0xa2a610 */
        uint32_t v_ = 0xa2a610u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae3ce4u;  /* 009befba MOV ECX,0xae3ce4 */
    {   /* 009befbf CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9befc4u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9befbfu; recomp_jump(c, 0x9befc4u); return;
}
__attribute__((noinline)) void fn_009befc4(X86 *RECOMP_CTX c) {
    {   /* 009befc4 PUSH 0x9e84c0 */
        uint32_t v_ = 0x9e84c0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009befc9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9befceu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9befc9u; recomp_jump(c, 0x9befceu); return;
}
__attribute__((noinline)) void fn_009befce(X86 *RECOMP_CTX c) {
    {   /* 009befce POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009befcf RET */
}
__attribute__((noinline)) void fn_009befd0(X86 *RECOMP_CTX c) {
    {   /* 009befd0 PUSH 0x40a00000 */
        uint32_t v_ = 0x40a00000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009befd5 PUSH 0xa2a620 */
        uint32_t v_ = 0xa2a620u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae3c30u;  /* 009befda MOV ECX,0xae3c30 */
    {   /* 009befdf CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9befe4u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9befdfu; recomp_jump(c, 0x9befe4u); return;
}
__attribute__((noinline)) void fn_009befe4(X86 *RECOMP_CTX c) {
    {   /* 009befe4 PUSH 0x9e84d0 */
        uint32_t v_ = 0x9e84d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009befe9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9befeeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9befe9u; recomp_jump(c, 0x9befeeu); return;
}
__attribute__((noinline)) void fn_009befee(X86 *RECOMP_CTX c) {
    {   /* 009befee POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009befef RET */
}
__attribute__((noinline)) void fn_009beff0(X86 *RECOMP_CTX c) {
    {   /* 009beff0 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009beff5 PUSH 0xa2a638 */
        uint32_t v_ = 0xa2a638u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae3c00u;  /* 009beffa MOV ECX,0xae3c00 */
    {   /* 009befff CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bf004u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9befffu; recomp_jump(c, 0x9bf004u); return;
}
__attribute__((noinline)) void fn_009bf004(X86 *RECOMP_CTX c) {
    {   /* 009bf004 PUSH 0x9e84e0 */
        uint32_t v_ = 0x9e84e0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009bf009 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9bf00eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9bf009u; recomp_jump(c, 0x9bf00eu); return;
}
__attribute__((noinline)) void fn_009bf00e(X86 *RECOMP_CTX c) {
    {   /* 009bf00e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bf00f RET */
}
__attribute__((noinline)) void fn_009bf010(X86 *RECOMP_CTX c) {
    {   /* 009bf010 PUSH 0x41700000 */
        uint32_t v_ = 0x41700000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009bf015 PUSH 0xa2a64c */
        uint32_t v_ = 0xa2a64cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae3ca4u;  /* 009bf01a MOV ECX,0xae3ca4 */
    {   /* 009bf01f CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bf024u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9bf01fu; recomp_jump(c, 0x9bf024u); return;
}
__attribute__((noinline)) void fn_009bf024(X86 *RECOMP_CTX c) {
    {   /* 009bf024 PUSH 0x9e84f0 */
        uint32_t v_ = 0x9e84f0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009bf029 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9bf02eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9bf029u; recomp_jump(c, 0x9bf02eu); return;
}
__attribute__((noinline)) void fn_009bf02e(X86 *RECOMP_CTX c) {
    {   /* 009bf02e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bf02f RET */
}
__attribute__((noinline)) void fn_009bf030(X86 *RECOMP_CTX c) {
    {   /* 009bf030 PUSH 0x3fb33333 */
        uint32_t v_ = 0x3fb33333u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009bf035 PUSH 0xa2a660 */
        uint32_t v_ = 0xa2a660u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae3bf0u;  /* 009bf03a MOV ECX,0xae3bf0 */
    {   /* 009bf03f CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bf044u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9bf03fu; recomp_jump(c, 0x9bf044u); return;
}
__attribute__((noinline)) void fn_009bf044(X86 *RECOMP_CTX c) {
    {   /* 009bf044 PUSH 0x9e8500 */
        uint32_t v_ = 0x9e8500u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009bf049 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9bf04eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9bf049u; recomp_jump(c, 0x9bf04eu); return;
}
__attribute__((noinline)) void fn_009bf04e(X86 *RECOMP_CTX c) {
    {   /* 009bf04e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bf04f RET */
}
__attribute__((noinline)) void fn_009bf050(X86 *RECOMP_CTX c) {
    {   /* 009bf050 PUSH 0x3f19999a */
        uint32_t v_ = 0x3f19999au;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009bf055 PUSH 0xa2a674 */
        uint32_t v_ = 0xa2a674u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae3c44u;  /* 009bf05a MOV ECX,0xae3c44 */
    {   /* 009bf05f CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bf064u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9bf05fu; recomp_jump(c, 0x9bf064u); return;
}
__attribute__((noinline)) void fn_009bf064(X86 *RECOMP_CTX c) {
    {   /* 009bf064 PUSH 0x9e8510 */
        uint32_t v_ = 0x9e8510u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009bf069 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9bf06eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9bf069u; recomp_jump(c, 0x9bf06eu); return;
}
__attribute__((noinline)) void fn_009bf06e(X86 *RECOMP_CTX c) {
    {   /* 009bf06e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bf06f RET */
}
__attribute__((noinline)) void fn_009bf070(X86 *RECOMP_CTX c) {
    {   /* 009bf070 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009bf072 PUSH 0xa2a688 */
        uint32_t v_ = 0xa2a688u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae3c8cu;  /* 009bf077 MOV ECX,0xae3c8c */
    {   /* 009bf07c CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bf081u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9bf07cu; recomp_jump(c, 0x9bf081u); return;
}
__attribute__((noinline)) void fn_009bf081(X86 *RECOMP_CTX c) {
    {   /* 009bf081 PUSH 0x9e8520 */
        uint32_t v_ = 0x9e8520u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009bf086 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9bf08bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9bf086u; recomp_jump(c, 0x9bf08bu); return;
}
__attribute__((noinline)) void fn_009bf08b(X86 *RECOMP_CTX c) {
    {   /* 009bf08b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bf08c RET */
}
__attribute__((noinline)) void fn_009bf090(X86 *RECOMP_CTX c) {
    {   /* 009bf090 PUSH 0xa */
        uint32_t v_ = 0xau;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009bf092 PUSH 0xa2a6a4 */
        uint32_t v_ = 0xa2a6a4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae3cc4u;  /* 009bf097 MOV ECX,0xae3cc4 */
    {   /* 009bf09c CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bf0a1u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9bf09cu; recomp_jump(c, 0x9bf0a1u); return;
}
__attribute__((noinline)) void fn_009bf0a1(X86 *RECOMP_CTX c) {
    {   /* 009bf0a1 PUSH 0x9e8530 */
        uint32_t v_ = 0x9e8530u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009bf0a6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9bf0abu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9bf0a6u; recomp_jump(c, 0x9bf0abu); return;
}
__attribute__((noinline)) void fn_009bf0ab(X86 *RECOMP_CTX c) {
    {   /* 009bf0ab POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bf0ac RET */
}
__attribute__((noinline)) void fn_009bf0b0(X86 *RECOMP_CTX c) {
    {   /* 009bf0b0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009bf0b2 PUSH 0xa2a6c0 */
        uint32_t v_ = 0xa2a6c0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae3cacu;  /* 009bf0b7 MOV ECX,0xae3cac */
    {   /* 009bf0bc CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bf0c1u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9bf0bcu; recomp_jump(c, 0x9bf0c1u); return;
}
__attribute__((noinline)) void fn_009bf0c1(X86 *RECOMP_CTX c) {
    {   /* 009bf0c1 PUSH 0x9e8540 */
        uint32_t v_ = 0x9e8540u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009bf0c6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9bf0cbu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9bf0c6u; recomp_jump(c, 0x9bf0cbu); return;
}
__attribute__((noinline)) void fn_009bf0cb(X86 *RECOMP_CTX c) {
    {   /* 009bf0cb POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bf0cc RET */
}
__attribute__((noinline)) void fn_009bf0d0(X86 *RECOMP_CTX c) {
    {   /* 009bf0d0 PUSH 0xa */
        uint32_t v_ = 0xau;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009bf0d2 PUSH 0xa2a6dc */
        uint32_t v_ = 0xa2a6dcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae3c78u;  /* 009bf0d7 MOV ECX,0xae3c78 */
    {   /* 009bf0dc CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bf0e1u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9bf0dcu; recomp_jump(c, 0x9bf0e1u); return;
}
__attribute__((noinline)) void fn_009bf0e1(X86 *RECOMP_CTX c) {
    {   /* 009bf0e1 PUSH 0x9e8550 */
        uint32_t v_ = 0x9e8550u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009bf0e6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9bf0ebu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9bf0e6u; recomp_jump(c, 0x9bf0ebu); return;
}
__attribute__((noinline)) void fn_009bf0eb(X86 *RECOMP_CTX c) {
    {   /* 009bf0eb POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bf0ec RET */
}
__attribute__((noinline)) void fn_009bf0f0(X86 *RECOMP_CTX c) {
    {   /* 009bf0f0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009bf0f2 PUSH 0xa2a6f8 */
        uint32_t v_ = 0xa2a6f8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae3cdcu;  /* 009bf0f7 MOV ECX,0xae3cdc */
    {   /* 009bf0fc CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bf101u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9bf0fcu; recomp_jump(c, 0x9bf101u); return;
}
__attribute__((noinline)) void fn_009bf101(X86 *RECOMP_CTX c) {
    {   /* 009bf101 PUSH 0x9e8560 */
        uint32_t v_ = 0x9e8560u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009bf106 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9bf10bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9bf106u; recomp_jump(c, 0x9bf10bu); return;
}
__attribute__((noinline)) void fn_009bf10b(X86 *RECOMP_CTX c) {
    {   /* 009bf10b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bf10c RET */
}
__attribute__((noinline)) void fn_009bf110(X86 *RECOMP_CTX c) {
    {   /* 009bf110 PUSH 0x447a0000 */
        uint32_t v_ = 0x447a0000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009bf115 PUSH 0xa2a714 */
        uint32_t v_ = 0xa2a714u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae3c64u;  /* 009bf11a MOV ECX,0xae3c64 */
    {   /* 009bf11f CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bf124u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9bf11fu; recomp_jump(c, 0x9bf124u); return;
}
__attribute__((noinline)) void fn_009bf124(X86 *RECOMP_CTX c) {
    {   /* 009bf124 PUSH 0x9e8570 */
        uint32_t v_ = 0x9e8570u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009bf129 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9bf12eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9bf129u; recomp_jump(c, 0x9bf12eu); return;
}
__attribute__((noinline)) void fn_009bf12e(X86 *RECOMP_CTX c) {
    {   /* 009bf12e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bf12f RET */
}
__attribute__((noinline)) void fn_009bf130(X86 *RECOMP_CTX c) {
    {   /* 009bf130 PUSH 0xa07684 */
        uint32_t v_ = 0xa07684u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009bf135 PUSH 0xa2a730 */
        uint32_t v_ = 0xa2a730u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae3c38u;  /* 009bf13a MOV ECX,0xae3c38 */
    {   /* 009bf13f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bf144u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9bf13fu; recomp_jump(c, 0x9bf144u); return;
}
__attribute__((noinline)) void fn_009bf144(X86 *RECOMP_CTX c) {
    {   /* 009bf144 PUSH 0x9e8580 */
        uint32_t v_ = 0x9e8580u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009bf149 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9bf14eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9bf149u; recomp_jump(c, 0x9bf14eu); return;
}
__attribute__((noinline)) void fn_009bf14e(X86 *RECOMP_CTX c) {
    {   /* 009bf14e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bf14f RET */
}
__attribute__((noinline)) void fn_009bf150(X86 *RECOMP_CTX c) {
    {   /* 009bf150 PUSH 0xa2a748 */
        uint32_t v_ = 0xa2a748u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009bf155 PUSH 0xa2a738 */
        uint32_t v_ = 0xa2a738u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae3c6cu;  /* 009bf15a MOV ECX,0xae3c6c */
    {   /* 009bf15f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bf164u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9bf15fu; recomp_jump(c, 0x9bf164u); return;
}
__attribute__((noinline)) void fn_009bf164(X86 *RECOMP_CTX c) {
    {   /* 009bf164 PUSH 0x9e8590 */
        uint32_t v_ = 0x9e8590u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009bf169 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9bf16eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9bf169u; recomp_jump(c, 0x9bf16eu); return;
}
__attribute__((noinline)) void fn_009bf16e(X86 *RECOMP_CTX c) {
    {   /* 009bf16e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bf16f RET */
}
__attribute__((noinline)) void fn_009bf170(X86 *RECOMP_CTX c) {
    {   /* 009bf170 PUSH 0xa2a76c */
        uint32_t v_ = 0xa2a76cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009bf175 PUSH 0xa2a760 */
        uint32_t v_ = 0xa2a760u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae3c9cu;  /* 009bf17a MOV ECX,0xae3c9c */
    {   /* 009bf17f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bf184u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9bf17fu; recomp_jump(c, 0x9bf184u); return;
}
__attribute__((noinline)) void fn_009bf184(X86 *RECOMP_CTX c) {
    {   /* 009bf184 PUSH 0x9e85a0 */
        uint32_t v_ = 0x9e85a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009bf189 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9bf18eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9bf189u; recomp_jump(c, 0x9bf18eu); return;
}
__attribute__((noinline)) void fn_009bf18e(X86 *RECOMP_CTX c) {
    {   /* 009bf18e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bf18f RET */
}
__attribute__((noinline)) void fn_009bf190(X86 *RECOMP_CTX c) {
    {   /* 009bf190 PUSH 0xa2a78c */
        uint32_t v_ = 0xa2a78cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009bf195 PUSH 0xa2a77c */
        uint32_t v_ = 0xa2a77cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae3bdcu;  /* 009bf19a MOV ECX,0xae3bdc */
    {   /* 009bf19f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bf1a4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9bf19fu; recomp_jump(c, 0x9bf1a4u); return;
}
__attribute__((noinline)) void fn_009bf1a4(X86 *RECOMP_CTX c) {
    {   /* 009bf1a4 PUSH 0x9e85b0 */
        uint32_t v_ = 0x9e85b0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009bf1a9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9bf1aeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9bf1a9u; recomp_jump(c, 0x9bf1aeu); return;
}
__attribute__((noinline)) void fn_009bf1ae(X86 *RECOMP_CTX c) {
    {   /* 009bf1ae POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bf1af RET */
}
__attribute__((noinline)) void fn_009bf1b0(X86 *RECOMP_CTX c) {
    {   /* 009bf1b0 PUSH 0xa2a7a4 */
        uint32_t v_ = 0xa2a7a4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009bf1b5 PUSH 0xa2a79c */
        uint32_t v_ = 0xa2a79cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae3c20u;  /* 009bf1ba MOV ECX,0xae3c20 */
    {   /* 009bf1bf CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bf1c4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9bf1bfu; recomp_jump(c, 0x9bf1c4u); return;
}
__attribute__((noinline)) void fn_009bf1c4(X86 *RECOMP_CTX c) {
    {   /* 009bf1c4 PUSH 0x9e85c0 */
        uint32_t v_ = 0x9e85c0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009bf1c9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9bf1ceu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9bf1c9u; recomp_jump(c, 0x9bf1ceu); return;
}
__attribute__((noinline)) void fn_009bf1ce(X86 *RECOMP_CTX c) {
    {   /* 009bf1ce POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bf1cf RET */
}
__attribute__((noinline)) void fn_009bf1d0(X86 *RECOMP_CTX c) {
    {   /* 009bf1d0 PUSH 0xa2a7b0 */
        uint32_t v_ = 0xa2a7b0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009bf1d5 PUSH 0xa2a7a8 */
        uint32_t v_ = 0xa2a7a8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae3c28u;  /* 009bf1da MOV ECX,0xae3c28 */
    {   /* 009bf1df CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bf1e4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9bf1dfu; recomp_jump(c, 0x9bf1e4u); return;
}
__attribute__((noinline)) void fn_009bf1e4(X86 *RECOMP_CTX c) {
    {   /* 009bf1e4 PUSH 0x9e85d0 */
        uint32_t v_ = 0x9e85d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009bf1e9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9bf1eeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9bf1e9u; recomp_jump(c, 0x9bf1eeu); return;
}
__attribute__((noinline)) void fn_009bf1ee(X86 *RECOMP_CTX c) {
    {   /* 009bf1ee POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bf1ef RET */
}
__attribute__((noinline)) void fn_009bf1f0(X86 *RECOMP_CTX c) {
    {   /* 009bf1f0 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bf1f5u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9bf1f0u; recomp_jump(c, 0x9bf1f5u); return;
}
__attribute__((noinline)) void fn_009bf1f5(X86 *RECOMP_CTX c) {
    wr32(0xae3d48u, (uint32_t)(c->r[0]));  /* 009bf1f5 MOV dword ptr [0xae3d48],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bf1fa RET */
}
__attribute__((noinline)) void fn_009bf200(X86 *RECOMP_CTX c) {
    {   /* 009bf200 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bf205u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9bf200u; recomp_jump(c, 0x9bf205u); return;
}
__attribute__((noinline)) void fn_009bf205(X86 *RECOMP_CTX c) {
    wr32(0xae3d2cu, (uint32_t)(c->r[0]));  /* 009bf205 MOV dword ptr [0xae3d2c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bf20a RET */
}
__attribute__((noinline)) void fn_009bf210(X86 *RECOMP_CTX c) {
    {   /* 009bf210 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bf215u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9bf210u; recomp_jump(c, 0x9bf215u); return;
}
__attribute__((noinline)) void fn_009bf215(X86 *RECOMP_CTX c) {
    wr32(0xae3d44u, (uint32_t)(c->r[0]));  /* 009bf215 MOV dword ptr [0xae3d44],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bf21a RET */
}
__attribute__((noinline)) void fn_009bf220(X86 *RECOMP_CTX c) {
    {   /* 009bf220 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bf225u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9bf220u; recomp_jump(c, 0x9bf225u); return;
}
__attribute__((noinline)) void fn_009bf225(X86 *RECOMP_CTX c) {
    wr32(0xae3de0u, (uint32_t)(c->r[0]));  /* 009bf225 MOV dword ptr [0xae3de0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bf22a RET */
}
__attribute__((noinline)) void fn_009bf230(X86 *RECOMP_CTX c) {
    {   /* 009bf230 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bf235u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9bf230u; recomp_jump(c, 0x9bf235u); return;
}
__attribute__((noinline)) void fn_009bf235(X86 *RECOMP_CTX c) {
    wr32(0xae3d70u, (uint32_t)(c->r[0]));  /* 009bf235 MOV dword ptr [0xae3d70],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bf23a RET */
}
__attribute__((noinline)) void fn_009bf240(X86 *RECOMP_CTX c) {
    {   /* 009bf240 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bf245u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9bf240u; recomp_jump(c, 0x9bf245u); return;
}
__attribute__((noinline)) void fn_009bf245(X86 *RECOMP_CTX c) {
    wr32(0xae3d20u, (uint32_t)(c->r[0]));  /* 009bf245 MOV dword ptr [0xae3d20],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bf24a RET */
}
__attribute__((noinline)) void fn_009bf250(X86 *RECOMP_CTX c) {
    {   /* 009bf250 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bf255u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9bf250u; recomp_jump(c, 0x9bf255u); return;
}
__attribute__((noinline)) void fn_009bf255(X86 *RECOMP_CTX c) {
    wr32(0xae3df4u, (uint32_t)(c->r[0]));  /* 009bf255 MOV dword ptr [0xae3df4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bf25a RET */
}
__attribute__((noinline)) void fn_009bf260(X86 *RECOMP_CTX c) {
    {   /* 009bf260 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bf265u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9bf260u; recomp_jump(c, 0x9bf265u); return;
}
__attribute__((noinline)) void fn_009bf265(X86 *RECOMP_CTX c) {
    wr32(0xae3d34u, (uint32_t)(c->r[0]));  /* 009bf265 MOV dword ptr [0xae3d34],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bf26a RET */
}
__attribute__((noinline)) void fn_009bf270(X86 *RECOMP_CTX c) {
    {   /* 009bf270 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bf275u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9bf270u; recomp_jump(c, 0x9bf275u); return;
}
__attribute__((noinline)) void fn_009bf275(X86 *RECOMP_CTX c) {
    wr32(0xae3d3cu, (uint32_t)(c->r[0]));  /* 009bf275 MOV dword ptr [0xae3d3c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bf27a RET */
}
__attribute__((noinline)) void fn_009bf280(X86 *RECOMP_CTX c) {
    {   /* 009bf280 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bf285u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9bf280u; recomp_jump(c, 0x9bf285u); return;
}
__attribute__((noinline)) void fn_009bf285(X86 *RECOMP_CTX c) {
    wr32(0xae3df8u, (uint32_t)(c->r[0]));  /* 009bf285 MOV dword ptr [0xae3df8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bf28a RET */
}
__attribute__((noinline)) void fn_009bf290(X86 *RECOMP_CTX c) {
    {   /* 009bf290 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bf295u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9bf290u; recomp_jump(c, 0x9bf295u); return;
}
__attribute__((noinline)) void fn_009bf295(X86 *RECOMP_CTX c) {
    wr32(0xae3dd8u, (uint32_t)(c->r[0]));  /* 009bf295 MOV dword ptr [0xae3dd8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bf29a RET */
}
__attribute__((noinline)) void fn_009bf2a0(X86 *RECOMP_CTX c) {
    {   /* 009bf2a0 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bf2a5u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9bf2a0u; recomp_jump(c, 0x9bf2a5u); return;
}
__attribute__((noinline)) void fn_009bf2a5(X86 *RECOMP_CTX c) {
    wr32(0xae3d38u, (uint32_t)(c->r[0]));  /* 009bf2a5 MOV dword ptr [0xae3d38],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bf2aa RET */
}
__attribute__((noinline)) void fn_009bf2b0(X86 *RECOMP_CTX c) {
    {   /* 009bf2b0 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bf2b5u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9bf2b0u; recomp_jump(c, 0x9bf2b5u); return;
}
__attribute__((noinline)) void fn_009bf2b5(X86 *RECOMP_CTX c) {
    wr32(0xae3df0u, (uint32_t)(c->r[0]));  /* 009bf2b5 MOV dword ptr [0xae3df0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bf2ba RET */
}
__attribute__((noinline)) void fn_009bf2c0(X86 *RECOMP_CTX c) {
    {   /* 009bf2c0 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bf2c5u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9bf2c0u; recomp_jump(c, 0x9bf2c5u); return;
}
__attribute__((noinline)) void fn_009bf2c5(X86 *RECOMP_CTX c) {
    wr32(0xae3d30u, (uint32_t)(c->r[0]));  /* 009bf2c5 MOV dword ptr [0xae3d30],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bf2ca RET */
}
__attribute__((noinline)) void fn_009bf2d0(X86 *RECOMP_CTX c) {
    {   /* 009bf2d0 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bf2d5u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9bf2d0u; recomp_jump(c, 0x9bf2d5u); return;
}
__attribute__((noinline)) void fn_009bf2d5(X86 *RECOMP_CTX c) {
    wr32(0xae3d4cu, (uint32_t)(c->r[0]));  /* 009bf2d5 MOV dword ptr [0xae3d4c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bf2da RET */
}
__attribute__((noinline)) void fn_009bf2e0(X86 *RECOMP_CTX c) {
    {   /* 009bf2e0 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bf2e5u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9bf2e0u; recomp_jump(c, 0x9bf2e5u); return;
}
__attribute__((noinline)) void fn_009bf2e5(X86 *RECOMP_CTX c) {
    wr32(0xae3d84u, (uint32_t)(c->r[0]));  /* 009bf2e5 MOV dword ptr [0xae3d84],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bf2ea RET */
}
__attribute__((noinline)) void fn_009bf2f0(X86 *RECOMP_CTX c) {
    {   /* 009bf2f0 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bf2f5u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9bf2f0u; recomp_jump(c, 0x9bf2f5u); return;
}
__attribute__((noinline)) void fn_009bf2f5(X86 *RECOMP_CTX c) {
    wr32(0xae3d80u, (uint32_t)(c->r[0]));  /* 009bf2f5 MOV dword ptr [0xae3d80],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bf2fa RET */
}
__attribute__((noinline)) void fn_009bf300(X86 *RECOMP_CTX c) {
    {   /* 009bf300 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bf305u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9bf300u; recomp_jump(c, 0x9bf305u); return;
}
__attribute__((noinline)) void fn_009bf305(X86 *RECOMP_CTX c) {
    wr32(0xae3dd4u, (uint32_t)(c->r[0]));  /* 009bf305 MOV dword ptr [0xae3dd4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bf30a RET */
}
__attribute__((noinline)) void fn_009bf310(X86 *RECOMP_CTX c) {
    {   /* 009bf310 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bf315u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9bf310u; recomp_jump(c, 0x9bf315u); return;
}
__attribute__((noinline)) void fn_009bf315(X86 *RECOMP_CTX c) {
    wr32(0xae3d74u, (uint32_t)(c->r[0]));  /* 009bf315 MOV dword ptr [0xae3d74],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bf31a RET */
}
__attribute__((noinline)) void fn_009bf320(X86 *RECOMP_CTX c) {
    {   /* 009bf320 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bf325u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9bf320u; recomp_jump(c, 0x9bf325u); return;
}
__attribute__((noinline)) void fn_009bf325(X86 *RECOMP_CTX c) {
    wr32(0xae3d40u, (uint32_t)(c->r[0]));  /* 009bf325 MOV dword ptr [0xae3d40],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bf32a RET */
}
__attribute__((noinline)) void fn_009bf330(X86 *RECOMP_CTX c) {
    {   /* 009bf330 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bf335u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9bf330u; recomp_jump(c, 0x9bf335u); return;
}
__attribute__((noinline)) void fn_009bf335(X86 *RECOMP_CTX c) {
    wr32(0xae3ddcu, (uint32_t)(c->r[0]));  /* 009bf335 MOV dword ptr [0xae3ddc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bf33a RET */
}
__attribute__((noinline)) void fn_009bf340(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae3decu;  /* 009bf340 MOV ECX,0xae3dec */
    c->eip = 0x9bf345u; recomp_jump(c, 0x6f0c20u); return;  /* 009bf345 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009bf350(X86 *RECOMP_CTX c) {
    {   /* 009bf350 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009bf352 PUSH 0xa2b614 */
        uint32_t v_ = 0xa2b614u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae3d88u;  /* 009bf357 MOV ECX,0xae3d88 */
    {   /* 009bf35c CALL 0x4042f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bf361u);
        recomp_call(c, 0x4042f0u);
    }
    c->eip = 0x9bf35cu; recomp_jump(c, 0x9bf361u); return;
}
__attribute__((noinline)) void fn_009bf361(X86 *RECOMP_CTX c) {
    {   /* 009bf361 PUSH 0x9e85e0 */
        uint32_t v_ = 0x9e85e0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009bf366 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9bf36bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9bf366u; recomp_jump(c, 0x9bf36bu); return;
}
__attribute__((noinline)) void fn_009bf36b(X86 *RECOMP_CTX c) {
    {   /* 009bf36b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bf36c RET */
}
__attribute__((noinline)) void fn_009bf370(X86 *RECOMP_CTX c) {
    {   /* 009bf370 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009bf372 PUSH 0xa2b62c */
        uint32_t v_ = 0xa2b62cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae3d58u;  /* 009bf377 MOV ECX,0xae3d58 */
    {   /* 009bf37c CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bf381u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9bf37cu; recomp_jump(c, 0x9bf381u); return;
}
__attribute__((noinline)) void fn_009bf381(X86 *RECOMP_CTX c) {
    {   /* 009bf381 PUSH 0x9e85f0 */
        uint32_t v_ = 0x9e85f0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009bf386 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9bf38bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9bf386u; recomp_jump(c, 0x9bf38bu); return;
}
__attribute__((noinline)) void fn_009bf38b(X86 *RECOMP_CTX c) {
    {   /* 009bf38b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bf38c RET */
}
__attribute__((noinline)) void fn_009bf390(X86 *RECOMP_CTX c) {
    {   /* 009bf390 PUSH 0x3ecccccd */
        uint32_t v_ = 0x3ecccccdu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009bf395 PUSH 0xa2b644 */
        uint32_t v_ = 0xa2b644u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae3d50u;  /* 009bf39a MOV ECX,0xae3d50 */
    {   /* 009bf39f CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bf3a4u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9bf39fu; recomp_jump(c, 0x9bf3a4u); return;
}
__attribute__((noinline)) void fn_009bf3a4(X86 *RECOMP_CTX c) {
    {   /* 009bf3a4 PUSH 0x9e8600 */
        uint32_t v_ = 0x9e8600u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009bf3a9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9bf3aeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9bf3a9u; recomp_jump(c, 0x9bf3aeu); return;
}
__attribute__((noinline)) void fn_009bf3ae(X86 *RECOMP_CTX c) {
    {   /* 009bf3ae POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bf3af RET */
}
__attribute__((noinline)) void fn_009bf3b0(X86 *RECOMP_CTX c) {
    {   /* 009bf3b0 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009bf3b5 PUSH 0xa2b65c */
        uint32_t v_ = 0xa2b65cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae3d68u;  /* 009bf3ba MOV ECX,0xae3d68 */
    {   /* 009bf3bf CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bf3c4u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9bf3bfu; recomp_jump(c, 0x9bf3c4u); return;
}
__attribute__((noinline)) void fn_009bf3c4(X86 *RECOMP_CTX c) {
    {   /* 009bf3c4 PUSH 0x9e8610 */
        uint32_t v_ = 0x9e8610u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009bf3c9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9bf3ceu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9bf3c9u; recomp_jump(c, 0x9bf3ceu); return;
}
__attribute__((noinline)) void fn_009bf3ce(X86 *RECOMP_CTX c) {
    {   /* 009bf3ce POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bf3cf RET */
}
__attribute__((noinline)) void fn_009bf3d0(X86 *RECOMP_CTX c) {
    {   /* 009bf3d0 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009bf3d2 PUSH 0xa2b674 */
        uint32_t v_ = 0xa2b674u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae3dccu;  /* 009bf3d7 MOV ECX,0xae3dcc */
    {   /* 009bf3dc CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bf3e1u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9bf3dcu; recomp_jump(c, 0x9bf3e1u); return;
}
__attribute__((noinline)) void fn_009bf3e1(X86 *RECOMP_CTX c) {
    {   /* 009bf3e1 PUSH 0x9e8620 */
        uint32_t v_ = 0x9e8620u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009bf3e6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9bf3ebu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9bf3e6u; recomp_jump(c, 0x9bf3ebu); return;
}
__attribute__((noinline)) void fn_009bf3eb(X86 *RECOMP_CTX c) {
    {   /* 009bf3eb POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bf3ec RET */
}
__attribute__((noinline)) void fn_009bf3f0(X86 *RECOMP_CTX c) {
    {   /* 009bf3f0 PUSH 0x3f400000 */
        uint32_t v_ = 0x3f400000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009bf3f5 PUSH 0xa2b694 */
        uint32_t v_ = 0xa2b694u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae3d60u;  /* 009bf3fa MOV ECX,0xae3d60 */
    {   /* 009bf3ff CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bf404u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9bf3ffu; recomp_jump(c, 0x9bf404u); return;
}
__attribute__((noinline)) void fn_009bf404(X86 *RECOMP_CTX c) {
    {   /* 009bf404 PUSH 0x9e8630 */
        uint32_t v_ = 0x9e8630u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009bf409 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9bf40eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9bf409u; recomp_jump(c, 0x9bf40eu); return;
}
__attribute__((noinline)) void fn_009bf40e(X86 *RECOMP_CTX c) {
    {   /* 009bf40e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bf40f RET */
}
__attribute__((noinline)) void fn_009bf410(X86 *RECOMP_CTX c) {
    {   /* 009bf410 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009bf412 PUSH 0xa2b6ac */
        uint32_t v_ = 0xa2b6acu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae3d24u;  /* 009bf417 MOV ECX,0xae3d24 */
    {   /* 009bf41c CALL 0x4042f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bf421u);
        recomp_call(c, 0x4042f0u);
    }
    c->eip = 0x9bf41cu; recomp_jump(c, 0x9bf421u); return;
}
__attribute__((noinline)) void fn_009bf421(X86 *RECOMP_CTX c) {
    {   /* 009bf421 PUSH 0x9e8640 */
        uint32_t v_ = 0x9e8640u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009bf426 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9bf42bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9bf426u; recomp_jump(c, 0x9bf42bu); return;
}
__attribute__((noinline)) void fn_009bf42b(X86 *RECOMP_CTX c) {
    {   /* 009bf42b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bf42c RET */
}
__attribute__((noinline)) void fn_009bf430(X86 *RECOMP_CTX c) {
    {   /* 009bf430 PUSH 0x15 */
        uint32_t v_ = 0x15u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009bf432 PUSH 0xa2b6cc */
        uint32_t v_ = 0xa2b6ccu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae3d78u;  /* 009bf437 MOV ECX,0xae3d78 */
    {   /* 009bf43c CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bf441u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9bf43cu; recomp_jump(c, 0x9bf441u); return;
}
__attribute__((noinline)) void fn_009bf441(X86 *RECOMP_CTX c) {
    {   /* 009bf441 PUSH 0x9e8650 */
        uint32_t v_ = 0x9e8650u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009bf446 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9bf44bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9bf446u; recomp_jump(c, 0x9bf44bu); return;
}
__attribute__((noinline)) void fn_009bf44b(X86 *RECOMP_CTX c) {
    {   /* 009bf44b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bf44c RET */
}
__attribute__((noinline)) void fn_009bf450(X86 *RECOMP_CTX c) {
    {   /* 009bf450 PUSH 0x28 */
        uint32_t v_ = 0x28u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009bf452 PUSH 0xa2b6e8 */
        uint32_t v_ = 0xa2b6e8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae3d18u;  /* 009bf457 MOV ECX,0xae3d18 */
    {   /* 009bf45c CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bf461u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9bf45cu; recomp_jump(c, 0x9bf461u); return;
}
__attribute__((noinline)) void fn_009bf461(X86 *RECOMP_CTX c) {
    {   /* 009bf461 PUSH 0x9e8660 */
        uint32_t v_ = 0x9e8660u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009bf466 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9bf46bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9bf466u; recomp_jump(c, 0x9bf46bu); return;
}
__attribute__((noinline)) void fn_009bf46b(X86 *RECOMP_CTX c) {
    {   /* 009bf46b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bf46c RET */
}
__attribute__((noinline)) void fn_009bf470(X86 *RECOMP_CTX c) {
    {   /* 009bf470 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009bf472 PUSH 0xa2b700 */
        uint32_t v_ = 0xa2b700u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae3de4u;  /* 009bf477 MOV ECX,0xae3de4 */
    {   /* 009bf47c CALL 0x4042f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bf481u);
        recomp_call(c, 0x4042f0u);
    }
    c->eip = 0x9bf47cu; recomp_jump(c, 0x9bf481u); return;
}
__attribute__((noinline)) void fn_009bf481(X86 *RECOMP_CTX c) {
    {   /* 009bf481 PUSH 0x9e8670 */
        uint32_t v_ = 0x9e8670u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009bf486 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9bf48bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9bf486u; recomp_jump(c, 0x9bf48bu); return;
}
__attribute__((noinline)) void fn_009bf48b(X86 *RECOMP_CTX c) {
    {   /* 009bf48b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bf48c RET */
}
__attribute__((noinline)) void fn_009bf490(X86 *RECOMP_CTX c) {
    {   /* 009bf490 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bf495u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9bf490u; recomp_jump(c, 0x9bf495u); return;
}
__attribute__((noinline)) void fn_009bf495(X86 *RECOMP_CTX c) {
    wr32(0xae3e20u, (uint32_t)(c->r[0]));  /* 009bf495 MOV dword ptr [0xae3e20],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bf49a RET */
}
__attribute__((noinline)) void fn_009bf4a0(X86 *RECOMP_CTX c) {
    {   /* 009bf4a0 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bf4a5u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9bf4a0u; recomp_jump(c, 0x9bf4a5u); return;
}
__attribute__((noinline)) void fn_009bf4a5(X86 *RECOMP_CTX c) {
    wr32(0xae3e04u, (uint32_t)(c->r[0]));  /* 009bf4a5 MOV dword ptr [0xae3e04],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bf4aa RET */
}
__attribute__((noinline)) void fn_009bf4b0(X86 *RECOMP_CTX c) {
    {   /* 009bf4b0 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bf4b5u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9bf4b0u; recomp_jump(c, 0x9bf4b5u); return;
}
__attribute__((noinline)) void fn_009bf4b5(X86 *RECOMP_CTX c) {
    wr32(0xae3e1cu, (uint32_t)(c->r[0]));  /* 009bf4b5 MOV dword ptr [0xae3e1c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bf4ba RET */
}
__attribute__((noinline)) void fn_009bf4c0(X86 *RECOMP_CTX c) {
    {   /* 009bf4c0 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bf4c5u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9bf4c0u; recomp_jump(c, 0x9bf4c5u); return;
}
__attribute__((noinline)) void fn_009bf4c5(X86 *RECOMP_CTX c) {
    wr32(0xae3e54u, (uint32_t)(c->r[0]));  /* 009bf4c5 MOV dword ptr [0xae3e54],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bf4ca RET */
}
__attribute__((noinline)) void fn_009bf4d0(X86 *RECOMP_CTX c) {
    {   /* 009bf4d0 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bf4d5u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9bf4d0u; recomp_jump(c, 0x9bf4d5u); return;
}
__attribute__((noinline)) void fn_009bf4d5(X86 *RECOMP_CTX c) {
    wr32(0xae3e28u, (uint32_t)(c->r[0]));  /* 009bf4d5 MOV dword ptr [0xae3e28],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bf4da RET */
}
__attribute__((noinline)) void fn_009bf4e0(X86 *RECOMP_CTX c) {
    {   /* 009bf4e0 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bf4e5u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9bf4e0u; recomp_jump(c, 0x9bf4e5u); return;
}
__attribute__((noinline)) void fn_009bf4e5(X86 *RECOMP_CTX c) {
    wr32(0xae3e00u, (uint32_t)(c->r[0]));  /* 009bf4e5 MOV dword ptr [0xae3e00],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bf4ea RET */
}
__attribute__((noinline)) void fn_009bf4f0(X86 *RECOMP_CTX c) {
    {   /* 009bf4f0 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bf4f5u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9bf4f0u; recomp_jump(c, 0x9bf4f5u); return;
}
__attribute__((noinline)) void fn_009bf4f5(X86 *RECOMP_CTX c) {
    wr32(0xae3e60u, (uint32_t)(c->r[0]));  /* 009bf4f5 MOV dword ptr [0xae3e60],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bf4fa RET */
}
__attribute__((noinline)) void fn_009bf500(X86 *RECOMP_CTX c) {
    {   /* 009bf500 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bf505u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9bf500u; recomp_jump(c, 0x9bf505u); return;
}
__attribute__((noinline)) void fn_009bf505(X86 *RECOMP_CTX c) {
    wr32(0xae3e0cu, (uint32_t)(c->r[0]));  /* 009bf505 MOV dword ptr [0xae3e0c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bf50a RET */
}
__attribute__((noinline)) void fn_009bf510(X86 *RECOMP_CTX c) {
    {   /* 009bf510 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bf515u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9bf510u; recomp_jump(c, 0x9bf515u); return;
}
__attribute__((noinline)) void fn_009bf515(X86 *RECOMP_CTX c) {
    wr32(0xae3e14u, (uint32_t)(c->r[0]));  /* 009bf515 MOV dword ptr [0xae3e14],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bf51a RET */
}
__attribute__((noinline)) void fn_009bf520(X86 *RECOMP_CTX c) {
    {   /* 009bf520 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bf525u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9bf520u; recomp_jump(c, 0x9bf525u); return;
}
__attribute__((noinline)) void fn_009bf525(X86 *RECOMP_CTX c) {
    wr32(0xae3e64u, (uint32_t)(c->r[0]));  /* 009bf525 MOV dword ptr [0xae3e64],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bf52a RET */
}
__attribute__((noinline)) void fn_009bf530(X86 *RECOMP_CTX c) {
    {   /* 009bf530 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bf535u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9bf530u; recomp_jump(c, 0x9bf535u); return;
}
__attribute__((noinline)) void fn_009bf535(X86 *RECOMP_CTX c) {
    wr32(0xae3e4cu, (uint32_t)(c->r[0]));  /* 009bf535 MOV dword ptr [0xae3e4c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bf53a RET */
}
__attribute__((noinline)) void fn_009bf540(X86 *RECOMP_CTX c) {
    {   /* 009bf540 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bf545u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9bf540u; recomp_jump(c, 0x9bf545u); return;
}
__attribute__((noinline)) void fn_009bf545(X86 *RECOMP_CTX c) {
    wr32(0xae3e10u, (uint32_t)(c->r[0]));  /* 009bf545 MOV dword ptr [0xae3e10],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bf54a RET */
}
__attribute__((noinline)) void fn_009bf550(X86 *RECOMP_CTX c) {
    {   /* 009bf550 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bf555u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9bf550u; recomp_jump(c, 0x9bf555u); return;
}
__attribute__((noinline)) void fn_009bf555(X86 *RECOMP_CTX c) {
    wr32(0xae3e5cu, (uint32_t)(c->r[0]));  /* 009bf555 MOV dword ptr [0xae3e5c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bf55a RET */
}
__attribute__((noinline)) void fn_009bf560(X86 *RECOMP_CTX c) {
    {   /* 009bf560 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bf565u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9bf560u; recomp_jump(c, 0x9bf565u); return;
}
__attribute__((noinline)) void fn_009bf565(X86 *RECOMP_CTX c) {
    wr32(0xae3e08u, (uint32_t)(c->r[0]));  /* 009bf565 MOV dword ptr [0xae3e08],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bf56a RET */
}
__attribute__((noinline)) void fn_009bf570(X86 *RECOMP_CTX c) {
    {   /* 009bf570 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bf575u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9bf570u; recomp_jump(c, 0x9bf575u); return;
}
__attribute__((noinline)) void fn_009bf575(X86 *RECOMP_CTX c) {
    wr32(0xae3e24u, (uint32_t)(c->r[0]));  /* 009bf575 MOV dword ptr [0xae3e24],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bf57a RET */
}
__attribute__((noinline)) void fn_009bf580(X86 *RECOMP_CTX c) {
    {   /* 009bf580 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bf585u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9bf580u; recomp_jump(c, 0x9bf585u); return;
}
__attribute__((noinline)) void fn_009bf585(X86 *RECOMP_CTX c) {
    wr32(0xae3e34u, (uint32_t)(c->r[0]));  /* 009bf585 MOV dword ptr [0xae3e34],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bf58a RET */
}
__attribute__((noinline)) void fn_009bf590(X86 *RECOMP_CTX c) {
    {   /* 009bf590 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bf595u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9bf590u; recomp_jump(c, 0x9bf595u); return;
}
__attribute__((noinline)) void fn_009bf595(X86 *RECOMP_CTX c) {
    wr32(0xae3e30u, (uint32_t)(c->r[0]));  /* 009bf595 MOV dword ptr [0xae3e30],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bf59a RET */
}
__attribute__((noinline)) void fn_009bf5a0(X86 *RECOMP_CTX c) {
    {   /* 009bf5a0 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bf5a5u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9bf5a0u; recomp_jump(c, 0x9bf5a5u); return;
}
__attribute__((noinline)) void fn_009bf5a5(X86 *RECOMP_CTX c) {
    wr32(0xae3e48u, (uint32_t)(c->r[0]));  /* 009bf5a5 MOV dword ptr [0xae3e48],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bf5aa RET */
}
__attribute__((noinline)) void fn_009bf5b0(X86 *RECOMP_CTX c) {
    {   /* 009bf5b0 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bf5b5u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9bf5b0u; recomp_jump(c, 0x9bf5b5u); return;
}
__attribute__((noinline)) void fn_009bf5b5(X86 *RECOMP_CTX c) {
    wr32(0xae3e2cu, (uint32_t)(c->r[0]));  /* 009bf5b5 MOV dword ptr [0xae3e2c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bf5ba RET */
}
__attribute__((noinline)) void fn_009bf5c0(X86 *RECOMP_CTX c) {
    {   /* 009bf5c0 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bf5c5u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9bf5c0u; recomp_jump(c, 0x9bf5c5u); return;
}
__attribute__((noinline)) void fn_009bf5c5(X86 *RECOMP_CTX c) {
    wr32(0xae3e18u, (uint32_t)(c->r[0]));  /* 009bf5c5 MOV dword ptr [0xae3e18],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bf5ca RET */
}
__attribute__((noinline)) void fn_009bf5d0(X86 *RECOMP_CTX c) {
    {   /* 009bf5d0 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bf5d5u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9bf5d0u; recomp_jump(c, 0x9bf5d5u); return;
}
__attribute__((noinline)) void fn_009bf5d5(X86 *RECOMP_CTX c) {
    wr32(0xae3e50u, (uint32_t)(c->r[0]));  /* 009bf5d5 MOV dword ptr [0xae3e50],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bf5da RET */
}
__attribute__((noinline)) void fn_009bf5e0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae3e58u;  /* 009bf5e0 MOV ECX,0xae3e58 */
    c->eip = 0x9bf5e5u; recomp_jump(c, 0x6f0c20u); return;  /* 009bf5e5 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009bf5f0(X86 *RECOMP_CTX c) {
    {   /* 009bf5f0 PUSH 0x43fa0000 */
        uint32_t v_ = 0x43fa0000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009bf5f5 PUSH 0xa2b734 */
        uint32_t v_ = 0xa2b734u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae3e40u;  /* 009bf5fa MOV ECX,0xae3e40 */
    {   /* 009bf5ff CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bf604u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9bf5ffu; recomp_jump(c, 0x9bf604u); return;
}
__attribute__((noinline)) void fn_009bf604(X86 *RECOMP_CTX c) {
    {   /* 009bf604 PUSH 0x9e8680 */
        uint32_t v_ = 0x9e8680u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009bf609 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9bf60eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9bf609u; recomp_jump(c, 0x9bf60eu); return;
}
__attribute__((noinline)) void fn_009bf60e(X86 *RECOMP_CTX c) {
    {   /* 009bf60e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bf60f RET */
}
__attribute__((noinline)) void fn_009bf610(X86 *RECOMP_CTX c) {
    {   /* 009bf610 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009bf612 PUSH 0xa2b744 */
        uint32_t v_ = 0xa2b744u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae3e38u;  /* 009bf617 MOV ECX,0xae3e38 */
    {   /* 009bf61c CALL 0x4042f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bf621u);
        recomp_call(c, 0x4042f0u);
    }
    c->eip = 0x9bf61cu; recomp_jump(c, 0x9bf621u); return;
}
__attribute__((noinline)) void fn_009bf621(X86 *RECOMP_CTX c) {
    {   /* 009bf621 PUSH 0x9e8690 */
        uint32_t v_ = 0x9e8690u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009bf626 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9bf62bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9bf626u; recomp_jump(c, 0x9bf62bu); return;
}
__attribute__((noinline)) void fn_009bf62b(X86 *RECOMP_CTX c) {
    {   /* 009bf62b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bf62c RET */
}
__attribute__((noinline)) void fn_009bf630(X86 *RECOMP_CTX c) {
    {   /* 009bf630 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bf635u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9bf630u; recomp_jump(c, 0x9bf635u); return;
}
__attribute__((noinline)) void fn_009bf635(X86 *RECOMP_CTX c) {
    wr32(0xae3e88u, (uint32_t)(c->r[0]));  /* 009bf635 MOV dword ptr [0xae3e88],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bf63a RET */
}
__attribute__((noinline)) void fn_009bf640(X86 *RECOMP_CTX c) {
    {   /* 009bf640 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bf645u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9bf640u; recomp_jump(c, 0x9bf645u); return;
}
__attribute__((noinline)) void fn_009bf645(X86 *RECOMP_CTX c) {
    wr32(0xae3e6cu, (uint32_t)(c->r[0]));  /* 009bf645 MOV dword ptr [0xae3e6c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bf64a RET */
}
__attribute__((noinline)) void fn_009bf650(X86 *RECOMP_CTX c) {
    {   /* 009bf650 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bf655u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9bf650u; recomp_jump(c, 0x9bf655u); return;
}
__attribute__((noinline)) void fn_009bf655(X86 *RECOMP_CTX c) {
    wr32(0xae3e84u, (uint32_t)(c->r[0]));  /* 009bf655 MOV dword ptr [0xae3e84],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bf65a RET */
}
__attribute__((noinline)) void fn_009bf660(X86 *RECOMP_CTX c) {
    {   /* 009bf660 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bf665u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9bf660u; recomp_jump(c, 0x9bf665u); return;
}
__attribute__((noinline)) void fn_009bf665(X86 *RECOMP_CTX c) {
    wr32(0xae3eacu, (uint32_t)(c->r[0]));  /* 009bf665 MOV dword ptr [0xae3eac],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bf66a RET */
}
__attribute__((noinline)) void fn_009bf670(X86 *RECOMP_CTX c) {
    {   /* 009bf670 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bf675u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9bf670u; recomp_jump(c, 0x9bf675u); return;
}
__attribute__((noinline)) void fn_009bf675(X86 *RECOMP_CTX c) {
    wr32(0xae3e90u, (uint32_t)(c->r[0]));  /* 009bf675 MOV dword ptr [0xae3e90],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bf67a RET */
}
__attribute__((noinline)) void fn_009bf680(X86 *RECOMP_CTX c) {
    {   /* 009bf680 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bf685u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9bf680u; recomp_jump(c, 0x9bf685u); return;
}
__attribute__((noinline)) void fn_009bf685(X86 *RECOMP_CTX c) {
    wr32(0xae3e68u, (uint32_t)(c->r[0]));  /* 009bf685 MOV dword ptr [0xae3e68],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bf68a RET */
}
__attribute__((noinline)) void fn_009bf690(X86 *RECOMP_CTX c) {
    {   /* 009bf690 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bf695u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9bf690u; recomp_jump(c, 0x9bf695u); return;
}
__attribute__((noinline)) void fn_009bf695(X86 *RECOMP_CTX c) {
    wr32(0xae3eb8u, (uint32_t)(c->r[0]));  /* 009bf695 MOV dword ptr [0xae3eb8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bf69a RET */
}
__attribute__((noinline)) void fn_009bf6a0(X86 *RECOMP_CTX c) {
    {   /* 009bf6a0 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bf6a5u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9bf6a0u; recomp_jump(c, 0x9bf6a5u); return;
}
__attribute__((noinline)) void fn_009bf6a5(X86 *RECOMP_CTX c) {
    wr32(0xae3e74u, (uint32_t)(c->r[0]));  /* 009bf6a5 MOV dword ptr [0xae3e74],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bf6aa RET */
}
__attribute__((noinline)) void fn_009bf6b0(X86 *RECOMP_CTX c) {
    {   /* 009bf6b0 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bf6b5u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9bf6b0u; recomp_jump(c, 0x9bf6b5u); return;
}
__attribute__((noinline)) void fn_009bf6b5(X86 *RECOMP_CTX c) {
    wr32(0xae3e7cu, (uint32_t)(c->r[0]));  /* 009bf6b5 MOV dword ptr [0xae3e7c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bf6ba RET */
}
__attribute__((noinline)) void fn_009bf6c0(X86 *RECOMP_CTX c) {
    {   /* 009bf6c0 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bf6c5u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9bf6c0u; recomp_jump(c, 0x9bf6c5u); return;
}
__attribute__((noinline)) void fn_009bf6c5(X86 *RECOMP_CTX c) {
    wr32(0xae3ebcu, (uint32_t)(c->r[0]));  /* 009bf6c5 MOV dword ptr [0xae3ebc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bf6ca RET */
}
__attribute__((noinline)) void fn_009bf6d0(X86 *RECOMP_CTX c) {
    {   /* 009bf6d0 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bf6d5u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9bf6d0u; recomp_jump(c, 0x9bf6d5u); return;
}
__attribute__((noinline)) void fn_009bf6d5(X86 *RECOMP_CTX c) {
    wr32(0xae3ea4u, (uint32_t)(c->r[0]));  /* 009bf6d5 MOV dword ptr [0xae3ea4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bf6da RET */
}
__attribute__((noinline)) void fn_009bf6e0(X86 *RECOMP_CTX c) {
    {   /* 009bf6e0 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bf6e5u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9bf6e0u; recomp_jump(c, 0x9bf6e5u); return;
}
__attribute__((noinline)) void fn_009bf6e5(X86 *RECOMP_CTX c) {
    wr32(0xae3e78u, (uint32_t)(c->r[0]));  /* 009bf6e5 MOV dword ptr [0xae3e78],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bf6ea RET */
}
__attribute__((noinline)) void fn_009bf6f0(X86 *RECOMP_CTX c) {
    {   /* 009bf6f0 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bf6f5u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9bf6f0u; recomp_jump(c, 0x9bf6f5u); return;
}
__attribute__((noinline)) void fn_009bf6f5(X86 *RECOMP_CTX c) {
    wr32(0xae3eb4u, (uint32_t)(c->r[0]));  /* 009bf6f5 MOV dword ptr [0xae3eb4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bf6fa RET */
}
__attribute__((noinline)) void fn_009bf700(X86 *RECOMP_CTX c) {
    {   /* 009bf700 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bf705u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9bf700u; recomp_jump(c, 0x9bf705u); return;
}
__attribute__((noinline)) void fn_009bf705(X86 *RECOMP_CTX c) {
    wr32(0xae3e70u, (uint32_t)(c->r[0]));  /* 009bf705 MOV dword ptr [0xae3e70],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bf70a RET */
}
__attribute__((noinline)) void fn_009bf710(X86 *RECOMP_CTX c) {
    {   /* 009bf710 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bf715u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9bf710u; recomp_jump(c, 0x9bf715u); return;
}
__attribute__((noinline)) void fn_009bf715(X86 *RECOMP_CTX c) {
    wr32(0xae3e8cu, (uint32_t)(c->r[0]));  /* 009bf715 MOV dword ptr [0xae3e8c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bf71a RET */
}
__attribute__((noinline)) void fn_009bf720(X86 *RECOMP_CTX c) {
    {   /* 009bf720 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bf725u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9bf720u; recomp_jump(c, 0x9bf725u); return;
}
__attribute__((noinline)) void fn_009bf725(X86 *RECOMP_CTX c) {
    wr32(0xae3e9cu, (uint32_t)(c->r[0]));  /* 009bf725 MOV dword ptr [0xae3e9c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bf72a RET */
}
__attribute__((noinline)) void fn_009bf730(X86 *RECOMP_CTX c) {
    {   /* 009bf730 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bf735u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9bf730u; recomp_jump(c, 0x9bf735u); return;
}
__attribute__((noinline)) void fn_009bf735(X86 *RECOMP_CTX c) {
    wr32(0xae3e98u, (uint32_t)(c->r[0]));  /* 009bf735 MOV dword ptr [0xae3e98],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bf73a RET */
}
__attribute__((noinline)) void fn_009bf740(X86 *RECOMP_CTX c) {
    {   /* 009bf740 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bf745u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9bf740u; recomp_jump(c, 0x9bf745u); return;
}
__attribute__((noinline)) void fn_009bf745(X86 *RECOMP_CTX c) {
    wr32(0xae3ea0u, (uint32_t)(c->r[0]));  /* 009bf745 MOV dword ptr [0xae3ea0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bf74a RET */
}
__attribute__((noinline)) void fn_009bf750(X86 *RECOMP_CTX c) {
    {   /* 009bf750 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bf755u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9bf750u; recomp_jump(c, 0x9bf755u); return;
}
__attribute__((noinline)) void fn_009bf755(X86 *RECOMP_CTX c) {
    wr32(0xae3e94u, (uint32_t)(c->r[0]));  /* 009bf755 MOV dword ptr [0xae3e94],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bf75a RET */
}
__attribute__((noinline)) void fn_009bf760(X86 *RECOMP_CTX c) {
    {   /* 009bf760 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bf765u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9bf760u; recomp_jump(c, 0x9bf765u); return;
}
__attribute__((noinline)) void fn_009bf765(X86 *RECOMP_CTX c) {
    wr32(0xae3e80u, (uint32_t)(c->r[0]));  /* 009bf765 MOV dword ptr [0xae3e80],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bf76a RET */
}
__attribute__((noinline)) void fn_009bf770(X86 *RECOMP_CTX c) {
    {   /* 009bf770 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bf775u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9bf770u; recomp_jump(c, 0x9bf775u); return;
}
__attribute__((noinline)) void fn_009bf775(X86 *RECOMP_CTX c) {
    wr32(0xae3ea8u, (uint32_t)(c->r[0]));  /* 009bf775 MOV dword ptr [0xae3ea8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bf77a RET */
}
__attribute__((noinline)) void fn_009bf780(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae3eb0u;  /* 009bf780 MOV ECX,0xae3eb0 */
    c->eip = 0x9bf785u; recomp_jump(c, 0x6f0c20u); return;  /* 009bf785 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009bf790(X86 *RECOMP_CTX c) {
    {   /* 009bf790 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bf795u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9bf790u; recomp_jump(c, 0x9bf795u); return;
}
__attribute__((noinline)) void fn_009bf795(X86 *RECOMP_CTX c) {
    wr32(0xae3ee8u, (uint32_t)(c->r[0]));  /* 009bf795 MOV dword ptr [0xae3ee8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bf79a RET */
}
__attribute__((noinline)) void fn_009bf7a0(X86 *RECOMP_CTX c) {
    {   /* 009bf7a0 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bf7a5u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9bf7a0u; recomp_jump(c, 0x9bf7a5u); return;
}
__attribute__((noinline)) void fn_009bf7a5(X86 *RECOMP_CTX c) {
    wr32(0xae3eccu, (uint32_t)(c->r[0]));  /* 009bf7a5 MOV dword ptr [0xae3ecc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bf7aa RET */
}
__attribute__((noinline)) void fn_009bf7b0(X86 *RECOMP_CTX c) {
    {   /* 009bf7b0 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bf7b5u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9bf7b0u; recomp_jump(c, 0x9bf7b5u); return;
}
__attribute__((noinline)) void fn_009bf7b5(X86 *RECOMP_CTX c) {
    wr32(0xae3ee4u, (uint32_t)(c->r[0]));  /* 009bf7b5 MOV dword ptr [0xae3ee4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bf7ba RET */
}
__attribute__((noinline)) void fn_009bf7c0(X86 *RECOMP_CTX c) {
    {   /* 009bf7c0 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bf7c5u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9bf7c0u; recomp_jump(c, 0x9bf7c5u); return;
}
__attribute__((noinline)) void fn_009bf7c5(X86 *RECOMP_CTX c) {
    wr32(0xae3f0cu, (uint32_t)(c->r[0]));  /* 009bf7c5 MOV dword ptr [0xae3f0c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bf7ca RET */
}
__attribute__((noinline)) void fn_009bf7d0(X86 *RECOMP_CTX c) {
    {   /* 009bf7d0 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bf7d5u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9bf7d0u; recomp_jump(c, 0x9bf7d5u); return;
}
__attribute__((noinline)) void fn_009bf7d5(X86 *RECOMP_CTX c) {
    wr32(0xae3ef0u, (uint32_t)(c->r[0]));  /* 009bf7d5 MOV dword ptr [0xae3ef0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bf7da RET */
}
__attribute__((noinline)) void fn_009bf7e0(X86 *RECOMP_CTX c) {
    {   /* 009bf7e0 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bf7e5u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9bf7e0u; recomp_jump(c, 0x9bf7e5u); return;
}
__attribute__((noinline)) void fn_009bf7e5(X86 *RECOMP_CTX c) {
    wr32(0xae3ec8u, (uint32_t)(c->r[0]));  /* 009bf7e5 MOV dword ptr [0xae3ec8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bf7ea RET */
}
__attribute__((noinline)) void fn_009bf7f0(X86 *RECOMP_CTX c) {
    {   /* 009bf7f0 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bf7f5u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9bf7f0u; recomp_jump(c, 0x9bf7f5u); return;
}
__attribute__((noinline)) void fn_009bf7f5(X86 *RECOMP_CTX c) {
    wr32(0xae3f18u, (uint32_t)(c->r[0]));  /* 009bf7f5 MOV dword ptr [0xae3f18],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bf7fa RET */
}
__attribute__((noinline)) void fn_009bf800(X86 *RECOMP_CTX c) {
    {   /* 009bf800 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bf805u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9bf800u; recomp_jump(c, 0x9bf805u); return;
}
__attribute__((noinline)) void fn_009bf805(X86 *RECOMP_CTX c) {
    wr32(0xae3ed4u, (uint32_t)(c->r[0]));  /* 009bf805 MOV dword ptr [0xae3ed4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bf80a RET */
}
__attribute__((noinline)) void fn_009bf810(X86 *RECOMP_CTX c) {
    {   /* 009bf810 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bf815u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9bf810u; recomp_jump(c, 0x9bf815u); return;
}
__attribute__((noinline)) void fn_009bf815(X86 *RECOMP_CTX c) {
    wr32(0xae3edcu, (uint32_t)(c->r[0]));  /* 009bf815 MOV dword ptr [0xae3edc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bf81a RET */
}
__attribute__((noinline)) void fn_009bf820(X86 *RECOMP_CTX c) {
    {   /* 009bf820 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bf825u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9bf820u; recomp_jump(c, 0x9bf825u); return;
}
__attribute__((noinline)) void fn_009bf825(X86 *RECOMP_CTX c) {
    wr32(0xae3f1cu, (uint32_t)(c->r[0]));  /* 009bf825 MOV dword ptr [0xae3f1c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bf82a RET */
}
__attribute__((noinline)) void fn_009bf830(X86 *RECOMP_CTX c) {
    {   /* 009bf830 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bf835u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9bf830u; recomp_jump(c, 0x9bf835u); return;
}
__attribute__((noinline)) void fn_009bf835(X86 *RECOMP_CTX c) {
    wr32(0xae3f04u, (uint32_t)(c->r[0]));  /* 009bf835 MOV dword ptr [0xae3f04],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bf83a RET */
}
__attribute__((noinline)) void fn_009bf840(X86 *RECOMP_CTX c) {
    {   /* 009bf840 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bf845u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9bf840u; recomp_jump(c, 0x9bf845u); return;
}
__attribute__((noinline)) void fn_009bf845(X86 *RECOMP_CTX c) {
    wr32(0xae3ed8u, (uint32_t)(c->r[0]));  /* 009bf845 MOV dword ptr [0xae3ed8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bf84a RET */
}
__attribute__((noinline)) void fn_009bf850(X86 *RECOMP_CTX c) {
    {   /* 009bf850 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bf855u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9bf850u; recomp_jump(c, 0x9bf855u); return;
}
__attribute__((noinline)) void fn_009bf855(X86 *RECOMP_CTX c) {
    wr32(0xae3f14u, (uint32_t)(c->r[0]));  /* 009bf855 MOV dword ptr [0xae3f14],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bf85a RET */
}
__attribute__((noinline)) void fn_009bf860(X86 *RECOMP_CTX c) {
    {   /* 009bf860 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bf865u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9bf860u; recomp_jump(c, 0x9bf865u); return;
}
__attribute__((noinline)) void fn_009bf865(X86 *RECOMP_CTX c) {
    wr32(0xae3ed0u, (uint32_t)(c->r[0]));  /* 009bf865 MOV dword ptr [0xae3ed0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bf86a RET */
}
__attribute__((noinline)) void fn_009bf870(X86 *RECOMP_CTX c) {
    {   /* 009bf870 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bf875u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9bf870u; recomp_jump(c, 0x9bf875u); return;
}
__attribute__((noinline)) void fn_009bf875(X86 *RECOMP_CTX c) {
    wr32(0xae3eecu, (uint32_t)(c->r[0]));  /* 009bf875 MOV dword ptr [0xae3eec],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bf87a RET */
}
__attribute__((noinline)) void fn_009bf880(X86 *RECOMP_CTX c) {
    {   /* 009bf880 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bf885u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9bf880u; recomp_jump(c, 0x9bf885u); return;
}
__attribute__((noinline)) void fn_009bf885(X86 *RECOMP_CTX c) {
    wr32(0xae3efcu, (uint32_t)(c->r[0]));  /* 009bf885 MOV dword ptr [0xae3efc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bf88a RET */
}
__attribute__((noinline)) void fn_009bf890(X86 *RECOMP_CTX c) {
    {   /* 009bf890 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bf895u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9bf890u; recomp_jump(c, 0x9bf895u); return;
}
__attribute__((noinline)) void fn_009bf895(X86 *RECOMP_CTX c) {
    wr32(0xae3ef8u, (uint32_t)(c->r[0]));  /* 009bf895 MOV dword ptr [0xae3ef8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bf89a RET */
}
__attribute__((noinline)) void fn_009bf8a0(X86 *RECOMP_CTX c) {
    {   /* 009bf8a0 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bf8a5u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9bf8a0u; recomp_jump(c, 0x9bf8a5u); return;
}
__attribute__((noinline)) void fn_009bf8a5(X86 *RECOMP_CTX c) {
    wr32(0xae3f00u, (uint32_t)(c->r[0]));  /* 009bf8a5 MOV dword ptr [0xae3f00],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bf8aa RET */
}
__attribute__((noinline)) void fn_009bf8b0(X86 *RECOMP_CTX c) {
    {   /* 009bf8b0 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bf8b5u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9bf8b0u; recomp_jump(c, 0x9bf8b5u); return;
}
__attribute__((noinline)) void fn_009bf8b5(X86 *RECOMP_CTX c) {
    wr32(0xae3ef4u, (uint32_t)(c->r[0]));  /* 009bf8b5 MOV dword ptr [0xae3ef4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bf8ba RET */
}
__attribute__((noinline)) void fn_009bf8c0(X86 *RECOMP_CTX c) {
    {   /* 009bf8c0 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bf8c5u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9bf8c0u; recomp_jump(c, 0x9bf8c5u); return;
}
__attribute__((noinline)) void fn_009bf8c5(X86 *RECOMP_CTX c) {
    wr32(0xae3ee0u, (uint32_t)(c->r[0]));  /* 009bf8c5 MOV dword ptr [0xae3ee0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bf8ca RET */
}
__attribute__((noinline)) void fn_009bf8d0(X86 *RECOMP_CTX c) {
    {   /* 009bf8d0 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bf8d5u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9bf8d0u; recomp_jump(c, 0x9bf8d5u); return;
}
__attribute__((noinline)) void fn_009bf8d5(X86 *RECOMP_CTX c) {
    wr32(0xae3f08u, (uint32_t)(c->r[0]));  /* 009bf8d5 MOV dword ptr [0xae3f08],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bf8da RET */
}
__attribute__((noinline)) void fn_009bf8e0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae3f10u;  /* 009bf8e0 MOV ECX,0xae3f10 */
    c->eip = 0x9bf8e5u; recomp_jump(c, 0x6f0c20u); return;  /* 009bf8e5 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009bf8f0(X86 *RECOMP_CTX c) {
    {   /* 009bf8f0 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bf8f5u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9bf8f0u; recomp_jump(c, 0x9bf8f5u); return;
}
__attribute__((noinline)) void fn_009bf8f5(X86 *RECOMP_CTX c) {
    wr32(0xae3f40u, (uint32_t)(c->r[0]));  /* 009bf8f5 MOV dword ptr [0xae3f40],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bf8fa RET */
}
__attribute__((noinline)) void fn_009bf900(X86 *RECOMP_CTX c) {
    {   /* 009bf900 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bf905u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9bf900u; recomp_jump(c, 0x9bf905u); return;
}
__attribute__((noinline)) void fn_009bf905(X86 *RECOMP_CTX c) {
    wr32(0xae3f24u, (uint32_t)(c->r[0]));  /* 009bf905 MOV dword ptr [0xae3f24],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bf90a RET */
}
__attribute__((noinline)) void fn_009bf910(X86 *RECOMP_CTX c) {
    {   /* 009bf910 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bf915u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9bf910u; recomp_jump(c, 0x9bf915u); return;
}
__attribute__((noinline)) void fn_009bf915(X86 *RECOMP_CTX c) {
    wr32(0xae3f3cu, (uint32_t)(c->r[0]));  /* 009bf915 MOV dword ptr [0xae3f3c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bf91a RET */
}
__attribute__((noinline)) void fn_009bf920(X86 *RECOMP_CTX c) {
    {   /* 009bf920 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bf925u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9bf920u; recomp_jump(c, 0x9bf925u); return;
}
__attribute__((noinline)) void fn_009bf925(X86 *RECOMP_CTX c) {
    wr32(0xae3f64u, (uint32_t)(c->r[0]));  /* 009bf925 MOV dword ptr [0xae3f64],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bf92a RET */
}
__attribute__((noinline)) void fn_009bf930(X86 *RECOMP_CTX c) {
    {   /* 009bf930 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bf935u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9bf930u; recomp_jump(c, 0x9bf935u); return;
}
__attribute__((noinline)) void fn_009bf935(X86 *RECOMP_CTX c) {
    wr32(0xae3f48u, (uint32_t)(c->r[0]));  /* 009bf935 MOV dword ptr [0xae3f48],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bf93a RET */
}
__attribute__((noinline)) void fn_009bf940(X86 *RECOMP_CTX c) {
    {   /* 009bf940 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bf945u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9bf940u; recomp_jump(c, 0x9bf945u); return;
}
__attribute__((noinline)) void fn_009bf945(X86 *RECOMP_CTX c) {
    wr32(0xae3f20u, (uint32_t)(c->r[0]));  /* 009bf945 MOV dword ptr [0xae3f20],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bf94a RET */
}
__attribute__((noinline)) void fn_009bf950(X86 *RECOMP_CTX c) {
    {   /* 009bf950 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bf955u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9bf950u; recomp_jump(c, 0x9bf955u); return;
}
__attribute__((noinline)) void fn_009bf955(X86 *RECOMP_CTX c) {
    wr32(0xae3f70u, (uint32_t)(c->r[0]));  /* 009bf955 MOV dword ptr [0xae3f70],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bf95a RET */
}
__attribute__((noinline)) void fn_009bf960(X86 *RECOMP_CTX c) {
    {   /* 009bf960 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bf965u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9bf960u; recomp_jump(c, 0x9bf965u); return;
}
__attribute__((noinline)) void fn_009bf965(X86 *RECOMP_CTX c) {
    wr32(0xae3f2cu, (uint32_t)(c->r[0]));  /* 009bf965 MOV dword ptr [0xae3f2c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bf96a RET */
}
__attribute__((noinline)) void fn_009bf970(X86 *RECOMP_CTX c) {
    {   /* 009bf970 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bf975u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9bf970u; recomp_jump(c, 0x9bf975u); return;
}
__attribute__((noinline)) void fn_009bf975(X86 *RECOMP_CTX c) {
    wr32(0xae3f34u, (uint32_t)(c->r[0]));  /* 009bf975 MOV dword ptr [0xae3f34],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bf97a RET */
}
__attribute__((noinline)) void fn_009bf980(X86 *RECOMP_CTX c) {
    {   /* 009bf980 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bf985u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9bf980u; recomp_jump(c, 0x9bf985u); return;
}
__attribute__((noinline)) void fn_009bf985(X86 *RECOMP_CTX c) {
    wr32(0xae3f74u, (uint32_t)(c->r[0]));  /* 009bf985 MOV dword ptr [0xae3f74],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bf98a RET */
}
__attribute__((noinline)) void fn_009bf990(X86 *RECOMP_CTX c) {
    {   /* 009bf990 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bf995u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9bf990u; recomp_jump(c, 0x9bf995u); return;
}
__attribute__((noinline)) void fn_009bf995(X86 *RECOMP_CTX c) {
    wr32(0xae3f5cu, (uint32_t)(c->r[0]));  /* 009bf995 MOV dword ptr [0xae3f5c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bf99a RET */
}
__attribute__((noinline)) void fn_009bf9a0(X86 *RECOMP_CTX c) {
    {   /* 009bf9a0 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bf9a5u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9bf9a0u; recomp_jump(c, 0x9bf9a5u); return;
}
__attribute__((noinline)) void fn_009bf9a5(X86 *RECOMP_CTX c) {
    wr32(0xae3f30u, (uint32_t)(c->r[0]));  /* 009bf9a5 MOV dword ptr [0xae3f30],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bf9aa RET */
}
__attribute__((noinline)) void fn_009bf9b0(X86 *RECOMP_CTX c) {
    {   /* 009bf9b0 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bf9b5u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9bf9b0u; recomp_jump(c, 0x9bf9b5u); return;
}
__attribute__((noinline)) void fn_009bf9b5(X86 *RECOMP_CTX c) {
    wr32(0xae3f6cu, (uint32_t)(c->r[0]));  /* 009bf9b5 MOV dword ptr [0xae3f6c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bf9ba RET */
}
__attribute__((noinline)) void fn_009bf9c0(X86 *RECOMP_CTX c) {
    {   /* 009bf9c0 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bf9c5u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9bf9c0u; recomp_jump(c, 0x9bf9c5u); return;
}
__attribute__((noinline)) void fn_009bf9c5(X86 *RECOMP_CTX c) {
    wr32(0xae3f28u, (uint32_t)(c->r[0]));  /* 009bf9c5 MOV dword ptr [0xae3f28],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bf9ca RET */
}
__attribute__((noinline)) void fn_009bf9d0(X86 *RECOMP_CTX c) {
    {   /* 009bf9d0 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bf9d5u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9bf9d0u; recomp_jump(c, 0x9bf9d5u); return;
}
__attribute__((noinline)) void fn_009bf9d5(X86 *RECOMP_CTX c) {
    wr32(0xae3f44u, (uint32_t)(c->r[0]));  /* 009bf9d5 MOV dword ptr [0xae3f44],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bf9da RET */
}
__attribute__((noinline)) void fn_009bf9e0(X86 *RECOMP_CTX c) {
    {   /* 009bf9e0 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bf9e5u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9bf9e0u; recomp_jump(c, 0x9bf9e5u); return;
}
__attribute__((noinline)) void fn_009bf9e5(X86 *RECOMP_CTX c) {
    wr32(0xae3f54u, (uint32_t)(c->r[0]));  /* 009bf9e5 MOV dword ptr [0xae3f54],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bf9ea RET */
}
__attribute__((noinline)) void fn_009bf9f0(X86 *RECOMP_CTX c) {
    {   /* 009bf9f0 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bf9f5u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9bf9f0u; recomp_jump(c, 0x9bf9f5u); return;
}
__attribute__((noinline)) void fn_009bf9f5(X86 *RECOMP_CTX c) {
    wr32(0xae3f50u, (uint32_t)(c->r[0]));  /* 009bf9f5 MOV dword ptr [0xae3f50],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bf9fa RET */
}
__attribute__((noinline)) void fn_009bfa00(X86 *RECOMP_CTX c) {
    {   /* 009bfa00 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bfa05u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9bfa00u; recomp_jump(c, 0x9bfa05u); return;
}
__attribute__((noinline)) void fn_009bfa05(X86 *RECOMP_CTX c) {
    wr32(0xae3f58u, (uint32_t)(c->r[0]));  /* 009bfa05 MOV dword ptr [0xae3f58],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bfa0a RET */
}
__attribute__((noinline)) void fn_009bfa10(X86 *RECOMP_CTX c) {
    {   /* 009bfa10 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bfa15u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9bfa10u; recomp_jump(c, 0x9bfa15u); return;
}
__attribute__((noinline)) void fn_009bfa15(X86 *RECOMP_CTX c) {
    wr32(0xae3f4cu, (uint32_t)(c->r[0]));  /* 009bfa15 MOV dword ptr [0xae3f4c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bfa1a RET */
}
__attribute__((noinline)) void fn_009bfa20(X86 *RECOMP_CTX c) {
    {   /* 009bfa20 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bfa25u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9bfa20u; recomp_jump(c, 0x9bfa25u); return;
}
__attribute__((noinline)) void fn_009bfa25(X86 *RECOMP_CTX c) {
    wr32(0xae3f38u, (uint32_t)(c->r[0]));  /* 009bfa25 MOV dword ptr [0xae3f38],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bfa2a RET */
}
__attribute__((noinline)) void fn_009bfa30(X86 *RECOMP_CTX c) {
    {   /* 009bfa30 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bfa35u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9bfa30u; recomp_jump(c, 0x9bfa35u); return;
}
__attribute__((noinline)) void fn_009bfa35(X86 *RECOMP_CTX c) {
    wr32(0xae3f60u, (uint32_t)(c->r[0]));  /* 009bfa35 MOV dword ptr [0xae3f60],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bfa3a RET */
}
__attribute__((noinline)) void fn_009bfa40(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae3f68u;  /* 009bfa40 MOV ECX,0xae3f68 */
    c->eip = 0x9bfa45u; recomp_jump(c, 0x6f0c20u); return;  /* 009bfa45 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009bfa50(X86 *RECOMP_CTX c) {
    {   /* 009bfa50 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bfa55u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9bfa50u; recomp_jump(c, 0x9bfa55u); return;
}
__attribute__((noinline)) void fn_009bfa55(X86 *RECOMP_CTX c) {
    wr32(0xae3f98u, (uint32_t)(c->r[0]));  /* 009bfa55 MOV dword ptr [0xae3f98],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bfa5a RET */
}
__attribute__((noinline)) void fn_009bfa60(X86 *RECOMP_CTX c) {
    {   /* 009bfa60 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bfa65u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9bfa60u; recomp_jump(c, 0x9bfa65u); return;
}
__attribute__((noinline)) void fn_009bfa65(X86 *RECOMP_CTX c) {
    wr32(0xae3f7cu, (uint32_t)(c->r[0]));  /* 009bfa65 MOV dword ptr [0xae3f7c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bfa6a RET */
}
__attribute__((noinline)) void fn_009bfa70(X86 *RECOMP_CTX c) {
    {   /* 009bfa70 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bfa75u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9bfa70u; recomp_jump(c, 0x9bfa75u); return;
}
__attribute__((noinline)) void fn_009bfa75(X86 *RECOMP_CTX c) {
    wr32(0xae3f94u, (uint32_t)(c->r[0]));  /* 009bfa75 MOV dword ptr [0xae3f94],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bfa7a RET */
}
__attribute__((noinline)) void fn_009bfa80(X86 *RECOMP_CTX c) {
    {   /* 009bfa80 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bfa85u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9bfa80u; recomp_jump(c, 0x9bfa85u); return;
}
__attribute__((noinline)) void fn_009bfa85(X86 *RECOMP_CTX c) {
    wr32(0xae3fbcu, (uint32_t)(c->r[0]));  /* 009bfa85 MOV dword ptr [0xae3fbc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bfa8a RET */
}
__attribute__((noinline)) void fn_009bfa90(X86 *RECOMP_CTX c) {
    {   /* 009bfa90 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bfa95u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9bfa90u; recomp_jump(c, 0x9bfa95u); return;
}
__attribute__((noinline)) void fn_009bfa95(X86 *RECOMP_CTX c) {
    wr32(0xae3fa0u, (uint32_t)(c->r[0]));  /* 009bfa95 MOV dword ptr [0xae3fa0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bfa9a RET */
}
__attribute__((noinline)) void fn_009bfaa0(X86 *RECOMP_CTX c) {
    {   /* 009bfaa0 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bfaa5u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9bfaa0u; recomp_jump(c, 0x9bfaa5u); return;
}
__attribute__((noinline)) void fn_009bfaa5(X86 *RECOMP_CTX c) {
    wr32(0xae3f78u, (uint32_t)(c->r[0]));  /* 009bfaa5 MOV dword ptr [0xae3f78],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bfaaa RET */
}
__attribute__((noinline)) void fn_009bfab0(X86 *RECOMP_CTX c) {
    {   /* 009bfab0 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bfab5u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9bfab0u; recomp_jump(c, 0x9bfab5u); return;
}
__attribute__((noinline)) void fn_009bfab5(X86 *RECOMP_CTX c) {
    wr32(0xae3fc8u, (uint32_t)(c->r[0]));  /* 009bfab5 MOV dword ptr [0xae3fc8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bfaba RET */
}
__attribute__((noinline)) void fn_009bfac0(X86 *RECOMP_CTX c) {
    {   /* 009bfac0 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bfac5u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9bfac0u; recomp_jump(c, 0x9bfac5u); return;
}
__attribute__((noinline)) void fn_009bfac5(X86 *RECOMP_CTX c) {
    wr32(0xae3f84u, (uint32_t)(c->r[0]));  /* 009bfac5 MOV dword ptr [0xae3f84],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bfaca RET */
}
__attribute__((noinline)) void fn_009bfad0(X86 *RECOMP_CTX c) {
    {   /* 009bfad0 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bfad5u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9bfad0u; recomp_jump(c, 0x9bfad5u); return;
}
__attribute__((noinline)) void fn_009bfad5(X86 *RECOMP_CTX c) {
    wr32(0xae3f8cu, (uint32_t)(c->r[0]));  /* 009bfad5 MOV dword ptr [0xae3f8c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bfada RET */
}
__attribute__((noinline)) void fn_009bfae0(X86 *RECOMP_CTX c) {
    {   /* 009bfae0 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bfae5u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9bfae0u; recomp_jump(c, 0x9bfae5u); return;
}
__attribute__((noinline)) void fn_009bfae5(X86 *RECOMP_CTX c) {
    wr32(0xae3fccu, (uint32_t)(c->r[0]));  /* 009bfae5 MOV dword ptr [0xae3fcc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bfaea RET */
}
__attribute__((noinline)) void fn_009bfaf0(X86 *RECOMP_CTX c) {
    {   /* 009bfaf0 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bfaf5u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9bfaf0u; recomp_jump(c, 0x9bfaf5u); return;
}
__attribute__((noinline)) void fn_009bfaf5(X86 *RECOMP_CTX c) {
    wr32(0xae3fb4u, (uint32_t)(c->r[0]));  /* 009bfaf5 MOV dword ptr [0xae3fb4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bfafa RET */
}
__attribute__((noinline)) void fn_009bfb00(X86 *RECOMP_CTX c) {
    {   /* 009bfb00 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bfb05u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9bfb00u; recomp_jump(c, 0x9bfb05u); return;
}
__attribute__((noinline)) void fn_009bfb05(X86 *RECOMP_CTX c) {
    wr32(0xae3f88u, (uint32_t)(c->r[0]));  /* 009bfb05 MOV dword ptr [0xae3f88],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bfb0a RET */
}
__attribute__((noinline)) void fn_009bfb10(X86 *RECOMP_CTX c) {
    {   /* 009bfb10 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bfb15u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9bfb10u; recomp_jump(c, 0x9bfb15u); return;
}
__attribute__((noinline)) void fn_009bfb15(X86 *RECOMP_CTX c) {
    wr32(0xae3fc4u, (uint32_t)(c->r[0]));  /* 009bfb15 MOV dword ptr [0xae3fc4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bfb1a RET */
}
__attribute__((noinline)) void fn_009bfb20(X86 *RECOMP_CTX c) {
    {   /* 009bfb20 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bfb25u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9bfb20u; recomp_jump(c, 0x9bfb25u); return;
}
__attribute__((noinline)) void fn_009bfb25(X86 *RECOMP_CTX c) {
    wr32(0xae3f80u, (uint32_t)(c->r[0]));  /* 009bfb25 MOV dword ptr [0xae3f80],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bfb2a RET */
}
__attribute__((noinline)) void fn_009bfb30(X86 *RECOMP_CTX c) {
    {   /* 009bfb30 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bfb35u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9bfb30u; recomp_jump(c, 0x9bfb35u); return;
}
__attribute__((noinline)) void fn_009bfb35(X86 *RECOMP_CTX c) {
    wr32(0xae3f9cu, (uint32_t)(c->r[0]));  /* 009bfb35 MOV dword ptr [0xae3f9c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bfb3a RET */
}
__attribute__((noinline)) void fn_009bfb40(X86 *RECOMP_CTX c) {
    {   /* 009bfb40 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bfb45u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9bfb40u; recomp_jump(c, 0x9bfb45u); return;
}
__attribute__((noinline)) void fn_009bfb45(X86 *RECOMP_CTX c) {
    wr32(0xae3facu, (uint32_t)(c->r[0]));  /* 009bfb45 MOV dword ptr [0xae3fac],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bfb4a RET */
}
__attribute__((noinline)) void fn_009bfb50(X86 *RECOMP_CTX c) {
    {   /* 009bfb50 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bfb55u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9bfb50u; recomp_jump(c, 0x9bfb55u); return;
}
__attribute__((noinline)) void fn_009bfb55(X86 *RECOMP_CTX c) {
    wr32(0xae3fa8u, (uint32_t)(c->r[0]));  /* 009bfb55 MOV dword ptr [0xae3fa8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bfb5a RET */
}
__attribute__((noinline)) void fn_009bfb60(X86 *RECOMP_CTX c) {
    {   /* 009bfb60 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bfb65u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9bfb60u; recomp_jump(c, 0x9bfb65u); return;
}
__attribute__((noinline)) void fn_009bfb65(X86 *RECOMP_CTX c) {
    wr32(0xae3fb0u, (uint32_t)(c->r[0]));  /* 009bfb65 MOV dword ptr [0xae3fb0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bfb6a RET */
}
__attribute__((noinline)) void fn_009bfb70(X86 *RECOMP_CTX c) {
    {   /* 009bfb70 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bfb75u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9bfb70u; recomp_jump(c, 0x9bfb75u); return;
}
__attribute__((noinline)) void fn_009bfb75(X86 *RECOMP_CTX c) {
    wr32(0xae3fa4u, (uint32_t)(c->r[0]));  /* 009bfb75 MOV dword ptr [0xae3fa4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bfb7a RET */
}
__attribute__((noinline)) void fn_009bfb80(X86 *RECOMP_CTX c) {
    {   /* 009bfb80 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bfb85u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9bfb80u; recomp_jump(c, 0x9bfb85u); return;
}
__attribute__((noinline)) void fn_009bfb85(X86 *RECOMP_CTX c) {
    wr32(0xae3f90u, (uint32_t)(c->r[0]));  /* 009bfb85 MOV dword ptr [0xae3f90],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bfb8a RET */
}
__attribute__((noinline)) void fn_009bfb90(X86 *RECOMP_CTX c) {
    {   /* 009bfb90 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bfb95u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9bfb90u; recomp_jump(c, 0x9bfb95u); return;
}
__attribute__((noinline)) void fn_009bfb95(X86 *RECOMP_CTX c) {
    wr32(0xae3fb8u, (uint32_t)(c->r[0]));  /* 009bfb95 MOV dword ptr [0xae3fb8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bfb9a RET */
}
__attribute__((noinline)) void fn_009bfba0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae3fc0u;  /* 009bfba0 MOV ECX,0xae3fc0 */
    c->eip = 0x9bfba5u; recomp_jump(c, 0x6f0c20u); return;  /* 009bfba5 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009bfbb0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae4000u;  /* 009bfbb0 MOV ECX,0xae4000 */
    {   /* 009bfbb5 CALL 0x401000 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bfbbau);
        recomp_call(c, 0x401000u);
    }
    c->eip = 0x9bfbb5u; recomp_jump(c, 0x9bfbbau); return;
}
__attribute__((noinline)) void fn_009bfbba(X86 *RECOMP_CTX c) {
    {   /* 009bfbba PUSH 0x9e86a0 */
        uint32_t v_ = 0x9e86a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009bfbbf CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9bfbc4u);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9bfbbfu; recomp_jump(c, 0x9bfbc4u); return;
}
__attribute__((noinline)) void fn_009bfbc4(X86 *RECOMP_CTX c) {
    {   /* 009bfbc4 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bfbc5 RET */
}
__attribute__((noinline)) void fn_009bfbd0(X86 *RECOMP_CTX c) {
    {   /* 009bfbd0 PUSH 0xb48a0c */
        uint32_t v_ = 0xb48a0cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009bfbd5 PUSH 0xa2c3c8 */
        uint32_t v_ = 0xa2c3c8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae4088u;  /* 009bfbda MOV ECX,0xae4088 */
    {   /* 009bfbdf CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bfbe4u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9bfbdfu; recomp_jump(c, 0x9bfbe4u); return;
}
__attribute__((noinline)) void fn_009bfbe4(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bfbe4 RET */
}
__attribute__((noinline)) void fn_009bfbf0(X86 *RECOMP_CTX c) {
    {   /* 009bfbf0 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bfbf5u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9bfbf0u; recomp_jump(c, 0x9bfbf5u); return;
}
__attribute__((noinline)) void fn_009bfbf5(X86 *RECOMP_CTX c) {
    wr32(0xae40b8u, (uint32_t)(c->r[0]));  /* 009bfbf5 MOV dword ptr [0xae40b8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bfbfa RET */
}
__attribute__((noinline)) void fn_009bfc00(X86 *RECOMP_CTX c) {
    {   /* 009bfc00 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bfc05u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9bfc00u; recomp_jump(c, 0x9bfc05u); return;
}
__attribute__((noinline)) void fn_009bfc05(X86 *RECOMP_CTX c) {
    wr32(0xae409cu, (uint32_t)(c->r[0]));  /* 009bfc05 MOV dword ptr [0xae409c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bfc0a RET */
}
__attribute__((noinline)) void fn_009bfc10(X86 *RECOMP_CTX c) {
    {   /* 009bfc10 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bfc15u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9bfc10u; recomp_jump(c, 0x9bfc15u); return;
}
__attribute__((noinline)) void fn_009bfc15(X86 *RECOMP_CTX c) {
    wr32(0xae40b4u, (uint32_t)(c->r[0]));  /* 009bfc15 MOV dword ptr [0xae40b4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bfc1a RET */
}
__attribute__((noinline)) void fn_009bfc20(X86 *RECOMP_CTX c) {
    {   /* 009bfc20 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bfc25u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9bfc20u; recomp_jump(c, 0x9bfc25u); return;
}
__attribute__((noinline)) void fn_009bfc25(X86 *RECOMP_CTX c) {
    wr32(0xae40dcu, (uint32_t)(c->r[0]));  /* 009bfc25 MOV dword ptr [0xae40dc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bfc2a RET */
}
__attribute__((noinline)) void fn_009bfc30(X86 *RECOMP_CTX c) {
    {   /* 009bfc30 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bfc35u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9bfc30u; recomp_jump(c, 0x9bfc35u); return;
}
__attribute__((noinline)) void fn_009bfc35(X86 *RECOMP_CTX c) {
    wr32(0xae40c0u, (uint32_t)(c->r[0]));  /* 009bfc35 MOV dword ptr [0xae40c0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bfc3a RET */
}
__attribute__((noinline)) void fn_009bfc40(X86 *RECOMP_CTX c) {
    {   /* 009bfc40 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bfc45u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9bfc40u; recomp_jump(c, 0x9bfc45u); return;
}
__attribute__((noinline)) void fn_009bfc45(X86 *RECOMP_CTX c) {
    wr32(0xae4098u, (uint32_t)(c->r[0]));  /* 009bfc45 MOV dword ptr [0xae4098],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bfc4a RET */
}
__attribute__((noinline)) void fn_009bfc50(X86 *RECOMP_CTX c) {
    {   /* 009bfc50 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bfc55u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9bfc50u; recomp_jump(c, 0x9bfc55u); return;
}
__attribute__((noinline)) void fn_009bfc55(X86 *RECOMP_CTX c) {
    wr32(0xae40e8u, (uint32_t)(c->r[0]));  /* 009bfc55 MOV dword ptr [0xae40e8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bfc5a RET */
}
__attribute__((noinline)) void fn_009bfc60(X86 *RECOMP_CTX c) {
    {   /* 009bfc60 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bfc65u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9bfc60u; recomp_jump(c, 0x9bfc65u); return;
}
__attribute__((noinline)) void fn_009bfc65(X86 *RECOMP_CTX c) {
    wr32(0xae40a4u, (uint32_t)(c->r[0]));  /* 009bfc65 MOV dword ptr [0xae40a4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bfc6a RET */
}
__attribute__((noinline)) void fn_009bfc70(X86 *RECOMP_CTX c) {
    {   /* 009bfc70 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bfc75u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9bfc70u; recomp_jump(c, 0x9bfc75u); return;
}
__attribute__((noinline)) void fn_009bfc75(X86 *RECOMP_CTX c) {
    wr32(0xae40acu, (uint32_t)(c->r[0]));  /* 009bfc75 MOV dword ptr [0xae40ac],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bfc7a RET */
}
__attribute__((noinline)) void fn_009bfc80(X86 *RECOMP_CTX c) {
    {   /* 009bfc80 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bfc85u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9bfc80u; recomp_jump(c, 0x9bfc85u); return;
}
__attribute__((noinline)) void fn_009bfc85(X86 *RECOMP_CTX c) {
    wr32(0xae40ecu, (uint32_t)(c->r[0]));  /* 009bfc85 MOV dword ptr [0xae40ec],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bfc8a RET */
}
__attribute__((noinline)) void fn_009bfc90(X86 *RECOMP_CTX c) {
    {   /* 009bfc90 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bfc95u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9bfc90u; recomp_jump(c, 0x9bfc95u); return;
}
__attribute__((noinline)) void fn_009bfc95(X86 *RECOMP_CTX c) {
    wr32(0xae40d4u, (uint32_t)(c->r[0]));  /* 009bfc95 MOV dword ptr [0xae40d4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bfc9a RET */
}
__attribute__((noinline)) void fn_009bfca0(X86 *RECOMP_CTX c) {
    {   /* 009bfca0 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bfca5u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9bfca0u; recomp_jump(c, 0x9bfca5u); return;
}
__attribute__((noinline)) void fn_009bfca5(X86 *RECOMP_CTX c) {
    wr32(0xae40a8u, (uint32_t)(c->r[0]));  /* 009bfca5 MOV dword ptr [0xae40a8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bfcaa RET */
}
__attribute__((noinline)) void fn_009bfcb0(X86 *RECOMP_CTX c) {
    {   /* 009bfcb0 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bfcb5u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9bfcb0u; recomp_jump(c, 0x9bfcb5u); return;
}
__attribute__((noinline)) void fn_009bfcb5(X86 *RECOMP_CTX c) {
    wr32(0xae40e4u, (uint32_t)(c->r[0]));  /* 009bfcb5 MOV dword ptr [0xae40e4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bfcba RET */
}
__attribute__((noinline)) void fn_009bfcc0(X86 *RECOMP_CTX c) {
    {   /* 009bfcc0 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bfcc5u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9bfcc0u; recomp_jump(c, 0x9bfcc5u); return;
}
__attribute__((noinline)) void fn_009bfcc5(X86 *RECOMP_CTX c) {
    wr32(0xae40a0u, (uint32_t)(c->r[0]));  /* 009bfcc5 MOV dword ptr [0xae40a0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bfcca RET */
}
__attribute__((noinline)) void fn_009bfcd0(X86 *RECOMP_CTX c) {
    {   /* 009bfcd0 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bfcd5u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9bfcd0u; recomp_jump(c, 0x9bfcd5u); return;
}
__attribute__((noinline)) void fn_009bfcd5(X86 *RECOMP_CTX c) {
    wr32(0xae40bcu, (uint32_t)(c->r[0]));  /* 009bfcd5 MOV dword ptr [0xae40bc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bfcda RET */
}
__attribute__((noinline)) void fn_009bfce0(X86 *RECOMP_CTX c) {
    {   /* 009bfce0 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bfce5u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9bfce0u; recomp_jump(c, 0x9bfce5u); return;
}
__attribute__((noinline)) void fn_009bfce5(X86 *RECOMP_CTX c) {
    wr32(0xae40ccu, (uint32_t)(c->r[0]));  /* 009bfce5 MOV dword ptr [0xae40cc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bfcea RET */
}
__attribute__((noinline)) void fn_009bfcf0(X86 *RECOMP_CTX c) {
    {   /* 009bfcf0 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bfcf5u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9bfcf0u; recomp_jump(c, 0x9bfcf5u); return;
}
__attribute__((noinline)) void fn_009bfcf5(X86 *RECOMP_CTX c) {
    wr32(0xae40c8u, (uint32_t)(c->r[0]));  /* 009bfcf5 MOV dword ptr [0xae40c8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bfcfa RET */
}
__attribute__((noinline)) void fn_009bfd00(X86 *RECOMP_CTX c) {
    {   /* 009bfd00 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bfd05u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9bfd00u; recomp_jump(c, 0x9bfd05u); return;
}
__attribute__((noinline)) void fn_009bfd05(X86 *RECOMP_CTX c) {
    wr32(0xae40d0u, (uint32_t)(c->r[0]));  /* 009bfd05 MOV dword ptr [0xae40d0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bfd0a RET */
}
__attribute__((noinline)) void fn_009bfd10(X86 *RECOMP_CTX c) {
    {   /* 009bfd10 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bfd15u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9bfd10u; recomp_jump(c, 0x9bfd15u); return;
}
__attribute__((noinline)) void fn_009bfd15(X86 *RECOMP_CTX c) {
    wr32(0xae40c4u, (uint32_t)(c->r[0]));  /* 009bfd15 MOV dword ptr [0xae40c4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bfd1a RET */
}
__attribute__((noinline)) void fn_009bfd20(X86 *RECOMP_CTX c) {
    {   /* 009bfd20 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bfd25u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9bfd20u; recomp_jump(c, 0x9bfd25u); return;
}
__attribute__((noinline)) void fn_009bfd25(X86 *RECOMP_CTX c) {
    wr32(0xae40b0u, (uint32_t)(c->r[0]));  /* 009bfd25 MOV dword ptr [0xae40b0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bfd2a RET */
}
__attribute__((noinline)) void fn_009bfd30(X86 *RECOMP_CTX c) {
    {   /* 009bfd30 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bfd35u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9bfd30u; recomp_jump(c, 0x9bfd35u); return;
}
__attribute__((noinline)) void fn_009bfd35(X86 *RECOMP_CTX c) {
    wr32(0xae40d8u, (uint32_t)(c->r[0]));  /* 009bfd35 MOV dword ptr [0xae40d8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bfd3a RET */
}
__attribute__((noinline)) void fn_009bfd40(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae40e0u;  /* 009bfd40 MOV ECX,0xae40e0 */
    c->eip = 0x9bfd45u; recomp_jump(c, 0x6f0c20u); return;  /* 009bfd45 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009bfd50(X86 *RECOMP_CTX c) {
    {   /* 009bfd50 PUSH 0xb48a0c */
        uint32_t v_ = 0xb48a0cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009bfd55 PUSH 0xa2c468 */
        uint32_t v_ = 0xa2c468u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae4090u;  /* 009bfd5a MOV ECX,0xae4090 */
    {   /* 009bfd5f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bfd64u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9bfd5fu; recomp_jump(c, 0x9bfd64u); return;
}
__attribute__((noinline)) void fn_009bfd64(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bfd64 RET */
}
__attribute__((noinline)) void fn_009bfd70(X86 *RECOMP_CTX c) {
    {   /* 009bfd70 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bfd75u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9bfd70u; recomp_jump(c, 0x9bfd75u); return;
}
__attribute__((noinline)) void fn_009bfd75(X86 *RECOMP_CTX c) {
    wr32(0xae4110u, (uint32_t)(c->r[0]));  /* 009bfd75 MOV dword ptr [0xae4110],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bfd7a RET */
}
__attribute__((noinline)) void fn_009bfd80(X86 *RECOMP_CTX c) {
    {   /* 009bfd80 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bfd85u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9bfd80u; recomp_jump(c, 0x9bfd85u); return;
}
__attribute__((noinline)) void fn_009bfd85(X86 *RECOMP_CTX c) {
    wr32(0xae40f4u, (uint32_t)(c->r[0]));  /* 009bfd85 MOV dword ptr [0xae40f4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bfd8a RET */
}
__attribute__((noinline)) void fn_009bfd90(X86 *RECOMP_CTX c) {
    {   /* 009bfd90 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bfd95u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9bfd90u; recomp_jump(c, 0x9bfd95u); return;
}
__attribute__((noinline)) void fn_009bfd95(X86 *RECOMP_CTX c) {
    wr32(0xae410cu, (uint32_t)(c->r[0]));  /* 009bfd95 MOV dword ptr [0xae410c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bfd9a RET */
}
__attribute__((noinline)) void fn_009bfda0(X86 *RECOMP_CTX c) {
    {   /* 009bfda0 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bfda5u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9bfda0u; recomp_jump(c, 0x9bfda5u); return;
}
__attribute__((noinline)) void fn_009bfda5(X86 *RECOMP_CTX c) {
    wr32(0xae4134u, (uint32_t)(c->r[0]));  /* 009bfda5 MOV dword ptr [0xae4134],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bfdaa RET */
}
__attribute__((noinline)) void fn_009bfdb0(X86 *RECOMP_CTX c) {
    {   /* 009bfdb0 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bfdb5u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9bfdb0u; recomp_jump(c, 0x9bfdb5u); return;
}
__attribute__((noinline)) void fn_009bfdb5(X86 *RECOMP_CTX c) {
    wr32(0xae4118u, (uint32_t)(c->r[0]));  /* 009bfdb5 MOV dword ptr [0xae4118],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bfdba RET */
}
__attribute__((noinline)) void fn_009bfdc0(X86 *RECOMP_CTX c) {
    {   /* 009bfdc0 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bfdc5u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9bfdc0u; recomp_jump(c, 0x9bfdc5u); return;
}
__attribute__((noinline)) void fn_009bfdc5(X86 *RECOMP_CTX c) {
    wr32(0xae40f0u, (uint32_t)(c->r[0]));  /* 009bfdc5 MOV dword ptr [0xae40f0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bfdca RET */
}
__attribute__((noinline)) void fn_009bfdd0(X86 *RECOMP_CTX c) {
    {   /* 009bfdd0 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bfdd5u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9bfdd0u; recomp_jump(c, 0x9bfdd5u); return;
}
__attribute__((noinline)) void fn_009bfdd5(X86 *RECOMP_CTX c) {
    wr32(0xae4140u, (uint32_t)(c->r[0]));  /* 009bfdd5 MOV dword ptr [0xae4140],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bfdda RET */
}
__attribute__((noinline)) void fn_009bfde0(X86 *RECOMP_CTX c) {
    {   /* 009bfde0 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bfde5u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9bfde0u; recomp_jump(c, 0x9bfde5u); return;
}
__attribute__((noinline)) void fn_009bfde5(X86 *RECOMP_CTX c) {
    wr32(0xae40fcu, (uint32_t)(c->r[0]));  /* 009bfde5 MOV dword ptr [0xae40fc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bfdea RET */
}
__attribute__((noinline)) void fn_009bfdf0(X86 *RECOMP_CTX c) {
    {   /* 009bfdf0 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bfdf5u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9bfdf0u; recomp_jump(c, 0x9bfdf5u); return;
}
__attribute__((noinline)) void fn_009bfdf5(X86 *RECOMP_CTX c) {
    wr32(0xae4104u, (uint32_t)(c->r[0]));  /* 009bfdf5 MOV dword ptr [0xae4104],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bfdfa RET */
}
__attribute__((noinline)) void fn_009bfe00(X86 *RECOMP_CTX c) {
    {   /* 009bfe00 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bfe05u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9bfe00u; recomp_jump(c, 0x9bfe05u); return;
}
__attribute__((noinline)) void fn_009bfe05(X86 *RECOMP_CTX c) {
    wr32(0xae4144u, (uint32_t)(c->r[0]));  /* 009bfe05 MOV dword ptr [0xae4144],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bfe0a RET */
}
__attribute__((noinline)) void fn_009bfe10(X86 *RECOMP_CTX c) {
    {   /* 009bfe10 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bfe15u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9bfe10u; recomp_jump(c, 0x9bfe15u); return;
}
__attribute__((noinline)) void fn_009bfe15(X86 *RECOMP_CTX c) {
    wr32(0xae412cu, (uint32_t)(c->r[0]));  /* 009bfe15 MOV dword ptr [0xae412c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bfe1a RET */
}
__attribute__((noinline)) void fn_009bfe20(X86 *RECOMP_CTX c) {
    {   /* 009bfe20 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bfe25u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9bfe20u; recomp_jump(c, 0x9bfe25u); return;
}
__attribute__((noinline)) void fn_009bfe25(X86 *RECOMP_CTX c) {
    wr32(0xae4100u, (uint32_t)(c->r[0]));  /* 009bfe25 MOV dword ptr [0xae4100],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bfe2a RET */
}
__attribute__((noinline)) void fn_009bfe30(X86 *RECOMP_CTX c) {
    {   /* 009bfe30 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bfe35u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9bfe30u; recomp_jump(c, 0x9bfe35u); return;
}
__attribute__((noinline)) void fn_009bfe35(X86 *RECOMP_CTX c) {
    wr32(0xae413cu, (uint32_t)(c->r[0]));  /* 009bfe35 MOV dword ptr [0xae413c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bfe3a RET */
}
__attribute__((noinline)) void fn_009bfe40(X86 *RECOMP_CTX c) {
    {   /* 009bfe40 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bfe45u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9bfe40u; recomp_jump(c, 0x9bfe45u); return;
}
__attribute__((noinline)) void fn_009bfe45(X86 *RECOMP_CTX c) {
    wr32(0xae40f8u, (uint32_t)(c->r[0]));  /* 009bfe45 MOV dword ptr [0xae40f8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bfe4a RET */
}
__attribute__((noinline)) void fn_009bfe50(X86 *RECOMP_CTX c) {
    {   /* 009bfe50 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bfe55u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9bfe50u; recomp_jump(c, 0x9bfe55u); return;
}
__attribute__((noinline)) void fn_009bfe55(X86 *RECOMP_CTX c) {
    wr32(0xae4114u, (uint32_t)(c->r[0]));  /* 009bfe55 MOV dword ptr [0xae4114],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bfe5a RET */
}
__attribute__((noinline)) void fn_009bfe60(X86 *RECOMP_CTX c) {
    {   /* 009bfe60 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bfe65u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9bfe60u; recomp_jump(c, 0x9bfe65u); return;
}
__attribute__((noinline)) void fn_009bfe65(X86 *RECOMP_CTX c) {
    wr32(0xae4124u, (uint32_t)(c->r[0]));  /* 009bfe65 MOV dword ptr [0xae4124],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bfe6a RET */
}
__attribute__((noinline)) void fn_009bfe70(X86 *RECOMP_CTX c) {
    {   /* 009bfe70 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bfe75u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9bfe70u; recomp_jump(c, 0x9bfe75u); return;
}
__attribute__((noinline)) void fn_009bfe75(X86 *RECOMP_CTX c) {
    wr32(0xae4120u, (uint32_t)(c->r[0]));  /* 009bfe75 MOV dword ptr [0xae4120],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bfe7a RET */
}
__attribute__((noinline)) void fn_009bfe80(X86 *RECOMP_CTX c) {
    {   /* 009bfe80 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bfe85u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9bfe80u; recomp_jump(c, 0x9bfe85u); return;
}
__attribute__((noinline)) void fn_009bfe85(X86 *RECOMP_CTX c) {
    wr32(0xae4128u, (uint32_t)(c->r[0]));  /* 009bfe85 MOV dword ptr [0xae4128],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bfe8a RET */
}
__attribute__((noinline)) void fn_009bfe90(X86 *RECOMP_CTX c) {
    {   /* 009bfe90 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bfe95u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9bfe90u; recomp_jump(c, 0x9bfe95u); return;
}
__attribute__((noinline)) void fn_009bfe95(X86 *RECOMP_CTX c) {
    wr32(0xae411cu, (uint32_t)(c->r[0]));  /* 009bfe95 MOV dword ptr [0xae411c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bfe9a RET */
}
__attribute__((noinline)) void fn_009bfea0(X86 *RECOMP_CTX c) {
    {   /* 009bfea0 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bfea5u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9bfea0u; recomp_jump(c, 0x9bfea5u); return;
}
__attribute__((noinline)) void fn_009bfea5(X86 *RECOMP_CTX c) {
    wr32(0xae4108u, (uint32_t)(c->r[0]));  /* 009bfea5 MOV dword ptr [0xae4108],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bfeaa RET */
}
__attribute__((noinline)) void fn_009bfeb0(X86 *RECOMP_CTX c) {
    {   /* 009bfeb0 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bfeb5u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9bfeb0u; recomp_jump(c, 0x9bfeb5u); return;
}
__attribute__((noinline)) void fn_009bfeb5(X86 *RECOMP_CTX c) {
    wr32(0xae4130u, (uint32_t)(c->r[0]));  /* 009bfeb5 MOV dword ptr [0xae4130],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bfeba RET */
}
__attribute__((noinline)) void fn_009bfec0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae4138u;  /* 009bfec0 MOV ECX,0xae4138 */
    c->eip = 0x9bfec5u; recomp_jump(c, 0x6f0c20u); return;  /* 009bfec5 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009bfed0(X86 *RECOMP_CTX c) {
    {   /* 009bfed0 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bfed5u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9bfed0u; recomp_jump(c, 0x9bfed5u); return;
}
__attribute__((noinline)) void fn_009bfed5(X86 *RECOMP_CTX c) {
    wr32(0xae4188u, (uint32_t)(c->r[0]));  /* 009bfed5 MOV dword ptr [0xae4188],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bfeda RET */
}
__attribute__((noinline)) void fn_009bfee0(X86 *RECOMP_CTX c) {
    {   /* 009bfee0 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bfee5u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9bfee0u; recomp_jump(c, 0x9bfee5u); return;
}
__attribute__((noinline)) void fn_009bfee5(X86 *RECOMP_CTX c) {
    wr32(0xae4164u, (uint32_t)(c->r[0]));  /* 009bfee5 MOV dword ptr [0xae4164],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bfeea RET */
}
__attribute__((noinline)) void fn_009bfef0(X86 *RECOMP_CTX c) {
    {   /* 009bfef0 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bfef5u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9bfef0u; recomp_jump(c, 0x9bfef5u); return;
}
__attribute__((noinline)) void fn_009bfef5(X86 *RECOMP_CTX c) {
    wr32(0xae4184u, (uint32_t)(c->r[0]));  /* 009bfef5 MOV dword ptr [0xae4184],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bfefa RET */
}
__attribute__((noinline)) void fn_009bff00(X86 *RECOMP_CTX c) {
    {   /* 009bff00 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bff05u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9bff00u; recomp_jump(c, 0x9bff05u); return;
}
__attribute__((noinline)) void fn_009bff05(X86 *RECOMP_CTX c) {
    wr32(0xae41d4u, (uint32_t)(c->r[0]));  /* 009bff05 MOV dword ptr [0xae41d4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bff0a RET */
}
__attribute__((noinline)) void fn_009bff10(X86 *RECOMP_CTX c) {
    {   /* 009bff10 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bff15u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9bff10u; recomp_jump(c, 0x9bff15u); return;
}
__attribute__((noinline)) void fn_009bff15(X86 *RECOMP_CTX c) {
    wr32(0xae41a8u, (uint32_t)(c->r[0]));  /* 009bff15 MOV dword ptr [0xae41a8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bff1a RET */
}
__attribute__((noinline)) void fn_009bff20(X86 *RECOMP_CTX c) {
    {   /* 009bff20 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bff25u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9bff20u; recomp_jump(c, 0x9bff25u); return;
}
__attribute__((noinline)) void fn_009bff25(X86 *RECOMP_CTX c) {
    wr32(0xae4160u, (uint32_t)(c->r[0]));  /* 009bff25 MOV dword ptr [0xae4160],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bff2a RET */
}
__attribute__((noinline)) void fn_009bff30(X86 *RECOMP_CTX c) {
    {   /* 009bff30 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bff35u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9bff30u; recomp_jump(c, 0x9bff35u); return;
}
__attribute__((noinline)) void fn_009bff35(X86 *RECOMP_CTX c) {
    wr32(0xae41e8u, (uint32_t)(c->r[0]));  /* 009bff35 MOV dword ptr [0xae41e8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bff3a RET */
}
__attribute__((noinline)) void fn_009bff40(X86 *RECOMP_CTX c) {
    {   /* 009bff40 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bff45u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9bff40u; recomp_jump(c, 0x9bff45u); return;
}
__attribute__((noinline)) void fn_009bff45(X86 *RECOMP_CTX c) {
    wr32(0xae416cu, (uint32_t)(c->r[0]));  /* 009bff45 MOV dword ptr [0xae416c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bff4a RET */
}
__attribute__((noinline)) void fn_009bff50(X86 *RECOMP_CTX c) {
    {   /* 009bff50 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bff55u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9bff50u; recomp_jump(c, 0x9bff55u); return;
}
__attribute__((noinline)) void fn_009bff55(X86 *RECOMP_CTX c) {
    wr32(0xae4174u, (uint32_t)(c->r[0]));  /* 009bff55 MOV dword ptr [0xae4174],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bff5a RET */
}
__attribute__((noinline)) void fn_009bff60(X86 *RECOMP_CTX c) {
    {   /* 009bff60 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bff65u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9bff60u; recomp_jump(c, 0x9bff65u); return;
}
__attribute__((noinline)) void fn_009bff65(X86 *RECOMP_CTX c) {
    wr32(0xae41ecu, (uint32_t)(c->r[0]));  /* 009bff65 MOV dword ptr [0xae41ec],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bff6a RET */
}
__attribute__((noinline)) void fn_009bff70(X86 *RECOMP_CTX c) {
    {   /* 009bff70 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bff75u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9bff70u; recomp_jump(c, 0x9bff75u); return;
}
__attribute__((noinline)) void fn_009bff75(X86 *RECOMP_CTX c) {
    wr32(0xae41ccu, (uint32_t)(c->r[0]));  /* 009bff75 MOV dword ptr [0xae41cc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bff7a RET */
}
__attribute__((noinline)) void fn_009bff80(X86 *RECOMP_CTX c) {
    {   /* 009bff80 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bff85u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9bff80u; recomp_jump(c, 0x9bff85u); return;
}
__attribute__((noinline)) void fn_009bff85(X86 *RECOMP_CTX c) {
    wr32(0xae4170u, (uint32_t)(c->r[0]));  /* 009bff85 MOV dword ptr [0xae4170],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bff8a RET */
}
__attribute__((noinline)) void fn_009bff90(X86 *RECOMP_CTX c) {
    {   /* 009bff90 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bff95u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9bff90u; recomp_jump(c, 0x9bff95u); return;
}
__attribute__((noinline)) void fn_009bff95(X86 *RECOMP_CTX c) {
    wr32(0xae41dcu, (uint32_t)(c->r[0]));  /* 009bff95 MOV dword ptr [0xae41dc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bff9a RET */
}
__attribute__((noinline)) void fn_009bffa0(X86 *RECOMP_CTX c) {
    {   /* 009bffa0 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bffa5u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9bffa0u; recomp_jump(c, 0x9bffa5u); return;
}
__attribute__((noinline)) void fn_009bffa5(X86 *RECOMP_CTX c) {
    wr32(0xae4168u, (uint32_t)(c->r[0]));  /* 009bffa5 MOV dword ptr [0xae4168],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bffaa RET */
}
__attribute__((noinline)) void fn_009bffb0(X86 *RECOMP_CTX c) {
    {   /* 009bffb0 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bffb5u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9bffb0u; recomp_jump(c, 0x9bffb5u); return;
}
__attribute__((noinline)) void fn_009bffb5(X86 *RECOMP_CTX c) {
    wr32(0xae418cu, (uint32_t)(c->r[0]));  /* 009bffb5 MOV dword ptr [0xae418c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bffba RET */
}
__attribute__((noinline)) void fn_009bffc0(X86 *RECOMP_CTX c) {
    {   /* 009bffc0 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bffc5u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9bffc0u; recomp_jump(c, 0x9bffc5u); return;
}
__attribute__((noinline)) void fn_009bffc5(X86 *RECOMP_CTX c) {
    wr32(0xae41bcu, (uint32_t)(c->r[0]));  /* 009bffc5 MOV dword ptr [0xae41bc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bffca RET */
}
__attribute__((noinline)) void fn_009bffd0(X86 *RECOMP_CTX c) {
    {   /* 009bffd0 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bffd5u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9bffd0u; recomp_jump(c, 0x9bffd5u); return;
}
__attribute__((noinline)) void fn_009bffd5(X86 *RECOMP_CTX c) {
    wr32(0xae41b8u, (uint32_t)(c->r[0]));  /* 009bffd5 MOV dword ptr [0xae41b8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bffda RET */
}
__attribute__((noinline)) void fn_009bffe0(X86 *RECOMP_CTX c) {
    {   /* 009bffe0 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bffe5u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9bffe0u; recomp_jump(c, 0x9bffe5u); return;
}
__attribute__((noinline)) void fn_009bffe5(X86 *RECOMP_CTX c) {
    wr32(0xae41c8u, (uint32_t)(c->r[0]));  /* 009bffe5 MOV dword ptr [0xae41c8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bffea RET */
}
__attribute__((noinline)) void fn_009bfff0(X86 *RECOMP_CTX c) {
    {   /* 009bfff0 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9bfff5u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9bfff0u; recomp_jump(c, 0x9bfff5u); return;
}
__attribute__((noinline)) void fn_009bfff5(X86 *RECOMP_CTX c) {
    wr32(0xae41acu, (uint32_t)(c->r[0]));  /* 009bfff5 MOV dword ptr [0xae41ac],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009bfffa RET */
}
bool unit_009be620(X86* c, uint32_t va) {
    switch (va) {
    case 0x9be620: fn_009be620(c); return true;
    case 0x9be625: fn_009be625(c); return true;
    case 0x9be630: fn_009be630(c); return true;
    case 0x9be635: fn_009be635(c); return true;
    case 0x9be640: fn_009be640(c); return true;
    case 0x9be645: fn_009be645(c); return true;
    case 0x9be650: fn_009be650(c); return true;
    case 0x9be660: fn_009be660(c); return true;
    case 0x9be665: fn_009be665(c); return true;
    case 0x9be670: fn_009be670(c); return true;
    case 0x9be675: fn_009be675(c); return true;
    case 0x9be680: fn_009be680(c); return true;
    case 0x9be685: fn_009be685(c); return true;
    case 0x9be690: fn_009be690(c); return true;
    case 0x9be695: fn_009be695(c); return true;
    case 0x9be6a0: fn_009be6a0(c); return true;
    case 0x9be6a5: fn_009be6a5(c); return true;
    case 0x9be6b0: fn_009be6b0(c); return true;
    case 0x9be6b5: fn_009be6b5(c); return true;
    case 0x9be6c0: fn_009be6c0(c); return true;
    case 0x9be6c5: fn_009be6c5(c); return true;
    case 0x9be6d0: fn_009be6d0(c); return true;
    case 0x9be6d5: fn_009be6d5(c); return true;
    case 0x9be6e0: fn_009be6e0(c); return true;
    case 0x9be6e5: fn_009be6e5(c); return true;
    case 0x9be6f0: fn_009be6f0(c); return true;
    case 0x9be6f5: fn_009be6f5(c); return true;
    case 0x9be700: fn_009be700(c); return true;
    case 0x9be705: fn_009be705(c); return true;
    case 0x9be710: fn_009be710(c); return true;
    case 0x9be715: fn_009be715(c); return true;
    case 0x9be720: fn_009be720(c); return true;
    case 0x9be725: fn_009be725(c); return true;
    case 0x9be730: fn_009be730(c); return true;
    case 0x9be735: fn_009be735(c); return true;
    case 0x9be740: fn_009be740(c); return true;
    case 0x9be745: fn_009be745(c); return true;
    case 0x9be750: fn_009be750(c); return true;
    case 0x9be755: fn_009be755(c); return true;
    case 0x9be760: fn_009be760(c); return true;
    case 0x9be765: fn_009be765(c); return true;
    case 0x9be770: fn_009be770(c); return true;
    case 0x9be775: fn_009be775(c); return true;
    case 0x9be780: fn_009be780(c); return true;
    case 0x9be785: fn_009be785(c); return true;
    case 0x9be790: fn_009be790(c); return true;
    case 0x9be795: fn_009be795(c); return true;
    case 0x9be7a0: fn_009be7a0(c); return true;
    case 0x9be7a5: fn_009be7a5(c); return true;
    case 0x9be7b0: fn_009be7b0(c); return true;
    case 0x9be7c0: fn_009be7c0(c); return true;
    case 0x9be7c5: fn_009be7c5(c); return true;
    case 0x9be7d0: fn_009be7d0(c); return true;
    case 0x9be7d5: fn_009be7d5(c); return true;
    case 0x9be7e0: fn_009be7e0(c); return true;
    case 0x9be7e5: fn_009be7e5(c); return true;
    case 0x9be7f0: fn_009be7f0(c); return true;
    case 0x9be7f5: fn_009be7f5(c); return true;
    case 0x9be800: fn_009be800(c); return true;
    case 0x9be805: fn_009be805(c); return true;
    case 0x9be810: fn_009be810(c); return true;
    case 0x9be815: fn_009be815(c); return true;
    case 0x9be820: fn_009be820(c); return true;
    case 0x9be825: fn_009be825(c); return true;
    case 0x9be830: fn_009be830(c); return true;
    case 0x9be835: fn_009be835(c); return true;
    case 0x9be840: fn_009be840(c); return true;
    case 0x9be845: fn_009be845(c); return true;
    case 0x9be850: fn_009be850(c); return true;
    case 0x9be855: fn_009be855(c); return true;
    case 0x9be860: fn_009be860(c); return true;
    case 0x9be865: fn_009be865(c); return true;
    case 0x9be870: fn_009be870(c); return true;
    case 0x9be875: fn_009be875(c); return true;
    case 0x9be880: fn_009be880(c); return true;
    case 0x9be885: fn_009be885(c); return true;
    case 0x9be890: fn_009be890(c); return true;
    case 0x9be895: fn_009be895(c); return true;
    case 0x9be8a0: fn_009be8a0(c); return true;
    case 0x9be8a5: fn_009be8a5(c); return true;
    case 0x9be8b0: fn_009be8b0(c); return true;
    case 0x9be8b5: fn_009be8b5(c); return true;
    case 0x9be8c0: fn_009be8c0(c); return true;
    case 0x9be8c5: fn_009be8c5(c); return true;
    case 0x9be8d0: fn_009be8d0(c); return true;
    case 0x9be8d5: fn_009be8d5(c); return true;
    case 0x9be8e0: fn_009be8e0(c); return true;
    case 0x9be8e5: fn_009be8e5(c); return true;
    case 0x9be8f0: fn_009be8f0(c); return true;
    case 0x9be8f5: fn_009be8f5(c); return true;
    case 0x9be900: fn_009be900(c); return true;
    case 0x9be905: fn_009be905(c); return true;
    case 0x9be910: fn_009be910(c); return true;
    case 0x9be920: fn_009be920(c); return true;
    case 0x9be925: fn_009be925(c); return true;
    case 0x9be930: fn_009be930(c); return true;
    case 0x9be935: fn_009be935(c); return true;
    case 0x9be940: fn_009be940(c); return true;
    case 0x9be945: fn_009be945(c); return true;
    case 0x9be950: fn_009be950(c); return true;
    case 0x9be955: fn_009be955(c); return true;
    case 0x9be960: fn_009be960(c); return true;
    case 0x9be965: fn_009be965(c); return true;
    case 0x9be970: fn_009be970(c); return true;
    case 0x9be975: fn_009be975(c); return true;
    case 0x9be980: fn_009be980(c); return true;
    case 0x9be985: fn_009be985(c); return true;
    case 0x9be990: fn_009be990(c); return true;
    case 0x9be995: fn_009be995(c); return true;
    case 0x9be9a0: fn_009be9a0(c); return true;
    case 0x9be9a5: fn_009be9a5(c); return true;
    case 0x9be9b0: fn_009be9b0(c); return true;
    case 0x9be9b5: fn_009be9b5(c); return true;
    case 0x9be9c0: fn_009be9c0(c); return true;
    case 0x9be9c5: fn_009be9c5(c); return true;
    case 0x9be9d0: fn_009be9d0(c); return true;
    case 0x9be9d5: fn_009be9d5(c); return true;
    case 0x9be9e0: fn_009be9e0(c); return true;
    case 0x9be9e5: fn_009be9e5(c); return true;
    case 0x9be9f0: fn_009be9f0(c); return true;
    case 0x9be9f5: fn_009be9f5(c); return true;
    case 0x9bea00: fn_009bea00(c); return true;
    case 0x9bea05: fn_009bea05(c); return true;
    case 0x9bea10: fn_009bea10(c); return true;
    case 0x9bea15: fn_009bea15(c); return true;
    case 0x9bea20: fn_009bea20(c); return true;
    case 0x9bea25: fn_009bea25(c); return true;
    case 0x9bea30: fn_009bea30(c); return true;
    case 0x9bea35: fn_009bea35(c); return true;
    case 0x9bea40: fn_009bea40(c); return true;
    case 0x9bea45: fn_009bea45(c); return true;
    case 0x9bea50: fn_009bea50(c); return true;
    case 0x9bea55: fn_009bea55(c); return true;
    case 0x9bea60: fn_009bea60(c); return true;
    case 0x9bea65: fn_009bea65(c); return true;
    case 0x9bea70: fn_009bea70(c); return true;
    case 0x9bea80: fn_009bea80(c); return true;
    case 0x9bea8a: fn_009bea8a(c); return true;
    case 0x9bea90: fn_009bea90(c); return true;
    case 0x9bea95: fn_009bea95(c); return true;
    case 0x9beaa0: fn_009beaa0(c); return true;
    case 0x9beaa5: fn_009beaa5(c); return true;
    case 0x9beab0: fn_009beab0(c); return true;
    case 0x9beab5: fn_009beab5(c); return true;
    case 0x9beac0: fn_009beac0(c); return true;
    case 0x9beac5: fn_009beac5(c); return true;
    case 0x9bead0: fn_009bead0(c); return true;
    case 0x9bead5: fn_009bead5(c); return true;
    case 0x9beae0: fn_009beae0(c); return true;
    case 0x9beae5: fn_009beae5(c); return true;
    case 0x9beaf0: fn_009beaf0(c); return true;
    case 0x9beaf5: fn_009beaf5(c); return true;
    case 0x9beb00: fn_009beb00(c); return true;
    case 0x9beb05: fn_009beb05(c); return true;
    case 0x9beb10: fn_009beb10(c); return true;
    case 0x9beb15: fn_009beb15(c); return true;
    case 0x9beb20: fn_009beb20(c); return true;
    case 0x9beb25: fn_009beb25(c); return true;
    case 0x9beb30: fn_009beb30(c); return true;
    case 0x9beb35: fn_009beb35(c); return true;
    case 0x9beb40: fn_009beb40(c); return true;
    case 0x9beb45: fn_009beb45(c); return true;
    case 0x9beb50: fn_009beb50(c); return true;
    case 0x9beb55: fn_009beb55(c); return true;
    case 0x9beb60: fn_009beb60(c); return true;
    case 0x9beb65: fn_009beb65(c); return true;
    case 0x9beb70: fn_009beb70(c); return true;
    case 0x9beb75: fn_009beb75(c); return true;
    case 0x9beb80: fn_009beb80(c); return true;
    case 0x9beb85: fn_009beb85(c); return true;
    case 0x9beb90: fn_009beb90(c); return true;
    case 0x9beb95: fn_009beb95(c); return true;
    case 0x9beba0: fn_009beba0(c); return true;
    case 0x9beba5: fn_009beba5(c); return true;
    case 0x9bebb0: fn_009bebb0(c); return true;
    case 0x9bebb5: fn_009bebb5(c); return true;
    case 0x9bebc0: fn_009bebc0(c); return true;
    case 0x9bebc5: fn_009bebc5(c); return true;
    case 0x9bebd0: fn_009bebd0(c); return true;
    case 0x9bebd5: fn_009bebd5(c); return true;
    case 0x9bebe0: fn_009bebe0(c); return true;
    case 0x9bebf0: fn_009bebf0(c); return true;
    case 0x9bebf5: fn_009bebf5(c); return true;
    case 0x9bec00: fn_009bec00(c); return true;
    case 0x9bec05: fn_009bec05(c); return true;
    case 0x9bec10: fn_009bec10(c); return true;
    case 0x9bec15: fn_009bec15(c); return true;
    case 0x9bec20: fn_009bec20(c); return true;
    case 0x9bec25: fn_009bec25(c); return true;
    case 0x9bec30: fn_009bec30(c); return true;
    case 0x9bec35: fn_009bec35(c); return true;
    case 0x9bec40: fn_009bec40(c); return true;
    case 0x9bec45: fn_009bec45(c); return true;
    case 0x9bec50: fn_009bec50(c); return true;
    case 0x9bec55: fn_009bec55(c); return true;
    case 0x9bec60: fn_009bec60(c); return true;
    case 0x9bec65: fn_009bec65(c); return true;
    case 0x9bec70: fn_009bec70(c); return true;
    case 0x9bec75: fn_009bec75(c); return true;
    case 0x9bec80: fn_009bec80(c); return true;
    case 0x9bec85: fn_009bec85(c); return true;
    case 0x9bec90: fn_009bec90(c); return true;
    case 0x9bec95: fn_009bec95(c); return true;
    case 0x9beca0: fn_009beca0(c); return true;
    case 0x9beca5: fn_009beca5(c); return true;
    case 0x9becb0: fn_009becb0(c); return true;
    case 0x9becb5: fn_009becb5(c); return true;
    case 0x9becc0: fn_009becc0(c); return true;
    case 0x9becc5: fn_009becc5(c); return true;
    case 0x9becd0: fn_009becd0(c); return true;
    case 0x9becd5: fn_009becd5(c); return true;
    case 0x9bece0: fn_009bece0(c); return true;
    case 0x9bece5: fn_009bece5(c); return true;
    case 0x9becf0: fn_009becf0(c); return true;
    case 0x9becf5: fn_009becf5(c); return true;
    case 0x9bed00: fn_009bed00(c); return true;
    case 0x9bed05: fn_009bed05(c); return true;
    case 0x9bed10: fn_009bed10(c); return true;
    case 0x9bed15: fn_009bed15(c); return true;
    case 0x9bed20: fn_009bed20(c); return true;
    case 0x9bed25: fn_009bed25(c); return true;
    case 0x9bed30: fn_009bed30(c); return true;
    case 0x9bed35: fn_009bed35(c); return true;
    case 0x9bed40: fn_009bed40(c); return true;
    case 0x9bed50: fn_009bed50(c); return true;
    case 0x9bed55: fn_009bed55(c); return true;
    case 0x9bed60: fn_009bed60(c); return true;
    case 0x9bed65: fn_009bed65(c); return true;
    case 0x9bed70: fn_009bed70(c); return true;
    case 0x9bed75: fn_009bed75(c); return true;
    case 0x9bed80: fn_009bed80(c); return true;
    case 0x9bed85: fn_009bed85(c); return true;
    case 0x9bed90: fn_009bed90(c); return true;
    case 0x9bed95: fn_009bed95(c); return true;
    case 0x9beda0: fn_009beda0(c); return true;
    case 0x9beda5: fn_009beda5(c); return true;
    case 0x9bedb0: fn_009bedb0(c); return true;
    case 0x9bedb5: fn_009bedb5(c); return true;
    case 0x9bedc0: fn_009bedc0(c); return true;
    case 0x9bedc5: fn_009bedc5(c); return true;
    case 0x9bedd0: fn_009bedd0(c); return true;
    case 0x9bedd5: fn_009bedd5(c); return true;
    case 0x9bede0: fn_009bede0(c); return true;
    case 0x9bede5: fn_009bede5(c); return true;
    case 0x9bedf0: fn_009bedf0(c); return true;
    case 0x9bedf5: fn_009bedf5(c); return true;
    case 0x9bee00: fn_009bee00(c); return true;
    case 0x9bee05: fn_009bee05(c); return true;
    case 0x9bee10: fn_009bee10(c); return true;
    case 0x9bee15: fn_009bee15(c); return true;
    case 0x9bee20: fn_009bee20(c); return true;
    case 0x9bee25: fn_009bee25(c); return true;
    case 0x9bee30: fn_009bee30(c); return true;
    case 0x9bee35: fn_009bee35(c); return true;
    case 0x9bee40: fn_009bee40(c); return true;
    case 0x9bee45: fn_009bee45(c); return true;
    case 0x9bee50: fn_009bee50(c); return true;
    case 0x9bee55: fn_009bee55(c); return true;
    case 0x9bee60: fn_009bee60(c); return true;
    case 0x9bee65: fn_009bee65(c); return true;
    case 0x9bee70: fn_009bee70(c); return true;
    case 0x9bee75: fn_009bee75(c); return true;
    case 0x9bee80: fn_009bee80(c); return true;
    case 0x9bee85: fn_009bee85(c); return true;
    case 0x9bee90: fn_009bee90(c); return true;
    case 0x9bee95: fn_009bee95(c); return true;
    case 0x9beea0: fn_009beea0(c); return true;
    case 0x9beeb0: fn_009beeb0(c); return true;
    case 0x9beec4: fn_009beec4(c); return true;
    case 0x9beece: fn_009beece(c); return true;
    case 0x9beed0: fn_009beed0(c); return true;
    case 0x9beee4: fn_009beee4(c); return true;
    case 0x9beeee: fn_009beeee(c); return true;
    case 0x9beef0: fn_009beef0(c); return true;
    case 0x9bef04: fn_009bef04(c); return true;
    case 0x9bef0e: fn_009bef0e(c); return true;
    case 0x9bef10: fn_009bef10(c); return true;
    case 0x9bef24: fn_009bef24(c); return true;
    case 0x9bef2e: fn_009bef2e(c); return true;
    case 0x9bef30: fn_009bef30(c); return true;
    case 0x9bef44: fn_009bef44(c); return true;
    case 0x9bef4e: fn_009bef4e(c); return true;
    case 0x9bef50: fn_009bef50(c); return true;
    case 0x9bef64: fn_009bef64(c); return true;
    case 0x9bef6e: fn_009bef6e(c); return true;
    case 0x9bef70: fn_009bef70(c); return true;
    case 0x9bef84: fn_009bef84(c); return true;
    case 0x9bef8e: fn_009bef8e(c); return true;
    case 0x9bef90: fn_009bef90(c); return true;
    case 0x9befa4: fn_009befa4(c); return true;
    case 0x9befae: fn_009befae(c); return true;
    case 0x9befb0: fn_009befb0(c); return true;
    case 0x9befc4: fn_009befc4(c); return true;
    case 0x9befce: fn_009befce(c); return true;
    case 0x9befd0: fn_009befd0(c); return true;
    case 0x9befe4: fn_009befe4(c); return true;
    case 0x9befee: fn_009befee(c); return true;
    case 0x9beff0: fn_009beff0(c); return true;
    case 0x9bf004: fn_009bf004(c); return true;
    case 0x9bf00e: fn_009bf00e(c); return true;
    case 0x9bf010: fn_009bf010(c); return true;
    case 0x9bf024: fn_009bf024(c); return true;
    case 0x9bf02e: fn_009bf02e(c); return true;
    case 0x9bf030: fn_009bf030(c); return true;
    case 0x9bf044: fn_009bf044(c); return true;
    case 0x9bf04e: fn_009bf04e(c); return true;
    case 0x9bf050: fn_009bf050(c); return true;
    case 0x9bf064: fn_009bf064(c); return true;
    case 0x9bf06e: fn_009bf06e(c); return true;
    case 0x9bf070: fn_009bf070(c); return true;
    case 0x9bf081: fn_009bf081(c); return true;
    case 0x9bf08b: fn_009bf08b(c); return true;
    case 0x9bf090: fn_009bf090(c); return true;
    case 0x9bf0a1: fn_009bf0a1(c); return true;
    case 0x9bf0ab: fn_009bf0ab(c); return true;
    case 0x9bf0b0: fn_009bf0b0(c); return true;
    case 0x9bf0c1: fn_009bf0c1(c); return true;
    case 0x9bf0cb: fn_009bf0cb(c); return true;
    case 0x9bf0d0: fn_009bf0d0(c); return true;
    case 0x9bf0e1: fn_009bf0e1(c); return true;
    case 0x9bf0eb: fn_009bf0eb(c); return true;
    case 0x9bf0f0: fn_009bf0f0(c); return true;
    case 0x9bf101: fn_009bf101(c); return true;
    case 0x9bf10b: fn_009bf10b(c); return true;
    case 0x9bf110: fn_009bf110(c); return true;
    case 0x9bf124: fn_009bf124(c); return true;
    case 0x9bf12e: fn_009bf12e(c); return true;
    case 0x9bf130: fn_009bf130(c); return true;
    case 0x9bf144: fn_009bf144(c); return true;
    case 0x9bf14e: fn_009bf14e(c); return true;
    case 0x9bf150: fn_009bf150(c); return true;
    case 0x9bf164: fn_009bf164(c); return true;
    case 0x9bf16e: fn_009bf16e(c); return true;
    case 0x9bf170: fn_009bf170(c); return true;
    case 0x9bf184: fn_009bf184(c); return true;
    case 0x9bf18e: fn_009bf18e(c); return true;
    case 0x9bf190: fn_009bf190(c); return true;
    case 0x9bf1a4: fn_009bf1a4(c); return true;
    case 0x9bf1ae: fn_009bf1ae(c); return true;
    case 0x9bf1b0: fn_009bf1b0(c); return true;
    case 0x9bf1c4: fn_009bf1c4(c); return true;
    case 0x9bf1ce: fn_009bf1ce(c); return true;
    case 0x9bf1d0: fn_009bf1d0(c); return true;
    case 0x9bf1e4: fn_009bf1e4(c); return true;
    case 0x9bf1ee: fn_009bf1ee(c); return true;
    case 0x9bf1f0: fn_009bf1f0(c); return true;
    case 0x9bf1f5: fn_009bf1f5(c); return true;
    case 0x9bf200: fn_009bf200(c); return true;
    case 0x9bf205: fn_009bf205(c); return true;
    case 0x9bf210: fn_009bf210(c); return true;
    case 0x9bf215: fn_009bf215(c); return true;
    case 0x9bf220: fn_009bf220(c); return true;
    case 0x9bf225: fn_009bf225(c); return true;
    case 0x9bf230: fn_009bf230(c); return true;
    case 0x9bf235: fn_009bf235(c); return true;
    case 0x9bf240: fn_009bf240(c); return true;
    case 0x9bf245: fn_009bf245(c); return true;
    case 0x9bf250: fn_009bf250(c); return true;
    case 0x9bf255: fn_009bf255(c); return true;
    case 0x9bf260: fn_009bf260(c); return true;
    case 0x9bf265: fn_009bf265(c); return true;
    case 0x9bf270: fn_009bf270(c); return true;
    case 0x9bf275: fn_009bf275(c); return true;
    case 0x9bf280: fn_009bf280(c); return true;
    case 0x9bf285: fn_009bf285(c); return true;
    case 0x9bf290: fn_009bf290(c); return true;
    case 0x9bf295: fn_009bf295(c); return true;
    case 0x9bf2a0: fn_009bf2a0(c); return true;
    case 0x9bf2a5: fn_009bf2a5(c); return true;
    case 0x9bf2b0: fn_009bf2b0(c); return true;
    case 0x9bf2b5: fn_009bf2b5(c); return true;
    case 0x9bf2c0: fn_009bf2c0(c); return true;
    case 0x9bf2c5: fn_009bf2c5(c); return true;
    case 0x9bf2d0: fn_009bf2d0(c); return true;
    case 0x9bf2d5: fn_009bf2d5(c); return true;
    case 0x9bf2e0: fn_009bf2e0(c); return true;
    case 0x9bf2e5: fn_009bf2e5(c); return true;
    case 0x9bf2f0: fn_009bf2f0(c); return true;
    case 0x9bf2f5: fn_009bf2f5(c); return true;
    case 0x9bf300: fn_009bf300(c); return true;
    case 0x9bf305: fn_009bf305(c); return true;
    case 0x9bf310: fn_009bf310(c); return true;
    case 0x9bf315: fn_009bf315(c); return true;
    case 0x9bf320: fn_009bf320(c); return true;
    case 0x9bf325: fn_009bf325(c); return true;
    case 0x9bf330: fn_009bf330(c); return true;
    case 0x9bf335: fn_009bf335(c); return true;
    case 0x9bf340: fn_009bf340(c); return true;
    case 0x9bf350: fn_009bf350(c); return true;
    case 0x9bf361: fn_009bf361(c); return true;
    case 0x9bf36b: fn_009bf36b(c); return true;
    case 0x9bf370: fn_009bf370(c); return true;
    case 0x9bf381: fn_009bf381(c); return true;
    case 0x9bf38b: fn_009bf38b(c); return true;
    case 0x9bf390: fn_009bf390(c); return true;
    case 0x9bf3a4: fn_009bf3a4(c); return true;
    case 0x9bf3ae: fn_009bf3ae(c); return true;
    case 0x9bf3b0: fn_009bf3b0(c); return true;
    case 0x9bf3c4: fn_009bf3c4(c); return true;
    case 0x9bf3ce: fn_009bf3ce(c); return true;
    case 0x9bf3d0: fn_009bf3d0(c); return true;
    case 0x9bf3e1: fn_009bf3e1(c); return true;
    case 0x9bf3eb: fn_009bf3eb(c); return true;
    case 0x9bf3f0: fn_009bf3f0(c); return true;
    case 0x9bf404: fn_009bf404(c); return true;
    case 0x9bf40e: fn_009bf40e(c); return true;
    case 0x9bf410: fn_009bf410(c); return true;
    case 0x9bf421: fn_009bf421(c); return true;
    case 0x9bf42b: fn_009bf42b(c); return true;
    case 0x9bf430: fn_009bf430(c); return true;
    case 0x9bf441: fn_009bf441(c); return true;
    case 0x9bf44b: fn_009bf44b(c); return true;
    case 0x9bf450: fn_009bf450(c); return true;
    case 0x9bf461: fn_009bf461(c); return true;
    case 0x9bf46b: fn_009bf46b(c); return true;
    case 0x9bf470: fn_009bf470(c); return true;
    case 0x9bf481: fn_009bf481(c); return true;
    case 0x9bf48b: fn_009bf48b(c); return true;
    case 0x9bf490: fn_009bf490(c); return true;
    case 0x9bf495: fn_009bf495(c); return true;
    case 0x9bf4a0: fn_009bf4a0(c); return true;
    case 0x9bf4a5: fn_009bf4a5(c); return true;
    case 0x9bf4b0: fn_009bf4b0(c); return true;
    case 0x9bf4b5: fn_009bf4b5(c); return true;
    case 0x9bf4c0: fn_009bf4c0(c); return true;
    case 0x9bf4c5: fn_009bf4c5(c); return true;
    case 0x9bf4d0: fn_009bf4d0(c); return true;
    case 0x9bf4d5: fn_009bf4d5(c); return true;
    case 0x9bf4e0: fn_009bf4e0(c); return true;
    case 0x9bf4e5: fn_009bf4e5(c); return true;
    case 0x9bf4f0: fn_009bf4f0(c); return true;
    case 0x9bf4f5: fn_009bf4f5(c); return true;
    case 0x9bf500: fn_009bf500(c); return true;
    case 0x9bf505: fn_009bf505(c); return true;
    case 0x9bf510: fn_009bf510(c); return true;
    case 0x9bf515: fn_009bf515(c); return true;
    case 0x9bf520: fn_009bf520(c); return true;
    case 0x9bf525: fn_009bf525(c); return true;
    case 0x9bf530: fn_009bf530(c); return true;
    case 0x9bf535: fn_009bf535(c); return true;
    case 0x9bf540: fn_009bf540(c); return true;
    case 0x9bf545: fn_009bf545(c); return true;
    case 0x9bf550: fn_009bf550(c); return true;
    case 0x9bf555: fn_009bf555(c); return true;
    case 0x9bf560: fn_009bf560(c); return true;
    case 0x9bf565: fn_009bf565(c); return true;
    case 0x9bf570: fn_009bf570(c); return true;
    case 0x9bf575: fn_009bf575(c); return true;
    case 0x9bf580: fn_009bf580(c); return true;
    case 0x9bf585: fn_009bf585(c); return true;
    case 0x9bf590: fn_009bf590(c); return true;
    case 0x9bf595: fn_009bf595(c); return true;
    case 0x9bf5a0: fn_009bf5a0(c); return true;
    case 0x9bf5a5: fn_009bf5a5(c); return true;
    case 0x9bf5b0: fn_009bf5b0(c); return true;
    case 0x9bf5b5: fn_009bf5b5(c); return true;
    case 0x9bf5c0: fn_009bf5c0(c); return true;
    case 0x9bf5c5: fn_009bf5c5(c); return true;
    case 0x9bf5d0: fn_009bf5d0(c); return true;
    case 0x9bf5d5: fn_009bf5d5(c); return true;
    case 0x9bf5e0: fn_009bf5e0(c); return true;
    case 0x9bf5f0: fn_009bf5f0(c); return true;
    case 0x9bf604: fn_009bf604(c); return true;
    case 0x9bf60e: fn_009bf60e(c); return true;
    case 0x9bf610: fn_009bf610(c); return true;
    case 0x9bf621: fn_009bf621(c); return true;
    case 0x9bf62b: fn_009bf62b(c); return true;
    case 0x9bf630: fn_009bf630(c); return true;
    case 0x9bf635: fn_009bf635(c); return true;
    case 0x9bf640: fn_009bf640(c); return true;
    case 0x9bf645: fn_009bf645(c); return true;
    case 0x9bf650: fn_009bf650(c); return true;
    case 0x9bf655: fn_009bf655(c); return true;
    case 0x9bf660: fn_009bf660(c); return true;
    case 0x9bf665: fn_009bf665(c); return true;
    case 0x9bf670: fn_009bf670(c); return true;
    case 0x9bf675: fn_009bf675(c); return true;
    case 0x9bf680: fn_009bf680(c); return true;
    case 0x9bf685: fn_009bf685(c); return true;
    case 0x9bf690: fn_009bf690(c); return true;
    case 0x9bf695: fn_009bf695(c); return true;
    case 0x9bf6a0: fn_009bf6a0(c); return true;
    case 0x9bf6a5: fn_009bf6a5(c); return true;
    case 0x9bf6b0: fn_009bf6b0(c); return true;
    case 0x9bf6b5: fn_009bf6b5(c); return true;
    case 0x9bf6c0: fn_009bf6c0(c); return true;
    case 0x9bf6c5: fn_009bf6c5(c); return true;
    case 0x9bf6d0: fn_009bf6d0(c); return true;
    case 0x9bf6d5: fn_009bf6d5(c); return true;
    case 0x9bf6e0: fn_009bf6e0(c); return true;
    case 0x9bf6e5: fn_009bf6e5(c); return true;
    case 0x9bf6f0: fn_009bf6f0(c); return true;
    case 0x9bf6f5: fn_009bf6f5(c); return true;
    case 0x9bf700: fn_009bf700(c); return true;
    case 0x9bf705: fn_009bf705(c); return true;
    case 0x9bf710: fn_009bf710(c); return true;
    case 0x9bf715: fn_009bf715(c); return true;
    case 0x9bf720: fn_009bf720(c); return true;
    case 0x9bf725: fn_009bf725(c); return true;
    case 0x9bf730: fn_009bf730(c); return true;
    case 0x9bf735: fn_009bf735(c); return true;
    case 0x9bf740: fn_009bf740(c); return true;
    case 0x9bf745: fn_009bf745(c); return true;
    case 0x9bf750: fn_009bf750(c); return true;
    case 0x9bf755: fn_009bf755(c); return true;
    case 0x9bf760: fn_009bf760(c); return true;
    case 0x9bf765: fn_009bf765(c); return true;
    case 0x9bf770: fn_009bf770(c); return true;
    case 0x9bf775: fn_009bf775(c); return true;
    case 0x9bf780: fn_009bf780(c); return true;
    case 0x9bf790: fn_009bf790(c); return true;
    case 0x9bf795: fn_009bf795(c); return true;
    case 0x9bf7a0: fn_009bf7a0(c); return true;
    case 0x9bf7a5: fn_009bf7a5(c); return true;
    case 0x9bf7b0: fn_009bf7b0(c); return true;
    case 0x9bf7b5: fn_009bf7b5(c); return true;
    case 0x9bf7c0: fn_009bf7c0(c); return true;
    case 0x9bf7c5: fn_009bf7c5(c); return true;
    case 0x9bf7d0: fn_009bf7d0(c); return true;
    case 0x9bf7d5: fn_009bf7d5(c); return true;
    case 0x9bf7e0: fn_009bf7e0(c); return true;
    case 0x9bf7e5: fn_009bf7e5(c); return true;
    case 0x9bf7f0: fn_009bf7f0(c); return true;
    case 0x9bf7f5: fn_009bf7f5(c); return true;
    case 0x9bf800: fn_009bf800(c); return true;
    case 0x9bf805: fn_009bf805(c); return true;
    case 0x9bf810: fn_009bf810(c); return true;
    case 0x9bf815: fn_009bf815(c); return true;
    case 0x9bf820: fn_009bf820(c); return true;
    case 0x9bf825: fn_009bf825(c); return true;
    case 0x9bf830: fn_009bf830(c); return true;
    case 0x9bf835: fn_009bf835(c); return true;
    case 0x9bf840: fn_009bf840(c); return true;
    case 0x9bf845: fn_009bf845(c); return true;
    case 0x9bf850: fn_009bf850(c); return true;
    case 0x9bf855: fn_009bf855(c); return true;
    case 0x9bf860: fn_009bf860(c); return true;
    case 0x9bf865: fn_009bf865(c); return true;
    case 0x9bf870: fn_009bf870(c); return true;
    case 0x9bf875: fn_009bf875(c); return true;
    case 0x9bf880: fn_009bf880(c); return true;
    case 0x9bf885: fn_009bf885(c); return true;
    case 0x9bf890: fn_009bf890(c); return true;
    case 0x9bf895: fn_009bf895(c); return true;
    case 0x9bf8a0: fn_009bf8a0(c); return true;
    case 0x9bf8a5: fn_009bf8a5(c); return true;
    case 0x9bf8b0: fn_009bf8b0(c); return true;
    case 0x9bf8b5: fn_009bf8b5(c); return true;
    case 0x9bf8c0: fn_009bf8c0(c); return true;
    case 0x9bf8c5: fn_009bf8c5(c); return true;
    case 0x9bf8d0: fn_009bf8d0(c); return true;
    case 0x9bf8d5: fn_009bf8d5(c); return true;
    case 0x9bf8e0: fn_009bf8e0(c); return true;
    case 0x9bf8f0: fn_009bf8f0(c); return true;
    case 0x9bf8f5: fn_009bf8f5(c); return true;
    case 0x9bf900: fn_009bf900(c); return true;
    case 0x9bf905: fn_009bf905(c); return true;
    case 0x9bf910: fn_009bf910(c); return true;
    case 0x9bf915: fn_009bf915(c); return true;
    case 0x9bf920: fn_009bf920(c); return true;
    case 0x9bf925: fn_009bf925(c); return true;
    case 0x9bf930: fn_009bf930(c); return true;
    case 0x9bf935: fn_009bf935(c); return true;
    case 0x9bf940: fn_009bf940(c); return true;
    case 0x9bf945: fn_009bf945(c); return true;
    case 0x9bf950: fn_009bf950(c); return true;
    case 0x9bf955: fn_009bf955(c); return true;
    case 0x9bf960: fn_009bf960(c); return true;
    case 0x9bf965: fn_009bf965(c); return true;
    case 0x9bf970: fn_009bf970(c); return true;
    case 0x9bf975: fn_009bf975(c); return true;
    case 0x9bf980: fn_009bf980(c); return true;
    case 0x9bf985: fn_009bf985(c); return true;
    case 0x9bf990: fn_009bf990(c); return true;
    case 0x9bf995: fn_009bf995(c); return true;
    case 0x9bf9a0: fn_009bf9a0(c); return true;
    case 0x9bf9a5: fn_009bf9a5(c); return true;
    case 0x9bf9b0: fn_009bf9b0(c); return true;
    case 0x9bf9b5: fn_009bf9b5(c); return true;
    case 0x9bf9c0: fn_009bf9c0(c); return true;
    case 0x9bf9c5: fn_009bf9c5(c); return true;
    case 0x9bf9d0: fn_009bf9d0(c); return true;
    case 0x9bf9d5: fn_009bf9d5(c); return true;
    case 0x9bf9e0: fn_009bf9e0(c); return true;
    case 0x9bf9e5: fn_009bf9e5(c); return true;
    case 0x9bf9f0: fn_009bf9f0(c); return true;
    case 0x9bf9f5: fn_009bf9f5(c); return true;
    case 0x9bfa00: fn_009bfa00(c); return true;
    case 0x9bfa05: fn_009bfa05(c); return true;
    case 0x9bfa10: fn_009bfa10(c); return true;
    case 0x9bfa15: fn_009bfa15(c); return true;
    case 0x9bfa20: fn_009bfa20(c); return true;
    case 0x9bfa25: fn_009bfa25(c); return true;
    case 0x9bfa30: fn_009bfa30(c); return true;
    case 0x9bfa35: fn_009bfa35(c); return true;
    case 0x9bfa40: fn_009bfa40(c); return true;
    case 0x9bfa50: fn_009bfa50(c); return true;
    case 0x9bfa55: fn_009bfa55(c); return true;
    case 0x9bfa60: fn_009bfa60(c); return true;
    case 0x9bfa65: fn_009bfa65(c); return true;
    case 0x9bfa70: fn_009bfa70(c); return true;
    case 0x9bfa75: fn_009bfa75(c); return true;
    case 0x9bfa80: fn_009bfa80(c); return true;
    case 0x9bfa85: fn_009bfa85(c); return true;
    case 0x9bfa90: fn_009bfa90(c); return true;
    case 0x9bfa95: fn_009bfa95(c); return true;
    case 0x9bfaa0: fn_009bfaa0(c); return true;
    case 0x9bfaa5: fn_009bfaa5(c); return true;
    case 0x9bfab0: fn_009bfab0(c); return true;
    case 0x9bfab5: fn_009bfab5(c); return true;
    case 0x9bfac0: fn_009bfac0(c); return true;
    case 0x9bfac5: fn_009bfac5(c); return true;
    case 0x9bfad0: fn_009bfad0(c); return true;
    case 0x9bfad5: fn_009bfad5(c); return true;
    case 0x9bfae0: fn_009bfae0(c); return true;
    case 0x9bfae5: fn_009bfae5(c); return true;
    case 0x9bfaf0: fn_009bfaf0(c); return true;
    case 0x9bfaf5: fn_009bfaf5(c); return true;
    case 0x9bfb00: fn_009bfb00(c); return true;
    case 0x9bfb05: fn_009bfb05(c); return true;
    case 0x9bfb10: fn_009bfb10(c); return true;
    case 0x9bfb15: fn_009bfb15(c); return true;
    case 0x9bfb20: fn_009bfb20(c); return true;
    case 0x9bfb25: fn_009bfb25(c); return true;
    case 0x9bfb30: fn_009bfb30(c); return true;
    case 0x9bfb35: fn_009bfb35(c); return true;
    case 0x9bfb40: fn_009bfb40(c); return true;
    case 0x9bfb45: fn_009bfb45(c); return true;
    case 0x9bfb50: fn_009bfb50(c); return true;
    case 0x9bfb55: fn_009bfb55(c); return true;
    case 0x9bfb60: fn_009bfb60(c); return true;
    case 0x9bfb65: fn_009bfb65(c); return true;
    case 0x9bfb70: fn_009bfb70(c); return true;
    case 0x9bfb75: fn_009bfb75(c); return true;
    case 0x9bfb80: fn_009bfb80(c); return true;
    case 0x9bfb85: fn_009bfb85(c); return true;
    case 0x9bfb90: fn_009bfb90(c); return true;
    case 0x9bfb95: fn_009bfb95(c); return true;
    case 0x9bfba0: fn_009bfba0(c); return true;
    case 0x9bfbb0: fn_009bfbb0(c); return true;
    case 0x9bfbba: fn_009bfbba(c); return true;
    case 0x9bfbc4: fn_009bfbc4(c); return true;
    case 0x9bfbd0: fn_009bfbd0(c); return true;
    case 0x9bfbe4: fn_009bfbe4(c); return true;
    case 0x9bfbf0: fn_009bfbf0(c); return true;
    case 0x9bfbf5: fn_009bfbf5(c); return true;
    case 0x9bfc00: fn_009bfc00(c); return true;
    case 0x9bfc05: fn_009bfc05(c); return true;
    case 0x9bfc10: fn_009bfc10(c); return true;
    case 0x9bfc15: fn_009bfc15(c); return true;
    case 0x9bfc20: fn_009bfc20(c); return true;
    case 0x9bfc25: fn_009bfc25(c); return true;
    case 0x9bfc30: fn_009bfc30(c); return true;
    case 0x9bfc35: fn_009bfc35(c); return true;
    case 0x9bfc40: fn_009bfc40(c); return true;
    case 0x9bfc45: fn_009bfc45(c); return true;
    case 0x9bfc50: fn_009bfc50(c); return true;
    case 0x9bfc55: fn_009bfc55(c); return true;
    case 0x9bfc60: fn_009bfc60(c); return true;
    case 0x9bfc65: fn_009bfc65(c); return true;
    case 0x9bfc70: fn_009bfc70(c); return true;
    case 0x9bfc75: fn_009bfc75(c); return true;
    case 0x9bfc80: fn_009bfc80(c); return true;
    case 0x9bfc85: fn_009bfc85(c); return true;
    case 0x9bfc90: fn_009bfc90(c); return true;
    case 0x9bfc95: fn_009bfc95(c); return true;
    case 0x9bfca0: fn_009bfca0(c); return true;
    case 0x9bfca5: fn_009bfca5(c); return true;
    case 0x9bfcb0: fn_009bfcb0(c); return true;
    case 0x9bfcb5: fn_009bfcb5(c); return true;
    case 0x9bfcc0: fn_009bfcc0(c); return true;
    case 0x9bfcc5: fn_009bfcc5(c); return true;
    case 0x9bfcd0: fn_009bfcd0(c); return true;
    case 0x9bfcd5: fn_009bfcd5(c); return true;
    case 0x9bfce0: fn_009bfce0(c); return true;
    case 0x9bfce5: fn_009bfce5(c); return true;
    case 0x9bfcf0: fn_009bfcf0(c); return true;
    case 0x9bfcf5: fn_009bfcf5(c); return true;
    case 0x9bfd00: fn_009bfd00(c); return true;
    case 0x9bfd05: fn_009bfd05(c); return true;
    case 0x9bfd10: fn_009bfd10(c); return true;
    case 0x9bfd15: fn_009bfd15(c); return true;
    case 0x9bfd20: fn_009bfd20(c); return true;
    case 0x9bfd25: fn_009bfd25(c); return true;
    case 0x9bfd30: fn_009bfd30(c); return true;
    case 0x9bfd35: fn_009bfd35(c); return true;
    case 0x9bfd40: fn_009bfd40(c); return true;
    case 0x9bfd50: fn_009bfd50(c); return true;
    case 0x9bfd64: fn_009bfd64(c); return true;
    case 0x9bfd70: fn_009bfd70(c); return true;
    case 0x9bfd75: fn_009bfd75(c); return true;
    case 0x9bfd80: fn_009bfd80(c); return true;
    case 0x9bfd85: fn_009bfd85(c); return true;
    case 0x9bfd90: fn_009bfd90(c); return true;
    case 0x9bfd95: fn_009bfd95(c); return true;
    case 0x9bfda0: fn_009bfda0(c); return true;
    case 0x9bfda5: fn_009bfda5(c); return true;
    case 0x9bfdb0: fn_009bfdb0(c); return true;
    case 0x9bfdb5: fn_009bfdb5(c); return true;
    case 0x9bfdc0: fn_009bfdc0(c); return true;
    case 0x9bfdc5: fn_009bfdc5(c); return true;
    case 0x9bfdd0: fn_009bfdd0(c); return true;
    case 0x9bfdd5: fn_009bfdd5(c); return true;
    case 0x9bfde0: fn_009bfde0(c); return true;
    case 0x9bfde5: fn_009bfde5(c); return true;
    case 0x9bfdf0: fn_009bfdf0(c); return true;
    case 0x9bfdf5: fn_009bfdf5(c); return true;
    case 0x9bfe00: fn_009bfe00(c); return true;
    case 0x9bfe05: fn_009bfe05(c); return true;
    case 0x9bfe10: fn_009bfe10(c); return true;
    case 0x9bfe15: fn_009bfe15(c); return true;
    case 0x9bfe20: fn_009bfe20(c); return true;
    case 0x9bfe25: fn_009bfe25(c); return true;
    case 0x9bfe30: fn_009bfe30(c); return true;
    case 0x9bfe35: fn_009bfe35(c); return true;
    case 0x9bfe40: fn_009bfe40(c); return true;
    case 0x9bfe45: fn_009bfe45(c); return true;
    case 0x9bfe50: fn_009bfe50(c); return true;
    case 0x9bfe55: fn_009bfe55(c); return true;
    case 0x9bfe60: fn_009bfe60(c); return true;
    case 0x9bfe65: fn_009bfe65(c); return true;
    case 0x9bfe70: fn_009bfe70(c); return true;
    case 0x9bfe75: fn_009bfe75(c); return true;
    case 0x9bfe80: fn_009bfe80(c); return true;
    case 0x9bfe85: fn_009bfe85(c); return true;
    case 0x9bfe90: fn_009bfe90(c); return true;
    case 0x9bfe95: fn_009bfe95(c); return true;
    case 0x9bfea0: fn_009bfea0(c); return true;
    case 0x9bfea5: fn_009bfea5(c); return true;
    case 0x9bfeb0: fn_009bfeb0(c); return true;
    case 0x9bfeb5: fn_009bfeb5(c); return true;
    case 0x9bfec0: fn_009bfec0(c); return true;
    case 0x9bfed0: fn_009bfed0(c); return true;
    case 0x9bfed5: fn_009bfed5(c); return true;
    case 0x9bfee0: fn_009bfee0(c); return true;
    case 0x9bfee5: fn_009bfee5(c); return true;
    case 0x9bfef0: fn_009bfef0(c); return true;
    case 0x9bfef5: fn_009bfef5(c); return true;
    case 0x9bff00: fn_009bff00(c); return true;
    case 0x9bff05: fn_009bff05(c); return true;
    case 0x9bff10: fn_009bff10(c); return true;
    case 0x9bff15: fn_009bff15(c); return true;
    case 0x9bff20: fn_009bff20(c); return true;
    case 0x9bff25: fn_009bff25(c); return true;
    case 0x9bff30: fn_009bff30(c); return true;
    case 0x9bff35: fn_009bff35(c); return true;
    case 0x9bff40: fn_009bff40(c); return true;
    case 0x9bff45: fn_009bff45(c); return true;
    case 0x9bff50: fn_009bff50(c); return true;
    case 0x9bff55: fn_009bff55(c); return true;
    case 0x9bff60: fn_009bff60(c); return true;
    case 0x9bff65: fn_009bff65(c); return true;
    case 0x9bff70: fn_009bff70(c); return true;
    case 0x9bff75: fn_009bff75(c); return true;
    case 0x9bff80: fn_009bff80(c); return true;
    case 0x9bff85: fn_009bff85(c); return true;
    case 0x9bff90: fn_009bff90(c); return true;
    case 0x9bff95: fn_009bff95(c); return true;
    case 0x9bffa0: fn_009bffa0(c); return true;
    case 0x9bffa5: fn_009bffa5(c); return true;
    case 0x9bffb0: fn_009bffb0(c); return true;
    case 0x9bffb5: fn_009bffb5(c); return true;
    case 0x9bffc0: fn_009bffc0(c); return true;
    case 0x9bffc5: fn_009bffc5(c); return true;
    case 0x9bffd0: fn_009bffd0(c); return true;
    case 0x9bffd5: fn_009bffd5(c); return true;
    case 0x9bffe0: fn_009bffe0(c); return true;
    case 0x9bffe5: fn_009bffe5(c); return true;
    case 0x9bfff0: fn_009bfff0(c); return true;
    case 0x9bfff5: fn_009bfff5(c); return true;
    default: return false;
    }
}
