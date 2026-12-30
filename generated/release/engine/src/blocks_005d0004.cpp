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
__attribute__((noinline)) void fn_009d0004(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d0004 RET */
}
__attribute__((noinline)) void fn_009d0010(X86 *RECOMP_CTX c) {
    {   /* 009d0010 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0015u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9d0010u; recomp_jump(c, 0x9d0015u); return;
}
__attribute__((noinline)) void fn_009d0015(X86 *RECOMP_CTX c) {
    wr32(0xb4aeb0u, (uint32_t)(c->r[0]));  /* 009d0015 MOV dword ptr [0xb4aeb0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d001a RET */
}
__attribute__((noinline)) void fn_009d0020(X86 *RECOMP_CTX c) {
    {   /* 009d0020 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0025u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9d0020u; recomp_jump(c, 0x9d0025u); return;
}
__attribute__((noinline)) void fn_009d0025(X86 *RECOMP_CTX c) {
    wr32(0xb4ae94u, (uint32_t)(c->r[0]));  /* 009d0025 MOV dword ptr [0xb4ae94],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d002a RET */
}
__attribute__((noinline)) void fn_009d0030(X86 *RECOMP_CTX c) {
    {   /* 009d0030 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0035u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9d0030u; recomp_jump(c, 0x9d0035u); return;
}
__attribute__((noinline)) void fn_009d0035(X86 *RECOMP_CTX c) {
    wr32(0xb4aeacu, (uint32_t)(c->r[0]));  /* 009d0035 MOV dword ptr [0xb4aeac],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d003a RET */
}
__attribute__((noinline)) void fn_009d0040(X86 *RECOMP_CTX c) {
    {   /* 009d0040 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0045u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9d0040u; recomp_jump(c, 0x9d0045u); return;
}
__attribute__((noinline)) void fn_009d0045(X86 *RECOMP_CTX c) {
    wr32(0xb4aedcu, (uint32_t)(c->r[0]));  /* 009d0045 MOV dword ptr [0xb4aedc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d004a RET */
}
__attribute__((noinline)) void fn_009d0050(X86 *RECOMP_CTX c) {
    {   /* 009d0050 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0055u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9d0050u; recomp_jump(c, 0x9d0055u); return;
}
__attribute__((noinline)) void fn_009d0055(X86 *RECOMP_CTX c) {
    wr32(0xb4aeb8u, (uint32_t)(c->r[0]));  /* 009d0055 MOV dword ptr [0xb4aeb8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d005a RET */
}
__attribute__((noinline)) void fn_009d0060(X86 *RECOMP_CTX c) {
    {   /* 009d0060 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0065u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9d0060u; recomp_jump(c, 0x9d0065u); return;
}
__attribute__((noinline)) void fn_009d0065(X86 *RECOMP_CTX c) {
    wr32(0xb4ae90u, (uint32_t)(c->r[0]));  /* 009d0065 MOV dword ptr [0xb4ae90],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d006a RET */
}
__attribute__((noinline)) void fn_009d0070(X86 *RECOMP_CTX c) {
    {   /* 009d0070 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0075u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9d0070u; recomp_jump(c, 0x9d0075u); return;
}
__attribute__((noinline)) void fn_009d0075(X86 *RECOMP_CTX c) {
    wr32(0xb4aee8u, (uint32_t)(c->r[0]));  /* 009d0075 MOV dword ptr [0xb4aee8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d007a RET */
}
__attribute__((noinline)) void fn_009d0080(X86 *RECOMP_CTX c) {
    {   /* 009d0080 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0085u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9d0080u; recomp_jump(c, 0x9d0085u); return;
}
__attribute__((noinline)) void fn_009d0085(X86 *RECOMP_CTX c) {
    wr32(0xb4ae9cu, (uint32_t)(c->r[0]));  /* 009d0085 MOV dword ptr [0xb4ae9c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d008a RET */
}
__attribute__((noinline)) void fn_009d0090(X86 *RECOMP_CTX c) {
    {   /* 009d0090 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0095u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9d0090u; recomp_jump(c, 0x9d0095u); return;
}
__attribute__((noinline)) void fn_009d0095(X86 *RECOMP_CTX c) {
    wr32(0xb4aea4u, (uint32_t)(c->r[0]));  /* 009d0095 MOV dword ptr [0xb4aea4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d009a RET */
}
__attribute__((noinline)) void fn_009d00a0(X86 *RECOMP_CTX c) {
    {   /* 009d00a0 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d00a5u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9d00a0u; recomp_jump(c, 0x9d00a5u); return;
}
__attribute__((noinline)) void fn_009d00a5(X86 *RECOMP_CTX c) {
    wr32(0xb4aeecu, (uint32_t)(c->r[0]));  /* 009d00a5 MOV dword ptr [0xb4aeec],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d00aa RET */
}
__attribute__((noinline)) void fn_009d00b0(X86 *RECOMP_CTX c) {
    {   /* 009d00b0 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d00b5u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9d00b0u; recomp_jump(c, 0x9d00b5u); return;
}
__attribute__((noinline)) void fn_009d00b5(X86 *RECOMP_CTX c) {
    wr32(0xb4aed4u, (uint32_t)(c->r[0]));  /* 009d00b5 MOV dword ptr [0xb4aed4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d00ba RET */
}
__attribute__((noinline)) void fn_009d00c0(X86 *RECOMP_CTX c) {
    {   /* 009d00c0 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d00c5u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9d00c0u; recomp_jump(c, 0x9d00c5u); return;
}
__attribute__((noinline)) void fn_009d00c5(X86 *RECOMP_CTX c) {
    wr32(0xb4aea0u, (uint32_t)(c->r[0]));  /* 009d00c5 MOV dword ptr [0xb4aea0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d00ca RET */
}
__attribute__((noinline)) void fn_009d00d0(X86 *RECOMP_CTX c) {
    {   /* 009d00d0 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d00d5u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9d00d0u; recomp_jump(c, 0x9d00d5u); return;
}
__attribute__((noinline)) void fn_009d00d5(X86 *RECOMP_CTX c) {
    wr32(0xb4aee4u, (uint32_t)(c->r[0]));  /* 009d00d5 MOV dword ptr [0xb4aee4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d00da RET */
}
__attribute__((noinline)) void fn_009d00e0(X86 *RECOMP_CTX c) {
    {   /* 009d00e0 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d00e5u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9d00e0u; recomp_jump(c, 0x9d00e5u); return;
}
__attribute__((noinline)) void fn_009d00e5(X86 *RECOMP_CTX c) {
    wr32(0xb4ae98u, (uint32_t)(c->r[0]));  /* 009d00e5 MOV dword ptr [0xb4ae98],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d00ea RET */
}
__attribute__((noinline)) void fn_009d00f0(X86 *RECOMP_CTX c) {
    {   /* 009d00f0 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d00f5u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9d00f0u; recomp_jump(c, 0x9d00f5u); return;
}
__attribute__((noinline)) void fn_009d00f5(X86 *RECOMP_CTX c) {
    wr32(0xb4aeb4u, (uint32_t)(c->r[0]));  /* 009d00f5 MOV dword ptr [0xb4aeb4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d00fa RET */
}
__attribute__((noinline)) void fn_009d0100(X86 *RECOMP_CTX c) {
    {   /* 009d0100 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0105u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9d0100u; recomp_jump(c, 0x9d0105u); return;
}
__attribute__((noinline)) void fn_009d0105(X86 *RECOMP_CTX c) {
    wr32(0xb4aec4u, (uint32_t)(c->r[0]));  /* 009d0105 MOV dword ptr [0xb4aec4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d010a RET */
}
__attribute__((noinline)) void fn_009d0110(X86 *RECOMP_CTX c) {
    {   /* 009d0110 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0115u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9d0110u; recomp_jump(c, 0x9d0115u); return;
}
__attribute__((noinline)) void fn_009d0115(X86 *RECOMP_CTX c) {
    wr32(0xb4aec0u, (uint32_t)(c->r[0]));  /* 009d0115 MOV dword ptr [0xb4aec0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d011a RET */
}
__attribute__((noinline)) void fn_009d0120(X86 *RECOMP_CTX c) {
    {   /* 009d0120 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0125u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9d0120u; recomp_jump(c, 0x9d0125u); return;
}
__attribute__((noinline)) void fn_009d0125(X86 *RECOMP_CTX c) {
    wr32(0xb4aed0u, (uint32_t)(c->r[0]));  /* 009d0125 MOV dword ptr [0xb4aed0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d012a RET */
}
__attribute__((noinline)) void fn_009d0130(X86 *RECOMP_CTX c) {
    {   /* 009d0130 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0135u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9d0130u; recomp_jump(c, 0x9d0135u); return;
}
__attribute__((noinline)) void fn_009d0135(X86 *RECOMP_CTX c) {
    wr32(0xb4aebcu, (uint32_t)(c->r[0]));  /* 009d0135 MOV dword ptr [0xb4aebc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d013a RET */
}
__attribute__((noinline)) void fn_009d0140(X86 *RECOMP_CTX c) {
    {   /* 009d0140 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0145u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9d0140u; recomp_jump(c, 0x9d0145u); return;
}
__attribute__((noinline)) void fn_009d0145(X86 *RECOMP_CTX c) {
    wr32(0xb4aea8u, (uint32_t)(c->r[0]));  /* 009d0145 MOV dword ptr [0xb4aea8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d014a RET */
}
__attribute__((noinline)) void fn_009d0150(X86 *RECOMP_CTX c) {
    {   /* 009d0150 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0155u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9d0150u; recomp_jump(c, 0x9d0155u); return;
}
__attribute__((noinline)) void fn_009d0155(X86 *RECOMP_CTX c) {
    wr32(0xb4aed8u, (uint32_t)(c->r[0]));  /* 009d0155 MOV dword ptr [0xb4aed8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d015a RET */
}
__attribute__((noinline)) void fn_009d0160(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb4aee0u;  /* 009d0160 MOV ECX,0xb4aee0 */
    c->eip = 0x9d0165u; recomp_jump(c, 0x6f0c20u); return;  /* 009d0165 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009d0170(X86 *RECOMP_CTX c) {
    {   /* 009d0170 PUSH 0xb4d0bc */
        uint32_t v_ = 0xb4d0bcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d0175 PUSH 0xa39710 */
        uint32_t v_ = 0xa39710u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4aec8u;  /* 009d017a MOV ECX,0xb4aec8 */
    {   /* 009d017f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0184u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9d017fu; recomp_jump(c, 0x9d0184u); return;
}
__attribute__((noinline)) void fn_009d0184(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d0184 RET */
}
__attribute__((noinline)) void fn_009d0190(X86 *RECOMP_CTX c) {
    {   /* 009d0190 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0195u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9d0190u; recomp_jump(c, 0x9d0195u); return;
}
__attribute__((noinline)) void fn_009d0195(X86 *RECOMP_CTX c) {
    wr32(0xb4af10u, (uint32_t)(c->r[0]));  /* 009d0195 MOV dword ptr [0xb4af10],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d019a RET */
}
__attribute__((noinline)) void fn_009d01a0(X86 *RECOMP_CTX c) {
    {   /* 009d01a0 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d01a5u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9d01a0u; recomp_jump(c, 0x9d01a5u); return;
}
__attribute__((noinline)) void fn_009d01a5(X86 *RECOMP_CTX c) {
    wr32(0xb4aef4u, (uint32_t)(c->r[0]));  /* 009d01a5 MOV dword ptr [0xb4aef4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d01aa RET */
}
__attribute__((noinline)) void fn_009d01b0(X86 *RECOMP_CTX c) {
    {   /* 009d01b0 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d01b5u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9d01b0u; recomp_jump(c, 0x9d01b5u); return;
}
__attribute__((noinline)) void fn_009d01b5(X86 *RECOMP_CTX c) {
    wr32(0xb4af0cu, (uint32_t)(c->r[0]));  /* 009d01b5 MOV dword ptr [0xb4af0c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d01ba RET */
}
__attribute__((noinline)) void fn_009d01c0(X86 *RECOMP_CTX c) {
    {   /* 009d01c0 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d01c5u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9d01c0u; recomp_jump(c, 0x9d01c5u); return;
}
__attribute__((noinline)) void fn_009d01c5(X86 *RECOMP_CTX c) {
    wr32(0xb4af3cu, (uint32_t)(c->r[0]));  /* 009d01c5 MOV dword ptr [0xb4af3c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d01ca RET */
}
__attribute__((noinline)) void fn_009d01d0(X86 *RECOMP_CTX c) {
    {   /* 009d01d0 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d01d5u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9d01d0u; recomp_jump(c, 0x9d01d5u); return;
}
__attribute__((noinline)) void fn_009d01d5(X86 *RECOMP_CTX c) {
    wr32(0xb4af18u, (uint32_t)(c->r[0]));  /* 009d01d5 MOV dword ptr [0xb4af18],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d01da RET */
}
__attribute__((noinline)) void fn_009d01e0(X86 *RECOMP_CTX c) {
    {   /* 009d01e0 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d01e5u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9d01e0u; recomp_jump(c, 0x9d01e5u); return;
}
__attribute__((noinline)) void fn_009d01e5(X86 *RECOMP_CTX c) {
    wr32(0xb4aef0u, (uint32_t)(c->r[0]));  /* 009d01e5 MOV dword ptr [0xb4aef0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d01ea RET */
}
__attribute__((noinline)) void fn_009d01f0(X86 *RECOMP_CTX c) {
    {   /* 009d01f0 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d01f5u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9d01f0u; recomp_jump(c, 0x9d01f5u); return;
}
__attribute__((noinline)) void fn_009d01f5(X86 *RECOMP_CTX c) {
    wr32(0xb4af48u, (uint32_t)(c->r[0]));  /* 009d01f5 MOV dword ptr [0xb4af48],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d01fa RET */
}
__attribute__((noinline)) void fn_009d0200(X86 *RECOMP_CTX c) {
    {   /* 009d0200 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0205u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9d0200u; recomp_jump(c, 0x9d0205u); return;
}
__attribute__((noinline)) void fn_009d0205(X86 *RECOMP_CTX c) {
    wr32(0xb4aefcu, (uint32_t)(c->r[0]));  /* 009d0205 MOV dword ptr [0xb4aefc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d020a RET */
}
__attribute__((noinline)) void fn_009d0210(X86 *RECOMP_CTX c) {
    {   /* 009d0210 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0215u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9d0210u; recomp_jump(c, 0x9d0215u); return;
}
__attribute__((noinline)) void fn_009d0215(X86 *RECOMP_CTX c) {
    wr32(0xb4af04u, (uint32_t)(c->r[0]));  /* 009d0215 MOV dword ptr [0xb4af04],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d021a RET */
}
__attribute__((noinline)) void fn_009d0220(X86 *RECOMP_CTX c) {
    {   /* 009d0220 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0225u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9d0220u; recomp_jump(c, 0x9d0225u); return;
}
__attribute__((noinline)) void fn_009d0225(X86 *RECOMP_CTX c) {
    wr32(0xb4af4cu, (uint32_t)(c->r[0]));  /* 009d0225 MOV dword ptr [0xb4af4c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d022a RET */
}
__attribute__((noinline)) void fn_009d0230(X86 *RECOMP_CTX c) {
    {   /* 009d0230 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0235u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9d0230u; recomp_jump(c, 0x9d0235u); return;
}
__attribute__((noinline)) void fn_009d0235(X86 *RECOMP_CTX c) {
    wr32(0xb4af34u, (uint32_t)(c->r[0]));  /* 009d0235 MOV dword ptr [0xb4af34],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d023a RET */
}
__attribute__((noinline)) void fn_009d0240(X86 *RECOMP_CTX c) {
    {   /* 009d0240 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0245u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9d0240u; recomp_jump(c, 0x9d0245u); return;
}
__attribute__((noinline)) void fn_009d0245(X86 *RECOMP_CTX c) {
    wr32(0xb4af00u, (uint32_t)(c->r[0]));  /* 009d0245 MOV dword ptr [0xb4af00],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d024a RET */
}
__attribute__((noinline)) void fn_009d0250(X86 *RECOMP_CTX c) {
    {   /* 009d0250 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0255u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9d0250u; recomp_jump(c, 0x9d0255u); return;
}
__attribute__((noinline)) void fn_009d0255(X86 *RECOMP_CTX c) {
    wr32(0xb4af44u, (uint32_t)(c->r[0]));  /* 009d0255 MOV dword ptr [0xb4af44],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d025a RET */
}
__attribute__((noinline)) void fn_009d0260(X86 *RECOMP_CTX c) {
    {   /* 009d0260 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0265u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9d0260u; recomp_jump(c, 0x9d0265u); return;
}
__attribute__((noinline)) void fn_009d0265(X86 *RECOMP_CTX c) {
    wr32(0xb4aef8u, (uint32_t)(c->r[0]));  /* 009d0265 MOV dword ptr [0xb4aef8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d026a RET */
}
__attribute__((noinline)) void fn_009d0270(X86 *RECOMP_CTX c) {
    {   /* 009d0270 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0275u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9d0270u; recomp_jump(c, 0x9d0275u); return;
}
__attribute__((noinline)) void fn_009d0275(X86 *RECOMP_CTX c) {
    wr32(0xb4af14u, (uint32_t)(c->r[0]));  /* 009d0275 MOV dword ptr [0xb4af14],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d027a RET */
}
__attribute__((noinline)) void fn_009d0280(X86 *RECOMP_CTX c) {
    {   /* 009d0280 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0285u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9d0280u; recomp_jump(c, 0x9d0285u); return;
}
__attribute__((noinline)) void fn_009d0285(X86 *RECOMP_CTX c) {
    wr32(0xb4af24u, (uint32_t)(c->r[0]));  /* 009d0285 MOV dword ptr [0xb4af24],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d028a RET */
}
__attribute__((noinline)) void fn_009d0290(X86 *RECOMP_CTX c) {
    {   /* 009d0290 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0295u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9d0290u; recomp_jump(c, 0x9d0295u); return;
}
__attribute__((noinline)) void fn_009d0295(X86 *RECOMP_CTX c) {
    wr32(0xb4af20u, (uint32_t)(c->r[0]));  /* 009d0295 MOV dword ptr [0xb4af20],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d029a RET */
}
__attribute__((noinline)) void fn_009d02a0(X86 *RECOMP_CTX c) {
    {   /* 009d02a0 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d02a5u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9d02a0u; recomp_jump(c, 0x9d02a5u); return;
}
__attribute__((noinline)) void fn_009d02a5(X86 *RECOMP_CTX c) {
    wr32(0xb4af30u, (uint32_t)(c->r[0]));  /* 009d02a5 MOV dword ptr [0xb4af30],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d02aa RET */
}
__attribute__((noinline)) void fn_009d02b0(X86 *RECOMP_CTX c) {
    {   /* 009d02b0 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d02b5u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9d02b0u; recomp_jump(c, 0x9d02b5u); return;
}
__attribute__((noinline)) void fn_009d02b5(X86 *RECOMP_CTX c) {
    wr32(0xb4af1cu, (uint32_t)(c->r[0]));  /* 009d02b5 MOV dword ptr [0xb4af1c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d02ba RET */
}
__attribute__((noinline)) void fn_009d02c0(X86 *RECOMP_CTX c) {
    {   /* 009d02c0 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d02c5u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9d02c0u; recomp_jump(c, 0x9d02c5u); return;
}
__attribute__((noinline)) void fn_009d02c5(X86 *RECOMP_CTX c) {
    wr32(0xb4af08u, (uint32_t)(c->r[0]));  /* 009d02c5 MOV dword ptr [0xb4af08],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d02ca RET */
}
__attribute__((noinline)) void fn_009d02d0(X86 *RECOMP_CTX c) {
    {   /* 009d02d0 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d02d5u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9d02d0u; recomp_jump(c, 0x9d02d5u); return;
}
__attribute__((noinline)) void fn_009d02d5(X86 *RECOMP_CTX c) {
    wr32(0xb4af38u, (uint32_t)(c->r[0]));  /* 009d02d5 MOV dword ptr [0xb4af38],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d02da RET */
}
__attribute__((noinline)) void fn_009d02e0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb4af40u;  /* 009d02e0 MOV ECX,0xb4af40 */
    c->eip = 0x9d02e5u; recomp_jump(c, 0x6f0c20u); return;  /* 009d02e5 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009d02f0(X86 *RECOMP_CTX c) {
    {   /* 009d02f0 PUSH 0xb4d31c */
        uint32_t v_ = 0xb4d31cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d02f5 PUSH 0xa39728 */
        uint32_t v_ = 0xa39728u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4af28u;  /* 009d02fa MOV ECX,0xb4af28 */
    {   /* 009d02ff CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0304u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9d02ffu; recomp_jump(c, 0x9d0304u); return;
}
__attribute__((noinline)) void fn_009d0304(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d0304 RET */
}
__attribute__((noinline)) void fn_009d0310(X86 *RECOMP_CTX c) {
    {   /* 009d0310 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0315u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9d0310u; recomp_jump(c, 0x9d0315u); return;
}
__attribute__((noinline)) void fn_009d0315(X86 *RECOMP_CTX c) {
    wr32(0xb4af74u, (uint32_t)(c->r[0]));  /* 009d0315 MOV dword ptr [0xb4af74],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d031a RET */
}
__attribute__((noinline)) void fn_009d0320(X86 *RECOMP_CTX c) {
    {   /* 009d0320 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0325u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9d0320u; recomp_jump(c, 0x9d0325u); return;
}
__attribute__((noinline)) void fn_009d0325(X86 *RECOMP_CTX c) {
    wr32(0xb4af58u, (uint32_t)(c->r[0]));  /* 009d0325 MOV dword ptr [0xb4af58],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d032a RET */
}
__attribute__((noinline)) void fn_009d0330(X86 *RECOMP_CTX c) {
    {   /* 009d0330 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0335u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9d0330u; recomp_jump(c, 0x9d0335u); return;
}
__attribute__((noinline)) void fn_009d0335(X86 *RECOMP_CTX c) {
    wr32(0xb4af70u, (uint32_t)(c->r[0]));  /* 009d0335 MOV dword ptr [0xb4af70],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d033a RET */
}
__attribute__((noinline)) void fn_009d0340(X86 *RECOMP_CTX c) {
    {   /* 009d0340 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0345u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9d0340u; recomp_jump(c, 0x9d0345u); return;
}
__attribute__((noinline)) void fn_009d0345(X86 *RECOMP_CTX c) {
    wr32(0xb4afa0u, (uint32_t)(c->r[0]));  /* 009d0345 MOV dword ptr [0xb4afa0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d034a RET */
}
__attribute__((noinline)) void fn_009d0350(X86 *RECOMP_CTX c) {
    {   /* 009d0350 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0355u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9d0350u; recomp_jump(c, 0x9d0355u); return;
}
__attribute__((noinline)) void fn_009d0355(X86 *RECOMP_CTX c) {
    wr32(0xb4af7cu, (uint32_t)(c->r[0]));  /* 009d0355 MOV dword ptr [0xb4af7c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d035a RET */
}
__attribute__((noinline)) void fn_009d0360(X86 *RECOMP_CTX c) {
    {   /* 009d0360 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0365u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9d0360u; recomp_jump(c, 0x9d0365u); return;
}
__attribute__((noinline)) void fn_009d0365(X86 *RECOMP_CTX c) {
    wr32(0xb4af54u, (uint32_t)(c->r[0]));  /* 009d0365 MOV dword ptr [0xb4af54],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d036a RET */
}
__attribute__((noinline)) void fn_009d0370(X86 *RECOMP_CTX c) {
    {   /* 009d0370 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0375u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9d0370u; recomp_jump(c, 0x9d0375u); return;
}
__attribute__((noinline)) void fn_009d0375(X86 *RECOMP_CTX c) {
    wr32(0xb4afacu, (uint32_t)(c->r[0]));  /* 009d0375 MOV dword ptr [0xb4afac],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d037a RET */
}
__attribute__((noinline)) void fn_009d0380(X86 *RECOMP_CTX c) {
    {   /* 009d0380 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0385u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9d0380u; recomp_jump(c, 0x9d0385u); return;
}
__attribute__((noinline)) void fn_009d0385(X86 *RECOMP_CTX c) {
    wr32(0xb4af60u, (uint32_t)(c->r[0]));  /* 009d0385 MOV dword ptr [0xb4af60],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d038a RET */
}
__attribute__((noinline)) void fn_009d0390(X86 *RECOMP_CTX c) {
    {   /* 009d0390 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0395u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9d0390u; recomp_jump(c, 0x9d0395u); return;
}
__attribute__((noinline)) void fn_009d0395(X86 *RECOMP_CTX c) {
    wr32(0xb4af68u, (uint32_t)(c->r[0]));  /* 009d0395 MOV dword ptr [0xb4af68],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d039a RET */
}
__attribute__((noinline)) void fn_009d03a0(X86 *RECOMP_CTX c) {
    {   /* 009d03a0 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d03a5u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9d03a0u; recomp_jump(c, 0x9d03a5u); return;
}
__attribute__((noinline)) void fn_009d03a5(X86 *RECOMP_CTX c) {
    wr32(0xb4afb0u, (uint32_t)(c->r[0]));  /* 009d03a5 MOV dword ptr [0xb4afb0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d03aa RET */
}
__attribute__((noinline)) void fn_009d03b0(X86 *RECOMP_CTX c) {
    {   /* 009d03b0 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d03b5u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9d03b0u; recomp_jump(c, 0x9d03b5u); return;
}
__attribute__((noinline)) void fn_009d03b5(X86 *RECOMP_CTX c) {
    wr32(0xb4af98u, (uint32_t)(c->r[0]));  /* 009d03b5 MOV dword ptr [0xb4af98],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d03ba RET */
}
__attribute__((noinline)) void fn_009d03c0(X86 *RECOMP_CTX c) {
    {   /* 009d03c0 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d03c5u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9d03c0u; recomp_jump(c, 0x9d03c5u); return;
}
__attribute__((noinline)) void fn_009d03c5(X86 *RECOMP_CTX c) {
    wr32(0xb4af64u, (uint32_t)(c->r[0]));  /* 009d03c5 MOV dword ptr [0xb4af64],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d03ca RET */
}
__attribute__((noinline)) void fn_009d03d0(X86 *RECOMP_CTX c) {
    {   /* 009d03d0 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d03d5u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9d03d0u; recomp_jump(c, 0x9d03d5u); return;
}
__attribute__((noinline)) void fn_009d03d5(X86 *RECOMP_CTX c) {
    wr32(0xb4afa8u, (uint32_t)(c->r[0]));  /* 009d03d5 MOV dword ptr [0xb4afa8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d03da RET */
}
__attribute__((noinline)) void fn_009d03e0(X86 *RECOMP_CTX c) {
    {   /* 009d03e0 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d03e5u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9d03e0u; recomp_jump(c, 0x9d03e5u); return;
}
__attribute__((noinline)) void fn_009d03e5(X86 *RECOMP_CTX c) {
    wr32(0xb4af5cu, (uint32_t)(c->r[0]));  /* 009d03e5 MOV dword ptr [0xb4af5c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d03ea RET */
}
__attribute__((noinline)) void fn_009d03f0(X86 *RECOMP_CTX c) {
    {   /* 009d03f0 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d03f5u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9d03f0u; recomp_jump(c, 0x9d03f5u); return;
}
__attribute__((noinline)) void fn_009d03f5(X86 *RECOMP_CTX c) {
    wr32(0xb4af78u, (uint32_t)(c->r[0]));  /* 009d03f5 MOV dword ptr [0xb4af78],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d03fa RET */
}
__attribute__((noinline)) void fn_009d0400(X86 *RECOMP_CTX c) {
    {   /* 009d0400 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0405u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9d0400u; recomp_jump(c, 0x9d0405u); return;
}
__attribute__((noinline)) void fn_009d0405(X86 *RECOMP_CTX c) {
    wr32(0xb4af88u, (uint32_t)(c->r[0]));  /* 009d0405 MOV dword ptr [0xb4af88],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d040a RET */
}
__attribute__((noinline)) void fn_009d0410(X86 *RECOMP_CTX c) {
    {   /* 009d0410 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0415u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9d0410u; recomp_jump(c, 0x9d0415u); return;
}
__attribute__((noinline)) void fn_009d0415(X86 *RECOMP_CTX c) {
    wr32(0xb4af84u, (uint32_t)(c->r[0]));  /* 009d0415 MOV dword ptr [0xb4af84],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d041a RET */
}
__attribute__((noinline)) void fn_009d0420(X86 *RECOMP_CTX c) {
    {   /* 009d0420 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0425u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9d0420u; recomp_jump(c, 0x9d0425u); return;
}
__attribute__((noinline)) void fn_009d0425(X86 *RECOMP_CTX c) {
    wr32(0xb4af94u, (uint32_t)(c->r[0]));  /* 009d0425 MOV dword ptr [0xb4af94],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d042a RET */
}
__attribute__((noinline)) void fn_009d0430(X86 *RECOMP_CTX c) {
    {   /* 009d0430 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0435u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9d0430u; recomp_jump(c, 0x9d0435u); return;
}
__attribute__((noinline)) void fn_009d0435(X86 *RECOMP_CTX c) {
    wr32(0xb4af80u, (uint32_t)(c->r[0]));  /* 009d0435 MOV dword ptr [0xb4af80],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d043a RET */
}
__attribute__((noinline)) void fn_009d0440(X86 *RECOMP_CTX c) {
    {   /* 009d0440 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0445u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9d0440u; recomp_jump(c, 0x9d0445u); return;
}
__attribute__((noinline)) void fn_009d0445(X86 *RECOMP_CTX c) {
    wr32(0xb4af6cu, (uint32_t)(c->r[0]));  /* 009d0445 MOV dword ptr [0xb4af6c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d044a RET */
}
__attribute__((noinline)) void fn_009d0450(X86 *RECOMP_CTX c) {
    {   /* 009d0450 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0455u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9d0450u; recomp_jump(c, 0x9d0455u); return;
}
__attribute__((noinline)) void fn_009d0455(X86 *RECOMP_CTX c) {
    wr32(0xb4af9cu, (uint32_t)(c->r[0]));  /* 009d0455 MOV dword ptr [0xb4af9c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d045a RET */
}
__attribute__((noinline)) void fn_009d0460(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb4afa4u;  /* 009d0460 MOV ECX,0xb4afa4 */
    c->eip = 0x9d0465u; recomp_jump(c, 0x6f0c20u); return;  /* 009d0465 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009d0470(X86 *RECOMP_CTX c) {
    {   /* 009d0470 PUSH 0xb48a0c */
        uint32_t v_ = 0xb48a0cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d0475 PUSH 0xa39740 */
        uint32_t v_ = 0xa39740u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4af8cu;  /* 009d047a MOV ECX,0xb4af8c */
    {   /* 009d047f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0484u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9d047fu; recomp_jump(c, 0x9d0484u); return;
}
__attribute__((noinline)) void fn_009d0484(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d0484 RET */
}
__attribute__((noinline)) void fn_009d0490(X86 *RECOMP_CTX c) {
    {   /* 009d0490 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0495u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9d0490u; recomp_jump(c, 0x9d0495u); return;
}
__attribute__((noinline)) void fn_009d0495(X86 *RECOMP_CTX c) {
    wr32(0xb4afdcu, (uint32_t)(c->r[0]));  /* 009d0495 MOV dword ptr [0xb4afdc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d049a RET */
}
__attribute__((noinline)) void fn_009d04a0(X86 *RECOMP_CTX c) {
    {   /* 009d04a0 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d04a5u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9d04a0u; recomp_jump(c, 0x9d04a5u); return;
}
__attribute__((noinline)) void fn_009d04a5(X86 *RECOMP_CTX c) {
    wr32(0xb4afc0u, (uint32_t)(c->r[0]));  /* 009d04a5 MOV dword ptr [0xb4afc0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d04aa RET */
}
__attribute__((noinline)) void fn_009d04b0(X86 *RECOMP_CTX c) {
    {   /* 009d04b0 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d04b5u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9d04b0u; recomp_jump(c, 0x9d04b5u); return;
}
__attribute__((noinline)) void fn_009d04b5(X86 *RECOMP_CTX c) {
    wr32(0xb4afd8u, (uint32_t)(c->r[0]));  /* 009d04b5 MOV dword ptr [0xb4afd8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d04ba RET */
}
__attribute__((noinline)) void fn_009d04c0(X86 *RECOMP_CTX c) {
    {   /* 009d04c0 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d04c5u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9d04c0u; recomp_jump(c, 0x9d04c5u); return;
}
__attribute__((noinline)) void fn_009d04c5(X86 *RECOMP_CTX c) {
    wr32(0xb4b000u, (uint32_t)(c->r[0]));  /* 009d04c5 MOV dword ptr [0xb4b000],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d04ca RET */
}
__attribute__((noinline)) void fn_009d04d0(X86 *RECOMP_CTX c) {
    {   /* 009d04d0 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d04d5u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9d04d0u; recomp_jump(c, 0x9d04d5u); return;
}
__attribute__((noinline)) void fn_009d04d5(X86 *RECOMP_CTX c) {
    wr32(0xb4afe4u, (uint32_t)(c->r[0]));  /* 009d04d5 MOV dword ptr [0xb4afe4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d04da RET */
}
__attribute__((noinline)) void fn_009d04e0(X86 *RECOMP_CTX c) {
    {   /* 009d04e0 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d04e5u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9d04e0u; recomp_jump(c, 0x9d04e5u); return;
}
__attribute__((noinline)) void fn_009d04e5(X86 *RECOMP_CTX c) {
    wr32(0xb4afbcu, (uint32_t)(c->r[0]));  /* 009d04e5 MOV dword ptr [0xb4afbc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d04ea RET */
}
__attribute__((noinline)) void fn_009d04f0(X86 *RECOMP_CTX c) {
    {   /* 009d04f0 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d04f5u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9d04f0u; recomp_jump(c, 0x9d04f5u); return;
}
__attribute__((noinline)) void fn_009d04f5(X86 *RECOMP_CTX c) {
    wr32(0xb4b00cu, (uint32_t)(c->r[0]));  /* 009d04f5 MOV dword ptr [0xb4b00c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d04fa RET */
}
__attribute__((noinline)) void fn_009d0500(X86 *RECOMP_CTX c) {
    {   /* 009d0500 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0505u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9d0500u; recomp_jump(c, 0x9d0505u); return;
}
__attribute__((noinline)) void fn_009d0505(X86 *RECOMP_CTX c) {
    wr32(0xb4afc8u, (uint32_t)(c->r[0]));  /* 009d0505 MOV dword ptr [0xb4afc8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d050a RET */
}
__attribute__((noinline)) void fn_009d0510(X86 *RECOMP_CTX c) {
    {   /* 009d0510 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0515u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9d0510u; recomp_jump(c, 0x9d0515u); return;
}
__attribute__((noinline)) void fn_009d0515(X86 *RECOMP_CTX c) {
    wr32(0xb4afd0u, (uint32_t)(c->r[0]));  /* 009d0515 MOV dword ptr [0xb4afd0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d051a RET */
}
__attribute__((noinline)) void fn_009d0520(X86 *RECOMP_CTX c) {
    {   /* 009d0520 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0525u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9d0520u; recomp_jump(c, 0x9d0525u); return;
}
__attribute__((noinline)) void fn_009d0525(X86 *RECOMP_CTX c) {
    wr32(0xb4b010u, (uint32_t)(c->r[0]));  /* 009d0525 MOV dword ptr [0xb4b010],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d052a RET */
}
__attribute__((noinline)) void fn_009d0530(X86 *RECOMP_CTX c) {
    {   /* 009d0530 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0535u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9d0530u; recomp_jump(c, 0x9d0535u); return;
}
__attribute__((noinline)) void fn_009d0535(X86 *RECOMP_CTX c) {
    wr32(0xb4aff8u, (uint32_t)(c->r[0]));  /* 009d0535 MOV dword ptr [0xb4aff8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d053a RET */
}
__attribute__((noinline)) void fn_009d0540(X86 *RECOMP_CTX c) {
    {   /* 009d0540 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0545u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9d0540u; recomp_jump(c, 0x9d0545u); return;
}
__attribute__((noinline)) void fn_009d0545(X86 *RECOMP_CTX c) {
    wr32(0xb4afccu, (uint32_t)(c->r[0]));  /* 009d0545 MOV dword ptr [0xb4afcc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d054a RET */
}
__attribute__((noinline)) void fn_009d0550(X86 *RECOMP_CTX c) {
    {   /* 009d0550 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0555u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9d0550u; recomp_jump(c, 0x9d0555u); return;
}
__attribute__((noinline)) void fn_009d0555(X86 *RECOMP_CTX c) {
    wr32(0xb4b008u, (uint32_t)(c->r[0]));  /* 009d0555 MOV dword ptr [0xb4b008],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d055a RET */
}
__attribute__((noinline)) void fn_009d0560(X86 *RECOMP_CTX c) {
    {   /* 009d0560 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0565u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9d0560u; recomp_jump(c, 0x9d0565u); return;
}
__attribute__((noinline)) void fn_009d0565(X86 *RECOMP_CTX c) {
    wr32(0xb4afc4u, (uint32_t)(c->r[0]));  /* 009d0565 MOV dword ptr [0xb4afc4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d056a RET */
}
__attribute__((noinline)) void fn_009d0570(X86 *RECOMP_CTX c) {
    {   /* 009d0570 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0575u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9d0570u; recomp_jump(c, 0x9d0575u); return;
}
__attribute__((noinline)) void fn_009d0575(X86 *RECOMP_CTX c) {
    wr32(0xb4afe0u, (uint32_t)(c->r[0]));  /* 009d0575 MOV dword ptr [0xb4afe0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d057a RET */
}
__attribute__((noinline)) void fn_009d0580(X86 *RECOMP_CTX c) {
    {   /* 009d0580 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0585u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9d0580u; recomp_jump(c, 0x9d0585u); return;
}
__attribute__((noinline)) void fn_009d0585(X86 *RECOMP_CTX c) {
    wr32(0xb4aff0u, (uint32_t)(c->r[0]));  /* 009d0585 MOV dword ptr [0xb4aff0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d058a RET */
}
__attribute__((noinline)) void fn_009d0590(X86 *RECOMP_CTX c) {
    {   /* 009d0590 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0595u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9d0590u; recomp_jump(c, 0x9d0595u); return;
}
__attribute__((noinline)) void fn_009d0595(X86 *RECOMP_CTX c) {
    wr32(0xb4afecu, (uint32_t)(c->r[0]));  /* 009d0595 MOV dword ptr [0xb4afec],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d059a RET */
}
__attribute__((noinline)) void fn_009d05a0(X86 *RECOMP_CTX c) {
    {   /* 009d05a0 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d05a5u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9d05a0u; recomp_jump(c, 0x9d05a5u); return;
}
__attribute__((noinline)) void fn_009d05a5(X86 *RECOMP_CTX c) {
    wr32(0xb4aff4u, (uint32_t)(c->r[0]));  /* 009d05a5 MOV dword ptr [0xb4aff4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d05aa RET */
}
__attribute__((noinline)) void fn_009d05b0(X86 *RECOMP_CTX c) {
    {   /* 009d05b0 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d05b5u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9d05b0u; recomp_jump(c, 0x9d05b5u); return;
}
__attribute__((noinline)) void fn_009d05b5(X86 *RECOMP_CTX c) {
    wr32(0xb4afe8u, (uint32_t)(c->r[0]));  /* 009d05b5 MOV dword ptr [0xb4afe8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d05ba RET */
}
__attribute__((noinline)) void fn_009d05c0(X86 *RECOMP_CTX c) {
    {   /* 009d05c0 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d05c5u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9d05c0u; recomp_jump(c, 0x9d05c5u); return;
}
__attribute__((noinline)) void fn_009d05c5(X86 *RECOMP_CTX c) {
    wr32(0xb4afd4u, (uint32_t)(c->r[0]));  /* 009d05c5 MOV dword ptr [0xb4afd4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d05ca RET */
}
__attribute__((noinline)) void fn_009d05d0(X86 *RECOMP_CTX c) {
    {   /* 009d05d0 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d05d5u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9d05d0u; recomp_jump(c, 0x9d05d5u); return;
}
__attribute__((noinline)) void fn_009d05d5(X86 *RECOMP_CTX c) {
    wr32(0xb4affcu, (uint32_t)(c->r[0]));  /* 009d05d5 MOV dword ptr [0xb4affc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d05da RET */
}
__attribute__((noinline)) void fn_009d05e0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb4b004u;  /* 009d05e0 MOV ECX,0xb4b004 */
    c->eip = 0x9d05e5u; recomp_jump(c, 0x6f0c20u); return;  /* 009d05e5 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009d05f0(X86 *RECOMP_CTX c) {
    {   /* 009d05f0 PUSH 0xae7d38 */
        uint32_t v_ = 0xae7d38u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d05f5 PUSH 0xa39580 */
        uint32_t v_ = 0xa39580u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4afb4u;  /* 009d05fa MOV ECX,0xb4afb4 */
    {   /* 009d05ff CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0604u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9d05ffu; recomp_jump(c, 0x9d0604u); return;
}
__attribute__((noinline)) void fn_009d0604(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d0604 RET */
}
__attribute__((noinline)) void fn_009d0610(X86 *RECOMP_CTX c) {
    {   /* 009d0610 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0615u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9d0610u; recomp_jump(c, 0x9d0615u); return;
}
__attribute__((noinline)) void fn_009d0615(X86 *RECOMP_CTX c) {
    wr32(0xb4b034u, (uint32_t)(c->r[0]));  /* 009d0615 MOV dword ptr [0xb4b034],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d061a RET */
}
__attribute__((noinline)) void fn_009d0620(X86 *RECOMP_CTX c) {
    {   /* 009d0620 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0625u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9d0620u; recomp_jump(c, 0x9d0625u); return;
}
__attribute__((noinline)) void fn_009d0625(X86 *RECOMP_CTX c) {
    wr32(0xb4b018u, (uint32_t)(c->r[0]));  /* 009d0625 MOV dword ptr [0xb4b018],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d062a RET */
}
__attribute__((noinline)) void fn_009d0630(X86 *RECOMP_CTX c) {
    {   /* 009d0630 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0635u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9d0630u; recomp_jump(c, 0x9d0635u); return;
}
__attribute__((noinline)) void fn_009d0635(X86 *RECOMP_CTX c) {
    wr32(0xb4b030u, (uint32_t)(c->r[0]));  /* 009d0635 MOV dword ptr [0xb4b030],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d063a RET */
}
__attribute__((noinline)) void fn_009d0640(X86 *RECOMP_CTX c) {
    {   /* 009d0640 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0645u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9d0640u; recomp_jump(c, 0x9d0645u); return;
}
__attribute__((noinline)) void fn_009d0645(X86 *RECOMP_CTX c) {
    wr32(0xb4b060u, (uint32_t)(c->r[0]));  /* 009d0645 MOV dword ptr [0xb4b060],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d064a RET */
}
__attribute__((noinline)) void fn_009d0650(X86 *RECOMP_CTX c) {
    {   /* 009d0650 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0655u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9d0650u; recomp_jump(c, 0x9d0655u); return;
}
__attribute__((noinline)) void fn_009d0655(X86 *RECOMP_CTX c) {
    wr32(0xb4b03cu, (uint32_t)(c->r[0]));  /* 009d0655 MOV dword ptr [0xb4b03c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d065a RET */
}
__attribute__((noinline)) void fn_009d0660(X86 *RECOMP_CTX c) {
    {   /* 009d0660 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0665u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9d0660u; recomp_jump(c, 0x9d0665u); return;
}
__attribute__((noinline)) void fn_009d0665(X86 *RECOMP_CTX c) {
    wr32(0xb4b014u, (uint32_t)(c->r[0]));  /* 009d0665 MOV dword ptr [0xb4b014],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d066a RET */
}
__attribute__((noinline)) void fn_009d0670(X86 *RECOMP_CTX c) {
    {   /* 009d0670 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0675u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9d0670u; recomp_jump(c, 0x9d0675u); return;
}
__attribute__((noinline)) void fn_009d0675(X86 *RECOMP_CTX c) {
    wr32(0xb4b06cu, (uint32_t)(c->r[0]));  /* 009d0675 MOV dword ptr [0xb4b06c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d067a RET */
}
__attribute__((noinline)) void fn_009d0680(X86 *RECOMP_CTX c) {
    {   /* 009d0680 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0685u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9d0680u; recomp_jump(c, 0x9d0685u); return;
}
__attribute__((noinline)) void fn_009d0685(X86 *RECOMP_CTX c) {
    wr32(0xb4b020u, (uint32_t)(c->r[0]));  /* 009d0685 MOV dword ptr [0xb4b020],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d068a RET */
}
__attribute__((noinline)) void fn_009d0690(X86 *RECOMP_CTX c) {
    {   /* 009d0690 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0695u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9d0690u; recomp_jump(c, 0x9d0695u); return;
}
__attribute__((noinline)) void fn_009d0695(X86 *RECOMP_CTX c) {
    wr32(0xb4b028u, (uint32_t)(c->r[0]));  /* 009d0695 MOV dword ptr [0xb4b028],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d069a RET */
}
__attribute__((noinline)) void fn_009d06a0(X86 *RECOMP_CTX c) {
    {   /* 009d06a0 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d06a5u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9d06a0u; recomp_jump(c, 0x9d06a5u); return;
}
__attribute__((noinline)) void fn_009d06a5(X86 *RECOMP_CTX c) {
    wr32(0xb4b070u, (uint32_t)(c->r[0]));  /* 009d06a5 MOV dword ptr [0xb4b070],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d06aa RET */
}
__attribute__((noinline)) void fn_009d06b0(X86 *RECOMP_CTX c) {
    {   /* 009d06b0 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d06b5u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9d06b0u; recomp_jump(c, 0x9d06b5u); return;
}
__attribute__((noinline)) void fn_009d06b5(X86 *RECOMP_CTX c) {
    wr32(0xb4b058u, (uint32_t)(c->r[0]));  /* 009d06b5 MOV dword ptr [0xb4b058],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d06ba RET */
}
__attribute__((noinline)) void fn_009d06c0(X86 *RECOMP_CTX c) {
    {   /* 009d06c0 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d06c5u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9d06c0u; recomp_jump(c, 0x9d06c5u); return;
}
__attribute__((noinline)) void fn_009d06c5(X86 *RECOMP_CTX c) {
    wr32(0xb4b024u, (uint32_t)(c->r[0]));  /* 009d06c5 MOV dword ptr [0xb4b024],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d06ca RET */
}
__attribute__((noinline)) void fn_009d06d0(X86 *RECOMP_CTX c) {
    {   /* 009d06d0 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d06d5u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9d06d0u; recomp_jump(c, 0x9d06d5u); return;
}
__attribute__((noinline)) void fn_009d06d5(X86 *RECOMP_CTX c) {
    wr32(0xb4b068u, (uint32_t)(c->r[0]));  /* 009d06d5 MOV dword ptr [0xb4b068],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d06da RET */
}
__attribute__((noinline)) void fn_009d06e0(X86 *RECOMP_CTX c) {
    {   /* 009d06e0 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d06e5u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9d06e0u; recomp_jump(c, 0x9d06e5u); return;
}
__attribute__((noinline)) void fn_009d06e5(X86 *RECOMP_CTX c) {
    wr32(0xb4b01cu, (uint32_t)(c->r[0]));  /* 009d06e5 MOV dword ptr [0xb4b01c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d06ea RET */
}
__attribute__((noinline)) void fn_009d06f0(X86 *RECOMP_CTX c) {
    {   /* 009d06f0 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d06f5u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9d06f0u; recomp_jump(c, 0x9d06f5u); return;
}
__attribute__((noinline)) void fn_009d06f5(X86 *RECOMP_CTX c) {
    wr32(0xb4b038u, (uint32_t)(c->r[0]));  /* 009d06f5 MOV dword ptr [0xb4b038],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d06fa RET */
}
__attribute__((noinline)) void fn_009d0700(X86 *RECOMP_CTX c) {
    {   /* 009d0700 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0705u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9d0700u; recomp_jump(c, 0x9d0705u); return;
}
__attribute__((noinline)) void fn_009d0705(X86 *RECOMP_CTX c) {
    wr32(0xb4b048u, (uint32_t)(c->r[0]));  /* 009d0705 MOV dword ptr [0xb4b048],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d070a RET */
}
__attribute__((noinline)) void fn_009d0710(X86 *RECOMP_CTX c) {
    {   /* 009d0710 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0715u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9d0710u; recomp_jump(c, 0x9d0715u); return;
}
__attribute__((noinline)) void fn_009d0715(X86 *RECOMP_CTX c) {
    wr32(0xb4b044u, (uint32_t)(c->r[0]));  /* 009d0715 MOV dword ptr [0xb4b044],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d071a RET */
}
__attribute__((noinline)) void fn_009d0720(X86 *RECOMP_CTX c) {
    {   /* 009d0720 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0725u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9d0720u; recomp_jump(c, 0x9d0725u); return;
}
__attribute__((noinline)) void fn_009d0725(X86 *RECOMP_CTX c) {
    wr32(0xb4b054u, (uint32_t)(c->r[0]));  /* 009d0725 MOV dword ptr [0xb4b054],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d072a RET */
}
__attribute__((noinline)) void fn_009d0730(X86 *RECOMP_CTX c) {
    {   /* 009d0730 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0735u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9d0730u; recomp_jump(c, 0x9d0735u); return;
}
__attribute__((noinline)) void fn_009d0735(X86 *RECOMP_CTX c) {
    wr32(0xb4b040u, (uint32_t)(c->r[0]));  /* 009d0735 MOV dword ptr [0xb4b040],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d073a RET */
}
__attribute__((noinline)) void fn_009d0740(X86 *RECOMP_CTX c) {
    {   /* 009d0740 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0745u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9d0740u; recomp_jump(c, 0x9d0745u); return;
}
__attribute__((noinline)) void fn_009d0745(X86 *RECOMP_CTX c) {
    wr32(0xb4b02cu, (uint32_t)(c->r[0]));  /* 009d0745 MOV dword ptr [0xb4b02c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d074a RET */
}
__attribute__((noinline)) void fn_009d0750(X86 *RECOMP_CTX c) {
    {   /* 009d0750 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0755u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9d0750u; recomp_jump(c, 0x9d0755u); return;
}
__attribute__((noinline)) void fn_009d0755(X86 *RECOMP_CTX c) {
    wr32(0xb4b05cu, (uint32_t)(c->r[0]));  /* 009d0755 MOV dword ptr [0xb4b05c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d075a RET */
}
__attribute__((noinline)) void fn_009d0760(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb4b064u;  /* 009d0760 MOV ECX,0xb4b064 */
    c->eip = 0x9d0765u; recomp_jump(c, 0x6f0c20u); return;  /* 009d0765 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009d0770(X86 *RECOMP_CTX c) {
    {   /* 009d0770 PUSH 0xb4d37c */
        uint32_t v_ = 0xb4d37cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d0775 PUSH 0xa39794 */
        uint32_t v_ = 0xa39794u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4b04cu;  /* 009d077a MOV ECX,0xb4b04c */
    {   /* 009d077f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0784u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9d077fu; recomp_jump(c, 0x9d0784u); return;
}
__attribute__((noinline)) void fn_009d0784(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d0784 RET */
}
__attribute__((noinline)) void fn_009d0790(X86 *RECOMP_CTX c) {
    {   /* 009d0790 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0795u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9d0790u; recomp_jump(c, 0x9d0795u); return;
}
__attribute__((noinline)) void fn_009d0795(X86 *RECOMP_CTX c) {
    wr32(0xb4b094u, (uint32_t)(c->r[0]));  /* 009d0795 MOV dword ptr [0xb4b094],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d079a RET */
}
__attribute__((noinline)) void fn_009d07a0(X86 *RECOMP_CTX c) {
    {   /* 009d07a0 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d07a5u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9d07a0u; recomp_jump(c, 0x9d07a5u); return;
}
__attribute__((noinline)) void fn_009d07a5(X86 *RECOMP_CTX c) {
    wr32(0xb4b078u, (uint32_t)(c->r[0]));  /* 009d07a5 MOV dword ptr [0xb4b078],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d07aa RET */
}
__attribute__((noinline)) void fn_009d07b0(X86 *RECOMP_CTX c) {
    {   /* 009d07b0 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d07b5u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9d07b0u; recomp_jump(c, 0x9d07b5u); return;
}
__attribute__((noinline)) void fn_009d07b5(X86 *RECOMP_CTX c) {
    wr32(0xb4b090u, (uint32_t)(c->r[0]));  /* 009d07b5 MOV dword ptr [0xb4b090],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d07ba RET */
}
__attribute__((noinline)) void fn_009d07c0(X86 *RECOMP_CTX c) {
    {   /* 009d07c0 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d07c5u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9d07c0u; recomp_jump(c, 0x9d07c5u); return;
}
__attribute__((noinline)) void fn_009d07c5(X86 *RECOMP_CTX c) {
    wr32(0xb4b0c0u, (uint32_t)(c->r[0]));  /* 009d07c5 MOV dword ptr [0xb4b0c0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d07ca RET */
}
__attribute__((noinline)) void fn_009d07d0(X86 *RECOMP_CTX c) {
    {   /* 009d07d0 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d07d5u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9d07d0u; recomp_jump(c, 0x9d07d5u); return;
}
__attribute__((noinline)) void fn_009d07d5(X86 *RECOMP_CTX c) {
    wr32(0xb4b0a4u, (uint32_t)(c->r[0]));  /* 009d07d5 MOV dword ptr [0xb4b0a4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d07da RET */
}
__attribute__((noinline)) void fn_009d07e0(X86 *RECOMP_CTX c) {
    {   /* 009d07e0 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d07e5u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9d07e0u; recomp_jump(c, 0x9d07e5u); return;
}
__attribute__((noinline)) void fn_009d07e5(X86 *RECOMP_CTX c) {
    wr32(0xb4b074u, (uint32_t)(c->r[0]));  /* 009d07e5 MOV dword ptr [0xb4b074],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d07ea RET */
}
__attribute__((noinline)) void fn_009d07f0(X86 *RECOMP_CTX c) {
    {   /* 009d07f0 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d07f5u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9d07f0u; recomp_jump(c, 0x9d07f5u); return;
}
__attribute__((noinline)) void fn_009d07f5(X86 *RECOMP_CTX c) {
    wr32(0xb4b0ccu, (uint32_t)(c->r[0]));  /* 009d07f5 MOV dword ptr [0xb4b0cc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d07fa RET */
}
__attribute__((noinline)) void fn_009d0800(X86 *RECOMP_CTX c) {
    {   /* 009d0800 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0805u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9d0800u; recomp_jump(c, 0x9d0805u); return;
}
__attribute__((noinline)) void fn_009d0805(X86 *RECOMP_CTX c) {
    wr32(0xb4b080u, (uint32_t)(c->r[0]));  /* 009d0805 MOV dword ptr [0xb4b080],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d080a RET */
}
__attribute__((noinline)) void fn_009d0810(X86 *RECOMP_CTX c) {
    {   /* 009d0810 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0815u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9d0810u; recomp_jump(c, 0x9d0815u); return;
}
__attribute__((noinline)) void fn_009d0815(X86 *RECOMP_CTX c) {
    wr32(0xb4b088u, (uint32_t)(c->r[0]));  /* 009d0815 MOV dword ptr [0xb4b088],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d081a RET */
}
__attribute__((noinline)) void fn_009d0820(X86 *RECOMP_CTX c) {
    {   /* 009d0820 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0825u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9d0820u; recomp_jump(c, 0x9d0825u); return;
}
__attribute__((noinline)) void fn_009d0825(X86 *RECOMP_CTX c) {
    wr32(0xb4b0d0u, (uint32_t)(c->r[0]));  /* 009d0825 MOV dword ptr [0xb4b0d0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d082a RET */
}
__attribute__((noinline)) void fn_009d0830(X86 *RECOMP_CTX c) {
    {   /* 009d0830 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0835u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9d0830u; recomp_jump(c, 0x9d0835u); return;
}
__attribute__((noinline)) void fn_009d0835(X86 *RECOMP_CTX c) {
    wr32(0xb4b0b8u, (uint32_t)(c->r[0]));  /* 009d0835 MOV dword ptr [0xb4b0b8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d083a RET */
}
__attribute__((noinline)) void fn_009d0840(X86 *RECOMP_CTX c) {
    {   /* 009d0840 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0845u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9d0840u; recomp_jump(c, 0x9d0845u); return;
}
__attribute__((noinline)) void fn_009d0845(X86 *RECOMP_CTX c) {
    wr32(0xb4b084u, (uint32_t)(c->r[0]));  /* 009d0845 MOV dword ptr [0xb4b084],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d084a RET */
}
__attribute__((noinline)) void fn_009d0850(X86 *RECOMP_CTX c) {
    {   /* 009d0850 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0855u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9d0850u; recomp_jump(c, 0x9d0855u); return;
}
__attribute__((noinline)) void fn_009d0855(X86 *RECOMP_CTX c) {
    wr32(0xb4b0c8u, (uint32_t)(c->r[0]));  /* 009d0855 MOV dword ptr [0xb4b0c8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d085a RET */
}
__attribute__((noinline)) void fn_009d0860(X86 *RECOMP_CTX c) {
    {   /* 009d0860 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0865u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9d0860u; recomp_jump(c, 0x9d0865u); return;
}
__attribute__((noinline)) void fn_009d0865(X86 *RECOMP_CTX c) {
    wr32(0xb4b07cu, (uint32_t)(c->r[0]));  /* 009d0865 MOV dword ptr [0xb4b07c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d086a RET */
}
__attribute__((noinline)) void fn_009d0870(X86 *RECOMP_CTX c) {
    {   /* 009d0870 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0875u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9d0870u; recomp_jump(c, 0x9d0875u); return;
}
__attribute__((noinline)) void fn_009d0875(X86 *RECOMP_CTX c) {
    wr32(0xb4b0a0u, (uint32_t)(c->r[0]));  /* 009d0875 MOV dword ptr [0xb4b0a0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d087a RET */
}
__attribute__((noinline)) void fn_009d0880(X86 *RECOMP_CTX c) {
    {   /* 009d0880 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0885u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9d0880u; recomp_jump(c, 0x9d0885u); return;
}
__attribute__((noinline)) void fn_009d0885(X86 *RECOMP_CTX c) {
    wr32(0xb4b0b0u, (uint32_t)(c->r[0]));  /* 009d0885 MOV dword ptr [0xb4b0b0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d088a RET */
}
__attribute__((noinline)) void fn_009d0890(X86 *RECOMP_CTX c) {
    {   /* 009d0890 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0895u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9d0890u; recomp_jump(c, 0x9d0895u); return;
}
__attribute__((noinline)) void fn_009d0895(X86 *RECOMP_CTX c) {
    wr32(0xb4b0acu, (uint32_t)(c->r[0]));  /* 009d0895 MOV dword ptr [0xb4b0ac],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d089a RET */
}
__attribute__((noinline)) void fn_009d08a0(X86 *RECOMP_CTX c) {
    {   /* 009d08a0 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d08a5u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9d08a0u; recomp_jump(c, 0x9d08a5u); return;
}
__attribute__((noinline)) void fn_009d08a5(X86 *RECOMP_CTX c) {
    wr32(0xb4b0b4u, (uint32_t)(c->r[0]));  /* 009d08a5 MOV dword ptr [0xb4b0b4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d08aa RET */
}
__attribute__((noinline)) void fn_009d08b0(X86 *RECOMP_CTX c) {
    {   /* 009d08b0 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d08b5u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9d08b0u; recomp_jump(c, 0x9d08b5u); return;
}
__attribute__((noinline)) void fn_009d08b5(X86 *RECOMP_CTX c) {
    wr32(0xb4b0a8u, (uint32_t)(c->r[0]));  /* 009d08b5 MOV dword ptr [0xb4b0a8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d08ba RET */
}
__attribute__((noinline)) void fn_009d08c0(X86 *RECOMP_CTX c) {
    {   /* 009d08c0 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d08c5u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9d08c0u; recomp_jump(c, 0x9d08c5u); return;
}
__attribute__((noinline)) void fn_009d08c5(X86 *RECOMP_CTX c) {
    wr32(0xb4b08cu, (uint32_t)(c->r[0]));  /* 009d08c5 MOV dword ptr [0xb4b08c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d08ca RET */
}
__attribute__((noinline)) void fn_009d08d0(X86 *RECOMP_CTX c) {
    {   /* 009d08d0 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d08d5u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9d08d0u; recomp_jump(c, 0x9d08d5u); return;
}
__attribute__((noinline)) void fn_009d08d5(X86 *RECOMP_CTX c) {
    wr32(0xb4b0bcu, (uint32_t)(c->r[0]));  /* 009d08d5 MOV dword ptr [0xb4b0bc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d08da RET */
}
__attribute__((noinline)) void fn_009d08e0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb4b0c4u;  /* 009d08e0 MOV ECX,0xb4b0c4 */
    c->eip = 0x9d08e5u; recomp_jump(c, 0x6f0c20u); return;  /* 009d08e5 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009d08f0(X86 *RECOMP_CTX c) {
    {   /* 009d08f0 PUSH 0xb4d37c */
        uint32_t v_ = 0xb4d37cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d08f5 PUSH 0xa397b8 */
        uint32_t v_ = 0xa397b8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4b098u;  /* 009d08fa MOV ECX,0xb4b098 */
    {   /* 009d08ff CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0904u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9d08ffu; recomp_jump(c, 0x9d0904u); return;
}
__attribute__((noinline)) void fn_009d0904(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d0904 RET */
}
__attribute__((noinline)) void fn_009d0910(X86 *RECOMP_CTX c) {
    {   /* 009d0910 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0915u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9d0910u; recomp_jump(c, 0x9d0915u); return;
}
__attribute__((noinline)) void fn_009d0915(X86 *RECOMP_CTX c) {
    wr32(0xb4b0fcu, (uint32_t)(c->r[0]));  /* 009d0915 MOV dword ptr [0xb4b0fc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d091a RET */
}
__attribute__((noinline)) void fn_009d0920(X86 *RECOMP_CTX c) {
    {   /* 009d0920 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0925u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9d0920u; recomp_jump(c, 0x9d0925u); return;
}
__attribute__((noinline)) void fn_009d0925(X86 *RECOMP_CTX c) {
    wr32(0xb4b0d8u, (uint32_t)(c->r[0]));  /* 009d0925 MOV dword ptr [0xb4b0d8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d092a RET */
}
__attribute__((noinline)) void fn_009d0930(X86 *RECOMP_CTX c) {
    {   /* 009d0930 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0935u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9d0930u; recomp_jump(c, 0x9d0935u); return;
}
__attribute__((noinline)) void fn_009d0935(X86 *RECOMP_CTX c) {
    wr32(0xb4b0f0u, (uint32_t)(c->r[0]));  /* 009d0935 MOV dword ptr [0xb4b0f0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d093a RET */
}
__attribute__((noinline)) void fn_009d0940(X86 *RECOMP_CTX c) {
    {   /* 009d0940 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0945u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9d0940u; recomp_jump(c, 0x9d0945u); return;
}
__attribute__((noinline)) void fn_009d0945(X86 *RECOMP_CTX c) {
    wr32(0xb4b120u, (uint32_t)(c->r[0]));  /* 009d0945 MOV dword ptr [0xb4b120],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d094a RET */
}
__attribute__((noinline)) void fn_009d0950(X86 *RECOMP_CTX c) {
    {   /* 009d0950 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0955u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9d0950u; recomp_jump(c, 0x9d0955u); return;
}
__attribute__((noinline)) void fn_009d0955(X86 *RECOMP_CTX c) {
    wr32(0xb4b104u, (uint32_t)(c->r[0]));  /* 009d0955 MOV dword ptr [0xb4b104],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d095a RET */
}
__attribute__((noinline)) void fn_009d0960(X86 *RECOMP_CTX c) {
    {   /* 009d0960 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0965u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9d0960u; recomp_jump(c, 0x9d0965u); return;
}
__attribute__((noinline)) void fn_009d0965(X86 *RECOMP_CTX c) {
    wr32(0xb4b0d4u, (uint32_t)(c->r[0]));  /* 009d0965 MOV dword ptr [0xb4b0d4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d096a RET */
}
__attribute__((noinline)) void fn_009d0970(X86 *RECOMP_CTX c) {
    {   /* 009d0970 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0975u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9d0970u; recomp_jump(c, 0x9d0975u); return;
}
__attribute__((noinline)) void fn_009d0975(X86 *RECOMP_CTX c) {
    wr32(0xb4b12cu, (uint32_t)(c->r[0]));  /* 009d0975 MOV dword ptr [0xb4b12c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d097a RET */
}
__attribute__((noinline)) void fn_009d0980(X86 *RECOMP_CTX c) {
    {   /* 009d0980 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0985u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9d0980u; recomp_jump(c, 0x9d0985u); return;
}
__attribute__((noinline)) void fn_009d0985(X86 *RECOMP_CTX c) {
    wr32(0xb4b0e0u, (uint32_t)(c->r[0]));  /* 009d0985 MOV dword ptr [0xb4b0e0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d098a RET */
}
__attribute__((noinline)) void fn_009d0990(X86 *RECOMP_CTX c) {
    {   /* 009d0990 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0995u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9d0990u; recomp_jump(c, 0x9d0995u); return;
}
__attribute__((noinline)) void fn_009d0995(X86 *RECOMP_CTX c) {
    wr32(0xb4b0e8u, (uint32_t)(c->r[0]));  /* 009d0995 MOV dword ptr [0xb4b0e8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d099a RET */
}
__attribute__((noinline)) void fn_009d09a0(X86 *RECOMP_CTX c) {
    {   /* 009d09a0 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d09a5u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9d09a0u; recomp_jump(c, 0x9d09a5u); return;
}
__attribute__((noinline)) void fn_009d09a5(X86 *RECOMP_CTX c) {
    wr32(0xb4b130u, (uint32_t)(c->r[0]));  /* 009d09a5 MOV dword ptr [0xb4b130],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d09aa RET */
}
__attribute__((noinline)) void fn_009d09b0(X86 *RECOMP_CTX c) {
    {   /* 009d09b0 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d09b5u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9d09b0u; recomp_jump(c, 0x9d09b5u); return;
}
__attribute__((noinline)) void fn_009d09b5(X86 *RECOMP_CTX c) {
    wr32(0xb4b118u, (uint32_t)(c->r[0]));  /* 009d09b5 MOV dword ptr [0xb4b118],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d09ba RET */
}
__attribute__((noinline)) void fn_009d09c0(X86 *RECOMP_CTX c) {
    {   /* 009d09c0 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d09c5u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9d09c0u; recomp_jump(c, 0x9d09c5u); return;
}
__attribute__((noinline)) void fn_009d09c5(X86 *RECOMP_CTX c) {
    wr32(0xb4b0e4u, (uint32_t)(c->r[0]));  /* 009d09c5 MOV dword ptr [0xb4b0e4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d09ca RET */
}
__attribute__((noinline)) void fn_009d09d0(X86 *RECOMP_CTX c) {
    {   /* 009d09d0 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d09d5u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9d09d0u; recomp_jump(c, 0x9d09d5u); return;
}
__attribute__((noinline)) void fn_009d09d5(X86 *RECOMP_CTX c) {
    wr32(0xb4b128u, (uint32_t)(c->r[0]));  /* 009d09d5 MOV dword ptr [0xb4b128],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d09da RET */
}
__attribute__((noinline)) void fn_009d09e0(X86 *RECOMP_CTX c) {
    {   /* 009d09e0 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d09e5u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9d09e0u; recomp_jump(c, 0x9d09e5u); return;
}
__attribute__((noinline)) void fn_009d09e5(X86 *RECOMP_CTX c) {
    wr32(0xb4b0dcu, (uint32_t)(c->r[0]));  /* 009d09e5 MOV dword ptr [0xb4b0dc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d09ea RET */
}
__attribute__((noinline)) void fn_009d09f0(X86 *RECOMP_CTX c) {
    {   /* 009d09f0 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d09f5u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9d09f0u; recomp_jump(c, 0x9d09f5u); return;
}
__attribute__((noinline)) void fn_009d09f5(X86 *RECOMP_CTX c) {
    wr32(0xb4b100u, (uint32_t)(c->r[0]));  /* 009d09f5 MOV dword ptr [0xb4b100],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d09fa RET */
}
__attribute__((noinline)) void fn_009d0a00(X86 *RECOMP_CTX c) {
    {   /* 009d0a00 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0a05u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9d0a00u; recomp_jump(c, 0x9d0a05u); return;
}
__attribute__((noinline)) void fn_009d0a05(X86 *RECOMP_CTX c) {
    wr32(0xb4b110u, (uint32_t)(c->r[0]));  /* 009d0a05 MOV dword ptr [0xb4b110],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d0a0a RET */
}
__attribute__((noinline)) void fn_009d0a10(X86 *RECOMP_CTX c) {
    {   /* 009d0a10 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0a15u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9d0a10u; recomp_jump(c, 0x9d0a15u); return;
}
__attribute__((noinline)) void fn_009d0a15(X86 *RECOMP_CTX c) {
    wr32(0xb4b10cu, (uint32_t)(c->r[0]));  /* 009d0a15 MOV dword ptr [0xb4b10c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d0a1a RET */
}
__attribute__((noinline)) void fn_009d0a20(X86 *RECOMP_CTX c) {
    {   /* 009d0a20 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0a25u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9d0a20u; recomp_jump(c, 0x9d0a25u); return;
}
__attribute__((noinline)) void fn_009d0a25(X86 *RECOMP_CTX c) {
    wr32(0xb4b114u, (uint32_t)(c->r[0]));  /* 009d0a25 MOV dword ptr [0xb4b114],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d0a2a RET */
}
__attribute__((noinline)) void fn_009d0a30(X86 *RECOMP_CTX c) {
    {   /* 009d0a30 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0a35u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9d0a30u; recomp_jump(c, 0x9d0a35u); return;
}
__attribute__((noinline)) void fn_009d0a35(X86 *RECOMP_CTX c) {
    wr32(0xb4b108u, (uint32_t)(c->r[0]));  /* 009d0a35 MOV dword ptr [0xb4b108],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d0a3a RET */
}
__attribute__((noinline)) void fn_009d0a40(X86 *RECOMP_CTX c) {
    {   /* 009d0a40 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0a45u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9d0a40u; recomp_jump(c, 0x9d0a45u); return;
}
__attribute__((noinline)) void fn_009d0a45(X86 *RECOMP_CTX c) {
    wr32(0xb4b0ecu, (uint32_t)(c->r[0]));  /* 009d0a45 MOV dword ptr [0xb4b0ec],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d0a4a RET */
}
__attribute__((noinline)) void fn_009d0a50(X86 *RECOMP_CTX c) {
    {   /* 009d0a50 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0a55u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9d0a50u; recomp_jump(c, 0x9d0a55u); return;
}
__attribute__((noinline)) void fn_009d0a55(X86 *RECOMP_CTX c) {
    wr32(0xb4b11cu, (uint32_t)(c->r[0]));  /* 009d0a55 MOV dword ptr [0xb4b11c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d0a5a RET */
}
__attribute__((noinline)) void fn_009d0a60(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb4b124u;  /* 009d0a60 MOV ECX,0xb4b124 */
    c->eip = 0x9d0a65u; recomp_jump(c, 0x6f0c20u); return;  /* 009d0a65 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009d0a70(X86 *RECOMP_CTX c) {
    {   /* 009d0a70 PUSH 0xb4d37c */
        uint32_t v_ = 0xb4d37cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d0a75 PUSH 0xa397e8 */
        uint32_t v_ = 0xa397e8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4b0f4u;  /* 009d0a7a MOV ECX,0xb4b0f4 */
    {   /* 009d0a7f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0a84u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9d0a7fu; recomp_jump(c, 0x9d0a84u); return;
}
__attribute__((noinline)) void fn_009d0a84(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d0a84 RET */
}
__attribute__((noinline)) void fn_009d0a90(X86 *RECOMP_CTX c) {
    {   /* 009d0a90 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0a95u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9d0a90u; recomp_jump(c, 0x9d0a95u); return;
}
__attribute__((noinline)) void fn_009d0a95(X86 *RECOMP_CTX c) {
    wr32(0xb4b15cu, (uint32_t)(c->r[0]));  /* 009d0a95 MOV dword ptr [0xb4b15c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d0a9a RET */
}
__attribute__((noinline)) void fn_009d0aa0(X86 *RECOMP_CTX c) {
    {   /* 009d0aa0 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0aa5u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9d0aa0u; recomp_jump(c, 0x9d0aa5u); return;
}
__attribute__((noinline)) void fn_009d0aa5(X86 *RECOMP_CTX c) {
    wr32(0xb4b140u, (uint32_t)(c->r[0]));  /* 009d0aa5 MOV dword ptr [0xb4b140],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d0aaa RET */
}
__attribute__((noinline)) void fn_009d0ab0(X86 *RECOMP_CTX c) {
    {   /* 009d0ab0 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0ab5u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9d0ab0u; recomp_jump(c, 0x9d0ab5u); return;
}
__attribute__((noinline)) void fn_009d0ab5(X86 *RECOMP_CTX c) {
    wr32(0xb4b158u, (uint32_t)(c->r[0]));  /* 009d0ab5 MOV dword ptr [0xb4b158],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d0aba RET */
}
__attribute__((noinline)) void fn_009d0ac0(X86 *RECOMP_CTX c) {
    {   /* 009d0ac0 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0ac5u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9d0ac0u; recomp_jump(c, 0x9d0ac5u); return;
}
__attribute__((noinline)) void fn_009d0ac5(X86 *RECOMP_CTX c) {
    wr32(0xb4b180u, (uint32_t)(c->r[0]));  /* 009d0ac5 MOV dword ptr [0xb4b180],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d0aca RET */
}
__attribute__((noinline)) void fn_009d0ad0(X86 *RECOMP_CTX c) {
    {   /* 009d0ad0 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0ad5u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9d0ad0u; recomp_jump(c, 0x9d0ad5u); return;
}
__attribute__((noinline)) void fn_009d0ad5(X86 *RECOMP_CTX c) {
    wr32(0xb4b164u, (uint32_t)(c->r[0]));  /* 009d0ad5 MOV dword ptr [0xb4b164],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d0ada RET */
}
__attribute__((noinline)) void fn_009d0ae0(X86 *RECOMP_CTX c) {
    {   /* 009d0ae0 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0ae5u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9d0ae0u; recomp_jump(c, 0x9d0ae5u); return;
}
__attribute__((noinline)) void fn_009d0ae5(X86 *RECOMP_CTX c) {
    wr32(0xb4b13cu, (uint32_t)(c->r[0]));  /* 009d0ae5 MOV dword ptr [0xb4b13c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d0aea RET */
}
__attribute__((noinline)) void fn_009d0af0(X86 *RECOMP_CTX c) {
    {   /* 009d0af0 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0af5u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9d0af0u; recomp_jump(c, 0x9d0af5u); return;
}
__attribute__((noinline)) void fn_009d0af5(X86 *RECOMP_CTX c) {
    wr32(0xb4b18cu, (uint32_t)(c->r[0]));  /* 009d0af5 MOV dword ptr [0xb4b18c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d0afa RET */
}
__attribute__((noinline)) void fn_009d0b00(X86 *RECOMP_CTX c) {
    {   /* 009d0b00 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0b05u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9d0b00u; recomp_jump(c, 0x9d0b05u); return;
}
__attribute__((noinline)) void fn_009d0b05(X86 *RECOMP_CTX c) {
    wr32(0xb4b148u, (uint32_t)(c->r[0]));  /* 009d0b05 MOV dword ptr [0xb4b148],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d0b0a RET */
}
__attribute__((noinline)) void fn_009d0b10(X86 *RECOMP_CTX c) {
    {   /* 009d0b10 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0b15u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9d0b10u; recomp_jump(c, 0x9d0b15u); return;
}
__attribute__((noinline)) void fn_009d0b15(X86 *RECOMP_CTX c) {
    wr32(0xb4b150u, (uint32_t)(c->r[0]));  /* 009d0b15 MOV dword ptr [0xb4b150],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d0b1a RET */
}
__attribute__((noinline)) void fn_009d0b20(X86 *RECOMP_CTX c) {
    {   /* 009d0b20 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0b25u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9d0b20u; recomp_jump(c, 0x9d0b25u); return;
}
__attribute__((noinline)) void fn_009d0b25(X86 *RECOMP_CTX c) {
    wr32(0xb4b190u, (uint32_t)(c->r[0]));  /* 009d0b25 MOV dword ptr [0xb4b190],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d0b2a RET */
}
__attribute__((noinline)) void fn_009d0b30(X86 *RECOMP_CTX c) {
    {   /* 009d0b30 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0b35u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9d0b30u; recomp_jump(c, 0x9d0b35u); return;
}
__attribute__((noinline)) void fn_009d0b35(X86 *RECOMP_CTX c) {
    wr32(0xb4b178u, (uint32_t)(c->r[0]));  /* 009d0b35 MOV dword ptr [0xb4b178],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d0b3a RET */
}
__attribute__((noinline)) void fn_009d0b40(X86 *RECOMP_CTX c) {
    {   /* 009d0b40 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0b45u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9d0b40u; recomp_jump(c, 0x9d0b45u); return;
}
__attribute__((noinline)) void fn_009d0b45(X86 *RECOMP_CTX c) {
    wr32(0xb4b14cu, (uint32_t)(c->r[0]));  /* 009d0b45 MOV dword ptr [0xb4b14c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d0b4a RET */
}
__attribute__((noinline)) void fn_009d0b50(X86 *RECOMP_CTX c) {
    {   /* 009d0b50 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0b55u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9d0b50u; recomp_jump(c, 0x9d0b55u); return;
}
__attribute__((noinline)) void fn_009d0b55(X86 *RECOMP_CTX c) {
    wr32(0xb4b188u, (uint32_t)(c->r[0]));  /* 009d0b55 MOV dword ptr [0xb4b188],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d0b5a RET */
}
__attribute__((noinline)) void fn_009d0b60(X86 *RECOMP_CTX c) {
    {   /* 009d0b60 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0b65u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9d0b60u; recomp_jump(c, 0x9d0b65u); return;
}
__attribute__((noinline)) void fn_009d0b65(X86 *RECOMP_CTX c) {
    wr32(0xb4b144u, (uint32_t)(c->r[0]));  /* 009d0b65 MOV dword ptr [0xb4b144],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d0b6a RET */
}
__attribute__((noinline)) void fn_009d0b70(X86 *RECOMP_CTX c) {
    {   /* 009d0b70 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0b75u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9d0b70u; recomp_jump(c, 0x9d0b75u); return;
}
__attribute__((noinline)) void fn_009d0b75(X86 *RECOMP_CTX c) {
    wr32(0xb4b160u, (uint32_t)(c->r[0]));  /* 009d0b75 MOV dword ptr [0xb4b160],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d0b7a RET */
}
__attribute__((noinline)) void fn_009d0b80(X86 *RECOMP_CTX c) {
    {   /* 009d0b80 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0b85u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9d0b80u; recomp_jump(c, 0x9d0b85u); return;
}
__attribute__((noinline)) void fn_009d0b85(X86 *RECOMP_CTX c) {
    wr32(0xb4b170u, (uint32_t)(c->r[0]));  /* 009d0b85 MOV dword ptr [0xb4b170],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d0b8a RET */
}
__attribute__((noinline)) void fn_009d0b90(X86 *RECOMP_CTX c) {
    {   /* 009d0b90 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0b95u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9d0b90u; recomp_jump(c, 0x9d0b95u); return;
}
__attribute__((noinline)) void fn_009d0b95(X86 *RECOMP_CTX c) {
    wr32(0xb4b16cu, (uint32_t)(c->r[0]));  /* 009d0b95 MOV dword ptr [0xb4b16c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d0b9a RET */
}
__attribute__((noinline)) void fn_009d0ba0(X86 *RECOMP_CTX c) {
    {   /* 009d0ba0 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0ba5u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9d0ba0u; recomp_jump(c, 0x9d0ba5u); return;
}
__attribute__((noinline)) void fn_009d0ba5(X86 *RECOMP_CTX c) {
    wr32(0xb4b174u, (uint32_t)(c->r[0]));  /* 009d0ba5 MOV dword ptr [0xb4b174],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d0baa RET */
}
__attribute__((noinline)) void fn_009d0bb0(X86 *RECOMP_CTX c) {
    {   /* 009d0bb0 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0bb5u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9d0bb0u; recomp_jump(c, 0x9d0bb5u); return;
}
__attribute__((noinline)) void fn_009d0bb5(X86 *RECOMP_CTX c) {
    wr32(0xb4b168u, (uint32_t)(c->r[0]));  /* 009d0bb5 MOV dword ptr [0xb4b168],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d0bba RET */
}
__attribute__((noinline)) void fn_009d0bc0(X86 *RECOMP_CTX c) {
    {   /* 009d0bc0 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0bc5u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9d0bc0u; recomp_jump(c, 0x9d0bc5u); return;
}
__attribute__((noinline)) void fn_009d0bc5(X86 *RECOMP_CTX c) {
    wr32(0xb4b154u, (uint32_t)(c->r[0]));  /* 009d0bc5 MOV dword ptr [0xb4b154],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d0bca RET */
}
__attribute__((noinline)) void fn_009d0bd0(X86 *RECOMP_CTX c) {
    {   /* 009d0bd0 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0bd5u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9d0bd0u; recomp_jump(c, 0x9d0bd5u); return;
}
__attribute__((noinline)) void fn_009d0bd5(X86 *RECOMP_CTX c) {
    wr32(0xb4b17cu, (uint32_t)(c->r[0]));  /* 009d0bd5 MOV dword ptr [0xb4b17c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d0bda RET */
}
__attribute__((noinline)) void fn_009d0be0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb4b184u;  /* 009d0be0 MOV ECX,0xb4b184 */
    c->eip = 0x9d0be5u; recomp_jump(c, 0x6f0c20u); return;  /* 009d0be5 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009d0bf0(X86 *RECOMP_CTX c) {
    {   /* 009d0bf0 PUSH 0xae7d38 */
        uint32_t v_ = 0xae7d38u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d0bf5 PUSH 0xa39804 */
        uint32_t v_ = 0xa39804u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4b134u;  /* 009d0bfa MOV ECX,0xb4b134 */
    {   /* 009d0bff CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0c04u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9d0bffu; recomp_jump(c, 0x9d0c04u); return;
}
__attribute__((noinline)) void fn_009d0c04(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d0c04 RET */
}
__attribute__((noinline)) void fn_009d0c10(X86 *RECOMP_CTX c) {
    {   /* 009d0c10 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0c15u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9d0c10u; recomp_jump(c, 0x9d0c15u); return;
}
__attribute__((noinline)) void fn_009d0c15(X86 *RECOMP_CTX c) {
    wr32(0xb4b1b4u, (uint32_t)(c->r[0]));  /* 009d0c15 MOV dword ptr [0xb4b1b4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d0c1a RET */
}
__attribute__((noinline)) void fn_009d0c20(X86 *RECOMP_CTX c) {
    {   /* 009d0c20 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0c25u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9d0c20u; recomp_jump(c, 0x9d0c25u); return;
}
__attribute__((noinline)) void fn_009d0c25(X86 *RECOMP_CTX c) {
    wr32(0xb4b198u, (uint32_t)(c->r[0]));  /* 009d0c25 MOV dword ptr [0xb4b198],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d0c2a RET */
}
__attribute__((noinline)) void fn_009d0c30(X86 *RECOMP_CTX c) {
    {   /* 009d0c30 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0c35u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9d0c30u; recomp_jump(c, 0x9d0c35u); return;
}
__attribute__((noinline)) void fn_009d0c35(X86 *RECOMP_CTX c) {
    wr32(0xb4b1b0u, (uint32_t)(c->r[0]));  /* 009d0c35 MOV dword ptr [0xb4b1b0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d0c3a RET */
}
__attribute__((noinline)) void fn_009d0c40(X86 *RECOMP_CTX c) {
    {   /* 009d0c40 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0c45u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9d0c40u; recomp_jump(c, 0x9d0c45u); return;
}
__attribute__((noinline)) void fn_009d0c45(X86 *RECOMP_CTX c) {
    wr32(0xb4b1d8u, (uint32_t)(c->r[0]));  /* 009d0c45 MOV dword ptr [0xb4b1d8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d0c4a RET */
}
__attribute__((noinline)) void fn_009d0c50(X86 *RECOMP_CTX c) {
    {   /* 009d0c50 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0c55u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9d0c50u; recomp_jump(c, 0x9d0c55u); return;
}
__attribute__((noinline)) void fn_009d0c55(X86 *RECOMP_CTX c) {
    wr32(0xb4b1bcu, (uint32_t)(c->r[0]));  /* 009d0c55 MOV dword ptr [0xb4b1bc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d0c5a RET */
}
__attribute__((noinline)) void fn_009d0c60(X86 *RECOMP_CTX c) {
    {   /* 009d0c60 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0c65u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9d0c60u; recomp_jump(c, 0x9d0c65u); return;
}
__attribute__((noinline)) void fn_009d0c65(X86 *RECOMP_CTX c) {
    wr32(0xb4b194u, (uint32_t)(c->r[0]));  /* 009d0c65 MOV dword ptr [0xb4b194],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d0c6a RET */
}
__attribute__((noinline)) void fn_009d0c70(X86 *RECOMP_CTX c) {
    {   /* 009d0c70 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0c75u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9d0c70u; recomp_jump(c, 0x9d0c75u); return;
}
__attribute__((noinline)) void fn_009d0c75(X86 *RECOMP_CTX c) {
    wr32(0xb4b1ecu, (uint32_t)(c->r[0]));  /* 009d0c75 MOV dword ptr [0xb4b1ec],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d0c7a RET */
}
__attribute__((noinline)) void fn_009d0c80(X86 *RECOMP_CTX c) {
    {   /* 009d0c80 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0c85u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9d0c80u; recomp_jump(c, 0x9d0c85u); return;
}
__attribute__((noinline)) void fn_009d0c85(X86 *RECOMP_CTX c) {
    wr32(0xb4b1a0u, (uint32_t)(c->r[0]));  /* 009d0c85 MOV dword ptr [0xb4b1a0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d0c8a RET */
}
__attribute__((noinline)) void fn_009d0c90(X86 *RECOMP_CTX c) {
    {   /* 009d0c90 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0c95u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9d0c90u; recomp_jump(c, 0x9d0c95u); return;
}
__attribute__((noinline)) void fn_009d0c95(X86 *RECOMP_CTX c) {
    wr32(0xb4b1a8u, (uint32_t)(c->r[0]));  /* 009d0c95 MOV dword ptr [0xb4b1a8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d0c9a RET */
}
__attribute__((noinline)) void fn_009d0ca0(X86 *RECOMP_CTX c) {
    {   /* 009d0ca0 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0ca5u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9d0ca0u; recomp_jump(c, 0x9d0ca5u); return;
}
__attribute__((noinline)) void fn_009d0ca5(X86 *RECOMP_CTX c) {
    wr32(0xb4b1f0u, (uint32_t)(c->r[0]));  /* 009d0ca5 MOV dword ptr [0xb4b1f0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d0caa RET */
}
__attribute__((noinline)) void fn_009d0cb0(X86 *RECOMP_CTX c) {
    {   /* 009d0cb0 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0cb5u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9d0cb0u; recomp_jump(c, 0x9d0cb5u); return;
}
__attribute__((noinline)) void fn_009d0cb5(X86 *RECOMP_CTX c) {
    wr32(0xb4b1d0u, (uint32_t)(c->r[0]));  /* 009d0cb5 MOV dword ptr [0xb4b1d0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d0cba RET */
}
__attribute__((noinline)) void fn_009d0cc0(X86 *RECOMP_CTX c) {
    {   /* 009d0cc0 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0cc5u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9d0cc0u; recomp_jump(c, 0x9d0cc5u); return;
}
__attribute__((noinline)) void fn_009d0cc5(X86 *RECOMP_CTX c) {
    wr32(0xb4b1a4u, (uint32_t)(c->r[0]));  /* 009d0cc5 MOV dword ptr [0xb4b1a4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d0cca RET */
}
__attribute__((noinline)) void fn_009d0cd0(X86 *RECOMP_CTX c) {
    {   /* 009d0cd0 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0cd5u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9d0cd0u; recomp_jump(c, 0x9d0cd5u); return;
}
__attribute__((noinline)) void fn_009d0cd5(X86 *RECOMP_CTX c) {
    wr32(0xb4b1e8u, (uint32_t)(c->r[0]));  /* 009d0cd5 MOV dword ptr [0xb4b1e8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d0cda RET */
}
__attribute__((noinline)) void fn_009d0ce0(X86 *RECOMP_CTX c) {
    {   /* 009d0ce0 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0ce5u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9d0ce0u; recomp_jump(c, 0x9d0ce5u); return;
}
__attribute__((noinline)) void fn_009d0ce5(X86 *RECOMP_CTX c) {
    wr32(0xb4b19cu, (uint32_t)(c->r[0]));  /* 009d0ce5 MOV dword ptr [0xb4b19c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d0cea RET */
}
__attribute__((noinline)) void fn_009d0cf0(X86 *RECOMP_CTX c) {
    {   /* 009d0cf0 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0cf5u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9d0cf0u; recomp_jump(c, 0x9d0cf5u); return;
}
__attribute__((noinline)) void fn_009d0cf5(X86 *RECOMP_CTX c) {
    wr32(0xb4b1b8u, (uint32_t)(c->r[0]));  /* 009d0cf5 MOV dword ptr [0xb4b1b8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d0cfa RET */
}
__attribute__((noinline)) void fn_009d0d00(X86 *RECOMP_CTX c) {
    {   /* 009d0d00 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0d05u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9d0d00u; recomp_jump(c, 0x9d0d05u); return;
}
__attribute__((noinline)) void fn_009d0d05(X86 *RECOMP_CTX c) {
    wr32(0xb4b1c8u, (uint32_t)(c->r[0]));  /* 009d0d05 MOV dword ptr [0xb4b1c8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d0d0a RET */
}
__attribute__((noinline)) void fn_009d0d10(X86 *RECOMP_CTX c) {
    {   /* 009d0d10 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0d15u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9d0d10u; recomp_jump(c, 0x9d0d15u); return;
}
__attribute__((noinline)) void fn_009d0d15(X86 *RECOMP_CTX c) {
    wr32(0xb4b1c4u, (uint32_t)(c->r[0]));  /* 009d0d15 MOV dword ptr [0xb4b1c4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d0d1a RET */
}
__attribute__((noinline)) void fn_009d0d20(X86 *RECOMP_CTX c) {
    {   /* 009d0d20 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0d25u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9d0d20u; recomp_jump(c, 0x9d0d25u); return;
}
__attribute__((noinline)) void fn_009d0d25(X86 *RECOMP_CTX c) {
    wr32(0xb4b1ccu, (uint32_t)(c->r[0]));  /* 009d0d25 MOV dword ptr [0xb4b1cc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d0d2a RET */
}
__attribute__((noinline)) void fn_009d0d30(X86 *RECOMP_CTX c) {
    {   /* 009d0d30 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0d35u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9d0d30u; recomp_jump(c, 0x9d0d35u); return;
}
__attribute__((noinline)) void fn_009d0d35(X86 *RECOMP_CTX c) {
    wr32(0xb4b1c0u, (uint32_t)(c->r[0]));  /* 009d0d35 MOV dword ptr [0xb4b1c0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d0d3a RET */
}
__attribute__((noinline)) void fn_009d0d40(X86 *RECOMP_CTX c) {
    {   /* 009d0d40 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0d45u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9d0d40u; recomp_jump(c, 0x9d0d45u); return;
}
__attribute__((noinline)) void fn_009d0d45(X86 *RECOMP_CTX c) {
    wr32(0xb4b1acu, (uint32_t)(c->r[0]));  /* 009d0d45 MOV dword ptr [0xb4b1ac],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d0d4a RET */
}
__attribute__((noinline)) void fn_009d0d50(X86 *RECOMP_CTX c) {
    {   /* 009d0d50 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0d55u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9d0d50u; recomp_jump(c, 0x9d0d55u); return;
}
__attribute__((noinline)) void fn_009d0d55(X86 *RECOMP_CTX c) {
    wr32(0xb4b1d4u, (uint32_t)(c->r[0]));  /* 009d0d55 MOV dword ptr [0xb4b1d4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d0d5a RET */
}
__attribute__((noinline)) void fn_009d0d60(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb4b1dcu;  /* 009d0d60 MOV ECX,0xb4b1dc */
    c->eip = 0x9d0d65u; recomp_jump(c, 0x6f0c20u); return;  /* 009d0d65 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009d0d70(X86 *RECOMP_CTX c) {
    {   /* 009d0d70 PUSH 0xb4d140 */
        uint32_t v_ = 0xb4d140u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d0d75 PUSH 0xa39850 */
        uint32_t v_ = 0xa39850u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4b1e0u;  /* 009d0d7a MOV ECX,0xb4b1e0 */
    {   /* 009d0d7f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0d84u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9d0d7fu; recomp_jump(c, 0x9d0d84u); return;
}
__attribute__((noinline)) void fn_009d0d84(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d0d84 RET */
}
__attribute__((noinline)) void fn_009d0d90(X86 *RECOMP_CTX c) {
    {   /* 009d0d90 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0d95u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9d0d90u; recomp_jump(c, 0x9d0d95u); return;
}
__attribute__((noinline)) void fn_009d0d95(X86 *RECOMP_CTX c) {
    wr32(0xb4b214u, (uint32_t)(c->r[0]));  /* 009d0d95 MOV dword ptr [0xb4b214],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d0d9a RET */
}
__attribute__((noinline)) void fn_009d0da0(X86 *RECOMP_CTX c) {
    {   /* 009d0da0 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0da5u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9d0da0u; recomp_jump(c, 0x9d0da5u); return;
}
__attribute__((noinline)) void fn_009d0da5(X86 *RECOMP_CTX c) {
    wr32(0xb4b1f8u, (uint32_t)(c->r[0]));  /* 009d0da5 MOV dword ptr [0xb4b1f8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d0daa RET */
}
__attribute__((noinline)) void fn_009d0db0(X86 *RECOMP_CTX c) {
    {   /* 009d0db0 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0db5u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9d0db0u; recomp_jump(c, 0x9d0db5u); return;
}
__attribute__((noinline)) void fn_009d0db5(X86 *RECOMP_CTX c) {
    wr32(0xb4b210u, (uint32_t)(c->r[0]));  /* 009d0db5 MOV dword ptr [0xb4b210],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d0dba RET */
}
__attribute__((noinline)) void fn_009d0dc0(X86 *RECOMP_CTX c) {
    {   /* 009d0dc0 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0dc5u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9d0dc0u; recomp_jump(c, 0x9d0dc5u); return;
}
__attribute__((noinline)) void fn_009d0dc5(X86 *RECOMP_CTX c) {
    wr32(0xb4b240u, (uint32_t)(c->r[0]));  /* 009d0dc5 MOV dword ptr [0xb4b240],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d0dca RET */
}
__attribute__((noinline)) void fn_009d0dd0(X86 *RECOMP_CTX c) {
    {   /* 009d0dd0 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0dd5u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9d0dd0u; recomp_jump(c, 0x9d0dd5u); return;
}
__attribute__((noinline)) void fn_009d0dd5(X86 *RECOMP_CTX c) {
    wr32(0xb4b21cu, (uint32_t)(c->r[0]));  /* 009d0dd5 MOV dword ptr [0xb4b21c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d0dda RET */
}
__attribute__((noinline)) void fn_009d0de0(X86 *RECOMP_CTX c) {
    {   /* 009d0de0 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0de5u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9d0de0u; recomp_jump(c, 0x9d0de5u); return;
}
__attribute__((noinline)) void fn_009d0de5(X86 *RECOMP_CTX c) {
    wr32(0xb4b1f4u, (uint32_t)(c->r[0]));  /* 009d0de5 MOV dword ptr [0xb4b1f4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d0dea RET */
}
__attribute__((noinline)) void fn_009d0df0(X86 *RECOMP_CTX c) {
    {   /* 009d0df0 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0df5u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9d0df0u; recomp_jump(c, 0x9d0df5u); return;
}
__attribute__((noinline)) void fn_009d0df5(X86 *RECOMP_CTX c) {
    wr32(0xb4b24cu, (uint32_t)(c->r[0]));  /* 009d0df5 MOV dword ptr [0xb4b24c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d0dfa RET */
}
__attribute__((noinline)) void fn_009d0e00(X86 *RECOMP_CTX c) {
    {   /* 009d0e00 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0e05u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9d0e00u; recomp_jump(c, 0x9d0e05u); return;
}
__attribute__((noinline)) void fn_009d0e05(X86 *RECOMP_CTX c) {
    wr32(0xb4b200u, (uint32_t)(c->r[0]));  /* 009d0e05 MOV dword ptr [0xb4b200],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d0e0a RET */
}
__attribute__((noinline)) void fn_009d0e10(X86 *RECOMP_CTX c) {
    {   /* 009d0e10 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0e15u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9d0e10u; recomp_jump(c, 0x9d0e15u); return;
}
__attribute__((noinline)) void fn_009d0e15(X86 *RECOMP_CTX c) {
    wr32(0xb4b208u, (uint32_t)(c->r[0]));  /* 009d0e15 MOV dword ptr [0xb4b208],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d0e1a RET */
}
__attribute__((noinline)) void fn_009d0e20(X86 *RECOMP_CTX c) {
    {   /* 009d0e20 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0e25u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9d0e20u; recomp_jump(c, 0x9d0e25u); return;
}
__attribute__((noinline)) void fn_009d0e25(X86 *RECOMP_CTX c) {
    wr32(0xb4b250u, (uint32_t)(c->r[0]));  /* 009d0e25 MOV dword ptr [0xb4b250],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d0e2a RET */
}
__attribute__((noinline)) void fn_009d0e30(X86 *RECOMP_CTX c) {
    {   /* 009d0e30 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0e35u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9d0e30u; recomp_jump(c, 0x9d0e35u); return;
}
__attribute__((noinline)) void fn_009d0e35(X86 *RECOMP_CTX c) {
    wr32(0xb4b238u, (uint32_t)(c->r[0]));  /* 009d0e35 MOV dword ptr [0xb4b238],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d0e3a RET */
}
__attribute__((noinline)) void fn_009d0e40(X86 *RECOMP_CTX c) {
    {   /* 009d0e40 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0e45u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9d0e40u; recomp_jump(c, 0x9d0e45u); return;
}
__attribute__((noinline)) void fn_009d0e45(X86 *RECOMP_CTX c) {
    wr32(0xb4b204u, (uint32_t)(c->r[0]));  /* 009d0e45 MOV dword ptr [0xb4b204],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d0e4a RET */
}
__attribute__((noinline)) void fn_009d0e50(X86 *RECOMP_CTX c) {
    {   /* 009d0e50 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0e55u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9d0e50u; recomp_jump(c, 0x9d0e55u); return;
}
__attribute__((noinline)) void fn_009d0e55(X86 *RECOMP_CTX c) {
    wr32(0xb4b248u, (uint32_t)(c->r[0]));  /* 009d0e55 MOV dword ptr [0xb4b248],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d0e5a RET */
}
__attribute__((noinline)) void fn_009d0e60(X86 *RECOMP_CTX c) {
    {   /* 009d0e60 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0e65u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9d0e60u; recomp_jump(c, 0x9d0e65u); return;
}
__attribute__((noinline)) void fn_009d0e65(X86 *RECOMP_CTX c) {
    wr32(0xb4b1fcu, (uint32_t)(c->r[0]));  /* 009d0e65 MOV dword ptr [0xb4b1fc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d0e6a RET */
}
__attribute__((noinline)) void fn_009d0e70(X86 *RECOMP_CTX c) {
    {   /* 009d0e70 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0e75u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9d0e70u; recomp_jump(c, 0x9d0e75u); return;
}
__attribute__((noinline)) void fn_009d0e75(X86 *RECOMP_CTX c) {
    wr32(0xb4b218u, (uint32_t)(c->r[0]));  /* 009d0e75 MOV dword ptr [0xb4b218],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d0e7a RET */
}
__attribute__((noinline)) void fn_009d0e80(X86 *RECOMP_CTX c) {
    {   /* 009d0e80 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0e85u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9d0e80u; recomp_jump(c, 0x9d0e85u); return;
}
__attribute__((noinline)) void fn_009d0e85(X86 *RECOMP_CTX c) {
    wr32(0xb4b228u, (uint32_t)(c->r[0]));  /* 009d0e85 MOV dword ptr [0xb4b228],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d0e8a RET */
}
__attribute__((noinline)) void fn_009d0e90(X86 *RECOMP_CTX c) {
    {   /* 009d0e90 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0e95u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9d0e90u; recomp_jump(c, 0x9d0e95u); return;
}
__attribute__((noinline)) void fn_009d0e95(X86 *RECOMP_CTX c) {
    wr32(0xb4b224u, (uint32_t)(c->r[0]));  /* 009d0e95 MOV dword ptr [0xb4b224],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d0e9a RET */
}
__attribute__((noinline)) void fn_009d0ea0(X86 *RECOMP_CTX c) {
    {   /* 009d0ea0 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0ea5u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9d0ea0u; recomp_jump(c, 0x9d0ea5u); return;
}
__attribute__((noinline)) void fn_009d0ea5(X86 *RECOMP_CTX c) {
    wr32(0xb4b234u, (uint32_t)(c->r[0]));  /* 009d0ea5 MOV dword ptr [0xb4b234],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d0eaa RET */
}
__attribute__((noinline)) void fn_009d0eb0(X86 *RECOMP_CTX c) {
    {   /* 009d0eb0 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0eb5u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9d0eb0u; recomp_jump(c, 0x9d0eb5u); return;
}
__attribute__((noinline)) void fn_009d0eb5(X86 *RECOMP_CTX c) {
    wr32(0xb4b220u, (uint32_t)(c->r[0]));  /* 009d0eb5 MOV dword ptr [0xb4b220],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d0eba RET */
}
__attribute__((noinline)) void fn_009d0ec0(X86 *RECOMP_CTX c) {
    {   /* 009d0ec0 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0ec5u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9d0ec0u; recomp_jump(c, 0x9d0ec5u); return;
}
__attribute__((noinline)) void fn_009d0ec5(X86 *RECOMP_CTX c) {
    wr32(0xb4b20cu, (uint32_t)(c->r[0]));  /* 009d0ec5 MOV dword ptr [0xb4b20c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d0eca RET */
}
__attribute__((noinline)) void fn_009d0ed0(X86 *RECOMP_CTX c) {
    {   /* 009d0ed0 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0ed5u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9d0ed0u; recomp_jump(c, 0x9d0ed5u); return;
}
__attribute__((noinline)) void fn_009d0ed5(X86 *RECOMP_CTX c) {
    wr32(0xb4b23cu, (uint32_t)(c->r[0]));  /* 009d0ed5 MOV dword ptr [0xb4b23c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d0eda RET */
}
__attribute__((noinline)) void fn_009d0ee0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb4b244u;  /* 009d0ee0 MOV ECX,0xb4b244 */
    c->eip = 0x9d0ee5u; recomp_jump(c, 0x6f0c20u); return;  /* 009d0ee5 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009d0ef0(X86 *RECOMP_CTX c) {
    {   /* 009d0ef0 PUSH 0xb4d37c */
        uint32_t v_ = 0xb4d37cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d0ef5 PUSH 0xa39864 */
        uint32_t v_ = 0xa39864u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4b22cu;  /* 009d0efa MOV ECX,0xb4b22c */
    {   /* 009d0eff CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0f04u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9d0effu; recomp_jump(c, 0x9d0f04u); return;
}
__attribute__((noinline)) void fn_009d0f04(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d0f04 RET */
}
__attribute__((noinline)) void fn_009d0f10(X86 *RECOMP_CTX c) {
    {   /* 009d0f10 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0f15u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9d0f10u; recomp_jump(c, 0x9d0f15u); return;
}
__attribute__((noinline)) void fn_009d0f15(X86 *RECOMP_CTX c) {
    wr32(0xb4b27cu, (uint32_t)(c->r[0]));  /* 009d0f15 MOV dword ptr [0xb4b27c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d0f1a RET */
}
__attribute__((noinline)) void fn_009d0f20(X86 *RECOMP_CTX c) {
    {   /* 009d0f20 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0f25u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9d0f20u; recomp_jump(c, 0x9d0f25u); return;
}
__attribute__((noinline)) void fn_009d0f25(X86 *RECOMP_CTX c) {
    wr32(0xb4b260u, (uint32_t)(c->r[0]));  /* 009d0f25 MOV dword ptr [0xb4b260],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d0f2a RET */
}
__attribute__((noinline)) void fn_009d0f30(X86 *RECOMP_CTX c) {
    {   /* 009d0f30 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0f35u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9d0f30u; recomp_jump(c, 0x9d0f35u); return;
}
__attribute__((noinline)) void fn_009d0f35(X86 *RECOMP_CTX c) {
    wr32(0xb4b278u, (uint32_t)(c->r[0]));  /* 009d0f35 MOV dword ptr [0xb4b278],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d0f3a RET */
}
__attribute__((noinline)) void fn_009d0f40(X86 *RECOMP_CTX c) {
    {   /* 009d0f40 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0f45u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9d0f40u; recomp_jump(c, 0x9d0f45u); return;
}
__attribute__((noinline)) void fn_009d0f45(X86 *RECOMP_CTX c) {
    wr32(0xb4b2a0u, (uint32_t)(c->r[0]));  /* 009d0f45 MOV dword ptr [0xb4b2a0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d0f4a RET */
}
__attribute__((noinline)) void fn_009d0f50(X86 *RECOMP_CTX c) {
    {   /* 009d0f50 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0f55u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9d0f50u; recomp_jump(c, 0x9d0f55u); return;
}
__attribute__((noinline)) void fn_009d0f55(X86 *RECOMP_CTX c) {
    wr32(0xb4b284u, (uint32_t)(c->r[0]));  /* 009d0f55 MOV dword ptr [0xb4b284],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d0f5a RET */
}
__attribute__((noinline)) void fn_009d0f60(X86 *RECOMP_CTX c) {
    {   /* 009d0f60 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0f65u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9d0f60u; recomp_jump(c, 0x9d0f65u); return;
}
__attribute__((noinline)) void fn_009d0f65(X86 *RECOMP_CTX c) {
    wr32(0xb4b25cu, (uint32_t)(c->r[0]));  /* 009d0f65 MOV dword ptr [0xb4b25c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d0f6a RET */
}
__attribute__((noinline)) void fn_009d0f70(X86 *RECOMP_CTX c) {
    {   /* 009d0f70 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0f75u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9d0f70u; recomp_jump(c, 0x9d0f75u); return;
}
__attribute__((noinline)) void fn_009d0f75(X86 *RECOMP_CTX c) {
    wr32(0xb4b2acu, (uint32_t)(c->r[0]));  /* 009d0f75 MOV dword ptr [0xb4b2ac],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d0f7a RET */
}
__attribute__((noinline)) void fn_009d0f80(X86 *RECOMP_CTX c) {
    {   /* 009d0f80 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0f85u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9d0f80u; recomp_jump(c, 0x9d0f85u); return;
}
__attribute__((noinline)) void fn_009d0f85(X86 *RECOMP_CTX c) {
    wr32(0xb4b268u, (uint32_t)(c->r[0]));  /* 009d0f85 MOV dword ptr [0xb4b268],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d0f8a RET */
}
__attribute__((noinline)) void fn_009d0f90(X86 *RECOMP_CTX c) {
    {   /* 009d0f90 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0f95u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9d0f90u; recomp_jump(c, 0x9d0f95u); return;
}
__attribute__((noinline)) void fn_009d0f95(X86 *RECOMP_CTX c) {
    wr32(0xb4b270u, (uint32_t)(c->r[0]));  /* 009d0f95 MOV dword ptr [0xb4b270],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d0f9a RET */
}
__attribute__((noinline)) void fn_009d0fa0(X86 *RECOMP_CTX c) {
    {   /* 009d0fa0 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0fa5u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9d0fa0u; recomp_jump(c, 0x9d0fa5u); return;
}
__attribute__((noinline)) void fn_009d0fa5(X86 *RECOMP_CTX c) {
    wr32(0xb4b2b0u, (uint32_t)(c->r[0]));  /* 009d0fa5 MOV dword ptr [0xb4b2b0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d0faa RET */
}
__attribute__((noinline)) void fn_009d0fb0(X86 *RECOMP_CTX c) {
    {   /* 009d0fb0 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0fb5u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9d0fb0u; recomp_jump(c, 0x9d0fb5u); return;
}
__attribute__((noinline)) void fn_009d0fb5(X86 *RECOMP_CTX c) {
    wr32(0xb4b298u, (uint32_t)(c->r[0]));  /* 009d0fb5 MOV dword ptr [0xb4b298],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d0fba RET */
}
__attribute__((noinline)) void fn_009d0fc0(X86 *RECOMP_CTX c) {
    {   /* 009d0fc0 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0fc5u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9d0fc0u; recomp_jump(c, 0x9d0fc5u); return;
}
__attribute__((noinline)) void fn_009d0fc5(X86 *RECOMP_CTX c) {
    wr32(0xb4b26cu, (uint32_t)(c->r[0]));  /* 009d0fc5 MOV dword ptr [0xb4b26c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d0fca RET */
}
__attribute__((noinline)) void fn_009d0fd0(X86 *RECOMP_CTX c) {
    {   /* 009d0fd0 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0fd5u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9d0fd0u; recomp_jump(c, 0x9d0fd5u); return;
}
__attribute__((noinline)) void fn_009d0fd5(X86 *RECOMP_CTX c) {
    wr32(0xb4b2a8u, (uint32_t)(c->r[0]));  /* 009d0fd5 MOV dword ptr [0xb4b2a8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d0fda RET */
}
__attribute__((noinline)) void fn_009d0fe0(X86 *RECOMP_CTX c) {
    {   /* 009d0fe0 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0fe5u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9d0fe0u; recomp_jump(c, 0x9d0fe5u); return;
}
__attribute__((noinline)) void fn_009d0fe5(X86 *RECOMP_CTX c) {
    wr32(0xb4b264u, (uint32_t)(c->r[0]));  /* 009d0fe5 MOV dword ptr [0xb4b264],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d0fea RET */
}
__attribute__((noinline)) void fn_009d0ff0(X86 *RECOMP_CTX c) {
    {   /* 009d0ff0 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d0ff5u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9d0ff0u; recomp_jump(c, 0x9d0ff5u); return;
}
__attribute__((noinline)) void fn_009d0ff5(X86 *RECOMP_CTX c) {
    wr32(0xb4b280u, (uint32_t)(c->r[0]));  /* 009d0ff5 MOV dword ptr [0xb4b280],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d0ffa RET */
}
__attribute__((noinline)) void fn_009d1000(X86 *RECOMP_CTX c) {
    {   /* 009d1000 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d1005u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9d1000u; recomp_jump(c, 0x9d1005u); return;
}
__attribute__((noinline)) void fn_009d1005(X86 *RECOMP_CTX c) {
    wr32(0xb4b290u, (uint32_t)(c->r[0]));  /* 009d1005 MOV dword ptr [0xb4b290],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d100a RET */
}
__attribute__((noinline)) void fn_009d1010(X86 *RECOMP_CTX c) {
    {   /* 009d1010 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d1015u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9d1010u; recomp_jump(c, 0x9d1015u); return;
}
__attribute__((noinline)) void fn_009d1015(X86 *RECOMP_CTX c) {
    wr32(0xb4b28cu, (uint32_t)(c->r[0]));  /* 009d1015 MOV dword ptr [0xb4b28c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d101a RET */
}
__attribute__((noinline)) void fn_009d1020(X86 *RECOMP_CTX c) {
    {   /* 009d1020 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d1025u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9d1020u; recomp_jump(c, 0x9d1025u); return;
}
__attribute__((noinline)) void fn_009d1025(X86 *RECOMP_CTX c) {
    wr32(0xb4b294u, (uint32_t)(c->r[0]));  /* 009d1025 MOV dword ptr [0xb4b294],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d102a RET */
}
__attribute__((noinline)) void fn_009d1030(X86 *RECOMP_CTX c) {
    {   /* 009d1030 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d1035u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9d1030u; recomp_jump(c, 0x9d1035u); return;
}
__attribute__((noinline)) void fn_009d1035(X86 *RECOMP_CTX c) {
    wr32(0xb4b288u, (uint32_t)(c->r[0]));  /* 009d1035 MOV dword ptr [0xb4b288],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d103a RET */
}
__attribute__((noinline)) void fn_009d1040(X86 *RECOMP_CTX c) {
    {   /* 009d1040 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d1045u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9d1040u; recomp_jump(c, 0x9d1045u); return;
}
__attribute__((noinline)) void fn_009d1045(X86 *RECOMP_CTX c) {
    wr32(0xb4b274u, (uint32_t)(c->r[0]));  /* 009d1045 MOV dword ptr [0xb4b274],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d104a RET */
}
__attribute__((noinline)) void fn_009d1050(X86 *RECOMP_CTX c) {
    {   /* 009d1050 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d1055u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9d1050u; recomp_jump(c, 0x9d1055u); return;
}
__attribute__((noinline)) void fn_009d1055(X86 *RECOMP_CTX c) {
    wr32(0xb4b29cu, (uint32_t)(c->r[0]));  /* 009d1055 MOV dword ptr [0xb4b29c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d105a RET */
}
__attribute__((noinline)) void fn_009d1060(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb4b2a4u;  /* 009d1060 MOV ECX,0xb4b2a4 */
    c->eip = 0x9d1065u; recomp_jump(c, 0x6f0c20u); return;  /* 009d1065 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009d1070(X86 *RECOMP_CTX c) {
    {   /* 009d1070 PUSH 0xae7d38 */
        uint32_t v_ = 0xae7d38u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d1075 PUSH 0xa39880 */
        uint32_t v_ = 0xa39880u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4b254u;  /* 009d107a MOV ECX,0xb4b254 */
    {   /* 009d107f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d1084u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9d107fu; recomp_jump(c, 0x9d1084u); return;
}
__attribute__((noinline)) void fn_009d1084(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d1084 RET */
}
__attribute__((noinline)) void fn_009d1090(X86 *RECOMP_CTX c) {
    {   /* 009d1090 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d1095u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9d1090u; recomp_jump(c, 0x9d1095u); return;
}
__attribute__((noinline)) void fn_009d1095(X86 *RECOMP_CTX c) {
    wr32(0xb4b2d4u, (uint32_t)(c->r[0]));  /* 009d1095 MOV dword ptr [0xb4b2d4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d109a RET */
}
__attribute__((noinline)) void fn_009d10a0(X86 *RECOMP_CTX c) {
    {   /* 009d10a0 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d10a5u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9d10a0u; recomp_jump(c, 0x9d10a5u); return;
}
__attribute__((noinline)) void fn_009d10a5(X86 *RECOMP_CTX c) {
    wr32(0xb4b2b8u, (uint32_t)(c->r[0]));  /* 009d10a5 MOV dword ptr [0xb4b2b8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d10aa RET */
}
__attribute__((noinline)) void fn_009d10b0(X86 *RECOMP_CTX c) {
    {   /* 009d10b0 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d10b5u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9d10b0u; recomp_jump(c, 0x9d10b5u); return;
}
__attribute__((noinline)) void fn_009d10b5(X86 *RECOMP_CTX c) {
    wr32(0xb4b2d0u, (uint32_t)(c->r[0]));  /* 009d10b5 MOV dword ptr [0xb4b2d0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d10ba RET */
}
__attribute__((noinline)) void fn_009d10c0(X86 *RECOMP_CTX c) {
    {   /* 009d10c0 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d10c5u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9d10c0u; recomp_jump(c, 0x9d10c5u); return;
}
__attribute__((noinline)) void fn_009d10c5(X86 *RECOMP_CTX c) {
    wr32(0xb4b300u, (uint32_t)(c->r[0]));  /* 009d10c5 MOV dword ptr [0xb4b300],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d10ca RET */
}
__attribute__((noinline)) void fn_009d10d0(X86 *RECOMP_CTX c) {
    {   /* 009d10d0 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d10d5u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9d10d0u; recomp_jump(c, 0x9d10d5u); return;
}
__attribute__((noinline)) void fn_009d10d5(X86 *RECOMP_CTX c) {
    wr32(0xb4b2dcu, (uint32_t)(c->r[0]));  /* 009d10d5 MOV dword ptr [0xb4b2dc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d10da RET */
}
__attribute__((noinline)) void fn_009d10e0(X86 *RECOMP_CTX c) {
    {   /* 009d10e0 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d10e5u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9d10e0u; recomp_jump(c, 0x9d10e5u); return;
}
__attribute__((noinline)) void fn_009d10e5(X86 *RECOMP_CTX c) {
    wr32(0xb4b2b4u, (uint32_t)(c->r[0]));  /* 009d10e5 MOV dword ptr [0xb4b2b4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d10ea RET */
}
__attribute__((noinline)) void fn_009d10f0(X86 *RECOMP_CTX c) {
    {   /* 009d10f0 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d10f5u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9d10f0u; recomp_jump(c, 0x9d10f5u); return;
}
__attribute__((noinline)) void fn_009d10f5(X86 *RECOMP_CTX c) {
    wr32(0xb4b30cu, (uint32_t)(c->r[0]));  /* 009d10f5 MOV dword ptr [0xb4b30c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d10fa RET */
}
__attribute__((noinline)) void fn_009d1100(X86 *RECOMP_CTX c) {
    {   /* 009d1100 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d1105u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9d1100u; recomp_jump(c, 0x9d1105u); return;
}
__attribute__((noinline)) void fn_009d1105(X86 *RECOMP_CTX c) {
    wr32(0xb4b2c0u, (uint32_t)(c->r[0]));  /* 009d1105 MOV dword ptr [0xb4b2c0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d110a RET */
}
__attribute__((noinline)) void fn_009d1110(X86 *RECOMP_CTX c) {
    {   /* 009d1110 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d1115u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9d1110u; recomp_jump(c, 0x9d1115u); return;
}
__attribute__((noinline)) void fn_009d1115(X86 *RECOMP_CTX c) {
    wr32(0xb4b2c8u, (uint32_t)(c->r[0]));  /* 009d1115 MOV dword ptr [0xb4b2c8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d111a RET */
}
__attribute__((noinline)) void fn_009d1120(X86 *RECOMP_CTX c) {
    {   /* 009d1120 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d1125u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9d1120u; recomp_jump(c, 0x9d1125u); return;
}
__attribute__((noinline)) void fn_009d1125(X86 *RECOMP_CTX c) {
    wr32(0xb4b310u, (uint32_t)(c->r[0]));  /* 009d1125 MOV dword ptr [0xb4b310],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d112a RET */
}
__attribute__((noinline)) void fn_009d1130(X86 *RECOMP_CTX c) {
    {   /* 009d1130 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d1135u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9d1130u; recomp_jump(c, 0x9d1135u); return;
}
__attribute__((noinline)) void fn_009d1135(X86 *RECOMP_CTX c) {
    wr32(0xb4b2f8u, (uint32_t)(c->r[0]));  /* 009d1135 MOV dword ptr [0xb4b2f8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d113a RET */
}
__attribute__((noinline)) void fn_009d1140(X86 *RECOMP_CTX c) {
    {   /* 009d1140 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d1145u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9d1140u; recomp_jump(c, 0x9d1145u); return;
}
__attribute__((noinline)) void fn_009d1145(X86 *RECOMP_CTX c) {
    wr32(0xb4b2c4u, (uint32_t)(c->r[0]));  /* 009d1145 MOV dword ptr [0xb4b2c4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d114a RET */
}
__attribute__((noinline)) void fn_009d1150(X86 *RECOMP_CTX c) {
    {   /* 009d1150 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d1155u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9d1150u; recomp_jump(c, 0x9d1155u); return;
}
__attribute__((noinline)) void fn_009d1155(X86 *RECOMP_CTX c) {
    wr32(0xb4b308u, (uint32_t)(c->r[0]));  /* 009d1155 MOV dword ptr [0xb4b308],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d115a RET */
}
__attribute__((noinline)) void fn_009d1160(X86 *RECOMP_CTX c) {
    {   /* 009d1160 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d1165u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9d1160u; recomp_jump(c, 0x9d1165u); return;
}
__attribute__((noinline)) void fn_009d1165(X86 *RECOMP_CTX c) {
    wr32(0xb4b2bcu, (uint32_t)(c->r[0]));  /* 009d1165 MOV dword ptr [0xb4b2bc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d116a RET */
}
__attribute__((noinline)) void fn_009d1170(X86 *RECOMP_CTX c) {
    {   /* 009d1170 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d1175u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9d1170u; recomp_jump(c, 0x9d1175u); return;
}
__attribute__((noinline)) void fn_009d1175(X86 *RECOMP_CTX c) {
    wr32(0xb4b2d8u, (uint32_t)(c->r[0]));  /* 009d1175 MOV dword ptr [0xb4b2d8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d117a RET */
}
__attribute__((noinline)) void fn_009d1180(X86 *RECOMP_CTX c) {
    {   /* 009d1180 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d1185u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9d1180u; recomp_jump(c, 0x9d1185u); return;
}
__attribute__((noinline)) void fn_009d1185(X86 *RECOMP_CTX c) {
    wr32(0xb4b2e8u, (uint32_t)(c->r[0]));  /* 009d1185 MOV dword ptr [0xb4b2e8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d118a RET */
}
__attribute__((noinline)) void fn_009d1190(X86 *RECOMP_CTX c) {
    {   /* 009d1190 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d1195u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9d1190u; recomp_jump(c, 0x9d1195u); return;
}
__attribute__((noinline)) void fn_009d1195(X86 *RECOMP_CTX c) {
    wr32(0xb4b2e4u, (uint32_t)(c->r[0]));  /* 009d1195 MOV dword ptr [0xb4b2e4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d119a RET */
}
__attribute__((noinline)) void fn_009d11a0(X86 *RECOMP_CTX c) {
    {   /* 009d11a0 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d11a5u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9d11a0u; recomp_jump(c, 0x9d11a5u); return;
}
__attribute__((noinline)) void fn_009d11a5(X86 *RECOMP_CTX c) {
    wr32(0xb4b2f4u, (uint32_t)(c->r[0]));  /* 009d11a5 MOV dword ptr [0xb4b2f4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d11aa RET */
}
__attribute__((noinline)) void fn_009d11b0(X86 *RECOMP_CTX c) {
    {   /* 009d11b0 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d11b5u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9d11b0u; recomp_jump(c, 0x9d11b5u); return;
}
__attribute__((noinline)) void fn_009d11b5(X86 *RECOMP_CTX c) {
    wr32(0xb4b2e0u, (uint32_t)(c->r[0]));  /* 009d11b5 MOV dword ptr [0xb4b2e0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d11ba RET */
}
__attribute__((noinline)) void fn_009d11c0(X86 *RECOMP_CTX c) {
    {   /* 009d11c0 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d11c5u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9d11c0u; recomp_jump(c, 0x9d11c5u); return;
}
__attribute__((noinline)) void fn_009d11c5(X86 *RECOMP_CTX c) {
    wr32(0xb4b2ccu, (uint32_t)(c->r[0]));  /* 009d11c5 MOV dword ptr [0xb4b2cc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d11ca RET */
}
__attribute__((noinline)) void fn_009d11d0(X86 *RECOMP_CTX c) {
    {   /* 009d11d0 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d11d5u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9d11d0u; recomp_jump(c, 0x9d11d5u); return;
}
__attribute__((noinline)) void fn_009d11d5(X86 *RECOMP_CTX c) {
    wr32(0xb4b2fcu, (uint32_t)(c->r[0]));  /* 009d11d5 MOV dword ptr [0xb4b2fc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d11da RET */
}
__attribute__((noinline)) void fn_009d11e0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb4b304u;  /* 009d11e0 MOV ECX,0xb4b304 */
    c->eip = 0x9d11e5u; recomp_jump(c, 0x6f0c20u); return;  /* 009d11e5 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009d11f0(X86 *RECOMP_CTX c) {
    {   /* 009d11f0 PUSH 0xb4d3ec */
        uint32_t v_ = 0xb4d3ecu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d11f5 PUSH 0xa3988c */
        uint32_t v_ = 0xa3988cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4b2ecu;  /* 009d11fa MOV ECX,0xb4b2ec */
    {   /* 009d11ff CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d1204u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9d11ffu; recomp_jump(c, 0x9d1204u); return;
}
__attribute__((noinline)) void fn_009d1204(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d1204 RET */
}
__attribute__((noinline)) void fn_009d1210(X86 *RECOMP_CTX c) {
    {   /* 009d1210 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d1215u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9d1210u; recomp_jump(c, 0x9d1215u); return;
}
__attribute__((noinline)) void fn_009d1215(X86 *RECOMP_CTX c) {
    wr32(0xb4b33cu, (uint32_t)(c->r[0]));  /* 009d1215 MOV dword ptr [0xb4b33c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d121a RET */
}
__attribute__((noinline)) void fn_009d1220(X86 *RECOMP_CTX c) {
    {   /* 009d1220 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d1225u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9d1220u; recomp_jump(c, 0x9d1225u); return;
}
__attribute__((noinline)) void fn_009d1225(X86 *RECOMP_CTX c) {
    wr32(0xb4b318u, (uint32_t)(c->r[0]));  /* 009d1225 MOV dword ptr [0xb4b318],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d122a RET */
}
__attribute__((noinline)) void fn_009d1230(X86 *RECOMP_CTX c) {
    {   /* 009d1230 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d1235u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9d1230u; recomp_jump(c, 0x9d1235u); return;
}
__attribute__((noinline)) void fn_009d1235(X86 *RECOMP_CTX c) {
    wr32(0xb4b330u, (uint32_t)(c->r[0]));  /* 009d1235 MOV dword ptr [0xb4b330],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d123a RET */
}
__attribute__((noinline)) void fn_009d1240(X86 *RECOMP_CTX c) {
    {   /* 009d1240 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d1245u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9d1240u; recomp_jump(c, 0x9d1245u); return;
}
__attribute__((noinline)) void fn_009d1245(X86 *RECOMP_CTX c) {
    wr32(0xb4b360u, (uint32_t)(c->r[0]));  /* 009d1245 MOV dword ptr [0xb4b360],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d124a RET */
}
__attribute__((noinline)) void fn_009d1250(X86 *RECOMP_CTX c) {
    {   /* 009d1250 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d1255u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9d1250u; recomp_jump(c, 0x9d1255u); return;
}
__attribute__((noinline)) void fn_009d1255(X86 *RECOMP_CTX c) {
    wr32(0xb4b344u, (uint32_t)(c->r[0]));  /* 009d1255 MOV dword ptr [0xb4b344],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d125a RET */
}
__attribute__((noinline)) void fn_009d1260(X86 *RECOMP_CTX c) {
    {   /* 009d1260 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d1265u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9d1260u; recomp_jump(c, 0x9d1265u); return;
}
__attribute__((noinline)) void fn_009d1265(X86 *RECOMP_CTX c) {
    wr32(0xb4b314u, (uint32_t)(c->r[0]));  /* 009d1265 MOV dword ptr [0xb4b314],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d126a RET */
}
__attribute__((noinline)) void fn_009d1270(X86 *RECOMP_CTX c) {
    {   /* 009d1270 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d1275u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9d1270u; recomp_jump(c, 0x9d1275u); return;
}
__attribute__((noinline)) void fn_009d1275(X86 *RECOMP_CTX c) {
    wr32(0xb4b36cu, (uint32_t)(c->r[0]));  /* 009d1275 MOV dword ptr [0xb4b36c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d127a RET */
}
__attribute__((noinline)) void fn_009d1280(X86 *RECOMP_CTX c) {
    {   /* 009d1280 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d1285u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9d1280u; recomp_jump(c, 0x9d1285u); return;
}
__attribute__((noinline)) void fn_009d1285(X86 *RECOMP_CTX c) {
    wr32(0xb4b320u, (uint32_t)(c->r[0]));  /* 009d1285 MOV dword ptr [0xb4b320],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d128a RET */
}
__attribute__((noinline)) void fn_009d1290(X86 *RECOMP_CTX c) {
    {   /* 009d1290 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d1295u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9d1290u; recomp_jump(c, 0x9d1295u); return;
}
__attribute__((noinline)) void fn_009d1295(X86 *RECOMP_CTX c) {
    wr32(0xb4b328u, (uint32_t)(c->r[0]));  /* 009d1295 MOV dword ptr [0xb4b328],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d129a RET */
}
__attribute__((noinline)) void fn_009d12a0(X86 *RECOMP_CTX c) {
    {   /* 009d12a0 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d12a5u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9d12a0u; recomp_jump(c, 0x9d12a5u); return;
}
__attribute__((noinline)) void fn_009d12a5(X86 *RECOMP_CTX c) {
    wr32(0xb4b370u, (uint32_t)(c->r[0]));  /* 009d12a5 MOV dword ptr [0xb4b370],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d12aa RET */
}
__attribute__((noinline)) void fn_009d12b0(X86 *RECOMP_CTX c) {
    {   /* 009d12b0 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d12b5u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9d12b0u; recomp_jump(c, 0x9d12b5u); return;
}
__attribute__((noinline)) void fn_009d12b5(X86 *RECOMP_CTX c) {
    wr32(0xb4b358u, (uint32_t)(c->r[0]));  /* 009d12b5 MOV dword ptr [0xb4b358],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d12ba RET */
}
__attribute__((noinline)) void fn_009d12c0(X86 *RECOMP_CTX c) {
    {   /* 009d12c0 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d12c5u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9d12c0u; recomp_jump(c, 0x9d12c5u); return;
}
__attribute__((noinline)) void fn_009d12c5(X86 *RECOMP_CTX c) {
    wr32(0xb4b324u, (uint32_t)(c->r[0]));  /* 009d12c5 MOV dword ptr [0xb4b324],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d12ca RET */
}
__attribute__((noinline)) void fn_009d12d0(X86 *RECOMP_CTX c) {
    {   /* 009d12d0 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d12d5u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9d12d0u; recomp_jump(c, 0x9d12d5u); return;
}
__attribute__((noinline)) void fn_009d12d5(X86 *RECOMP_CTX c) {
    wr32(0xb4b368u, (uint32_t)(c->r[0]));  /* 009d12d5 MOV dword ptr [0xb4b368],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d12da RET */
}
__attribute__((noinline)) void fn_009d12e0(X86 *RECOMP_CTX c) {
    {   /* 009d12e0 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d12e5u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9d12e0u; recomp_jump(c, 0x9d12e5u); return;
}
__attribute__((noinline)) void fn_009d12e5(X86 *RECOMP_CTX c) {
    wr32(0xb4b31cu, (uint32_t)(c->r[0]));  /* 009d12e5 MOV dword ptr [0xb4b31c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d12ea RET */
}
__attribute__((noinline)) void fn_009d12f0(X86 *RECOMP_CTX c) {
    {   /* 009d12f0 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d12f5u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9d12f0u; recomp_jump(c, 0x9d12f5u); return;
}
__attribute__((noinline)) void fn_009d12f5(X86 *RECOMP_CTX c) {
    wr32(0xb4b340u, (uint32_t)(c->r[0]));  /* 009d12f5 MOV dword ptr [0xb4b340],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d12fa RET */
}
__attribute__((noinline)) void fn_009d1300(X86 *RECOMP_CTX c) {
    {   /* 009d1300 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d1305u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9d1300u; recomp_jump(c, 0x9d1305u); return;
}
__attribute__((noinline)) void fn_009d1305(X86 *RECOMP_CTX c) {
    wr32(0xb4b350u, (uint32_t)(c->r[0]));  /* 009d1305 MOV dword ptr [0xb4b350],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d130a RET */
}
__attribute__((noinline)) void fn_009d1310(X86 *RECOMP_CTX c) {
    {   /* 009d1310 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d1315u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9d1310u; recomp_jump(c, 0x9d1315u); return;
}
__attribute__((noinline)) void fn_009d1315(X86 *RECOMP_CTX c) {
    wr32(0xb4b34cu, (uint32_t)(c->r[0]));  /* 009d1315 MOV dword ptr [0xb4b34c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d131a RET */
}
__attribute__((noinline)) void fn_009d1320(X86 *RECOMP_CTX c) {
    {   /* 009d1320 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d1325u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9d1320u; recomp_jump(c, 0x9d1325u); return;
}
__attribute__((noinline)) void fn_009d1325(X86 *RECOMP_CTX c) {
    wr32(0xb4b354u, (uint32_t)(c->r[0]));  /* 009d1325 MOV dword ptr [0xb4b354],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d132a RET */
}
__attribute__((noinline)) void fn_009d1330(X86 *RECOMP_CTX c) {
    {   /* 009d1330 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d1335u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9d1330u; recomp_jump(c, 0x9d1335u); return;
}
__attribute__((noinline)) void fn_009d1335(X86 *RECOMP_CTX c) {
    wr32(0xb4b348u, (uint32_t)(c->r[0]));  /* 009d1335 MOV dword ptr [0xb4b348],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d133a RET */
}
__attribute__((noinline)) void fn_009d1340(X86 *RECOMP_CTX c) {
    {   /* 009d1340 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d1345u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9d1340u; recomp_jump(c, 0x9d1345u); return;
}
__attribute__((noinline)) void fn_009d1345(X86 *RECOMP_CTX c) {
    wr32(0xb4b32cu, (uint32_t)(c->r[0]));  /* 009d1345 MOV dword ptr [0xb4b32c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d134a RET */
}
__attribute__((noinline)) void fn_009d1350(X86 *RECOMP_CTX c) {
    {   /* 009d1350 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d1355u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9d1350u; recomp_jump(c, 0x9d1355u); return;
}
__attribute__((noinline)) void fn_009d1355(X86 *RECOMP_CTX c) {
    wr32(0xb4b35cu, (uint32_t)(c->r[0]));  /* 009d1355 MOV dword ptr [0xb4b35c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d135a RET */
}
__attribute__((noinline)) void fn_009d1360(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb4b364u;  /* 009d1360 MOV ECX,0xb4b364 */
    c->eip = 0x9d1365u; recomp_jump(c, 0x6f0c20u); return;  /* 009d1365 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009d1370(X86 *RECOMP_CTX c) {
    {   /* 009d1370 PUSH 0xb4d3ec */
        uint32_t v_ = 0xb4d3ecu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d1375 PUSH 0xa398ac */
        uint32_t v_ = 0xa398acu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4b334u;  /* 009d137a MOV ECX,0xb4b334 */
    {   /* 009d137f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d1384u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9d137fu; recomp_jump(c, 0x9d1384u); return;
}
__attribute__((noinline)) void fn_009d1384(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d1384 RET */
}
__attribute__((noinline)) void fn_009d1390(X86 *RECOMP_CTX c) {
    {   /* 009d1390 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d1395u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9d1390u; recomp_jump(c, 0x9d1395u); return;
}
__attribute__((noinline)) void fn_009d1395(X86 *RECOMP_CTX c) {
    wr32(0xb4b394u, (uint32_t)(c->r[0]));  /* 009d1395 MOV dword ptr [0xb4b394],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d139a RET */
}
__attribute__((noinline)) void fn_009d13a0(X86 *RECOMP_CTX c) {
    {   /* 009d13a0 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d13a5u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9d13a0u; recomp_jump(c, 0x9d13a5u); return;
}
__attribute__((noinline)) void fn_009d13a5(X86 *RECOMP_CTX c) {
    wr32(0xb4b378u, (uint32_t)(c->r[0]));  /* 009d13a5 MOV dword ptr [0xb4b378],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d13aa RET */
}
__attribute__((noinline)) void fn_009d13b0(X86 *RECOMP_CTX c) {
    {   /* 009d13b0 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d13b5u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9d13b0u; recomp_jump(c, 0x9d13b5u); return;
}
__attribute__((noinline)) void fn_009d13b5(X86 *RECOMP_CTX c) {
    wr32(0xb4b390u, (uint32_t)(c->r[0]));  /* 009d13b5 MOV dword ptr [0xb4b390],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d13ba RET */
}
__attribute__((noinline)) void fn_009d13c0(X86 *RECOMP_CTX c) {
    {   /* 009d13c0 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d13c5u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9d13c0u; recomp_jump(c, 0x9d13c5u); return;
}
__attribute__((noinline)) void fn_009d13c5(X86 *RECOMP_CTX c) {
    wr32(0xb4b3c0u, (uint32_t)(c->r[0]));  /* 009d13c5 MOV dword ptr [0xb4b3c0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d13ca RET */
}
__attribute__((noinline)) void fn_009d13d0(X86 *RECOMP_CTX c) {
    {   /* 009d13d0 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d13d5u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9d13d0u; recomp_jump(c, 0x9d13d5u); return;
}
__attribute__((noinline)) void fn_009d13d5(X86 *RECOMP_CTX c) {
    wr32(0xb4b39cu, (uint32_t)(c->r[0]));  /* 009d13d5 MOV dword ptr [0xb4b39c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d13da RET */
}
__attribute__((noinline)) void fn_009d13e0(X86 *RECOMP_CTX c) {
    {   /* 009d13e0 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d13e5u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9d13e0u; recomp_jump(c, 0x9d13e5u); return;
}
__attribute__((noinline)) void fn_009d13e5(X86 *RECOMP_CTX c) {
    wr32(0xb4b374u, (uint32_t)(c->r[0]));  /* 009d13e5 MOV dword ptr [0xb4b374],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d13ea RET */
}
__attribute__((noinline)) void fn_009d13f0(X86 *RECOMP_CTX c) {
    {   /* 009d13f0 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d13f5u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9d13f0u; recomp_jump(c, 0x9d13f5u); return;
}
__attribute__((noinline)) void fn_009d13f5(X86 *RECOMP_CTX c) {
    wr32(0xb4b3ccu, (uint32_t)(c->r[0]));  /* 009d13f5 MOV dword ptr [0xb4b3cc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d13fa RET */
}
__attribute__((noinline)) void fn_009d1400(X86 *RECOMP_CTX c) {
    {   /* 009d1400 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d1405u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9d1400u; recomp_jump(c, 0x9d1405u); return;
}
__attribute__((noinline)) void fn_009d1405(X86 *RECOMP_CTX c) {
    wr32(0xb4b380u, (uint32_t)(c->r[0]));  /* 009d1405 MOV dword ptr [0xb4b380],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d140a RET */
}
__attribute__((noinline)) void fn_009d1410(X86 *RECOMP_CTX c) {
    {   /* 009d1410 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d1415u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9d1410u; recomp_jump(c, 0x9d1415u); return;
}
__attribute__((noinline)) void fn_009d1415(X86 *RECOMP_CTX c) {
    wr32(0xb4b388u, (uint32_t)(c->r[0]));  /* 009d1415 MOV dword ptr [0xb4b388],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d141a RET */
}
__attribute__((noinline)) void fn_009d1420(X86 *RECOMP_CTX c) {
    {   /* 009d1420 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d1425u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9d1420u; recomp_jump(c, 0x9d1425u); return;
}
__attribute__((noinline)) void fn_009d1425(X86 *RECOMP_CTX c) {
    wr32(0xb4b3d0u, (uint32_t)(c->r[0]));  /* 009d1425 MOV dword ptr [0xb4b3d0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d142a RET */
}
__attribute__((noinline)) void fn_009d1430(X86 *RECOMP_CTX c) {
    {   /* 009d1430 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d1435u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9d1430u; recomp_jump(c, 0x9d1435u); return;
}
__attribute__((noinline)) void fn_009d1435(X86 *RECOMP_CTX c) {
    wr32(0xb4b3b0u, (uint32_t)(c->r[0]));  /* 009d1435 MOV dword ptr [0xb4b3b0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d143a RET */
}
__attribute__((noinline)) void fn_009d1440(X86 *RECOMP_CTX c) {
    {   /* 009d1440 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d1445u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9d1440u; recomp_jump(c, 0x9d1445u); return;
}
__attribute__((noinline)) void fn_009d1445(X86 *RECOMP_CTX c) {
    wr32(0xb4b384u, (uint32_t)(c->r[0]));  /* 009d1445 MOV dword ptr [0xb4b384],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d144a RET */
}
__attribute__((noinline)) void fn_009d1450(X86 *RECOMP_CTX c) {
    {   /* 009d1450 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d1455u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9d1450u; recomp_jump(c, 0x9d1455u); return;
}
__attribute__((noinline)) void fn_009d1455(X86 *RECOMP_CTX c) {
    wr32(0xb4b3c8u, (uint32_t)(c->r[0]));  /* 009d1455 MOV dword ptr [0xb4b3c8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d145a RET */
}
__attribute__((noinline)) void fn_009d1460(X86 *RECOMP_CTX c) {
    {   /* 009d1460 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d1465u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9d1460u; recomp_jump(c, 0x9d1465u); return;
}
__attribute__((noinline)) void fn_009d1465(X86 *RECOMP_CTX c) {
    wr32(0xb4b37cu, (uint32_t)(c->r[0]));  /* 009d1465 MOV dword ptr [0xb4b37c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d146a RET */
}
__attribute__((noinline)) void fn_009d1470(X86 *RECOMP_CTX c) {
    {   /* 009d1470 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d1475u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9d1470u; recomp_jump(c, 0x9d1475u); return;
}
__attribute__((noinline)) void fn_009d1475(X86 *RECOMP_CTX c) {
    wr32(0xb4b398u, (uint32_t)(c->r[0]));  /* 009d1475 MOV dword ptr [0xb4b398],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d147a RET */
}
__attribute__((noinline)) void fn_009d1480(X86 *RECOMP_CTX c) {
    {   /* 009d1480 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d1485u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9d1480u; recomp_jump(c, 0x9d1485u); return;
}
__attribute__((noinline)) void fn_009d1485(X86 *RECOMP_CTX c) {
    wr32(0xb4b3a8u, (uint32_t)(c->r[0]));  /* 009d1485 MOV dword ptr [0xb4b3a8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d148a RET */
}
__attribute__((noinline)) void fn_009d1490(X86 *RECOMP_CTX c) {
    {   /* 009d1490 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d1495u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9d1490u; recomp_jump(c, 0x9d1495u); return;
}
__attribute__((noinline)) void fn_009d1495(X86 *RECOMP_CTX c) {
    wr32(0xb4b3a4u, (uint32_t)(c->r[0]));  /* 009d1495 MOV dword ptr [0xb4b3a4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d149a RET */
}
__attribute__((noinline)) void fn_009d14a0(X86 *RECOMP_CTX c) {
    {   /* 009d14a0 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d14a5u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9d14a0u; recomp_jump(c, 0x9d14a5u); return;
}
__attribute__((noinline)) void fn_009d14a5(X86 *RECOMP_CTX c) {
    wr32(0xb4b3acu, (uint32_t)(c->r[0]));  /* 009d14a5 MOV dword ptr [0xb4b3ac],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d14aa RET */
}
__attribute__((noinline)) void fn_009d14b0(X86 *RECOMP_CTX c) {
    {   /* 009d14b0 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d14b5u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9d14b0u; recomp_jump(c, 0x9d14b5u); return;
}
__attribute__((noinline)) void fn_009d14b5(X86 *RECOMP_CTX c) {
    wr32(0xb4b3a0u, (uint32_t)(c->r[0]));  /* 009d14b5 MOV dword ptr [0xb4b3a0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d14ba RET */
}
__attribute__((noinline)) void fn_009d14c0(X86 *RECOMP_CTX c) {
    {   /* 009d14c0 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d14c5u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9d14c0u; recomp_jump(c, 0x9d14c5u); return;
}
__attribute__((noinline)) void fn_009d14c5(X86 *RECOMP_CTX c) {
    wr32(0xb4b38cu, (uint32_t)(c->r[0]));  /* 009d14c5 MOV dword ptr [0xb4b38c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d14ca RET */
}
__attribute__((noinline)) void fn_009d14d0(X86 *RECOMP_CTX c) {
    {   /* 009d14d0 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d14d5u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9d14d0u; recomp_jump(c, 0x9d14d5u); return;
}
__attribute__((noinline)) void fn_009d14d5(X86 *RECOMP_CTX c) {
    wr32(0xb4b3bcu, (uint32_t)(c->r[0]));  /* 009d14d5 MOV dword ptr [0xb4b3bc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d14da RET */
}
__attribute__((noinline)) void fn_009d14e0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb4b3c4u;  /* 009d14e0 MOV ECX,0xb4b3c4 */
    c->eip = 0x9d14e5u; recomp_jump(c, 0x6f0c20u); return;  /* 009d14e5 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009d14f0(X86 *RECOMP_CTX c) {
    {   /* 009d14f0 PUSH 0xb4d3ec */
        uint32_t v_ = 0xb4d3ecu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d14f5 PUSH 0xa398c8 */
        uint32_t v_ = 0xa398c8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4b3b4u;  /* 009d14fa MOV ECX,0xb4b3b4 */
    {   /* 009d14ff CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d1504u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9d14ffu; recomp_jump(c, 0x9d1504u); return;
}
__attribute__((noinline)) void fn_009d1504(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d1504 RET */
}
__attribute__((noinline)) void fn_009d1510(X86 *RECOMP_CTX c) {
    {   /* 009d1510 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d1515u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9d1510u; recomp_jump(c, 0x9d1515u); return;
}
__attribute__((noinline)) void fn_009d1515(X86 *RECOMP_CTX c) {
    wr32(0xb4b3f4u, (uint32_t)(c->r[0]));  /* 009d1515 MOV dword ptr [0xb4b3f4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d151a RET */
}
__attribute__((noinline)) void fn_009d1520(X86 *RECOMP_CTX c) {
    {   /* 009d1520 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d1525u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9d1520u; recomp_jump(c, 0x9d1525u); return;
}
__attribute__((noinline)) void fn_009d1525(X86 *RECOMP_CTX c) {
    wr32(0xb4b3d8u, (uint32_t)(c->r[0]));  /* 009d1525 MOV dword ptr [0xb4b3d8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d152a RET */
}
__attribute__((noinline)) void fn_009d1530(X86 *RECOMP_CTX c) {
    {   /* 009d1530 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d1535u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9d1530u; recomp_jump(c, 0x9d1535u); return;
}
__attribute__((noinline)) void fn_009d1535(X86 *RECOMP_CTX c) {
    wr32(0xb4b3f0u, (uint32_t)(c->r[0]));  /* 009d1535 MOV dword ptr [0xb4b3f0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d153a RET */
}
__attribute__((noinline)) void fn_009d1540(X86 *RECOMP_CTX c) {
    {   /* 009d1540 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d1545u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9d1540u; recomp_jump(c, 0x9d1545u); return;
}
__attribute__((noinline)) void fn_009d1545(X86 *RECOMP_CTX c) {
    wr32(0xb4b420u, (uint32_t)(c->r[0]));  /* 009d1545 MOV dword ptr [0xb4b420],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d154a RET */
}
__attribute__((noinline)) void fn_009d1550(X86 *RECOMP_CTX c) {
    {   /* 009d1550 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d1555u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9d1550u; recomp_jump(c, 0x9d1555u); return;
}
__attribute__((noinline)) void fn_009d1555(X86 *RECOMP_CTX c) {
    wr32(0xb4b404u, (uint32_t)(c->r[0]));  /* 009d1555 MOV dword ptr [0xb4b404],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d155a RET */
}
__attribute__((noinline)) void fn_009d1560(X86 *RECOMP_CTX c) {
    {   /* 009d1560 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d1565u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9d1560u; recomp_jump(c, 0x9d1565u); return;
}
__attribute__((noinline)) void fn_009d1565(X86 *RECOMP_CTX c) {
    wr32(0xb4b3d4u, (uint32_t)(c->r[0]));  /* 009d1565 MOV dword ptr [0xb4b3d4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d156a RET */
}
__attribute__((noinline)) void fn_009d1570(X86 *RECOMP_CTX c) {
    {   /* 009d1570 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d1575u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9d1570u; recomp_jump(c, 0x9d1575u); return;
}
__attribute__((noinline)) void fn_009d1575(X86 *RECOMP_CTX c) {
    wr32(0xb4b42cu, (uint32_t)(c->r[0]));  /* 009d1575 MOV dword ptr [0xb4b42c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d157a RET */
}
__attribute__((noinline)) void fn_009d1580(X86 *RECOMP_CTX c) {
    {   /* 009d1580 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d1585u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9d1580u; recomp_jump(c, 0x9d1585u); return;
}
__attribute__((noinline)) void fn_009d1585(X86 *RECOMP_CTX c) {
    wr32(0xb4b3e0u, (uint32_t)(c->r[0]));  /* 009d1585 MOV dword ptr [0xb4b3e0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d158a RET */
}
__attribute__((noinline)) void fn_009d1590(X86 *RECOMP_CTX c) {
    {   /* 009d1590 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d1595u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9d1590u; recomp_jump(c, 0x9d1595u); return;
}
__attribute__((noinline)) void fn_009d1595(X86 *RECOMP_CTX c) {
    wr32(0xb4b3e8u, (uint32_t)(c->r[0]));  /* 009d1595 MOV dword ptr [0xb4b3e8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d159a RET */
}
__attribute__((noinline)) void fn_009d15a0(X86 *RECOMP_CTX c) {
    {   /* 009d15a0 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d15a5u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9d15a0u; recomp_jump(c, 0x9d15a5u); return;
}
__attribute__((noinline)) void fn_009d15a5(X86 *RECOMP_CTX c) {
    wr32(0xb4b430u, (uint32_t)(c->r[0]));  /* 009d15a5 MOV dword ptr [0xb4b430],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d15aa RET */
}
__attribute__((noinline)) void fn_009d15b0(X86 *RECOMP_CTX c) {
    {   /* 009d15b0 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d15b5u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9d15b0u; recomp_jump(c, 0x9d15b5u); return;
}
__attribute__((noinline)) void fn_009d15b5(X86 *RECOMP_CTX c) {
    wr32(0xb4b418u, (uint32_t)(c->r[0]));  /* 009d15b5 MOV dword ptr [0xb4b418],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d15ba RET */
}
__attribute__((noinline)) void fn_009d15c0(X86 *RECOMP_CTX c) {
    {   /* 009d15c0 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d15c5u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9d15c0u; recomp_jump(c, 0x9d15c5u); return;
}
__attribute__((noinline)) void fn_009d15c5(X86 *RECOMP_CTX c) {
    wr32(0xb4b3e4u, (uint32_t)(c->r[0]));  /* 009d15c5 MOV dword ptr [0xb4b3e4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d15ca RET */
}
__attribute__((noinline)) void fn_009d15d0(X86 *RECOMP_CTX c) {
    {   /* 009d15d0 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d15d5u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9d15d0u; recomp_jump(c, 0x9d15d5u); return;
}
__attribute__((noinline)) void fn_009d15d5(X86 *RECOMP_CTX c) {
    wr32(0xb4b428u, (uint32_t)(c->r[0]));  /* 009d15d5 MOV dword ptr [0xb4b428],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d15da RET */
}
__attribute__((noinline)) void fn_009d15e0(X86 *RECOMP_CTX c) {
    {   /* 009d15e0 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d15e5u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9d15e0u; recomp_jump(c, 0x9d15e5u); return;
}
__attribute__((noinline)) void fn_009d15e5(X86 *RECOMP_CTX c) {
    wr32(0xb4b3dcu, (uint32_t)(c->r[0]));  /* 009d15e5 MOV dword ptr [0xb4b3dc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d15ea RET */
}
__attribute__((noinline)) void fn_009d15f0(X86 *RECOMP_CTX c) {
    {   /* 009d15f0 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d15f5u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9d15f0u; recomp_jump(c, 0x9d15f5u); return;
}
__attribute__((noinline)) void fn_009d15f5(X86 *RECOMP_CTX c) {
    wr32(0xb4b400u, (uint32_t)(c->r[0]));  /* 009d15f5 MOV dword ptr [0xb4b400],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d15fa RET */
}
__attribute__((noinline)) void fn_009d1600(X86 *RECOMP_CTX c) {
    {   /* 009d1600 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d1605u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9d1600u; recomp_jump(c, 0x9d1605u); return;
}
__attribute__((noinline)) void fn_009d1605(X86 *RECOMP_CTX c) {
    wr32(0xb4b410u, (uint32_t)(c->r[0]));  /* 009d1605 MOV dword ptr [0xb4b410],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d160a RET */
}
__attribute__((noinline)) void fn_009d1610(X86 *RECOMP_CTX c) {
    {   /* 009d1610 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d1615u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9d1610u; recomp_jump(c, 0x9d1615u); return;
}
__attribute__((noinline)) void fn_009d1615(X86 *RECOMP_CTX c) {
    wr32(0xb4b40cu, (uint32_t)(c->r[0]));  /* 009d1615 MOV dword ptr [0xb4b40c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d161a RET */
}
__attribute__((noinline)) void fn_009d1620(X86 *RECOMP_CTX c) {
    {   /* 009d1620 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d1625u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9d1620u; recomp_jump(c, 0x9d1625u); return;
}
__attribute__((noinline)) void fn_009d1625(X86 *RECOMP_CTX c) {
    wr32(0xb4b414u, (uint32_t)(c->r[0]));  /* 009d1625 MOV dword ptr [0xb4b414],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d162a RET */
}
__attribute__((noinline)) void fn_009d1630(X86 *RECOMP_CTX c) {
    {   /* 009d1630 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d1635u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9d1630u; recomp_jump(c, 0x9d1635u); return;
}
__attribute__((noinline)) void fn_009d1635(X86 *RECOMP_CTX c) {
    wr32(0xb4b408u, (uint32_t)(c->r[0]));  /* 009d1635 MOV dword ptr [0xb4b408],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d163a RET */
}
__attribute__((noinline)) void fn_009d1640(X86 *RECOMP_CTX c) {
    {   /* 009d1640 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d1645u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9d1640u; recomp_jump(c, 0x9d1645u); return;
}
__attribute__((noinline)) void fn_009d1645(X86 *RECOMP_CTX c) {
    wr32(0xb4b3ecu, (uint32_t)(c->r[0]));  /* 009d1645 MOV dword ptr [0xb4b3ec],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d164a RET */
}
__attribute__((noinline)) void fn_009d1650(X86 *RECOMP_CTX c) {
    {   /* 009d1650 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d1655u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9d1650u; recomp_jump(c, 0x9d1655u); return;
}
__attribute__((noinline)) void fn_009d1655(X86 *RECOMP_CTX c) {
    wr32(0xb4b41cu, (uint32_t)(c->r[0]));  /* 009d1655 MOV dword ptr [0xb4b41c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d165a RET */
}
__attribute__((noinline)) void fn_009d1660(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb4b424u;  /* 009d1660 MOV ECX,0xb4b424 */
    c->eip = 0x9d1665u; recomp_jump(c, 0x6f0c20u); return;  /* 009d1665 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009d1670(X86 *RECOMP_CTX c) {
    {   /* 009d1670 PUSH 0xb4b2ec */
        uint32_t v_ = 0xb4b2ecu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d1675 PUSH 0xa398e4 */
        uint32_t v_ = 0xa398e4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4b3f8u;  /* 009d167a MOV ECX,0xb4b3f8 */
    {   /* 009d167f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d1684u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9d167fu; recomp_jump(c, 0x9d1684u); return;
}
__attribute__((noinline)) void fn_009d1684(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d1684 RET */
}
__attribute__((noinline)) void fn_009d1690(X86 *RECOMP_CTX c) {
    {   /* 009d1690 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d1695u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9d1690u; recomp_jump(c, 0x9d1695u); return;
}
__attribute__((noinline)) void fn_009d1695(X86 *RECOMP_CTX c) {
    wr32(0xb4b454u, (uint32_t)(c->r[0]));  /* 009d1695 MOV dword ptr [0xb4b454],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d169a RET */
}
__attribute__((noinline)) void fn_009d16a0(X86 *RECOMP_CTX c) {
    {   /* 009d16a0 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d16a5u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9d16a0u; recomp_jump(c, 0x9d16a5u); return;
}
__attribute__((noinline)) void fn_009d16a5(X86 *RECOMP_CTX c) {
    wr32(0xb4b438u, (uint32_t)(c->r[0]));  /* 009d16a5 MOV dword ptr [0xb4b438],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d16aa RET */
}
__attribute__((noinline)) void fn_009d16b0(X86 *RECOMP_CTX c) {
    {   /* 009d16b0 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d16b5u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9d16b0u; recomp_jump(c, 0x9d16b5u); return;
}
__attribute__((noinline)) void fn_009d16b5(X86 *RECOMP_CTX c) {
    wr32(0xb4b450u, (uint32_t)(c->r[0]));  /* 009d16b5 MOV dword ptr [0xb4b450],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d16ba RET */
}
__attribute__((noinline)) void fn_009d16c0(X86 *RECOMP_CTX c) {
    {   /* 009d16c0 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d16c5u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9d16c0u; recomp_jump(c, 0x9d16c5u); return;
}
__attribute__((noinline)) void fn_009d16c5(X86 *RECOMP_CTX c) {
    wr32(0xb4b480u, (uint32_t)(c->r[0]));  /* 009d16c5 MOV dword ptr [0xb4b480],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d16ca RET */
}
__attribute__((noinline)) void fn_009d16d0(X86 *RECOMP_CTX c) {
    {   /* 009d16d0 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d16d5u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9d16d0u; recomp_jump(c, 0x9d16d5u); return;
}
__attribute__((noinline)) void fn_009d16d5(X86 *RECOMP_CTX c) {
    wr32(0xb4b464u, (uint32_t)(c->r[0]));  /* 009d16d5 MOV dword ptr [0xb4b464],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d16da RET */
}
__attribute__((noinline)) void fn_009d16e0(X86 *RECOMP_CTX c) {
    {   /* 009d16e0 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d16e5u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9d16e0u; recomp_jump(c, 0x9d16e5u); return;
}
__attribute__((noinline)) void fn_009d16e5(X86 *RECOMP_CTX c) {
    wr32(0xb4b434u, (uint32_t)(c->r[0]));  /* 009d16e5 MOV dword ptr [0xb4b434],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d16ea RET */
}
__attribute__((noinline)) void fn_009d16f0(X86 *RECOMP_CTX c) {
    {   /* 009d16f0 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d16f5u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9d16f0u; recomp_jump(c, 0x9d16f5u); return;
}
__attribute__((noinline)) void fn_009d16f5(X86 *RECOMP_CTX c) {
    wr32(0xb4b48cu, (uint32_t)(c->r[0]));  /* 009d16f5 MOV dword ptr [0xb4b48c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d16fa RET */
}
__attribute__((noinline)) void fn_009d1700(X86 *RECOMP_CTX c) {
    {   /* 009d1700 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d1705u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9d1700u; recomp_jump(c, 0x9d1705u); return;
}
__attribute__((noinline)) void fn_009d1705(X86 *RECOMP_CTX c) {
    wr32(0xb4b440u, (uint32_t)(c->r[0]));  /* 009d1705 MOV dword ptr [0xb4b440],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d170a RET */
}
__attribute__((noinline)) void fn_009d1710(X86 *RECOMP_CTX c) {
    {   /* 009d1710 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d1715u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9d1710u; recomp_jump(c, 0x9d1715u); return;
}
__attribute__((noinline)) void fn_009d1715(X86 *RECOMP_CTX c) {
    wr32(0xb4b448u, (uint32_t)(c->r[0]));  /* 009d1715 MOV dword ptr [0xb4b448],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d171a RET */
}
__attribute__((noinline)) void fn_009d1720(X86 *RECOMP_CTX c) {
    {   /* 009d1720 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d1725u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9d1720u; recomp_jump(c, 0x9d1725u); return;
}
__attribute__((noinline)) void fn_009d1725(X86 *RECOMP_CTX c) {
    wr32(0xb4b490u, (uint32_t)(c->r[0]));  /* 009d1725 MOV dword ptr [0xb4b490],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d172a RET */
}
__attribute__((noinline)) void fn_009d1730(X86 *RECOMP_CTX c) {
    {   /* 009d1730 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d1735u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9d1730u; recomp_jump(c, 0x9d1735u); return;
}
__attribute__((noinline)) void fn_009d1735(X86 *RECOMP_CTX c) {
    wr32(0xb4b478u, (uint32_t)(c->r[0]));  /* 009d1735 MOV dword ptr [0xb4b478],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d173a RET */
}
__attribute__((noinline)) void fn_009d1740(X86 *RECOMP_CTX c) {
    {   /* 009d1740 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d1745u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9d1740u; recomp_jump(c, 0x9d1745u); return;
}
__attribute__((noinline)) void fn_009d1745(X86 *RECOMP_CTX c) {
    wr32(0xb4b444u, (uint32_t)(c->r[0]));  /* 009d1745 MOV dword ptr [0xb4b444],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d174a RET */
}
__attribute__((noinline)) void fn_009d1750(X86 *RECOMP_CTX c) {
    {   /* 009d1750 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d1755u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9d1750u; recomp_jump(c, 0x9d1755u); return;
}
__attribute__((noinline)) void fn_009d1755(X86 *RECOMP_CTX c) {
    wr32(0xb4b488u, (uint32_t)(c->r[0]));  /* 009d1755 MOV dword ptr [0xb4b488],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d175a RET */
}
__attribute__((noinline)) void fn_009d1760(X86 *RECOMP_CTX c) {
    {   /* 009d1760 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d1765u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9d1760u; recomp_jump(c, 0x9d1765u); return;
}
__attribute__((noinline)) void fn_009d1765(X86 *RECOMP_CTX c) {
    wr32(0xb4b43cu, (uint32_t)(c->r[0]));  /* 009d1765 MOV dword ptr [0xb4b43c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d176a RET */
}
__attribute__((noinline)) void fn_009d1770(X86 *RECOMP_CTX c) {
    {   /* 009d1770 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d1775u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9d1770u; recomp_jump(c, 0x9d1775u); return;
}
__attribute__((noinline)) void fn_009d1775(X86 *RECOMP_CTX c) {
    wr32(0xb4b458u, (uint32_t)(c->r[0]));  /* 009d1775 MOV dword ptr [0xb4b458],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d177a RET */
}
__attribute__((noinline)) void fn_009d1780(X86 *RECOMP_CTX c) {
    {   /* 009d1780 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d1785u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9d1780u; recomp_jump(c, 0x9d1785u); return;
}
__attribute__((noinline)) void fn_009d1785(X86 *RECOMP_CTX c) {
    wr32(0xb4b470u, (uint32_t)(c->r[0]));  /* 009d1785 MOV dword ptr [0xb4b470],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d178a RET */
}
__attribute__((noinline)) void fn_009d1790(X86 *RECOMP_CTX c) {
    {   /* 009d1790 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d1795u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9d1790u; recomp_jump(c, 0x9d1795u); return;
}
__attribute__((noinline)) void fn_009d1795(X86 *RECOMP_CTX c) {
    wr32(0xb4b46cu, (uint32_t)(c->r[0]));  /* 009d1795 MOV dword ptr [0xb4b46c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d179a RET */
}
__attribute__((noinline)) void fn_009d17a0(X86 *RECOMP_CTX c) {
    {   /* 009d17a0 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d17a5u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9d17a0u; recomp_jump(c, 0x9d17a5u); return;
}
__attribute__((noinline)) void fn_009d17a5(X86 *RECOMP_CTX c) {
    wr32(0xb4b474u, (uint32_t)(c->r[0]));  /* 009d17a5 MOV dword ptr [0xb4b474],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d17aa RET */
}
__attribute__((noinline)) void fn_009d17b0(X86 *RECOMP_CTX c) {
    {   /* 009d17b0 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d17b5u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9d17b0u; recomp_jump(c, 0x9d17b5u); return;
}
__attribute__((noinline)) void fn_009d17b5(X86 *RECOMP_CTX c) {
    wr32(0xb4b468u, (uint32_t)(c->r[0]));  /* 009d17b5 MOV dword ptr [0xb4b468],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d17ba RET */
}
__attribute__((noinline)) void fn_009d17c0(X86 *RECOMP_CTX c) {
    {   /* 009d17c0 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d17c5u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9d17c0u; recomp_jump(c, 0x9d17c5u); return;
}
__attribute__((noinline)) void fn_009d17c5(X86 *RECOMP_CTX c) {
    wr32(0xb4b44cu, (uint32_t)(c->r[0]));  /* 009d17c5 MOV dword ptr [0xb4b44c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d17ca RET */
}
__attribute__((noinline)) void fn_009d17d0(X86 *RECOMP_CTX c) {
    {   /* 009d17d0 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d17d5u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9d17d0u; recomp_jump(c, 0x9d17d5u); return;
}
__attribute__((noinline)) void fn_009d17d5(X86 *RECOMP_CTX c) {
    wr32(0xb4b47cu, (uint32_t)(c->r[0]));  /* 009d17d5 MOV dword ptr [0xb4b47c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d17da RET */
}
__attribute__((noinline)) void fn_009d17e0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb4b484u;  /* 009d17e0 MOV ECX,0xb4b484 */
    c->eip = 0x9d17e5u; recomp_jump(c, 0x6f0c20u); return;  /* 009d17e5 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009d17f0(X86 *RECOMP_CTX c) {
    {   /* 009d17f0 PUSH 0xb4b334 */
        uint32_t v_ = 0xb4b334u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d17f5 PUSH 0xa39908 */
        uint32_t v_ = 0xa39908u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4b45cu;  /* 009d17fa MOV ECX,0xb4b45c */
    {   /* 009d17ff CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d1804u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9d17ffu; recomp_jump(c, 0x9d1804u); return;
}
__attribute__((noinline)) void fn_009d1804(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d1804 RET */
}
__attribute__((noinline)) void fn_009d1810(X86 *RECOMP_CTX c) {
    {   /* 009d1810 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d1815u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9d1810u; recomp_jump(c, 0x9d1815u); return;
}
__attribute__((noinline)) void fn_009d1815(X86 *RECOMP_CTX c) {
    wr32(0xb4b4bcu, (uint32_t)(c->r[0]));  /* 009d1815 MOV dword ptr [0xb4b4bc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d181a RET */
}
__attribute__((noinline)) void fn_009d1820(X86 *RECOMP_CTX c) {
    {   /* 009d1820 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d1825u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9d1820u; recomp_jump(c, 0x9d1825u); return;
}
__attribute__((noinline)) void fn_009d1825(X86 *RECOMP_CTX c) {
    wr32(0xb4b4a0u, (uint32_t)(c->r[0]));  /* 009d1825 MOV dword ptr [0xb4b4a0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d182a RET */
}
__attribute__((noinline)) void fn_009d1830(X86 *RECOMP_CTX c) {
    {   /* 009d1830 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d1835u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9d1830u; recomp_jump(c, 0x9d1835u); return;
}
__attribute__((noinline)) void fn_009d1835(X86 *RECOMP_CTX c) {
    wr32(0xb4b4b8u, (uint32_t)(c->r[0]));  /* 009d1835 MOV dword ptr [0xb4b4b8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d183a RET */
}
__attribute__((noinline)) void fn_009d1840(X86 *RECOMP_CTX c) {
    {   /* 009d1840 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d1845u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9d1840u; recomp_jump(c, 0x9d1845u); return;
}
__attribute__((noinline)) void fn_009d1845(X86 *RECOMP_CTX c) {
    wr32(0xb4b4e0u, (uint32_t)(c->r[0]));  /* 009d1845 MOV dword ptr [0xb4b4e0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d184a RET */
}
__attribute__((noinline)) void fn_009d1850(X86 *RECOMP_CTX c) {
    {   /* 009d1850 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d1855u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9d1850u; recomp_jump(c, 0x9d1855u); return;
}
__attribute__((noinline)) void fn_009d1855(X86 *RECOMP_CTX c) {
    wr32(0xb4b4c4u, (uint32_t)(c->r[0]));  /* 009d1855 MOV dword ptr [0xb4b4c4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d185a RET */
}
__attribute__((noinline)) void fn_009d1860(X86 *RECOMP_CTX c) {
    {   /* 009d1860 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d1865u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9d1860u; recomp_jump(c, 0x9d1865u); return;
}
__attribute__((noinline)) void fn_009d1865(X86 *RECOMP_CTX c) {
    wr32(0xb4b49cu, (uint32_t)(c->r[0]));  /* 009d1865 MOV dword ptr [0xb4b49c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d186a RET */
}
__attribute__((noinline)) void fn_009d1870(X86 *RECOMP_CTX c) {
    {   /* 009d1870 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d1875u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9d1870u; recomp_jump(c, 0x9d1875u); return;
}
__attribute__((noinline)) void fn_009d1875(X86 *RECOMP_CTX c) {
    wr32(0xb4b4ecu, (uint32_t)(c->r[0]));  /* 009d1875 MOV dword ptr [0xb4b4ec],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d187a RET */
}
__attribute__((noinline)) void fn_009d1880(X86 *RECOMP_CTX c) {
    {   /* 009d1880 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d1885u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9d1880u; recomp_jump(c, 0x9d1885u); return;
}
__attribute__((noinline)) void fn_009d1885(X86 *RECOMP_CTX c) {
    wr32(0xb4b4a8u, (uint32_t)(c->r[0]));  /* 009d1885 MOV dword ptr [0xb4b4a8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d188a RET */
}
__attribute__((noinline)) void fn_009d1890(X86 *RECOMP_CTX c) {
    {   /* 009d1890 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d1895u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9d1890u; recomp_jump(c, 0x9d1895u); return;
}
__attribute__((noinline)) void fn_009d1895(X86 *RECOMP_CTX c) {
    wr32(0xb4b4b0u, (uint32_t)(c->r[0]));  /* 009d1895 MOV dword ptr [0xb4b4b0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d189a RET */
}
__attribute__((noinline)) void fn_009d18a0(X86 *RECOMP_CTX c) {
    {   /* 009d18a0 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d18a5u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9d18a0u; recomp_jump(c, 0x9d18a5u); return;
}
__attribute__((noinline)) void fn_009d18a5(X86 *RECOMP_CTX c) {
    wr32(0xb4b4f0u, (uint32_t)(c->r[0]));  /* 009d18a5 MOV dword ptr [0xb4b4f0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d18aa RET */
}
__attribute__((noinline)) void fn_009d18b0(X86 *RECOMP_CTX c) {
    {   /* 009d18b0 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d18b5u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9d18b0u; recomp_jump(c, 0x9d18b5u); return;
}
__attribute__((noinline)) void fn_009d18b5(X86 *RECOMP_CTX c) {
    wr32(0xb4b4d8u, (uint32_t)(c->r[0]));  /* 009d18b5 MOV dword ptr [0xb4b4d8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d18ba RET */
}
__attribute__((noinline)) void fn_009d18c0(X86 *RECOMP_CTX c) {
    {   /* 009d18c0 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d18c5u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9d18c0u; recomp_jump(c, 0x9d18c5u); return;
}
__attribute__((noinline)) void fn_009d18c5(X86 *RECOMP_CTX c) {
    wr32(0xb4b4acu, (uint32_t)(c->r[0]));  /* 009d18c5 MOV dword ptr [0xb4b4ac],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d18ca RET */
}
__attribute__((noinline)) void fn_009d18d0(X86 *RECOMP_CTX c) {
    {   /* 009d18d0 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d18d5u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9d18d0u; recomp_jump(c, 0x9d18d5u); return;
}
__attribute__((noinline)) void fn_009d18d5(X86 *RECOMP_CTX c) {
    wr32(0xb4b4e8u, (uint32_t)(c->r[0]));  /* 009d18d5 MOV dword ptr [0xb4b4e8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d18da RET */
}
__attribute__((noinline)) void fn_009d18e0(X86 *RECOMP_CTX c) {
    {   /* 009d18e0 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d18e5u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9d18e0u; recomp_jump(c, 0x9d18e5u); return;
}
__attribute__((noinline)) void fn_009d18e5(X86 *RECOMP_CTX c) {
    wr32(0xb4b4a4u, (uint32_t)(c->r[0]));  /* 009d18e5 MOV dword ptr [0xb4b4a4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d18ea RET */
}
__attribute__((noinline)) void fn_009d18f0(X86 *RECOMP_CTX c) {
    {   /* 009d18f0 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d18f5u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9d18f0u; recomp_jump(c, 0x9d18f5u); return;
}
__attribute__((noinline)) void fn_009d18f5(X86 *RECOMP_CTX c) {
    wr32(0xb4b4c0u, (uint32_t)(c->r[0]));  /* 009d18f5 MOV dword ptr [0xb4b4c0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d18fa RET */
}
__attribute__((noinline)) void fn_009d1900(X86 *RECOMP_CTX c) {
    {   /* 009d1900 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d1905u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9d1900u; recomp_jump(c, 0x9d1905u); return;
}
__attribute__((noinline)) void fn_009d1905(X86 *RECOMP_CTX c) {
    wr32(0xb4b4d0u, (uint32_t)(c->r[0]));  /* 009d1905 MOV dword ptr [0xb4b4d0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d190a RET */
}
__attribute__((noinline)) void fn_009d1910(X86 *RECOMP_CTX c) {
    {   /* 009d1910 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d1915u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9d1910u; recomp_jump(c, 0x9d1915u); return;
}
__attribute__((noinline)) void fn_009d1915(X86 *RECOMP_CTX c) {
    wr32(0xb4b4ccu, (uint32_t)(c->r[0]));  /* 009d1915 MOV dword ptr [0xb4b4cc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d191a RET */
}
__attribute__((noinline)) void fn_009d1920(X86 *RECOMP_CTX c) {
    {   /* 009d1920 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d1925u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9d1920u; recomp_jump(c, 0x9d1925u); return;
}
__attribute__((noinline)) void fn_009d1925(X86 *RECOMP_CTX c) {
    wr32(0xb4b4d4u, (uint32_t)(c->r[0]));  /* 009d1925 MOV dword ptr [0xb4b4d4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d192a RET */
}
__attribute__((noinline)) void fn_009d1930(X86 *RECOMP_CTX c) {
    {   /* 009d1930 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d1935u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9d1930u; recomp_jump(c, 0x9d1935u); return;
}
__attribute__((noinline)) void fn_009d1935(X86 *RECOMP_CTX c) {
    wr32(0xb4b4c8u, (uint32_t)(c->r[0]));  /* 009d1935 MOV dword ptr [0xb4b4c8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d193a RET */
}
__attribute__((noinline)) void fn_009d1940(X86 *RECOMP_CTX c) {
    {   /* 009d1940 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d1945u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9d1940u; recomp_jump(c, 0x9d1945u); return;
}
__attribute__((noinline)) void fn_009d1945(X86 *RECOMP_CTX c) {
    wr32(0xb4b4b4u, (uint32_t)(c->r[0]));  /* 009d1945 MOV dword ptr [0xb4b4b4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d194a RET */
}
__attribute__((noinline)) void fn_009d1950(X86 *RECOMP_CTX c) {
    {   /* 009d1950 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d1955u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9d1950u; recomp_jump(c, 0x9d1955u); return;
}
__attribute__((noinline)) void fn_009d1955(X86 *RECOMP_CTX c) {
    wr32(0xb4b4dcu, (uint32_t)(c->r[0]));  /* 009d1955 MOV dword ptr [0xb4b4dc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d195a RET */
}
__attribute__((noinline)) void fn_009d1960(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb4b4e4u;  /* 009d1960 MOV ECX,0xb4b4e4 */
    c->eip = 0x9d1965u; recomp_jump(c, 0x6f0c20u); return;  /* 009d1965 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009d1970(X86 *RECOMP_CTX c) {
    {   /* 009d1970 PUSH 0xb4b3b4 */
        uint32_t v_ = 0xb4b3b4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d1975 PUSH 0xa39928 */
        uint32_t v_ = 0xa39928u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4b494u;  /* 009d197a MOV ECX,0xb4b494 */
    {   /* 009d197f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d1984u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9d197fu; recomp_jump(c, 0x9d1984u); return;
}
__attribute__((noinline)) void fn_009d1984(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d1984 RET */
}
__attribute__((noinline)) void fn_009d1990(X86 *RECOMP_CTX c) {
    {   /* 009d1990 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d1995u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9d1990u; recomp_jump(c, 0x9d1995u); return;
}
__attribute__((noinline)) void fn_009d1995(X86 *RECOMP_CTX c) {
    wr32(0xb4b51cu, (uint32_t)(c->r[0]));  /* 009d1995 MOV dword ptr [0xb4b51c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d199a RET */
}
__attribute__((noinline)) void fn_009d19a0(X86 *RECOMP_CTX c) {
    {   /* 009d19a0 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d19a5u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9d19a0u; recomp_jump(c, 0x9d19a5u); return;
}
__attribute__((noinline)) void fn_009d19a5(X86 *RECOMP_CTX c) {
    wr32(0xb4b500u, (uint32_t)(c->r[0]));  /* 009d19a5 MOV dword ptr [0xb4b500],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d19aa RET */
}
__attribute__((noinline)) void fn_009d19b0(X86 *RECOMP_CTX c) {
    {   /* 009d19b0 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d19b5u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9d19b0u; recomp_jump(c, 0x9d19b5u); return;
}
__attribute__((noinline)) void fn_009d19b5(X86 *RECOMP_CTX c) {
    wr32(0xb4b518u, (uint32_t)(c->r[0]));  /* 009d19b5 MOV dword ptr [0xb4b518],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d19ba RET */
}
__attribute__((noinline)) void fn_009d19c0(X86 *RECOMP_CTX c) {
    {   /* 009d19c0 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d19c5u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9d19c0u; recomp_jump(c, 0x9d19c5u); return;
}
__attribute__((noinline)) void fn_009d19c5(X86 *RECOMP_CTX c) {
    wr32(0xb4b540u, (uint32_t)(c->r[0]));  /* 009d19c5 MOV dword ptr [0xb4b540],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d19ca RET */
}
__attribute__((noinline)) void fn_009d19d0(X86 *RECOMP_CTX c) {
    {   /* 009d19d0 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d19d5u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9d19d0u; recomp_jump(c, 0x9d19d5u); return;
}
__attribute__((noinline)) void fn_009d19d5(X86 *RECOMP_CTX c) {
    wr32(0xb4b524u, (uint32_t)(c->r[0]));  /* 009d19d5 MOV dword ptr [0xb4b524],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d19da RET */
}
__attribute__((noinline)) void fn_009d19e0(X86 *RECOMP_CTX c) {
    {   /* 009d19e0 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d19e5u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9d19e0u; recomp_jump(c, 0x9d19e5u); return;
}
__attribute__((noinline)) void fn_009d19e5(X86 *RECOMP_CTX c) {
    wr32(0xb4b4fcu, (uint32_t)(c->r[0]));  /* 009d19e5 MOV dword ptr [0xb4b4fc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d19ea RET */
}
__attribute__((noinline)) void fn_009d19f0(X86 *RECOMP_CTX c) {
    {   /* 009d19f0 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d19f5u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9d19f0u; recomp_jump(c, 0x9d19f5u); return;
}
__attribute__((noinline)) void fn_009d19f5(X86 *RECOMP_CTX c) {
    wr32(0xb4b54cu, (uint32_t)(c->r[0]));  /* 009d19f5 MOV dword ptr [0xb4b54c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d19fa RET */
}
__attribute__((noinline)) void fn_009d1a00(X86 *RECOMP_CTX c) {
    {   /* 009d1a00 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d1a05u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9d1a00u; recomp_jump(c, 0x9d1a05u); return;
}
__attribute__((noinline)) void fn_009d1a05(X86 *RECOMP_CTX c) {
    wr32(0xb4b508u, (uint32_t)(c->r[0]));  /* 009d1a05 MOV dword ptr [0xb4b508],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d1a0a RET */
}
__attribute__((noinline)) void fn_009d1a10(X86 *RECOMP_CTX c) {
    {   /* 009d1a10 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d1a15u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9d1a10u; recomp_jump(c, 0x9d1a15u); return;
}
__attribute__((noinline)) void fn_009d1a15(X86 *RECOMP_CTX c) {
    wr32(0xb4b510u, (uint32_t)(c->r[0]));  /* 009d1a15 MOV dword ptr [0xb4b510],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d1a1a RET */
}
__attribute__((noinline)) void fn_009d1a20(X86 *RECOMP_CTX c) {
    {   /* 009d1a20 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d1a25u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9d1a20u; recomp_jump(c, 0x9d1a25u); return;
}
__attribute__((noinline)) void fn_009d1a25(X86 *RECOMP_CTX c) {
    wr32(0xb4b550u, (uint32_t)(c->r[0]));  /* 009d1a25 MOV dword ptr [0xb4b550],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d1a2a RET */
}
__attribute__((noinline)) void fn_009d1a30(X86 *RECOMP_CTX c) {
    {   /* 009d1a30 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d1a35u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9d1a30u; recomp_jump(c, 0x9d1a35u); return;
}
__attribute__((noinline)) void fn_009d1a35(X86 *RECOMP_CTX c) {
    wr32(0xb4b538u, (uint32_t)(c->r[0]));  /* 009d1a35 MOV dword ptr [0xb4b538],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d1a3a RET */
}
__attribute__((noinline)) void fn_009d1a40(X86 *RECOMP_CTX c) {
    {   /* 009d1a40 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d1a45u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9d1a40u; recomp_jump(c, 0x9d1a45u); return;
}
__attribute__((noinline)) void fn_009d1a45(X86 *RECOMP_CTX c) {
    wr32(0xb4b50cu, (uint32_t)(c->r[0]));  /* 009d1a45 MOV dword ptr [0xb4b50c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d1a4a RET */
}
__attribute__((noinline)) void fn_009d1a50(X86 *RECOMP_CTX c) {
    {   /* 009d1a50 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d1a55u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9d1a50u; recomp_jump(c, 0x9d1a55u); return;
}
__attribute__((noinline)) void fn_009d1a55(X86 *RECOMP_CTX c) {
    wr32(0xb4b548u, (uint32_t)(c->r[0]));  /* 009d1a55 MOV dword ptr [0xb4b548],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d1a5a RET */
}
__attribute__((noinline)) void fn_009d1a60(X86 *RECOMP_CTX c) {
    {   /* 009d1a60 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d1a65u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9d1a60u; recomp_jump(c, 0x9d1a65u); return;
}
__attribute__((noinline)) void fn_009d1a65(X86 *RECOMP_CTX c) {
    wr32(0xb4b504u, (uint32_t)(c->r[0]));  /* 009d1a65 MOV dword ptr [0xb4b504],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d1a6a RET */
}
__attribute__((noinline)) void fn_009d1a70(X86 *RECOMP_CTX c) {
    {   /* 009d1a70 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d1a75u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9d1a70u; recomp_jump(c, 0x9d1a75u); return;
}
__attribute__((noinline)) void fn_009d1a75(X86 *RECOMP_CTX c) {
    wr32(0xb4b520u, (uint32_t)(c->r[0]));  /* 009d1a75 MOV dword ptr [0xb4b520],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d1a7a RET */
}
__attribute__((noinline)) void fn_009d1a80(X86 *RECOMP_CTX c) {
    {   /* 009d1a80 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d1a85u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9d1a80u; recomp_jump(c, 0x9d1a85u); return;
}
__attribute__((noinline)) void fn_009d1a85(X86 *RECOMP_CTX c) {
    wr32(0xb4b530u, (uint32_t)(c->r[0]));  /* 009d1a85 MOV dword ptr [0xb4b530],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d1a8a RET */
}
__attribute__((noinline)) void fn_009d1a90(X86 *RECOMP_CTX c) {
    {   /* 009d1a90 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d1a95u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9d1a90u; recomp_jump(c, 0x9d1a95u); return;
}
__attribute__((noinline)) void fn_009d1a95(X86 *RECOMP_CTX c) {
    wr32(0xb4b52cu, (uint32_t)(c->r[0]));  /* 009d1a95 MOV dword ptr [0xb4b52c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d1a9a RET */
}
__attribute__((noinline)) void fn_009d1aa0(X86 *RECOMP_CTX c) {
    {   /* 009d1aa0 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d1aa5u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9d1aa0u; recomp_jump(c, 0x9d1aa5u); return;
}
__attribute__((noinline)) void fn_009d1aa5(X86 *RECOMP_CTX c) {
    wr32(0xb4b534u, (uint32_t)(c->r[0]));  /* 009d1aa5 MOV dword ptr [0xb4b534],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d1aaa RET */
}
__attribute__((noinline)) void fn_009d1ab0(X86 *RECOMP_CTX c) {
    {   /* 009d1ab0 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d1ab5u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9d1ab0u; recomp_jump(c, 0x9d1ab5u); return;
}
__attribute__((noinline)) void fn_009d1ab5(X86 *RECOMP_CTX c) {
    wr32(0xb4b528u, (uint32_t)(c->r[0]));  /* 009d1ab5 MOV dword ptr [0xb4b528],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d1aba RET */
}
__attribute__((noinline)) void fn_009d1ac0(X86 *RECOMP_CTX c) {
    {   /* 009d1ac0 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d1ac5u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9d1ac0u; recomp_jump(c, 0x9d1ac5u); return;
}
__attribute__((noinline)) void fn_009d1ac5(X86 *RECOMP_CTX c) {
    wr32(0xb4b514u, (uint32_t)(c->r[0]));  /* 009d1ac5 MOV dword ptr [0xb4b514],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d1aca RET */
}
__attribute__((noinline)) void fn_009d1ad0(X86 *RECOMP_CTX c) {
    {   /* 009d1ad0 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d1ad5u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9d1ad0u; recomp_jump(c, 0x9d1ad5u); return;
}
__attribute__((noinline)) void fn_009d1ad5(X86 *RECOMP_CTX c) {
    wr32(0xb4b53cu, (uint32_t)(c->r[0]));  /* 009d1ad5 MOV dword ptr [0xb4b53c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d1ada RET */
}
__attribute__((noinline)) void fn_009d1ae0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb4b544u;  /* 009d1ae0 MOV ECX,0xb4b544 */
    c->eip = 0x9d1ae5u; recomp_jump(c, 0x6f0c20u); return;  /* 009d1ae5 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009d1af0(X86 *RECOMP_CTX c) {
    {   /* 009d1af0 PUSH 0xb4b554 */
        uint32_t v_ = 0xb4b554u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d1af5 PUSH 0xa39948 */
        uint32_t v_ = 0xa39948u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4b4f4u;  /* 009d1afa MOV ECX,0xb4b4f4 */
    {   /* 009d1aff CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d1b04u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9d1affu; recomp_jump(c, 0x9d1b04u); return;
}
__attribute__((noinline)) void fn_009d1b04(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d1b04 RET */
}
__attribute__((noinline)) void fn_009d1b10(X86 *RECOMP_CTX c) {
    {   /* 009d1b10 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d1b15u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9d1b10u; recomp_jump(c, 0x9d1b15u); return;
}
__attribute__((noinline)) void fn_009d1b15(X86 *RECOMP_CTX c) {
    wr32(0xb4b57cu, (uint32_t)(c->r[0]));  /* 009d1b15 MOV dword ptr [0xb4b57c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d1b1a RET */
}
__attribute__((noinline)) void fn_009d1b20(X86 *RECOMP_CTX c) {
    {   /* 009d1b20 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d1b25u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9d1b20u; recomp_jump(c, 0x9d1b25u); return;
}
__attribute__((noinline)) void fn_009d1b25(X86 *RECOMP_CTX c) {
    wr32(0xb4b560u, (uint32_t)(c->r[0]));  /* 009d1b25 MOV dword ptr [0xb4b560],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d1b2a RET */
}
__attribute__((noinline)) void fn_009d1b30(X86 *RECOMP_CTX c) {
    {   /* 009d1b30 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d1b35u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9d1b30u; recomp_jump(c, 0x9d1b35u); return;
}
__attribute__((noinline)) void fn_009d1b35(X86 *RECOMP_CTX c) {
    wr32(0xb4b578u, (uint32_t)(c->r[0]));  /* 009d1b35 MOV dword ptr [0xb4b578],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d1b3a RET */
}
__attribute__((noinline)) void fn_009d1b40(X86 *RECOMP_CTX c) {
    {   /* 009d1b40 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d1b45u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9d1b40u; recomp_jump(c, 0x9d1b45u); return;
}
__attribute__((noinline)) void fn_009d1b45(X86 *RECOMP_CTX c) {
    wr32(0xb4b5a0u, (uint32_t)(c->r[0]));  /* 009d1b45 MOV dword ptr [0xb4b5a0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d1b4a RET */
}
__attribute__((noinline)) void fn_009d1b50(X86 *RECOMP_CTX c) {
    {   /* 009d1b50 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d1b55u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9d1b50u; recomp_jump(c, 0x9d1b55u); return;
}
__attribute__((noinline)) void fn_009d1b55(X86 *RECOMP_CTX c) {
    wr32(0xb4b584u, (uint32_t)(c->r[0]));  /* 009d1b55 MOV dword ptr [0xb4b584],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d1b5a RET */
}
__attribute__((noinline)) void fn_009d1b60(X86 *RECOMP_CTX c) {
    {   /* 009d1b60 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d1b65u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9d1b60u; recomp_jump(c, 0x9d1b65u); return;
}
__attribute__((noinline)) void fn_009d1b65(X86 *RECOMP_CTX c) {
    wr32(0xb4b55cu, (uint32_t)(c->r[0]));  /* 009d1b65 MOV dword ptr [0xb4b55c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d1b6a RET */
}
__attribute__((noinline)) void fn_009d1b70(X86 *RECOMP_CTX c) {
    {   /* 009d1b70 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d1b75u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9d1b70u; recomp_jump(c, 0x9d1b75u); return;
}
__attribute__((noinline)) void fn_009d1b75(X86 *RECOMP_CTX c) {
    wr32(0xb4b5acu, (uint32_t)(c->r[0]));  /* 009d1b75 MOV dword ptr [0xb4b5ac],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d1b7a RET */
}
__attribute__((noinline)) void fn_009d1b80(X86 *RECOMP_CTX c) {
    {   /* 009d1b80 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d1b85u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9d1b80u; recomp_jump(c, 0x9d1b85u); return;
}
__attribute__((noinline)) void fn_009d1b85(X86 *RECOMP_CTX c) {
    wr32(0xb4b568u, (uint32_t)(c->r[0]));  /* 009d1b85 MOV dword ptr [0xb4b568],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d1b8a RET */
}
__attribute__((noinline)) void fn_009d1b90(X86 *RECOMP_CTX c) {
    {   /* 009d1b90 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d1b95u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9d1b90u; recomp_jump(c, 0x9d1b95u); return;
}
__attribute__((noinline)) void fn_009d1b95(X86 *RECOMP_CTX c) {
    wr32(0xb4b570u, (uint32_t)(c->r[0]));  /* 009d1b95 MOV dword ptr [0xb4b570],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d1b9a RET */
}
__attribute__((noinline)) void fn_009d1ba0(X86 *RECOMP_CTX c) {
    {   /* 009d1ba0 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d1ba5u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9d1ba0u; recomp_jump(c, 0x9d1ba5u); return;
}
__attribute__((noinline)) void fn_009d1ba5(X86 *RECOMP_CTX c) {
    wr32(0xb4b5b0u, (uint32_t)(c->r[0]));  /* 009d1ba5 MOV dword ptr [0xb4b5b0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d1baa RET */
}
__attribute__((noinline)) void fn_009d1bb0(X86 *RECOMP_CTX c) {
    {   /* 009d1bb0 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d1bb5u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9d1bb0u; recomp_jump(c, 0x9d1bb5u); return;
}
__attribute__((noinline)) void fn_009d1bb5(X86 *RECOMP_CTX c) {
    wr32(0xb4b598u, (uint32_t)(c->r[0]));  /* 009d1bb5 MOV dword ptr [0xb4b598],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d1bba RET */
}
__attribute__((noinline)) void fn_009d1bc0(X86 *RECOMP_CTX c) {
    {   /* 009d1bc0 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d1bc5u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9d1bc0u; recomp_jump(c, 0x9d1bc5u); return;
}
__attribute__((noinline)) void fn_009d1bc5(X86 *RECOMP_CTX c) {
    wr32(0xb4b56cu, (uint32_t)(c->r[0]));  /* 009d1bc5 MOV dword ptr [0xb4b56c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d1bca RET */
}
__attribute__((noinline)) void fn_009d1bd0(X86 *RECOMP_CTX c) {
    {   /* 009d1bd0 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d1bd5u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9d1bd0u; recomp_jump(c, 0x9d1bd5u); return;
}
__attribute__((noinline)) void fn_009d1bd5(X86 *RECOMP_CTX c) {
    wr32(0xb4b5a8u, (uint32_t)(c->r[0]));  /* 009d1bd5 MOV dword ptr [0xb4b5a8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d1bda RET */
}
__attribute__((noinline)) void fn_009d1be0(X86 *RECOMP_CTX c) {
    {   /* 009d1be0 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d1be5u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9d1be0u; recomp_jump(c, 0x9d1be5u); return;
}
__attribute__((noinline)) void fn_009d1be5(X86 *RECOMP_CTX c) {
    wr32(0xb4b564u, (uint32_t)(c->r[0]));  /* 009d1be5 MOV dword ptr [0xb4b564],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d1bea RET */
}
__attribute__((noinline)) void fn_009d1bf0(X86 *RECOMP_CTX c) {
    {   /* 009d1bf0 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d1bf5u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9d1bf0u; recomp_jump(c, 0x9d1bf5u); return;
}
__attribute__((noinline)) void fn_009d1bf5(X86 *RECOMP_CTX c) {
    wr32(0xb4b580u, (uint32_t)(c->r[0]));  /* 009d1bf5 MOV dword ptr [0xb4b580],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d1bfa RET */
}
__attribute__((noinline)) void fn_009d1c00(X86 *RECOMP_CTX c) {
    {   /* 009d1c00 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d1c05u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9d1c00u; recomp_jump(c, 0x9d1c05u); return;
}
__attribute__((noinline)) void fn_009d1c05(X86 *RECOMP_CTX c) {
    wr32(0xb4b590u, (uint32_t)(c->r[0]));  /* 009d1c05 MOV dword ptr [0xb4b590],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d1c0a RET */
}
__attribute__((noinline)) void fn_009d1c10(X86 *RECOMP_CTX c) {
    {   /* 009d1c10 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d1c15u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9d1c10u; recomp_jump(c, 0x9d1c15u); return;
}
__attribute__((noinline)) void fn_009d1c15(X86 *RECOMP_CTX c) {
    wr32(0xb4b58cu, (uint32_t)(c->r[0]));  /* 009d1c15 MOV dword ptr [0xb4b58c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d1c1a RET */
}
__attribute__((noinline)) void fn_009d1c20(X86 *RECOMP_CTX c) {
    {   /* 009d1c20 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d1c25u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9d1c20u; recomp_jump(c, 0x9d1c25u); return;
}
__attribute__((noinline)) void fn_009d1c25(X86 *RECOMP_CTX c) {
    wr32(0xb4b594u, (uint32_t)(c->r[0]));  /* 009d1c25 MOV dword ptr [0xb4b594],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d1c2a RET */
}
__attribute__((noinline)) void fn_009d1c30(X86 *RECOMP_CTX c) {
    {   /* 009d1c30 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d1c35u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9d1c30u; recomp_jump(c, 0x9d1c35u); return;
}
__attribute__((noinline)) void fn_009d1c35(X86 *RECOMP_CTX c) {
    wr32(0xb4b588u, (uint32_t)(c->r[0]));  /* 009d1c35 MOV dword ptr [0xb4b588],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d1c3a RET */
}
__attribute__((noinline)) void fn_009d1c40(X86 *RECOMP_CTX c) {
    {   /* 009d1c40 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d1c45u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9d1c40u; recomp_jump(c, 0x9d1c45u); return;
}
__attribute__((noinline)) void fn_009d1c45(X86 *RECOMP_CTX c) {
    wr32(0xb4b574u, (uint32_t)(c->r[0]));  /* 009d1c45 MOV dword ptr [0xb4b574],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d1c4a RET */
}
__attribute__((noinline)) void fn_009d1c50(X86 *RECOMP_CTX c) {
    {   /* 009d1c50 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d1c55u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9d1c50u; recomp_jump(c, 0x9d1c55u); return;
}
__attribute__((noinline)) void fn_009d1c55(X86 *RECOMP_CTX c) {
    wr32(0xb4b59cu, (uint32_t)(c->r[0]));  /* 009d1c55 MOV dword ptr [0xb4b59c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d1c5a RET */
}
__attribute__((noinline)) void fn_009d1c60(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb4b5a4u;  /* 009d1c60 MOV ECX,0xb4b5a4 */
    c->eip = 0x9d1c65u; recomp_jump(c, 0x6f0c20u); return;  /* 009d1c65 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009d1c70(X86 *RECOMP_CTX c) {
    {   /* 009d1c70 PUSH 0xb4d3ec */
        uint32_t v_ = 0xb4d3ecu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d1c75 PUSH 0xa39968 */
        uint32_t v_ = 0xa39968u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4b554u;  /* 009d1c7a MOV ECX,0xb4b554 */
    {   /* 009d1c7f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d1c84u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9d1c7fu; recomp_jump(c, 0x9d1c84u); return;
}
__attribute__((noinline)) void fn_009d1c84(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d1c84 RET */
}
__attribute__((noinline)) void fn_009d1c90(X86 *RECOMP_CTX c) {
    {   /* 009d1c90 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d1c95u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9d1c90u; recomp_jump(c, 0x9d1c95u); return;
}
__attribute__((noinline)) void fn_009d1c95(X86 *RECOMP_CTX c) {
    wr32(0xb4b5dcu, (uint32_t)(c->r[0]));  /* 009d1c95 MOV dword ptr [0xb4b5dc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d1c9a RET */
}
__attribute__((noinline)) void fn_009d1ca0(X86 *RECOMP_CTX c) {
    {   /* 009d1ca0 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d1ca5u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9d1ca0u; recomp_jump(c, 0x9d1ca5u); return;
}
__attribute__((noinline)) void fn_009d1ca5(X86 *RECOMP_CTX c) {
    wr32(0xb4b5b8u, (uint32_t)(c->r[0]));  /* 009d1ca5 MOV dword ptr [0xb4b5b8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d1caa RET */
}
__attribute__((noinline)) void fn_009d1cb0(X86 *RECOMP_CTX c) {
    {   /* 009d1cb0 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d1cb5u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9d1cb0u; recomp_jump(c, 0x9d1cb5u); return;
}
__attribute__((noinline)) void fn_009d1cb5(X86 *RECOMP_CTX c) {
    wr32(0xb4b5d8u, (uint32_t)(c->r[0]));  /* 009d1cb5 MOV dword ptr [0xb4b5d8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d1cba RET */
}
__attribute__((noinline)) void fn_009d1cc0(X86 *RECOMP_CTX c) {
    {   /* 009d1cc0 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d1cc5u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9d1cc0u; recomp_jump(c, 0x9d1cc5u); return;
}
__attribute__((noinline)) void fn_009d1cc5(X86 *RECOMP_CTX c) {
    wr32(0xb4b600u, (uint32_t)(c->r[0]));  /* 009d1cc5 MOV dword ptr [0xb4b600],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d1cca RET */
}
__attribute__((noinline)) void fn_009d1cd0(X86 *RECOMP_CTX c) {
    {   /* 009d1cd0 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d1cd5u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9d1cd0u; recomp_jump(c, 0x9d1cd5u); return;
}
__attribute__((noinline)) void fn_009d1cd5(X86 *RECOMP_CTX c) {
    wr32(0xb4b5e4u, (uint32_t)(c->r[0]));  /* 009d1cd5 MOV dword ptr [0xb4b5e4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d1cda RET */
}
__attribute__((noinline)) void fn_009d1ce0(X86 *RECOMP_CTX c) {
    {   /* 009d1ce0 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d1ce5u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9d1ce0u; recomp_jump(c, 0x9d1ce5u); return;
}
__attribute__((noinline)) void fn_009d1ce5(X86 *RECOMP_CTX c) {
    wr32(0xb4b5b4u, (uint32_t)(c->r[0]));  /* 009d1ce5 MOV dword ptr [0xb4b5b4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d1cea RET */
}
__attribute__((noinline)) void fn_009d1cf0(X86 *RECOMP_CTX c) {
    {   /* 009d1cf0 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d1cf5u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9d1cf0u; recomp_jump(c, 0x9d1cf5u); return;
}
__attribute__((noinline)) void fn_009d1cf5(X86 *RECOMP_CTX c) {
    wr32(0xb4b60cu, (uint32_t)(c->r[0]));  /* 009d1cf5 MOV dword ptr [0xb4b60c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d1cfa RET */
}
__attribute__((noinline)) void fn_009d1d00(X86 *RECOMP_CTX c) {
    {   /* 009d1d00 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d1d05u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9d1d00u; recomp_jump(c, 0x9d1d05u); return;
}
__attribute__((noinline)) void fn_009d1d05(X86 *RECOMP_CTX c) {
    wr32(0xb4b5c0u, (uint32_t)(c->r[0]));  /* 009d1d05 MOV dword ptr [0xb4b5c0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d1d0a RET */
}
__attribute__((noinline)) void fn_009d1d10(X86 *RECOMP_CTX c) {
    {   /* 009d1d10 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d1d15u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9d1d10u; recomp_jump(c, 0x9d1d15u); return;
}
__attribute__((noinline)) void fn_009d1d15(X86 *RECOMP_CTX c) {
    wr32(0xb4b5d0u, (uint32_t)(c->r[0]));  /* 009d1d15 MOV dword ptr [0xb4b5d0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d1d1a RET */
}
__attribute__((noinline)) void fn_009d1d20(X86 *RECOMP_CTX c) {
    {   /* 009d1d20 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d1d25u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9d1d20u; recomp_jump(c, 0x9d1d25u); return;
}
__attribute__((noinline)) void fn_009d1d25(X86 *RECOMP_CTX c) {
    wr32(0xb4b610u, (uint32_t)(c->r[0]));  /* 009d1d25 MOV dword ptr [0xb4b610],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d1d2a RET */
}
__attribute__((noinline)) void fn_009d1d30(X86 *RECOMP_CTX c) {
    {   /* 009d1d30 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d1d35u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9d1d30u; recomp_jump(c, 0x9d1d35u); return;
}
__attribute__((noinline)) void fn_009d1d35(X86 *RECOMP_CTX c) {
    wr32(0xb4b5f8u, (uint32_t)(c->r[0]));  /* 009d1d35 MOV dword ptr [0xb4b5f8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d1d3a RET */
}
__attribute__((noinline)) void fn_009d1d40(X86 *RECOMP_CTX c) {
    {   /* 009d1d40 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d1d45u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9d1d40u; recomp_jump(c, 0x9d1d45u); return;
}
__attribute__((noinline)) void fn_009d1d45(X86 *RECOMP_CTX c) {
    wr32(0xb4b5c4u, (uint32_t)(c->r[0]));  /* 009d1d45 MOV dword ptr [0xb4b5c4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d1d4a RET */
}
__attribute__((noinline)) void fn_009d1d50(X86 *RECOMP_CTX c) {
    {   /* 009d1d50 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d1d55u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9d1d50u; recomp_jump(c, 0x9d1d55u); return;
}
__attribute__((noinline)) void fn_009d1d55(X86 *RECOMP_CTX c) {
    wr32(0xb4b608u, (uint32_t)(c->r[0]));  /* 009d1d55 MOV dword ptr [0xb4b608],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d1d5a RET */
}
__attribute__((noinline)) void fn_009d1d60(X86 *RECOMP_CTX c) {
    {   /* 009d1d60 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d1d65u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9d1d60u; recomp_jump(c, 0x9d1d65u); return;
}
__attribute__((noinline)) void fn_009d1d65(X86 *RECOMP_CTX c) {
    wr32(0xb4b5bcu, (uint32_t)(c->r[0]));  /* 009d1d65 MOV dword ptr [0xb4b5bc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d1d6a RET */
}
__attribute__((noinline)) void fn_009d1d70(X86 *RECOMP_CTX c) {
    {   /* 009d1d70 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d1d75u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9d1d70u; recomp_jump(c, 0x9d1d75u); return;
}
__attribute__((noinline)) void fn_009d1d75(X86 *RECOMP_CTX c) {
    wr32(0xb4b5e0u, (uint32_t)(c->r[0]));  /* 009d1d75 MOV dword ptr [0xb4b5e0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d1d7a RET */
}
__attribute__((noinline)) void fn_009d1d80(X86 *RECOMP_CTX c) {
    {   /* 009d1d80 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d1d85u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9d1d80u; recomp_jump(c, 0x9d1d85u); return;
}
__attribute__((noinline)) void fn_009d1d85(X86 *RECOMP_CTX c) {
    wr32(0xb4b5f0u, (uint32_t)(c->r[0]));  /* 009d1d85 MOV dword ptr [0xb4b5f0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d1d8a RET */
}
__attribute__((noinline)) void fn_009d1d90(X86 *RECOMP_CTX c) {
    {   /* 009d1d90 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d1d95u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9d1d90u; recomp_jump(c, 0x9d1d95u); return;
}
__attribute__((noinline)) void fn_009d1d95(X86 *RECOMP_CTX c) {
    wr32(0xb4b5ecu, (uint32_t)(c->r[0]));  /* 009d1d95 MOV dword ptr [0xb4b5ec],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d1d9a RET */
}
__attribute__((noinline)) void fn_009d1da0(X86 *RECOMP_CTX c) {
    {   /* 009d1da0 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d1da5u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9d1da0u; recomp_jump(c, 0x9d1da5u); return;
}
__attribute__((noinline)) void fn_009d1da5(X86 *RECOMP_CTX c) {
    wr32(0xb4b5f4u, (uint32_t)(c->r[0]));  /* 009d1da5 MOV dword ptr [0xb4b5f4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d1daa RET */
}
__attribute__((noinline)) void fn_009d1db0(X86 *RECOMP_CTX c) {
    {   /* 009d1db0 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d1db5u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9d1db0u; recomp_jump(c, 0x9d1db5u); return;
}
__attribute__((noinline)) void fn_009d1db5(X86 *RECOMP_CTX c) {
    wr32(0xb4b5e8u, (uint32_t)(c->r[0]));  /* 009d1db5 MOV dword ptr [0xb4b5e8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d1dba RET */
}
__attribute__((noinline)) void fn_009d1dc0(X86 *RECOMP_CTX c) {
    {   /* 009d1dc0 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d1dc5u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9d1dc0u; recomp_jump(c, 0x9d1dc5u); return;
}
__attribute__((noinline)) void fn_009d1dc5(X86 *RECOMP_CTX c) {
    wr32(0xb4b5d4u, (uint32_t)(c->r[0]));  /* 009d1dc5 MOV dword ptr [0xb4b5d4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d1dca RET */
}
__attribute__((noinline)) void fn_009d1dd0(X86 *RECOMP_CTX c) {
    {   /* 009d1dd0 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d1dd5u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9d1dd0u; recomp_jump(c, 0x9d1dd5u); return;
}
__attribute__((noinline)) void fn_009d1dd5(X86 *RECOMP_CTX c) {
    wr32(0xb4b5fcu, (uint32_t)(c->r[0]));  /* 009d1dd5 MOV dword ptr [0xb4b5fc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d1dda RET */
}
__attribute__((noinline)) void fn_009d1de0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb4b604u;  /* 009d1de0 MOV ECX,0xb4b604 */
    c->eip = 0x9d1de5u; recomp_jump(c, 0x6f0c20u); return;  /* 009d1de5 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009d1df0(X86 *RECOMP_CTX c) {
    {   /* 009d1df0 PUSH 0xae7d38 */
        uint32_t v_ = 0xae7d38u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d1df5 PUSH 0xa39984 */
        uint32_t v_ = 0xa39984u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4b5c8u;  /* 009d1dfa MOV ECX,0xb4b5c8 */
    {   /* 009d1dff CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d1e04u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9d1dffu; recomp_jump(c, 0x9d1e04u); return;
}
__attribute__((noinline)) void fn_009d1e04(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d1e04 RET */
}
__attribute__((noinline)) void fn_009d1e10(X86 *RECOMP_CTX c) {
    {   /* 009d1e10 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d1e15u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9d1e10u; recomp_jump(c, 0x9d1e15u); return;
}
__attribute__((noinline)) void fn_009d1e15(X86 *RECOMP_CTX c) {
    wr32(0xb4b634u, (uint32_t)(c->r[0]));  /* 009d1e15 MOV dword ptr [0xb4b634],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d1e1a RET */
}
__attribute__((noinline)) void fn_009d1e20(X86 *RECOMP_CTX c) {
    {   /* 009d1e20 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d1e25u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9d1e20u; recomp_jump(c, 0x9d1e25u); return;
}
__attribute__((noinline)) void fn_009d1e25(X86 *RECOMP_CTX c) {
    wr32(0xb4b618u, (uint32_t)(c->r[0]));  /* 009d1e25 MOV dword ptr [0xb4b618],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d1e2a RET */
}
__attribute__((noinline)) void fn_009d1e30(X86 *RECOMP_CTX c) {
    {   /* 009d1e30 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d1e35u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9d1e30u; recomp_jump(c, 0x9d1e35u); return;
}
__attribute__((noinline)) void fn_009d1e35(X86 *RECOMP_CTX c) {
    wr32(0xb4b630u, (uint32_t)(c->r[0]));  /* 009d1e35 MOV dword ptr [0xb4b630],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d1e3a RET */
}
__attribute__((noinline)) void fn_009d1e40(X86 *RECOMP_CTX c) {
    {   /* 009d1e40 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d1e45u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9d1e40u; recomp_jump(c, 0x9d1e45u); return;
}
__attribute__((noinline)) void fn_009d1e45(X86 *RECOMP_CTX c) {
    wr32(0xb4b660u, (uint32_t)(c->r[0]));  /* 009d1e45 MOV dword ptr [0xb4b660],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d1e4a RET */
}
__attribute__((noinline)) void fn_009d1e50(X86 *RECOMP_CTX c) {
    {   /* 009d1e50 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d1e55u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9d1e50u; recomp_jump(c, 0x9d1e55u); return;
}
__attribute__((noinline)) void fn_009d1e55(X86 *RECOMP_CTX c) {
    wr32(0xb4b644u, (uint32_t)(c->r[0]));  /* 009d1e55 MOV dword ptr [0xb4b644],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d1e5a RET */
}
__attribute__((noinline)) void fn_009d1e60(X86 *RECOMP_CTX c) {
    {   /* 009d1e60 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d1e65u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9d1e60u; recomp_jump(c, 0x9d1e65u); return;
}
__attribute__((noinline)) void fn_009d1e65(X86 *RECOMP_CTX c) {
    wr32(0xb4b614u, (uint32_t)(c->r[0]));  /* 009d1e65 MOV dword ptr [0xb4b614],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d1e6a RET */
}
__attribute__((noinline)) void fn_009d1e70(X86 *RECOMP_CTX c) {
    {   /* 009d1e70 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d1e75u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9d1e70u; recomp_jump(c, 0x9d1e75u); return;
}
__attribute__((noinline)) void fn_009d1e75(X86 *RECOMP_CTX c) {
    wr32(0xb4b66cu, (uint32_t)(c->r[0]));  /* 009d1e75 MOV dword ptr [0xb4b66c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d1e7a RET */
}
__attribute__((noinline)) void fn_009d1e80(X86 *RECOMP_CTX c) {
    {   /* 009d1e80 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d1e85u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9d1e80u; recomp_jump(c, 0x9d1e85u); return;
}
__attribute__((noinline)) void fn_009d1e85(X86 *RECOMP_CTX c) {
    wr32(0xb4b620u, (uint32_t)(c->r[0]));  /* 009d1e85 MOV dword ptr [0xb4b620],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d1e8a RET */
}
__attribute__((noinline)) void fn_009d1e90(X86 *RECOMP_CTX c) {
    {   /* 009d1e90 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d1e95u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9d1e90u; recomp_jump(c, 0x9d1e95u); return;
}
__attribute__((noinline)) void fn_009d1e95(X86 *RECOMP_CTX c) {
    wr32(0xb4b628u, (uint32_t)(c->r[0]));  /* 009d1e95 MOV dword ptr [0xb4b628],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d1e9a RET */
}
__attribute__((noinline)) void fn_009d1ea0(X86 *RECOMP_CTX c) {
    {   /* 009d1ea0 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d1ea5u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9d1ea0u; recomp_jump(c, 0x9d1ea5u); return;
}
__attribute__((noinline)) void fn_009d1ea5(X86 *RECOMP_CTX c) {
    wr32(0xb4b670u, (uint32_t)(c->r[0]));  /* 009d1ea5 MOV dword ptr [0xb4b670],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d1eaa RET */
}
__attribute__((noinline)) void fn_009d1eb0(X86 *RECOMP_CTX c) {
    {   /* 009d1eb0 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d1eb5u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9d1eb0u; recomp_jump(c, 0x9d1eb5u); return;
}
__attribute__((noinline)) void fn_009d1eb5(X86 *RECOMP_CTX c) {
    wr32(0xb4b658u, (uint32_t)(c->r[0]));  /* 009d1eb5 MOV dword ptr [0xb4b658],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d1eba RET */
}
__attribute__((noinline)) void fn_009d1ec0(X86 *RECOMP_CTX c) {
    {   /* 009d1ec0 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d1ec5u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9d1ec0u; recomp_jump(c, 0x9d1ec5u); return;
}
__attribute__((noinline)) void fn_009d1ec5(X86 *RECOMP_CTX c) {
    wr32(0xb4b624u, (uint32_t)(c->r[0]));  /* 009d1ec5 MOV dword ptr [0xb4b624],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d1eca RET */
}
__attribute__((noinline)) void fn_009d1ed0(X86 *RECOMP_CTX c) {
    {   /* 009d1ed0 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d1ed5u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9d1ed0u; recomp_jump(c, 0x9d1ed5u); return;
}
__attribute__((noinline)) void fn_009d1ed5(X86 *RECOMP_CTX c) {
    wr32(0xb4b668u, (uint32_t)(c->r[0]));  /* 009d1ed5 MOV dword ptr [0xb4b668],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d1eda RET */
}
__attribute__((noinline)) void fn_009d1ee0(X86 *RECOMP_CTX c) {
    {   /* 009d1ee0 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d1ee5u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9d1ee0u; recomp_jump(c, 0x9d1ee5u); return;
}
__attribute__((noinline)) void fn_009d1ee5(X86 *RECOMP_CTX c) {
    wr32(0xb4b61cu, (uint32_t)(c->r[0]));  /* 009d1ee5 MOV dword ptr [0xb4b61c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d1eea RET */
}
__attribute__((noinline)) void fn_009d1ef0(X86 *RECOMP_CTX c) {
    {   /* 009d1ef0 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d1ef5u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9d1ef0u; recomp_jump(c, 0x9d1ef5u); return;
}
__attribute__((noinline)) void fn_009d1ef5(X86 *RECOMP_CTX c) {
    wr32(0xb4b640u, (uint32_t)(c->r[0]));  /* 009d1ef5 MOV dword ptr [0xb4b640],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d1efa RET */
}
__attribute__((noinline)) void fn_009d1f00(X86 *RECOMP_CTX c) {
    {   /* 009d1f00 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d1f05u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9d1f00u; recomp_jump(c, 0x9d1f05u); return;
}
__attribute__((noinline)) void fn_009d1f05(X86 *RECOMP_CTX c) {
    wr32(0xb4b650u, (uint32_t)(c->r[0]));  /* 009d1f05 MOV dword ptr [0xb4b650],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d1f0a RET */
}
__attribute__((noinline)) void fn_009d1f10(X86 *RECOMP_CTX c) {
    {   /* 009d1f10 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d1f15u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9d1f10u; recomp_jump(c, 0x9d1f15u); return;
}
__attribute__((noinline)) void fn_009d1f15(X86 *RECOMP_CTX c) {
    wr32(0xb4b64cu, (uint32_t)(c->r[0]));  /* 009d1f15 MOV dword ptr [0xb4b64c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d1f1a RET */
}
__attribute__((noinline)) void fn_009d1f20(X86 *RECOMP_CTX c) {
    {   /* 009d1f20 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d1f25u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9d1f20u; recomp_jump(c, 0x9d1f25u); return;
}
__attribute__((noinline)) void fn_009d1f25(X86 *RECOMP_CTX c) {
    wr32(0xb4b654u, (uint32_t)(c->r[0]));  /* 009d1f25 MOV dword ptr [0xb4b654],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d1f2a RET */
}
__attribute__((noinline)) void fn_009d1f30(X86 *RECOMP_CTX c) {
    {   /* 009d1f30 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d1f35u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9d1f30u; recomp_jump(c, 0x9d1f35u); return;
}
__attribute__((noinline)) void fn_009d1f35(X86 *RECOMP_CTX c) {
    wr32(0xb4b648u, (uint32_t)(c->r[0]));  /* 009d1f35 MOV dword ptr [0xb4b648],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d1f3a RET */
}
__attribute__((noinline)) void fn_009d1f40(X86 *RECOMP_CTX c) {
    {   /* 009d1f40 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d1f45u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9d1f40u; recomp_jump(c, 0x9d1f45u); return;
}
__attribute__((noinline)) void fn_009d1f45(X86 *RECOMP_CTX c) {
    wr32(0xb4b62cu, (uint32_t)(c->r[0]));  /* 009d1f45 MOV dword ptr [0xb4b62c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d1f4a RET */
}
__attribute__((noinline)) void fn_009d1f50(X86 *RECOMP_CTX c) {
    {   /* 009d1f50 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d1f55u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9d1f50u; recomp_jump(c, 0x9d1f55u); return;
}
__attribute__((noinline)) void fn_009d1f55(X86 *RECOMP_CTX c) {
    wr32(0xb4b65cu, (uint32_t)(c->r[0]));  /* 009d1f55 MOV dword ptr [0xb4b65c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d1f5a RET */
}
__attribute__((noinline)) void fn_009d1f60(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb4b664u;  /* 009d1f60 MOV ECX,0xb4b664 */
    c->eip = 0x9d1f65u; recomp_jump(c, 0x6f0c20u); return;  /* 009d1f65 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009d1f70(X86 *RECOMP_CTX c) {
    {   /* 009d1f70 PUSH 0xae7d38 */
        uint32_t v_ = 0xae7d38u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d1f75 PUSH 0xa39994 */
        uint32_t v_ = 0xa39994u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4b638u;  /* 009d1f7a MOV ECX,0xb4b638 */
    {   /* 009d1f7f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d1f84u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9d1f7fu; recomp_jump(c, 0x9d1f84u); return;
}
__attribute__((noinline)) void fn_009d1f84(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d1f84 RET */
}
__attribute__((noinline)) void fn_009d1f90(X86 *RECOMP_CTX c) {
    {   /* 009d1f90 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d1f95u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9d1f90u; recomp_jump(c, 0x9d1f95u); return;
}
__attribute__((noinline)) void fn_009d1f95(X86 *RECOMP_CTX c) {
    wr32(0xb4b694u, (uint32_t)(c->r[0]));  /* 009d1f95 MOV dword ptr [0xb4b694],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d1f9a RET */
}
__attribute__((noinline)) void fn_009d1fa0(X86 *RECOMP_CTX c) {
    {   /* 009d1fa0 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d1fa5u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9d1fa0u; recomp_jump(c, 0x9d1fa5u); return;
}
__attribute__((noinline)) void fn_009d1fa5(X86 *RECOMP_CTX c) {
    wr32(0xb4b678u, (uint32_t)(c->r[0]));  /* 009d1fa5 MOV dword ptr [0xb4b678],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d1faa RET */
}
__attribute__((noinline)) void fn_009d1fb0(X86 *RECOMP_CTX c) {
    {   /* 009d1fb0 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d1fb5u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9d1fb0u; recomp_jump(c, 0x9d1fb5u); return;
}
__attribute__((noinline)) void fn_009d1fb5(X86 *RECOMP_CTX c) {
    wr32(0xb4b690u, (uint32_t)(c->r[0]));  /* 009d1fb5 MOV dword ptr [0xb4b690],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d1fba RET */
}
__attribute__((noinline)) void fn_009d1fc0(X86 *RECOMP_CTX c) {
    {   /* 009d1fc0 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d1fc5u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9d1fc0u; recomp_jump(c, 0x9d1fc5u); return;
}
__attribute__((noinline)) void fn_009d1fc5(X86 *RECOMP_CTX c) {
    wr32(0xb4b6c0u, (uint32_t)(c->r[0]));  /* 009d1fc5 MOV dword ptr [0xb4b6c0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d1fca RET */
}
__attribute__((noinline)) void fn_009d1fd0(X86 *RECOMP_CTX c) {
    {   /* 009d1fd0 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d1fd5u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9d1fd0u; recomp_jump(c, 0x9d1fd5u); return;
}
__attribute__((noinline)) void fn_009d1fd5(X86 *RECOMP_CTX c) {
    wr32(0xb4b69cu, (uint32_t)(c->r[0]));  /* 009d1fd5 MOV dword ptr [0xb4b69c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d1fda RET */
}
__attribute__((noinline)) void fn_009d1fe0(X86 *RECOMP_CTX c) {
    {   /* 009d1fe0 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d1fe5u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9d1fe0u; recomp_jump(c, 0x9d1fe5u); return;
}
__attribute__((noinline)) void fn_009d1fe5(X86 *RECOMP_CTX c) {
    wr32(0xb4b674u, (uint32_t)(c->r[0]));  /* 009d1fe5 MOV dword ptr [0xb4b674],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d1fea RET */
}
__attribute__((noinline)) void fn_009d1ff0(X86 *RECOMP_CTX c) {
    {   /* 009d1ff0 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d1ff5u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9d1ff0u; recomp_jump(c, 0x9d1ff5u); return;
}
__attribute__((noinline)) void fn_009d1ff5(X86 *RECOMP_CTX c) {
    wr32(0xb4b6ccu, (uint32_t)(c->r[0]));  /* 009d1ff5 MOV dword ptr [0xb4b6cc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d1ffa RET */
}
__attribute__((noinline)) void fn_009d2000(X86 *RECOMP_CTX c) {
    {   /* 009d2000 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d2005u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9d2000u; recomp_jump(c, 0x9d2005u); return;
}
__attribute__((noinline)) void fn_009d2005(X86 *RECOMP_CTX c) {
    wr32(0xb4b680u, (uint32_t)(c->r[0]));  /* 009d2005 MOV dword ptr [0xb4b680],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d200a RET */
}
__attribute__((noinline)) void fn_009d2010(X86 *RECOMP_CTX c) {
    {   /* 009d2010 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d2015u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9d2010u; recomp_jump(c, 0x9d2015u); return;
}
__attribute__((noinline)) void fn_009d2015(X86 *RECOMP_CTX c) {
    wr32(0xb4b688u, (uint32_t)(c->r[0]));  /* 009d2015 MOV dword ptr [0xb4b688],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d201a RET */
}
__attribute__((noinline)) void fn_009d2020(X86 *RECOMP_CTX c) {
    {   /* 009d2020 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d2025u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9d2020u; recomp_jump(c, 0x9d2025u); return;
}
__attribute__((noinline)) void fn_009d2025(X86 *RECOMP_CTX c) {
    wr32(0xb4b6d0u, (uint32_t)(c->r[0]));  /* 009d2025 MOV dword ptr [0xb4b6d0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d202a RET */
}
__attribute__((noinline)) void fn_009d2030(X86 *RECOMP_CTX c) {
    {   /* 009d2030 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d2035u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9d2030u; recomp_jump(c, 0x9d2035u); return;
}
__attribute__((noinline)) void fn_009d2035(X86 *RECOMP_CTX c) {
    wr32(0xb4b6b0u, (uint32_t)(c->r[0]));  /* 009d2035 MOV dword ptr [0xb4b6b0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d203a RET */
}
__attribute__((noinline)) void fn_009d2040(X86 *RECOMP_CTX c) {
    {   /* 009d2040 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d2045u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9d2040u; recomp_jump(c, 0x9d2045u); return;
}
__attribute__((noinline)) void fn_009d2045(X86 *RECOMP_CTX c) {
    wr32(0xb4b684u, (uint32_t)(c->r[0]));  /* 009d2045 MOV dword ptr [0xb4b684],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d204a RET */
}
__attribute__((noinline)) void fn_009d2050(X86 *RECOMP_CTX c) {
    {   /* 009d2050 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d2055u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9d2050u; recomp_jump(c, 0x9d2055u); return;
}
__attribute__((noinline)) void fn_009d2055(X86 *RECOMP_CTX c) {
    wr32(0xb4b6c8u, (uint32_t)(c->r[0]));  /* 009d2055 MOV dword ptr [0xb4b6c8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d205a RET */
}
__attribute__((noinline)) void fn_009d2060(X86 *RECOMP_CTX c) {
    {   /* 009d2060 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d2065u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9d2060u; recomp_jump(c, 0x9d2065u); return;
}
__attribute__((noinline)) void fn_009d2065(X86 *RECOMP_CTX c) {
    wr32(0xb4b67cu, (uint32_t)(c->r[0]));  /* 009d2065 MOV dword ptr [0xb4b67c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d206a RET */
}
__attribute__((noinline)) void fn_009d2070(X86 *RECOMP_CTX c) {
    {   /* 009d2070 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d2075u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9d2070u; recomp_jump(c, 0x9d2075u); return;
}
__attribute__((noinline)) void fn_009d2075(X86 *RECOMP_CTX c) {
    wr32(0xb4b698u, (uint32_t)(c->r[0]));  /* 009d2075 MOV dword ptr [0xb4b698],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d207a RET */
}
__attribute__((noinline)) void fn_009d2080(X86 *RECOMP_CTX c) {
    {   /* 009d2080 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d2085u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9d2080u; recomp_jump(c, 0x9d2085u); return;
}
__attribute__((noinline)) void fn_009d2085(X86 *RECOMP_CTX c) {
    wr32(0xb4b6a8u, (uint32_t)(c->r[0]));  /* 009d2085 MOV dword ptr [0xb4b6a8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d208a RET */
}
__attribute__((noinline)) void fn_009d2090(X86 *RECOMP_CTX c) {
    {   /* 009d2090 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d2095u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9d2090u; recomp_jump(c, 0x9d2095u); return;
}
__attribute__((noinline)) void fn_009d2095(X86 *RECOMP_CTX c) {
    wr32(0xb4b6a4u, (uint32_t)(c->r[0]));  /* 009d2095 MOV dword ptr [0xb4b6a4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d209a RET */
}
__attribute__((noinline)) void fn_009d20a0(X86 *RECOMP_CTX c) {
    {   /* 009d20a0 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d20a5u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9d20a0u; recomp_jump(c, 0x9d20a5u); return;
}
__attribute__((noinline)) void fn_009d20a5(X86 *RECOMP_CTX c) {
    wr32(0xb4b6acu, (uint32_t)(c->r[0]));  /* 009d20a5 MOV dword ptr [0xb4b6ac],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d20aa RET */
}
__attribute__((noinline)) void fn_009d20b0(X86 *RECOMP_CTX c) {
    {   /* 009d20b0 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d20b5u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9d20b0u; recomp_jump(c, 0x9d20b5u); return;
}
__attribute__((noinline)) void fn_009d20b5(X86 *RECOMP_CTX c) {
    wr32(0xb4b6a0u, (uint32_t)(c->r[0]));  /* 009d20b5 MOV dword ptr [0xb4b6a0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d20ba RET */
}
__attribute__((noinline)) void fn_009d20c0(X86 *RECOMP_CTX c) {
    {   /* 009d20c0 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d20c5u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9d20c0u; recomp_jump(c, 0x9d20c5u); return;
}
__attribute__((noinline)) void fn_009d20c5(X86 *RECOMP_CTX c) {
    wr32(0xb4b68cu, (uint32_t)(c->r[0]));  /* 009d20c5 MOV dword ptr [0xb4b68c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d20ca RET */
}
__attribute__((noinline)) void fn_009d20d0(X86 *RECOMP_CTX c) {
    {   /* 009d20d0 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d20d5u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9d20d0u; recomp_jump(c, 0x9d20d5u); return;
}
__attribute__((noinline)) void fn_009d20d5(X86 *RECOMP_CTX c) {
    wr32(0xb4b6b4u, (uint32_t)(c->r[0]));  /* 009d20d5 MOV dword ptr [0xb4b6b4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d20da RET */
}
__attribute__((noinline)) void fn_009d20e0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb4b6c4u;  /* 009d20e0 MOV ECX,0xb4b6c4 */
    c->eip = 0x9d20e5u; recomp_jump(c, 0x6f0c20u); return;  /* 009d20e5 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009d20f0(X86 *RECOMP_CTX c) {
    {   /* 009d20f0 PUSH 0xb4b704 */
        uint32_t v_ = 0xb4b704u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d20f5 PUSH 0xa399a8 */
        uint32_t v_ = 0xa399a8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4b6b8u;  /* 009d20fa MOV ECX,0xb4b6b8 */
    {   /* 009d20ff CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d2104u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9d20ffu; recomp_jump(c, 0x9d2104u); return;
}
__attribute__((noinline)) void fn_009d2104(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d2104 RET */
}
__attribute__((noinline)) void fn_009d2110(X86 *RECOMP_CTX c) {
    {   /* 009d2110 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d2115u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9d2110u; recomp_jump(c, 0x9d2115u); return;
}
__attribute__((noinline)) void fn_009d2115(X86 *RECOMP_CTX c) {
    wr32(0xb4b6f4u, (uint32_t)(c->r[0]));  /* 009d2115 MOV dword ptr [0xb4b6f4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d211a RET */
}
__attribute__((noinline)) void fn_009d2120(X86 *RECOMP_CTX c) {
    {   /* 009d2120 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d2125u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9d2120u; recomp_jump(c, 0x9d2125u); return;
}
__attribute__((noinline)) void fn_009d2125(X86 *RECOMP_CTX c) {
    wr32(0xb4b6d8u, (uint32_t)(c->r[0]));  /* 009d2125 MOV dword ptr [0xb4b6d8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d212a RET */
}
__attribute__((noinline)) void fn_009d2130(X86 *RECOMP_CTX c) {
    {   /* 009d2130 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d2135u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9d2130u; recomp_jump(c, 0x9d2135u); return;
}
__attribute__((noinline)) void fn_009d2135(X86 *RECOMP_CTX c) {
    wr32(0xb4b6f0u, (uint32_t)(c->r[0]));  /* 009d2135 MOV dword ptr [0xb4b6f0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d213a RET */
}
__attribute__((noinline)) void fn_009d2140(X86 *RECOMP_CTX c) {
    {   /* 009d2140 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d2145u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9d2140u; recomp_jump(c, 0x9d2145u); return;
}
__attribute__((noinline)) void fn_009d2145(X86 *RECOMP_CTX c) {
    wr32(0xb4b720u, (uint32_t)(c->r[0]));  /* 009d2145 MOV dword ptr [0xb4b720],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d214a RET */
}
__attribute__((noinline)) void fn_009d2150(X86 *RECOMP_CTX c) {
    {   /* 009d2150 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d2155u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9d2150u; recomp_jump(c, 0x9d2155u); return;
}
__attribute__((noinline)) void fn_009d2155(X86 *RECOMP_CTX c) {
    wr32(0xb4b6fcu, (uint32_t)(c->r[0]));  /* 009d2155 MOV dword ptr [0xb4b6fc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d215a RET */
}
__attribute__((noinline)) void fn_009d2160(X86 *RECOMP_CTX c) {
    {   /* 009d2160 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d2165u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9d2160u; recomp_jump(c, 0x9d2165u); return;
}
__attribute__((noinline)) void fn_009d2165(X86 *RECOMP_CTX c) {
    wr32(0xb4b6d4u, (uint32_t)(c->r[0]));  /* 009d2165 MOV dword ptr [0xb4b6d4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d216a RET */
}
__attribute__((noinline)) void fn_009d2170(X86 *RECOMP_CTX c) {
    {   /* 009d2170 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d2175u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9d2170u; recomp_jump(c, 0x9d2175u); return;
}
__attribute__((noinline)) void fn_009d2175(X86 *RECOMP_CTX c) {
    wr32(0xb4b72cu, (uint32_t)(c->r[0]));  /* 009d2175 MOV dword ptr [0xb4b72c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d217a RET */
}
__attribute__((noinline)) void fn_009d2180(X86 *RECOMP_CTX c) {
    {   /* 009d2180 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d2185u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9d2180u; recomp_jump(c, 0x9d2185u); return;
}
__attribute__((noinline)) void fn_009d2185(X86 *RECOMP_CTX c) {
    wr32(0xb4b6e0u, (uint32_t)(c->r[0]));  /* 009d2185 MOV dword ptr [0xb4b6e0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d218a RET */
}
__attribute__((noinline)) void fn_009d2190(X86 *RECOMP_CTX c) {
    {   /* 009d2190 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d2195u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9d2190u; recomp_jump(c, 0x9d2195u); return;
}
__attribute__((noinline)) void fn_009d2195(X86 *RECOMP_CTX c) {
    wr32(0xb4b6e8u, (uint32_t)(c->r[0]));  /* 009d2195 MOV dword ptr [0xb4b6e8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d219a RET */
}
__attribute__((noinline)) void fn_009d21a0(X86 *RECOMP_CTX c) {
    {   /* 009d21a0 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d21a5u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9d21a0u; recomp_jump(c, 0x9d21a5u); return;
}
__attribute__((noinline)) void fn_009d21a5(X86 *RECOMP_CTX c) {
    wr32(0xb4b730u, (uint32_t)(c->r[0]));  /* 009d21a5 MOV dword ptr [0xb4b730],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d21aa RET */
}
__attribute__((noinline)) void fn_009d21b0(X86 *RECOMP_CTX c) {
    {   /* 009d21b0 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d21b5u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9d21b0u; recomp_jump(c, 0x9d21b5u); return;
}
__attribute__((noinline)) void fn_009d21b5(X86 *RECOMP_CTX c) {
    wr32(0xb4b718u, (uint32_t)(c->r[0]));  /* 009d21b5 MOV dword ptr [0xb4b718],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d21ba RET */
}
__attribute__((noinline)) void fn_009d21c0(X86 *RECOMP_CTX c) {
    {   /* 009d21c0 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d21c5u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9d21c0u; recomp_jump(c, 0x9d21c5u); return;
}
__attribute__((noinline)) void fn_009d21c5(X86 *RECOMP_CTX c) {
    wr32(0xb4b6e4u, (uint32_t)(c->r[0]));  /* 009d21c5 MOV dword ptr [0xb4b6e4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d21ca RET */
}
__attribute__((noinline)) void fn_009d21d0(X86 *RECOMP_CTX c) {
    {   /* 009d21d0 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d21d5u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9d21d0u; recomp_jump(c, 0x9d21d5u); return;
}
__attribute__((noinline)) void fn_009d21d5(X86 *RECOMP_CTX c) {
    wr32(0xb4b728u, (uint32_t)(c->r[0]));  /* 009d21d5 MOV dword ptr [0xb4b728],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d21da RET */
}
__attribute__((noinline)) void fn_009d21e0(X86 *RECOMP_CTX c) {
    {   /* 009d21e0 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d21e5u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9d21e0u; recomp_jump(c, 0x9d21e5u); return;
}
__attribute__((noinline)) void fn_009d21e5(X86 *RECOMP_CTX c) {
    wr32(0xb4b6dcu, (uint32_t)(c->r[0]));  /* 009d21e5 MOV dword ptr [0xb4b6dc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d21ea RET */
}
__attribute__((noinline)) void fn_009d21f0(X86 *RECOMP_CTX c) {
    {   /* 009d21f0 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d21f5u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9d21f0u; recomp_jump(c, 0x9d21f5u); return;
}
__attribute__((noinline)) void fn_009d21f5(X86 *RECOMP_CTX c) {
    wr32(0xb4b6f8u, (uint32_t)(c->r[0]));  /* 009d21f5 MOV dword ptr [0xb4b6f8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d21fa RET */
}
__attribute__((noinline)) void fn_009d2200(X86 *RECOMP_CTX c) {
    {   /* 009d2200 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d2205u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9d2200u; recomp_jump(c, 0x9d2205u); return;
}
__attribute__((noinline)) void fn_009d2205(X86 *RECOMP_CTX c) {
    wr32(0xb4b710u, (uint32_t)(c->r[0]));  /* 009d2205 MOV dword ptr [0xb4b710],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d220a RET */
}
__attribute__((noinline)) void fn_009d2210(X86 *RECOMP_CTX c) {
    {   /* 009d2210 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d2215u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9d2210u; recomp_jump(c, 0x9d2215u); return;
}
__attribute__((noinline)) void fn_009d2215(X86 *RECOMP_CTX c) {
    wr32(0xb4b70cu, (uint32_t)(c->r[0]));  /* 009d2215 MOV dword ptr [0xb4b70c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d221a RET */
}
__attribute__((noinline)) void fn_009d2220(X86 *RECOMP_CTX c) {
    {   /* 009d2220 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d2225u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9d2220u; recomp_jump(c, 0x9d2225u); return;
}
__attribute__((noinline)) void fn_009d2225(X86 *RECOMP_CTX c) {
    wr32(0xb4b714u, (uint32_t)(c->r[0]));  /* 009d2225 MOV dword ptr [0xb4b714],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d222a RET */
}
__attribute__((noinline)) void fn_009d2230(X86 *RECOMP_CTX c) {
    {   /* 009d2230 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d2235u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9d2230u; recomp_jump(c, 0x9d2235u); return;
}
__attribute__((noinline)) void fn_009d2235(X86 *RECOMP_CTX c) {
    wr32(0xb4b700u, (uint32_t)(c->r[0]));  /* 009d2235 MOV dword ptr [0xb4b700],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d223a RET */
}
__attribute__((noinline)) void fn_009d2240(X86 *RECOMP_CTX c) {
    {   /* 009d2240 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d2245u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9d2240u; recomp_jump(c, 0x9d2245u); return;
}
__attribute__((noinline)) void fn_009d2245(X86 *RECOMP_CTX c) {
    wr32(0xb4b6ecu, (uint32_t)(c->r[0]));  /* 009d2245 MOV dword ptr [0xb4b6ec],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d224a RET */
}
__attribute__((noinline)) void fn_009d2250(X86 *RECOMP_CTX c) {
    {   /* 009d2250 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d2255u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9d2250u; recomp_jump(c, 0x9d2255u); return;
}
__attribute__((noinline)) void fn_009d2255(X86 *RECOMP_CTX c) {
    wr32(0xb4b71cu, (uint32_t)(c->r[0]));  /* 009d2255 MOV dword ptr [0xb4b71c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d225a RET */
}
__attribute__((noinline)) void fn_009d2260(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb4b724u;  /* 009d2260 MOV ECX,0xb4b724 */
    c->eip = 0x9d2265u; recomp_jump(c, 0x6f0c20u); return;  /* 009d2265 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009d2270(X86 *RECOMP_CTX c) {
    {   /* 009d2270 PUSH 0xb4d140 */
        uint32_t v_ = 0xb4d140u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d2275 PUSH 0xa399c4 */
        uint32_t v_ = 0xa399c4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4b704u;  /* 009d227a MOV ECX,0xb4b704 */
    {   /* 009d227f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d2284u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9d227fu; recomp_jump(c, 0x9d2284u); return;
}
__attribute__((noinline)) void fn_009d2284(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d2284 RET */
}
__attribute__((noinline)) void fn_009d2290(X86 *RECOMP_CTX c) {
    {   /* 009d2290 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d2295u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9d2290u; recomp_jump(c, 0x9d2295u); return;
}
__attribute__((noinline)) void fn_009d2295(X86 *RECOMP_CTX c) {
    wr32(0xb4b75cu, (uint32_t)(c->r[0]));  /* 009d2295 MOV dword ptr [0xb4b75c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d229a RET */
}
__attribute__((noinline)) void fn_009d22a0(X86 *RECOMP_CTX c) {
    {   /* 009d22a0 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d22a5u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9d22a0u; recomp_jump(c, 0x9d22a5u); return;
}
__attribute__((noinline)) void fn_009d22a5(X86 *RECOMP_CTX c) {
    wr32(0xb4b740u, (uint32_t)(c->r[0]));  /* 009d22a5 MOV dword ptr [0xb4b740],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d22aa RET */
}
__attribute__((noinline)) void fn_009d22b0(X86 *RECOMP_CTX c) {
    {   /* 009d22b0 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d22b5u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9d22b0u; recomp_jump(c, 0x9d22b5u); return;
}
__attribute__((noinline)) void fn_009d22b5(X86 *RECOMP_CTX c) {
    wr32(0xb4b758u, (uint32_t)(c->r[0]));  /* 009d22b5 MOV dword ptr [0xb4b758],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d22ba RET */
}
__attribute__((noinline)) void fn_009d22c0(X86 *RECOMP_CTX c) {
    {   /* 009d22c0 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d22c5u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9d22c0u; recomp_jump(c, 0x9d22c5u); return;
}
__attribute__((noinline)) void fn_009d22c5(X86 *RECOMP_CTX c) {
    wr32(0xb4b780u, (uint32_t)(c->r[0]));  /* 009d22c5 MOV dword ptr [0xb4b780],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d22ca RET */
}
__attribute__((noinline)) void fn_009d22d0(X86 *RECOMP_CTX c) {
    {   /* 009d22d0 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d22d5u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9d22d0u; recomp_jump(c, 0x9d22d5u); return;
}
__attribute__((noinline)) void fn_009d22d5(X86 *RECOMP_CTX c) {
    wr32(0xb4b764u, (uint32_t)(c->r[0]));  /* 009d22d5 MOV dword ptr [0xb4b764],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d22da RET */
}
__attribute__((noinline)) void fn_009d22e0(X86 *RECOMP_CTX c) {
    {   /* 009d22e0 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d22e5u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9d22e0u; recomp_jump(c, 0x9d22e5u); return;
}
__attribute__((noinline)) void fn_009d22e5(X86 *RECOMP_CTX c) {
    wr32(0xb4b73cu, (uint32_t)(c->r[0]));  /* 009d22e5 MOV dword ptr [0xb4b73c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d22ea RET */
}
__attribute__((noinline)) void fn_009d22f0(X86 *RECOMP_CTX c) {
    {   /* 009d22f0 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d22f5u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9d22f0u; recomp_jump(c, 0x9d22f5u); return;
}
__attribute__((noinline)) void fn_009d22f5(X86 *RECOMP_CTX c) {
    wr32(0xb4b78cu, (uint32_t)(c->r[0]));  /* 009d22f5 MOV dword ptr [0xb4b78c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d22fa RET */
}
__attribute__((noinline)) void fn_009d2300(X86 *RECOMP_CTX c) {
    {   /* 009d2300 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d2305u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9d2300u; recomp_jump(c, 0x9d2305u); return;
}
__attribute__((noinline)) void fn_009d2305(X86 *RECOMP_CTX c) {
    wr32(0xb4b748u, (uint32_t)(c->r[0]));  /* 009d2305 MOV dword ptr [0xb4b748],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d230a RET */
}
__attribute__((noinline)) void fn_009d2310(X86 *RECOMP_CTX c) {
    {   /* 009d2310 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d2315u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9d2310u; recomp_jump(c, 0x9d2315u); return;
}
__attribute__((noinline)) void fn_009d2315(X86 *RECOMP_CTX c) {
    wr32(0xb4b750u, (uint32_t)(c->r[0]));  /* 009d2315 MOV dword ptr [0xb4b750],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d231a RET */
}
__attribute__((noinline)) void fn_009d2320(X86 *RECOMP_CTX c) {
    {   /* 009d2320 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d2325u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9d2320u; recomp_jump(c, 0x9d2325u); return;
}
__attribute__((noinline)) void fn_009d2325(X86 *RECOMP_CTX c) {
    wr32(0xb4b790u, (uint32_t)(c->r[0]));  /* 009d2325 MOV dword ptr [0xb4b790],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d232a RET */
}
__attribute__((noinline)) void fn_009d2330(X86 *RECOMP_CTX c) {
    {   /* 009d2330 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d2335u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9d2330u; recomp_jump(c, 0x9d2335u); return;
}
__attribute__((noinline)) void fn_009d2335(X86 *RECOMP_CTX c) {
    wr32(0xb4b778u, (uint32_t)(c->r[0]));  /* 009d2335 MOV dword ptr [0xb4b778],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d233a RET */
}
__attribute__((noinline)) void fn_009d2340(X86 *RECOMP_CTX c) {
    {   /* 009d2340 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d2345u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9d2340u; recomp_jump(c, 0x9d2345u); return;
}
__attribute__((noinline)) void fn_009d2345(X86 *RECOMP_CTX c) {
    wr32(0xb4b74cu, (uint32_t)(c->r[0]));  /* 009d2345 MOV dword ptr [0xb4b74c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d234a RET */
}
__attribute__((noinline)) void fn_009d2350(X86 *RECOMP_CTX c) {
    {   /* 009d2350 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d2355u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9d2350u; recomp_jump(c, 0x9d2355u); return;
}
__attribute__((noinline)) void fn_009d2355(X86 *RECOMP_CTX c) {
    wr32(0xb4b788u, (uint32_t)(c->r[0]));  /* 009d2355 MOV dword ptr [0xb4b788],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d235a RET */
}
__attribute__((noinline)) void fn_009d2360(X86 *RECOMP_CTX c) {
    {   /* 009d2360 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d2365u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9d2360u; recomp_jump(c, 0x9d2365u); return;
}
__attribute__((noinline)) void fn_009d2365(X86 *RECOMP_CTX c) {
    wr32(0xb4b744u, (uint32_t)(c->r[0]));  /* 009d2365 MOV dword ptr [0xb4b744],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d236a RET */
}
__attribute__((noinline)) void fn_009d2370(X86 *RECOMP_CTX c) {
    {   /* 009d2370 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d2375u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9d2370u; recomp_jump(c, 0x9d2375u); return;
}
__attribute__((noinline)) void fn_009d2375(X86 *RECOMP_CTX c) {
    wr32(0xb4b760u, (uint32_t)(c->r[0]));  /* 009d2375 MOV dword ptr [0xb4b760],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d237a RET */
}
__attribute__((noinline)) void fn_009d2380(X86 *RECOMP_CTX c) {
    {   /* 009d2380 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d2385u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9d2380u; recomp_jump(c, 0x9d2385u); return;
}
__attribute__((noinline)) void fn_009d2385(X86 *RECOMP_CTX c) {
    wr32(0xb4b770u, (uint32_t)(c->r[0]));  /* 009d2385 MOV dword ptr [0xb4b770],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d238a RET */
}
__attribute__((noinline)) void fn_009d2390(X86 *RECOMP_CTX c) {
    {   /* 009d2390 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d2395u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9d2390u; recomp_jump(c, 0x9d2395u); return;
}
__attribute__((noinline)) void fn_009d2395(X86 *RECOMP_CTX c) {
    wr32(0xb4b76cu, (uint32_t)(c->r[0]));  /* 009d2395 MOV dword ptr [0xb4b76c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d239a RET */
}
__attribute__((noinline)) void fn_009d23a0(X86 *RECOMP_CTX c) {
    {   /* 009d23a0 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d23a5u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9d23a0u; recomp_jump(c, 0x9d23a5u); return;
}
__attribute__((noinline)) void fn_009d23a5(X86 *RECOMP_CTX c) {
    wr32(0xb4b774u, (uint32_t)(c->r[0]));  /* 009d23a5 MOV dword ptr [0xb4b774],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d23aa RET */
}
__attribute__((noinline)) void fn_009d23b0(X86 *RECOMP_CTX c) {
    {   /* 009d23b0 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d23b5u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9d23b0u; recomp_jump(c, 0x9d23b5u); return;
}
__attribute__((noinline)) void fn_009d23b5(X86 *RECOMP_CTX c) {
    wr32(0xb4b768u, (uint32_t)(c->r[0]));  /* 009d23b5 MOV dword ptr [0xb4b768],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d23ba RET */
}
__attribute__((noinline)) void fn_009d23c0(X86 *RECOMP_CTX c) {
    {   /* 009d23c0 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d23c5u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9d23c0u; recomp_jump(c, 0x9d23c5u); return;
}
__attribute__((noinline)) void fn_009d23c5(X86 *RECOMP_CTX c) {
    wr32(0xb4b754u, (uint32_t)(c->r[0]));  /* 009d23c5 MOV dword ptr [0xb4b754],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d23ca RET */
}
__attribute__((noinline)) void fn_009d23d0(X86 *RECOMP_CTX c) {
    {   /* 009d23d0 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d23d5u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9d23d0u; recomp_jump(c, 0x9d23d5u); return;
}
__attribute__((noinline)) void fn_009d23d5(X86 *RECOMP_CTX c) {
    wr32(0xb4b77cu, (uint32_t)(c->r[0]));  /* 009d23d5 MOV dword ptr [0xb4b77c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d23da RET */
}
__attribute__((noinline)) void fn_009d23e0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb4b784u;  /* 009d23e0 MOV ECX,0xb4b784 */
    c->eip = 0x9d23e5u; recomp_jump(c, 0x6f0c20u); return;  /* 009d23e5 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009d23f0(X86 *RECOMP_CTX c) {
    {   /* 009d23f0 PUSH 0xae7d38 */
        uint32_t v_ = 0xae7d38u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d23f5 PUSH 0xa399d8 */
        uint32_t v_ = 0xa399d8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4b734u;  /* 009d23fa MOV ECX,0xb4b734 */
    {   /* 009d23ff CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d2404u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9d23ffu; recomp_jump(c, 0x9d2404u); return;
}
__attribute__((noinline)) void fn_009d2404(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d2404 RET */
}
__attribute__((noinline)) void fn_009d2410(X86 *RECOMP_CTX c) {
    {   /* 009d2410 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d2415u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9d2410u; recomp_jump(c, 0x9d2415u); return;
}
__attribute__((noinline)) void fn_009d2415(X86 *RECOMP_CTX c) {
    wr32(0xb4b7bcu, (uint32_t)(c->r[0]));  /* 009d2415 MOV dword ptr [0xb4b7bc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d241a RET */
}
__attribute__((noinline)) void fn_009d2420(X86 *RECOMP_CTX c) {
    {   /* 009d2420 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d2425u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9d2420u; recomp_jump(c, 0x9d2425u); return;
}
__attribute__((noinline)) void fn_009d2425(X86 *RECOMP_CTX c) {
    wr32(0xb4b798u, (uint32_t)(c->r[0]));  /* 009d2425 MOV dword ptr [0xb4b798],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d242a RET */
}
__attribute__((noinline)) void fn_009d2430(X86 *RECOMP_CTX c) {
    {   /* 009d2430 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d2435u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9d2430u; recomp_jump(c, 0x9d2435u); return;
}
__attribute__((noinline)) void fn_009d2435(X86 *RECOMP_CTX c) {
    wr32(0xb4b7b8u, (uint32_t)(c->r[0]));  /* 009d2435 MOV dword ptr [0xb4b7b8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d243a RET */
}
__attribute__((noinline)) void fn_009d2440(X86 *RECOMP_CTX c) {
    {   /* 009d2440 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d2445u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9d2440u; recomp_jump(c, 0x9d2445u); return;
}
__attribute__((noinline)) void fn_009d2445(X86 *RECOMP_CTX c) {
    wr32(0xb4b7e0u, (uint32_t)(c->r[0]));  /* 009d2445 MOV dword ptr [0xb4b7e0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d244a RET */
}
__attribute__((noinline)) void fn_009d2450(X86 *RECOMP_CTX c) {
    {   /* 009d2450 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d2455u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9d2450u; recomp_jump(c, 0x9d2455u); return;
}
__attribute__((noinline)) void fn_009d2455(X86 *RECOMP_CTX c) {
    wr32(0xb4b7c4u, (uint32_t)(c->r[0]));  /* 009d2455 MOV dword ptr [0xb4b7c4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d245a RET */
}
__attribute__((noinline)) void fn_009d2460(X86 *RECOMP_CTX c) {
    {   /* 009d2460 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d2465u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9d2460u; recomp_jump(c, 0x9d2465u); return;
}
__attribute__((noinline)) void fn_009d2465(X86 *RECOMP_CTX c) {
    wr32(0xb4b794u, (uint32_t)(c->r[0]));  /* 009d2465 MOV dword ptr [0xb4b794],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d246a RET */
}
__attribute__((noinline)) void fn_009d2470(X86 *RECOMP_CTX c) {
    {   /* 009d2470 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d2475u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9d2470u; recomp_jump(c, 0x9d2475u); return;
}
__attribute__((noinline)) void fn_009d2475(X86 *RECOMP_CTX c) {
    wr32(0xb4b7ecu, (uint32_t)(c->r[0]));  /* 009d2475 MOV dword ptr [0xb4b7ec],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d247a RET */
}
__attribute__((noinline)) void fn_009d2480(X86 *RECOMP_CTX c) {
    {   /* 009d2480 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d2485u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9d2480u; recomp_jump(c, 0x9d2485u); return;
}
__attribute__((noinline)) void fn_009d2485(X86 *RECOMP_CTX c) {
    wr32(0xb4b7a0u, (uint32_t)(c->r[0]));  /* 009d2485 MOV dword ptr [0xb4b7a0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d248a RET */
}
__attribute__((noinline)) void fn_009d2490(X86 *RECOMP_CTX c) {
    {   /* 009d2490 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d2495u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9d2490u; recomp_jump(c, 0x9d2495u); return;
}
__attribute__((noinline)) void fn_009d2495(X86 *RECOMP_CTX c) {
    wr32(0xb4b7b0u, (uint32_t)(c->r[0]));  /* 009d2495 MOV dword ptr [0xb4b7b0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d249a RET */
}
__attribute__((noinline)) void fn_009d24a0(X86 *RECOMP_CTX c) {
    {   /* 009d24a0 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d24a5u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9d24a0u; recomp_jump(c, 0x9d24a5u); return;
}
__attribute__((noinline)) void fn_009d24a5(X86 *RECOMP_CTX c) {
    wr32(0xb4b7f0u, (uint32_t)(c->r[0]));  /* 009d24a5 MOV dword ptr [0xb4b7f0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d24aa RET */
}
__attribute__((noinline)) void fn_009d24b0(X86 *RECOMP_CTX c) {
    {   /* 009d24b0 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d24b5u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9d24b0u; recomp_jump(c, 0x9d24b5u); return;
}
__attribute__((noinline)) void fn_009d24b5(X86 *RECOMP_CTX c) {
    wr32(0xb4b7d8u, (uint32_t)(c->r[0]));  /* 009d24b5 MOV dword ptr [0xb4b7d8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d24ba RET */
}
__attribute__((noinline)) void fn_009d24c0(X86 *RECOMP_CTX c) {
    {   /* 009d24c0 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d24c5u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9d24c0u; recomp_jump(c, 0x9d24c5u); return;
}
__attribute__((noinline)) void fn_009d24c5(X86 *RECOMP_CTX c) {
    wr32(0xb4b7a4u, (uint32_t)(c->r[0]));  /* 009d24c5 MOV dword ptr [0xb4b7a4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d24ca RET */
}
__attribute__((noinline)) void fn_009d24d0(X86 *RECOMP_CTX c) {
    {   /* 009d24d0 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d24d5u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9d24d0u; recomp_jump(c, 0x9d24d5u); return;
}
__attribute__((noinline)) void fn_009d24d5(X86 *RECOMP_CTX c) {
    wr32(0xb4b7e8u, (uint32_t)(c->r[0]));  /* 009d24d5 MOV dword ptr [0xb4b7e8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d24da RET */
}
__attribute__((noinline)) void fn_009d24e0(X86 *RECOMP_CTX c) {
    {   /* 009d24e0 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d24e5u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9d24e0u; recomp_jump(c, 0x9d24e5u); return;
}
__attribute__((noinline)) void fn_009d24e5(X86 *RECOMP_CTX c) {
    wr32(0xb4b79cu, (uint32_t)(c->r[0]));  /* 009d24e5 MOV dword ptr [0xb4b79c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d24ea RET */
}
__attribute__((noinline)) void fn_009d24f0(X86 *RECOMP_CTX c) {
    {   /* 009d24f0 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d24f5u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9d24f0u; recomp_jump(c, 0x9d24f5u); return;
}
__attribute__((noinline)) void fn_009d24f5(X86 *RECOMP_CTX c) {
    wr32(0xb4b7c0u, (uint32_t)(c->r[0]));  /* 009d24f5 MOV dword ptr [0xb4b7c0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d24fa RET */
}
__attribute__((noinline)) void fn_009d2500(X86 *RECOMP_CTX c) {
    {   /* 009d2500 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d2505u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9d2500u; recomp_jump(c, 0x9d2505u); return;
}
__attribute__((noinline)) void fn_009d2505(X86 *RECOMP_CTX c) {
    wr32(0xb4b7d0u, (uint32_t)(c->r[0]));  /* 009d2505 MOV dword ptr [0xb4b7d0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d250a RET */
}
__attribute__((noinline)) void fn_009d2510(X86 *RECOMP_CTX c) {
    {   /* 009d2510 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d2515u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9d2510u; recomp_jump(c, 0x9d2515u); return;
}
__attribute__((noinline)) void fn_009d2515(X86 *RECOMP_CTX c) {
    wr32(0xb4b7ccu, (uint32_t)(c->r[0]));  /* 009d2515 MOV dword ptr [0xb4b7cc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d251a RET */
}
__attribute__((noinline)) void fn_009d2520(X86 *RECOMP_CTX c) {
    {   /* 009d2520 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d2525u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9d2520u; recomp_jump(c, 0x9d2525u); return;
}
__attribute__((noinline)) void fn_009d2525(X86 *RECOMP_CTX c) {
    wr32(0xb4b7d4u, (uint32_t)(c->r[0]));  /* 009d2525 MOV dword ptr [0xb4b7d4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d252a RET */
}
__attribute__((noinline)) void fn_009d2530(X86 *RECOMP_CTX c) {
    {   /* 009d2530 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d2535u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9d2530u; recomp_jump(c, 0x9d2535u); return;
}
__attribute__((noinline)) void fn_009d2535(X86 *RECOMP_CTX c) {
    wr32(0xb4b7c8u, (uint32_t)(c->r[0]));  /* 009d2535 MOV dword ptr [0xb4b7c8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d253a RET */
}
__attribute__((noinline)) void fn_009d2540(X86 *RECOMP_CTX c) {
    {   /* 009d2540 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d2545u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9d2540u; recomp_jump(c, 0x9d2545u); return;
}
__attribute__((noinline)) void fn_009d2545(X86 *RECOMP_CTX c) {
    wr32(0xb4b7b4u, (uint32_t)(c->r[0]));  /* 009d2545 MOV dword ptr [0xb4b7b4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d254a RET */
}
__attribute__((noinline)) void fn_009d2550(X86 *RECOMP_CTX c) {
    {   /* 009d2550 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d2555u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9d2550u; recomp_jump(c, 0x9d2555u); return;
}
__attribute__((noinline)) void fn_009d2555(X86 *RECOMP_CTX c) {
    wr32(0xb4b7dcu, (uint32_t)(c->r[0]));  /* 009d2555 MOV dword ptr [0xb4b7dc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d255a RET */
}
__attribute__((noinline)) void fn_009d2560(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb4b7e4u;  /* 009d2560 MOV ECX,0xb4b7e4 */
    c->eip = 0x9d2565u; recomp_jump(c, 0x6f0c20u); return;  /* 009d2565 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009d2570(X86 *RECOMP_CTX c) {
    {   /* 009d2570 PUSH 0xb48a0c */
        uint32_t v_ = 0xb48a0cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d2575 PUSH 0xa399e4 */
        uint32_t v_ = 0xa399e4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4b7a8u;  /* 009d257a MOV ECX,0xb4b7a8 */
    {   /* 009d257f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d2584u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9d257fu; recomp_jump(c, 0x9d2584u); return;
}
__attribute__((noinline)) void fn_009d2584(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d2584 RET */
}
__attribute__((noinline)) void fn_009d2590(X86 *RECOMP_CTX c) {
    {   /* 009d2590 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d2595u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9d2590u; recomp_jump(c, 0x9d2595u); return;
}
__attribute__((noinline)) void fn_009d2595(X86 *RECOMP_CTX c) {
    wr32(0xb4b81cu, (uint32_t)(c->r[0]));  /* 009d2595 MOV dword ptr [0xb4b81c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d259a RET */
}
__attribute__((noinline)) void fn_009d25a0(X86 *RECOMP_CTX c) {
    {   /* 009d25a0 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d25a5u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9d25a0u; recomp_jump(c, 0x9d25a5u); return;
}
__attribute__((noinline)) void fn_009d25a5(X86 *RECOMP_CTX c) {
    wr32(0xb4b800u, (uint32_t)(c->r[0]));  /* 009d25a5 MOV dword ptr [0xb4b800],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d25aa RET */
}
__attribute__((noinline)) void fn_009d25b0(X86 *RECOMP_CTX c) {
    {   /* 009d25b0 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d25b5u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9d25b0u; recomp_jump(c, 0x9d25b5u); return;
}
__attribute__((noinline)) void fn_009d25b5(X86 *RECOMP_CTX c) {
    wr32(0xb4b818u, (uint32_t)(c->r[0]));  /* 009d25b5 MOV dword ptr [0xb4b818],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d25ba RET */
}
__attribute__((noinline)) void fn_009d25c0(X86 *RECOMP_CTX c) {
    {   /* 009d25c0 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d25c5u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9d25c0u; recomp_jump(c, 0x9d25c5u); return;
}
__attribute__((noinline)) void fn_009d25c5(X86 *RECOMP_CTX c) {
    wr32(0xb4b840u, (uint32_t)(c->r[0]));  /* 009d25c5 MOV dword ptr [0xb4b840],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d25ca RET */
}
__attribute__((noinline)) void fn_009d25d0(X86 *RECOMP_CTX c) {
    {   /* 009d25d0 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d25d5u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9d25d0u; recomp_jump(c, 0x9d25d5u); return;
}
__attribute__((noinline)) void fn_009d25d5(X86 *RECOMP_CTX c) {
    wr32(0xb4b824u, (uint32_t)(c->r[0]));  /* 009d25d5 MOV dword ptr [0xb4b824],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d25da RET */
}
__attribute__((noinline)) void fn_009d25e0(X86 *RECOMP_CTX c) {
    {   /* 009d25e0 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d25e5u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9d25e0u; recomp_jump(c, 0x9d25e5u); return;
}
__attribute__((noinline)) void fn_009d25e5(X86 *RECOMP_CTX c) {
    wr32(0xb4b7fcu, (uint32_t)(c->r[0]));  /* 009d25e5 MOV dword ptr [0xb4b7fc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d25ea RET */
}
__attribute__((noinline)) void fn_009d25f0(X86 *RECOMP_CTX c) {
    {   /* 009d25f0 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d25f5u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9d25f0u; recomp_jump(c, 0x9d25f5u); return;
}
__attribute__((noinline)) void fn_009d25f5(X86 *RECOMP_CTX c) {
    wr32(0xb4b84cu, (uint32_t)(c->r[0]));  /* 009d25f5 MOV dword ptr [0xb4b84c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d25fa RET */
}
__attribute__((noinline)) void fn_009d2600(X86 *RECOMP_CTX c) {
    {   /* 009d2600 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d2605u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9d2600u; recomp_jump(c, 0x9d2605u); return;
}
__attribute__((noinline)) void fn_009d2605(X86 *RECOMP_CTX c) {
    wr32(0xb4b808u, (uint32_t)(c->r[0]));  /* 009d2605 MOV dword ptr [0xb4b808],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d260a RET */
}
__attribute__((noinline)) void fn_009d2610(X86 *RECOMP_CTX c) {
    {   /* 009d2610 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d2615u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9d2610u; recomp_jump(c, 0x9d2615u); return;
}
__attribute__((noinline)) void fn_009d2615(X86 *RECOMP_CTX c) {
    wr32(0xb4b810u, (uint32_t)(c->r[0]));  /* 009d2615 MOV dword ptr [0xb4b810],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d261a RET */
}
__attribute__((noinline)) void fn_009d2620(X86 *RECOMP_CTX c) {
    {   /* 009d2620 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d2625u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9d2620u; recomp_jump(c, 0x9d2625u); return;
}
__attribute__((noinline)) void fn_009d2625(X86 *RECOMP_CTX c) {
    wr32(0xb4b850u, (uint32_t)(c->r[0]));  /* 009d2625 MOV dword ptr [0xb4b850],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d262a RET */
}
__attribute__((noinline)) void fn_009d2630(X86 *RECOMP_CTX c) {
    {   /* 009d2630 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d2635u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9d2630u; recomp_jump(c, 0x9d2635u); return;
}
__attribute__((noinline)) void fn_009d2635(X86 *RECOMP_CTX c) {
    wr32(0xb4b838u, (uint32_t)(c->r[0]));  /* 009d2635 MOV dword ptr [0xb4b838],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d263a RET */
}
__attribute__((noinline)) void fn_009d2640(X86 *RECOMP_CTX c) {
    {   /* 009d2640 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d2645u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9d2640u; recomp_jump(c, 0x9d2645u); return;
}
__attribute__((noinline)) void fn_009d2645(X86 *RECOMP_CTX c) {
    wr32(0xb4b80cu, (uint32_t)(c->r[0]));  /* 009d2645 MOV dword ptr [0xb4b80c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d264a RET */
}
__attribute__((noinline)) void fn_009d2650(X86 *RECOMP_CTX c) {
    {   /* 009d2650 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d2655u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9d2650u; recomp_jump(c, 0x9d2655u); return;
}
__attribute__((noinline)) void fn_009d2655(X86 *RECOMP_CTX c) {
    wr32(0xb4b848u, (uint32_t)(c->r[0]));  /* 009d2655 MOV dword ptr [0xb4b848],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d265a RET */
}
__attribute__((noinline)) void fn_009d2660(X86 *RECOMP_CTX c) {
    {   /* 009d2660 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d2665u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9d2660u; recomp_jump(c, 0x9d2665u); return;
}
__attribute__((noinline)) void fn_009d2665(X86 *RECOMP_CTX c) {
    wr32(0xb4b804u, (uint32_t)(c->r[0]));  /* 009d2665 MOV dword ptr [0xb4b804],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d266a RET */
}
__attribute__((noinline)) void fn_009d2670(X86 *RECOMP_CTX c) {
    {   /* 009d2670 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d2675u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9d2670u; recomp_jump(c, 0x9d2675u); return;
}
__attribute__((noinline)) void fn_009d2675(X86 *RECOMP_CTX c) {
    wr32(0xb4b820u, (uint32_t)(c->r[0]));  /* 009d2675 MOV dword ptr [0xb4b820],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d267a RET */
}
__attribute__((noinline)) void fn_009d2680(X86 *RECOMP_CTX c) {
    {   /* 009d2680 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d2685u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9d2680u; recomp_jump(c, 0x9d2685u); return;
}
__attribute__((noinline)) void fn_009d2685(X86 *RECOMP_CTX c) {
    wr32(0xb4b830u, (uint32_t)(c->r[0]));  /* 009d2685 MOV dword ptr [0xb4b830],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d268a RET */
}
__attribute__((noinline)) void fn_009d2690(X86 *RECOMP_CTX c) {
    {   /* 009d2690 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d2695u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9d2690u; recomp_jump(c, 0x9d2695u); return;
}
__attribute__((noinline)) void fn_009d2695(X86 *RECOMP_CTX c) {
    wr32(0xb4b82cu, (uint32_t)(c->r[0]));  /* 009d2695 MOV dword ptr [0xb4b82c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d269a RET */
}
__attribute__((noinline)) void fn_009d26a0(X86 *RECOMP_CTX c) {
    {   /* 009d26a0 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d26a5u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9d26a0u; recomp_jump(c, 0x9d26a5u); return;
}
__attribute__((noinline)) void fn_009d26a5(X86 *RECOMP_CTX c) {
    wr32(0xb4b834u, (uint32_t)(c->r[0]));  /* 009d26a5 MOV dword ptr [0xb4b834],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d26aa RET */
}
__attribute__((noinline)) void fn_009d26b0(X86 *RECOMP_CTX c) {
    {   /* 009d26b0 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d26b5u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9d26b0u; recomp_jump(c, 0x9d26b5u); return;
}
__attribute__((noinline)) void fn_009d26b5(X86 *RECOMP_CTX c) {
    wr32(0xb4b828u, (uint32_t)(c->r[0]));  /* 009d26b5 MOV dword ptr [0xb4b828],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d26ba RET */
}
__attribute__((noinline)) void fn_009d26c0(X86 *RECOMP_CTX c) {
    {   /* 009d26c0 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d26c5u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9d26c0u; recomp_jump(c, 0x9d26c5u); return;
}
__attribute__((noinline)) void fn_009d26c5(X86 *RECOMP_CTX c) {
    wr32(0xb4b814u, (uint32_t)(c->r[0]));  /* 009d26c5 MOV dword ptr [0xb4b814],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d26ca RET */
}
__attribute__((noinline)) void fn_009d26d0(X86 *RECOMP_CTX c) {
    {   /* 009d26d0 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d26d5u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9d26d0u; recomp_jump(c, 0x9d26d5u); return;
}
__attribute__((noinline)) void fn_009d26d5(X86 *RECOMP_CTX c) {
    wr32(0xb4b83cu, (uint32_t)(c->r[0]));  /* 009d26d5 MOV dword ptr [0xb4b83c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d26da RET */
}
__attribute__((noinline)) void fn_009d26e0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb4b844u;  /* 009d26e0 MOV ECX,0xb4b844 */
    c->eip = 0x9d26e5u; recomp_jump(c, 0x6f0c20u); return;  /* 009d26e5 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009d26f0(X86 *RECOMP_CTX c) {
    {   /* 009d26f0 PUSH 0xb48a6c */
        uint32_t v_ = 0xb48a6cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d26f5 PUSH 0xa39a18 */
        uint32_t v_ = 0xa39a18u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4b7f4u;  /* 009d26fa MOV ECX,0xb4b7f4 */
    {   /* 009d26ff CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d2704u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9d26ffu; recomp_jump(c, 0x9d2704u); return;
}
__attribute__((noinline)) void fn_009d2704(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d2704 RET */
}
__attribute__((noinline)) void fn_009d2710(X86 *RECOMP_CTX c) {
    {   /* 009d2710 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d2715u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9d2710u; recomp_jump(c, 0x9d2715u); return;
}
__attribute__((noinline)) void fn_009d2715(X86 *RECOMP_CTX c) {
    wr32(0xb4b874u, (uint32_t)(c->r[0]));  /* 009d2715 MOV dword ptr [0xb4b874],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d271a RET */
}
__attribute__((noinline)) void fn_009d2720(X86 *RECOMP_CTX c) {
    {   /* 009d2720 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d2725u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9d2720u; recomp_jump(c, 0x9d2725u); return;
}
__attribute__((noinline)) void fn_009d2725(X86 *RECOMP_CTX c) {
    wr32(0xb4b858u, (uint32_t)(c->r[0]));  /* 009d2725 MOV dword ptr [0xb4b858],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d272a RET */
}
__attribute__((noinline)) void fn_009d2730(X86 *RECOMP_CTX c) {
    {   /* 009d2730 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d2735u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9d2730u; recomp_jump(c, 0x9d2735u); return;
}
__attribute__((noinline)) void fn_009d2735(X86 *RECOMP_CTX c) {
    wr32(0xb4b870u, (uint32_t)(c->r[0]));  /* 009d2735 MOV dword ptr [0xb4b870],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d273a RET */
}
__attribute__((noinline)) void fn_009d2740(X86 *RECOMP_CTX c) {
    {   /* 009d2740 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d2745u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9d2740u; recomp_jump(c, 0x9d2745u); return;
}
__attribute__((noinline)) void fn_009d2745(X86 *RECOMP_CTX c) {
    wr32(0xb4b8a0u, (uint32_t)(c->r[0]));  /* 009d2745 MOV dword ptr [0xb4b8a0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d274a RET */
}
__attribute__((noinline)) void fn_009d2750(X86 *RECOMP_CTX c) {
    {   /* 009d2750 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d2755u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9d2750u; recomp_jump(c, 0x9d2755u); return;
}
__attribute__((noinline)) void fn_009d2755(X86 *RECOMP_CTX c) {
    wr32(0xb4b87cu, (uint32_t)(c->r[0]));  /* 009d2755 MOV dword ptr [0xb4b87c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d275a RET */
}
__attribute__((noinline)) void fn_009d2760(X86 *RECOMP_CTX c) {
    {   /* 009d2760 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d2765u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9d2760u; recomp_jump(c, 0x9d2765u); return;
}
__attribute__((noinline)) void fn_009d2765(X86 *RECOMP_CTX c) {
    wr32(0xb4b854u, (uint32_t)(c->r[0]));  /* 009d2765 MOV dword ptr [0xb4b854],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d276a RET */
}
__attribute__((noinline)) void fn_009d2770(X86 *RECOMP_CTX c) {
    {   /* 009d2770 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d2775u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9d2770u; recomp_jump(c, 0x9d2775u); return;
}
__attribute__((noinline)) void fn_009d2775(X86 *RECOMP_CTX c) {
    wr32(0xb4b8acu, (uint32_t)(c->r[0]));  /* 009d2775 MOV dword ptr [0xb4b8ac],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d277a RET */
}
__attribute__((noinline)) void fn_009d2780(X86 *RECOMP_CTX c) {
    {   /* 009d2780 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d2785u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9d2780u; recomp_jump(c, 0x9d2785u); return;
}
__attribute__((noinline)) void fn_009d2785(X86 *RECOMP_CTX c) {
    wr32(0xb4b860u, (uint32_t)(c->r[0]));  /* 009d2785 MOV dword ptr [0xb4b860],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d278a RET */
}
__attribute__((noinline)) void fn_009d2790(X86 *RECOMP_CTX c) {
    {   /* 009d2790 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d2795u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9d2790u; recomp_jump(c, 0x9d2795u); return;
}
__attribute__((noinline)) void fn_009d2795(X86 *RECOMP_CTX c) {
    wr32(0xb4b868u, (uint32_t)(c->r[0]));  /* 009d2795 MOV dword ptr [0xb4b868],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d279a RET */
}
__attribute__((noinline)) void fn_009d27a0(X86 *RECOMP_CTX c) {
    {   /* 009d27a0 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d27a5u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9d27a0u; recomp_jump(c, 0x9d27a5u); return;
}
__attribute__((noinline)) void fn_009d27a5(X86 *RECOMP_CTX c) {
    wr32(0xb4b8b0u, (uint32_t)(c->r[0]));  /* 009d27a5 MOV dword ptr [0xb4b8b0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d27aa RET */
}
__attribute__((noinline)) void fn_009d27b0(X86 *RECOMP_CTX c) {
    {   /* 009d27b0 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d27b5u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9d27b0u; recomp_jump(c, 0x9d27b5u); return;
}
__attribute__((noinline)) void fn_009d27b5(X86 *RECOMP_CTX c) {
    wr32(0xb4b890u, (uint32_t)(c->r[0]));  /* 009d27b5 MOV dword ptr [0xb4b890],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d27ba RET */
}
__attribute__((noinline)) void fn_009d27c0(X86 *RECOMP_CTX c) {
    {   /* 009d27c0 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d27c5u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9d27c0u; recomp_jump(c, 0x9d27c5u); return;
}
__attribute__((noinline)) void fn_009d27c5(X86 *RECOMP_CTX c) {
    wr32(0xb4b864u, (uint32_t)(c->r[0]));  /* 009d27c5 MOV dword ptr [0xb4b864],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d27ca RET */
}
__attribute__((noinline)) void fn_009d27d0(X86 *RECOMP_CTX c) {
    {   /* 009d27d0 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d27d5u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9d27d0u; recomp_jump(c, 0x9d27d5u); return;
}
__attribute__((noinline)) void fn_009d27d5(X86 *RECOMP_CTX c) {
    wr32(0xb4b8a8u, (uint32_t)(c->r[0]));  /* 009d27d5 MOV dword ptr [0xb4b8a8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d27da RET */
}
__attribute__((noinline)) void fn_009d27e0(X86 *RECOMP_CTX c) {
    {   /* 009d27e0 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d27e5u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9d27e0u; recomp_jump(c, 0x9d27e5u); return;
}
__attribute__((noinline)) void fn_009d27e5(X86 *RECOMP_CTX c) {
    wr32(0xb4b85cu, (uint32_t)(c->r[0]));  /* 009d27e5 MOV dword ptr [0xb4b85c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d27ea RET */
}
__attribute__((noinline)) void fn_009d27f0(X86 *RECOMP_CTX c) {
    {   /* 009d27f0 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d27f5u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9d27f0u; recomp_jump(c, 0x9d27f5u); return;
}
__attribute__((noinline)) void fn_009d27f5(X86 *RECOMP_CTX c) {
    wr32(0xb4b878u, (uint32_t)(c->r[0]));  /* 009d27f5 MOV dword ptr [0xb4b878],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d27fa RET */
}
__attribute__((noinline)) void fn_009d2800(X86 *RECOMP_CTX c) {
    {   /* 009d2800 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d2805u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9d2800u; recomp_jump(c, 0x9d2805u); return;
}
__attribute__((noinline)) void fn_009d2805(X86 *RECOMP_CTX c) {
    wr32(0xb4b888u, (uint32_t)(c->r[0]));  /* 009d2805 MOV dword ptr [0xb4b888],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d280a RET */
}
__attribute__((noinline)) void fn_009d2810(X86 *RECOMP_CTX c) {
    {   /* 009d2810 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d2815u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9d2810u; recomp_jump(c, 0x9d2815u); return;
}
__attribute__((noinline)) void fn_009d2815(X86 *RECOMP_CTX c) {
    wr32(0xb4b884u, (uint32_t)(c->r[0]));  /* 009d2815 MOV dword ptr [0xb4b884],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d281a RET */
}
__attribute__((noinline)) void fn_009d2820(X86 *RECOMP_CTX c) {
    {   /* 009d2820 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d2825u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9d2820u; recomp_jump(c, 0x9d2825u); return;
}
__attribute__((noinline)) void fn_009d2825(X86 *RECOMP_CTX c) {
    wr32(0xb4b88cu, (uint32_t)(c->r[0]));  /* 009d2825 MOV dword ptr [0xb4b88c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d282a RET */
}
__attribute__((noinline)) void fn_009d2830(X86 *RECOMP_CTX c) {
    {   /* 009d2830 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d2835u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9d2830u; recomp_jump(c, 0x9d2835u); return;
}
__attribute__((noinline)) void fn_009d2835(X86 *RECOMP_CTX c) {
    wr32(0xb4b880u, (uint32_t)(c->r[0]));  /* 009d2835 MOV dword ptr [0xb4b880],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d283a RET */
}
__attribute__((noinline)) void fn_009d2840(X86 *RECOMP_CTX c) {
    {   /* 009d2840 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d2845u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9d2840u; recomp_jump(c, 0x9d2845u); return;
}
__attribute__((noinline)) void fn_009d2845(X86 *RECOMP_CTX c) {
    wr32(0xb4b86cu, (uint32_t)(c->r[0]));  /* 009d2845 MOV dword ptr [0xb4b86c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d284a RET */
}
__attribute__((noinline)) void fn_009d2850(X86 *RECOMP_CTX c) {
    {   /* 009d2850 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d2855u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9d2850u; recomp_jump(c, 0x9d2855u); return;
}
__attribute__((noinline)) void fn_009d2855(X86 *RECOMP_CTX c) {
    wr32(0xb4b894u, (uint32_t)(c->r[0]));  /* 009d2855 MOV dword ptr [0xb4b894],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d285a RET */
}
__attribute__((noinline)) void fn_009d2860(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb4b8a4u;  /* 009d2860 MOV ECX,0xb4b8a4 */
    c->eip = 0x9d2865u; recomp_jump(c, 0x6f0c20u); return;  /* 009d2865 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009d2870(X86 *RECOMP_CTX c) {
    {   /* 009d2870 PUSH 0xb48a6c */
        uint32_t v_ = 0xb48a6cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d2875 PUSH 0xa39a38 */
        uint32_t v_ = 0xa39a38u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4b898u;  /* 009d287a MOV ECX,0xb4b898 */
    {   /* 009d287f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d2884u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9d287fu; recomp_jump(c, 0x9d2884u); return;
}
__attribute__((noinline)) void fn_009d2884(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d2884 RET */
}
__attribute__((noinline)) void fn_009d2890(X86 *RECOMP_CTX c) {
    {   /* 009d2890 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d2895u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9d2890u; recomp_jump(c, 0x9d2895u); return;
}
__attribute__((noinline)) void fn_009d2895(X86 *RECOMP_CTX c) {
    wr32(0xb4b8dcu, (uint32_t)(c->r[0]));  /* 009d2895 MOV dword ptr [0xb4b8dc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d289a RET */
}
__attribute__((noinline)) void fn_009d28a0(X86 *RECOMP_CTX c) {
    {   /* 009d28a0 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d28a5u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9d28a0u; recomp_jump(c, 0x9d28a5u); return;
}
__attribute__((noinline)) void fn_009d28a5(X86 *RECOMP_CTX c) {
    wr32(0xb4b8b8u, (uint32_t)(c->r[0]));  /* 009d28a5 MOV dword ptr [0xb4b8b8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d28aa RET */
}
__attribute__((noinline)) void fn_009d28b0(X86 *RECOMP_CTX c) {
    {   /* 009d28b0 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d28b5u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9d28b0u; recomp_jump(c, 0x9d28b5u); return;
}
__attribute__((noinline)) void fn_009d28b5(X86 *RECOMP_CTX c) {
    wr32(0xb4b8d0u, (uint32_t)(c->r[0]));  /* 009d28b5 MOV dword ptr [0xb4b8d0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d28ba RET */
}
__attribute__((noinline)) void fn_009d28c0(X86 *RECOMP_CTX c) {
    {   /* 009d28c0 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d28c5u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9d28c0u; recomp_jump(c, 0x9d28c5u); return;
}
__attribute__((noinline)) void fn_009d28c5(X86 *RECOMP_CTX c) {
    wr32(0xb4b900u, (uint32_t)(c->r[0]));  /* 009d28c5 MOV dword ptr [0xb4b900],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d28ca RET */
}
__attribute__((noinline)) void fn_009d28d0(X86 *RECOMP_CTX c) {
    {   /* 009d28d0 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d28d5u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9d28d0u; recomp_jump(c, 0x9d28d5u); return;
}
__attribute__((noinline)) void fn_009d28d5(X86 *RECOMP_CTX c) {
    wr32(0xb4b8e4u, (uint32_t)(c->r[0]));  /* 009d28d5 MOV dword ptr [0xb4b8e4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d28da RET */
}
__attribute__((noinline)) void fn_009d28e0(X86 *RECOMP_CTX c) {
    {   /* 009d28e0 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d28e5u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9d28e0u; recomp_jump(c, 0x9d28e5u); return;
}
__attribute__((noinline)) void fn_009d28e5(X86 *RECOMP_CTX c) {
    wr32(0xb4b8b4u, (uint32_t)(c->r[0]));  /* 009d28e5 MOV dword ptr [0xb4b8b4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d28ea RET */
}
__attribute__((noinline)) void fn_009d28f0(X86 *RECOMP_CTX c) {
    {   /* 009d28f0 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d28f5u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9d28f0u; recomp_jump(c, 0x9d28f5u); return;
}
__attribute__((noinline)) void fn_009d28f5(X86 *RECOMP_CTX c) {
    wr32(0xb4b90cu, (uint32_t)(c->r[0]));  /* 009d28f5 MOV dword ptr [0xb4b90c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d28fa RET */
}
__attribute__((noinline)) void fn_009d2900(X86 *RECOMP_CTX c) {
    {   /* 009d2900 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d2905u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9d2900u; recomp_jump(c, 0x9d2905u); return;
}
__attribute__((noinline)) void fn_009d2905(X86 *RECOMP_CTX c) {
    wr32(0xb4b8c0u, (uint32_t)(c->r[0]));  /* 009d2905 MOV dword ptr [0xb4b8c0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d290a RET */
}
__attribute__((noinline)) void fn_009d2910(X86 *RECOMP_CTX c) {
    {   /* 009d2910 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d2915u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9d2910u; recomp_jump(c, 0x9d2915u); return;
}
__attribute__((noinline)) void fn_009d2915(X86 *RECOMP_CTX c) {
    wr32(0xb4b8c8u, (uint32_t)(c->r[0]));  /* 009d2915 MOV dword ptr [0xb4b8c8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d291a RET */
}
__attribute__((noinline)) void fn_009d2920(X86 *RECOMP_CTX c) {
    {   /* 009d2920 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d2925u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9d2920u; recomp_jump(c, 0x9d2925u); return;
}
__attribute__((noinline)) void fn_009d2925(X86 *RECOMP_CTX c) {
    wr32(0xb4b910u, (uint32_t)(c->r[0]));  /* 009d2925 MOV dword ptr [0xb4b910],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d292a RET */
}
__attribute__((noinline)) void fn_009d2930(X86 *RECOMP_CTX c) {
    {   /* 009d2930 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d2935u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9d2930u; recomp_jump(c, 0x9d2935u); return;
}
__attribute__((noinline)) void fn_009d2935(X86 *RECOMP_CTX c) {
    wr32(0xb4b8f8u, (uint32_t)(c->r[0]));  /* 009d2935 MOV dword ptr [0xb4b8f8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d293a RET */
}
__attribute__((noinline)) void fn_009d2940(X86 *RECOMP_CTX c) {
    {   /* 009d2940 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d2945u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9d2940u; recomp_jump(c, 0x9d2945u); return;
}
__attribute__((noinline)) void fn_009d2945(X86 *RECOMP_CTX c) {
    wr32(0xb4b8c4u, (uint32_t)(c->r[0]));  /* 009d2945 MOV dword ptr [0xb4b8c4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d294a RET */
}
__attribute__((noinline)) void fn_009d2950(X86 *RECOMP_CTX c) {
    {   /* 009d2950 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d2955u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9d2950u; recomp_jump(c, 0x9d2955u); return;
}
__attribute__((noinline)) void fn_009d2955(X86 *RECOMP_CTX c) {
    wr32(0xb4b908u, (uint32_t)(c->r[0]));  /* 009d2955 MOV dword ptr [0xb4b908],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d295a RET */
}
__attribute__((noinline)) void fn_009d2960(X86 *RECOMP_CTX c) {
    {   /* 009d2960 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d2965u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9d2960u; recomp_jump(c, 0x9d2965u); return;
}
__attribute__((noinline)) void fn_009d2965(X86 *RECOMP_CTX c) {
    wr32(0xb4b8bcu, (uint32_t)(c->r[0]));  /* 009d2965 MOV dword ptr [0xb4b8bc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d296a RET */
}
__attribute__((noinline)) void fn_009d2970(X86 *RECOMP_CTX c) {
    {   /* 009d2970 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d2975u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9d2970u; recomp_jump(c, 0x9d2975u); return;
}
__attribute__((noinline)) void fn_009d2975(X86 *RECOMP_CTX c) {
    wr32(0xb4b8e0u, (uint32_t)(c->r[0]));  /* 009d2975 MOV dword ptr [0xb4b8e0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d297a RET */
}
__attribute__((noinline)) void fn_009d2980(X86 *RECOMP_CTX c) {
    {   /* 009d2980 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d2985u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9d2980u; recomp_jump(c, 0x9d2985u); return;
}
__attribute__((noinline)) void fn_009d2985(X86 *RECOMP_CTX c) {
    wr32(0xb4b8f0u, (uint32_t)(c->r[0]));  /* 009d2985 MOV dword ptr [0xb4b8f0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d298a RET */
}
__attribute__((noinline)) void fn_009d2990(X86 *RECOMP_CTX c) {
    {   /* 009d2990 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d2995u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9d2990u; recomp_jump(c, 0x9d2995u); return;
}
__attribute__((noinline)) void fn_009d2995(X86 *RECOMP_CTX c) {
    wr32(0xb4b8ecu, (uint32_t)(c->r[0]));  /* 009d2995 MOV dword ptr [0xb4b8ec],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d299a RET */
}
__attribute__((noinline)) void fn_009d29a0(X86 *RECOMP_CTX c) {
    {   /* 009d29a0 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d29a5u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9d29a0u; recomp_jump(c, 0x9d29a5u); return;
}
__attribute__((noinline)) void fn_009d29a5(X86 *RECOMP_CTX c) {
    wr32(0xb4b8f4u, (uint32_t)(c->r[0]));  /* 009d29a5 MOV dword ptr [0xb4b8f4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d29aa RET */
}
__attribute__((noinline)) void fn_009d29b0(X86 *RECOMP_CTX c) {
    {   /* 009d29b0 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d29b5u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9d29b0u; recomp_jump(c, 0x9d29b5u); return;
}
__attribute__((noinline)) void fn_009d29b5(X86 *RECOMP_CTX c) {
    wr32(0xb4b8e8u, (uint32_t)(c->r[0]));  /* 009d29b5 MOV dword ptr [0xb4b8e8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d29ba RET */
}
__attribute__((noinline)) void fn_009d29c0(X86 *RECOMP_CTX c) {
    {   /* 009d29c0 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d29c5u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9d29c0u; recomp_jump(c, 0x9d29c5u); return;
}
__attribute__((noinline)) void fn_009d29c5(X86 *RECOMP_CTX c) {
    wr32(0xb4b8ccu, (uint32_t)(c->r[0]));  /* 009d29c5 MOV dword ptr [0xb4b8cc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d29ca RET */
}
__attribute__((noinline)) void fn_009d29d0(X86 *RECOMP_CTX c) {
    {   /* 009d29d0 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d29d5u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9d29d0u; recomp_jump(c, 0x9d29d5u); return;
}
__attribute__((noinline)) void fn_009d29d5(X86 *RECOMP_CTX c) {
    wr32(0xb4b8fcu, (uint32_t)(c->r[0]));  /* 009d29d5 MOV dword ptr [0xb4b8fc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d29da RET */
}
__attribute__((noinline)) void fn_009d29e0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb4b904u;  /* 009d29e0 MOV ECX,0xb4b904 */
    c->eip = 0x9d29e5u; recomp_jump(c, 0x6f0c20u); return;  /* 009d29e5 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009d29f0(X86 *RECOMP_CTX c) {
    {   /* 009d29f0 PUSH 0xb48a6c */
        uint32_t v_ = 0xb48a6cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d29f5 PUSH 0xa39a70 */
        uint32_t v_ = 0xa39a70u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4b8d4u;  /* 009d29fa MOV ECX,0xb4b8d4 */
    {   /* 009d29ff CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d2a04u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9d29ffu; recomp_jump(c, 0x9d2a04u); return;
}
__attribute__((noinline)) void fn_009d2a04(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d2a04 RET */
}
__attribute__((noinline)) void fn_009d2a10(X86 *RECOMP_CTX c) {
    {   /* 009d2a10 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d2a15u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9d2a10u; recomp_jump(c, 0x9d2a15u); return;
}
__attribute__((noinline)) void fn_009d2a15(X86 *RECOMP_CTX c) {
    wr32(0xb4b934u, (uint32_t)(c->r[0]));  /* 009d2a15 MOV dword ptr [0xb4b934],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d2a1a RET */
}
__attribute__((noinline)) void fn_009d2a20(X86 *RECOMP_CTX c) {
    {   /* 009d2a20 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d2a25u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9d2a20u; recomp_jump(c, 0x9d2a25u); return;
}
__attribute__((noinline)) void fn_009d2a25(X86 *RECOMP_CTX c) {
    wr32(0xb4b918u, (uint32_t)(c->r[0]));  /* 009d2a25 MOV dword ptr [0xb4b918],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d2a2a RET */
}
__attribute__((noinline)) void fn_009d2a30(X86 *RECOMP_CTX c) {
    {   /* 009d2a30 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d2a35u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9d2a30u; recomp_jump(c, 0x9d2a35u); return;
}
__attribute__((noinline)) void fn_009d2a35(X86 *RECOMP_CTX c) {
    wr32(0xb4b930u, (uint32_t)(c->r[0]));  /* 009d2a35 MOV dword ptr [0xb4b930],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d2a3a RET */
}
__attribute__((noinline)) void fn_009d2a40(X86 *RECOMP_CTX c) {
    {   /* 009d2a40 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d2a45u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9d2a40u; recomp_jump(c, 0x9d2a45u); return;
}
__attribute__((noinline)) void fn_009d2a45(X86 *RECOMP_CTX c) {
    wr32(0xb4b960u, (uint32_t)(c->r[0]));  /* 009d2a45 MOV dword ptr [0xb4b960],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d2a4a RET */
}
__attribute__((noinline)) void fn_009d2a50(X86 *RECOMP_CTX c) {
    {   /* 009d2a50 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d2a55u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9d2a50u; recomp_jump(c, 0x9d2a55u); return;
}
__attribute__((noinline)) void fn_009d2a55(X86 *RECOMP_CTX c) {
    wr32(0xb4b93cu, (uint32_t)(c->r[0]));  /* 009d2a55 MOV dword ptr [0xb4b93c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d2a5a RET */
}
__attribute__((noinline)) void fn_009d2a60(X86 *RECOMP_CTX c) {
    {   /* 009d2a60 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d2a65u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9d2a60u; recomp_jump(c, 0x9d2a65u); return;
}
__attribute__((noinline)) void fn_009d2a65(X86 *RECOMP_CTX c) {
    wr32(0xb4b914u, (uint32_t)(c->r[0]));  /* 009d2a65 MOV dword ptr [0xb4b914],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d2a6a RET */
}
__attribute__((noinline)) void fn_009d2a70(X86 *RECOMP_CTX c) {
    {   /* 009d2a70 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d2a75u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9d2a70u; recomp_jump(c, 0x9d2a75u); return;
}
__attribute__((noinline)) void fn_009d2a75(X86 *RECOMP_CTX c) {
    wr32(0xb4b96cu, (uint32_t)(c->r[0]));  /* 009d2a75 MOV dword ptr [0xb4b96c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d2a7a RET */
}
__attribute__((noinline)) void fn_009d2a80(X86 *RECOMP_CTX c) {
    {   /* 009d2a80 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d2a85u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9d2a80u; recomp_jump(c, 0x9d2a85u); return;
}
__attribute__((noinline)) void fn_009d2a85(X86 *RECOMP_CTX c) {
    wr32(0xb4b920u, (uint32_t)(c->r[0]));  /* 009d2a85 MOV dword ptr [0xb4b920],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d2a8a RET */
}
__attribute__((noinline)) void fn_009d2a90(X86 *RECOMP_CTX c) {
    {   /* 009d2a90 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d2a95u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9d2a90u; recomp_jump(c, 0x9d2a95u); return;
}
__attribute__((noinline)) void fn_009d2a95(X86 *RECOMP_CTX c) {
    wr32(0xb4b928u, (uint32_t)(c->r[0]));  /* 009d2a95 MOV dword ptr [0xb4b928],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d2a9a RET */
}
__attribute__((noinline)) void fn_009d2aa0(X86 *RECOMP_CTX c) {
    {   /* 009d2aa0 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d2aa5u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9d2aa0u; recomp_jump(c, 0x9d2aa5u); return;
}
__attribute__((noinline)) void fn_009d2aa5(X86 *RECOMP_CTX c) {
    wr32(0xb4b970u, (uint32_t)(c->r[0]));  /* 009d2aa5 MOV dword ptr [0xb4b970],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d2aaa RET */
}
__attribute__((noinline)) void fn_009d2ab0(X86 *RECOMP_CTX c) {
    {   /* 009d2ab0 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d2ab5u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9d2ab0u; recomp_jump(c, 0x9d2ab5u); return;
}
__attribute__((noinline)) void fn_009d2ab5(X86 *RECOMP_CTX c) {
    wr32(0xb4b958u, (uint32_t)(c->r[0]));  /* 009d2ab5 MOV dword ptr [0xb4b958],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d2aba RET */
}
__attribute__((noinline)) void fn_009d2ac0(X86 *RECOMP_CTX c) {
    {   /* 009d2ac0 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d2ac5u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9d2ac0u; recomp_jump(c, 0x9d2ac5u); return;
}
__attribute__((noinline)) void fn_009d2ac5(X86 *RECOMP_CTX c) {
    wr32(0xb4b924u, (uint32_t)(c->r[0]));  /* 009d2ac5 MOV dword ptr [0xb4b924],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d2aca RET */
}
__attribute__((noinline)) void fn_009d2ad0(X86 *RECOMP_CTX c) {
    {   /* 009d2ad0 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d2ad5u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9d2ad0u; recomp_jump(c, 0x9d2ad5u); return;
}
__attribute__((noinline)) void fn_009d2ad5(X86 *RECOMP_CTX c) {
    wr32(0xb4b968u, (uint32_t)(c->r[0]));  /* 009d2ad5 MOV dword ptr [0xb4b968],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d2ada RET */
}
__attribute__((noinline)) void fn_009d2ae0(X86 *RECOMP_CTX c) {
    {   /* 009d2ae0 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d2ae5u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9d2ae0u; recomp_jump(c, 0x9d2ae5u); return;
}
__attribute__((noinline)) void fn_009d2ae5(X86 *RECOMP_CTX c) {
    wr32(0xb4b91cu, (uint32_t)(c->r[0]));  /* 009d2ae5 MOV dword ptr [0xb4b91c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d2aea RET */
}
__attribute__((noinline)) void fn_009d2af0(X86 *RECOMP_CTX c) {
    {   /* 009d2af0 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d2af5u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9d2af0u; recomp_jump(c, 0x9d2af5u); return;
}
__attribute__((noinline)) void fn_009d2af5(X86 *RECOMP_CTX c) {
    wr32(0xb4b938u, (uint32_t)(c->r[0]));  /* 009d2af5 MOV dword ptr [0xb4b938],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d2afa RET */
}
__attribute__((noinline)) void fn_009d2b00(X86 *RECOMP_CTX c) {
    {   /* 009d2b00 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d2b05u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9d2b00u; recomp_jump(c, 0x9d2b05u); return;
}
__attribute__((noinline)) void fn_009d2b05(X86 *RECOMP_CTX c) {
    wr32(0xb4b948u, (uint32_t)(c->r[0]));  /* 009d2b05 MOV dword ptr [0xb4b948],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d2b0a RET */
}
__attribute__((noinline)) void fn_009d2b10(X86 *RECOMP_CTX c) {
    {   /* 009d2b10 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d2b15u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9d2b10u; recomp_jump(c, 0x9d2b15u); return;
}
__attribute__((noinline)) void fn_009d2b15(X86 *RECOMP_CTX c) {
    wr32(0xb4b944u, (uint32_t)(c->r[0]));  /* 009d2b15 MOV dword ptr [0xb4b944],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d2b1a RET */
}
__attribute__((noinline)) void fn_009d2b20(X86 *RECOMP_CTX c) {
    {   /* 009d2b20 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d2b25u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9d2b20u; recomp_jump(c, 0x9d2b25u); return;
}
__attribute__((noinline)) void fn_009d2b25(X86 *RECOMP_CTX c) {
    wr32(0xb4b954u, (uint32_t)(c->r[0]));  /* 009d2b25 MOV dword ptr [0xb4b954],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d2b2a RET */
}
__attribute__((noinline)) void fn_009d2b30(X86 *RECOMP_CTX c) {
    {   /* 009d2b30 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d2b35u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9d2b30u; recomp_jump(c, 0x9d2b35u); return;
}
__attribute__((noinline)) void fn_009d2b35(X86 *RECOMP_CTX c) {
    wr32(0xb4b940u, (uint32_t)(c->r[0]));  /* 009d2b35 MOV dword ptr [0xb4b940],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d2b3a RET */
}
__attribute__((noinline)) void fn_009d2b40(X86 *RECOMP_CTX c) {
    {   /* 009d2b40 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d2b45u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9d2b40u; recomp_jump(c, 0x9d2b45u); return;
}
__attribute__((noinline)) void fn_009d2b45(X86 *RECOMP_CTX c) {
    wr32(0xb4b92cu, (uint32_t)(c->r[0]));  /* 009d2b45 MOV dword ptr [0xb4b92c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d2b4a RET */
}
__attribute__((noinline)) void fn_009d2b50(X86 *RECOMP_CTX c) {
    {   /* 009d2b50 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d2b55u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9d2b50u; recomp_jump(c, 0x9d2b55u); return;
}
__attribute__((noinline)) void fn_009d2b55(X86 *RECOMP_CTX c) {
    wr32(0xb4b95cu, (uint32_t)(c->r[0]));  /* 009d2b55 MOV dword ptr [0xb4b95c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d2b5a RET */
}
__attribute__((noinline)) void fn_009d2b60(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb4b964u;  /* 009d2b60 MOV ECX,0xb4b964 */
    c->eip = 0x9d2b65u; recomp_jump(c, 0x6f0c20u); return;  /* 009d2b65 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009d2b70(X86 *RECOMP_CTX c) {
    {   /* 009d2b70 PUSH 0xb48a6c */
        uint32_t v_ = 0xb48a6cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d2b75 PUSH 0xa39a8c */
        uint32_t v_ = 0xa39a8cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4b94cu;  /* 009d2b7a MOV ECX,0xb4b94c */
    {   /* 009d2b7f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d2b84u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9d2b7fu; recomp_jump(c, 0x9d2b84u); return;
}
__attribute__((noinline)) void fn_009d2b84(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d2b84 RET */
}
__attribute__((noinline)) void fn_009d2b90(X86 *RECOMP_CTX c) {
    {   /* 009d2b90 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d2b95u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9d2b90u; recomp_jump(c, 0x9d2b95u); return;
}
__attribute__((noinline)) void fn_009d2b95(X86 *RECOMP_CTX c) {
    wr32(0xb4b99cu, (uint32_t)(c->r[0]));  /* 009d2b95 MOV dword ptr [0xb4b99c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d2b9a RET */
}
__attribute__((noinline)) void fn_009d2ba0(X86 *RECOMP_CTX c) {
    {   /* 009d2ba0 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d2ba5u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9d2ba0u; recomp_jump(c, 0x9d2ba5u); return;
}
__attribute__((noinline)) void fn_009d2ba5(X86 *RECOMP_CTX c) {
    wr32(0xb4b980u, (uint32_t)(c->r[0]));  /* 009d2ba5 MOV dword ptr [0xb4b980],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d2baa RET */
}
__attribute__((noinline)) void fn_009d2bb0(X86 *RECOMP_CTX c) {
    {   /* 009d2bb0 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d2bb5u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9d2bb0u; recomp_jump(c, 0x9d2bb5u); return;
}
__attribute__((noinline)) void fn_009d2bb5(X86 *RECOMP_CTX c) {
    wr32(0xb4b998u, (uint32_t)(c->r[0]));  /* 009d2bb5 MOV dword ptr [0xb4b998],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d2bba RET */
}
__attribute__((noinline)) void fn_009d2bc0(X86 *RECOMP_CTX c) {
    {   /* 009d2bc0 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d2bc5u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9d2bc0u; recomp_jump(c, 0x9d2bc5u); return;
}
__attribute__((noinline)) void fn_009d2bc5(X86 *RECOMP_CTX c) {
    wr32(0xb4b9c0u, (uint32_t)(c->r[0]));  /* 009d2bc5 MOV dword ptr [0xb4b9c0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d2bca RET */
}
__attribute__((noinline)) void fn_009d2bd0(X86 *RECOMP_CTX c) {
    {   /* 009d2bd0 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d2bd5u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9d2bd0u; recomp_jump(c, 0x9d2bd5u); return;
}
__attribute__((noinline)) void fn_009d2bd5(X86 *RECOMP_CTX c) {
    wr32(0xb4b9a4u, (uint32_t)(c->r[0]));  /* 009d2bd5 MOV dword ptr [0xb4b9a4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d2bda RET */
}
__attribute__((noinline)) void fn_009d2be0(X86 *RECOMP_CTX c) {
    {   /* 009d2be0 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d2be5u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9d2be0u; recomp_jump(c, 0x9d2be5u); return;
}
__attribute__((noinline)) void fn_009d2be5(X86 *RECOMP_CTX c) {
    wr32(0xb4b97cu, (uint32_t)(c->r[0]));  /* 009d2be5 MOV dword ptr [0xb4b97c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d2bea RET */
}
__attribute__((noinline)) void fn_009d2bf0(X86 *RECOMP_CTX c) {
    {   /* 009d2bf0 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d2bf5u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9d2bf0u; recomp_jump(c, 0x9d2bf5u); return;
}
__attribute__((noinline)) void fn_009d2bf5(X86 *RECOMP_CTX c) {
    wr32(0xb4b9ccu, (uint32_t)(c->r[0]));  /* 009d2bf5 MOV dword ptr [0xb4b9cc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d2bfa RET */
}
__attribute__((noinline)) void fn_009d2c00(X86 *RECOMP_CTX c) {
    {   /* 009d2c00 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d2c05u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9d2c00u; recomp_jump(c, 0x9d2c05u); return;
}
__attribute__((noinline)) void fn_009d2c05(X86 *RECOMP_CTX c) {
    wr32(0xb4b988u, (uint32_t)(c->r[0]));  /* 009d2c05 MOV dword ptr [0xb4b988],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d2c0a RET */
}
__attribute__((noinline)) void fn_009d2c10(X86 *RECOMP_CTX c) {
    {   /* 009d2c10 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d2c15u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9d2c10u; recomp_jump(c, 0x9d2c15u); return;
}
__attribute__((noinline)) void fn_009d2c15(X86 *RECOMP_CTX c) {
    wr32(0xb4b990u, (uint32_t)(c->r[0]));  /* 009d2c15 MOV dword ptr [0xb4b990],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d2c1a RET */
}
__attribute__((noinline)) void fn_009d2c20(X86 *RECOMP_CTX c) {
    {   /* 009d2c20 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d2c25u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9d2c20u; recomp_jump(c, 0x9d2c25u); return;
}
__attribute__((noinline)) void fn_009d2c25(X86 *RECOMP_CTX c) {
    wr32(0xb4b9d0u, (uint32_t)(c->r[0]));  /* 009d2c25 MOV dword ptr [0xb4b9d0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d2c2a RET */
}
__attribute__((noinline)) void fn_009d2c30(X86 *RECOMP_CTX c) {
    {   /* 009d2c30 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d2c35u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9d2c30u; recomp_jump(c, 0x9d2c35u); return;
}
__attribute__((noinline)) void fn_009d2c35(X86 *RECOMP_CTX c) {
    wr32(0xb4b9b8u, (uint32_t)(c->r[0]));  /* 009d2c35 MOV dword ptr [0xb4b9b8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d2c3a RET */
}
__attribute__((noinline)) void fn_009d2c40(X86 *RECOMP_CTX c) {
    {   /* 009d2c40 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d2c45u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9d2c40u; recomp_jump(c, 0x9d2c45u); return;
}
__attribute__((noinline)) void fn_009d2c45(X86 *RECOMP_CTX c) {
    wr32(0xb4b98cu, (uint32_t)(c->r[0]));  /* 009d2c45 MOV dword ptr [0xb4b98c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d2c4a RET */
}
__attribute__((noinline)) void fn_009d2c50(X86 *RECOMP_CTX c) {
    {   /* 009d2c50 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d2c55u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9d2c50u; recomp_jump(c, 0x9d2c55u); return;
}
__attribute__((noinline)) void fn_009d2c55(X86 *RECOMP_CTX c) {
    wr32(0xb4b9c8u, (uint32_t)(c->r[0]));  /* 009d2c55 MOV dword ptr [0xb4b9c8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d2c5a RET */
}
__attribute__((noinline)) void fn_009d2c60(X86 *RECOMP_CTX c) {
    {   /* 009d2c60 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d2c65u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9d2c60u; recomp_jump(c, 0x9d2c65u); return;
}
__attribute__((noinline)) void fn_009d2c65(X86 *RECOMP_CTX c) {
    wr32(0xb4b984u, (uint32_t)(c->r[0]));  /* 009d2c65 MOV dword ptr [0xb4b984],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d2c6a RET */
}
__attribute__((noinline)) void fn_009d2c70(X86 *RECOMP_CTX c) {
    {   /* 009d2c70 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d2c75u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9d2c70u; recomp_jump(c, 0x9d2c75u); return;
}
__attribute__((noinline)) void fn_009d2c75(X86 *RECOMP_CTX c) {
    wr32(0xb4b9a0u, (uint32_t)(c->r[0]));  /* 009d2c75 MOV dword ptr [0xb4b9a0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d2c7a RET */
}
__attribute__((noinline)) void fn_009d2c80(X86 *RECOMP_CTX c) {
    {   /* 009d2c80 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d2c85u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9d2c80u; recomp_jump(c, 0x9d2c85u); return;
}
__attribute__((noinline)) void fn_009d2c85(X86 *RECOMP_CTX c) {
    wr32(0xb4b9b0u, (uint32_t)(c->r[0]));  /* 009d2c85 MOV dword ptr [0xb4b9b0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d2c8a RET */
}
__attribute__((noinline)) void fn_009d2c90(X86 *RECOMP_CTX c) {
    {   /* 009d2c90 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d2c95u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9d2c90u; recomp_jump(c, 0x9d2c95u); return;
}
__attribute__((noinline)) void fn_009d2c95(X86 *RECOMP_CTX c) {
    wr32(0xb4b9acu, (uint32_t)(c->r[0]));  /* 009d2c95 MOV dword ptr [0xb4b9ac],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d2c9a RET */
}
__attribute__((noinline)) void fn_009d2ca0(X86 *RECOMP_CTX c) {
    {   /* 009d2ca0 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d2ca5u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9d2ca0u; recomp_jump(c, 0x9d2ca5u); return;
}
__attribute__((noinline)) void fn_009d2ca5(X86 *RECOMP_CTX c) {
    wr32(0xb4b9b4u, (uint32_t)(c->r[0]));  /* 009d2ca5 MOV dword ptr [0xb4b9b4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d2caa RET */
}
__attribute__((noinline)) void fn_009d2cb0(X86 *RECOMP_CTX c) {
    {   /* 009d2cb0 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d2cb5u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9d2cb0u; recomp_jump(c, 0x9d2cb5u); return;
}
__attribute__((noinline)) void fn_009d2cb5(X86 *RECOMP_CTX c) {
    wr32(0xb4b9a8u, (uint32_t)(c->r[0]));  /* 009d2cb5 MOV dword ptr [0xb4b9a8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d2cba RET */
}
__attribute__((noinline)) void fn_009d2cc0(X86 *RECOMP_CTX c) {
    {   /* 009d2cc0 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d2cc5u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9d2cc0u; recomp_jump(c, 0x9d2cc5u); return;
}
__attribute__((noinline)) void fn_009d2cc5(X86 *RECOMP_CTX c) {
    wr32(0xb4b994u, (uint32_t)(c->r[0]));  /* 009d2cc5 MOV dword ptr [0xb4b994],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d2cca RET */
}
__attribute__((noinline)) void fn_009d2cd0(X86 *RECOMP_CTX c) {
    {   /* 009d2cd0 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d2cd5u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9d2cd0u; recomp_jump(c, 0x9d2cd5u); return;
}
__attribute__((noinline)) void fn_009d2cd5(X86 *RECOMP_CTX c) {
    wr32(0xb4b9bcu, (uint32_t)(c->r[0]));  /* 009d2cd5 MOV dword ptr [0xb4b9bc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d2cda RET */
}
__attribute__((noinline)) void fn_009d2ce0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb4b9c4u;  /* 009d2ce0 MOV ECX,0xb4b9c4 */
    c->eip = 0x9d2ce5u; recomp_jump(c, 0x6f0c20u); return;  /* 009d2ce5 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009d2cf0(X86 *RECOMP_CTX c) {
    {   /* 009d2cf0 PUSH 0xb49394 */
        uint32_t v_ = 0xb49394u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d2cf5 PUSH 0xa44160 */
        uint32_t v_ = 0xa44160u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4b9dcu;  /* 009d2cfa MOV ECX,0xb4b9dc */
    {   /* 009d2cff CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d2d04u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9d2cffu; recomp_jump(c, 0x9d2d04u); return;
}
__attribute__((noinline)) void fn_009d2d04(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d2d04 RET */
}
__attribute__((noinline)) void fn_009d2d10(X86 *RECOMP_CTX c) {
    {   /* 009d2d10 PUSH 0xae7d38 */
        uint32_t v_ = 0xae7d38u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d2d15 PUSH 0xa44424 */
        uint32_t v_ = 0xa44424u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4b9e4u;  /* 009d2d1a MOV ECX,0xb4b9e4 */
    {   /* 009d2d1f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d2d24u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9d2d1fu; recomp_jump(c, 0x9d2d24u); return;
}
__attribute__((noinline)) void fn_009d2d24(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d2d24 RET */
}
__attribute__((noinline)) void fn_009d2d30(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb4d0fcu);  /* 009d2d30 MOV EAX,dword ptr [0xb4d0fc] */
    wr32(0xad14fcu, (uint32_t)(c->r[0]));  /* 009d2d35 MOV dword ptr [0xad14fc],EAX */
    wr32(0xb4d0fcu, (uint32_t)(0xad14f8u));  /* 009d2d3a MOV dword ptr [0xb4d0fc],0xad14f8 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d2d44 RET */
}
__attribute__((noinline)) void fn_009d2d50(X86 *RECOMP_CTX c) {
    {   /* 009d2d50 PUSH 0xb49394 */
        uint32_t v_ = 0xb49394u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d2d55 PUSH 0xa39fa4 */
        uint32_t v_ = 0xa39fa4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4b9f8u;  /* 009d2d5a MOV ECX,0xb4b9f8 */
    {   /* 009d2d5f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d2d64u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9d2d5fu; recomp_jump(c, 0x9d2d64u); return;
}
__attribute__((noinline)) void fn_009d2d64(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d2d64 RET */
}
__attribute__((noinline)) void fn_009d2d70(X86 *RECOMP_CTX c) {
    {   /* 009d2d70 PUSH 0xb497dc */
        uint32_t v_ = 0xb497dcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d2d75 PUSH 0xa39fb4 */
        uint32_t v_ = 0xa39fb4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4ba04u;  /* 009d2d7a MOV ECX,0xb4ba04 */
    {   /* 009d2d7f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d2d84u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9d2d7fu; recomp_jump(c, 0x9d2d84u); return;
}
__attribute__((noinline)) void fn_009d2d84(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d2d84 RET */
}
__attribute__((noinline)) void fn_009d2d90(X86 *RECOMP_CTX c) {
    {   /* 009d2d90 PUSH 0xb492bc */
        uint32_t v_ = 0xb492bcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d2d95 PUSH 0xa3a080 */
        uint32_t v_ = 0xa3a080u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4ba10u;  /* 009d2d9a MOV ECX,0xb4ba10 */
    {   /* 009d2d9f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d2da4u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9d2d9fu; recomp_jump(c, 0x9d2da4u); return;
}
__attribute__((noinline)) void fn_009d2da4(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d2da4 RET */
}
__attribute__((noinline)) void fn_009d2db0(X86 *RECOMP_CTX c) {
    {   /* 009d2db0 PUSH 0xb492bc */
        uint32_t v_ = 0xb492bcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d2db5 PUSH 0xa3a090 */
        uint32_t v_ = 0xa3a090u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4ba1cu;  /* 009d2dba MOV ECX,0xb4ba1c */
    {   /* 009d2dbf CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d2dc4u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9d2dbfu; recomp_jump(c, 0x9d2dc4u); return;
}
__attribute__((noinline)) void fn_009d2dc4(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d2dc4 RET */
}
__attribute__((noinline)) void fn_009d2dd0(X86 *RECOMP_CTX c) {
    {   /* 009d2dd0 PUSH 0xb492bc */
        uint32_t v_ = 0xb492bcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d2dd5 PUSH 0xa3a0a8 */
        uint32_t v_ = 0xa3a0a8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4ba28u;  /* 009d2dda MOV ECX,0xb4ba28 */
    {   /* 009d2ddf CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d2de4u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9d2ddfu; recomp_jump(c, 0x9d2de4u); return;
}
__attribute__((noinline)) void fn_009d2de4(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d2de4 RET */
}
__attribute__((noinline)) void fn_009d2df0(X86 *RECOMP_CTX c) {
    {   /* 009d2df0 PUSH 0xb48d98 */
        uint32_t v_ = 0xb48d98u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d2df5 PUSH 0xa3a0bc */
        uint32_t v_ = 0xa3a0bcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4ba34u;  /* 009d2dfa MOV ECX,0xb4ba34 */
    {   /* 009d2dff CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d2e04u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9d2dffu; recomp_jump(c, 0x9d2e04u); return;
}
__attribute__((noinline)) void fn_009d2e04(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d2e04 RET */
}
__attribute__((noinline)) void fn_009d2e10(X86 *RECOMP_CTX c) {
    {   /* 009d2e10 PUSH 0xb492c8 */
        uint32_t v_ = 0xb492c8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d2e15 PUSH 0xa3a0e4 */
        uint32_t v_ = 0xa3a0e4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4ba40u;  /* 009d2e1a MOV ECX,0xb4ba40 */
    {   /* 009d2e1f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d2e24u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9d2e1fu; recomp_jump(c, 0x9d2e24u); return;
}
__attribute__((noinline)) void fn_009d2e24(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d2e24 RET */
}
__attribute__((noinline)) void fn_009d2e30(X86 *RECOMP_CTX c) {
    {   /* 009d2e30 PUSH 0xb492c8 */
        uint32_t v_ = 0xb492c8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d2e35 PUSH 0xa3a0fc */
        uint32_t v_ = 0xa3a0fcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4ba4cu;  /* 009d2e3a MOV ECX,0xb4ba4c */
    {   /* 009d2e3f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d2e44u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9d2e3fu; recomp_jump(c, 0x9d2e44u); return;
}
__attribute__((noinline)) void fn_009d2e44(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d2e44 RET */
}
__attribute__((noinline)) void fn_009d2e50(X86 *RECOMP_CTX c) {
    {   /* 009d2e50 PUSH 0xb492c8 */
        uint32_t v_ = 0xb492c8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d2e55 PUSH 0xa3a114 */
        uint32_t v_ = 0xa3a114u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4ba58u;  /* 009d2e5a MOV ECX,0xb4ba58 */
    {   /* 009d2e5f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d2e64u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9d2e5fu; recomp_jump(c, 0x9d2e64u); return;
}
__attribute__((noinline)) void fn_009d2e64(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d2e64 RET */
}
__attribute__((noinline)) void fn_009d2e70(X86 *RECOMP_CTX c) {
    {   /* 009d2e70 PUSH 0xb492c8 */
        uint32_t v_ = 0xb492c8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d2e75 PUSH 0xa3a128 */
        uint32_t v_ = 0xa3a128u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4ba64u;  /* 009d2e7a MOV ECX,0xb4ba64 */
    {   /* 009d2e7f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d2e84u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9d2e7fu; recomp_jump(c, 0x9d2e84u); return;
}
__attribute__((noinline)) void fn_009d2e84(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d2e84 RET */
}
__attribute__((noinline)) void fn_009d2e90(X86 *RECOMP_CTX c) {
    {   /* 009d2e90 PUSH 0xb492c8 */
        uint32_t v_ = 0xb492c8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d2e95 PUSH 0xa3a144 */
        uint32_t v_ = 0xa3a144u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4ba70u;  /* 009d2e9a MOV ECX,0xb4ba70 */
    {   /* 009d2e9f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d2ea4u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9d2e9fu; recomp_jump(c, 0x9d2ea4u); return;
}
__attribute__((noinline)) void fn_009d2ea4(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d2ea4 RET */
}
__attribute__((noinline)) void fn_009d2eb0(X86 *RECOMP_CTX c) {
    {   /* 009d2eb0 PUSH 0xb492c8 */
        uint32_t v_ = 0xb492c8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d2eb5 PUSH 0xa3a15c */
        uint32_t v_ = 0xa3a15cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4ba7cu;  /* 009d2eba MOV ECX,0xb4ba7c */
    {   /* 009d2ebf CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d2ec4u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9d2ebfu; recomp_jump(c, 0x9d2ec4u); return;
}
__attribute__((noinline)) void fn_009d2ec4(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d2ec4 RET */
}
__attribute__((noinline)) void fn_009d2ed0(X86 *RECOMP_CTX c) {
    {   /* 009d2ed0 PUSH 0xb4d728 */
        uint32_t v_ = 0xb4d728u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d2ed5 PUSH 0xa3a190 */
        uint32_t v_ = 0xa3a190u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4ba88u;  /* 009d2eda MOV ECX,0xb4ba88 */
    {   /* 009d2edf CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d2ee4u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9d2edfu; recomp_jump(c, 0x9d2ee4u); return;
}
__attribute__((noinline)) void fn_009d2ee4(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d2ee4 RET */
}
__attribute__((noinline)) void fn_009d2ef0(X86 *RECOMP_CTX c) {
    {   /* 009d2ef0 PUSH 0xb492c8 */
        uint32_t v_ = 0xb492c8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d2ef5 PUSH 0xa3a1a4 */
        uint32_t v_ = 0xa3a1a4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4ba94u;  /* 009d2efa MOV ECX,0xb4ba94 */
    {   /* 009d2eff CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d2f04u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9d2effu; recomp_jump(c, 0x9d2f04u); return;
}
__attribute__((noinline)) void fn_009d2f04(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d2f04 RET */
}
__attribute__((noinline)) void fn_009d2f10(X86 *RECOMP_CTX c) {
    {   /* 009d2f10 PUSH 0xb492c8 */
        uint32_t v_ = 0xb492c8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d2f15 PUSH 0xa3a1b8 */
        uint32_t v_ = 0xa3a1b8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4baa0u;  /* 009d2f1a MOV ECX,0xb4baa0 */
    {   /* 009d2f1f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d2f24u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9d2f1fu; recomp_jump(c, 0x9d2f24u); return;
}
__attribute__((noinline)) void fn_009d2f24(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d2f24 RET */
}
__attribute__((noinline)) void fn_009d2f30(X86 *RECOMP_CTX c) {
    {   /* 009d2f30 PUSH 0xb4980c */
        uint32_t v_ = 0xb4980cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d2f35 PUSH 0xa3a208 */
        uint32_t v_ = 0xa3a208u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4baacu;  /* 009d2f3a MOV ECX,0xb4baac */
    {   /* 009d2f3f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d2f44u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9d2f3fu; recomp_jump(c, 0x9d2f44u); return;
}
__attribute__((noinline)) void fn_009d2f44(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d2f44 RET */
}
__attribute__((noinline)) void fn_009d2f50(X86 *RECOMP_CTX c) {
    {   /* 009d2f50 PUSH 0xb497c4 */
        uint32_t v_ = 0xb497c4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d2f55 PUSH 0xa3a21c */
        uint32_t v_ = 0xa3a21cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4bab8u;  /* 009d2f5a MOV ECX,0xb4bab8 */
    {   /* 009d2f5f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d2f64u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9d2f5fu; recomp_jump(c, 0x9d2f64u); return;
}
__attribute__((noinline)) void fn_009d2f64(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d2f64 RET */
}
__attribute__((noinline)) void fn_009d2f70(X86 *RECOMP_CTX c) {
    {   /* 009d2f70 PUSH 0xb4d804 */
        uint32_t v_ = 0xb4d804u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d2f75 PUSH 0xa3a240 */
        uint32_t v_ = 0xa3a240u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4bac4u;  /* 009d2f7a MOV ECX,0xb4bac4 */
    {   /* 009d2f7f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d2f84u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9d2f7fu; recomp_jump(c, 0x9d2f84u); return;
}
__attribute__((noinline)) void fn_009d2f84(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d2f84 RET */
}
__attribute__((noinline)) void fn_009d2f90(X86 *RECOMP_CTX c) {
    {   /* 009d2f90 PUSH 0xae7d38 */
        uint32_t v_ = 0xae7d38u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d2f95 PUSH 0xa3a250 */
        uint32_t v_ = 0xa3a250u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4baccu;  /* 009d2f9a MOV ECX,0xb4bacc */
    {   /* 009d2f9f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d2fa4u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9d2f9fu; recomp_jump(c, 0x9d2fa4u); return;
}
__attribute__((noinline)) void fn_009d2fa4(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d2fa4 RET */
}
__attribute__((noinline)) void fn_009d2fb0(X86 *RECOMP_CTX c) {
    {   /* 009d2fb0 PUSH 0xb4bd14 */
        uint32_t v_ = 0xb4bd14u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d2fb5 PUSH 0xa3a268 */
        uint32_t v_ = 0xa3a268u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4bad8u;  /* 009d2fba MOV ECX,0xb4bad8 */
    {   /* 009d2fbf CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d2fc4u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9d2fbfu; recomp_jump(c, 0x9d2fc4u); return;
}
__attribute__((noinline)) void fn_009d2fc4(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d2fc4 RET */
}
__attribute__((noinline)) void fn_009d2fd0(X86 *RECOMP_CTX c) {
    {   /* 009d2fd0 PUSH 0xb4bd14 */
        uint32_t v_ = 0xb4bd14u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d2fd5 PUSH 0xa3a284 */
        uint32_t v_ = 0xa3a284u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4bae4u;  /* 009d2fda MOV ECX,0xb4bae4 */
    {   /* 009d2fdf CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d2fe4u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9d2fdfu; recomp_jump(c, 0x9d2fe4u); return;
}
__attribute__((noinline)) void fn_009d2fe4(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d2fe4 RET */
}
__attribute__((noinline)) void fn_009d2ff0(X86 *RECOMP_CTX c) {
    {   /* 009d2ff0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4baecu;  /* 009d2ff2 MOV ECX,0xb4baec */
    {   /* 009d2ff7 CALL 0x797650 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d2ffcu);
        recomp_call(c, 0x797650u);
    }
    c->eip = 0x9d2ff7u; recomp_jump(c, 0x9d2ffcu); return;
}
__attribute__((noinline)) void fn_009d2ffc(X86 *RECOMP_CTX c) {
    {   /* 009d2ffc PUSH 0x9e9310 */
        uint32_t v_ = 0x9e9310u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d3001 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9d3006u);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9d3001u; recomp_jump(c, 0x9d3006u); return;
}
__attribute__((noinline)) void fn_009d3006(X86 *RECOMP_CTX c) {
    {   /* 009d3006 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d3007 RET */
}
__attribute__((noinline)) void fn_009d3010(X86 *RECOMP_CTX c) {
    {   /* 009d3010 PUSH 0xb497c4 */
        uint32_t v_ = 0xb497c4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d3015 PUSH 0xa3a2bc */
        uint32_t v_ = 0xa3a2bcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4baf8u;  /* 009d301a MOV ECX,0xb4baf8 */
    {   /* 009d301f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d3024u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9d301fu; recomp_jump(c, 0x9d3024u); return;
}
__attribute__((noinline)) void fn_009d3024(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d3024 RET */
}
__attribute__((noinline)) void fn_009d3030(X86 *RECOMP_CTX c) {
    {   /* 009d3030 PUSH 0xb497c4 */
        uint32_t v_ = 0xb497c4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d3035 PUSH 0xa3a2d0 */
        uint32_t v_ = 0xa3a2d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4bb04u;  /* 009d303a MOV ECX,0xb4bb04 */
    {   /* 009d303f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d3044u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9d303fu; recomp_jump(c, 0x9d3044u); return;
}
__attribute__((noinline)) void fn_009d3044(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d3044 RET */
}
__attribute__((noinline)) void fn_009d3050(X86 *RECOMP_CTX c) {
    {   /* 009d3050 PUSH 0xb497c4 */
        uint32_t v_ = 0xb497c4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d3055 PUSH 0xa3a2e8 */
        uint32_t v_ = 0xa3a2e8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4bb10u;  /* 009d305a MOV ECX,0xb4bb10 */
    {   /* 009d305f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d3064u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9d305fu; recomp_jump(c, 0x9d3064u); return;
}
__attribute__((noinline)) void fn_009d3064(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d3064 RET */
}
__attribute__((noinline)) void fn_009d3070(X86 *RECOMP_CTX c) {
    {   /* 009d3070 PUSH 0xb497c4 */
        uint32_t v_ = 0xb497c4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d3075 PUSH 0xa3a300 */
        uint32_t v_ = 0xa3a300u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4bb18u;  /* 009d307a MOV ECX,0xb4bb18 */
    {   /* 009d307f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d3084u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9d307fu; recomp_jump(c, 0x9d3084u); return;
}
__attribute__((noinline)) void fn_009d3084(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d3084 RET */
}
__attribute__((noinline)) void fn_009d3090(X86 *RECOMP_CTX c) {
    {   /* 009d3090 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d3095u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9d3090u; recomp_jump(c, 0x9d3095u); return;
}
__attribute__((noinline)) void fn_009d3095(X86 *RECOMP_CTX c) {
    wr32(0xb4bb48u, (uint32_t)(c->r[0]));  /* 009d3095 MOV dword ptr [0xb4bb48],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d309a RET */
}
__attribute__((noinline)) void fn_009d30a0(X86 *RECOMP_CTX c) {
    {   /* 009d30a0 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d30a5u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9d30a0u; recomp_jump(c, 0x9d30a5u); return;
}
__attribute__((noinline)) void fn_009d30a5(X86 *RECOMP_CTX c) {
    wr32(0xb4bb2cu, (uint32_t)(c->r[0]));  /* 009d30a5 MOV dword ptr [0xb4bb2c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d30aa RET */
}
__attribute__((noinline)) void fn_009d30b0(X86 *RECOMP_CTX c) {
    {   /* 009d30b0 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d30b5u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9d30b0u; recomp_jump(c, 0x9d30b5u); return;
}
__attribute__((noinline)) void fn_009d30b5(X86 *RECOMP_CTX c) {
    wr32(0xb4bb44u, (uint32_t)(c->r[0]));  /* 009d30b5 MOV dword ptr [0xb4bb44],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d30ba RET */
}
__attribute__((noinline)) void fn_009d30c0(X86 *RECOMP_CTX c) {
    {   /* 009d30c0 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d30c5u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9d30c0u; recomp_jump(c, 0x9d30c5u); return;
}
__attribute__((noinline)) void fn_009d30c5(X86 *RECOMP_CTX c) {
    wr32(0xb4bb7cu, (uint32_t)(c->r[0]));  /* 009d30c5 MOV dword ptr [0xb4bb7c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d30ca RET */
}
__attribute__((noinline)) void fn_009d30d0(X86 *RECOMP_CTX c) {
    {   /* 009d30d0 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d30d5u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9d30d0u; recomp_jump(c, 0x9d30d5u); return;
}
__attribute__((noinline)) void fn_009d30d5(X86 *RECOMP_CTX c) {
    wr32(0xb4bb50u, (uint32_t)(c->r[0]));  /* 009d30d5 MOV dword ptr [0xb4bb50],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d30da RET */
}
__attribute__((noinline)) void fn_009d30e0(X86 *RECOMP_CTX c) {
    {   /* 009d30e0 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d30e5u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9d30e0u; recomp_jump(c, 0x9d30e5u); return;
}
__attribute__((noinline)) void fn_009d30e5(X86 *RECOMP_CTX c) {
    wr32(0xb4bb28u, (uint32_t)(c->r[0]));  /* 009d30e5 MOV dword ptr [0xb4bb28],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d30ea RET */
}
__attribute__((noinline)) void fn_009d30f0(X86 *RECOMP_CTX c) {
    {   /* 009d30f0 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d30f5u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9d30f0u; recomp_jump(c, 0x9d30f5u); return;
}
__attribute__((noinline)) void fn_009d30f5(X86 *RECOMP_CTX c) {
    wr32(0xb4bb88u, (uint32_t)(c->r[0]));  /* 009d30f5 MOV dword ptr [0xb4bb88],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d30fa RET */
}
__attribute__((noinline)) void fn_009d3100(X86 *RECOMP_CTX c) {
    {   /* 009d3100 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d3105u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9d3100u; recomp_jump(c, 0x9d3105u); return;
}
__attribute__((noinline)) void fn_009d3105(X86 *RECOMP_CTX c) {
    wr32(0xb4bb34u, (uint32_t)(c->r[0]));  /* 009d3105 MOV dword ptr [0xb4bb34],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d310a RET */
}
__attribute__((noinline)) void fn_009d3110(X86 *RECOMP_CTX c) {
    {   /* 009d3110 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d3115u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9d3110u; recomp_jump(c, 0x9d3115u); return;
}
__attribute__((noinline)) void fn_009d3115(X86 *RECOMP_CTX c) {
    wr32(0xb4bb3cu, (uint32_t)(c->r[0]));  /* 009d3115 MOV dword ptr [0xb4bb3c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d311a RET */
}
__attribute__((noinline)) void fn_009d3120(X86 *RECOMP_CTX c) {
    {   /* 009d3120 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d3125u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9d3120u; recomp_jump(c, 0x9d3125u); return;
}
__attribute__((noinline)) void fn_009d3125(X86 *RECOMP_CTX c) {
    wr32(0xb4bb8cu, (uint32_t)(c->r[0]));  /* 009d3125 MOV dword ptr [0xb4bb8c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d312a RET */
}
__attribute__((noinline)) void fn_009d3130(X86 *RECOMP_CTX c) {
    {   /* 009d3130 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d3135u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9d3130u; recomp_jump(c, 0x9d3135u); return;
}
__attribute__((noinline)) void fn_009d3135(X86 *RECOMP_CTX c) {
    wr32(0xb4bb64u, (uint32_t)(c->r[0]));  /* 009d3135 MOV dword ptr [0xb4bb64],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d313a RET */
}
__attribute__((noinline)) void fn_009d3140(X86 *RECOMP_CTX c) {
    {   /* 009d3140 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d3145u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9d3140u; recomp_jump(c, 0x9d3145u); return;
}
__attribute__((noinline)) void fn_009d3145(X86 *RECOMP_CTX c) {
    wr32(0xb4bb38u, (uint32_t)(c->r[0]));  /* 009d3145 MOV dword ptr [0xb4bb38],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d314a RET */
}
__attribute__((noinline)) void fn_009d3150(X86 *RECOMP_CTX c) {
    {   /* 009d3150 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d3155u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9d3150u; recomp_jump(c, 0x9d3155u); return;
}
__attribute__((noinline)) void fn_009d3155(X86 *RECOMP_CTX c) {
    wr32(0xb4bb84u, (uint32_t)(c->r[0]));  /* 009d3155 MOV dword ptr [0xb4bb84],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d315a RET */
}
__attribute__((noinline)) void fn_009d3160(X86 *RECOMP_CTX c) {
    {   /* 009d3160 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d3165u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9d3160u; recomp_jump(c, 0x9d3165u); return;
}
__attribute__((noinline)) void fn_009d3165(X86 *RECOMP_CTX c) {
    wr32(0xb4bb30u, (uint32_t)(c->r[0]));  /* 009d3165 MOV dword ptr [0xb4bb30],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d316a RET */
}
__attribute__((noinline)) void fn_009d3170(X86 *RECOMP_CTX c) {
    {   /* 009d3170 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d3175u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9d3170u; recomp_jump(c, 0x9d3175u); return;
}
__attribute__((noinline)) void fn_009d3175(X86 *RECOMP_CTX c) {
    wr32(0xb4bb4cu, (uint32_t)(c->r[0]));  /* 009d3175 MOV dword ptr [0xb4bb4c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d317a RET */
}
__attribute__((noinline)) void fn_009d3180(X86 *RECOMP_CTX c) {
    {   /* 009d3180 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d3185u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9d3180u; recomp_jump(c, 0x9d3185u); return;
}
__attribute__((noinline)) void fn_009d3185(X86 *RECOMP_CTX c) {
    wr32(0xb4bb5cu, (uint32_t)(c->r[0]));  /* 009d3185 MOV dword ptr [0xb4bb5c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d318a RET */
}
__attribute__((noinline)) void fn_009d3190(X86 *RECOMP_CTX c) {
    {   /* 009d3190 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d3195u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9d3190u; recomp_jump(c, 0x9d3195u); return;
}
__attribute__((noinline)) void fn_009d3195(X86 *RECOMP_CTX c) {
    wr32(0xb4bb58u, (uint32_t)(c->r[0]));  /* 009d3195 MOV dword ptr [0xb4bb58],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d319a RET */
}
__attribute__((noinline)) void fn_009d31a0(X86 *RECOMP_CTX c) {
    {   /* 009d31a0 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d31a5u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9d31a0u; recomp_jump(c, 0x9d31a5u); return;
}
__attribute__((noinline)) void fn_009d31a5(X86 *RECOMP_CTX c) {
    wr32(0xb4bb60u, (uint32_t)(c->r[0]));  /* 009d31a5 MOV dword ptr [0xb4bb60],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d31aa RET */
}
__attribute__((noinline)) void fn_009d31b0(X86 *RECOMP_CTX c) {
    {   /* 009d31b0 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d31b5u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9d31b0u; recomp_jump(c, 0x9d31b5u); return;
}
__attribute__((noinline)) void fn_009d31b5(X86 *RECOMP_CTX c) {
    wr32(0xb4bb54u, (uint32_t)(c->r[0]));  /* 009d31b5 MOV dword ptr [0xb4bb54],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d31ba RET */
}
__attribute__((noinline)) void fn_009d31c0(X86 *RECOMP_CTX c) {
    {   /* 009d31c0 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d31c5u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9d31c0u; recomp_jump(c, 0x9d31c5u); return;
}
__attribute__((noinline)) void fn_009d31c5(X86 *RECOMP_CTX c) {
    wr32(0xb4bb40u, (uint32_t)(c->r[0]));  /* 009d31c5 MOV dword ptr [0xb4bb40],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d31ca RET */
}
__attribute__((noinline)) void fn_009d31d0(X86 *RECOMP_CTX c) {
    {   /* 009d31d0 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d31d5u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9d31d0u; recomp_jump(c, 0x9d31d5u); return;
}
__attribute__((noinline)) void fn_009d31d5(X86 *RECOMP_CTX c) {
    wr32(0xb4bb68u, (uint32_t)(c->r[0]));  /* 009d31d5 MOV dword ptr [0xb4bb68],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d31da RET */
}
__attribute__((noinline)) void fn_009d31e0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb4bb80u;  /* 009d31e0 MOV ECX,0xb4bb80 */
    c->eip = 0x9d31e5u; recomp_jump(c, 0x6f0c20u); return;  /* 009d31e5 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009d31f0(X86 *RECOMP_CTX c) {
    {   /* 009d31f0 PUSH 0xae7d38 */
        uint32_t v_ = 0xae7d38u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d31f5 PUSH 0xa45df0 */
        uint32_t v_ = 0xa45df0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4bb20u;  /* 009d31fa MOV ECX,0xb4bb20 */
    {   /* 009d31ff CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d3204u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9d31ffu; recomp_jump(c, 0x9d3204u); return;
}
__attribute__((noinline)) void fn_009d3204(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d3204 RET */
}
__attribute__((noinline)) void fn_009d3210(X86 *RECOMP_CTX c) {
    {   /* 009d3210 PUSH 0xff7fffff */
        uint32_t v_ = 0xff7fffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d3215 PUSH 0xff7fffff */
        uint32_t v_ = 0xff7fffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d321a PUSH 0xff7fffff */
        uint32_t v_ = 0xff7fffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d321f PUSH 0xff7fffff */
        uint32_t v_ = 0xff7fffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4bb6cu;  /* 009d3224 MOV ECX,0xb4bb6c */
    {   /* 009d3229 CALL 0x724490 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d322eu);
        recomp_call(c, 0x724490u);
    }
    c->eip = 0x9d3229u; recomp_jump(c, 0x9d322eu); return;
}
__attribute__((noinline)) void fn_009d322e(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d322e RET */
}
__attribute__((noinline)) void fn_009d3230(X86 *RECOMP_CTX c) {
    {   /* 009d3230 PUSH 0xae7d38 */
        uint32_t v_ = 0xae7d38u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d3235 PUSH 0xa45e00 */
        uint32_t v_ = 0xa45e00u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4bb90u;  /* 009d323a MOV ECX,0xb4bb90 */
    {   /* 009d323f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d3244u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9d323fu; recomp_jump(c, 0x9d3244u); return;
}
__attribute__((noinline)) void fn_009d3244(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d3244 RET */
}
__attribute__((noinline)) void fn_009d3250(X86 *RECOMP_CTX c) {
    {   /* 009d3250 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 009d3251 MOV EBP,ESP */
    {   /* 009d3253 AND ESP,0xfffffff0 */
        uint32_t r_ = (c->r[4] & 0xfffffff0u) & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 009d3256 SUB ESP,0xc0 */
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
    c->r[0] = rd32(0xad3404u);  /* 009d325c MOV EAX,dword ptr [0xad3404] */
    wr32((c->r[4] + 0xbcu), (uint32_t)(c->r[0]));  /* 009d3261 MOV dword ptr [ESP + 0xbc],EAX */
    c->r[0] = 0xa45e14u;  /* 009d3268 MOV EAX,0xa45e14 */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 009d326d MOV dword ptr [ESP + 0x10],EAX */
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 009d3271 MOV ECX,dword ptr [ESP + 0x10] */
    wr8((c->r[4] + 0xcu), (uint8_t)((uint8_t)c->r[0]));  /* 009d3275 MOV byte ptr [ESP + 0xc],AL */
    wr8((c->r[4] + 0xdu), (uint8_t)((uint8_t)(c->r[0] >> 8)));  /* 009d3279 MOV byte ptr [ESP + 0xd],AH */
    c->r[1] = shr32_f(c, c->r[1], 0x18u);  /* 009d327d SHR ECX,0x18 */
    c->r[0] = shr32_f(c, c->r[0], 0x10u);  /* 009d3280 SHR EAX,0x10 */
    wr8((c->r[4] + 0xfu), (uint8_t)((uint8_t)c->r[1]));  /* 009d3283 MOV byte ptr [ESP + 0xf],CL */
    c->r[1] = rd32((c->r[4] + 0xbcu));  /* 009d3287 MOV ECX,dword ptr [ESP + 0xbc] */
    wr8((c->r[4] + 0xeu), (uint8_t)((uint8_t)c->r[0]));  /* 009d328e MOV byte ptr [ESP + 0xe],AL */
    c->r[2] = rd32((c->r[4] + 0xcu));  /* 009d3292 MOV EDX,dword ptr [ESP + 0xc] */
    wr32(0xad1528u, (uint32_t)(c->r[2]));  /* 009d3296 MOV dword ptr [0xad1528],EDX */
    {   /* 009d329c CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x9d32a1u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x9d329cu; recomp_jump(c, 0x9d32a1u); return;
}
__attribute__((noinline)) void fn_009d32a1(X86 *RECOMP_CTX c) {
    c->r[4] = c->r[5];  /* 009d32a1 MOV ESP,EBP */
    {   /* 009d32a3 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d32a4 RET */
}
__attribute__((noinline)) void fn_009d32b0(X86 *RECOMP_CTX c) {
    {   /* 009d32b0 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 009d32b1 MOV EBP,ESP */
    {   /* 009d32b3 AND ESP,0xfffffff0 */
        uint32_t r_ = (c->r[4] & 0xfffffff0u) & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 009d32b6 SUB ESP,0x40 */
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
    c->r[0] = rd32(0xad3404u);  /* 009d32b9 MOV EAX,dword ptr [0xad3404] */
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[0]));  /* 009d32be MOV dword ptr [ESP + 0x3c],EAX */
    c->r[0] = 0xa45f80u;  /* 009d32c2 MOV EAX,0xa45f80 */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 009d32c7 MOV dword ptr [ESP + 0x10],EAX */
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 009d32cb MOV ECX,dword ptr [ESP + 0x10] */
    wr8((c->r[4] + 0xcu), (uint8_t)((uint8_t)c->r[0]));  /* 009d32cf MOV byte ptr [ESP + 0xc],AL */
    wr8((c->r[4] + 0xdu), (uint8_t)((uint8_t)(c->r[0] >> 8)));  /* 009d32d3 MOV byte ptr [ESP + 0xd],AH */
    c->r[1] = shr32_f(c, c->r[1], 0x18u);  /* 009d32d7 SHR ECX,0x18 */
    c->r[0] = shr32_f(c, c->r[0], 0x10u);  /* 009d32da SHR EAX,0x10 */
    wr8((c->r[4] + 0xfu), (uint8_t)((uint8_t)c->r[1]));  /* 009d32dd MOV byte ptr [ESP + 0xf],CL */
    c->r[1] = rd32((c->r[4] + 0x3cu));  /* 009d32e1 MOV ECX,dword ptr [ESP + 0x3c] */
    wr8((c->r[4] + 0xeu), (uint8_t)((uint8_t)c->r[0]));  /* 009d32e5 MOV byte ptr [ESP + 0xe],AL */
    c->r[2] = rd32((c->r[4] + 0xcu));  /* 009d32e9 MOV EDX,dword ptr [ESP + 0xc] */
    wr32(0xad1534u, (uint32_t)(c->r[2]));  /* 009d32ed MOV dword ptr [0xad1534],EDX */
    {   /* 009d32f3 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x9d32f8u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x9d32f3u; recomp_jump(c, 0x9d32f8u); return;
}
__attribute__((noinline)) void fn_009d32f8(X86 *RECOMP_CTX c) {
    c->r[4] = c->r[5];  /* 009d32f8 MOV ESP,EBP */
    {   /* 009d32fa POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d32fb RET */
}
__attribute__((noinline)) void fn_009d3300(X86 *RECOMP_CTX c) {
    {   /* 009d3300 PUSH 0xae7d38 */
        uint32_t v_ = 0xae7d38u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d3305 PUSH 0xa3b4b0 */
        uint32_t v_ = 0xa3b4b0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4bb9cu;  /* 009d330a MOV ECX,0xb4bb9c */
    {   /* 009d330f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d3314u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9d330fu; recomp_jump(c, 0x9d3314u); return;
}
__attribute__((noinline)) void fn_009d3314(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d3314 RET */
}
__attribute__((noinline)) void fn_009d3320(X86 *RECOMP_CTX c) {
    {   /* 009d3320 PUSH 0xae7d38 */
        uint32_t v_ = 0xae7d38u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d3325 PUSH 0xa3b49c */
        uint32_t v_ = 0xa3b49cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4bba4u;  /* 009d332a MOV ECX,0xb4bba4 */
    {   /* 009d332f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d3334u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9d332fu; recomp_jump(c, 0x9d3334u); return;
}
__attribute__((noinline)) void fn_009d3334(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d3334 RET */
}
__attribute__((noinline)) void fn_009d3340(X86 *RECOMP_CTX c) {
    {   /* 009d3340 PUSH 0xb4d1cc */
        uint32_t v_ = 0xb4d1ccu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d3345 PUSH 0xa3b41c */
        uint32_t v_ = 0xa3b41cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4bbb4u;  /* 009d334a MOV ECX,0xb4bbb4 */
    {   /* 009d334f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d3354u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9d334fu; recomp_jump(c, 0x9d3354u); return;
}
__attribute__((noinline)) void fn_009d3354(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d3354 RET */
}
__attribute__((noinline)) void fn_009d3360(X86 *RECOMP_CTX c) {
    {   /* 009d3360 PUSH 0xb49394 */
        uint32_t v_ = 0xb49394u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d3365 PUSH 0xa46080 */
        uint32_t v_ = 0xa46080u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4bbacu;  /* 009d336a MOV ECX,0xb4bbac */
    {   /* 009d336f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d3374u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9d336fu; recomp_jump(c, 0x9d3374u); return;
}
__attribute__((noinline)) void fn_009d3374(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d3374 RET */
}
__attribute__((noinline)) void fn_009d3380(X86 *RECOMP_CTX c) {
    {   /* 009d3380 PUSH 0xb4bd74 */
        uint32_t v_ = 0xb4bd74u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d3385 PUSH 0xa3b444 */
        uint32_t v_ = 0xa3b444u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4bbbcu;  /* 009d338a MOV ECX,0xb4bbbc */
    {   /* 009d338f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d3394u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9d338fu; recomp_jump(c, 0x9d3394u); return;
}
__attribute__((noinline)) void fn_009d3394(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d3394 RET */
}
__attribute__((noinline)) void fn_009d33a0(X86 *RECOMP_CTX c) {
    {   /* 009d33a0 PUSH 0xae7d38 */
        uint32_t v_ = 0xae7d38u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d33a5 PUSH 0xa442c8 */
        uint32_t v_ = 0xa442c8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4bc08u;  /* 009d33aa MOV ECX,0xb4bc08 */
    {   /* 009d33af CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d33b4u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9d33afu; recomp_jump(c, 0x9d33b4u); return;
}
__attribute__((noinline)) void fn_009d33b4(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d33b4 RET */
}
__attribute__((noinline)) void fn_009d33c0(X86 *RECOMP_CTX c) {
    {   /* 009d33c0 PUSH 0xb4bc80 */
        uint32_t v_ = 0xb4bc80u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d33c5 CALL dword ptr [0x9eb064] */
        uint32_t t_ = rd32(0x9eb064u);
        c->r[4] -= 4; wr32(c->r[4], 0x9d33cbu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x9d33c5u; recomp_jump(c, 0x9d33cbu); return;
}
__attribute__((noinline)) void fn_009d33cb(X86 *RECOMP_CTX c) {
    {   /* 009d33cb PUSH 0x9e9320 */
        uint32_t v_ = 0x9e9320u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d33d0 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9d33d5u);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9d33d0u; recomp_jump(c, 0x9d33d5u); return;
}
__attribute__((noinline)) void fn_009d33d5(X86 *RECOMP_CTX c) {
    {   /* 009d33d5 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d33d6 RET */
}
__attribute__((noinline)) void fn_009d33e0(X86 *RECOMP_CTX c) {
    {   /* 009d33e0 PUSH 0xae7d38 */
        uint32_t v_ = 0xae7d38u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d33e5 PUSH 0xa48394 */
        uint32_t v_ = 0xa48394u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4bd00u;  /* 009d33ea MOV ECX,0xb4bd00 */
    {   /* 009d33ef CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d33f4u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9d33efu; recomp_jump(c, 0x9d33f4u); return;
}
__attribute__((noinline)) void fn_009d33f4(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d33f4 RET */
}
__attribute__((noinline)) void fn_009d3400(X86 *RECOMP_CTX c) {
    {   /* 009d3400 PUSH 0xb49394 */
        uint32_t v_ = 0xb49394u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d3405 PUSH 0xa442f4 */
        uint32_t v_ = 0xa442f4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4bd08u;  /* 009d340a MOV ECX,0xb4bd08 */
    {   /* 009d340f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d3414u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9d340fu; recomp_jump(c, 0x9d3414u); return;
}
__attribute__((noinline)) void fn_009d3414(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d3414 RET */
}
__attribute__((noinline)) void fn_009d3420(X86 *RECOMP_CTX c) {
    {   /* 009d3420 PUSH 0xb492f0 */
        uint32_t v_ = 0xb492f0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d3425 PUSH 0xa483e8 */
        uint32_t v_ = 0xa483e8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4bd14u;  /* 009d342a MOV ECX,0xb4bd14 */
    {   /* 009d342f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d3434u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9d342fu; recomp_jump(c, 0x9d3434u); return;
}
__attribute__((noinline)) void fn_009d3434(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d3434 RET */
}
__attribute__((noinline)) void fn_009d3440(X86 *RECOMP_CTX c) {
    {   /* 009d3440 PUSH 0xb4bb04 */
        uint32_t v_ = 0xb4bb04u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d3445 PUSH 0xa485dc */
        uint32_t v_ = 0xa485dcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4bd1cu;  /* 009d344a MOV ECX,0xb4bd1c */
    {   /* 009d344f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d3454u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9d344fu; recomp_jump(c, 0x9d3454u); return;
}
__attribute__((noinline)) void fn_009d3454(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d3454 RET */
}
__attribute__((noinline)) void fn_009d3460(X86 *RECOMP_CTX c) {
    {   /* 009d3460 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d3465u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9d3460u; recomp_jump(c, 0x9d3465u); return;
}
__attribute__((noinline)) void fn_009d3465(X86 *RECOMP_CTX c) {
    wr32(0xb4bd48u, (uint32_t)(c->r[0]));  /* 009d3465 MOV dword ptr [0xb4bd48],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d346a RET */
}
__attribute__((noinline)) void fn_009d3470(X86 *RECOMP_CTX c) {
    {   /* 009d3470 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d3475u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9d3470u; recomp_jump(c, 0x9d3475u); return;
}
__attribute__((noinline)) void fn_009d3475(X86 *RECOMP_CTX c) {
    wr32(0xb4bd2cu, (uint32_t)(c->r[0]));  /* 009d3475 MOV dword ptr [0xb4bd2c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d347a RET */
}
__attribute__((noinline)) void fn_009d3480(X86 *RECOMP_CTX c) {
    {   /* 009d3480 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d3485u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9d3480u; recomp_jump(c, 0x9d3485u); return;
}
__attribute__((noinline)) void fn_009d3485(X86 *RECOMP_CTX c) {
    wr32(0xb4bd44u, (uint32_t)(c->r[0]));  /* 009d3485 MOV dword ptr [0xb4bd44],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d348a RET */
}
__attribute__((noinline)) void fn_009d3490(X86 *RECOMP_CTX c) {
    {   /* 009d3490 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d3495u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9d3490u; recomp_jump(c, 0x9d3495u); return;
}
__attribute__((noinline)) void fn_009d3495(X86 *RECOMP_CTX c) {
    wr32(0xb4bd6cu, (uint32_t)(c->r[0]));  /* 009d3495 MOV dword ptr [0xb4bd6c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d349a RET */
}
__attribute__((noinline)) void fn_009d34a0(X86 *RECOMP_CTX c) {
    {   /* 009d34a0 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d34a5u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9d34a0u; recomp_jump(c, 0x9d34a5u); return;
}
__attribute__((noinline)) void fn_009d34a5(X86 *RECOMP_CTX c) {
    wr32(0xb4bd50u, (uint32_t)(c->r[0]));  /* 009d34a5 MOV dword ptr [0xb4bd50],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d34aa RET */
}
__attribute__((noinline)) void fn_009d34b0(X86 *RECOMP_CTX c) {
    {   /* 009d34b0 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d34b5u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9d34b0u; recomp_jump(c, 0x9d34b5u); return;
}
__attribute__((noinline)) void fn_009d34b5(X86 *RECOMP_CTX c) {
    wr32(0xb4bd28u, (uint32_t)(c->r[0]));  /* 009d34b5 MOV dword ptr [0xb4bd28],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d34ba RET */
}
__attribute__((noinline)) void fn_009d34c0(X86 *RECOMP_CTX c) {
    {   /* 009d34c0 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d34c5u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9d34c0u; recomp_jump(c, 0x9d34c5u); return;
}
__attribute__((noinline)) void fn_009d34c5(X86 *RECOMP_CTX c) {
    wr32(0xb4bd80u, (uint32_t)(c->r[0]));  /* 009d34c5 MOV dword ptr [0xb4bd80],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d34ca RET */
}
__attribute__((noinline)) void fn_009d34d0(X86 *RECOMP_CTX c) {
    {   /* 009d34d0 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d34d5u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9d34d0u; recomp_jump(c, 0x9d34d5u); return;
}
__attribute__((noinline)) void fn_009d34d5(X86 *RECOMP_CTX c) {
    wr32(0xb4bd34u, (uint32_t)(c->r[0]));  /* 009d34d5 MOV dword ptr [0xb4bd34],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d34da RET */
}
__attribute__((noinline)) void fn_009d34e0(X86 *RECOMP_CTX c) {
    {   /* 009d34e0 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d34e5u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9d34e0u; recomp_jump(c, 0x9d34e5u); return;
}
__attribute__((noinline)) void fn_009d34e5(X86 *RECOMP_CTX c) {
    wr32(0xb4bd3cu, (uint32_t)(c->r[0]));  /* 009d34e5 MOV dword ptr [0xb4bd3c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d34ea RET */
}
__attribute__((noinline)) void fn_009d34f0(X86 *RECOMP_CTX c) {
    {   /* 009d34f0 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d34f5u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9d34f0u; recomp_jump(c, 0x9d34f5u); return;
}
__attribute__((noinline)) void fn_009d34f5(X86 *RECOMP_CTX c) {
    wr32(0xb4bd84u, (uint32_t)(c->r[0]));  /* 009d34f5 MOV dword ptr [0xb4bd84],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d34fa RET */
}
__attribute__((noinline)) void fn_009d3500(X86 *RECOMP_CTX c) {
    {   /* 009d3500 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d3505u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9d3500u; recomp_jump(c, 0x9d3505u); return;
}
__attribute__((noinline)) void fn_009d3505(X86 *RECOMP_CTX c) {
    wr32(0xb4bd64u, (uint32_t)(c->r[0]));  /* 009d3505 MOV dword ptr [0xb4bd64],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d350a RET */
}
__attribute__((noinline)) void fn_009d3510(X86 *RECOMP_CTX c) {
    {   /* 009d3510 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d3515u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9d3510u; recomp_jump(c, 0x9d3515u); return;
}
__attribute__((noinline)) void fn_009d3515(X86 *RECOMP_CTX c) {
    wr32(0xb4bd38u, (uint32_t)(c->r[0]));  /* 009d3515 MOV dword ptr [0xb4bd38],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d351a RET */
}
__attribute__((noinline)) void fn_009d3520(X86 *RECOMP_CTX c) {
    {   /* 009d3520 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d3525u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9d3520u; recomp_jump(c, 0x9d3525u); return;
}
__attribute__((noinline)) void fn_009d3525(X86 *RECOMP_CTX c) {
    wr32(0xb4bd7cu, (uint32_t)(c->r[0]));  /* 009d3525 MOV dword ptr [0xb4bd7c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d352a RET */
}
__attribute__((noinline)) void fn_009d3530(X86 *RECOMP_CTX c) {
    {   /* 009d3530 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d3535u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9d3530u; recomp_jump(c, 0x9d3535u); return;
}
__attribute__((noinline)) void fn_009d3535(X86 *RECOMP_CTX c) {
    wr32(0xb4bd30u, (uint32_t)(c->r[0]));  /* 009d3535 MOV dword ptr [0xb4bd30],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d353a RET */
}
__attribute__((noinline)) void fn_009d3540(X86 *RECOMP_CTX c) {
    {   /* 009d3540 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d3545u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9d3540u; recomp_jump(c, 0x9d3545u); return;
}
__attribute__((noinline)) void fn_009d3545(X86 *RECOMP_CTX c) {
    wr32(0xb4bd4cu, (uint32_t)(c->r[0]));  /* 009d3545 MOV dword ptr [0xb4bd4c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d354a RET */
}
__attribute__((noinline)) void fn_009d3550(X86 *RECOMP_CTX c) {
    {   /* 009d3550 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d3555u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9d3550u; recomp_jump(c, 0x9d3555u); return;
}
__attribute__((noinline)) void fn_009d3555(X86 *RECOMP_CTX c) {
    wr32(0xb4bd5cu, (uint32_t)(c->r[0]));  /* 009d3555 MOV dword ptr [0xb4bd5c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d355a RET */
}
__attribute__((noinline)) void fn_009d3560(X86 *RECOMP_CTX c) {
    {   /* 009d3560 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d3565u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9d3560u; recomp_jump(c, 0x9d3565u); return;
}
__attribute__((noinline)) void fn_009d3565(X86 *RECOMP_CTX c) {
    wr32(0xb4bd58u, (uint32_t)(c->r[0]));  /* 009d3565 MOV dword ptr [0xb4bd58],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d356a RET */
}
__attribute__((noinline)) void fn_009d3570(X86 *RECOMP_CTX c) {
    {   /* 009d3570 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d3575u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9d3570u; recomp_jump(c, 0x9d3575u); return;
}
__attribute__((noinline)) void fn_009d3575(X86 *RECOMP_CTX c) {
    wr32(0xb4bd60u, (uint32_t)(c->r[0]));  /* 009d3575 MOV dword ptr [0xb4bd60],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d357a RET */
}
__attribute__((noinline)) void fn_009d3580(X86 *RECOMP_CTX c) {
    {   /* 009d3580 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d3585u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9d3580u; recomp_jump(c, 0x9d3585u); return;
}
__attribute__((noinline)) void fn_009d3585(X86 *RECOMP_CTX c) {
    wr32(0xb4bd54u, (uint32_t)(c->r[0]));  /* 009d3585 MOV dword ptr [0xb4bd54],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d358a RET */
}
__attribute__((noinline)) void fn_009d3590(X86 *RECOMP_CTX c) {
    {   /* 009d3590 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d3595u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9d3590u; recomp_jump(c, 0x9d3595u); return;
}
__attribute__((noinline)) void fn_009d3595(X86 *RECOMP_CTX c) {
    wr32(0xb4bd40u, (uint32_t)(c->r[0]));  /* 009d3595 MOV dword ptr [0xb4bd40],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d359a RET */
}
__attribute__((noinline)) void fn_009d35a0(X86 *RECOMP_CTX c) {
    {   /* 009d35a0 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d35a5u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9d35a0u; recomp_jump(c, 0x9d35a5u); return;
}
__attribute__((noinline)) void fn_009d35a5(X86 *RECOMP_CTX c) {
    wr32(0xb4bd68u, (uint32_t)(c->r[0]));  /* 009d35a5 MOV dword ptr [0xb4bd68],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d35aa RET */
}
__attribute__((noinline)) void fn_009d35b0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb4bd70u;  /* 009d35b0 MOV ECX,0xb4bd70 */
    c->eip = 0x9d35b5u; recomp_jump(c, 0x6f0c20u); return;  /* 009d35b5 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009d35c0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb4bd24u;  /* 009d35c0 MOV ECX,0xb4bd24 */
    c->eip = 0x9d35c5u; recomp_jump(c, 0x721d00u); return;  /* 009d35c5 JMP 0x721d00 */
}
__attribute__((noinline)) void fn_009d35d0(X86 *RECOMP_CTX c) {
    {   /* 009d35d0 PUSH 0xae7d38 */
        uint32_t v_ = 0xae7d38u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d35d5 PUSH 0xa48664 */
        uint32_t v_ = 0xa48664u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4bd74u;  /* 009d35da MOV ECX,0xb4bd74 */
    {   /* 009d35df CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d35e4u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9d35dfu; recomp_jump(c, 0x9d35e4u); return;
}
__attribute__((noinline)) void fn_009d35e4(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d35e4 RET */
}
__attribute__((noinline)) void fn_009d35f0(X86 *RECOMP_CTX c) {
    {   /* 009d35f0 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d35f5u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9d35f0u; recomp_jump(c, 0x9d35f5u); return;
}
__attribute__((noinline)) void fn_009d35f5(X86 *RECOMP_CTX c) {
    wr32(0xb4bdacu, (uint32_t)(c->r[0]));  /* 009d35f5 MOV dword ptr [0xb4bdac],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d35fa RET */
}
__attribute__((noinline)) void fn_009d3600(X86 *RECOMP_CTX c) {
    {   /* 009d3600 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d3605u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9d3600u; recomp_jump(c, 0x9d3605u); return;
}
__attribute__((noinline)) void fn_009d3605(X86 *RECOMP_CTX c) {
    wr32(0xb4bd90u, (uint32_t)(c->r[0]));  /* 009d3605 MOV dword ptr [0xb4bd90],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d360a RET */
}
__attribute__((noinline)) void fn_009d3610(X86 *RECOMP_CTX c) {
    {   /* 009d3610 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d3615u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9d3610u; recomp_jump(c, 0x9d3615u); return;
}
__attribute__((noinline)) void fn_009d3615(X86 *RECOMP_CTX c) {
    wr32(0xb4bda8u, (uint32_t)(c->r[0]));  /* 009d3615 MOV dword ptr [0xb4bda8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d361a RET */
}
__attribute__((noinline)) void fn_009d3620(X86 *RECOMP_CTX c) {
    {   /* 009d3620 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d3625u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9d3620u; recomp_jump(c, 0x9d3625u); return;
}
__attribute__((noinline)) void fn_009d3625(X86 *RECOMP_CTX c) {
    wr32(0xb4bdd8u, (uint32_t)(c->r[0]));  /* 009d3625 MOV dword ptr [0xb4bdd8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d362a RET */
}
__attribute__((noinline)) void fn_009d3630(X86 *RECOMP_CTX c) {
    {   /* 009d3630 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d3635u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9d3630u; recomp_jump(c, 0x9d3635u); return;
}
__attribute__((noinline)) void fn_009d3635(X86 *RECOMP_CTX c) {
    wr32(0xb4bdb4u, (uint32_t)(c->r[0]));  /* 009d3635 MOV dword ptr [0xb4bdb4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d363a RET */
}
__attribute__((noinline)) void fn_009d3640(X86 *RECOMP_CTX c) {
    {   /* 009d3640 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d3645u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9d3640u; recomp_jump(c, 0x9d3645u); return;
}
__attribute__((noinline)) void fn_009d3645(X86 *RECOMP_CTX c) {
    wr32(0xb4bd8cu, (uint32_t)(c->r[0]));  /* 009d3645 MOV dword ptr [0xb4bd8c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d364a RET */
}
__attribute__((noinline)) void fn_009d3650(X86 *RECOMP_CTX c) {
    {   /* 009d3650 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d3655u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9d3650u; recomp_jump(c, 0x9d3655u); return;
}
__attribute__((noinline)) void fn_009d3655(X86 *RECOMP_CTX c) {
    wr32(0xb4bde4u, (uint32_t)(c->r[0]));  /* 009d3655 MOV dword ptr [0xb4bde4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d365a RET */
}
__attribute__((noinline)) void fn_009d3660(X86 *RECOMP_CTX c) {
    {   /* 009d3660 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d3665u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9d3660u; recomp_jump(c, 0x9d3665u); return;
}
__attribute__((noinline)) void fn_009d3665(X86 *RECOMP_CTX c) {
    wr32(0xb4bd98u, (uint32_t)(c->r[0]));  /* 009d3665 MOV dword ptr [0xb4bd98],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d366a RET */
}
__attribute__((noinline)) void fn_009d3670(X86 *RECOMP_CTX c) {
    {   /* 009d3670 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d3675u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9d3670u; recomp_jump(c, 0x9d3675u); return;
}
__attribute__((noinline)) void fn_009d3675(X86 *RECOMP_CTX c) {
    wr32(0xb4bda0u, (uint32_t)(c->r[0]));  /* 009d3675 MOV dword ptr [0xb4bda0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d367a RET */
}
__attribute__((noinline)) void fn_009d3680(X86 *RECOMP_CTX c) {
    {   /* 009d3680 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d3685u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9d3680u; recomp_jump(c, 0x9d3685u); return;
}
__attribute__((noinline)) void fn_009d3685(X86 *RECOMP_CTX c) {
    wr32(0xb4bde8u, (uint32_t)(c->r[0]));  /* 009d3685 MOV dword ptr [0xb4bde8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d368a RET */
}
__attribute__((noinline)) void fn_009d3690(X86 *RECOMP_CTX c) {
    {   /* 009d3690 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d3695u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9d3690u; recomp_jump(c, 0x9d3695u); return;
}
__attribute__((noinline)) void fn_009d3695(X86 *RECOMP_CTX c) {
    wr32(0xb4bdc8u, (uint32_t)(c->r[0]));  /* 009d3695 MOV dword ptr [0xb4bdc8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d369a RET */
}
__attribute__((noinline)) void fn_009d36a0(X86 *RECOMP_CTX c) {
    {   /* 009d36a0 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d36a5u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9d36a0u; recomp_jump(c, 0x9d36a5u); return;
}
__attribute__((noinline)) void fn_009d36a5(X86 *RECOMP_CTX c) {
    wr32(0xb4bd9cu, (uint32_t)(c->r[0]));  /* 009d36a5 MOV dword ptr [0xb4bd9c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d36aa RET */
}
__attribute__((noinline)) void fn_009d36b0(X86 *RECOMP_CTX c) {
    {   /* 009d36b0 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d36b5u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9d36b0u; recomp_jump(c, 0x9d36b5u); return;
}
__attribute__((noinline)) void fn_009d36b5(X86 *RECOMP_CTX c) {
    wr32(0xb4bde0u, (uint32_t)(c->r[0]));  /* 009d36b5 MOV dword ptr [0xb4bde0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d36ba RET */
}
__attribute__((noinline)) void fn_009d36c0(X86 *RECOMP_CTX c) {
    {   /* 009d36c0 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d36c5u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9d36c0u; recomp_jump(c, 0x9d36c5u); return;
}
__attribute__((noinline)) void fn_009d36c5(X86 *RECOMP_CTX c) {
    wr32(0xb4bd94u, (uint32_t)(c->r[0]));  /* 009d36c5 MOV dword ptr [0xb4bd94],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d36ca RET */
}
__attribute__((noinline)) void fn_009d36d0(X86 *RECOMP_CTX c) {
    {   /* 009d36d0 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d36d5u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9d36d0u; recomp_jump(c, 0x9d36d5u); return;
}
__attribute__((noinline)) void fn_009d36d5(X86 *RECOMP_CTX c) {
    wr32(0xb4bdb0u, (uint32_t)(c->r[0]));  /* 009d36d5 MOV dword ptr [0xb4bdb0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d36da RET */
}
__attribute__((noinline)) void fn_009d36e0(X86 *RECOMP_CTX c) {
    {   /* 009d36e0 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d36e5u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9d36e0u; recomp_jump(c, 0x9d36e5u); return;
}
__attribute__((noinline)) void fn_009d36e5(X86 *RECOMP_CTX c) {
    wr32(0xb4bdc0u, (uint32_t)(c->r[0]));  /* 009d36e5 MOV dword ptr [0xb4bdc0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d36ea RET */
}
__attribute__((noinline)) void fn_009d36f0(X86 *RECOMP_CTX c) {
    {   /* 009d36f0 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d36f5u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9d36f0u; recomp_jump(c, 0x9d36f5u); return;
}
__attribute__((noinline)) void fn_009d36f5(X86 *RECOMP_CTX c) {
    wr32(0xb4bdbcu, (uint32_t)(c->r[0]));  /* 009d36f5 MOV dword ptr [0xb4bdbc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d36fa RET */
}
__attribute__((noinline)) void fn_009d3700(X86 *RECOMP_CTX c) {
    {   /* 009d3700 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d3705u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9d3700u; recomp_jump(c, 0x9d3705u); return;
}
__attribute__((noinline)) void fn_009d3705(X86 *RECOMP_CTX c) {
    wr32(0xb4bdc4u, (uint32_t)(c->r[0]));  /* 009d3705 MOV dword ptr [0xb4bdc4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d370a RET */
}
__attribute__((noinline)) void fn_009d3710(X86 *RECOMP_CTX c) {
    {   /* 009d3710 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d3715u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9d3710u; recomp_jump(c, 0x9d3715u); return;
}
__attribute__((noinline)) void fn_009d3715(X86 *RECOMP_CTX c) {
    wr32(0xb4bdb8u, (uint32_t)(c->r[0]));  /* 009d3715 MOV dword ptr [0xb4bdb8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d371a RET */
}
__attribute__((noinline)) void fn_009d3720(X86 *RECOMP_CTX c) {
    {   /* 009d3720 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d3725u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9d3720u; recomp_jump(c, 0x9d3725u); return;
}
__attribute__((noinline)) void fn_009d3725(X86 *RECOMP_CTX c) {
    wr32(0xb4bda4u, (uint32_t)(c->r[0]));  /* 009d3725 MOV dword ptr [0xb4bda4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d372a RET */
}
__attribute__((noinline)) void fn_009d3730(X86 *RECOMP_CTX c) {
    {   /* 009d3730 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d3735u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9d3730u; recomp_jump(c, 0x9d3735u); return;
}
__attribute__((noinline)) void fn_009d3735(X86 *RECOMP_CTX c) {
    wr32(0xb4bdccu, (uint32_t)(c->r[0]));  /* 009d3735 MOV dword ptr [0xb4bdcc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d373a RET */
}
__attribute__((noinline)) void fn_009d3740(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb4bddcu;  /* 009d3740 MOV ECX,0xb4bddc */
    c->eip = 0x9d3745u; recomp_jump(c, 0x6f0c20u); return;  /* 009d3745 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009d3750(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb4bd88u;  /* 009d3750 MOV ECX,0xb4bd88 */
    c->eip = 0x9d3755u; recomp_jump(c, 0x721d00u); return;  /* 009d3755 JMP 0x721d00 */
}
__attribute__((noinline)) void fn_009d3760(X86 *RECOMP_CTX c) {
    {   /* 009d3760 PUSH 0xb4d93c */
        uint32_t v_ = 0xb4d93cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d3765 PUSH 0xa3d29c */
        uint32_t v_ = 0xa3d29cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4bdd0u;  /* 009d376a MOV ECX,0xb4bdd0 */
    {   /* 009d376f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d3774u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9d376fu; recomp_jump(c, 0x9d3774u); return;
}
__attribute__((noinline)) void fn_009d3774(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d3774 RET */
}
__attribute__((noinline)) void fn_009d3780(X86 *RECOMP_CTX c) {
    {   /* 009d3780 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d3785u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9d3780u; recomp_jump(c, 0x9d3785u); return;
}
__attribute__((noinline)) void fn_009d3785(X86 *RECOMP_CTX c) {
    wr32(0xb4be10u, (uint32_t)(c->r[0]));  /* 009d3785 MOV dword ptr [0xb4be10],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d378a RET */
}
__attribute__((noinline)) void fn_009d3790(X86 *RECOMP_CTX c) {
    {   /* 009d3790 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d3795u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9d3790u; recomp_jump(c, 0x9d3795u); return;
}
__attribute__((noinline)) void fn_009d3795(X86 *RECOMP_CTX c) {
    wr32(0xb4bdf4u, (uint32_t)(c->r[0]));  /* 009d3795 MOV dword ptr [0xb4bdf4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d379a RET */
}
__attribute__((noinline)) void fn_009d37a0(X86 *RECOMP_CTX c) {
    {   /* 009d37a0 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d37a5u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9d37a0u; recomp_jump(c, 0x9d37a5u); return;
}
__attribute__((noinline)) void fn_009d37a5(X86 *RECOMP_CTX c) {
    wr32(0xb4be0cu, (uint32_t)(c->r[0]));  /* 009d37a5 MOV dword ptr [0xb4be0c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d37aa RET */
}
__attribute__((noinline)) void fn_009d37b0(X86 *RECOMP_CTX c) {
    {   /* 009d37b0 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d37b5u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9d37b0u; recomp_jump(c, 0x9d37b5u); return;
}
__attribute__((noinline)) void fn_009d37b5(X86 *RECOMP_CTX c) {
    wr32(0xb4be3cu, (uint32_t)(c->r[0]));  /* 009d37b5 MOV dword ptr [0xb4be3c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d37ba RET */
}
__attribute__((noinline)) void fn_009d37c0(X86 *RECOMP_CTX c) {
    {   /* 009d37c0 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d37c5u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9d37c0u; recomp_jump(c, 0x9d37c5u); return;
}
__attribute__((noinline)) void fn_009d37c5(X86 *RECOMP_CTX c) {
    wr32(0xb4be18u, (uint32_t)(c->r[0]));  /* 009d37c5 MOV dword ptr [0xb4be18],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d37ca RET */
}
__attribute__((noinline)) void fn_009d37d0(X86 *RECOMP_CTX c) {
    {   /* 009d37d0 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d37d5u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9d37d0u; recomp_jump(c, 0x9d37d5u); return;
}
__attribute__((noinline)) void fn_009d37d5(X86 *RECOMP_CTX c) {
    wr32(0xb4bdf0u, (uint32_t)(c->r[0]));  /* 009d37d5 MOV dword ptr [0xb4bdf0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d37da RET */
}
__attribute__((noinline)) void fn_009d37e0(X86 *RECOMP_CTX c) {
    {   /* 009d37e0 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d37e5u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9d37e0u; recomp_jump(c, 0x9d37e5u); return;
}
__attribute__((noinline)) void fn_009d37e5(X86 *RECOMP_CTX c) {
    wr32(0xb4be48u, (uint32_t)(c->r[0]));  /* 009d37e5 MOV dword ptr [0xb4be48],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d37ea RET */
}
__attribute__((noinline)) void fn_009d37f0(X86 *RECOMP_CTX c) {
    {   /* 009d37f0 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d37f5u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9d37f0u; recomp_jump(c, 0x9d37f5u); return;
}
__attribute__((noinline)) void fn_009d37f5(X86 *RECOMP_CTX c) {
    wr32(0xb4bdfcu, (uint32_t)(c->r[0]));  /* 009d37f5 MOV dword ptr [0xb4bdfc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d37fa RET */
}
__attribute__((noinline)) void fn_009d3800(X86 *RECOMP_CTX c) {
    {   /* 009d3800 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d3805u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9d3800u; recomp_jump(c, 0x9d3805u); return;
}
__attribute__((noinline)) void fn_009d3805(X86 *RECOMP_CTX c) {
    wr32(0xb4be04u, (uint32_t)(c->r[0]));  /* 009d3805 MOV dword ptr [0xb4be04],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d380a RET */
}
__attribute__((noinline)) void fn_009d3810(X86 *RECOMP_CTX c) {
    {   /* 009d3810 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d3815u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9d3810u; recomp_jump(c, 0x9d3815u); return;
}
__attribute__((noinline)) void fn_009d3815(X86 *RECOMP_CTX c) {
    wr32(0xb4be4cu, (uint32_t)(c->r[0]));  /* 009d3815 MOV dword ptr [0xb4be4c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d381a RET */
}
__attribute__((noinline)) void fn_009d3820(X86 *RECOMP_CTX c) {
    {   /* 009d3820 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d3825u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9d3820u; recomp_jump(c, 0x9d3825u); return;
}
__attribute__((noinline)) void fn_009d3825(X86 *RECOMP_CTX c) {
    wr32(0xb4be2cu, (uint32_t)(c->r[0]));  /* 009d3825 MOV dword ptr [0xb4be2c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d382a RET */
}
__attribute__((noinline)) void fn_009d3830(X86 *RECOMP_CTX c) {
    {   /* 009d3830 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d3835u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9d3830u; recomp_jump(c, 0x9d3835u); return;
}
__attribute__((noinline)) void fn_009d3835(X86 *RECOMP_CTX c) {
    wr32(0xb4be00u, (uint32_t)(c->r[0]));  /* 009d3835 MOV dword ptr [0xb4be00],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d383a RET */
}
__attribute__((noinline)) void fn_009d3840(X86 *RECOMP_CTX c) {
    {   /* 009d3840 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d3845u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9d3840u; recomp_jump(c, 0x9d3845u); return;
}
__attribute__((noinline)) void fn_009d3845(X86 *RECOMP_CTX c) {
    wr32(0xb4be44u, (uint32_t)(c->r[0]));  /* 009d3845 MOV dword ptr [0xb4be44],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d384a RET */
}
__attribute__((noinline)) void fn_009d3850(X86 *RECOMP_CTX c) {
    {   /* 009d3850 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d3855u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9d3850u; recomp_jump(c, 0x9d3855u); return;
}
__attribute__((noinline)) void fn_009d3855(X86 *RECOMP_CTX c) {
    wr32(0xb4bdf8u, (uint32_t)(c->r[0]));  /* 009d3855 MOV dword ptr [0xb4bdf8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d385a RET */
}
__attribute__((noinline)) void fn_009d3860(X86 *RECOMP_CTX c) {
    {   /* 009d3860 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d3865u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9d3860u; recomp_jump(c, 0x9d3865u); return;
}
__attribute__((noinline)) void fn_009d3865(X86 *RECOMP_CTX c) {
    wr32(0xb4be14u, (uint32_t)(c->r[0]));  /* 009d3865 MOV dword ptr [0xb4be14],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d386a RET */
}
__attribute__((noinline)) void fn_009d3870(X86 *RECOMP_CTX c) {
    {   /* 009d3870 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d3875u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9d3870u; recomp_jump(c, 0x9d3875u); return;
}
__attribute__((noinline)) void fn_009d3875(X86 *RECOMP_CTX c) {
    wr32(0xb4be24u, (uint32_t)(c->r[0]));  /* 009d3875 MOV dword ptr [0xb4be24],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d387a RET */
}
__attribute__((noinline)) void fn_009d3880(X86 *RECOMP_CTX c) {
    {   /* 009d3880 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d3885u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9d3880u; recomp_jump(c, 0x9d3885u); return;
}
__attribute__((noinline)) void fn_009d3885(X86 *RECOMP_CTX c) {
    wr32(0xb4be20u, (uint32_t)(c->r[0]));  /* 009d3885 MOV dword ptr [0xb4be20],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d388a RET */
}
__attribute__((noinline)) void fn_009d3890(X86 *RECOMP_CTX c) {
    {   /* 009d3890 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d3895u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9d3890u; recomp_jump(c, 0x9d3895u); return;
}
__attribute__((noinline)) void fn_009d3895(X86 *RECOMP_CTX c) {
    wr32(0xb4be28u, (uint32_t)(c->r[0]));  /* 009d3895 MOV dword ptr [0xb4be28],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d389a RET */
}
__attribute__((noinline)) void fn_009d38a0(X86 *RECOMP_CTX c) {
    {   /* 009d38a0 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d38a5u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9d38a0u; recomp_jump(c, 0x9d38a5u); return;
}
__attribute__((noinline)) void fn_009d38a5(X86 *RECOMP_CTX c) {
    wr32(0xb4be1cu, (uint32_t)(c->r[0]));  /* 009d38a5 MOV dword ptr [0xb4be1c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d38aa RET */
}
__attribute__((noinline)) void fn_009d38b0(X86 *RECOMP_CTX c) {
    {   /* 009d38b0 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d38b5u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9d38b0u; recomp_jump(c, 0x9d38b5u); return;
}
__attribute__((noinline)) void fn_009d38b5(X86 *RECOMP_CTX c) {
    wr32(0xb4be08u, (uint32_t)(c->r[0]));  /* 009d38b5 MOV dword ptr [0xb4be08],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d38ba RET */
}
__attribute__((noinline)) void fn_009d38c0(X86 *RECOMP_CTX c) {
    {   /* 009d38c0 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d38c5u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9d38c0u; recomp_jump(c, 0x9d38c5u); return;
}
__attribute__((noinline)) void fn_009d38c5(X86 *RECOMP_CTX c) {
    wr32(0xb4be30u, (uint32_t)(c->r[0]));  /* 009d38c5 MOV dword ptr [0xb4be30],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d38ca RET */
}
__attribute__((noinline)) void fn_009d38d0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb4be40u;  /* 009d38d0 MOV ECX,0xb4be40 */
    c->eip = 0x9d38d5u; recomp_jump(c, 0x6f0c20u); return;  /* 009d38d5 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009d38e0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb4bdecu;  /* 009d38e0 MOV ECX,0xb4bdec */
    c->eip = 0x9d38e5u; recomp_jump(c, 0x721d00u); return;  /* 009d38e5 JMP 0x721d00 */
}
__attribute__((noinline)) void fn_009d38f0(X86 *RECOMP_CTX c) {
    {   /* 009d38f0 PUSH 0xb48a0c */
        uint32_t v_ = 0xb48a0cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d38f5 PUSH 0xa3d2b8 */
        uint32_t v_ = 0xa3d2b8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4be34u;  /* 009d38fa MOV ECX,0xb4be34 */
    {   /* 009d38ff CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d3904u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9d38ffu; recomp_jump(c, 0x9d3904u); return;
}
__attribute__((noinline)) void fn_009d3904(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d3904 RET */
}
__attribute__((noinline)) void fn_009d3910(X86 *RECOMP_CTX c) {
    {   /* 009d3910 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d3915u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9d3910u; recomp_jump(c, 0x9d3915u); return;
}
__attribute__((noinline)) void fn_009d3915(X86 *RECOMP_CTX c) {
    wr32(0xb4be74u, (uint32_t)(c->r[0]));  /* 009d3915 MOV dword ptr [0xb4be74],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d391a RET */
}
__attribute__((noinline)) void fn_009d3920(X86 *RECOMP_CTX c) {
    {   /* 009d3920 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d3925u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9d3920u; recomp_jump(c, 0x9d3925u); return;
}
__attribute__((noinline)) void fn_009d3925(X86 *RECOMP_CTX c) {
    wr32(0xb4be58u, (uint32_t)(c->r[0]));  /* 009d3925 MOV dword ptr [0xb4be58],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d392a RET */
}
__attribute__((noinline)) void fn_009d3930(X86 *RECOMP_CTX c) {
    {   /* 009d3930 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d3935u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9d3930u; recomp_jump(c, 0x9d3935u); return;
}
__attribute__((noinline)) void fn_009d3935(X86 *RECOMP_CTX c) {
    wr32(0xb4be70u, (uint32_t)(c->r[0]));  /* 009d3935 MOV dword ptr [0xb4be70],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d393a RET */
}
__attribute__((noinline)) void fn_009d3940(X86 *RECOMP_CTX c) {
    {   /* 009d3940 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d3945u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9d3940u; recomp_jump(c, 0x9d3945u); return;
}
__attribute__((noinline)) void fn_009d3945(X86 *RECOMP_CTX c) {
    wr32(0xb4bea0u, (uint32_t)(c->r[0]));  /* 009d3945 MOV dword ptr [0xb4bea0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d394a RET */
}
__attribute__((noinline)) void fn_009d3950(X86 *RECOMP_CTX c) {
    {   /* 009d3950 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d3955u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9d3950u; recomp_jump(c, 0x9d3955u); return;
}
__attribute__((noinline)) void fn_009d3955(X86 *RECOMP_CTX c) {
    wr32(0xb4be7cu, (uint32_t)(c->r[0]));  /* 009d3955 MOV dword ptr [0xb4be7c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d395a RET */
}
__attribute__((noinline)) void fn_009d3960(X86 *RECOMP_CTX c) {
    {   /* 009d3960 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d3965u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9d3960u; recomp_jump(c, 0x9d3965u); return;
}
__attribute__((noinline)) void fn_009d3965(X86 *RECOMP_CTX c) {
    wr32(0xb4be54u, (uint32_t)(c->r[0]));  /* 009d3965 MOV dword ptr [0xb4be54],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d396a RET */
}
__attribute__((noinline)) void fn_009d3970(X86 *RECOMP_CTX c) {
    {   /* 009d3970 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d3975u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9d3970u; recomp_jump(c, 0x9d3975u); return;
}
__attribute__((noinline)) void fn_009d3975(X86 *RECOMP_CTX c) {
    wr32(0xb4beacu, (uint32_t)(c->r[0]));  /* 009d3975 MOV dword ptr [0xb4beac],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d397a RET */
}
__attribute__((noinline)) void fn_009d3980(X86 *RECOMP_CTX c) {
    {   /* 009d3980 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d3985u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9d3980u; recomp_jump(c, 0x9d3985u); return;
}
__attribute__((noinline)) void fn_009d3985(X86 *RECOMP_CTX c) {
    wr32(0xb4be60u, (uint32_t)(c->r[0]));  /* 009d3985 MOV dword ptr [0xb4be60],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d398a RET */
}
__attribute__((noinline)) void fn_009d3990(X86 *RECOMP_CTX c) {
    {   /* 009d3990 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d3995u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9d3990u; recomp_jump(c, 0x9d3995u); return;
}
__attribute__((noinline)) void fn_009d3995(X86 *RECOMP_CTX c) {
    wr32(0xb4be68u, (uint32_t)(c->r[0]));  /* 009d3995 MOV dword ptr [0xb4be68],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d399a RET */
}
__attribute__((noinline)) void fn_009d39a0(X86 *RECOMP_CTX c) {
    {   /* 009d39a0 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d39a5u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9d39a0u; recomp_jump(c, 0x9d39a5u); return;
}
__attribute__((noinline)) void fn_009d39a5(X86 *RECOMP_CTX c) {
    wr32(0xb4beb0u, (uint32_t)(c->r[0]));  /* 009d39a5 MOV dword ptr [0xb4beb0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d39aa RET */
}
__attribute__((noinline)) void fn_009d39b0(X86 *RECOMP_CTX c) {
    {   /* 009d39b0 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d39b5u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9d39b0u; recomp_jump(c, 0x9d39b5u); return;
}
__attribute__((noinline)) void fn_009d39b5(X86 *RECOMP_CTX c) {
    wr32(0xb4be90u, (uint32_t)(c->r[0]));  /* 009d39b5 MOV dword ptr [0xb4be90],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d39ba RET */
}
__attribute__((noinline)) void fn_009d39c0(X86 *RECOMP_CTX c) {
    {   /* 009d39c0 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d39c5u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9d39c0u; recomp_jump(c, 0x9d39c5u); return;
}
__attribute__((noinline)) void fn_009d39c5(X86 *RECOMP_CTX c) {
    wr32(0xb4be64u, (uint32_t)(c->r[0]));  /* 009d39c5 MOV dword ptr [0xb4be64],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d39ca RET */
}
__attribute__((noinline)) void fn_009d39d0(X86 *RECOMP_CTX c) {
    {   /* 009d39d0 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d39d5u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9d39d0u; recomp_jump(c, 0x9d39d5u); return;
}
__attribute__((noinline)) void fn_009d39d5(X86 *RECOMP_CTX c) {
    wr32(0xb4bea8u, (uint32_t)(c->r[0]));  /* 009d39d5 MOV dword ptr [0xb4bea8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d39da RET */
}
__attribute__((noinline)) void fn_009d39e0(X86 *RECOMP_CTX c) {
    {   /* 009d39e0 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d39e5u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9d39e0u; recomp_jump(c, 0x9d39e5u); return;
}
__attribute__((noinline)) void fn_009d39e5(X86 *RECOMP_CTX c) {
    wr32(0xb4be5cu, (uint32_t)(c->r[0]));  /* 009d39e5 MOV dword ptr [0xb4be5c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d39ea RET */
}
__attribute__((noinline)) void fn_009d39f0(X86 *RECOMP_CTX c) {
    {   /* 009d39f0 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d39f5u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9d39f0u; recomp_jump(c, 0x9d39f5u); return;
}
__attribute__((noinline)) void fn_009d39f5(X86 *RECOMP_CTX c) {
    wr32(0xb4be78u, (uint32_t)(c->r[0]));  /* 009d39f5 MOV dword ptr [0xb4be78],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d39fa RET */
}
__attribute__((noinline)) void fn_009d3a00(X86 *RECOMP_CTX c) {
    {   /* 009d3a00 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d3a05u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9d3a00u; recomp_jump(c, 0x9d3a05u); return;
}
__attribute__((noinline)) void fn_009d3a05(X86 *RECOMP_CTX c) {
    wr32(0xb4be88u, (uint32_t)(c->r[0]));  /* 009d3a05 MOV dword ptr [0xb4be88],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d3a0a RET */
}
__attribute__((noinline)) void fn_009d3a10(X86 *RECOMP_CTX c) {
    {   /* 009d3a10 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d3a15u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9d3a10u; recomp_jump(c, 0x9d3a15u); return;
}
__attribute__((noinline)) void fn_009d3a15(X86 *RECOMP_CTX c) {
    wr32(0xb4be84u, (uint32_t)(c->r[0]));  /* 009d3a15 MOV dword ptr [0xb4be84],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d3a1a RET */
}
__attribute__((noinline)) void fn_009d3a20(X86 *RECOMP_CTX c) {
    {   /* 009d3a20 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d3a25u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9d3a20u; recomp_jump(c, 0x9d3a25u); return;
}
__attribute__((noinline)) void fn_009d3a25(X86 *RECOMP_CTX c) {
    wr32(0xb4be8cu, (uint32_t)(c->r[0]));  /* 009d3a25 MOV dword ptr [0xb4be8c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d3a2a RET */
}
__attribute__((noinline)) void fn_009d3a30(X86 *RECOMP_CTX c) {
    {   /* 009d3a30 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d3a35u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9d3a30u; recomp_jump(c, 0x9d3a35u); return;
}
__attribute__((noinline)) void fn_009d3a35(X86 *RECOMP_CTX c) {
    wr32(0xb4be80u, (uint32_t)(c->r[0]));  /* 009d3a35 MOV dword ptr [0xb4be80],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d3a3a RET */
}
__attribute__((noinline)) void fn_009d3a40(X86 *RECOMP_CTX c) {
    {   /* 009d3a40 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d3a45u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9d3a40u; recomp_jump(c, 0x9d3a45u); return;
}
__attribute__((noinline)) void fn_009d3a45(X86 *RECOMP_CTX c) {
    wr32(0xb4be6cu, (uint32_t)(c->r[0]));  /* 009d3a45 MOV dword ptr [0xb4be6c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d3a4a RET */
}
__attribute__((noinline)) void fn_009d3a50(X86 *RECOMP_CTX c) {
    {   /* 009d3a50 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d3a55u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9d3a50u; recomp_jump(c, 0x9d3a55u); return;
}
__attribute__((noinline)) void fn_009d3a55(X86 *RECOMP_CTX c) {
    wr32(0xb4be94u, (uint32_t)(c->r[0]));  /* 009d3a55 MOV dword ptr [0xb4be94],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d3a5a RET */
}
__attribute__((noinline)) void fn_009d3a60(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb4bea4u;  /* 009d3a60 MOV ECX,0xb4bea4 */
    c->eip = 0x9d3a65u; recomp_jump(c, 0x6f0c20u); return;  /* 009d3a65 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009d3a70(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb4be50u;  /* 009d3a70 MOV ECX,0xb4be50 */
    c->eip = 0x9d3a75u; recomp_jump(c, 0x721d00u); return;  /* 009d3a75 JMP 0x721d00 */
}
__attribute__((noinline)) void fn_009d3a80(X86 *RECOMP_CTX c) {
    {   /* 009d3a80 PUSH 0xb4d93c */
        uint32_t v_ = 0xb4d93cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d3a85 PUSH 0xa3d2cc */
        uint32_t v_ = 0xa3d2ccu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4be98u;  /* 009d3a8a MOV ECX,0xb4be98 */
    {   /* 009d3a8f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d3a94u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9d3a8fu; recomp_jump(c, 0x9d3a94u); return;
}
__attribute__((noinline)) void fn_009d3a94(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d3a94 RET */
}
__attribute__((noinline)) void fn_009d3aa0(X86 *RECOMP_CTX c) {
    {   /* 009d3aa0 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d3aa5u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9d3aa0u; recomp_jump(c, 0x9d3aa5u); return;
}
__attribute__((noinline)) void fn_009d3aa5(X86 *RECOMP_CTX c) {
    wr32(0xb4bed8u, (uint32_t)(c->r[0]));  /* 009d3aa5 MOV dword ptr [0xb4bed8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d3aaa RET */
}
__attribute__((noinline)) void fn_009d3ab0(X86 *RECOMP_CTX c) {
    {   /* 009d3ab0 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d3ab5u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9d3ab0u; recomp_jump(c, 0x9d3ab5u); return;
}
__attribute__((noinline)) void fn_009d3ab5(X86 *RECOMP_CTX c) {
    wr32(0xb4bebcu, (uint32_t)(c->r[0]));  /* 009d3ab5 MOV dword ptr [0xb4bebc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d3aba RET */
}
__attribute__((noinline)) void fn_009d3ac0(X86 *RECOMP_CTX c) {
    {   /* 009d3ac0 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d3ac5u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9d3ac0u; recomp_jump(c, 0x9d3ac5u); return;
}
__attribute__((noinline)) void fn_009d3ac5(X86 *RECOMP_CTX c) {
    wr32(0xb4bed4u, (uint32_t)(c->r[0]));  /* 009d3ac5 MOV dword ptr [0xb4bed4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d3aca RET */
}
__attribute__((noinline)) void fn_009d3ad0(X86 *RECOMP_CTX c) {
    {   /* 009d3ad0 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d3ad5u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9d3ad0u; recomp_jump(c, 0x9d3ad5u); return;
}
__attribute__((noinline)) void fn_009d3ad5(X86 *RECOMP_CTX c) {
    wr32(0xb4bf04u, (uint32_t)(c->r[0]));  /* 009d3ad5 MOV dword ptr [0xb4bf04],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d3ada RET */
}
__attribute__((noinline)) void fn_009d3ae0(X86 *RECOMP_CTX c) {
    {   /* 009d3ae0 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d3ae5u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9d3ae0u; recomp_jump(c, 0x9d3ae5u); return;
}
__attribute__((noinline)) void fn_009d3ae5(X86 *RECOMP_CTX c) {
    wr32(0xb4bee0u, (uint32_t)(c->r[0]));  /* 009d3ae5 MOV dword ptr [0xb4bee0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d3aea RET */
}
__attribute__((noinline)) void fn_009d3af0(X86 *RECOMP_CTX c) {
    {   /* 009d3af0 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d3af5u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9d3af0u; recomp_jump(c, 0x9d3af5u); return;
}
__attribute__((noinline)) void fn_009d3af5(X86 *RECOMP_CTX c) {
    wr32(0xb4beb8u, (uint32_t)(c->r[0]));  /* 009d3af5 MOV dword ptr [0xb4beb8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d3afa RET */
}
__attribute__((noinline)) void fn_009d3b00(X86 *RECOMP_CTX c) {
    {   /* 009d3b00 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d3b05u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9d3b00u; recomp_jump(c, 0x9d3b05u); return;
}
__attribute__((noinline)) void fn_009d3b05(X86 *RECOMP_CTX c) {
    wr32(0xb4bf10u, (uint32_t)(c->r[0]));  /* 009d3b05 MOV dword ptr [0xb4bf10],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d3b0a RET */
}
__attribute__((noinline)) void fn_009d3b10(X86 *RECOMP_CTX c) {
    {   /* 009d3b10 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d3b15u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9d3b10u; recomp_jump(c, 0x9d3b15u); return;
}
__attribute__((noinline)) void fn_009d3b15(X86 *RECOMP_CTX c) {
    wr32(0xb4bec4u, (uint32_t)(c->r[0]));  /* 009d3b15 MOV dword ptr [0xb4bec4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d3b1a RET */
}
__attribute__((noinline)) void fn_009d3b20(X86 *RECOMP_CTX c) {
    {   /* 009d3b20 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d3b25u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9d3b20u; recomp_jump(c, 0x9d3b25u); return;
}
__attribute__((noinline)) void fn_009d3b25(X86 *RECOMP_CTX c) {
    wr32(0xb4beccu, (uint32_t)(c->r[0]));  /* 009d3b25 MOV dword ptr [0xb4becc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d3b2a RET */
}
__attribute__((noinline)) void fn_009d3b30(X86 *RECOMP_CTX c) {
    {   /* 009d3b30 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d3b35u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9d3b30u; recomp_jump(c, 0x9d3b35u); return;
}
__attribute__((noinline)) void fn_009d3b35(X86 *RECOMP_CTX c) {
    wr32(0xb4bf14u, (uint32_t)(c->r[0]));  /* 009d3b35 MOV dword ptr [0xb4bf14],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d3b3a RET */
}
__attribute__((noinline)) void fn_009d3b40(X86 *RECOMP_CTX c) {
    {   /* 009d3b40 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d3b45u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9d3b40u; recomp_jump(c, 0x9d3b45u); return;
}
__attribute__((noinline)) void fn_009d3b45(X86 *RECOMP_CTX c) {
    wr32(0xb4bef4u, (uint32_t)(c->r[0]));  /* 009d3b45 MOV dword ptr [0xb4bef4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d3b4a RET */
}
__attribute__((noinline)) void fn_009d3b50(X86 *RECOMP_CTX c) {
    {   /* 009d3b50 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d3b55u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9d3b50u; recomp_jump(c, 0x9d3b55u); return;
}
__attribute__((noinline)) void fn_009d3b55(X86 *RECOMP_CTX c) {
    wr32(0xb4bec8u, (uint32_t)(c->r[0]));  /* 009d3b55 MOV dword ptr [0xb4bec8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d3b5a RET */
}
__attribute__((noinline)) void fn_009d3b60(X86 *RECOMP_CTX c) {
    {   /* 009d3b60 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d3b65u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9d3b60u; recomp_jump(c, 0x9d3b65u); return;
}
__attribute__((noinline)) void fn_009d3b65(X86 *RECOMP_CTX c) {
    wr32(0xb4bf0cu, (uint32_t)(c->r[0]));  /* 009d3b65 MOV dword ptr [0xb4bf0c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d3b6a RET */
}
__attribute__((noinline)) void fn_009d3b70(X86 *RECOMP_CTX c) {
    {   /* 009d3b70 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d3b75u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9d3b70u; recomp_jump(c, 0x9d3b75u); return;
}
__attribute__((noinline)) void fn_009d3b75(X86 *RECOMP_CTX c) {
    wr32(0xb4bec0u, (uint32_t)(c->r[0]));  /* 009d3b75 MOV dword ptr [0xb4bec0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d3b7a RET */
}
__attribute__((noinline)) void fn_009d3b80(X86 *RECOMP_CTX c) {
    {   /* 009d3b80 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d3b85u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9d3b80u; recomp_jump(c, 0x9d3b85u); return;
}
__attribute__((noinline)) void fn_009d3b85(X86 *RECOMP_CTX c) {
    wr32(0xb4bedcu, (uint32_t)(c->r[0]));  /* 009d3b85 MOV dword ptr [0xb4bedc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d3b8a RET */
}
__attribute__((noinline)) void fn_009d3b90(X86 *RECOMP_CTX c) {
    {   /* 009d3b90 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d3b95u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9d3b90u; recomp_jump(c, 0x9d3b95u); return;
}
__attribute__((noinline)) void fn_009d3b95(X86 *RECOMP_CTX c) {
    wr32(0xb4beecu, (uint32_t)(c->r[0]));  /* 009d3b95 MOV dword ptr [0xb4beec],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d3b9a RET */
}
__attribute__((noinline)) void fn_009d3ba0(X86 *RECOMP_CTX c) {
    {   /* 009d3ba0 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d3ba5u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9d3ba0u; recomp_jump(c, 0x9d3ba5u); return;
}
__attribute__((noinline)) void fn_009d3ba5(X86 *RECOMP_CTX c) {
    wr32(0xb4bee8u, (uint32_t)(c->r[0]));  /* 009d3ba5 MOV dword ptr [0xb4bee8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d3baa RET */
}
__attribute__((noinline)) void fn_009d3bb0(X86 *RECOMP_CTX c) {
    {   /* 009d3bb0 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d3bb5u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9d3bb0u; recomp_jump(c, 0x9d3bb5u); return;
}
__attribute__((noinline)) void fn_009d3bb5(X86 *RECOMP_CTX c) {
    wr32(0xb4bef0u, (uint32_t)(c->r[0]));  /* 009d3bb5 MOV dword ptr [0xb4bef0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d3bba RET */
}
__attribute__((noinline)) void fn_009d3bc0(X86 *RECOMP_CTX c) {
    {   /* 009d3bc0 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d3bc5u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9d3bc0u; recomp_jump(c, 0x9d3bc5u); return;
}
__attribute__((noinline)) void fn_009d3bc5(X86 *RECOMP_CTX c) {
    wr32(0xb4bee4u, (uint32_t)(c->r[0]));  /* 009d3bc5 MOV dword ptr [0xb4bee4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d3bca RET */
}
__attribute__((noinline)) void fn_009d3bd0(X86 *RECOMP_CTX c) {
    {   /* 009d3bd0 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d3bd5u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9d3bd0u; recomp_jump(c, 0x9d3bd5u); return;
}
__attribute__((noinline)) void fn_009d3bd5(X86 *RECOMP_CTX c) {
    wr32(0xb4bed0u, (uint32_t)(c->r[0]));  /* 009d3bd5 MOV dword ptr [0xb4bed0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d3bda RET */
}
__attribute__((noinline)) void fn_009d3be0(X86 *RECOMP_CTX c) {
    {   /* 009d3be0 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d3be5u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9d3be0u; recomp_jump(c, 0x9d3be5u); return;
}
__attribute__((noinline)) void fn_009d3be5(X86 *RECOMP_CTX c) {
    wr32(0xb4bef8u, (uint32_t)(c->r[0]));  /* 009d3be5 MOV dword ptr [0xb4bef8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d3bea RET */
}
__attribute__((noinline)) void fn_009d3bf0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb4bf08u;  /* 009d3bf0 MOV ECX,0xb4bf08 */
    c->eip = 0x9d3bf5u; recomp_jump(c, 0x6f0c20u); return;  /* 009d3bf5 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009d3c00(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb4beb4u;  /* 009d3c00 MOV ECX,0xb4beb4 */
    c->eip = 0x9d3c05u; recomp_jump(c, 0x721d00u); return;  /* 009d3c05 JMP 0x721d00 */
}
__attribute__((noinline)) void fn_009d3c10(X86 *RECOMP_CTX c) {
    {   /* 009d3c10 PUSH 0xb4d9a0 */
        uint32_t v_ = 0xb4d9a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d3c15 PUSH 0xa3d2ec */
        uint32_t v_ = 0xa3d2ecu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4befcu;  /* 009d3c1a MOV ECX,0xb4befc */
    {   /* 009d3c1f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d3c24u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9d3c1fu; recomp_jump(c, 0x9d3c24u); return;
}
__attribute__((noinline)) void fn_009d3c24(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d3c24 RET */
}
__attribute__((noinline)) void fn_009d3c30(X86 *RECOMP_CTX c) {
    {   /* 009d3c30 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d3c35u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9d3c30u; recomp_jump(c, 0x9d3c35u); return;
}
__attribute__((noinline)) void fn_009d3c35(X86 *RECOMP_CTX c) {
    wr32(0xb4bf3cu, (uint32_t)(c->r[0]));  /* 009d3c35 MOV dword ptr [0xb4bf3c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d3c3a RET */
}
__attribute__((noinline)) void fn_009d3c40(X86 *RECOMP_CTX c) {
    {   /* 009d3c40 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d3c45u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9d3c40u; recomp_jump(c, 0x9d3c45u); return;
}
__attribute__((noinline)) void fn_009d3c45(X86 *RECOMP_CTX c) {
    wr32(0xb4bf20u, (uint32_t)(c->r[0]));  /* 009d3c45 MOV dword ptr [0xb4bf20],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d3c4a RET */
}
__attribute__((noinline)) void fn_009d3c50(X86 *RECOMP_CTX c) {
    {   /* 009d3c50 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d3c55u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9d3c50u; recomp_jump(c, 0x9d3c55u); return;
}
__attribute__((noinline)) void fn_009d3c55(X86 *RECOMP_CTX c) {
    wr32(0xb4bf38u, (uint32_t)(c->r[0]));  /* 009d3c55 MOV dword ptr [0xb4bf38],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d3c5a RET */
}
__attribute__((noinline)) void fn_009d3c60(X86 *RECOMP_CTX c) {
    {   /* 009d3c60 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d3c65u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9d3c60u; recomp_jump(c, 0x9d3c65u); return;
}
__attribute__((noinline)) void fn_009d3c65(X86 *RECOMP_CTX c) {
    wr32(0xb4bf68u, (uint32_t)(c->r[0]));  /* 009d3c65 MOV dword ptr [0xb4bf68],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d3c6a RET */
}
__attribute__((noinline)) void fn_009d3c70(X86 *RECOMP_CTX c) {
    {   /* 009d3c70 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d3c75u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9d3c70u; recomp_jump(c, 0x9d3c75u); return;
}
__attribute__((noinline)) void fn_009d3c75(X86 *RECOMP_CTX c) {
    wr32(0xb4bf44u, (uint32_t)(c->r[0]));  /* 009d3c75 MOV dword ptr [0xb4bf44],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d3c7a RET */
}
__attribute__((noinline)) void fn_009d3c80(X86 *RECOMP_CTX c) {
    {   /* 009d3c80 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d3c85u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9d3c80u; recomp_jump(c, 0x9d3c85u); return;
}
__attribute__((noinline)) void fn_009d3c85(X86 *RECOMP_CTX c) {
    wr32(0xb4bf1cu, (uint32_t)(c->r[0]));  /* 009d3c85 MOV dword ptr [0xb4bf1c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d3c8a RET */
}
__attribute__((noinline)) void fn_009d3c90(X86 *RECOMP_CTX c) {
    {   /* 009d3c90 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d3c95u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9d3c90u; recomp_jump(c, 0x9d3c95u); return;
}
__attribute__((noinline)) void fn_009d3c95(X86 *RECOMP_CTX c) {
    wr32(0xb4bf74u, (uint32_t)(c->r[0]));  /* 009d3c95 MOV dword ptr [0xb4bf74],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d3c9a RET */
}
__attribute__((noinline)) void fn_009d3ca0(X86 *RECOMP_CTX c) {
    {   /* 009d3ca0 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d3ca5u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9d3ca0u; recomp_jump(c, 0x9d3ca5u); return;
}
__attribute__((noinline)) void fn_009d3ca5(X86 *RECOMP_CTX c) {
    wr32(0xb4bf28u, (uint32_t)(c->r[0]));  /* 009d3ca5 MOV dword ptr [0xb4bf28],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d3caa RET */
}
__attribute__((noinline)) void fn_009d3cb0(X86 *RECOMP_CTX c) {
    {   /* 009d3cb0 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d3cb5u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9d3cb0u; recomp_jump(c, 0x9d3cb5u); return;
}
__attribute__((noinline)) void fn_009d3cb5(X86 *RECOMP_CTX c) {
    wr32(0xb4bf30u, (uint32_t)(c->r[0]));  /* 009d3cb5 MOV dword ptr [0xb4bf30],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d3cba RET */
}
__attribute__((noinline)) void fn_009d3cc0(X86 *RECOMP_CTX c) {
    {   /* 009d3cc0 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d3cc5u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9d3cc0u; recomp_jump(c, 0x9d3cc5u); return;
}
__attribute__((noinline)) void fn_009d3cc5(X86 *RECOMP_CTX c) {
    wr32(0xb4bf78u, (uint32_t)(c->r[0]));  /* 009d3cc5 MOV dword ptr [0xb4bf78],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d3cca RET */
}
__attribute__((noinline)) void fn_009d3cd0(X86 *RECOMP_CTX c) {
    {   /* 009d3cd0 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d3cd5u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9d3cd0u; recomp_jump(c, 0x9d3cd5u); return;
}
__attribute__((noinline)) void fn_009d3cd5(X86 *RECOMP_CTX c) {
    wr32(0xb4bf58u, (uint32_t)(c->r[0]));  /* 009d3cd5 MOV dword ptr [0xb4bf58],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d3cda RET */
}
__attribute__((noinline)) void fn_009d3ce0(X86 *RECOMP_CTX c) {
    {   /* 009d3ce0 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d3ce5u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9d3ce0u; recomp_jump(c, 0x9d3ce5u); return;
}
__attribute__((noinline)) void fn_009d3ce5(X86 *RECOMP_CTX c) {
    wr32(0xb4bf2cu, (uint32_t)(c->r[0]));  /* 009d3ce5 MOV dword ptr [0xb4bf2c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d3cea RET */
}
__attribute__((noinline)) void fn_009d3cf0(X86 *RECOMP_CTX c) {
    {   /* 009d3cf0 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d3cf5u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9d3cf0u; recomp_jump(c, 0x9d3cf5u); return;
}
__attribute__((noinline)) void fn_009d3cf5(X86 *RECOMP_CTX c) {
    wr32(0xb4bf70u, (uint32_t)(c->r[0]));  /* 009d3cf5 MOV dword ptr [0xb4bf70],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d3cfa RET */
}
__attribute__((noinline)) void fn_009d3d00(X86 *RECOMP_CTX c) {
    {   /* 009d3d00 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d3d05u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9d3d00u; recomp_jump(c, 0x9d3d05u); return;
}
__attribute__((noinline)) void fn_009d3d05(X86 *RECOMP_CTX c) {
    wr32(0xb4bf24u, (uint32_t)(c->r[0]));  /* 009d3d05 MOV dword ptr [0xb4bf24],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d3d0a RET */
}
__attribute__((noinline)) void fn_009d3d10(X86 *RECOMP_CTX c) {
    {   /* 009d3d10 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d3d15u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9d3d10u; recomp_jump(c, 0x9d3d15u); return;
}
__attribute__((noinline)) void fn_009d3d15(X86 *RECOMP_CTX c) {
    wr32(0xb4bf40u, (uint32_t)(c->r[0]));  /* 009d3d15 MOV dword ptr [0xb4bf40],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d3d1a RET */
}
__attribute__((noinline)) void fn_009d3d20(X86 *RECOMP_CTX c) {
    {   /* 009d3d20 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d3d25u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9d3d20u; recomp_jump(c, 0x9d3d25u); return;
}
__attribute__((noinline)) void fn_009d3d25(X86 *RECOMP_CTX c) {
    wr32(0xb4bf50u, (uint32_t)(c->r[0]));  /* 009d3d25 MOV dword ptr [0xb4bf50],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d3d2a RET */
}
__attribute__((noinline)) void fn_009d3d30(X86 *RECOMP_CTX c) {
    {   /* 009d3d30 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d3d35u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9d3d30u; recomp_jump(c, 0x9d3d35u); return;
}
__attribute__((noinline)) void fn_009d3d35(X86 *RECOMP_CTX c) {
    wr32(0xb4bf4cu, (uint32_t)(c->r[0]));  /* 009d3d35 MOV dword ptr [0xb4bf4c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d3d3a RET */
}
__attribute__((noinline)) void fn_009d3d40(X86 *RECOMP_CTX c) {
    {   /* 009d3d40 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d3d45u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9d3d40u; recomp_jump(c, 0x9d3d45u); return;
}
__attribute__((noinline)) void fn_009d3d45(X86 *RECOMP_CTX c) {
    wr32(0xb4bf54u, (uint32_t)(c->r[0]));  /* 009d3d45 MOV dword ptr [0xb4bf54],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d3d4a RET */
}
__attribute__((noinline)) void fn_009d3d50(X86 *RECOMP_CTX c) {
    {   /* 009d3d50 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d3d55u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9d3d50u; recomp_jump(c, 0x9d3d55u); return;
}
__attribute__((noinline)) void fn_009d3d55(X86 *RECOMP_CTX c) {
    wr32(0xb4bf48u, (uint32_t)(c->r[0]));  /* 009d3d55 MOV dword ptr [0xb4bf48],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d3d5a RET */
}
__attribute__((noinline)) void fn_009d3d60(X86 *RECOMP_CTX c) {
    {   /* 009d3d60 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d3d65u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9d3d60u; recomp_jump(c, 0x9d3d65u); return;
}
__attribute__((noinline)) void fn_009d3d65(X86 *RECOMP_CTX c) {
    wr32(0xb4bf34u, (uint32_t)(c->r[0]));  /* 009d3d65 MOV dword ptr [0xb4bf34],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d3d6a RET */
}
__attribute__((noinline)) void fn_009d3d70(X86 *RECOMP_CTX c) {
    {   /* 009d3d70 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d3d75u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9d3d70u; recomp_jump(c, 0x9d3d75u); return;
}
__attribute__((noinline)) void fn_009d3d75(X86 *RECOMP_CTX c) {
    wr32(0xb4bf5cu, (uint32_t)(c->r[0]));  /* 009d3d75 MOV dword ptr [0xb4bf5c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d3d7a RET */
}
__attribute__((noinline)) void fn_009d3d80(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb4bf6cu;  /* 009d3d80 MOV ECX,0xb4bf6c */
    c->eip = 0x9d3d85u; recomp_jump(c, 0x6f0c20u); return;  /* 009d3d85 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009d3d90(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb4bf18u;  /* 009d3d90 MOV ECX,0xb4bf18 */
    c->eip = 0x9d3d95u; recomp_jump(c, 0x721d00u); return;  /* 009d3d95 JMP 0x721d00 */
}
__attribute__((noinline)) void fn_009d3da0(X86 *RECOMP_CTX c) {
    {   /* 009d3da0 PUSH 0xb48a0c */
        uint32_t v_ = 0xb48a0cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d3da5 PUSH 0xa3d344 */
        uint32_t v_ = 0xa3d344u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4bf60u;  /* 009d3daa MOV ECX,0xb4bf60 */
    {   /* 009d3daf CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d3db4u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9d3dafu; recomp_jump(c, 0x9d3db4u); return;
}
__attribute__((noinline)) void fn_009d3db4(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d3db4 RET */
}
__attribute__((noinline)) void fn_009d3dc0(X86 *RECOMP_CTX c) {
    {   /* 009d3dc0 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d3dc5u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9d3dc0u; recomp_jump(c, 0x9d3dc5u); return;
}
__attribute__((noinline)) void fn_009d3dc5(X86 *RECOMP_CTX c) {
    wr32(0xb4bfa0u, (uint32_t)(c->r[0]));  /* 009d3dc5 MOV dword ptr [0xb4bfa0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d3dca RET */
}
__attribute__((noinline)) void fn_009d3dd0(X86 *RECOMP_CTX c) {
    {   /* 009d3dd0 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d3dd5u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9d3dd0u; recomp_jump(c, 0x9d3dd5u); return;
}
__attribute__((noinline)) void fn_009d3dd5(X86 *RECOMP_CTX c) {
    wr32(0xb4bf84u, (uint32_t)(c->r[0]));  /* 009d3dd5 MOV dword ptr [0xb4bf84],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d3dda RET */
}
__attribute__((noinline)) void fn_009d3de0(X86 *RECOMP_CTX c) {
    {   /* 009d3de0 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d3de5u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9d3de0u; recomp_jump(c, 0x9d3de5u); return;
}
__attribute__((noinline)) void fn_009d3de5(X86 *RECOMP_CTX c) {
    wr32(0xb4bf9cu, (uint32_t)(c->r[0]));  /* 009d3de5 MOV dword ptr [0xb4bf9c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d3dea RET */
}
__attribute__((noinline)) void fn_009d3df0(X86 *RECOMP_CTX c) {
    {   /* 009d3df0 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d3df5u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9d3df0u; recomp_jump(c, 0x9d3df5u); return;
}
__attribute__((noinline)) void fn_009d3df5(X86 *RECOMP_CTX c) {
    wr32(0xb4bfccu, (uint32_t)(c->r[0]));  /* 009d3df5 MOV dword ptr [0xb4bfcc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d3dfa RET */
}
__attribute__((noinline)) void fn_009d3e00(X86 *RECOMP_CTX c) {
    {   /* 009d3e00 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d3e05u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9d3e00u; recomp_jump(c, 0x9d3e05u); return;
}
__attribute__((noinline)) void fn_009d3e05(X86 *RECOMP_CTX c) {
    wr32(0xb4bfa8u, (uint32_t)(c->r[0]));  /* 009d3e05 MOV dword ptr [0xb4bfa8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d3e0a RET */
}
__attribute__((noinline)) void fn_009d3e10(X86 *RECOMP_CTX c) {
    {   /* 009d3e10 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d3e15u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9d3e10u; recomp_jump(c, 0x9d3e15u); return;
}
__attribute__((noinline)) void fn_009d3e15(X86 *RECOMP_CTX c) {
    wr32(0xb4bf80u, (uint32_t)(c->r[0]));  /* 009d3e15 MOV dword ptr [0xb4bf80],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d3e1a RET */
}
__attribute__((noinline)) void fn_009d3e20(X86 *RECOMP_CTX c) {
    {   /* 009d3e20 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d3e25u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9d3e20u; recomp_jump(c, 0x9d3e25u); return;
}
__attribute__((noinline)) void fn_009d3e25(X86 *RECOMP_CTX c) {
    wr32(0xb4bfd8u, (uint32_t)(c->r[0]));  /* 009d3e25 MOV dword ptr [0xb4bfd8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d3e2a RET */
}
__attribute__((noinline)) void fn_009d3e30(X86 *RECOMP_CTX c) {
    {   /* 009d3e30 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d3e35u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9d3e30u; recomp_jump(c, 0x9d3e35u); return;
}
__attribute__((noinline)) void fn_009d3e35(X86 *RECOMP_CTX c) {
    wr32(0xb4bf8cu, (uint32_t)(c->r[0]));  /* 009d3e35 MOV dword ptr [0xb4bf8c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d3e3a RET */
}
__attribute__((noinline)) void fn_009d3e40(X86 *RECOMP_CTX c) {
    {   /* 009d3e40 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d3e45u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9d3e40u; recomp_jump(c, 0x9d3e45u); return;
}
__attribute__((noinline)) void fn_009d3e45(X86 *RECOMP_CTX c) {
    wr32(0xb4bf94u, (uint32_t)(c->r[0]));  /* 009d3e45 MOV dword ptr [0xb4bf94],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d3e4a RET */
}
__attribute__((noinline)) void fn_009d3e50(X86 *RECOMP_CTX c) {
    {   /* 009d3e50 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d3e55u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9d3e50u; recomp_jump(c, 0x9d3e55u); return;
}
__attribute__((noinline)) void fn_009d3e55(X86 *RECOMP_CTX c) {
    wr32(0xb4bfdcu, (uint32_t)(c->r[0]));  /* 009d3e55 MOV dword ptr [0xb4bfdc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d3e5a RET */
}
__attribute__((noinline)) void fn_009d3e60(X86 *RECOMP_CTX c) {
    {   /* 009d3e60 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d3e65u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9d3e60u; recomp_jump(c, 0x9d3e65u); return;
}
__attribute__((noinline)) void fn_009d3e65(X86 *RECOMP_CTX c) {
    wr32(0xb4bfbcu, (uint32_t)(c->r[0]));  /* 009d3e65 MOV dword ptr [0xb4bfbc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d3e6a RET */
}
__attribute__((noinline)) void fn_009d3e70(X86 *RECOMP_CTX c) {
    {   /* 009d3e70 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d3e75u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9d3e70u; recomp_jump(c, 0x9d3e75u); return;
}
__attribute__((noinline)) void fn_009d3e75(X86 *RECOMP_CTX c) {
    wr32(0xb4bf90u, (uint32_t)(c->r[0]));  /* 009d3e75 MOV dword ptr [0xb4bf90],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d3e7a RET */
}
__attribute__((noinline)) void fn_009d3e80(X86 *RECOMP_CTX c) {
    {   /* 009d3e80 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d3e85u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9d3e80u; recomp_jump(c, 0x9d3e85u); return;
}
__attribute__((noinline)) void fn_009d3e85(X86 *RECOMP_CTX c) {
    wr32(0xb4bfd4u, (uint32_t)(c->r[0]));  /* 009d3e85 MOV dword ptr [0xb4bfd4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d3e8a RET */
}
__attribute__((noinline)) void fn_009d3e90(X86 *RECOMP_CTX c) {
    {   /* 009d3e90 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d3e95u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9d3e90u; recomp_jump(c, 0x9d3e95u); return;
}
__attribute__((noinline)) void fn_009d3e95(X86 *RECOMP_CTX c) {
    wr32(0xb4bf88u, (uint32_t)(c->r[0]));  /* 009d3e95 MOV dword ptr [0xb4bf88],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d3e9a RET */
}
__attribute__((noinline)) void fn_009d3ea0(X86 *RECOMP_CTX c) {
    {   /* 009d3ea0 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d3ea5u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9d3ea0u; recomp_jump(c, 0x9d3ea5u); return;
}
__attribute__((noinline)) void fn_009d3ea5(X86 *RECOMP_CTX c) {
    wr32(0xb4bfa4u, (uint32_t)(c->r[0]));  /* 009d3ea5 MOV dword ptr [0xb4bfa4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d3eaa RET */
}
__attribute__((noinline)) void fn_009d3eb0(X86 *RECOMP_CTX c) {
    {   /* 009d3eb0 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d3eb5u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9d3eb0u; recomp_jump(c, 0x9d3eb5u); return;
}
__attribute__((noinline)) void fn_009d3eb5(X86 *RECOMP_CTX c) {
    wr32(0xb4bfb4u, (uint32_t)(c->r[0]));  /* 009d3eb5 MOV dword ptr [0xb4bfb4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d3eba RET */
}
__attribute__((noinline)) void fn_009d3ec0(X86 *RECOMP_CTX c) {
    {   /* 009d3ec0 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d3ec5u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9d3ec0u; recomp_jump(c, 0x9d3ec5u); return;
}
__attribute__((noinline)) void fn_009d3ec5(X86 *RECOMP_CTX c) {
    wr32(0xb4bfb0u, (uint32_t)(c->r[0]));  /* 009d3ec5 MOV dword ptr [0xb4bfb0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d3eca RET */
}
__attribute__((noinline)) void fn_009d3ed0(X86 *RECOMP_CTX c) {
    {   /* 009d3ed0 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d3ed5u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9d3ed0u; recomp_jump(c, 0x9d3ed5u); return;
}
__attribute__((noinline)) void fn_009d3ed5(X86 *RECOMP_CTX c) {
    wr32(0xb4bfb8u, (uint32_t)(c->r[0]));  /* 009d3ed5 MOV dword ptr [0xb4bfb8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d3eda RET */
}
__attribute__((noinline)) void fn_009d3ee0(X86 *RECOMP_CTX c) {
    {   /* 009d3ee0 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d3ee5u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9d3ee0u; recomp_jump(c, 0x9d3ee5u); return;
}
__attribute__((noinline)) void fn_009d3ee5(X86 *RECOMP_CTX c) {
    wr32(0xb4bfacu, (uint32_t)(c->r[0]));  /* 009d3ee5 MOV dword ptr [0xb4bfac],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d3eea RET */
}
__attribute__((noinline)) void fn_009d3ef0(X86 *RECOMP_CTX c) {
    {   /* 009d3ef0 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d3ef5u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9d3ef0u; recomp_jump(c, 0x9d3ef5u); return;
}
__attribute__((noinline)) void fn_009d3ef5(X86 *RECOMP_CTX c) {
    wr32(0xb4bf98u, (uint32_t)(c->r[0]));  /* 009d3ef5 MOV dword ptr [0xb4bf98],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d3efa RET */
}
__attribute__((noinline)) void fn_009d3f00(X86 *RECOMP_CTX c) {
    {   /* 009d3f00 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d3f05u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9d3f00u; recomp_jump(c, 0x9d3f05u); return;
}
__attribute__((noinline)) void fn_009d3f05(X86 *RECOMP_CTX c) {
    wr32(0xb4bfc0u, (uint32_t)(c->r[0]));  /* 009d3f05 MOV dword ptr [0xb4bfc0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d3f0a RET */
}
__attribute__((noinline)) void fn_009d3f10(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb4bfd0u;  /* 009d3f10 MOV ECX,0xb4bfd0 */
    c->eip = 0x9d3f15u; recomp_jump(c, 0x6f0c20u); return;  /* 009d3f15 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009d3f20(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb4bf7cu;  /* 009d3f20 MOV ECX,0xb4bf7c */
    c->eip = 0x9d3f25u; recomp_jump(c, 0x721d00u); return;  /* 009d3f25 JMP 0x721d00 */
}
__attribute__((noinline)) void fn_009d3f30(X86 *RECOMP_CTX c) {
    {   /* 009d3f30 PUSH 0xb4d93c */
        uint32_t v_ = 0xb4d93cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d3f35 PUSH 0xa3d35c */
        uint32_t v_ = 0xa3d35cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4bfc4u;  /* 009d3f3a MOV ECX,0xb4bfc4 */
    {   /* 009d3f3f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d3f44u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9d3f3fu; recomp_jump(c, 0x9d3f44u); return;
}
__attribute__((noinline)) void fn_009d3f44(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d3f44 RET */
}
__attribute__((noinline)) void fn_009d3f50(X86 *RECOMP_CTX c) {
    {   /* 009d3f50 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d3f55u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9d3f50u; recomp_jump(c, 0x9d3f55u); return;
}
__attribute__((noinline)) void fn_009d3f55(X86 *RECOMP_CTX c) {
    wr32(0xb4c004u, (uint32_t)(c->r[0]));  /* 009d3f55 MOV dword ptr [0xb4c004],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d3f5a RET */
}
__attribute__((noinline)) void fn_009d3f60(X86 *RECOMP_CTX c) {
    {   /* 009d3f60 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d3f65u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9d3f60u; recomp_jump(c, 0x9d3f65u); return;
}
__attribute__((noinline)) void fn_009d3f65(X86 *RECOMP_CTX c) {
    wr32(0xb4bfe8u, (uint32_t)(c->r[0]));  /* 009d3f65 MOV dword ptr [0xb4bfe8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d3f6a RET */
}
__attribute__((noinline)) void fn_009d3f70(X86 *RECOMP_CTX c) {
    {   /* 009d3f70 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d3f75u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9d3f70u; recomp_jump(c, 0x9d3f75u); return;
}
__attribute__((noinline)) void fn_009d3f75(X86 *RECOMP_CTX c) {
    wr32(0xb4c000u, (uint32_t)(c->r[0]));  /* 009d3f75 MOV dword ptr [0xb4c000],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d3f7a RET */
}
__attribute__((noinline)) void fn_009d3f80(X86 *RECOMP_CTX c) {
    {   /* 009d3f80 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d3f85u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9d3f80u; recomp_jump(c, 0x9d3f85u); return;
}
__attribute__((noinline)) void fn_009d3f85(X86 *RECOMP_CTX c) {
    wr32(0xb4c030u, (uint32_t)(c->r[0]));  /* 009d3f85 MOV dword ptr [0xb4c030],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d3f8a RET */
}
__attribute__((noinline)) void fn_009d3f90(X86 *RECOMP_CTX c) {
    {   /* 009d3f90 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d3f95u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9d3f90u; recomp_jump(c, 0x9d3f95u); return;
}
__attribute__((noinline)) void fn_009d3f95(X86 *RECOMP_CTX c) {
    wr32(0xb4c00cu, (uint32_t)(c->r[0]));  /* 009d3f95 MOV dword ptr [0xb4c00c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d3f9a RET */
}
__attribute__((noinline)) void fn_009d3fa0(X86 *RECOMP_CTX c) {
    {   /* 009d3fa0 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d3fa5u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9d3fa0u; recomp_jump(c, 0x9d3fa5u); return;
}
__attribute__((noinline)) void fn_009d3fa5(X86 *RECOMP_CTX c) {
    wr32(0xb4bfe4u, (uint32_t)(c->r[0]));  /* 009d3fa5 MOV dword ptr [0xb4bfe4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d3faa RET */
}
__attribute__((noinline)) void fn_009d3fb0(X86 *RECOMP_CTX c) {
    {   /* 009d3fb0 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d3fb5u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9d3fb0u; recomp_jump(c, 0x9d3fb5u); return;
}
__attribute__((noinline)) void fn_009d3fb5(X86 *RECOMP_CTX c) {
    wr32(0xb4c03cu, (uint32_t)(c->r[0]));  /* 009d3fb5 MOV dword ptr [0xb4c03c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d3fba RET */
}
__attribute__((noinline)) void fn_009d3fc0(X86 *RECOMP_CTX c) {
    {   /* 009d3fc0 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d3fc5u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9d3fc0u; recomp_jump(c, 0x9d3fc5u); return;
}
__attribute__((noinline)) void fn_009d3fc5(X86 *RECOMP_CTX c) {
    wr32(0xb4bff0u, (uint32_t)(c->r[0]));  /* 009d3fc5 MOV dword ptr [0xb4bff0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d3fca RET */
}
__attribute__((noinline)) void fn_009d3fd0(X86 *RECOMP_CTX c) {
    {   /* 009d3fd0 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d3fd5u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9d3fd0u; recomp_jump(c, 0x9d3fd5u); return;
}
__attribute__((noinline)) void fn_009d3fd5(X86 *RECOMP_CTX c) {
    wr32(0xb4bff8u, (uint32_t)(c->r[0]));  /* 009d3fd5 MOV dword ptr [0xb4bff8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d3fda RET */
}
__attribute__((noinline)) void fn_009d3fe0(X86 *RECOMP_CTX c) {
    {   /* 009d3fe0 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d3fe5u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9d3fe0u; recomp_jump(c, 0x9d3fe5u); return;
}
__attribute__((noinline)) void fn_009d3fe5(X86 *RECOMP_CTX c) {
    wr32(0xb4c040u, (uint32_t)(c->r[0]));  /* 009d3fe5 MOV dword ptr [0xb4c040],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d3fea RET */
}
__attribute__((noinline)) void fn_009d3ff0(X86 *RECOMP_CTX c) {
    {   /* 009d3ff0 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d3ff5u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9d3ff0u; recomp_jump(c, 0x9d3ff5u); return;
}
__attribute__((noinline)) void fn_009d3ff5(X86 *RECOMP_CTX c) {
    wr32(0xb4c020u, (uint32_t)(c->r[0]));  /* 009d3ff5 MOV dword ptr [0xb4c020],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d3ffa RET */
}
__attribute__((noinline)) void fn_009d4000(X86 *RECOMP_CTX c) {
    {   /* 009d4000 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d4005u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9d4000u; recomp_jump(c, 0x9d4005u); return;
}
__attribute__((noinline)) void fn_009d4005(X86 *RECOMP_CTX c) {
    wr32(0xb4bff4u, (uint32_t)(c->r[0]));  /* 009d4005 MOV dword ptr [0xb4bff4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d400a RET */
}
__attribute__((noinline)) void fn_009d4010(X86 *RECOMP_CTX c) {
    {   /* 009d4010 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d4015u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9d4010u; recomp_jump(c, 0x9d4015u); return;
}
__attribute__((noinline)) void fn_009d4015(X86 *RECOMP_CTX c) {
    wr32(0xb4c038u, (uint32_t)(c->r[0]));  /* 009d4015 MOV dword ptr [0xb4c038],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d401a RET */
}
__attribute__((noinline)) void fn_009d4020(X86 *RECOMP_CTX c) {
    {   /* 009d4020 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d4025u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9d4020u; recomp_jump(c, 0x9d4025u); return;
}
__attribute__((noinline)) void fn_009d4025(X86 *RECOMP_CTX c) {
    wr32(0xb4bfecu, (uint32_t)(c->r[0]));  /* 009d4025 MOV dword ptr [0xb4bfec],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d402a RET */
}
__attribute__((noinline)) void fn_009d4030(X86 *RECOMP_CTX c) {
    {   /* 009d4030 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d4035u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9d4030u; recomp_jump(c, 0x9d4035u); return;
}
__attribute__((noinline)) void fn_009d4035(X86 *RECOMP_CTX c) {
    wr32(0xb4c008u, (uint32_t)(c->r[0]));  /* 009d4035 MOV dword ptr [0xb4c008],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d403a RET */
}
__attribute__((noinline)) void fn_009d4040(X86 *RECOMP_CTX c) {
    {   /* 009d4040 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d4045u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9d4040u; recomp_jump(c, 0x9d4045u); return;
}
__attribute__((noinline)) void fn_009d4045(X86 *RECOMP_CTX c) {
    wr32(0xb4c018u, (uint32_t)(c->r[0]));  /* 009d4045 MOV dword ptr [0xb4c018],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d404a RET */
}
__attribute__((noinline)) void fn_009d4050(X86 *RECOMP_CTX c) {
    {   /* 009d4050 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d4055u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9d4050u; recomp_jump(c, 0x9d4055u); return;
}
__attribute__((noinline)) void fn_009d4055(X86 *RECOMP_CTX c) {
    wr32(0xb4c014u, (uint32_t)(c->r[0]));  /* 009d4055 MOV dword ptr [0xb4c014],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d405a RET */
}
__attribute__((noinline)) void fn_009d4060(X86 *RECOMP_CTX c) {
    {   /* 009d4060 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d4065u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9d4060u; recomp_jump(c, 0x9d4065u); return;
}
__attribute__((noinline)) void fn_009d4065(X86 *RECOMP_CTX c) {
    wr32(0xb4c01cu, (uint32_t)(c->r[0]));  /* 009d4065 MOV dword ptr [0xb4c01c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d406a RET */
}
__attribute__((noinline)) void fn_009d4070(X86 *RECOMP_CTX c) {
    {   /* 009d4070 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d4075u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9d4070u; recomp_jump(c, 0x9d4075u); return;
}
__attribute__((noinline)) void fn_009d4075(X86 *RECOMP_CTX c) {
    wr32(0xb4c010u, (uint32_t)(c->r[0]));  /* 009d4075 MOV dword ptr [0xb4c010],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d407a RET */
}
__attribute__((noinline)) void fn_009d4080(X86 *RECOMP_CTX c) {
    {   /* 009d4080 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d4085u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9d4080u; recomp_jump(c, 0x9d4085u); return;
}
__attribute__((noinline)) void fn_009d4085(X86 *RECOMP_CTX c) {
    wr32(0xb4bffcu, (uint32_t)(c->r[0]));  /* 009d4085 MOV dword ptr [0xb4bffc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d408a RET */
}
__attribute__((noinline)) void fn_009d4090(X86 *RECOMP_CTX c) {
    {   /* 009d4090 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d4095u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9d4090u; recomp_jump(c, 0x9d4095u); return;
}
__attribute__((noinline)) void fn_009d4095(X86 *RECOMP_CTX c) {
    wr32(0xb4c024u, (uint32_t)(c->r[0]));  /* 009d4095 MOV dword ptr [0xb4c024],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d409a RET */
}
__attribute__((noinline)) void fn_009d40a0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb4c034u;  /* 009d40a0 MOV ECX,0xb4c034 */
    c->eip = 0x9d40a5u; recomp_jump(c, 0x6f0c20u); return;  /* 009d40a5 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009d40b0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb4bfe0u;  /* 009d40b0 MOV ECX,0xb4bfe0 */
    c->eip = 0x9d40b5u; recomp_jump(c, 0x721d00u); return;  /* 009d40b5 JMP 0x721d00 */
}
__attribute__((noinline)) void fn_009d40c0(X86 *RECOMP_CTX c) {
    {   /* 009d40c0 PUSH 0xb4bd74 */
        uint32_t v_ = 0xb4bd74u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d40c5 PUSH 0xa3d378 */
        uint32_t v_ = 0xa3d378u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4c028u;  /* 009d40ca MOV ECX,0xb4c028 */
    {   /* 009d40cf CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d40d4u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9d40cfu; recomp_jump(c, 0x9d40d4u); return;
}
__attribute__((noinline)) void fn_009d40d4(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d40d4 RET */
}
__attribute__((noinline)) void fn_009d40e0(X86 *RECOMP_CTX c) {
    {   /* 009d40e0 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d40e5u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9d40e0u; recomp_jump(c, 0x9d40e5u); return;
}
__attribute__((noinline)) void fn_009d40e5(X86 *RECOMP_CTX c) {
    wr32(0xb4c070u, (uint32_t)(c->r[0]));  /* 009d40e5 MOV dword ptr [0xb4c070],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d40ea RET */
}
__attribute__((noinline)) void fn_009d40f0(X86 *RECOMP_CTX c) {
    {   /* 009d40f0 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d40f5u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9d40f0u; recomp_jump(c, 0x9d40f5u); return;
}
__attribute__((noinline)) void fn_009d40f5(X86 *RECOMP_CTX c) {
    wr32(0xb4c054u, (uint32_t)(c->r[0]));  /* 009d40f5 MOV dword ptr [0xb4c054],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d40fa RET */
}
__attribute__((noinline)) void fn_009d4100(X86 *RECOMP_CTX c) {
    {   /* 009d4100 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d4105u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9d4100u; recomp_jump(c, 0x9d4105u); return;
}
__attribute__((noinline)) void fn_009d4105(X86 *RECOMP_CTX c) {
    wr32(0xb4c06cu, (uint32_t)(c->r[0]));  /* 009d4105 MOV dword ptr [0xb4c06c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d410a RET */
}
__attribute__((noinline)) void fn_009d4110(X86 *RECOMP_CTX c) {
    {   /* 009d4110 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d4115u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9d4110u; recomp_jump(c, 0x9d4115u); return;
}
__attribute__((noinline)) void fn_009d4115(X86 *RECOMP_CTX c) {
    wr32(0xb4c09cu, (uint32_t)(c->r[0]));  /* 009d4115 MOV dword ptr [0xb4c09c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d411a RET */
}
__attribute__((noinline)) void fn_009d4120(X86 *RECOMP_CTX c) {
    {   /* 009d4120 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d4125u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9d4120u; recomp_jump(c, 0x9d4125u); return;
}
__attribute__((noinline)) void fn_009d4125(X86 *RECOMP_CTX c) {
    wr32(0xb4c078u, (uint32_t)(c->r[0]));  /* 009d4125 MOV dword ptr [0xb4c078],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d412a RET */
}
__attribute__((noinline)) void fn_009d4130(X86 *RECOMP_CTX c) {
    {   /* 009d4130 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d4135u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9d4130u; recomp_jump(c, 0x9d4135u); return;
}
__attribute__((noinline)) void fn_009d4135(X86 *RECOMP_CTX c) {
    wr32(0xb4c050u, (uint32_t)(c->r[0]));  /* 009d4135 MOV dword ptr [0xb4c050],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d413a RET */
}
__attribute__((noinline)) void fn_009d4140(X86 *RECOMP_CTX c) {
    {   /* 009d4140 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d4145u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9d4140u; recomp_jump(c, 0x9d4145u); return;
}
__attribute__((noinline)) void fn_009d4145(X86 *RECOMP_CTX c) {
    wr32(0xb4c0a8u, (uint32_t)(c->r[0]));  /* 009d4145 MOV dword ptr [0xb4c0a8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d414a RET */
}
__attribute__((noinline)) void fn_009d4150(X86 *RECOMP_CTX c) {
    {   /* 009d4150 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d4155u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9d4150u; recomp_jump(c, 0x9d4155u); return;
}
__attribute__((noinline)) void fn_009d4155(X86 *RECOMP_CTX c) {
    wr32(0xb4c05cu, (uint32_t)(c->r[0]));  /* 009d4155 MOV dword ptr [0xb4c05c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d415a RET */
}
__attribute__((noinline)) void fn_009d4160(X86 *RECOMP_CTX c) {
    {   /* 009d4160 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d4165u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9d4160u; recomp_jump(c, 0x9d4165u); return;
}
__attribute__((noinline)) void fn_009d4165(X86 *RECOMP_CTX c) {
    wr32(0xb4c064u, (uint32_t)(c->r[0]));  /* 009d4165 MOV dword ptr [0xb4c064],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d416a RET */
}
__attribute__((noinline)) void fn_009d4170(X86 *RECOMP_CTX c) {
    {   /* 009d4170 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d4175u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9d4170u; recomp_jump(c, 0x9d4175u); return;
}
__attribute__((noinline)) void fn_009d4175(X86 *RECOMP_CTX c) {
    wr32(0xb4c0acu, (uint32_t)(c->r[0]));  /* 009d4175 MOV dword ptr [0xb4c0ac],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d417a RET */
}
__attribute__((noinline)) void fn_009d4180(X86 *RECOMP_CTX c) {
    {   /* 009d4180 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d4185u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9d4180u; recomp_jump(c, 0x9d4185u); return;
}
__attribute__((noinline)) void fn_009d4185(X86 *RECOMP_CTX c) {
    wr32(0xb4c08cu, (uint32_t)(c->r[0]));  /* 009d4185 MOV dword ptr [0xb4c08c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d418a RET */
}
__attribute__((noinline)) void fn_009d4190(X86 *RECOMP_CTX c) {
    {   /* 009d4190 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d4195u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9d4190u; recomp_jump(c, 0x9d4195u); return;
}
__attribute__((noinline)) void fn_009d4195(X86 *RECOMP_CTX c) {
    wr32(0xb4c060u, (uint32_t)(c->r[0]));  /* 009d4195 MOV dword ptr [0xb4c060],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d419a RET */
}
__attribute__((noinline)) void fn_009d41a0(X86 *RECOMP_CTX c) {
    {   /* 009d41a0 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d41a5u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9d41a0u; recomp_jump(c, 0x9d41a5u); return;
}
__attribute__((noinline)) void fn_009d41a5(X86 *RECOMP_CTX c) {
    wr32(0xb4c0a4u, (uint32_t)(c->r[0]));  /* 009d41a5 MOV dword ptr [0xb4c0a4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d41aa RET */
}
__attribute__((noinline)) void fn_009d41b0(X86 *RECOMP_CTX c) {
    {   /* 009d41b0 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d41b5u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9d41b0u; recomp_jump(c, 0x9d41b5u); return;
}
__attribute__((noinline)) void fn_009d41b5(X86 *RECOMP_CTX c) {
    wr32(0xb4c058u, (uint32_t)(c->r[0]));  /* 009d41b5 MOV dword ptr [0xb4c058],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d41ba RET */
}
__attribute__((noinline)) void fn_009d41c0(X86 *RECOMP_CTX c) {
    {   /* 009d41c0 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d41c5u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9d41c0u; recomp_jump(c, 0x9d41c5u); return;
}
__attribute__((noinline)) void fn_009d41c5(X86 *RECOMP_CTX c) {
    wr32(0xb4c074u, (uint32_t)(c->r[0]));  /* 009d41c5 MOV dword ptr [0xb4c074],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d41ca RET */
}
__attribute__((noinline)) void fn_009d41d0(X86 *RECOMP_CTX c) {
    {   /* 009d41d0 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d41d5u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9d41d0u; recomp_jump(c, 0x9d41d5u); return;
}
__attribute__((noinline)) void fn_009d41d5(X86 *RECOMP_CTX c) {
    wr32(0xb4c084u, (uint32_t)(c->r[0]));  /* 009d41d5 MOV dword ptr [0xb4c084],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d41da RET */
}
__attribute__((noinline)) void fn_009d41e0(X86 *RECOMP_CTX c) {
    {   /* 009d41e0 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d41e5u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9d41e0u; recomp_jump(c, 0x9d41e5u); return;
}
__attribute__((noinline)) void fn_009d41e5(X86 *RECOMP_CTX c) {
    wr32(0xb4c080u, (uint32_t)(c->r[0]));  /* 009d41e5 MOV dword ptr [0xb4c080],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d41ea RET */
}
__attribute__((noinline)) void fn_009d41f0(X86 *RECOMP_CTX c) {
    {   /* 009d41f0 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d41f5u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9d41f0u; recomp_jump(c, 0x9d41f5u); return;
}
__attribute__((noinline)) void fn_009d41f5(X86 *RECOMP_CTX c) {
    wr32(0xb4c088u, (uint32_t)(c->r[0]));  /* 009d41f5 MOV dword ptr [0xb4c088],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d41fa RET */
}
__attribute__((noinline)) void fn_009d4200(X86 *RECOMP_CTX c) {
    {   /* 009d4200 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d4205u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9d4200u; recomp_jump(c, 0x9d4205u); return;
}
__attribute__((noinline)) void fn_009d4205(X86 *RECOMP_CTX c) {
    wr32(0xb4c07cu, (uint32_t)(c->r[0]));  /* 009d4205 MOV dword ptr [0xb4c07c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d420a RET */
}
__attribute__((noinline)) void fn_009d4210(X86 *RECOMP_CTX c) {
    {   /* 009d4210 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d4215u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9d4210u; recomp_jump(c, 0x9d4215u); return;
}
__attribute__((noinline)) void fn_009d4215(X86 *RECOMP_CTX c) {
    wr32(0xb4c068u, (uint32_t)(c->r[0]));  /* 009d4215 MOV dword ptr [0xb4c068],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d421a RET */
}
__attribute__((noinline)) void fn_009d4220(X86 *RECOMP_CTX c) {
    {   /* 009d4220 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d4225u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9d4220u; recomp_jump(c, 0x9d4225u); return;
}
__attribute__((noinline)) void fn_009d4225(X86 *RECOMP_CTX c) {
    wr32(0xb4c090u, (uint32_t)(c->r[0]));  /* 009d4225 MOV dword ptr [0xb4c090],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d422a RET */
}
__attribute__((noinline)) void fn_009d4230(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb4c0a0u;  /* 009d4230 MOV ECX,0xb4c0a0 */
    c->eip = 0x9d4235u; recomp_jump(c, 0x6f0c20u); return;  /* 009d4235 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009d4240(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb4c04cu;  /* 009d4240 MOV ECX,0xb4c04c */
    c->eip = 0x9d4245u; recomp_jump(c, 0x721d00u); return;  /* 009d4245 JMP 0x721d00 */
}
__attribute__((noinline)) void fn_009d4250(X86 *RECOMP_CTX c) {
    {   /* 009d4250 PUSH 0xb4d9a0 */
        uint32_t v_ = 0xb4d9a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d4255 PUSH 0xa3d390 */
        uint32_t v_ = 0xa3d390u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4c094u;  /* 009d425a MOV ECX,0xb4c094 */
    {   /* 009d425f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d4264u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9d425fu; recomp_jump(c, 0x9d4264u); return;
}
__attribute__((noinline)) void fn_009d4264(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d4264 RET */
}
__attribute__((noinline)) void fn_009d4270(X86 *RECOMP_CTX c) {
    {   /* 009d4270 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d4275u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9d4270u; recomp_jump(c, 0x9d4275u); return;
}
__attribute__((noinline)) void fn_009d4275(X86 *RECOMP_CTX c) {
    wr32(0xb4c0d4u, (uint32_t)(c->r[0]));  /* 009d4275 MOV dword ptr [0xb4c0d4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d427a RET */
}
__attribute__((noinline)) void fn_009d4280(X86 *RECOMP_CTX c) {
    {   /* 009d4280 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d4285u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9d4280u; recomp_jump(c, 0x9d4285u); return;
}
__attribute__((noinline)) void fn_009d4285(X86 *RECOMP_CTX c) {
    wr32(0xb4c0b8u, (uint32_t)(c->r[0]));  /* 009d4285 MOV dword ptr [0xb4c0b8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d428a RET */
}
__attribute__((noinline)) void fn_009d4290(X86 *RECOMP_CTX c) {
    {   /* 009d4290 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d4295u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9d4290u; recomp_jump(c, 0x9d4295u); return;
}
__attribute__((noinline)) void fn_009d4295(X86 *RECOMP_CTX c) {
    wr32(0xb4c0d0u, (uint32_t)(c->r[0]));  /* 009d4295 MOV dword ptr [0xb4c0d0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d429a RET */
}
__attribute__((noinline)) void fn_009d42a0(X86 *RECOMP_CTX c) {
    {   /* 009d42a0 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d42a5u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9d42a0u; recomp_jump(c, 0x9d42a5u); return;
}
__attribute__((noinline)) void fn_009d42a5(X86 *RECOMP_CTX c) {
    wr32(0xb4c100u, (uint32_t)(c->r[0]));  /* 009d42a5 MOV dword ptr [0xb4c100],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d42aa RET */
}
__attribute__((noinline)) void fn_009d42b0(X86 *RECOMP_CTX c) {
    {   /* 009d42b0 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d42b5u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9d42b0u; recomp_jump(c, 0x9d42b5u); return;
}
__attribute__((noinline)) void fn_009d42b5(X86 *RECOMP_CTX c) {
    wr32(0xb4c0dcu, (uint32_t)(c->r[0]));  /* 009d42b5 MOV dword ptr [0xb4c0dc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d42ba RET */
}
__attribute__((noinline)) void fn_009d42c0(X86 *RECOMP_CTX c) {
    {   /* 009d42c0 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d42c5u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9d42c0u; recomp_jump(c, 0x9d42c5u); return;
}
__attribute__((noinline)) void fn_009d42c5(X86 *RECOMP_CTX c) {
    wr32(0xb4c0b4u, (uint32_t)(c->r[0]));  /* 009d42c5 MOV dword ptr [0xb4c0b4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d42ca RET */
}
__attribute__((noinline)) void fn_009d42d0(X86 *RECOMP_CTX c) {
    {   /* 009d42d0 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d42d5u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9d42d0u; recomp_jump(c, 0x9d42d5u); return;
}
__attribute__((noinline)) void fn_009d42d5(X86 *RECOMP_CTX c) {
    wr32(0xb4c10cu, (uint32_t)(c->r[0]));  /* 009d42d5 MOV dword ptr [0xb4c10c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d42da RET */
}
__attribute__((noinline)) void fn_009d42e0(X86 *RECOMP_CTX c) {
    {   /* 009d42e0 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d42e5u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9d42e0u; recomp_jump(c, 0x9d42e5u); return;
}
__attribute__((noinline)) void fn_009d42e5(X86 *RECOMP_CTX c) {
    wr32(0xb4c0c0u, (uint32_t)(c->r[0]));  /* 009d42e5 MOV dword ptr [0xb4c0c0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d42ea RET */
}
__attribute__((noinline)) void fn_009d42f0(X86 *RECOMP_CTX c) {
    {   /* 009d42f0 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d42f5u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9d42f0u; recomp_jump(c, 0x9d42f5u); return;
}
__attribute__((noinline)) void fn_009d42f5(X86 *RECOMP_CTX c) {
    wr32(0xb4c0c8u, (uint32_t)(c->r[0]));  /* 009d42f5 MOV dword ptr [0xb4c0c8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d42fa RET */
}
__attribute__((noinline)) void fn_009d4300(X86 *RECOMP_CTX c) {
    {   /* 009d4300 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d4305u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9d4300u; recomp_jump(c, 0x9d4305u); return;
}
__attribute__((noinline)) void fn_009d4305(X86 *RECOMP_CTX c) {
    wr32(0xb4c110u, (uint32_t)(c->r[0]));  /* 009d4305 MOV dword ptr [0xb4c110],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d430a RET */
}
__attribute__((noinline)) void fn_009d4310(X86 *RECOMP_CTX c) {
    {   /* 009d4310 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d4315u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9d4310u; recomp_jump(c, 0x9d4315u); return;
}
__attribute__((noinline)) void fn_009d4315(X86 *RECOMP_CTX c) {
    wr32(0xb4c0f0u, (uint32_t)(c->r[0]));  /* 009d4315 MOV dword ptr [0xb4c0f0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d431a RET */
}
__attribute__((noinline)) void fn_009d4320(X86 *RECOMP_CTX c) {
    {   /* 009d4320 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d4325u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9d4320u; recomp_jump(c, 0x9d4325u); return;
}
__attribute__((noinline)) void fn_009d4325(X86 *RECOMP_CTX c) {
    wr32(0xb4c0c4u, (uint32_t)(c->r[0]));  /* 009d4325 MOV dword ptr [0xb4c0c4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d432a RET */
}
__attribute__((noinline)) void fn_009d4330(X86 *RECOMP_CTX c) {
    {   /* 009d4330 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d4335u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9d4330u; recomp_jump(c, 0x9d4335u); return;
}
__attribute__((noinline)) void fn_009d4335(X86 *RECOMP_CTX c) {
    wr32(0xb4c108u, (uint32_t)(c->r[0]));  /* 009d4335 MOV dword ptr [0xb4c108],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d433a RET */
}
__attribute__((noinline)) void fn_009d4340(X86 *RECOMP_CTX c) {
    {   /* 009d4340 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d4345u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9d4340u; recomp_jump(c, 0x9d4345u); return;
}
__attribute__((noinline)) void fn_009d4345(X86 *RECOMP_CTX c) {
    wr32(0xb4c0bcu, (uint32_t)(c->r[0]));  /* 009d4345 MOV dword ptr [0xb4c0bc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d434a RET */
}
__attribute__((noinline)) void fn_009d4350(X86 *RECOMP_CTX c) {
    {   /* 009d4350 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d4355u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9d4350u; recomp_jump(c, 0x9d4355u); return;
}
__attribute__((noinline)) void fn_009d4355(X86 *RECOMP_CTX c) {
    wr32(0xb4c0d8u, (uint32_t)(c->r[0]));  /* 009d4355 MOV dword ptr [0xb4c0d8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d435a RET */
}
__attribute__((noinline)) void fn_009d4360(X86 *RECOMP_CTX c) {
    {   /* 009d4360 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d4365u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9d4360u; recomp_jump(c, 0x9d4365u); return;
}
__attribute__((noinline)) void fn_009d4365(X86 *RECOMP_CTX c) {
    wr32(0xb4c0e8u, (uint32_t)(c->r[0]));  /* 009d4365 MOV dword ptr [0xb4c0e8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d436a RET */
}
__attribute__((noinline)) void fn_009d4370(X86 *RECOMP_CTX c) {
    {   /* 009d4370 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d4375u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9d4370u; recomp_jump(c, 0x9d4375u); return;
}
__attribute__((noinline)) void fn_009d4375(X86 *RECOMP_CTX c) {
    wr32(0xb4c0e4u, (uint32_t)(c->r[0]));  /* 009d4375 MOV dword ptr [0xb4c0e4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d437a RET */
}
__attribute__((noinline)) void fn_009d4380(X86 *RECOMP_CTX c) {
    {   /* 009d4380 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d4385u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9d4380u; recomp_jump(c, 0x9d4385u); return;
}
__attribute__((noinline)) void fn_009d4385(X86 *RECOMP_CTX c) {
    wr32(0xb4c0ecu, (uint32_t)(c->r[0]));  /* 009d4385 MOV dword ptr [0xb4c0ec],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d438a RET */
}
__attribute__((noinline)) void fn_009d4390(X86 *RECOMP_CTX c) {
    {   /* 009d4390 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d4395u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9d4390u; recomp_jump(c, 0x9d4395u); return;
}
__attribute__((noinline)) void fn_009d4395(X86 *RECOMP_CTX c) {
    wr32(0xb4c0e0u, (uint32_t)(c->r[0]));  /* 009d4395 MOV dword ptr [0xb4c0e0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d439a RET */
}
__attribute__((noinline)) void fn_009d43a0(X86 *RECOMP_CTX c) {
    {   /* 009d43a0 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d43a5u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9d43a0u; recomp_jump(c, 0x9d43a5u); return;
}
__attribute__((noinline)) void fn_009d43a5(X86 *RECOMP_CTX c) {
    wr32(0xb4c0ccu, (uint32_t)(c->r[0]));  /* 009d43a5 MOV dword ptr [0xb4c0cc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d43aa RET */
}
__attribute__((noinline)) void fn_009d43b0(X86 *RECOMP_CTX c) {
    {   /* 009d43b0 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d43b5u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9d43b0u; recomp_jump(c, 0x9d43b5u); return;
}
__attribute__((noinline)) void fn_009d43b5(X86 *RECOMP_CTX c) {
    wr32(0xb4c0f4u, (uint32_t)(c->r[0]));  /* 009d43b5 MOV dword ptr [0xb4c0f4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d43ba RET */
}
__attribute__((noinline)) void fn_009d43c0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb4c104u;  /* 009d43c0 MOV ECX,0xb4c104 */
    c->eip = 0x9d43c5u; recomp_jump(c, 0x6f0c20u); return;  /* 009d43c5 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009d43d0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb4c0b0u;  /* 009d43d0 MOV ECX,0xb4c0b0 */
    c->eip = 0x9d43d5u; recomp_jump(c, 0x721d00u); return;  /* 009d43d5 JMP 0x721d00 */
}
__attribute__((noinline)) void fn_009d43e0(X86 *RECOMP_CTX c) {
    {   /* 009d43e0 PUSH 0xb4da04 */
        uint32_t v_ = 0xb4da04u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d43e5 PUSH 0xa3d3a8 */
        uint32_t v_ = 0xa3d3a8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4c0f8u;  /* 009d43ea MOV ECX,0xb4c0f8 */
    {   /* 009d43ef CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d43f4u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9d43efu; recomp_jump(c, 0x9d43f4u); return;
}
__attribute__((noinline)) void fn_009d43f4(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d43f4 RET */
}
__attribute__((noinline)) void fn_009d4400(X86 *RECOMP_CTX c) {
    {   /* 009d4400 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d4405u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9d4400u; recomp_jump(c, 0x9d4405u); return;
}
__attribute__((noinline)) void fn_009d4405(X86 *RECOMP_CTX c) {
    wr32(0xb4c138u, (uint32_t)(c->r[0]));  /* 009d4405 MOV dword ptr [0xb4c138],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d440a RET */
}
__attribute__((noinline)) void fn_009d4410(X86 *RECOMP_CTX c) {
    {   /* 009d4410 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d4415u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9d4410u; recomp_jump(c, 0x9d4415u); return;
}
__attribute__((noinline)) void fn_009d4415(X86 *RECOMP_CTX c) {
    wr32(0xb4c11cu, (uint32_t)(c->r[0]));  /* 009d4415 MOV dword ptr [0xb4c11c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d441a RET */
}
__attribute__((noinline)) void fn_009d4420(X86 *RECOMP_CTX c) {
    {   /* 009d4420 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d4425u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9d4420u; recomp_jump(c, 0x9d4425u); return;
}
__attribute__((noinline)) void fn_009d4425(X86 *RECOMP_CTX c) {
    wr32(0xb4c134u, (uint32_t)(c->r[0]));  /* 009d4425 MOV dword ptr [0xb4c134],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d442a RET */
}
__attribute__((noinline)) void fn_009d4430(X86 *RECOMP_CTX c) {
    {   /* 009d4430 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d4435u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9d4430u; recomp_jump(c, 0x9d4435u); return;
}
__attribute__((noinline)) void fn_009d4435(X86 *RECOMP_CTX c) {
    wr32(0xb4c164u, (uint32_t)(c->r[0]));  /* 009d4435 MOV dword ptr [0xb4c164],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d443a RET */
}
__attribute__((noinline)) void fn_009d4440(X86 *RECOMP_CTX c) {
    {   /* 009d4440 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d4445u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9d4440u; recomp_jump(c, 0x9d4445u); return;
}
__attribute__((noinline)) void fn_009d4445(X86 *RECOMP_CTX c) {
    wr32(0xb4c140u, (uint32_t)(c->r[0]));  /* 009d4445 MOV dword ptr [0xb4c140],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d444a RET */
}
__attribute__((noinline)) void fn_009d4450(X86 *RECOMP_CTX c) {
    {   /* 009d4450 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d4455u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9d4450u; recomp_jump(c, 0x9d4455u); return;
}
__attribute__((noinline)) void fn_009d4455(X86 *RECOMP_CTX c) {
    wr32(0xb4c118u, (uint32_t)(c->r[0]));  /* 009d4455 MOV dword ptr [0xb4c118],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d445a RET */
}
__attribute__((noinline)) void fn_009d4460(X86 *RECOMP_CTX c) {
    {   /* 009d4460 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d4465u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9d4460u; recomp_jump(c, 0x9d4465u); return;
}
__attribute__((noinline)) void fn_009d4465(X86 *RECOMP_CTX c) {
    wr32(0xb4c170u, (uint32_t)(c->r[0]));  /* 009d4465 MOV dword ptr [0xb4c170],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d446a RET */
}
__attribute__((noinline)) void fn_009d4470(X86 *RECOMP_CTX c) {
    {   /* 009d4470 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d4475u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9d4470u; recomp_jump(c, 0x9d4475u); return;
}
__attribute__((noinline)) void fn_009d4475(X86 *RECOMP_CTX c) {
    wr32(0xb4c124u, (uint32_t)(c->r[0]));  /* 009d4475 MOV dword ptr [0xb4c124],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d447a RET */
}
__attribute__((noinline)) void fn_009d4480(X86 *RECOMP_CTX c) {
    {   /* 009d4480 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d4485u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9d4480u; recomp_jump(c, 0x9d4485u); return;
}
__attribute__((noinline)) void fn_009d4485(X86 *RECOMP_CTX c) {
    wr32(0xb4c12cu, (uint32_t)(c->r[0]));  /* 009d4485 MOV dword ptr [0xb4c12c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d448a RET */
}
__attribute__((noinline)) void fn_009d4490(X86 *RECOMP_CTX c) {
    {   /* 009d4490 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d4495u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9d4490u; recomp_jump(c, 0x9d4495u); return;
}
__attribute__((noinline)) void fn_009d4495(X86 *RECOMP_CTX c) {
    wr32(0xb4c174u, (uint32_t)(c->r[0]));  /* 009d4495 MOV dword ptr [0xb4c174],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d449a RET */
}
__attribute__((noinline)) void fn_009d44a0(X86 *RECOMP_CTX c) {
    {   /* 009d44a0 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d44a5u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9d44a0u; recomp_jump(c, 0x9d44a5u); return;
}
__attribute__((noinline)) void fn_009d44a5(X86 *RECOMP_CTX c) {
    wr32(0xb4c154u, (uint32_t)(c->r[0]));  /* 009d44a5 MOV dword ptr [0xb4c154],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d44aa RET */
}
__attribute__((noinline)) void fn_009d44b0(X86 *RECOMP_CTX c) {
    {   /* 009d44b0 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d44b5u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9d44b0u; recomp_jump(c, 0x9d44b5u); return;
}
__attribute__((noinline)) void fn_009d44b5(X86 *RECOMP_CTX c) {
    wr32(0xb4c128u, (uint32_t)(c->r[0]));  /* 009d44b5 MOV dword ptr [0xb4c128],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d44ba RET */
}
__attribute__((noinline)) void fn_009d44c0(X86 *RECOMP_CTX c) {
    {   /* 009d44c0 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d44c5u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9d44c0u; recomp_jump(c, 0x9d44c5u); return;
}
__attribute__((noinline)) void fn_009d44c5(X86 *RECOMP_CTX c) {
    wr32(0xb4c16cu, (uint32_t)(c->r[0]));  /* 009d44c5 MOV dword ptr [0xb4c16c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d44ca RET */
}
__attribute__((noinline)) void fn_009d44d0(X86 *RECOMP_CTX c) {
    {   /* 009d44d0 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d44d5u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9d44d0u; recomp_jump(c, 0x9d44d5u); return;
}
__attribute__((noinline)) void fn_009d44d5(X86 *RECOMP_CTX c) {
    wr32(0xb4c120u, (uint32_t)(c->r[0]));  /* 009d44d5 MOV dword ptr [0xb4c120],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d44da RET */
}
__attribute__((noinline)) void fn_009d44e0(X86 *RECOMP_CTX c) {
    {   /* 009d44e0 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d44e5u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9d44e0u; recomp_jump(c, 0x9d44e5u); return;
}
__attribute__((noinline)) void fn_009d44e5(X86 *RECOMP_CTX c) {
    wr32(0xb4c13cu, (uint32_t)(c->r[0]));  /* 009d44e5 MOV dword ptr [0xb4c13c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d44ea RET */
}
__attribute__((noinline)) void fn_009d44f0(X86 *RECOMP_CTX c) {
    {   /* 009d44f0 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d44f5u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9d44f0u; recomp_jump(c, 0x9d44f5u); return;
}
__attribute__((noinline)) void fn_009d44f5(X86 *RECOMP_CTX c) {
    wr32(0xb4c14cu, (uint32_t)(c->r[0]));  /* 009d44f5 MOV dword ptr [0xb4c14c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d44fa RET */
}
__attribute__((noinline)) void fn_009d4500(X86 *RECOMP_CTX c) {
    {   /* 009d4500 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d4505u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9d4500u; recomp_jump(c, 0x9d4505u); return;
}
__attribute__((noinline)) void fn_009d4505(X86 *RECOMP_CTX c) {
    wr32(0xb4c148u, (uint32_t)(c->r[0]));  /* 009d4505 MOV dword ptr [0xb4c148],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d450a RET */
}
__attribute__((noinline)) void fn_009d4510(X86 *RECOMP_CTX c) {
    {   /* 009d4510 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d4515u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9d4510u; recomp_jump(c, 0x9d4515u); return;
}
__attribute__((noinline)) void fn_009d4515(X86 *RECOMP_CTX c) {
    wr32(0xb4c150u, (uint32_t)(c->r[0]));  /* 009d4515 MOV dword ptr [0xb4c150],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d451a RET */
}
__attribute__((noinline)) void fn_009d4520(X86 *RECOMP_CTX c) {
    {   /* 009d4520 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d4525u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9d4520u; recomp_jump(c, 0x9d4525u); return;
}
__attribute__((noinline)) void fn_009d4525(X86 *RECOMP_CTX c) {
    wr32(0xb4c144u, (uint32_t)(c->r[0]));  /* 009d4525 MOV dword ptr [0xb4c144],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d452a RET */
}
__attribute__((noinline)) void fn_009d4530(X86 *RECOMP_CTX c) {
    {   /* 009d4530 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d4535u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9d4530u; recomp_jump(c, 0x9d4535u); return;
}
__attribute__((noinline)) void fn_009d4535(X86 *RECOMP_CTX c) {
    wr32(0xb4c130u, (uint32_t)(c->r[0]));  /* 009d4535 MOV dword ptr [0xb4c130],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d453a RET */
}
__attribute__((noinline)) void fn_009d4540(X86 *RECOMP_CTX c) {
    {   /* 009d4540 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d4545u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9d4540u; recomp_jump(c, 0x9d4545u); return;
}
__attribute__((noinline)) void fn_009d4545(X86 *RECOMP_CTX c) {
    wr32(0xb4c158u, (uint32_t)(c->r[0]));  /* 009d4545 MOV dword ptr [0xb4c158],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d454a RET */
}
__attribute__((noinline)) void fn_009d4550(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb4c168u;  /* 009d4550 MOV ECX,0xb4c168 */
    c->eip = 0x9d4555u; recomp_jump(c, 0x6f0c20u); return;  /* 009d4555 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009d4560(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb4c114u;  /* 009d4560 MOV ECX,0xb4c114 */
    c->eip = 0x9d4565u; recomp_jump(c, 0x721d00u); return;  /* 009d4565 JMP 0x721d00 */
}
__attribute__((noinline)) void fn_009d4570(X86 *RECOMP_CTX c) {
    {   /* 009d4570 PUSH 0xb4da68 */
        uint32_t v_ = 0xb4da68u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d4575 PUSH 0xa3d3f4 */
        uint32_t v_ = 0xa3d3f4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4c15cu;  /* 009d457a MOV ECX,0xb4c15c */
    {   /* 009d457f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d4584u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9d457fu; recomp_jump(c, 0x9d4584u); return;
}
__attribute__((noinline)) void fn_009d4584(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d4584 RET */
}
__attribute__((noinline)) void fn_009d4590(X86 *RECOMP_CTX c) {
    {   /* 009d4590 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d4595u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9d4590u; recomp_jump(c, 0x9d4595u); return;
}
__attribute__((noinline)) void fn_009d4595(X86 *RECOMP_CTX c) {
    wr32(0xb4c19cu, (uint32_t)(c->r[0]));  /* 009d4595 MOV dword ptr [0xb4c19c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d459a RET */
}
__attribute__((noinline)) void fn_009d45a0(X86 *RECOMP_CTX c) {
    {   /* 009d45a0 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d45a5u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9d45a0u; recomp_jump(c, 0x9d45a5u); return;
}
__attribute__((noinline)) void fn_009d45a5(X86 *RECOMP_CTX c) {
    wr32(0xb4c180u, (uint32_t)(c->r[0]));  /* 009d45a5 MOV dword ptr [0xb4c180],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d45aa RET */
}
__attribute__((noinline)) void fn_009d45b0(X86 *RECOMP_CTX c) {
    {   /* 009d45b0 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d45b5u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9d45b0u; recomp_jump(c, 0x9d45b5u); return;
}
__attribute__((noinline)) void fn_009d45b5(X86 *RECOMP_CTX c) {
    wr32(0xb4c198u, (uint32_t)(c->r[0]));  /* 009d45b5 MOV dword ptr [0xb4c198],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d45ba RET */
}
__attribute__((noinline)) void fn_009d45c0(X86 *RECOMP_CTX c) {
    {   /* 009d45c0 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d45c5u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9d45c0u; recomp_jump(c, 0x9d45c5u); return;
}
__attribute__((noinline)) void fn_009d45c5(X86 *RECOMP_CTX c) {
    wr32(0xb4c1c8u, (uint32_t)(c->r[0]));  /* 009d45c5 MOV dword ptr [0xb4c1c8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d45ca RET */
}
__attribute__((noinline)) void fn_009d45d0(X86 *RECOMP_CTX c) {
    {   /* 009d45d0 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d45d5u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9d45d0u; recomp_jump(c, 0x9d45d5u); return;
}
__attribute__((noinline)) void fn_009d45d5(X86 *RECOMP_CTX c) {
    wr32(0xb4c1a4u, (uint32_t)(c->r[0]));  /* 009d45d5 MOV dword ptr [0xb4c1a4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d45da RET */
}
__attribute__((noinline)) void fn_009d45e0(X86 *RECOMP_CTX c) {
    {   /* 009d45e0 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d45e5u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9d45e0u; recomp_jump(c, 0x9d45e5u); return;
}
bool unit_009d0004(X86* c, uint32_t va) {
    switch (va) {
    case 0x9d0004: fn_009d0004(c); return true;
    case 0x9d0010: fn_009d0010(c); return true;
    case 0x9d0015: fn_009d0015(c); return true;
    case 0x9d0020: fn_009d0020(c); return true;
    case 0x9d0025: fn_009d0025(c); return true;
    case 0x9d0030: fn_009d0030(c); return true;
    case 0x9d0035: fn_009d0035(c); return true;
    case 0x9d0040: fn_009d0040(c); return true;
    case 0x9d0045: fn_009d0045(c); return true;
    case 0x9d0050: fn_009d0050(c); return true;
    case 0x9d0055: fn_009d0055(c); return true;
    case 0x9d0060: fn_009d0060(c); return true;
    case 0x9d0065: fn_009d0065(c); return true;
    case 0x9d0070: fn_009d0070(c); return true;
    case 0x9d0075: fn_009d0075(c); return true;
    case 0x9d0080: fn_009d0080(c); return true;
    case 0x9d0085: fn_009d0085(c); return true;
    case 0x9d0090: fn_009d0090(c); return true;
    case 0x9d0095: fn_009d0095(c); return true;
    case 0x9d00a0: fn_009d00a0(c); return true;
    case 0x9d00a5: fn_009d00a5(c); return true;
    case 0x9d00b0: fn_009d00b0(c); return true;
    case 0x9d00b5: fn_009d00b5(c); return true;
    case 0x9d00c0: fn_009d00c0(c); return true;
    case 0x9d00c5: fn_009d00c5(c); return true;
    case 0x9d00d0: fn_009d00d0(c); return true;
    case 0x9d00d5: fn_009d00d5(c); return true;
    case 0x9d00e0: fn_009d00e0(c); return true;
    case 0x9d00e5: fn_009d00e5(c); return true;
    case 0x9d00f0: fn_009d00f0(c); return true;
    case 0x9d00f5: fn_009d00f5(c); return true;
    case 0x9d0100: fn_009d0100(c); return true;
    case 0x9d0105: fn_009d0105(c); return true;
    case 0x9d0110: fn_009d0110(c); return true;
    case 0x9d0115: fn_009d0115(c); return true;
    case 0x9d0120: fn_009d0120(c); return true;
    case 0x9d0125: fn_009d0125(c); return true;
    case 0x9d0130: fn_009d0130(c); return true;
    case 0x9d0135: fn_009d0135(c); return true;
    case 0x9d0140: fn_009d0140(c); return true;
    case 0x9d0145: fn_009d0145(c); return true;
    case 0x9d0150: fn_009d0150(c); return true;
    case 0x9d0155: fn_009d0155(c); return true;
    case 0x9d0160: fn_009d0160(c); return true;
    case 0x9d0170: fn_009d0170(c); return true;
    case 0x9d0184: fn_009d0184(c); return true;
    case 0x9d0190: fn_009d0190(c); return true;
    case 0x9d0195: fn_009d0195(c); return true;
    case 0x9d01a0: fn_009d01a0(c); return true;
    case 0x9d01a5: fn_009d01a5(c); return true;
    case 0x9d01b0: fn_009d01b0(c); return true;
    case 0x9d01b5: fn_009d01b5(c); return true;
    case 0x9d01c0: fn_009d01c0(c); return true;
    case 0x9d01c5: fn_009d01c5(c); return true;
    case 0x9d01d0: fn_009d01d0(c); return true;
    case 0x9d01d5: fn_009d01d5(c); return true;
    case 0x9d01e0: fn_009d01e0(c); return true;
    case 0x9d01e5: fn_009d01e5(c); return true;
    case 0x9d01f0: fn_009d01f0(c); return true;
    case 0x9d01f5: fn_009d01f5(c); return true;
    case 0x9d0200: fn_009d0200(c); return true;
    case 0x9d0205: fn_009d0205(c); return true;
    case 0x9d0210: fn_009d0210(c); return true;
    case 0x9d0215: fn_009d0215(c); return true;
    case 0x9d0220: fn_009d0220(c); return true;
    case 0x9d0225: fn_009d0225(c); return true;
    case 0x9d0230: fn_009d0230(c); return true;
    case 0x9d0235: fn_009d0235(c); return true;
    case 0x9d0240: fn_009d0240(c); return true;
    case 0x9d0245: fn_009d0245(c); return true;
    case 0x9d0250: fn_009d0250(c); return true;
    case 0x9d0255: fn_009d0255(c); return true;
    case 0x9d0260: fn_009d0260(c); return true;
    case 0x9d0265: fn_009d0265(c); return true;
    case 0x9d0270: fn_009d0270(c); return true;
    case 0x9d0275: fn_009d0275(c); return true;
    case 0x9d0280: fn_009d0280(c); return true;
    case 0x9d0285: fn_009d0285(c); return true;
    case 0x9d0290: fn_009d0290(c); return true;
    case 0x9d0295: fn_009d0295(c); return true;
    case 0x9d02a0: fn_009d02a0(c); return true;
    case 0x9d02a5: fn_009d02a5(c); return true;
    case 0x9d02b0: fn_009d02b0(c); return true;
    case 0x9d02b5: fn_009d02b5(c); return true;
    case 0x9d02c0: fn_009d02c0(c); return true;
    case 0x9d02c5: fn_009d02c5(c); return true;
    case 0x9d02d0: fn_009d02d0(c); return true;
    case 0x9d02d5: fn_009d02d5(c); return true;
    case 0x9d02e0: fn_009d02e0(c); return true;
    case 0x9d02f0: fn_009d02f0(c); return true;
    case 0x9d0304: fn_009d0304(c); return true;
    case 0x9d0310: fn_009d0310(c); return true;
    case 0x9d0315: fn_009d0315(c); return true;
    case 0x9d0320: fn_009d0320(c); return true;
    case 0x9d0325: fn_009d0325(c); return true;
    case 0x9d0330: fn_009d0330(c); return true;
    case 0x9d0335: fn_009d0335(c); return true;
    case 0x9d0340: fn_009d0340(c); return true;
    case 0x9d0345: fn_009d0345(c); return true;
    case 0x9d0350: fn_009d0350(c); return true;
    case 0x9d0355: fn_009d0355(c); return true;
    case 0x9d0360: fn_009d0360(c); return true;
    case 0x9d0365: fn_009d0365(c); return true;
    case 0x9d0370: fn_009d0370(c); return true;
    case 0x9d0375: fn_009d0375(c); return true;
    case 0x9d0380: fn_009d0380(c); return true;
    case 0x9d0385: fn_009d0385(c); return true;
    case 0x9d0390: fn_009d0390(c); return true;
    case 0x9d0395: fn_009d0395(c); return true;
    case 0x9d03a0: fn_009d03a0(c); return true;
    case 0x9d03a5: fn_009d03a5(c); return true;
    case 0x9d03b0: fn_009d03b0(c); return true;
    case 0x9d03b5: fn_009d03b5(c); return true;
    case 0x9d03c0: fn_009d03c0(c); return true;
    case 0x9d03c5: fn_009d03c5(c); return true;
    case 0x9d03d0: fn_009d03d0(c); return true;
    case 0x9d03d5: fn_009d03d5(c); return true;
    case 0x9d03e0: fn_009d03e0(c); return true;
    case 0x9d03e5: fn_009d03e5(c); return true;
    case 0x9d03f0: fn_009d03f0(c); return true;
    case 0x9d03f5: fn_009d03f5(c); return true;
    case 0x9d0400: fn_009d0400(c); return true;
    case 0x9d0405: fn_009d0405(c); return true;
    case 0x9d0410: fn_009d0410(c); return true;
    case 0x9d0415: fn_009d0415(c); return true;
    case 0x9d0420: fn_009d0420(c); return true;
    case 0x9d0425: fn_009d0425(c); return true;
    case 0x9d0430: fn_009d0430(c); return true;
    case 0x9d0435: fn_009d0435(c); return true;
    case 0x9d0440: fn_009d0440(c); return true;
    case 0x9d0445: fn_009d0445(c); return true;
    case 0x9d0450: fn_009d0450(c); return true;
    case 0x9d0455: fn_009d0455(c); return true;
    case 0x9d0460: fn_009d0460(c); return true;
    case 0x9d0470: fn_009d0470(c); return true;
    case 0x9d0484: fn_009d0484(c); return true;
    case 0x9d0490: fn_009d0490(c); return true;
    case 0x9d0495: fn_009d0495(c); return true;
    case 0x9d04a0: fn_009d04a0(c); return true;
    case 0x9d04a5: fn_009d04a5(c); return true;
    case 0x9d04b0: fn_009d04b0(c); return true;
    case 0x9d04b5: fn_009d04b5(c); return true;
    case 0x9d04c0: fn_009d04c0(c); return true;
    case 0x9d04c5: fn_009d04c5(c); return true;
    case 0x9d04d0: fn_009d04d0(c); return true;
    case 0x9d04d5: fn_009d04d5(c); return true;
    case 0x9d04e0: fn_009d04e0(c); return true;
    case 0x9d04e5: fn_009d04e5(c); return true;
    case 0x9d04f0: fn_009d04f0(c); return true;
    case 0x9d04f5: fn_009d04f5(c); return true;
    case 0x9d0500: fn_009d0500(c); return true;
    case 0x9d0505: fn_009d0505(c); return true;
    case 0x9d0510: fn_009d0510(c); return true;
    case 0x9d0515: fn_009d0515(c); return true;
    case 0x9d0520: fn_009d0520(c); return true;
    case 0x9d0525: fn_009d0525(c); return true;
    case 0x9d0530: fn_009d0530(c); return true;
    case 0x9d0535: fn_009d0535(c); return true;
    case 0x9d0540: fn_009d0540(c); return true;
    case 0x9d0545: fn_009d0545(c); return true;
    case 0x9d0550: fn_009d0550(c); return true;
    case 0x9d0555: fn_009d0555(c); return true;
    case 0x9d0560: fn_009d0560(c); return true;
    case 0x9d0565: fn_009d0565(c); return true;
    case 0x9d0570: fn_009d0570(c); return true;
    case 0x9d0575: fn_009d0575(c); return true;
    case 0x9d0580: fn_009d0580(c); return true;
    case 0x9d0585: fn_009d0585(c); return true;
    case 0x9d0590: fn_009d0590(c); return true;
    case 0x9d0595: fn_009d0595(c); return true;
    case 0x9d05a0: fn_009d05a0(c); return true;
    case 0x9d05a5: fn_009d05a5(c); return true;
    case 0x9d05b0: fn_009d05b0(c); return true;
    case 0x9d05b5: fn_009d05b5(c); return true;
    case 0x9d05c0: fn_009d05c0(c); return true;
    case 0x9d05c5: fn_009d05c5(c); return true;
    case 0x9d05d0: fn_009d05d0(c); return true;
    case 0x9d05d5: fn_009d05d5(c); return true;
    case 0x9d05e0: fn_009d05e0(c); return true;
    case 0x9d05f0: fn_009d05f0(c); return true;
    case 0x9d0604: fn_009d0604(c); return true;
    case 0x9d0610: fn_009d0610(c); return true;
    case 0x9d0615: fn_009d0615(c); return true;
    case 0x9d0620: fn_009d0620(c); return true;
    case 0x9d0625: fn_009d0625(c); return true;
    case 0x9d0630: fn_009d0630(c); return true;
    case 0x9d0635: fn_009d0635(c); return true;
    case 0x9d0640: fn_009d0640(c); return true;
    case 0x9d0645: fn_009d0645(c); return true;
    case 0x9d0650: fn_009d0650(c); return true;
    case 0x9d0655: fn_009d0655(c); return true;
    case 0x9d0660: fn_009d0660(c); return true;
    case 0x9d0665: fn_009d0665(c); return true;
    case 0x9d0670: fn_009d0670(c); return true;
    case 0x9d0675: fn_009d0675(c); return true;
    case 0x9d0680: fn_009d0680(c); return true;
    case 0x9d0685: fn_009d0685(c); return true;
    case 0x9d0690: fn_009d0690(c); return true;
    case 0x9d0695: fn_009d0695(c); return true;
    case 0x9d06a0: fn_009d06a0(c); return true;
    case 0x9d06a5: fn_009d06a5(c); return true;
    case 0x9d06b0: fn_009d06b0(c); return true;
    case 0x9d06b5: fn_009d06b5(c); return true;
    case 0x9d06c0: fn_009d06c0(c); return true;
    case 0x9d06c5: fn_009d06c5(c); return true;
    case 0x9d06d0: fn_009d06d0(c); return true;
    case 0x9d06d5: fn_009d06d5(c); return true;
    case 0x9d06e0: fn_009d06e0(c); return true;
    case 0x9d06e5: fn_009d06e5(c); return true;
    case 0x9d06f0: fn_009d06f0(c); return true;
    case 0x9d06f5: fn_009d06f5(c); return true;
    case 0x9d0700: fn_009d0700(c); return true;
    case 0x9d0705: fn_009d0705(c); return true;
    case 0x9d0710: fn_009d0710(c); return true;
    case 0x9d0715: fn_009d0715(c); return true;
    case 0x9d0720: fn_009d0720(c); return true;
    case 0x9d0725: fn_009d0725(c); return true;
    case 0x9d0730: fn_009d0730(c); return true;
    case 0x9d0735: fn_009d0735(c); return true;
    case 0x9d0740: fn_009d0740(c); return true;
    case 0x9d0745: fn_009d0745(c); return true;
    case 0x9d0750: fn_009d0750(c); return true;
    case 0x9d0755: fn_009d0755(c); return true;
    case 0x9d0760: fn_009d0760(c); return true;
    case 0x9d0770: fn_009d0770(c); return true;
    case 0x9d0784: fn_009d0784(c); return true;
    case 0x9d0790: fn_009d0790(c); return true;
    case 0x9d0795: fn_009d0795(c); return true;
    case 0x9d07a0: fn_009d07a0(c); return true;
    case 0x9d07a5: fn_009d07a5(c); return true;
    case 0x9d07b0: fn_009d07b0(c); return true;
    case 0x9d07b5: fn_009d07b5(c); return true;
    case 0x9d07c0: fn_009d07c0(c); return true;
    case 0x9d07c5: fn_009d07c5(c); return true;
    case 0x9d07d0: fn_009d07d0(c); return true;
    case 0x9d07d5: fn_009d07d5(c); return true;
    case 0x9d07e0: fn_009d07e0(c); return true;
    case 0x9d07e5: fn_009d07e5(c); return true;
    case 0x9d07f0: fn_009d07f0(c); return true;
    case 0x9d07f5: fn_009d07f5(c); return true;
    case 0x9d0800: fn_009d0800(c); return true;
    case 0x9d0805: fn_009d0805(c); return true;
    case 0x9d0810: fn_009d0810(c); return true;
    case 0x9d0815: fn_009d0815(c); return true;
    case 0x9d0820: fn_009d0820(c); return true;
    case 0x9d0825: fn_009d0825(c); return true;
    case 0x9d0830: fn_009d0830(c); return true;
    case 0x9d0835: fn_009d0835(c); return true;
    case 0x9d0840: fn_009d0840(c); return true;
    case 0x9d0845: fn_009d0845(c); return true;
    case 0x9d0850: fn_009d0850(c); return true;
    case 0x9d0855: fn_009d0855(c); return true;
    case 0x9d0860: fn_009d0860(c); return true;
    case 0x9d0865: fn_009d0865(c); return true;
    case 0x9d0870: fn_009d0870(c); return true;
    case 0x9d0875: fn_009d0875(c); return true;
    case 0x9d0880: fn_009d0880(c); return true;
    case 0x9d0885: fn_009d0885(c); return true;
    case 0x9d0890: fn_009d0890(c); return true;
    case 0x9d0895: fn_009d0895(c); return true;
    case 0x9d08a0: fn_009d08a0(c); return true;
    case 0x9d08a5: fn_009d08a5(c); return true;
    case 0x9d08b0: fn_009d08b0(c); return true;
    case 0x9d08b5: fn_009d08b5(c); return true;
    case 0x9d08c0: fn_009d08c0(c); return true;
    case 0x9d08c5: fn_009d08c5(c); return true;
    case 0x9d08d0: fn_009d08d0(c); return true;
    case 0x9d08d5: fn_009d08d5(c); return true;
    case 0x9d08e0: fn_009d08e0(c); return true;
    case 0x9d08f0: fn_009d08f0(c); return true;
    case 0x9d0904: fn_009d0904(c); return true;
    case 0x9d0910: fn_009d0910(c); return true;
    case 0x9d0915: fn_009d0915(c); return true;
    case 0x9d0920: fn_009d0920(c); return true;
    case 0x9d0925: fn_009d0925(c); return true;
    case 0x9d0930: fn_009d0930(c); return true;
    case 0x9d0935: fn_009d0935(c); return true;
    case 0x9d0940: fn_009d0940(c); return true;
    case 0x9d0945: fn_009d0945(c); return true;
    case 0x9d0950: fn_009d0950(c); return true;
    case 0x9d0955: fn_009d0955(c); return true;
    case 0x9d0960: fn_009d0960(c); return true;
    case 0x9d0965: fn_009d0965(c); return true;
    case 0x9d0970: fn_009d0970(c); return true;
    case 0x9d0975: fn_009d0975(c); return true;
    case 0x9d0980: fn_009d0980(c); return true;
    case 0x9d0985: fn_009d0985(c); return true;
    case 0x9d0990: fn_009d0990(c); return true;
    case 0x9d0995: fn_009d0995(c); return true;
    case 0x9d09a0: fn_009d09a0(c); return true;
    case 0x9d09a5: fn_009d09a5(c); return true;
    case 0x9d09b0: fn_009d09b0(c); return true;
    case 0x9d09b5: fn_009d09b5(c); return true;
    case 0x9d09c0: fn_009d09c0(c); return true;
    case 0x9d09c5: fn_009d09c5(c); return true;
    case 0x9d09d0: fn_009d09d0(c); return true;
    case 0x9d09d5: fn_009d09d5(c); return true;
    case 0x9d09e0: fn_009d09e0(c); return true;
    case 0x9d09e5: fn_009d09e5(c); return true;
    case 0x9d09f0: fn_009d09f0(c); return true;
    case 0x9d09f5: fn_009d09f5(c); return true;
    case 0x9d0a00: fn_009d0a00(c); return true;
    case 0x9d0a05: fn_009d0a05(c); return true;
    case 0x9d0a10: fn_009d0a10(c); return true;
    case 0x9d0a15: fn_009d0a15(c); return true;
    case 0x9d0a20: fn_009d0a20(c); return true;
    case 0x9d0a25: fn_009d0a25(c); return true;
    case 0x9d0a30: fn_009d0a30(c); return true;
    case 0x9d0a35: fn_009d0a35(c); return true;
    case 0x9d0a40: fn_009d0a40(c); return true;
    case 0x9d0a45: fn_009d0a45(c); return true;
    case 0x9d0a50: fn_009d0a50(c); return true;
    case 0x9d0a55: fn_009d0a55(c); return true;
    case 0x9d0a60: fn_009d0a60(c); return true;
    case 0x9d0a70: fn_009d0a70(c); return true;
    case 0x9d0a84: fn_009d0a84(c); return true;
    case 0x9d0a90: fn_009d0a90(c); return true;
    case 0x9d0a95: fn_009d0a95(c); return true;
    case 0x9d0aa0: fn_009d0aa0(c); return true;
    case 0x9d0aa5: fn_009d0aa5(c); return true;
    case 0x9d0ab0: fn_009d0ab0(c); return true;
    case 0x9d0ab5: fn_009d0ab5(c); return true;
    case 0x9d0ac0: fn_009d0ac0(c); return true;
    case 0x9d0ac5: fn_009d0ac5(c); return true;
    case 0x9d0ad0: fn_009d0ad0(c); return true;
    case 0x9d0ad5: fn_009d0ad5(c); return true;
    case 0x9d0ae0: fn_009d0ae0(c); return true;
    case 0x9d0ae5: fn_009d0ae5(c); return true;
    case 0x9d0af0: fn_009d0af0(c); return true;
    case 0x9d0af5: fn_009d0af5(c); return true;
    case 0x9d0b00: fn_009d0b00(c); return true;
    case 0x9d0b05: fn_009d0b05(c); return true;
    case 0x9d0b10: fn_009d0b10(c); return true;
    case 0x9d0b15: fn_009d0b15(c); return true;
    case 0x9d0b20: fn_009d0b20(c); return true;
    case 0x9d0b25: fn_009d0b25(c); return true;
    case 0x9d0b30: fn_009d0b30(c); return true;
    case 0x9d0b35: fn_009d0b35(c); return true;
    case 0x9d0b40: fn_009d0b40(c); return true;
    case 0x9d0b45: fn_009d0b45(c); return true;
    case 0x9d0b50: fn_009d0b50(c); return true;
    case 0x9d0b55: fn_009d0b55(c); return true;
    case 0x9d0b60: fn_009d0b60(c); return true;
    case 0x9d0b65: fn_009d0b65(c); return true;
    case 0x9d0b70: fn_009d0b70(c); return true;
    case 0x9d0b75: fn_009d0b75(c); return true;
    case 0x9d0b80: fn_009d0b80(c); return true;
    case 0x9d0b85: fn_009d0b85(c); return true;
    case 0x9d0b90: fn_009d0b90(c); return true;
    case 0x9d0b95: fn_009d0b95(c); return true;
    case 0x9d0ba0: fn_009d0ba0(c); return true;
    case 0x9d0ba5: fn_009d0ba5(c); return true;
    case 0x9d0bb0: fn_009d0bb0(c); return true;
    case 0x9d0bb5: fn_009d0bb5(c); return true;
    case 0x9d0bc0: fn_009d0bc0(c); return true;
    case 0x9d0bc5: fn_009d0bc5(c); return true;
    case 0x9d0bd0: fn_009d0bd0(c); return true;
    case 0x9d0bd5: fn_009d0bd5(c); return true;
    case 0x9d0be0: fn_009d0be0(c); return true;
    case 0x9d0bf0: fn_009d0bf0(c); return true;
    case 0x9d0c04: fn_009d0c04(c); return true;
    case 0x9d0c10: fn_009d0c10(c); return true;
    case 0x9d0c15: fn_009d0c15(c); return true;
    case 0x9d0c20: fn_009d0c20(c); return true;
    case 0x9d0c25: fn_009d0c25(c); return true;
    case 0x9d0c30: fn_009d0c30(c); return true;
    case 0x9d0c35: fn_009d0c35(c); return true;
    case 0x9d0c40: fn_009d0c40(c); return true;
    case 0x9d0c45: fn_009d0c45(c); return true;
    case 0x9d0c50: fn_009d0c50(c); return true;
    case 0x9d0c55: fn_009d0c55(c); return true;
    case 0x9d0c60: fn_009d0c60(c); return true;
    case 0x9d0c65: fn_009d0c65(c); return true;
    case 0x9d0c70: fn_009d0c70(c); return true;
    case 0x9d0c75: fn_009d0c75(c); return true;
    case 0x9d0c80: fn_009d0c80(c); return true;
    case 0x9d0c85: fn_009d0c85(c); return true;
    case 0x9d0c90: fn_009d0c90(c); return true;
    case 0x9d0c95: fn_009d0c95(c); return true;
    case 0x9d0ca0: fn_009d0ca0(c); return true;
    case 0x9d0ca5: fn_009d0ca5(c); return true;
    case 0x9d0cb0: fn_009d0cb0(c); return true;
    case 0x9d0cb5: fn_009d0cb5(c); return true;
    case 0x9d0cc0: fn_009d0cc0(c); return true;
    case 0x9d0cc5: fn_009d0cc5(c); return true;
    case 0x9d0cd0: fn_009d0cd0(c); return true;
    case 0x9d0cd5: fn_009d0cd5(c); return true;
    case 0x9d0ce0: fn_009d0ce0(c); return true;
    case 0x9d0ce5: fn_009d0ce5(c); return true;
    case 0x9d0cf0: fn_009d0cf0(c); return true;
    case 0x9d0cf5: fn_009d0cf5(c); return true;
    case 0x9d0d00: fn_009d0d00(c); return true;
    case 0x9d0d05: fn_009d0d05(c); return true;
    case 0x9d0d10: fn_009d0d10(c); return true;
    case 0x9d0d15: fn_009d0d15(c); return true;
    case 0x9d0d20: fn_009d0d20(c); return true;
    case 0x9d0d25: fn_009d0d25(c); return true;
    case 0x9d0d30: fn_009d0d30(c); return true;
    case 0x9d0d35: fn_009d0d35(c); return true;
    case 0x9d0d40: fn_009d0d40(c); return true;
    case 0x9d0d45: fn_009d0d45(c); return true;
    case 0x9d0d50: fn_009d0d50(c); return true;
    case 0x9d0d55: fn_009d0d55(c); return true;
    case 0x9d0d60: fn_009d0d60(c); return true;
    case 0x9d0d70: fn_009d0d70(c); return true;
    case 0x9d0d84: fn_009d0d84(c); return true;
    case 0x9d0d90: fn_009d0d90(c); return true;
    case 0x9d0d95: fn_009d0d95(c); return true;
    case 0x9d0da0: fn_009d0da0(c); return true;
    case 0x9d0da5: fn_009d0da5(c); return true;
    case 0x9d0db0: fn_009d0db0(c); return true;
    case 0x9d0db5: fn_009d0db5(c); return true;
    case 0x9d0dc0: fn_009d0dc0(c); return true;
    case 0x9d0dc5: fn_009d0dc5(c); return true;
    case 0x9d0dd0: fn_009d0dd0(c); return true;
    case 0x9d0dd5: fn_009d0dd5(c); return true;
    case 0x9d0de0: fn_009d0de0(c); return true;
    case 0x9d0de5: fn_009d0de5(c); return true;
    case 0x9d0df0: fn_009d0df0(c); return true;
    case 0x9d0df5: fn_009d0df5(c); return true;
    case 0x9d0e00: fn_009d0e00(c); return true;
    case 0x9d0e05: fn_009d0e05(c); return true;
    case 0x9d0e10: fn_009d0e10(c); return true;
    case 0x9d0e15: fn_009d0e15(c); return true;
    case 0x9d0e20: fn_009d0e20(c); return true;
    case 0x9d0e25: fn_009d0e25(c); return true;
    case 0x9d0e30: fn_009d0e30(c); return true;
    case 0x9d0e35: fn_009d0e35(c); return true;
    case 0x9d0e40: fn_009d0e40(c); return true;
    case 0x9d0e45: fn_009d0e45(c); return true;
    case 0x9d0e50: fn_009d0e50(c); return true;
    case 0x9d0e55: fn_009d0e55(c); return true;
    case 0x9d0e60: fn_009d0e60(c); return true;
    case 0x9d0e65: fn_009d0e65(c); return true;
    case 0x9d0e70: fn_009d0e70(c); return true;
    case 0x9d0e75: fn_009d0e75(c); return true;
    case 0x9d0e80: fn_009d0e80(c); return true;
    case 0x9d0e85: fn_009d0e85(c); return true;
    case 0x9d0e90: fn_009d0e90(c); return true;
    case 0x9d0e95: fn_009d0e95(c); return true;
    case 0x9d0ea0: fn_009d0ea0(c); return true;
    case 0x9d0ea5: fn_009d0ea5(c); return true;
    case 0x9d0eb0: fn_009d0eb0(c); return true;
    case 0x9d0eb5: fn_009d0eb5(c); return true;
    case 0x9d0ec0: fn_009d0ec0(c); return true;
    case 0x9d0ec5: fn_009d0ec5(c); return true;
    case 0x9d0ed0: fn_009d0ed0(c); return true;
    case 0x9d0ed5: fn_009d0ed5(c); return true;
    case 0x9d0ee0: fn_009d0ee0(c); return true;
    case 0x9d0ef0: fn_009d0ef0(c); return true;
    case 0x9d0f04: fn_009d0f04(c); return true;
    case 0x9d0f10: fn_009d0f10(c); return true;
    case 0x9d0f15: fn_009d0f15(c); return true;
    case 0x9d0f20: fn_009d0f20(c); return true;
    case 0x9d0f25: fn_009d0f25(c); return true;
    case 0x9d0f30: fn_009d0f30(c); return true;
    case 0x9d0f35: fn_009d0f35(c); return true;
    case 0x9d0f40: fn_009d0f40(c); return true;
    case 0x9d0f45: fn_009d0f45(c); return true;
    case 0x9d0f50: fn_009d0f50(c); return true;
    case 0x9d0f55: fn_009d0f55(c); return true;
    case 0x9d0f60: fn_009d0f60(c); return true;
    case 0x9d0f65: fn_009d0f65(c); return true;
    case 0x9d0f70: fn_009d0f70(c); return true;
    case 0x9d0f75: fn_009d0f75(c); return true;
    case 0x9d0f80: fn_009d0f80(c); return true;
    case 0x9d0f85: fn_009d0f85(c); return true;
    case 0x9d0f90: fn_009d0f90(c); return true;
    case 0x9d0f95: fn_009d0f95(c); return true;
    case 0x9d0fa0: fn_009d0fa0(c); return true;
    case 0x9d0fa5: fn_009d0fa5(c); return true;
    case 0x9d0fb0: fn_009d0fb0(c); return true;
    case 0x9d0fb5: fn_009d0fb5(c); return true;
    case 0x9d0fc0: fn_009d0fc0(c); return true;
    case 0x9d0fc5: fn_009d0fc5(c); return true;
    case 0x9d0fd0: fn_009d0fd0(c); return true;
    case 0x9d0fd5: fn_009d0fd5(c); return true;
    case 0x9d0fe0: fn_009d0fe0(c); return true;
    case 0x9d0fe5: fn_009d0fe5(c); return true;
    case 0x9d0ff0: fn_009d0ff0(c); return true;
    case 0x9d0ff5: fn_009d0ff5(c); return true;
    case 0x9d1000: fn_009d1000(c); return true;
    case 0x9d1005: fn_009d1005(c); return true;
    case 0x9d1010: fn_009d1010(c); return true;
    case 0x9d1015: fn_009d1015(c); return true;
    case 0x9d1020: fn_009d1020(c); return true;
    case 0x9d1025: fn_009d1025(c); return true;
    case 0x9d1030: fn_009d1030(c); return true;
    case 0x9d1035: fn_009d1035(c); return true;
    case 0x9d1040: fn_009d1040(c); return true;
    case 0x9d1045: fn_009d1045(c); return true;
    case 0x9d1050: fn_009d1050(c); return true;
    case 0x9d1055: fn_009d1055(c); return true;
    case 0x9d1060: fn_009d1060(c); return true;
    case 0x9d1070: fn_009d1070(c); return true;
    case 0x9d1084: fn_009d1084(c); return true;
    case 0x9d1090: fn_009d1090(c); return true;
    case 0x9d1095: fn_009d1095(c); return true;
    case 0x9d10a0: fn_009d10a0(c); return true;
    case 0x9d10a5: fn_009d10a5(c); return true;
    case 0x9d10b0: fn_009d10b0(c); return true;
    case 0x9d10b5: fn_009d10b5(c); return true;
    case 0x9d10c0: fn_009d10c0(c); return true;
    case 0x9d10c5: fn_009d10c5(c); return true;
    case 0x9d10d0: fn_009d10d0(c); return true;
    case 0x9d10d5: fn_009d10d5(c); return true;
    case 0x9d10e0: fn_009d10e0(c); return true;
    case 0x9d10e5: fn_009d10e5(c); return true;
    case 0x9d10f0: fn_009d10f0(c); return true;
    case 0x9d10f5: fn_009d10f5(c); return true;
    case 0x9d1100: fn_009d1100(c); return true;
    case 0x9d1105: fn_009d1105(c); return true;
    case 0x9d1110: fn_009d1110(c); return true;
    case 0x9d1115: fn_009d1115(c); return true;
    case 0x9d1120: fn_009d1120(c); return true;
    case 0x9d1125: fn_009d1125(c); return true;
    case 0x9d1130: fn_009d1130(c); return true;
    case 0x9d1135: fn_009d1135(c); return true;
    case 0x9d1140: fn_009d1140(c); return true;
    case 0x9d1145: fn_009d1145(c); return true;
    case 0x9d1150: fn_009d1150(c); return true;
    case 0x9d1155: fn_009d1155(c); return true;
    case 0x9d1160: fn_009d1160(c); return true;
    case 0x9d1165: fn_009d1165(c); return true;
    case 0x9d1170: fn_009d1170(c); return true;
    case 0x9d1175: fn_009d1175(c); return true;
    case 0x9d1180: fn_009d1180(c); return true;
    case 0x9d1185: fn_009d1185(c); return true;
    case 0x9d1190: fn_009d1190(c); return true;
    case 0x9d1195: fn_009d1195(c); return true;
    case 0x9d11a0: fn_009d11a0(c); return true;
    case 0x9d11a5: fn_009d11a5(c); return true;
    case 0x9d11b0: fn_009d11b0(c); return true;
    case 0x9d11b5: fn_009d11b5(c); return true;
    case 0x9d11c0: fn_009d11c0(c); return true;
    case 0x9d11c5: fn_009d11c5(c); return true;
    case 0x9d11d0: fn_009d11d0(c); return true;
    case 0x9d11d5: fn_009d11d5(c); return true;
    case 0x9d11e0: fn_009d11e0(c); return true;
    case 0x9d11f0: fn_009d11f0(c); return true;
    case 0x9d1204: fn_009d1204(c); return true;
    case 0x9d1210: fn_009d1210(c); return true;
    case 0x9d1215: fn_009d1215(c); return true;
    case 0x9d1220: fn_009d1220(c); return true;
    case 0x9d1225: fn_009d1225(c); return true;
    case 0x9d1230: fn_009d1230(c); return true;
    case 0x9d1235: fn_009d1235(c); return true;
    case 0x9d1240: fn_009d1240(c); return true;
    case 0x9d1245: fn_009d1245(c); return true;
    case 0x9d1250: fn_009d1250(c); return true;
    case 0x9d1255: fn_009d1255(c); return true;
    case 0x9d1260: fn_009d1260(c); return true;
    case 0x9d1265: fn_009d1265(c); return true;
    case 0x9d1270: fn_009d1270(c); return true;
    case 0x9d1275: fn_009d1275(c); return true;
    case 0x9d1280: fn_009d1280(c); return true;
    case 0x9d1285: fn_009d1285(c); return true;
    case 0x9d1290: fn_009d1290(c); return true;
    case 0x9d1295: fn_009d1295(c); return true;
    case 0x9d12a0: fn_009d12a0(c); return true;
    case 0x9d12a5: fn_009d12a5(c); return true;
    case 0x9d12b0: fn_009d12b0(c); return true;
    case 0x9d12b5: fn_009d12b5(c); return true;
    case 0x9d12c0: fn_009d12c0(c); return true;
    case 0x9d12c5: fn_009d12c5(c); return true;
    case 0x9d12d0: fn_009d12d0(c); return true;
    case 0x9d12d5: fn_009d12d5(c); return true;
    case 0x9d12e0: fn_009d12e0(c); return true;
    case 0x9d12e5: fn_009d12e5(c); return true;
    case 0x9d12f0: fn_009d12f0(c); return true;
    case 0x9d12f5: fn_009d12f5(c); return true;
    case 0x9d1300: fn_009d1300(c); return true;
    case 0x9d1305: fn_009d1305(c); return true;
    case 0x9d1310: fn_009d1310(c); return true;
    case 0x9d1315: fn_009d1315(c); return true;
    case 0x9d1320: fn_009d1320(c); return true;
    case 0x9d1325: fn_009d1325(c); return true;
    case 0x9d1330: fn_009d1330(c); return true;
    case 0x9d1335: fn_009d1335(c); return true;
    case 0x9d1340: fn_009d1340(c); return true;
    case 0x9d1345: fn_009d1345(c); return true;
    case 0x9d1350: fn_009d1350(c); return true;
    case 0x9d1355: fn_009d1355(c); return true;
    case 0x9d1360: fn_009d1360(c); return true;
    case 0x9d1370: fn_009d1370(c); return true;
    case 0x9d1384: fn_009d1384(c); return true;
    case 0x9d1390: fn_009d1390(c); return true;
    case 0x9d1395: fn_009d1395(c); return true;
    case 0x9d13a0: fn_009d13a0(c); return true;
    case 0x9d13a5: fn_009d13a5(c); return true;
    case 0x9d13b0: fn_009d13b0(c); return true;
    case 0x9d13b5: fn_009d13b5(c); return true;
    case 0x9d13c0: fn_009d13c0(c); return true;
    case 0x9d13c5: fn_009d13c5(c); return true;
    case 0x9d13d0: fn_009d13d0(c); return true;
    case 0x9d13d5: fn_009d13d5(c); return true;
    case 0x9d13e0: fn_009d13e0(c); return true;
    case 0x9d13e5: fn_009d13e5(c); return true;
    case 0x9d13f0: fn_009d13f0(c); return true;
    case 0x9d13f5: fn_009d13f5(c); return true;
    case 0x9d1400: fn_009d1400(c); return true;
    case 0x9d1405: fn_009d1405(c); return true;
    case 0x9d1410: fn_009d1410(c); return true;
    case 0x9d1415: fn_009d1415(c); return true;
    case 0x9d1420: fn_009d1420(c); return true;
    case 0x9d1425: fn_009d1425(c); return true;
    case 0x9d1430: fn_009d1430(c); return true;
    case 0x9d1435: fn_009d1435(c); return true;
    case 0x9d1440: fn_009d1440(c); return true;
    case 0x9d1445: fn_009d1445(c); return true;
    case 0x9d1450: fn_009d1450(c); return true;
    case 0x9d1455: fn_009d1455(c); return true;
    case 0x9d1460: fn_009d1460(c); return true;
    case 0x9d1465: fn_009d1465(c); return true;
    case 0x9d1470: fn_009d1470(c); return true;
    case 0x9d1475: fn_009d1475(c); return true;
    case 0x9d1480: fn_009d1480(c); return true;
    case 0x9d1485: fn_009d1485(c); return true;
    case 0x9d1490: fn_009d1490(c); return true;
    case 0x9d1495: fn_009d1495(c); return true;
    case 0x9d14a0: fn_009d14a0(c); return true;
    case 0x9d14a5: fn_009d14a5(c); return true;
    case 0x9d14b0: fn_009d14b0(c); return true;
    case 0x9d14b5: fn_009d14b5(c); return true;
    case 0x9d14c0: fn_009d14c0(c); return true;
    case 0x9d14c5: fn_009d14c5(c); return true;
    case 0x9d14d0: fn_009d14d0(c); return true;
    case 0x9d14d5: fn_009d14d5(c); return true;
    case 0x9d14e0: fn_009d14e0(c); return true;
    case 0x9d14f0: fn_009d14f0(c); return true;
    case 0x9d1504: fn_009d1504(c); return true;
    case 0x9d1510: fn_009d1510(c); return true;
    case 0x9d1515: fn_009d1515(c); return true;
    case 0x9d1520: fn_009d1520(c); return true;
    case 0x9d1525: fn_009d1525(c); return true;
    case 0x9d1530: fn_009d1530(c); return true;
    case 0x9d1535: fn_009d1535(c); return true;
    case 0x9d1540: fn_009d1540(c); return true;
    case 0x9d1545: fn_009d1545(c); return true;
    case 0x9d1550: fn_009d1550(c); return true;
    case 0x9d1555: fn_009d1555(c); return true;
    case 0x9d1560: fn_009d1560(c); return true;
    case 0x9d1565: fn_009d1565(c); return true;
    case 0x9d1570: fn_009d1570(c); return true;
    case 0x9d1575: fn_009d1575(c); return true;
    case 0x9d1580: fn_009d1580(c); return true;
    case 0x9d1585: fn_009d1585(c); return true;
    case 0x9d1590: fn_009d1590(c); return true;
    case 0x9d1595: fn_009d1595(c); return true;
    case 0x9d15a0: fn_009d15a0(c); return true;
    case 0x9d15a5: fn_009d15a5(c); return true;
    case 0x9d15b0: fn_009d15b0(c); return true;
    case 0x9d15b5: fn_009d15b5(c); return true;
    case 0x9d15c0: fn_009d15c0(c); return true;
    case 0x9d15c5: fn_009d15c5(c); return true;
    case 0x9d15d0: fn_009d15d0(c); return true;
    case 0x9d15d5: fn_009d15d5(c); return true;
    case 0x9d15e0: fn_009d15e0(c); return true;
    case 0x9d15e5: fn_009d15e5(c); return true;
    case 0x9d15f0: fn_009d15f0(c); return true;
    case 0x9d15f5: fn_009d15f5(c); return true;
    case 0x9d1600: fn_009d1600(c); return true;
    case 0x9d1605: fn_009d1605(c); return true;
    case 0x9d1610: fn_009d1610(c); return true;
    case 0x9d1615: fn_009d1615(c); return true;
    case 0x9d1620: fn_009d1620(c); return true;
    case 0x9d1625: fn_009d1625(c); return true;
    case 0x9d1630: fn_009d1630(c); return true;
    case 0x9d1635: fn_009d1635(c); return true;
    case 0x9d1640: fn_009d1640(c); return true;
    case 0x9d1645: fn_009d1645(c); return true;
    case 0x9d1650: fn_009d1650(c); return true;
    case 0x9d1655: fn_009d1655(c); return true;
    case 0x9d1660: fn_009d1660(c); return true;
    case 0x9d1670: fn_009d1670(c); return true;
    case 0x9d1684: fn_009d1684(c); return true;
    case 0x9d1690: fn_009d1690(c); return true;
    case 0x9d1695: fn_009d1695(c); return true;
    case 0x9d16a0: fn_009d16a0(c); return true;
    case 0x9d16a5: fn_009d16a5(c); return true;
    case 0x9d16b0: fn_009d16b0(c); return true;
    case 0x9d16b5: fn_009d16b5(c); return true;
    case 0x9d16c0: fn_009d16c0(c); return true;
    case 0x9d16c5: fn_009d16c5(c); return true;
    case 0x9d16d0: fn_009d16d0(c); return true;
    case 0x9d16d5: fn_009d16d5(c); return true;
    case 0x9d16e0: fn_009d16e0(c); return true;
    case 0x9d16e5: fn_009d16e5(c); return true;
    case 0x9d16f0: fn_009d16f0(c); return true;
    case 0x9d16f5: fn_009d16f5(c); return true;
    case 0x9d1700: fn_009d1700(c); return true;
    case 0x9d1705: fn_009d1705(c); return true;
    case 0x9d1710: fn_009d1710(c); return true;
    case 0x9d1715: fn_009d1715(c); return true;
    case 0x9d1720: fn_009d1720(c); return true;
    case 0x9d1725: fn_009d1725(c); return true;
    case 0x9d1730: fn_009d1730(c); return true;
    case 0x9d1735: fn_009d1735(c); return true;
    case 0x9d1740: fn_009d1740(c); return true;
    case 0x9d1745: fn_009d1745(c); return true;
    case 0x9d1750: fn_009d1750(c); return true;
    case 0x9d1755: fn_009d1755(c); return true;
    case 0x9d1760: fn_009d1760(c); return true;
    case 0x9d1765: fn_009d1765(c); return true;
    case 0x9d1770: fn_009d1770(c); return true;
    case 0x9d1775: fn_009d1775(c); return true;
    case 0x9d1780: fn_009d1780(c); return true;
    case 0x9d1785: fn_009d1785(c); return true;
    case 0x9d1790: fn_009d1790(c); return true;
    case 0x9d1795: fn_009d1795(c); return true;
    case 0x9d17a0: fn_009d17a0(c); return true;
    case 0x9d17a5: fn_009d17a5(c); return true;
    case 0x9d17b0: fn_009d17b0(c); return true;
    case 0x9d17b5: fn_009d17b5(c); return true;
    case 0x9d17c0: fn_009d17c0(c); return true;
    case 0x9d17c5: fn_009d17c5(c); return true;
    case 0x9d17d0: fn_009d17d0(c); return true;
    case 0x9d17d5: fn_009d17d5(c); return true;
    case 0x9d17e0: fn_009d17e0(c); return true;
    case 0x9d17f0: fn_009d17f0(c); return true;
    case 0x9d1804: fn_009d1804(c); return true;
    case 0x9d1810: fn_009d1810(c); return true;
    case 0x9d1815: fn_009d1815(c); return true;
    case 0x9d1820: fn_009d1820(c); return true;
    case 0x9d1825: fn_009d1825(c); return true;
    case 0x9d1830: fn_009d1830(c); return true;
    case 0x9d1835: fn_009d1835(c); return true;
    case 0x9d1840: fn_009d1840(c); return true;
    case 0x9d1845: fn_009d1845(c); return true;
    case 0x9d1850: fn_009d1850(c); return true;
    case 0x9d1855: fn_009d1855(c); return true;
    case 0x9d1860: fn_009d1860(c); return true;
    case 0x9d1865: fn_009d1865(c); return true;
    case 0x9d1870: fn_009d1870(c); return true;
    case 0x9d1875: fn_009d1875(c); return true;
    case 0x9d1880: fn_009d1880(c); return true;
    case 0x9d1885: fn_009d1885(c); return true;
    case 0x9d1890: fn_009d1890(c); return true;
    case 0x9d1895: fn_009d1895(c); return true;
    case 0x9d18a0: fn_009d18a0(c); return true;
    case 0x9d18a5: fn_009d18a5(c); return true;
    case 0x9d18b0: fn_009d18b0(c); return true;
    case 0x9d18b5: fn_009d18b5(c); return true;
    case 0x9d18c0: fn_009d18c0(c); return true;
    case 0x9d18c5: fn_009d18c5(c); return true;
    case 0x9d18d0: fn_009d18d0(c); return true;
    case 0x9d18d5: fn_009d18d5(c); return true;
    case 0x9d18e0: fn_009d18e0(c); return true;
    case 0x9d18e5: fn_009d18e5(c); return true;
    case 0x9d18f0: fn_009d18f0(c); return true;
    case 0x9d18f5: fn_009d18f5(c); return true;
    case 0x9d1900: fn_009d1900(c); return true;
    case 0x9d1905: fn_009d1905(c); return true;
    case 0x9d1910: fn_009d1910(c); return true;
    case 0x9d1915: fn_009d1915(c); return true;
    case 0x9d1920: fn_009d1920(c); return true;
    case 0x9d1925: fn_009d1925(c); return true;
    case 0x9d1930: fn_009d1930(c); return true;
    case 0x9d1935: fn_009d1935(c); return true;
    case 0x9d1940: fn_009d1940(c); return true;
    case 0x9d1945: fn_009d1945(c); return true;
    case 0x9d1950: fn_009d1950(c); return true;
    case 0x9d1955: fn_009d1955(c); return true;
    case 0x9d1960: fn_009d1960(c); return true;
    case 0x9d1970: fn_009d1970(c); return true;
    case 0x9d1984: fn_009d1984(c); return true;
    case 0x9d1990: fn_009d1990(c); return true;
    case 0x9d1995: fn_009d1995(c); return true;
    case 0x9d19a0: fn_009d19a0(c); return true;
    case 0x9d19a5: fn_009d19a5(c); return true;
    case 0x9d19b0: fn_009d19b0(c); return true;
    case 0x9d19b5: fn_009d19b5(c); return true;
    case 0x9d19c0: fn_009d19c0(c); return true;
    case 0x9d19c5: fn_009d19c5(c); return true;
    case 0x9d19d0: fn_009d19d0(c); return true;
    case 0x9d19d5: fn_009d19d5(c); return true;
    case 0x9d19e0: fn_009d19e0(c); return true;
    case 0x9d19e5: fn_009d19e5(c); return true;
    case 0x9d19f0: fn_009d19f0(c); return true;
    case 0x9d19f5: fn_009d19f5(c); return true;
    case 0x9d1a00: fn_009d1a00(c); return true;
    case 0x9d1a05: fn_009d1a05(c); return true;
    case 0x9d1a10: fn_009d1a10(c); return true;
    case 0x9d1a15: fn_009d1a15(c); return true;
    case 0x9d1a20: fn_009d1a20(c); return true;
    case 0x9d1a25: fn_009d1a25(c); return true;
    case 0x9d1a30: fn_009d1a30(c); return true;
    case 0x9d1a35: fn_009d1a35(c); return true;
    case 0x9d1a40: fn_009d1a40(c); return true;
    case 0x9d1a45: fn_009d1a45(c); return true;
    case 0x9d1a50: fn_009d1a50(c); return true;
    case 0x9d1a55: fn_009d1a55(c); return true;
    case 0x9d1a60: fn_009d1a60(c); return true;
    case 0x9d1a65: fn_009d1a65(c); return true;
    case 0x9d1a70: fn_009d1a70(c); return true;
    case 0x9d1a75: fn_009d1a75(c); return true;
    case 0x9d1a80: fn_009d1a80(c); return true;
    case 0x9d1a85: fn_009d1a85(c); return true;
    case 0x9d1a90: fn_009d1a90(c); return true;
    case 0x9d1a95: fn_009d1a95(c); return true;
    case 0x9d1aa0: fn_009d1aa0(c); return true;
    case 0x9d1aa5: fn_009d1aa5(c); return true;
    case 0x9d1ab0: fn_009d1ab0(c); return true;
    case 0x9d1ab5: fn_009d1ab5(c); return true;
    case 0x9d1ac0: fn_009d1ac0(c); return true;
    case 0x9d1ac5: fn_009d1ac5(c); return true;
    case 0x9d1ad0: fn_009d1ad0(c); return true;
    case 0x9d1ad5: fn_009d1ad5(c); return true;
    case 0x9d1ae0: fn_009d1ae0(c); return true;
    case 0x9d1af0: fn_009d1af0(c); return true;
    case 0x9d1b04: fn_009d1b04(c); return true;
    case 0x9d1b10: fn_009d1b10(c); return true;
    case 0x9d1b15: fn_009d1b15(c); return true;
    case 0x9d1b20: fn_009d1b20(c); return true;
    case 0x9d1b25: fn_009d1b25(c); return true;
    case 0x9d1b30: fn_009d1b30(c); return true;
    case 0x9d1b35: fn_009d1b35(c); return true;
    case 0x9d1b40: fn_009d1b40(c); return true;
    case 0x9d1b45: fn_009d1b45(c); return true;
    case 0x9d1b50: fn_009d1b50(c); return true;
    case 0x9d1b55: fn_009d1b55(c); return true;
    case 0x9d1b60: fn_009d1b60(c); return true;
    case 0x9d1b65: fn_009d1b65(c); return true;
    case 0x9d1b70: fn_009d1b70(c); return true;
    case 0x9d1b75: fn_009d1b75(c); return true;
    case 0x9d1b80: fn_009d1b80(c); return true;
    case 0x9d1b85: fn_009d1b85(c); return true;
    case 0x9d1b90: fn_009d1b90(c); return true;
    case 0x9d1b95: fn_009d1b95(c); return true;
    case 0x9d1ba0: fn_009d1ba0(c); return true;
    case 0x9d1ba5: fn_009d1ba5(c); return true;
    case 0x9d1bb0: fn_009d1bb0(c); return true;
    case 0x9d1bb5: fn_009d1bb5(c); return true;
    case 0x9d1bc0: fn_009d1bc0(c); return true;
    case 0x9d1bc5: fn_009d1bc5(c); return true;
    case 0x9d1bd0: fn_009d1bd0(c); return true;
    case 0x9d1bd5: fn_009d1bd5(c); return true;
    case 0x9d1be0: fn_009d1be0(c); return true;
    case 0x9d1be5: fn_009d1be5(c); return true;
    case 0x9d1bf0: fn_009d1bf0(c); return true;
    case 0x9d1bf5: fn_009d1bf5(c); return true;
    case 0x9d1c00: fn_009d1c00(c); return true;
    case 0x9d1c05: fn_009d1c05(c); return true;
    case 0x9d1c10: fn_009d1c10(c); return true;
    case 0x9d1c15: fn_009d1c15(c); return true;
    case 0x9d1c20: fn_009d1c20(c); return true;
    case 0x9d1c25: fn_009d1c25(c); return true;
    case 0x9d1c30: fn_009d1c30(c); return true;
    case 0x9d1c35: fn_009d1c35(c); return true;
    case 0x9d1c40: fn_009d1c40(c); return true;
    case 0x9d1c45: fn_009d1c45(c); return true;
    case 0x9d1c50: fn_009d1c50(c); return true;
    case 0x9d1c55: fn_009d1c55(c); return true;
    case 0x9d1c60: fn_009d1c60(c); return true;
    case 0x9d1c70: fn_009d1c70(c); return true;
    case 0x9d1c84: fn_009d1c84(c); return true;
    case 0x9d1c90: fn_009d1c90(c); return true;
    case 0x9d1c95: fn_009d1c95(c); return true;
    case 0x9d1ca0: fn_009d1ca0(c); return true;
    case 0x9d1ca5: fn_009d1ca5(c); return true;
    case 0x9d1cb0: fn_009d1cb0(c); return true;
    case 0x9d1cb5: fn_009d1cb5(c); return true;
    case 0x9d1cc0: fn_009d1cc0(c); return true;
    case 0x9d1cc5: fn_009d1cc5(c); return true;
    case 0x9d1cd0: fn_009d1cd0(c); return true;
    case 0x9d1cd5: fn_009d1cd5(c); return true;
    case 0x9d1ce0: fn_009d1ce0(c); return true;
    case 0x9d1ce5: fn_009d1ce5(c); return true;
    case 0x9d1cf0: fn_009d1cf0(c); return true;
    case 0x9d1cf5: fn_009d1cf5(c); return true;
    case 0x9d1d00: fn_009d1d00(c); return true;
    case 0x9d1d05: fn_009d1d05(c); return true;
    case 0x9d1d10: fn_009d1d10(c); return true;
    case 0x9d1d15: fn_009d1d15(c); return true;
    case 0x9d1d20: fn_009d1d20(c); return true;
    case 0x9d1d25: fn_009d1d25(c); return true;
    case 0x9d1d30: fn_009d1d30(c); return true;
    case 0x9d1d35: fn_009d1d35(c); return true;
    case 0x9d1d40: fn_009d1d40(c); return true;
    case 0x9d1d45: fn_009d1d45(c); return true;
    case 0x9d1d50: fn_009d1d50(c); return true;
    case 0x9d1d55: fn_009d1d55(c); return true;
    case 0x9d1d60: fn_009d1d60(c); return true;
    case 0x9d1d65: fn_009d1d65(c); return true;
    case 0x9d1d70: fn_009d1d70(c); return true;
    case 0x9d1d75: fn_009d1d75(c); return true;
    case 0x9d1d80: fn_009d1d80(c); return true;
    case 0x9d1d85: fn_009d1d85(c); return true;
    case 0x9d1d90: fn_009d1d90(c); return true;
    case 0x9d1d95: fn_009d1d95(c); return true;
    case 0x9d1da0: fn_009d1da0(c); return true;
    case 0x9d1da5: fn_009d1da5(c); return true;
    case 0x9d1db0: fn_009d1db0(c); return true;
    case 0x9d1db5: fn_009d1db5(c); return true;
    case 0x9d1dc0: fn_009d1dc0(c); return true;
    case 0x9d1dc5: fn_009d1dc5(c); return true;
    case 0x9d1dd0: fn_009d1dd0(c); return true;
    case 0x9d1dd5: fn_009d1dd5(c); return true;
    case 0x9d1de0: fn_009d1de0(c); return true;
    case 0x9d1df0: fn_009d1df0(c); return true;
    case 0x9d1e04: fn_009d1e04(c); return true;
    case 0x9d1e10: fn_009d1e10(c); return true;
    case 0x9d1e15: fn_009d1e15(c); return true;
    case 0x9d1e20: fn_009d1e20(c); return true;
    case 0x9d1e25: fn_009d1e25(c); return true;
    case 0x9d1e30: fn_009d1e30(c); return true;
    case 0x9d1e35: fn_009d1e35(c); return true;
    case 0x9d1e40: fn_009d1e40(c); return true;
    case 0x9d1e45: fn_009d1e45(c); return true;
    case 0x9d1e50: fn_009d1e50(c); return true;
    case 0x9d1e55: fn_009d1e55(c); return true;
    case 0x9d1e60: fn_009d1e60(c); return true;
    case 0x9d1e65: fn_009d1e65(c); return true;
    case 0x9d1e70: fn_009d1e70(c); return true;
    case 0x9d1e75: fn_009d1e75(c); return true;
    case 0x9d1e80: fn_009d1e80(c); return true;
    case 0x9d1e85: fn_009d1e85(c); return true;
    case 0x9d1e90: fn_009d1e90(c); return true;
    case 0x9d1e95: fn_009d1e95(c); return true;
    case 0x9d1ea0: fn_009d1ea0(c); return true;
    case 0x9d1ea5: fn_009d1ea5(c); return true;
    case 0x9d1eb0: fn_009d1eb0(c); return true;
    case 0x9d1eb5: fn_009d1eb5(c); return true;
    case 0x9d1ec0: fn_009d1ec0(c); return true;
    case 0x9d1ec5: fn_009d1ec5(c); return true;
    case 0x9d1ed0: fn_009d1ed0(c); return true;
    case 0x9d1ed5: fn_009d1ed5(c); return true;
    case 0x9d1ee0: fn_009d1ee0(c); return true;
    case 0x9d1ee5: fn_009d1ee5(c); return true;
    case 0x9d1ef0: fn_009d1ef0(c); return true;
    case 0x9d1ef5: fn_009d1ef5(c); return true;
    case 0x9d1f00: fn_009d1f00(c); return true;
    case 0x9d1f05: fn_009d1f05(c); return true;
    case 0x9d1f10: fn_009d1f10(c); return true;
    case 0x9d1f15: fn_009d1f15(c); return true;
    case 0x9d1f20: fn_009d1f20(c); return true;
    case 0x9d1f25: fn_009d1f25(c); return true;
    case 0x9d1f30: fn_009d1f30(c); return true;
    case 0x9d1f35: fn_009d1f35(c); return true;
    case 0x9d1f40: fn_009d1f40(c); return true;
    case 0x9d1f45: fn_009d1f45(c); return true;
    case 0x9d1f50: fn_009d1f50(c); return true;
    case 0x9d1f55: fn_009d1f55(c); return true;
    case 0x9d1f60: fn_009d1f60(c); return true;
    case 0x9d1f70: fn_009d1f70(c); return true;
    case 0x9d1f84: fn_009d1f84(c); return true;
    case 0x9d1f90: fn_009d1f90(c); return true;
    case 0x9d1f95: fn_009d1f95(c); return true;
    case 0x9d1fa0: fn_009d1fa0(c); return true;
    case 0x9d1fa5: fn_009d1fa5(c); return true;
    case 0x9d1fb0: fn_009d1fb0(c); return true;
    case 0x9d1fb5: fn_009d1fb5(c); return true;
    case 0x9d1fc0: fn_009d1fc0(c); return true;
    case 0x9d1fc5: fn_009d1fc5(c); return true;
    case 0x9d1fd0: fn_009d1fd0(c); return true;
    case 0x9d1fd5: fn_009d1fd5(c); return true;
    case 0x9d1fe0: fn_009d1fe0(c); return true;
    case 0x9d1fe5: fn_009d1fe5(c); return true;
    case 0x9d1ff0: fn_009d1ff0(c); return true;
    case 0x9d1ff5: fn_009d1ff5(c); return true;
    case 0x9d2000: fn_009d2000(c); return true;
    case 0x9d2005: fn_009d2005(c); return true;
    case 0x9d2010: fn_009d2010(c); return true;
    case 0x9d2015: fn_009d2015(c); return true;
    case 0x9d2020: fn_009d2020(c); return true;
    case 0x9d2025: fn_009d2025(c); return true;
    case 0x9d2030: fn_009d2030(c); return true;
    case 0x9d2035: fn_009d2035(c); return true;
    case 0x9d2040: fn_009d2040(c); return true;
    case 0x9d2045: fn_009d2045(c); return true;
    case 0x9d2050: fn_009d2050(c); return true;
    case 0x9d2055: fn_009d2055(c); return true;
    case 0x9d2060: fn_009d2060(c); return true;
    case 0x9d2065: fn_009d2065(c); return true;
    case 0x9d2070: fn_009d2070(c); return true;
    case 0x9d2075: fn_009d2075(c); return true;
    case 0x9d2080: fn_009d2080(c); return true;
    case 0x9d2085: fn_009d2085(c); return true;
    case 0x9d2090: fn_009d2090(c); return true;
    case 0x9d2095: fn_009d2095(c); return true;
    case 0x9d20a0: fn_009d20a0(c); return true;
    case 0x9d20a5: fn_009d20a5(c); return true;
    case 0x9d20b0: fn_009d20b0(c); return true;
    case 0x9d20b5: fn_009d20b5(c); return true;
    case 0x9d20c0: fn_009d20c0(c); return true;
    case 0x9d20c5: fn_009d20c5(c); return true;
    case 0x9d20d0: fn_009d20d0(c); return true;
    case 0x9d20d5: fn_009d20d5(c); return true;
    case 0x9d20e0: fn_009d20e0(c); return true;
    case 0x9d20f0: fn_009d20f0(c); return true;
    case 0x9d2104: fn_009d2104(c); return true;
    case 0x9d2110: fn_009d2110(c); return true;
    case 0x9d2115: fn_009d2115(c); return true;
    case 0x9d2120: fn_009d2120(c); return true;
    case 0x9d2125: fn_009d2125(c); return true;
    case 0x9d2130: fn_009d2130(c); return true;
    case 0x9d2135: fn_009d2135(c); return true;
    case 0x9d2140: fn_009d2140(c); return true;
    case 0x9d2145: fn_009d2145(c); return true;
    case 0x9d2150: fn_009d2150(c); return true;
    case 0x9d2155: fn_009d2155(c); return true;
    case 0x9d2160: fn_009d2160(c); return true;
    case 0x9d2165: fn_009d2165(c); return true;
    case 0x9d2170: fn_009d2170(c); return true;
    case 0x9d2175: fn_009d2175(c); return true;
    case 0x9d2180: fn_009d2180(c); return true;
    case 0x9d2185: fn_009d2185(c); return true;
    case 0x9d2190: fn_009d2190(c); return true;
    case 0x9d2195: fn_009d2195(c); return true;
    case 0x9d21a0: fn_009d21a0(c); return true;
    case 0x9d21a5: fn_009d21a5(c); return true;
    case 0x9d21b0: fn_009d21b0(c); return true;
    case 0x9d21b5: fn_009d21b5(c); return true;
    case 0x9d21c0: fn_009d21c0(c); return true;
    case 0x9d21c5: fn_009d21c5(c); return true;
    case 0x9d21d0: fn_009d21d0(c); return true;
    case 0x9d21d5: fn_009d21d5(c); return true;
    case 0x9d21e0: fn_009d21e0(c); return true;
    case 0x9d21e5: fn_009d21e5(c); return true;
    case 0x9d21f0: fn_009d21f0(c); return true;
    case 0x9d21f5: fn_009d21f5(c); return true;
    case 0x9d2200: fn_009d2200(c); return true;
    case 0x9d2205: fn_009d2205(c); return true;
    case 0x9d2210: fn_009d2210(c); return true;
    case 0x9d2215: fn_009d2215(c); return true;
    case 0x9d2220: fn_009d2220(c); return true;
    case 0x9d2225: fn_009d2225(c); return true;
    case 0x9d2230: fn_009d2230(c); return true;
    case 0x9d2235: fn_009d2235(c); return true;
    case 0x9d2240: fn_009d2240(c); return true;
    case 0x9d2245: fn_009d2245(c); return true;
    case 0x9d2250: fn_009d2250(c); return true;
    case 0x9d2255: fn_009d2255(c); return true;
    case 0x9d2260: fn_009d2260(c); return true;
    case 0x9d2270: fn_009d2270(c); return true;
    case 0x9d2284: fn_009d2284(c); return true;
    case 0x9d2290: fn_009d2290(c); return true;
    case 0x9d2295: fn_009d2295(c); return true;
    case 0x9d22a0: fn_009d22a0(c); return true;
    case 0x9d22a5: fn_009d22a5(c); return true;
    case 0x9d22b0: fn_009d22b0(c); return true;
    case 0x9d22b5: fn_009d22b5(c); return true;
    case 0x9d22c0: fn_009d22c0(c); return true;
    case 0x9d22c5: fn_009d22c5(c); return true;
    case 0x9d22d0: fn_009d22d0(c); return true;
    case 0x9d22d5: fn_009d22d5(c); return true;
    case 0x9d22e0: fn_009d22e0(c); return true;
    case 0x9d22e5: fn_009d22e5(c); return true;
    case 0x9d22f0: fn_009d22f0(c); return true;
    case 0x9d22f5: fn_009d22f5(c); return true;
    case 0x9d2300: fn_009d2300(c); return true;
    case 0x9d2305: fn_009d2305(c); return true;
    case 0x9d2310: fn_009d2310(c); return true;
    case 0x9d2315: fn_009d2315(c); return true;
    case 0x9d2320: fn_009d2320(c); return true;
    case 0x9d2325: fn_009d2325(c); return true;
    case 0x9d2330: fn_009d2330(c); return true;
    case 0x9d2335: fn_009d2335(c); return true;
    case 0x9d2340: fn_009d2340(c); return true;
    case 0x9d2345: fn_009d2345(c); return true;
    case 0x9d2350: fn_009d2350(c); return true;
    case 0x9d2355: fn_009d2355(c); return true;
    case 0x9d2360: fn_009d2360(c); return true;
    case 0x9d2365: fn_009d2365(c); return true;
    case 0x9d2370: fn_009d2370(c); return true;
    case 0x9d2375: fn_009d2375(c); return true;
    case 0x9d2380: fn_009d2380(c); return true;
    case 0x9d2385: fn_009d2385(c); return true;
    case 0x9d2390: fn_009d2390(c); return true;
    case 0x9d2395: fn_009d2395(c); return true;
    case 0x9d23a0: fn_009d23a0(c); return true;
    case 0x9d23a5: fn_009d23a5(c); return true;
    case 0x9d23b0: fn_009d23b0(c); return true;
    case 0x9d23b5: fn_009d23b5(c); return true;
    case 0x9d23c0: fn_009d23c0(c); return true;
    case 0x9d23c5: fn_009d23c5(c); return true;
    case 0x9d23d0: fn_009d23d0(c); return true;
    case 0x9d23d5: fn_009d23d5(c); return true;
    case 0x9d23e0: fn_009d23e0(c); return true;
    case 0x9d23f0: fn_009d23f0(c); return true;
    case 0x9d2404: fn_009d2404(c); return true;
    case 0x9d2410: fn_009d2410(c); return true;
    case 0x9d2415: fn_009d2415(c); return true;
    case 0x9d2420: fn_009d2420(c); return true;
    case 0x9d2425: fn_009d2425(c); return true;
    case 0x9d2430: fn_009d2430(c); return true;
    case 0x9d2435: fn_009d2435(c); return true;
    case 0x9d2440: fn_009d2440(c); return true;
    case 0x9d2445: fn_009d2445(c); return true;
    case 0x9d2450: fn_009d2450(c); return true;
    case 0x9d2455: fn_009d2455(c); return true;
    case 0x9d2460: fn_009d2460(c); return true;
    case 0x9d2465: fn_009d2465(c); return true;
    case 0x9d2470: fn_009d2470(c); return true;
    case 0x9d2475: fn_009d2475(c); return true;
    case 0x9d2480: fn_009d2480(c); return true;
    case 0x9d2485: fn_009d2485(c); return true;
    case 0x9d2490: fn_009d2490(c); return true;
    case 0x9d2495: fn_009d2495(c); return true;
    case 0x9d24a0: fn_009d24a0(c); return true;
    case 0x9d24a5: fn_009d24a5(c); return true;
    case 0x9d24b0: fn_009d24b0(c); return true;
    case 0x9d24b5: fn_009d24b5(c); return true;
    case 0x9d24c0: fn_009d24c0(c); return true;
    case 0x9d24c5: fn_009d24c5(c); return true;
    case 0x9d24d0: fn_009d24d0(c); return true;
    case 0x9d24d5: fn_009d24d5(c); return true;
    case 0x9d24e0: fn_009d24e0(c); return true;
    case 0x9d24e5: fn_009d24e5(c); return true;
    case 0x9d24f0: fn_009d24f0(c); return true;
    case 0x9d24f5: fn_009d24f5(c); return true;
    case 0x9d2500: fn_009d2500(c); return true;
    case 0x9d2505: fn_009d2505(c); return true;
    case 0x9d2510: fn_009d2510(c); return true;
    case 0x9d2515: fn_009d2515(c); return true;
    case 0x9d2520: fn_009d2520(c); return true;
    case 0x9d2525: fn_009d2525(c); return true;
    case 0x9d2530: fn_009d2530(c); return true;
    case 0x9d2535: fn_009d2535(c); return true;
    case 0x9d2540: fn_009d2540(c); return true;
    case 0x9d2545: fn_009d2545(c); return true;
    case 0x9d2550: fn_009d2550(c); return true;
    case 0x9d2555: fn_009d2555(c); return true;
    case 0x9d2560: fn_009d2560(c); return true;
    case 0x9d2570: fn_009d2570(c); return true;
    case 0x9d2584: fn_009d2584(c); return true;
    case 0x9d2590: fn_009d2590(c); return true;
    case 0x9d2595: fn_009d2595(c); return true;
    case 0x9d25a0: fn_009d25a0(c); return true;
    case 0x9d25a5: fn_009d25a5(c); return true;
    case 0x9d25b0: fn_009d25b0(c); return true;
    case 0x9d25b5: fn_009d25b5(c); return true;
    case 0x9d25c0: fn_009d25c0(c); return true;
    case 0x9d25c5: fn_009d25c5(c); return true;
    case 0x9d25d0: fn_009d25d0(c); return true;
    case 0x9d25d5: fn_009d25d5(c); return true;
    case 0x9d25e0: fn_009d25e0(c); return true;
    case 0x9d25e5: fn_009d25e5(c); return true;
    case 0x9d25f0: fn_009d25f0(c); return true;
    case 0x9d25f5: fn_009d25f5(c); return true;
    case 0x9d2600: fn_009d2600(c); return true;
    case 0x9d2605: fn_009d2605(c); return true;
    case 0x9d2610: fn_009d2610(c); return true;
    case 0x9d2615: fn_009d2615(c); return true;
    case 0x9d2620: fn_009d2620(c); return true;
    case 0x9d2625: fn_009d2625(c); return true;
    case 0x9d2630: fn_009d2630(c); return true;
    case 0x9d2635: fn_009d2635(c); return true;
    case 0x9d2640: fn_009d2640(c); return true;
    case 0x9d2645: fn_009d2645(c); return true;
    case 0x9d2650: fn_009d2650(c); return true;
    case 0x9d2655: fn_009d2655(c); return true;
    case 0x9d2660: fn_009d2660(c); return true;
    case 0x9d2665: fn_009d2665(c); return true;
    case 0x9d2670: fn_009d2670(c); return true;
    case 0x9d2675: fn_009d2675(c); return true;
    case 0x9d2680: fn_009d2680(c); return true;
    case 0x9d2685: fn_009d2685(c); return true;
    case 0x9d2690: fn_009d2690(c); return true;
    case 0x9d2695: fn_009d2695(c); return true;
    case 0x9d26a0: fn_009d26a0(c); return true;
    case 0x9d26a5: fn_009d26a5(c); return true;
    case 0x9d26b0: fn_009d26b0(c); return true;
    case 0x9d26b5: fn_009d26b5(c); return true;
    case 0x9d26c0: fn_009d26c0(c); return true;
    case 0x9d26c5: fn_009d26c5(c); return true;
    case 0x9d26d0: fn_009d26d0(c); return true;
    case 0x9d26d5: fn_009d26d5(c); return true;
    case 0x9d26e0: fn_009d26e0(c); return true;
    case 0x9d26f0: fn_009d26f0(c); return true;
    case 0x9d2704: fn_009d2704(c); return true;
    case 0x9d2710: fn_009d2710(c); return true;
    case 0x9d2715: fn_009d2715(c); return true;
    case 0x9d2720: fn_009d2720(c); return true;
    case 0x9d2725: fn_009d2725(c); return true;
    case 0x9d2730: fn_009d2730(c); return true;
    case 0x9d2735: fn_009d2735(c); return true;
    case 0x9d2740: fn_009d2740(c); return true;
    case 0x9d2745: fn_009d2745(c); return true;
    case 0x9d2750: fn_009d2750(c); return true;
    case 0x9d2755: fn_009d2755(c); return true;
    case 0x9d2760: fn_009d2760(c); return true;
    case 0x9d2765: fn_009d2765(c); return true;
    case 0x9d2770: fn_009d2770(c); return true;
    case 0x9d2775: fn_009d2775(c); return true;
    case 0x9d2780: fn_009d2780(c); return true;
    case 0x9d2785: fn_009d2785(c); return true;
    case 0x9d2790: fn_009d2790(c); return true;
    case 0x9d2795: fn_009d2795(c); return true;
    case 0x9d27a0: fn_009d27a0(c); return true;
    case 0x9d27a5: fn_009d27a5(c); return true;
    case 0x9d27b0: fn_009d27b0(c); return true;
    case 0x9d27b5: fn_009d27b5(c); return true;
    case 0x9d27c0: fn_009d27c0(c); return true;
    case 0x9d27c5: fn_009d27c5(c); return true;
    case 0x9d27d0: fn_009d27d0(c); return true;
    case 0x9d27d5: fn_009d27d5(c); return true;
    case 0x9d27e0: fn_009d27e0(c); return true;
    case 0x9d27e5: fn_009d27e5(c); return true;
    case 0x9d27f0: fn_009d27f0(c); return true;
    case 0x9d27f5: fn_009d27f5(c); return true;
    case 0x9d2800: fn_009d2800(c); return true;
    case 0x9d2805: fn_009d2805(c); return true;
    case 0x9d2810: fn_009d2810(c); return true;
    case 0x9d2815: fn_009d2815(c); return true;
    case 0x9d2820: fn_009d2820(c); return true;
    case 0x9d2825: fn_009d2825(c); return true;
    case 0x9d2830: fn_009d2830(c); return true;
    case 0x9d2835: fn_009d2835(c); return true;
    case 0x9d2840: fn_009d2840(c); return true;
    case 0x9d2845: fn_009d2845(c); return true;
    case 0x9d2850: fn_009d2850(c); return true;
    case 0x9d2855: fn_009d2855(c); return true;
    case 0x9d2860: fn_009d2860(c); return true;
    case 0x9d2870: fn_009d2870(c); return true;
    case 0x9d2884: fn_009d2884(c); return true;
    case 0x9d2890: fn_009d2890(c); return true;
    case 0x9d2895: fn_009d2895(c); return true;
    case 0x9d28a0: fn_009d28a0(c); return true;
    case 0x9d28a5: fn_009d28a5(c); return true;
    case 0x9d28b0: fn_009d28b0(c); return true;
    case 0x9d28b5: fn_009d28b5(c); return true;
    case 0x9d28c0: fn_009d28c0(c); return true;
    case 0x9d28c5: fn_009d28c5(c); return true;
    case 0x9d28d0: fn_009d28d0(c); return true;
    case 0x9d28d5: fn_009d28d5(c); return true;
    case 0x9d28e0: fn_009d28e0(c); return true;
    case 0x9d28e5: fn_009d28e5(c); return true;
    case 0x9d28f0: fn_009d28f0(c); return true;
    case 0x9d28f5: fn_009d28f5(c); return true;
    case 0x9d2900: fn_009d2900(c); return true;
    case 0x9d2905: fn_009d2905(c); return true;
    case 0x9d2910: fn_009d2910(c); return true;
    case 0x9d2915: fn_009d2915(c); return true;
    case 0x9d2920: fn_009d2920(c); return true;
    case 0x9d2925: fn_009d2925(c); return true;
    case 0x9d2930: fn_009d2930(c); return true;
    case 0x9d2935: fn_009d2935(c); return true;
    case 0x9d2940: fn_009d2940(c); return true;
    case 0x9d2945: fn_009d2945(c); return true;
    case 0x9d2950: fn_009d2950(c); return true;
    case 0x9d2955: fn_009d2955(c); return true;
    case 0x9d2960: fn_009d2960(c); return true;
    case 0x9d2965: fn_009d2965(c); return true;
    case 0x9d2970: fn_009d2970(c); return true;
    case 0x9d2975: fn_009d2975(c); return true;
    case 0x9d2980: fn_009d2980(c); return true;
    case 0x9d2985: fn_009d2985(c); return true;
    case 0x9d2990: fn_009d2990(c); return true;
    case 0x9d2995: fn_009d2995(c); return true;
    case 0x9d29a0: fn_009d29a0(c); return true;
    case 0x9d29a5: fn_009d29a5(c); return true;
    case 0x9d29b0: fn_009d29b0(c); return true;
    case 0x9d29b5: fn_009d29b5(c); return true;
    case 0x9d29c0: fn_009d29c0(c); return true;
    case 0x9d29c5: fn_009d29c5(c); return true;
    case 0x9d29d0: fn_009d29d0(c); return true;
    case 0x9d29d5: fn_009d29d5(c); return true;
    case 0x9d29e0: fn_009d29e0(c); return true;
    case 0x9d29f0: fn_009d29f0(c); return true;
    case 0x9d2a04: fn_009d2a04(c); return true;
    case 0x9d2a10: fn_009d2a10(c); return true;
    case 0x9d2a15: fn_009d2a15(c); return true;
    case 0x9d2a20: fn_009d2a20(c); return true;
    case 0x9d2a25: fn_009d2a25(c); return true;
    case 0x9d2a30: fn_009d2a30(c); return true;
    case 0x9d2a35: fn_009d2a35(c); return true;
    case 0x9d2a40: fn_009d2a40(c); return true;
    case 0x9d2a45: fn_009d2a45(c); return true;
    case 0x9d2a50: fn_009d2a50(c); return true;
    case 0x9d2a55: fn_009d2a55(c); return true;
    case 0x9d2a60: fn_009d2a60(c); return true;
    case 0x9d2a65: fn_009d2a65(c); return true;
    case 0x9d2a70: fn_009d2a70(c); return true;
    case 0x9d2a75: fn_009d2a75(c); return true;
    case 0x9d2a80: fn_009d2a80(c); return true;
    case 0x9d2a85: fn_009d2a85(c); return true;
    case 0x9d2a90: fn_009d2a90(c); return true;
    case 0x9d2a95: fn_009d2a95(c); return true;
    case 0x9d2aa0: fn_009d2aa0(c); return true;
    case 0x9d2aa5: fn_009d2aa5(c); return true;
    case 0x9d2ab0: fn_009d2ab0(c); return true;
    case 0x9d2ab5: fn_009d2ab5(c); return true;
    case 0x9d2ac0: fn_009d2ac0(c); return true;
    case 0x9d2ac5: fn_009d2ac5(c); return true;
    case 0x9d2ad0: fn_009d2ad0(c); return true;
    case 0x9d2ad5: fn_009d2ad5(c); return true;
    case 0x9d2ae0: fn_009d2ae0(c); return true;
    case 0x9d2ae5: fn_009d2ae5(c); return true;
    case 0x9d2af0: fn_009d2af0(c); return true;
    case 0x9d2af5: fn_009d2af5(c); return true;
    case 0x9d2b00: fn_009d2b00(c); return true;
    case 0x9d2b05: fn_009d2b05(c); return true;
    case 0x9d2b10: fn_009d2b10(c); return true;
    case 0x9d2b15: fn_009d2b15(c); return true;
    case 0x9d2b20: fn_009d2b20(c); return true;
    case 0x9d2b25: fn_009d2b25(c); return true;
    case 0x9d2b30: fn_009d2b30(c); return true;
    case 0x9d2b35: fn_009d2b35(c); return true;
    case 0x9d2b40: fn_009d2b40(c); return true;
    case 0x9d2b45: fn_009d2b45(c); return true;
    case 0x9d2b50: fn_009d2b50(c); return true;
    case 0x9d2b55: fn_009d2b55(c); return true;
    case 0x9d2b60: fn_009d2b60(c); return true;
    case 0x9d2b70: fn_009d2b70(c); return true;
    case 0x9d2b84: fn_009d2b84(c); return true;
    case 0x9d2b90: fn_009d2b90(c); return true;
    case 0x9d2b95: fn_009d2b95(c); return true;
    case 0x9d2ba0: fn_009d2ba0(c); return true;
    case 0x9d2ba5: fn_009d2ba5(c); return true;
    case 0x9d2bb0: fn_009d2bb0(c); return true;
    case 0x9d2bb5: fn_009d2bb5(c); return true;
    case 0x9d2bc0: fn_009d2bc0(c); return true;
    case 0x9d2bc5: fn_009d2bc5(c); return true;
    case 0x9d2bd0: fn_009d2bd0(c); return true;
    case 0x9d2bd5: fn_009d2bd5(c); return true;
    case 0x9d2be0: fn_009d2be0(c); return true;
    case 0x9d2be5: fn_009d2be5(c); return true;
    case 0x9d2bf0: fn_009d2bf0(c); return true;
    case 0x9d2bf5: fn_009d2bf5(c); return true;
    case 0x9d2c00: fn_009d2c00(c); return true;
    case 0x9d2c05: fn_009d2c05(c); return true;
    case 0x9d2c10: fn_009d2c10(c); return true;
    case 0x9d2c15: fn_009d2c15(c); return true;
    case 0x9d2c20: fn_009d2c20(c); return true;
    case 0x9d2c25: fn_009d2c25(c); return true;
    case 0x9d2c30: fn_009d2c30(c); return true;
    case 0x9d2c35: fn_009d2c35(c); return true;
    case 0x9d2c40: fn_009d2c40(c); return true;
    case 0x9d2c45: fn_009d2c45(c); return true;
    case 0x9d2c50: fn_009d2c50(c); return true;
    case 0x9d2c55: fn_009d2c55(c); return true;
    case 0x9d2c60: fn_009d2c60(c); return true;
    case 0x9d2c65: fn_009d2c65(c); return true;
    case 0x9d2c70: fn_009d2c70(c); return true;
    case 0x9d2c75: fn_009d2c75(c); return true;
    case 0x9d2c80: fn_009d2c80(c); return true;
    case 0x9d2c85: fn_009d2c85(c); return true;
    case 0x9d2c90: fn_009d2c90(c); return true;
    case 0x9d2c95: fn_009d2c95(c); return true;
    case 0x9d2ca0: fn_009d2ca0(c); return true;
    case 0x9d2ca5: fn_009d2ca5(c); return true;
    case 0x9d2cb0: fn_009d2cb0(c); return true;
    case 0x9d2cb5: fn_009d2cb5(c); return true;
    case 0x9d2cc0: fn_009d2cc0(c); return true;
    case 0x9d2cc5: fn_009d2cc5(c); return true;
    case 0x9d2cd0: fn_009d2cd0(c); return true;
    case 0x9d2cd5: fn_009d2cd5(c); return true;
    case 0x9d2ce0: fn_009d2ce0(c); return true;
    case 0x9d2cf0: fn_009d2cf0(c); return true;
    case 0x9d2d04: fn_009d2d04(c); return true;
    case 0x9d2d10: fn_009d2d10(c); return true;
    case 0x9d2d24: fn_009d2d24(c); return true;
    case 0x9d2d30: fn_009d2d30(c); return true;
    case 0x9d2d50: fn_009d2d50(c); return true;
    case 0x9d2d64: fn_009d2d64(c); return true;
    case 0x9d2d70: fn_009d2d70(c); return true;
    case 0x9d2d84: fn_009d2d84(c); return true;
    case 0x9d2d90: fn_009d2d90(c); return true;
    case 0x9d2da4: fn_009d2da4(c); return true;
    case 0x9d2db0: fn_009d2db0(c); return true;
    case 0x9d2dc4: fn_009d2dc4(c); return true;
    case 0x9d2dd0: fn_009d2dd0(c); return true;
    case 0x9d2de4: fn_009d2de4(c); return true;
    case 0x9d2df0: fn_009d2df0(c); return true;
    case 0x9d2e04: fn_009d2e04(c); return true;
    case 0x9d2e10: fn_009d2e10(c); return true;
    case 0x9d2e24: fn_009d2e24(c); return true;
    case 0x9d2e30: fn_009d2e30(c); return true;
    case 0x9d2e44: fn_009d2e44(c); return true;
    case 0x9d2e50: fn_009d2e50(c); return true;
    case 0x9d2e64: fn_009d2e64(c); return true;
    case 0x9d2e70: fn_009d2e70(c); return true;
    case 0x9d2e84: fn_009d2e84(c); return true;
    case 0x9d2e90: fn_009d2e90(c); return true;
    case 0x9d2ea4: fn_009d2ea4(c); return true;
    case 0x9d2eb0: fn_009d2eb0(c); return true;
    case 0x9d2ec4: fn_009d2ec4(c); return true;
    case 0x9d2ed0: fn_009d2ed0(c); return true;
    case 0x9d2ee4: fn_009d2ee4(c); return true;
    case 0x9d2ef0: fn_009d2ef0(c); return true;
    case 0x9d2f04: fn_009d2f04(c); return true;
    case 0x9d2f10: fn_009d2f10(c); return true;
    case 0x9d2f24: fn_009d2f24(c); return true;
    case 0x9d2f30: fn_009d2f30(c); return true;
    case 0x9d2f44: fn_009d2f44(c); return true;
    case 0x9d2f50: fn_009d2f50(c); return true;
    case 0x9d2f64: fn_009d2f64(c); return true;
    case 0x9d2f70: fn_009d2f70(c); return true;
    case 0x9d2f84: fn_009d2f84(c); return true;
    case 0x9d2f90: fn_009d2f90(c); return true;
    case 0x9d2fa4: fn_009d2fa4(c); return true;
    case 0x9d2fb0: fn_009d2fb0(c); return true;
    case 0x9d2fc4: fn_009d2fc4(c); return true;
    case 0x9d2fd0: fn_009d2fd0(c); return true;
    case 0x9d2fe4: fn_009d2fe4(c); return true;
    case 0x9d2ff0: fn_009d2ff0(c); return true;
    case 0x9d2ffc: fn_009d2ffc(c); return true;
    case 0x9d3006: fn_009d3006(c); return true;
    case 0x9d3010: fn_009d3010(c); return true;
    case 0x9d3024: fn_009d3024(c); return true;
    case 0x9d3030: fn_009d3030(c); return true;
    case 0x9d3044: fn_009d3044(c); return true;
    case 0x9d3050: fn_009d3050(c); return true;
    case 0x9d3064: fn_009d3064(c); return true;
    case 0x9d3070: fn_009d3070(c); return true;
    case 0x9d3084: fn_009d3084(c); return true;
    case 0x9d3090: fn_009d3090(c); return true;
    case 0x9d3095: fn_009d3095(c); return true;
    case 0x9d30a0: fn_009d30a0(c); return true;
    case 0x9d30a5: fn_009d30a5(c); return true;
    case 0x9d30b0: fn_009d30b0(c); return true;
    case 0x9d30b5: fn_009d30b5(c); return true;
    case 0x9d30c0: fn_009d30c0(c); return true;
    case 0x9d30c5: fn_009d30c5(c); return true;
    case 0x9d30d0: fn_009d30d0(c); return true;
    case 0x9d30d5: fn_009d30d5(c); return true;
    case 0x9d30e0: fn_009d30e0(c); return true;
    case 0x9d30e5: fn_009d30e5(c); return true;
    case 0x9d30f0: fn_009d30f0(c); return true;
    case 0x9d30f5: fn_009d30f5(c); return true;
    case 0x9d3100: fn_009d3100(c); return true;
    case 0x9d3105: fn_009d3105(c); return true;
    case 0x9d3110: fn_009d3110(c); return true;
    case 0x9d3115: fn_009d3115(c); return true;
    case 0x9d3120: fn_009d3120(c); return true;
    case 0x9d3125: fn_009d3125(c); return true;
    case 0x9d3130: fn_009d3130(c); return true;
    case 0x9d3135: fn_009d3135(c); return true;
    case 0x9d3140: fn_009d3140(c); return true;
    case 0x9d3145: fn_009d3145(c); return true;
    case 0x9d3150: fn_009d3150(c); return true;
    case 0x9d3155: fn_009d3155(c); return true;
    case 0x9d3160: fn_009d3160(c); return true;
    case 0x9d3165: fn_009d3165(c); return true;
    case 0x9d3170: fn_009d3170(c); return true;
    case 0x9d3175: fn_009d3175(c); return true;
    case 0x9d3180: fn_009d3180(c); return true;
    case 0x9d3185: fn_009d3185(c); return true;
    case 0x9d3190: fn_009d3190(c); return true;
    case 0x9d3195: fn_009d3195(c); return true;
    case 0x9d31a0: fn_009d31a0(c); return true;
    case 0x9d31a5: fn_009d31a5(c); return true;
    case 0x9d31b0: fn_009d31b0(c); return true;
    case 0x9d31b5: fn_009d31b5(c); return true;
    case 0x9d31c0: fn_009d31c0(c); return true;
    case 0x9d31c5: fn_009d31c5(c); return true;
    case 0x9d31d0: fn_009d31d0(c); return true;
    case 0x9d31d5: fn_009d31d5(c); return true;
    case 0x9d31e0: fn_009d31e0(c); return true;
    case 0x9d31f0: fn_009d31f0(c); return true;
    case 0x9d3204: fn_009d3204(c); return true;
    case 0x9d3210: fn_009d3210(c); return true;
    case 0x9d322e: fn_009d322e(c); return true;
    case 0x9d3230: fn_009d3230(c); return true;
    case 0x9d3244: fn_009d3244(c); return true;
    case 0x9d3250: fn_009d3250(c); return true;
    case 0x9d32a1: fn_009d32a1(c); return true;
    case 0x9d32b0: fn_009d32b0(c); return true;
    case 0x9d32f8: fn_009d32f8(c); return true;
    case 0x9d3300: fn_009d3300(c); return true;
    case 0x9d3314: fn_009d3314(c); return true;
    case 0x9d3320: fn_009d3320(c); return true;
    case 0x9d3334: fn_009d3334(c); return true;
    case 0x9d3340: fn_009d3340(c); return true;
    case 0x9d3354: fn_009d3354(c); return true;
    case 0x9d3360: fn_009d3360(c); return true;
    case 0x9d3374: fn_009d3374(c); return true;
    case 0x9d3380: fn_009d3380(c); return true;
    case 0x9d3394: fn_009d3394(c); return true;
    case 0x9d33a0: fn_009d33a0(c); return true;
    case 0x9d33b4: fn_009d33b4(c); return true;
    case 0x9d33c0: fn_009d33c0(c); return true;
    case 0x9d33cb: fn_009d33cb(c); return true;
    case 0x9d33d5: fn_009d33d5(c); return true;
    case 0x9d33e0: fn_009d33e0(c); return true;
    case 0x9d33f4: fn_009d33f4(c); return true;
    case 0x9d3400: fn_009d3400(c); return true;
    case 0x9d3414: fn_009d3414(c); return true;
    case 0x9d3420: fn_009d3420(c); return true;
    case 0x9d3434: fn_009d3434(c); return true;
    case 0x9d3440: fn_009d3440(c); return true;
    case 0x9d3454: fn_009d3454(c); return true;
    case 0x9d3460: fn_009d3460(c); return true;
    case 0x9d3465: fn_009d3465(c); return true;
    case 0x9d3470: fn_009d3470(c); return true;
    case 0x9d3475: fn_009d3475(c); return true;
    case 0x9d3480: fn_009d3480(c); return true;
    case 0x9d3485: fn_009d3485(c); return true;
    case 0x9d3490: fn_009d3490(c); return true;
    case 0x9d3495: fn_009d3495(c); return true;
    case 0x9d34a0: fn_009d34a0(c); return true;
    case 0x9d34a5: fn_009d34a5(c); return true;
    case 0x9d34b0: fn_009d34b0(c); return true;
    case 0x9d34b5: fn_009d34b5(c); return true;
    case 0x9d34c0: fn_009d34c0(c); return true;
    case 0x9d34c5: fn_009d34c5(c); return true;
    case 0x9d34d0: fn_009d34d0(c); return true;
    case 0x9d34d5: fn_009d34d5(c); return true;
    case 0x9d34e0: fn_009d34e0(c); return true;
    case 0x9d34e5: fn_009d34e5(c); return true;
    case 0x9d34f0: fn_009d34f0(c); return true;
    case 0x9d34f5: fn_009d34f5(c); return true;
    case 0x9d3500: fn_009d3500(c); return true;
    case 0x9d3505: fn_009d3505(c); return true;
    case 0x9d3510: fn_009d3510(c); return true;
    case 0x9d3515: fn_009d3515(c); return true;
    case 0x9d3520: fn_009d3520(c); return true;
    case 0x9d3525: fn_009d3525(c); return true;
    case 0x9d3530: fn_009d3530(c); return true;
    case 0x9d3535: fn_009d3535(c); return true;
    case 0x9d3540: fn_009d3540(c); return true;
    case 0x9d3545: fn_009d3545(c); return true;
    case 0x9d3550: fn_009d3550(c); return true;
    case 0x9d3555: fn_009d3555(c); return true;
    case 0x9d3560: fn_009d3560(c); return true;
    case 0x9d3565: fn_009d3565(c); return true;
    case 0x9d3570: fn_009d3570(c); return true;
    case 0x9d3575: fn_009d3575(c); return true;
    case 0x9d3580: fn_009d3580(c); return true;
    case 0x9d3585: fn_009d3585(c); return true;
    case 0x9d3590: fn_009d3590(c); return true;
    case 0x9d3595: fn_009d3595(c); return true;
    case 0x9d35a0: fn_009d35a0(c); return true;
    case 0x9d35a5: fn_009d35a5(c); return true;
    case 0x9d35b0: fn_009d35b0(c); return true;
    case 0x9d35c0: fn_009d35c0(c); return true;
    case 0x9d35d0: fn_009d35d0(c); return true;
    case 0x9d35e4: fn_009d35e4(c); return true;
    case 0x9d35f0: fn_009d35f0(c); return true;
    case 0x9d35f5: fn_009d35f5(c); return true;
    case 0x9d3600: fn_009d3600(c); return true;
    case 0x9d3605: fn_009d3605(c); return true;
    case 0x9d3610: fn_009d3610(c); return true;
    case 0x9d3615: fn_009d3615(c); return true;
    case 0x9d3620: fn_009d3620(c); return true;
    case 0x9d3625: fn_009d3625(c); return true;
    case 0x9d3630: fn_009d3630(c); return true;
    case 0x9d3635: fn_009d3635(c); return true;
    case 0x9d3640: fn_009d3640(c); return true;
    case 0x9d3645: fn_009d3645(c); return true;
    case 0x9d3650: fn_009d3650(c); return true;
    case 0x9d3655: fn_009d3655(c); return true;
    case 0x9d3660: fn_009d3660(c); return true;
    case 0x9d3665: fn_009d3665(c); return true;
    case 0x9d3670: fn_009d3670(c); return true;
    case 0x9d3675: fn_009d3675(c); return true;
    case 0x9d3680: fn_009d3680(c); return true;
    case 0x9d3685: fn_009d3685(c); return true;
    case 0x9d3690: fn_009d3690(c); return true;
    case 0x9d3695: fn_009d3695(c); return true;
    case 0x9d36a0: fn_009d36a0(c); return true;
    case 0x9d36a5: fn_009d36a5(c); return true;
    case 0x9d36b0: fn_009d36b0(c); return true;
    case 0x9d36b5: fn_009d36b5(c); return true;
    case 0x9d36c0: fn_009d36c0(c); return true;
    case 0x9d36c5: fn_009d36c5(c); return true;
    case 0x9d36d0: fn_009d36d0(c); return true;
    case 0x9d36d5: fn_009d36d5(c); return true;
    case 0x9d36e0: fn_009d36e0(c); return true;
    case 0x9d36e5: fn_009d36e5(c); return true;
    case 0x9d36f0: fn_009d36f0(c); return true;
    case 0x9d36f5: fn_009d36f5(c); return true;
    case 0x9d3700: fn_009d3700(c); return true;
    case 0x9d3705: fn_009d3705(c); return true;
    case 0x9d3710: fn_009d3710(c); return true;
    case 0x9d3715: fn_009d3715(c); return true;
    case 0x9d3720: fn_009d3720(c); return true;
    case 0x9d3725: fn_009d3725(c); return true;
    case 0x9d3730: fn_009d3730(c); return true;
    case 0x9d3735: fn_009d3735(c); return true;
    case 0x9d3740: fn_009d3740(c); return true;
    case 0x9d3750: fn_009d3750(c); return true;
    case 0x9d3760: fn_009d3760(c); return true;
    case 0x9d3774: fn_009d3774(c); return true;
    case 0x9d3780: fn_009d3780(c); return true;
    case 0x9d3785: fn_009d3785(c); return true;
    case 0x9d3790: fn_009d3790(c); return true;
    case 0x9d3795: fn_009d3795(c); return true;
    case 0x9d37a0: fn_009d37a0(c); return true;
    case 0x9d37a5: fn_009d37a5(c); return true;
    case 0x9d37b0: fn_009d37b0(c); return true;
    case 0x9d37b5: fn_009d37b5(c); return true;
    case 0x9d37c0: fn_009d37c0(c); return true;
    case 0x9d37c5: fn_009d37c5(c); return true;
    case 0x9d37d0: fn_009d37d0(c); return true;
    case 0x9d37d5: fn_009d37d5(c); return true;
    case 0x9d37e0: fn_009d37e0(c); return true;
    case 0x9d37e5: fn_009d37e5(c); return true;
    case 0x9d37f0: fn_009d37f0(c); return true;
    case 0x9d37f5: fn_009d37f5(c); return true;
    case 0x9d3800: fn_009d3800(c); return true;
    case 0x9d3805: fn_009d3805(c); return true;
    case 0x9d3810: fn_009d3810(c); return true;
    case 0x9d3815: fn_009d3815(c); return true;
    case 0x9d3820: fn_009d3820(c); return true;
    case 0x9d3825: fn_009d3825(c); return true;
    case 0x9d3830: fn_009d3830(c); return true;
    case 0x9d3835: fn_009d3835(c); return true;
    case 0x9d3840: fn_009d3840(c); return true;
    case 0x9d3845: fn_009d3845(c); return true;
    case 0x9d3850: fn_009d3850(c); return true;
    case 0x9d3855: fn_009d3855(c); return true;
    case 0x9d3860: fn_009d3860(c); return true;
    case 0x9d3865: fn_009d3865(c); return true;
    case 0x9d3870: fn_009d3870(c); return true;
    case 0x9d3875: fn_009d3875(c); return true;
    case 0x9d3880: fn_009d3880(c); return true;
    case 0x9d3885: fn_009d3885(c); return true;
    case 0x9d3890: fn_009d3890(c); return true;
    case 0x9d3895: fn_009d3895(c); return true;
    case 0x9d38a0: fn_009d38a0(c); return true;
    case 0x9d38a5: fn_009d38a5(c); return true;
    case 0x9d38b0: fn_009d38b0(c); return true;
    case 0x9d38b5: fn_009d38b5(c); return true;
    case 0x9d38c0: fn_009d38c0(c); return true;
    case 0x9d38c5: fn_009d38c5(c); return true;
    case 0x9d38d0: fn_009d38d0(c); return true;
    case 0x9d38e0: fn_009d38e0(c); return true;
    case 0x9d38f0: fn_009d38f0(c); return true;
    case 0x9d3904: fn_009d3904(c); return true;
    case 0x9d3910: fn_009d3910(c); return true;
    case 0x9d3915: fn_009d3915(c); return true;
    case 0x9d3920: fn_009d3920(c); return true;
    case 0x9d3925: fn_009d3925(c); return true;
    case 0x9d3930: fn_009d3930(c); return true;
    case 0x9d3935: fn_009d3935(c); return true;
    case 0x9d3940: fn_009d3940(c); return true;
    case 0x9d3945: fn_009d3945(c); return true;
    case 0x9d3950: fn_009d3950(c); return true;
    case 0x9d3955: fn_009d3955(c); return true;
    case 0x9d3960: fn_009d3960(c); return true;
    case 0x9d3965: fn_009d3965(c); return true;
    case 0x9d3970: fn_009d3970(c); return true;
    case 0x9d3975: fn_009d3975(c); return true;
    case 0x9d3980: fn_009d3980(c); return true;
    case 0x9d3985: fn_009d3985(c); return true;
    case 0x9d3990: fn_009d3990(c); return true;
    case 0x9d3995: fn_009d3995(c); return true;
    case 0x9d39a0: fn_009d39a0(c); return true;
    case 0x9d39a5: fn_009d39a5(c); return true;
    case 0x9d39b0: fn_009d39b0(c); return true;
    case 0x9d39b5: fn_009d39b5(c); return true;
    case 0x9d39c0: fn_009d39c0(c); return true;
    case 0x9d39c5: fn_009d39c5(c); return true;
    case 0x9d39d0: fn_009d39d0(c); return true;
    case 0x9d39d5: fn_009d39d5(c); return true;
    case 0x9d39e0: fn_009d39e0(c); return true;
    case 0x9d39e5: fn_009d39e5(c); return true;
    case 0x9d39f0: fn_009d39f0(c); return true;
    case 0x9d39f5: fn_009d39f5(c); return true;
    case 0x9d3a00: fn_009d3a00(c); return true;
    case 0x9d3a05: fn_009d3a05(c); return true;
    case 0x9d3a10: fn_009d3a10(c); return true;
    case 0x9d3a15: fn_009d3a15(c); return true;
    case 0x9d3a20: fn_009d3a20(c); return true;
    case 0x9d3a25: fn_009d3a25(c); return true;
    case 0x9d3a30: fn_009d3a30(c); return true;
    case 0x9d3a35: fn_009d3a35(c); return true;
    case 0x9d3a40: fn_009d3a40(c); return true;
    case 0x9d3a45: fn_009d3a45(c); return true;
    case 0x9d3a50: fn_009d3a50(c); return true;
    case 0x9d3a55: fn_009d3a55(c); return true;
    case 0x9d3a60: fn_009d3a60(c); return true;
    case 0x9d3a70: fn_009d3a70(c); return true;
    case 0x9d3a80: fn_009d3a80(c); return true;
    case 0x9d3a94: fn_009d3a94(c); return true;
    case 0x9d3aa0: fn_009d3aa0(c); return true;
    case 0x9d3aa5: fn_009d3aa5(c); return true;
    case 0x9d3ab0: fn_009d3ab0(c); return true;
    case 0x9d3ab5: fn_009d3ab5(c); return true;
    case 0x9d3ac0: fn_009d3ac0(c); return true;
    case 0x9d3ac5: fn_009d3ac5(c); return true;
    case 0x9d3ad0: fn_009d3ad0(c); return true;
    case 0x9d3ad5: fn_009d3ad5(c); return true;
    case 0x9d3ae0: fn_009d3ae0(c); return true;
    case 0x9d3ae5: fn_009d3ae5(c); return true;
    case 0x9d3af0: fn_009d3af0(c); return true;
    case 0x9d3af5: fn_009d3af5(c); return true;
    case 0x9d3b00: fn_009d3b00(c); return true;
    case 0x9d3b05: fn_009d3b05(c); return true;
    case 0x9d3b10: fn_009d3b10(c); return true;
    case 0x9d3b15: fn_009d3b15(c); return true;
    case 0x9d3b20: fn_009d3b20(c); return true;
    case 0x9d3b25: fn_009d3b25(c); return true;
    case 0x9d3b30: fn_009d3b30(c); return true;
    case 0x9d3b35: fn_009d3b35(c); return true;
    case 0x9d3b40: fn_009d3b40(c); return true;
    case 0x9d3b45: fn_009d3b45(c); return true;
    case 0x9d3b50: fn_009d3b50(c); return true;
    case 0x9d3b55: fn_009d3b55(c); return true;
    case 0x9d3b60: fn_009d3b60(c); return true;
    case 0x9d3b65: fn_009d3b65(c); return true;
    case 0x9d3b70: fn_009d3b70(c); return true;
    case 0x9d3b75: fn_009d3b75(c); return true;
    case 0x9d3b80: fn_009d3b80(c); return true;
    case 0x9d3b85: fn_009d3b85(c); return true;
    case 0x9d3b90: fn_009d3b90(c); return true;
    case 0x9d3b95: fn_009d3b95(c); return true;
    case 0x9d3ba0: fn_009d3ba0(c); return true;
    case 0x9d3ba5: fn_009d3ba5(c); return true;
    case 0x9d3bb0: fn_009d3bb0(c); return true;
    case 0x9d3bb5: fn_009d3bb5(c); return true;
    case 0x9d3bc0: fn_009d3bc0(c); return true;
    case 0x9d3bc5: fn_009d3bc5(c); return true;
    case 0x9d3bd0: fn_009d3bd0(c); return true;
    case 0x9d3bd5: fn_009d3bd5(c); return true;
    case 0x9d3be0: fn_009d3be0(c); return true;
    case 0x9d3be5: fn_009d3be5(c); return true;
    case 0x9d3bf0: fn_009d3bf0(c); return true;
    case 0x9d3c00: fn_009d3c00(c); return true;
    case 0x9d3c10: fn_009d3c10(c); return true;
    case 0x9d3c24: fn_009d3c24(c); return true;
    case 0x9d3c30: fn_009d3c30(c); return true;
    case 0x9d3c35: fn_009d3c35(c); return true;
    case 0x9d3c40: fn_009d3c40(c); return true;
    case 0x9d3c45: fn_009d3c45(c); return true;
    case 0x9d3c50: fn_009d3c50(c); return true;
    case 0x9d3c55: fn_009d3c55(c); return true;
    case 0x9d3c60: fn_009d3c60(c); return true;
    case 0x9d3c65: fn_009d3c65(c); return true;
    case 0x9d3c70: fn_009d3c70(c); return true;
    case 0x9d3c75: fn_009d3c75(c); return true;
    case 0x9d3c80: fn_009d3c80(c); return true;
    case 0x9d3c85: fn_009d3c85(c); return true;
    case 0x9d3c90: fn_009d3c90(c); return true;
    case 0x9d3c95: fn_009d3c95(c); return true;
    case 0x9d3ca0: fn_009d3ca0(c); return true;
    case 0x9d3ca5: fn_009d3ca5(c); return true;
    case 0x9d3cb0: fn_009d3cb0(c); return true;
    case 0x9d3cb5: fn_009d3cb5(c); return true;
    case 0x9d3cc0: fn_009d3cc0(c); return true;
    case 0x9d3cc5: fn_009d3cc5(c); return true;
    case 0x9d3cd0: fn_009d3cd0(c); return true;
    case 0x9d3cd5: fn_009d3cd5(c); return true;
    case 0x9d3ce0: fn_009d3ce0(c); return true;
    case 0x9d3ce5: fn_009d3ce5(c); return true;
    case 0x9d3cf0: fn_009d3cf0(c); return true;
    case 0x9d3cf5: fn_009d3cf5(c); return true;
    case 0x9d3d00: fn_009d3d00(c); return true;
    case 0x9d3d05: fn_009d3d05(c); return true;
    case 0x9d3d10: fn_009d3d10(c); return true;
    case 0x9d3d15: fn_009d3d15(c); return true;
    case 0x9d3d20: fn_009d3d20(c); return true;
    case 0x9d3d25: fn_009d3d25(c); return true;
    case 0x9d3d30: fn_009d3d30(c); return true;
    case 0x9d3d35: fn_009d3d35(c); return true;
    case 0x9d3d40: fn_009d3d40(c); return true;
    case 0x9d3d45: fn_009d3d45(c); return true;
    case 0x9d3d50: fn_009d3d50(c); return true;
    case 0x9d3d55: fn_009d3d55(c); return true;
    case 0x9d3d60: fn_009d3d60(c); return true;
    case 0x9d3d65: fn_009d3d65(c); return true;
    case 0x9d3d70: fn_009d3d70(c); return true;
    case 0x9d3d75: fn_009d3d75(c); return true;
    case 0x9d3d80: fn_009d3d80(c); return true;
    case 0x9d3d90: fn_009d3d90(c); return true;
    case 0x9d3da0: fn_009d3da0(c); return true;
    case 0x9d3db4: fn_009d3db4(c); return true;
    case 0x9d3dc0: fn_009d3dc0(c); return true;
    case 0x9d3dc5: fn_009d3dc5(c); return true;
    case 0x9d3dd0: fn_009d3dd0(c); return true;
    case 0x9d3dd5: fn_009d3dd5(c); return true;
    case 0x9d3de0: fn_009d3de0(c); return true;
    case 0x9d3de5: fn_009d3de5(c); return true;
    case 0x9d3df0: fn_009d3df0(c); return true;
    case 0x9d3df5: fn_009d3df5(c); return true;
    case 0x9d3e00: fn_009d3e00(c); return true;
    case 0x9d3e05: fn_009d3e05(c); return true;
    case 0x9d3e10: fn_009d3e10(c); return true;
    case 0x9d3e15: fn_009d3e15(c); return true;
    case 0x9d3e20: fn_009d3e20(c); return true;
    case 0x9d3e25: fn_009d3e25(c); return true;
    case 0x9d3e30: fn_009d3e30(c); return true;
    case 0x9d3e35: fn_009d3e35(c); return true;
    case 0x9d3e40: fn_009d3e40(c); return true;
    case 0x9d3e45: fn_009d3e45(c); return true;
    case 0x9d3e50: fn_009d3e50(c); return true;
    case 0x9d3e55: fn_009d3e55(c); return true;
    case 0x9d3e60: fn_009d3e60(c); return true;
    case 0x9d3e65: fn_009d3e65(c); return true;
    case 0x9d3e70: fn_009d3e70(c); return true;
    case 0x9d3e75: fn_009d3e75(c); return true;
    case 0x9d3e80: fn_009d3e80(c); return true;
    case 0x9d3e85: fn_009d3e85(c); return true;
    case 0x9d3e90: fn_009d3e90(c); return true;
    case 0x9d3e95: fn_009d3e95(c); return true;
    case 0x9d3ea0: fn_009d3ea0(c); return true;
    case 0x9d3ea5: fn_009d3ea5(c); return true;
    case 0x9d3eb0: fn_009d3eb0(c); return true;
    case 0x9d3eb5: fn_009d3eb5(c); return true;
    case 0x9d3ec0: fn_009d3ec0(c); return true;
    case 0x9d3ec5: fn_009d3ec5(c); return true;
    case 0x9d3ed0: fn_009d3ed0(c); return true;
    case 0x9d3ed5: fn_009d3ed5(c); return true;
    case 0x9d3ee0: fn_009d3ee0(c); return true;
    case 0x9d3ee5: fn_009d3ee5(c); return true;
    case 0x9d3ef0: fn_009d3ef0(c); return true;
    case 0x9d3ef5: fn_009d3ef5(c); return true;
    case 0x9d3f00: fn_009d3f00(c); return true;
    case 0x9d3f05: fn_009d3f05(c); return true;
    case 0x9d3f10: fn_009d3f10(c); return true;
    case 0x9d3f20: fn_009d3f20(c); return true;
    case 0x9d3f30: fn_009d3f30(c); return true;
    case 0x9d3f44: fn_009d3f44(c); return true;
    case 0x9d3f50: fn_009d3f50(c); return true;
    case 0x9d3f55: fn_009d3f55(c); return true;
    case 0x9d3f60: fn_009d3f60(c); return true;
    case 0x9d3f65: fn_009d3f65(c); return true;
    case 0x9d3f70: fn_009d3f70(c); return true;
    case 0x9d3f75: fn_009d3f75(c); return true;
    case 0x9d3f80: fn_009d3f80(c); return true;
    case 0x9d3f85: fn_009d3f85(c); return true;
    case 0x9d3f90: fn_009d3f90(c); return true;
    case 0x9d3f95: fn_009d3f95(c); return true;
    case 0x9d3fa0: fn_009d3fa0(c); return true;
    case 0x9d3fa5: fn_009d3fa5(c); return true;
    case 0x9d3fb0: fn_009d3fb0(c); return true;
    case 0x9d3fb5: fn_009d3fb5(c); return true;
    case 0x9d3fc0: fn_009d3fc0(c); return true;
    case 0x9d3fc5: fn_009d3fc5(c); return true;
    case 0x9d3fd0: fn_009d3fd0(c); return true;
    case 0x9d3fd5: fn_009d3fd5(c); return true;
    case 0x9d3fe0: fn_009d3fe0(c); return true;
    case 0x9d3fe5: fn_009d3fe5(c); return true;
    case 0x9d3ff0: fn_009d3ff0(c); return true;
    case 0x9d3ff5: fn_009d3ff5(c); return true;
    case 0x9d4000: fn_009d4000(c); return true;
    case 0x9d4005: fn_009d4005(c); return true;
    case 0x9d4010: fn_009d4010(c); return true;
    case 0x9d4015: fn_009d4015(c); return true;
    case 0x9d4020: fn_009d4020(c); return true;
    case 0x9d4025: fn_009d4025(c); return true;
    case 0x9d4030: fn_009d4030(c); return true;
    case 0x9d4035: fn_009d4035(c); return true;
    case 0x9d4040: fn_009d4040(c); return true;
    case 0x9d4045: fn_009d4045(c); return true;
    case 0x9d4050: fn_009d4050(c); return true;
    case 0x9d4055: fn_009d4055(c); return true;
    case 0x9d4060: fn_009d4060(c); return true;
    case 0x9d4065: fn_009d4065(c); return true;
    case 0x9d4070: fn_009d4070(c); return true;
    case 0x9d4075: fn_009d4075(c); return true;
    case 0x9d4080: fn_009d4080(c); return true;
    case 0x9d4085: fn_009d4085(c); return true;
    case 0x9d4090: fn_009d4090(c); return true;
    case 0x9d4095: fn_009d4095(c); return true;
    case 0x9d40a0: fn_009d40a0(c); return true;
    case 0x9d40b0: fn_009d40b0(c); return true;
    case 0x9d40c0: fn_009d40c0(c); return true;
    case 0x9d40d4: fn_009d40d4(c); return true;
    case 0x9d40e0: fn_009d40e0(c); return true;
    case 0x9d40e5: fn_009d40e5(c); return true;
    case 0x9d40f0: fn_009d40f0(c); return true;
    case 0x9d40f5: fn_009d40f5(c); return true;
    case 0x9d4100: fn_009d4100(c); return true;
    case 0x9d4105: fn_009d4105(c); return true;
    case 0x9d4110: fn_009d4110(c); return true;
    case 0x9d4115: fn_009d4115(c); return true;
    case 0x9d4120: fn_009d4120(c); return true;
    case 0x9d4125: fn_009d4125(c); return true;
    case 0x9d4130: fn_009d4130(c); return true;
    case 0x9d4135: fn_009d4135(c); return true;
    case 0x9d4140: fn_009d4140(c); return true;
    case 0x9d4145: fn_009d4145(c); return true;
    case 0x9d4150: fn_009d4150(c); return true;
    case 0x9d4155: fn_009d4155(c); return true;
    case 0x9d4160: fn_009d4160(c); return true;
    case 0x9d4165: fn_009d4165(c); return true;
    case 0x9d4170: fn_009d4170(c); return true;
    case 0x9d4175: fn_009d4175(c); return true;
    case 0x9d4180: fn_009d4180(c); return true;
    case 0x9d4185: fn_009d4185(c); return true;
    case 0x9d4190: fn_009d4190(c); return true;
    case 0x9d4195: fn_009d4195(c); return true;
    case 0x9d41a0: fn_009d41a0(c); return true;
    case 0x9d41a5: fn_009d41a5(c); return true;
    case 0x9d41b0: fn_009d41b0(c); return true;
    case 0x9d41b5: fn_009d41b5(c); return true;
    case 0x9d41c0: fn_009d41c0(c); return true;
    case 0x9d41c5: fn_009d41c5(c); return true;
    case 0x9d41d0: fn_009d41d0(c); return true;
    case 0x9d41d5: fn_009d41d5(c); return true;
    case 0x9d41e0: fn_009d41e0(c); return true;
    case 0x9d41e5: fn_009d41e5(c); return true;
    case 0x9d41f0: fn_009d41f0(c); return true;
    case 0x9d41f5: fn_009d41f5(c); return true;
    case 0x9d4200: fn_009d4200(c); return true;
    case 0x9d4205: fn_009d4205(c); return true;
    case 0x9d4210: fn_009d4210(c); return true;
    case 0x9d4215: fn_009d4215(c); return true;
    case 0x9d4220: fn_009d4220(c); return true;
    case 0x9d4225: fn_009d4225(c); return true;
    case 0x9d4230: fn_009d4230(c); return true;
    case 0x9d4240: fn_009d4240(c); return true;
    case 0x9d4250: fn_009d4250(c); return true;
    case 0x9d4264: fn_009d4264(c); return true;
    case 0x9d4270: fn_009d4270(c); return true;
    case 0x9d4275: fn_009d4275(c); return true;
    case 0x9d4280: fn_009d4280(c); return true;
    case 0x9d4285: fn_009d4285(c); return true;
    case 0x9d4290: fn_009d4290(c); return true;
    case 0x9d4295: fn_009d4295(c); return true;
    case 0x9d42a0: fn_009d42a0(c); return true;
    case 0x9d42a5: fn_009d42a5(c); return true;
    case 0x9d42b0: fn_009d42b0(c); return true;
    case 0x9d42b5: fn_009d42b5(c); return true;
    case 0x9d42c0: fn_009d42c0(c); return true;
    case 0x9d42c5: fn_009d42c5(c); return true;
    case 0x9d42d0: fn_009d42d0(c); return true;
    case 0x9d42d5: fn_009d42d5(c); return true;
    case 0x9d42e0: fn_009d42e0(c); return true;
    case 0x9d42e5: fn_009d42e5(c); return true;
    case 0x9d42f0: fn_009d42f0(c); return true;
    case 0x9d42f5: fn_009d42f5(c); return true;
    case 0x9d4300: fn_009d4300(c); return true;
    case 0x9d4305: fn_009d4305(c); return true;
    case 0x9d4310: fn_009d4310(c); return true;
    case 0x9d4315: fn_009d4315(c); return true;
    case 0x9d4320: fn_009d4320(c); return true;
    case 0x9d4325: fn_009d4325(c); return true;
    case 0x9d4330: fn_009d4330(c); return true;
    case 0x9d4335: fn_009d4335(c); return true;
    case 0x9d4340: fn_009d4340(c); return true;
    case 0x9d4345: fn_009d4345(c); return true;
    case 0x9d4350: fn_009d4350(c); return true;
    case 0x9d4355: fn_009d4355(c); return true;
    case 0x9d4360: fn_009d4360(c); return true;
    case 0x9d4365: fn_009d4365(c); return true;
    case 0x9d4370: fn_009d4370(c); return true;
    case 0x9d4375: fn_009d4375(c); return true;
    case 0x9d4380: fn_009d4380(c); return true;
    case 0x9d4385: fn_009d4385(c); return true;
    case 0x9d4390: fn_009d4390(c); return true;
    case 0x9d4395: fn_009d4395(c); return true;
    case 0x9d43a0: fn_009d43a0(c); return true;
    case 0x9d43a5: fn_009d43a5(c); return true;
    case 0x9d43b0: fn_009d43b0(c); return true;
    case 0x9d43b5: fn_009d43b5(c); return true;
    case 0x9d43c0: fn_009d43c0(c); return true;
    case 0x9d43d0: fn_009d43d0(c); return true;
    case 0x9d43e0: fn_009d43e0(c); return true;
    case 0x9d43f4: fn_009d43f4(c); return true;
    case 0x9d4400: fn_009d4400(c); return true;
    case 0x9d4405: fn_009d4405(c); return true;
    case 0x9d4410: fn_009d4410(c); return true;
    case 0x9d4415: fn_009d4415(c); return true;
    case 0x9d4420: fn_009d4420(c); return true;
    case 0x9d4425: fn_009d4425(c); return true;
    case 0x9d4430: fn_009d4430(c); return true;
    case 0x9d4435: fn_009d4435(c); return true;
    case 0x9d4440: fn_009d4440(c); return true;
    case 0x9d4445: fn_009d4445(c); return true;
    case 0x9d4450: fn_009d4450(c); return true;
    case 0x9d4455: fn_009d4455(c); return true;
    case 0x9d4460: fn_009d4460(c); return true;
    case 0x9d4465: fn_009d4465(c); return true;
    case 0x9d4470: fn_009d4470(c); return true;
    case 0x9d4475: fn_009d4475(c); return true;
    case 0x9d4480: fn_009d4480(c); return true;
    case 0x9d4485: fn_009d4485(c); return true;
    case 0x9d4490: fn_009d4490(c); return true;
    case 0x9d4495: fn_009d4495(c); return true;
    case 0x9d44a0: fn_009d44a0(c); return true;
    case 0x9d44a5: fn_009d44a5(c); return true;
    case 0x9d44b0: fn_009d44b0(c); return true;
    case 0x9d44b5: fn_009d44b5(c); return true;
    case 0x9d44c0: fn_009d44c0(c); return true;
    case 0x9d44c5: fn_009d44c5(c); return true;
    case 0x9d44d0: fn_009d44d0(c); return true;
    case 0x9d44d5: fn_009d44d5(c); return true;
    case 0x9d44e0: fn_009d44e0(c); return true;
    case 0x9d44e5: fn_009d44e5(c); return true;
    case 0x9d44f0: fn_009d44f0(c); return true;
    case 0x9d44f5: fn_009d44f5(c); return true;
    case 0x9d4500: fn_009d4500(c); return true;
    case 0x9d4505: fn_009d4505(c); return true;
    case 0x9d4510: fn_009d4510(c); return true;
    case 0x9d4515: fn_009d4515(c); return true;
    case 0x9d4520: fn_009d4520(c); return true;
    case 0x9d4525: fn_009d4525(c); return true;
    case 0x9d4530: fn_009d4530(c); return true;
    case 0x9d4535: fn_009d4535(c); return true;
    case 0x9d4540: fn_009d4540(c); return true;
    case 0x9d4545: fn_009d4545(c); return true;
    case 0x9d4550: fn_009d4550(c); return true;
    case 0x9d4560: fn_009d4560(c); return true;
    case 0x9d4570: fn_009d4570(c); return true;
    case 0x9d4584: fn_009d4584(c); return true;
    case 0x9d4590: fn_009d4590(c); return true;
    case 0x9d4595: fn_009d4595(c); return true;
    case 0x9d45a0: fn_009d45a0(c); return true;
    case 0x9d45a5: fn_009d45a5(c); return true;
    case 0x9d45b0: fn_009d45b0(c); return true;
    case 0x9d45b5: fn_009d45b5(c); return true;
    case 0x9d45c0: fn_009d45c0(c); return true;
    case 0x9d45c5: fn_009d45c5(c); return true;
    case 0x9d45d0: fn_009d45d0(c); return true;
    case 0x9d45d5: fn_009d45d5(c); return true;
    case 0x9d45e0: fn_009d45e0(c); return true;
    default: return false;
    }
}
