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
__attribute__((noinline)) void fn_009a0000(X86 *RECOMP_CTX c) {
    {   /* 009a0000 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a0005u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9a0000u; recomp_jump(c, 0x9a0005u); return;
}
__attribute__((noinline)) void fn_009a0005(X86 *RECOMP_CTX c) {
    wr32(0xada5fcu, (uint32_t)(c->r[0]));  /* 009a0005 MOV dword ptr [0xada5fc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a000a RET */
}
__attribute__((noinline)) void fn_009a0010(X86 *RECOMP_CTX c) {
    {   /* 009a0010 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a0015u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9a0010u; recomp_jump(c, 0x9a0015u); return;
}
__attribute__((noinline)) void fn_009a0015(X86 *RECOMP_CTX c) {
    wr32(0xada518u, (uint32_t)(c->r[0]));  /* 009a0015 MOV dword ptr [0xada518],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a001a RET */
}
__attribute__((noinline)) void fn_009a0020(X86 *RECOMP_CTX c) {
    {   /* 009a0020 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a0025u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9a0020u; recomp_jump(c, 0x9a0025u); return;
}
__attribute__((noinline)) void fn_009a0025(X86 *RECOMP_CTX c) {
    wr32(0xada408u, (uint32_t)(c->r[0]));  /* 009a0025 MOV dword ptr [0xada408],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a002a RET */
}
__attribute__((noinline)) void fn_009a0030(X86 *RECOMP_CTX c) {
    {   /* 009a0030 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a0035u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9a0030u; recomp_jump(c, 0x9a0035u); return;
}
__attribute__((noinline)) void fn_009a0035(X86 *RECOMP_CTX c) {
    wr32(0xada668u, (uint32_t)(c->r[0]));  /* 009a0035 MOV dword ptr [0xada668],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a003a RET */
}
__attribute__((noinline)) void fn_009a0040(X86 *RECOMP_CTX c) {
    {   /* 009a0040 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a0045u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9a0040u; recomp_jump(c, 0x9a0045u); return;
}
__attribute__((noinline)) void fn_009a0045(X86 *RECOMP_CTX c) {
    wr32(0xada434u, (uint32_t)(c->r[0]));  /* 009a0045 MOV dword ptr [0xada434],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a004a RET */
}
__attribute__((noinline)) void fn_009a0050(X86 *RECOMP_CTX c) {
    {   /* 009a0050 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a0055u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9a0050u; recomp_jump(c, 0x9a0055u); return;
}
__attribute__((noinline)) void fn_009a0055(X86 *RECOMP_CTX c) {
    wr32(0xada43cu, (uint32_t)(c->r[0]));  /* 009a0055 MOV dword ptr [0xada43c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a005a RET */
}
__attribute__((noinline)) void fn_009a0060(X86 *RECOMP_CTX c) {
    {   /* 009a0060 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a0065u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9a0060u; recomp_jump(c, 0x9a0065u); return;
}
__attribute__((noinline)) void fn_009a0065(X86 *RECOMP_CTX c) {
    wr32(0xada674u, (uint32_t)(c->r[0]));  /* 009a0065 MOV dword ptr [0xada674],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a006a RET */
}
__attribute__((noinline)) void fn_009a0070(X86 *RECOMP_CTX c) {
    {   /* 009a0070 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a0075u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9a0070u; recomp_jump(c, 0x9a0075u); return;
}
__attribute__((noinline)) void fn_009a0075(X86 *RECOMP_CTX c) {
    wr32(0xada5dcu, (uint32_t)(c->r[0]));  /* 009a0075 MOV dword ptr [0xada5dc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a007a RET */
}
__attribute__((noinline)) void fn_009a0080(X86 *RECOMP_CTX c) {
    {   /* 009a0080 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a0085u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9a0080u; recomp_jump(c, 0x9a0085u); return;
}
__attribute__((noinline)) void fn_009a0085(X86 *RECOMP_CTX c) {
    wr32(0xada438u, (uint32_t)(c->r[0]));  /* 009a0085 MOV dword ptr [0xada438],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a008a RET */
}
__attribute__((noinline)) void fn_009a0090(X86 *RECOMP_CTX c) {
    {   /* 009a0090 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a0095u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9a0090u; recomp_jump(c, 0x9a0095u); return;
}
__attribute__((noinline)) void fn_009a0095(X86 *RECOMP_CTX c) {
    wr32(0xada65cu, (uint32_t)(c->r[0]));  /* 009a0095 MOV dword ptr [0xada65c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a009a RET */
}
__attribute__((noinline)) void fn_009a00a0(X86 *RECOMP_CTX c) {
    {   /* 009a00a0 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a00a5u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9a00a0u; recomp_jump(c, 0x9a00a5u); return;
}
__attribute__((noinline)) void fn_009a00a5(X86 *RECOMP_CTX c) {
    wr32(0xada410u, (uint32_t)(c->r[0]));  /* 009a00a5 MOV dword ptr [0xada410],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a00aa RET */
}
__attribute__((noinline)) void fn_009a00b0(X86 *RECOMP_CTX c) {
    {   /* 009a00b0 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a00b5u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9a00b0u; recomp_jump(c, 0x9a00b5u); return;
}
__attribute__((noinline)) void fn_009a00b5(X86 *RECOMP_CTX c) {
    wr32(0xada4c4u, (uint32_t)(c->r[0]));  /* 009a00b5 MOV dword ptr [0xada4c4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a00ba RET */
}
__attribute__((noinline)) void fn_009a00c0(X86 *RECOMP_CTX c) {
    {   /* 009a00c0 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a00c5u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9a00c0u; recomp_jump(c, 0x9a00c5u); return;
}
__attribute__((noinline)) void fn_009a00c5(X86 *RECOMP_CTX c) {
    wr32(0xada53cu, (uint32_t)(c->r[0]));  /* 009a00c5 MOV dword ptr [0xada53c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a00ca RET */
}
__attribute__((noinline)) void fn_009a00d0(X86 *RECOMP_CTX c) {
    {   /* 009a00d0 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a00d5u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9a00d0u; recomp_jump(c, 0x9a00d5u); return;
}
__attribute__((noinline)) void fn_009a00d5(X86 *RECOMP_CTX c) {
    wr32(0xada538u, (uint32_t)(c->r[0]));  /* 009a00d5 MOV dword ptr [0xada538],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a00da RET */
}
__attribute__((noinline)) void fn_009a00e0(X86 *RECOMP_CTX c) {
    {   /* 009a00e0 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a00e5u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9a00e0u; recomp_jump(c, 0x9a00e5u); return;
}
__attribute__((noinline)) void fn_009a00e5(X86 *RECOMP_CTX c) {
    wr32(0xada5d8u, (uint32_t)(c->r[0]));  /* 009a00e5 MOV dword ptr [0xada5d8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a00ea RET */
}
__attribute__((noinline)) void fn_009a00f0(X86 *RECOMP_CTX c) {
    {   /* 009a00f0 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a00f5u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9a00f0u; recomp_jump(c, 0x9a00f5u); return;
}
__attribute__((noinline)) void fn_009a00f5(X86 *RECOMP_CTX c) {
    wr32(0xada52cu, (uint32_t)(c->r[0]));  /* 009a00f5 MOV dword ptr [0xada52c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a00fa RET */
}
__attribute__((noinline)) void fn_009a0100(X86 *RECOMP_CTX c) {
    {   /* 009a0100 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a0105u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9a0100u; recomp_jump(c, 0x9a0105u); return;
}
__attribute__((noinline)) void fn_009a0105(X86 *RECOMP_CTX c) {
    wr32(0xada440u, (uint32_t)(c->r[0]));  /* 009a0105 MOV dword ptr [0xada440],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a010a RET */
}
__attribute__((noinline)) void fn_009a0110(X86 *RECOMP_CTX c) {
    {   /* 009a0110 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a0115u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9a0110u; recomp_jump(c, 0x9a0115u); return;
}
__attribute__((noinline)) void fn_009a0115(X86 *RECOMP_CTX c) {
    wr32(0xada5e0u, (uint32_t)(c->r[0]));  /* 009a0115 MOV dword ptr [0xada5e0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a011a RET */
}
__attribute__((noinline)) void fn_009a0120(X86 *RECOMP_CTX c) {
    c->r[1] = 0xada620u;  /* 009a0120 MOV ECX,0xada620 */
    c->eip = 0x9a0125u; recomp_jump(c, 0x6f0c20u); return;  /* 009a0125 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009a0130(X86 *RECOMP_CTX c) {
    {   /* 009a0130 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a0132 PUSH 0x9fddb0 */
        uint32_t v_ = 0x9fddb0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xada5b8u;  /* 009a0137 MOV ECX,0xada5b8 */
    {   /* 009a013c CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a0141u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a013cu; recomp_jump(c, 0x9a0141u); return;
}
__attribute__((noinline)) void fn_009a0141(X86 *RECOMP_CTX c) {
    {   /* 009a0141 PUSH 0x9dfed0 */
        uint32_t v_ = 0x9dfed0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a0146 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a014bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a0146u; recomp_jump(c, 0x9a014bu); return;
}
__attribute__((noinline)) void fn_009a014b(X86 *RECOMP_CTX c) {
    {   /* 009a014b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a014c RET */
}
__attribute__((noinline)) void fn_009a0150(X86 *RECOMP_CTX c) {
    {   /* 009a0150 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a0152 PUSH 0x9fddcc */
        uint32_t v_ = 0x9fddccu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xada500u;  /* 009a0157 MOV ECX,0xada500 */
    {   /* 009a015c CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a0161u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a015cu; recomp_jump(c, 0x9a0161u); return;
}
__attribute__((noinline)) void fn_009a0161(X86 *RECOMP_CTX c) {
    {   /* 009a0161 PUSH 0x9dfee0 */
        uint32_t v_ = 0x9dfee0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a0166 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a016bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a0166u; recomp_jump(c, 0x9a016bu); return;
}
__attribute__((noinline)) void fn_009a016b(X86 *RECOMP_CTX c) {
    {   /* 009a016b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a016c RET */
}
__attribute__((noinline)) void fn_009a0170(X86 *RECOMP_CTX c) {
    {   /* 009a0170 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a0172 PUSH 0x9fdde8 */
        uint32_t v_ = 0x9fdde8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xada4f8u;  /* 009a0177 MOV ECX,0xada4f8 */
    {   /* 009a017c CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a0181u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a017cu; recomp_jump(c, 0x9a0181u); return;
}
__attribute__((noinline)) void fn_009a0181(X86 *RECOMP_CTX c) {
    {   /* 009a0181 PUSH 0x9dfef0 */
        uint32_t v_ = 0x9dfef0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a0186 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a018bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a0186u; recomp_jump(c, 0x9a018bu); return;
}
__attribute__((noinline)) void fn_009a018b(X86 *RECOMP_CTX c) {
    {   /* 009a018b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a018c RET */
}
__attribute__((noinline)) void fn_009a0190(X86 *RECOMP_CTX c) {
    {   /* 009a0190 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a0192 PUSH 0x9fde04 */
        uint32_t v_ = 0x9fde04u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xada494u;  /* 009a0197 MOV ECX,0xada494 */
    {   /* 009a019c CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a01a1u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a019cu; recomp_jump(c, 0x9a01a1u); return;
}
__attribute__((noinline)) void fn_009a01a1(X86 *RECOMP_CTX c) {
    {   /* 009a01a1 PUSH 0x9dff00 */
        uint32_t v_ = 0x9dff00u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a01a6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a01abu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a01a6u; recomp_jump(c, 0x9a01abu); return;
}
__attribute__((noinline)) void fn_009a01ab(X86 *RECOMP_CTX c) {
    {   /* 009a01ab POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a01ac RET */
}
__attribute__((noinline)) void fn_009a01b0(X86 *RECOMP_CTX c) {
    {   /* 009a01b0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a01b2 PUSH 0x9fde20 */
        uint32_t v_ = 0x9fde20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xada3a0u;  /* 009a01b7 MOV ECX,0xada3a0 */
    {   /* 009a01bc CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a01c1u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a01bcu; recomp_jump(c, 0x9a01c1u); return;
}
__attribute__((noinline)) void fn_009a01c1(X86 *RECOMP_CTX c) {
    {   /* 009a01c1 PUSH 0x9dff10 */
        uint32_t v_ = 0x9dff10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a01c6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a01cbu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a01c6u; recomp_jump(c, 0x9a01cbu); return;
}
__attribute__((noinline)) void fn_009a01cb(X86 *RECOMP_CTX c) {
    {   /* 009a01cb POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a01cc RET */
}
__attribute__((noinline)) void fn_009a01d0(X86 *RECOMP_CTX c) {
    {   /* 009a01d0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a01d2 PUSH 0x9fde3c */
        uint32_t v_ = 0x9fde3cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xada4d0u;  /* 009a01d7 MOV ECX,0xada4d0 */
    {   /* 009a01dc CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a01e1u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a01dcu; recomp_jump(c, 0x9a01e1u); return;
}
__attribute__((noinline)) void fn_009a01e1(X86 *RECOMP_CTX c) {
    {   /* 009a01e1 PUSH 0x9dff20 */
        uint32_t v_ = 0x9dff20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a01e6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a01ebu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a01e6u; recomp_jump(c, 0x9a01ebu); return;
}
__attribute__((noinline)) void fn_009a01eb(X86 *RECOMP_CTX c) {
    {   /* 009a01eb POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a01ec RET */
}
__attribute__((noinline)) void fn_009a01f0(X86 *RECOMP_CTX c) {
    {   /* 009a01f0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a01f2 PUSH 0x9fde58 */
        uint32_t v_ = 0x9fde58u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xada4e8u;  /* 009a01f7 MOV ECX,0xada4e8 */
    {   /* 009a01fc CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a0201u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a01fcu; recomp_jump(c, 0x9a0201u); return;
}
__attribute__((noinline)) void fn_009a0201(X86 *RECOMP_CTX c) {
    {   /* 009a0201 PUSH 0x9dff30 */
        uint32_t v_ = 0x9dff30u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a0206 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a020bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a0206u; recomp_jump(c, 0x9a020bu); return;
}
__attribute__((noinline)) void fn_009a020b(X86 *RECOMP_CTX c) {
    {   /* 009a020b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a020c RET */
}
__attribute__((noinline)) void fn_009a0210(X86 *RECOMP_CTX c) {
    {   /* 009a0210 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a0212 PUSH 0x9fde74 */
        uint32_t v_ = 0x9fde74u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xada600u;  /* 009a0217 MOV ECX,0xada600 */
    {   /* 009a021c CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a0221u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a021cu; recomp_jump(c, 0x9a0221u); return;
}
__attribute__((noinline)) void fn_009a0221(X86 *RECOMP_CTX c) {
    {   /* 009a0221 PUSH 0x9dff40 */
        uint32_t v_ = 0x9dff40u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a0226 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a022bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a0226u; recomp_jump(c, 0x9a022bu); return;
}
__attribute__((noinline)) void fn_009a022b(X86 *RECOMP_CTX c) {
    {   /* 009a022b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a022c RET */
}
__attribute__((noinline)) void fn_009a0230(X86 *RECOMP_CTX c) {
    {   /* 009a0230 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a0232 PUSH 0x9fde90 */
        uint32_t v_ = 0x9fde90u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xada610u;  /* 009a0237 MOV ECX,0xada610 */
    {   /* 009a023c CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a0241u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a023cu; recomp_jump(c, 0x9a0241u); return;
}
__attribute__((noinline)) void fn_009a0241(X86 *RECOMP_CTX c) {
    {   /* 009a0241 PUSH 0x9dff50 */
        uint32_t v_ = 0x9dff50u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a0246 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a024bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a0246u; recomp_jump(c, 0x9a024bu); return;
}
__attribute__((noinline)) void fn_009a024b(X86 *RECOMP_CTX c) {
    {   /* 009a024b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a024c RET */
}
__attribute__((noinline)) void fn_009a0250(X86 *RECOMP_CTX c) {
    {   /* 009a0250 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a0252 PUSH 0x9fdeac */
        uint32_t v_ = 0x9fdeacu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xada578u;  /* 009a0257 MOV ECX,0xada578 */
    {   /* 009a025c CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a0261u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a025cu; recomp_jump(c, 0x9a0261u); return;
}
__attribute__((noinline)) void fn_009a0261(X86 *RECOMP_CTX c) {
    {   /* 009a0261 PUSH 0x9dff60 */
        uint32_t v_ = 0x9dff60u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a0266 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a026bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a0266u; recomp_jump(c, 0x9a026bu); return;
}
__attribute__((noinline)) void fn_009a026b(X86 *RECOMP_CTX c) {
    {   /* 009a026b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a026c RET */
}
__attribute__((noinline)) void fn_009a0270(X86 *RECOMP_CTX c) {
    {   /* 009a0270 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a0272 PUSH 0x9fdec8 */
        uint32_t v_ = 0x9fdec8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xada634u;  /* 009a0277 MOV ECX,0xada634 */
    {   /* 009a027c CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a0281u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a027cu; recomp_jump(c, 0x9a0281u); return;
}
__attribute__((noinline)) void fn_009a0281(X86 *RECOMP_CTX c) {
    {   /* 009a0281 PUSH 0x9dff70 */
        uint32_t v_ = 0x9dff70u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a0286 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a028bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a0286u; recomp_jump(c, 0x9a028bu); return;
}
__attribute__((noinline)) void fn_009a028b(X86 *RECOMP_CTX c) {
    {   /* 009a028b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a028c RET */
}
__attribute__((noinline)) void fn_009a0290(X86 *RECOMP_CTX c) {
    {   /* 009a0290 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a0292 PUSH 0x9fdee4 */
        uint32_t v_ = 0x9fdee4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xada598u;  /* 009a0297 MOV ECX,0xada598 */
    {   /* 009a029c CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a02a1u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a029cu; recomp_jump(c, 0x9a02a1u); return;
}
__attribute__((noinline)) void fn_009a02a1(X86 *RECOMP_CTX c) {
    {   /* 009a02a1 PUSH 0x9dff80 */
        uint32_t v_ = 0x9dff80u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a02a6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a02abu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a02a6u; recomp_jump(c, 0x9a02abu); return;
}
__attribute__((noinline)) void fn_009a02ab(X86 *RECOMP_CTX c) {
    {   /* 009a02ab POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a02ac RET */
}
__attribute__((noinline)) void fn_009a02b0(X86 *RECOMP_CTX c) {
    {   /* 009a02b0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a02b2 PUSH 0x9fdf00 */
        uint32_t v_ = 0x9fdf00u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xada414u;  /* 009a02b7 MOV ECX,0xada414 */
    {   /* 009a02bc CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a02c1u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a02bcu; recomp_jump(c, 0x9a02c1u); return;
}
__attribute__((noinline)) void fn_009a02c1(X86 *RECOMP_CTX c) {
    {   /* 009a02c1 PUSH 0x9dff90 */
        uint32_t v_ = 0x9dff90u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a02c6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a02cbu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a02c6u; recomp_jump(c, 0x9a02cbu); return;
}
__attribute__((noinline)) void fn_009a02cb(X86 *RECOMP_CTX c) {
    {   /* 009a02cb POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a02cc RET */
}
__attribute__((noinline)) void fn_009a02d0(X86 *RECOMP_CTX c) {
    {   /* 009a02d0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a02d2 PUSH 0x9fdf1c */
        uint32_t v_ = 0x9fdf1cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xada4c8u;  /* 009a02d7 MOV ECX,0xada4c8 */
    {   /* 009a02dc CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a02e1u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a02dcu; recomp_jump(c, 0x9a02e1u); return;
}
__attribute__((noinline)) void fn_009a02e1(X86 *RECOMP_CTX c) {
    {   /* 009a02e1 PUSH 0x9dffa0 */
        uint32_t v_ = 0x9dffa0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a02e6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a02ebu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a02e6u; recomp_jump(c, 0x9a02ebu); return;
}
__attribute__((noinline)) void fn_009a02eb(X86 *RECOMP_CTX c) {
    {   /* 009a02eb POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a02ec RET */
}
__attribute__((noinline)) void fn_009a02f0(X86 *RECOMP_CTX c) {
    {   /* 009a02f0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a02f2 PUSH 0x9fdf38 */
        uint32_t v_ = 0x9fdf38u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xada580u;  /* 009a02f7 MOV ECX,0xada580 */
    {   /* 009a02fc CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a0301u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a02fcu; recomp_jump(c, 0x9a0301u); return;
}
__attribute__((noinline)) void fn_009a0301(X86 *RECOMP_CTX c) {
    {   /* 009a0301 PUSH 0x9dffb0 */
        uint32_t v_ = 0x9dffb0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a0306 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a030bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a0306u; recomp_jump(c, 0x9a030bu); return;
}
__attribute__((noinline)) void fn_009a030b(X86 *RECOMP_CTX c) {
    {   /* 009a030b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a030c RET */
}
__attribute__((noinline)) void fn_009a0310(X86 *RECOMP_CTX c) {
    {   /* 009a0310 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a0312 PUSH 0x9fdf54 */
        uint32_t v_ = 0x9fdf54u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xada5d0u;  /* 009a0317 MOV ECX,0xada5d0 */
    {   /* 009a031c CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a0321u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a031cu; recomp_jump(c, 0x9a0321u); return;
}
__attribute__((noinline)) void fn_009a0321(X86 *RECOMP_CTX c) {
    {   /* 009a0321 PUSH 0x9dffc0 */
        uint32_t v_ = 0x9dffc0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a0326 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a032bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a0326u; recomp_jump(c, 0x9a032bu); return;
}
__attribute__((noinline)) void fn_009a032b(X86 *RECOMP_CTX c) {
    {   /* 009a032b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a032c RET */
}
__attribute__((noinline)) void fn_009a0330(X86 *RECOMP_CTX c) {
    {   /* 009a0330 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a0332 PUSH 0x9fdf70 */
        uint32_t v_ = 0x9fdf70u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xada41cu;  /* 009a0337 MOV ECX,0xada41c */
    {   /* 009a033c CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a0341u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a033cu; recomp_jump(c, 0x9a0341u); return;
}
__attribute__((noinline)) void fn_009a0341(X86 *RECOMP_CTX c) {
    {   /* 009a0341 PUSH 0x9dffd0 */
        uint32_t v_ = 0x9dffd0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a0346 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a034bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a0346u; recomp_jump(c, 0x9a034bu); return;
}
__attribute__((noinline)) void fn_009a034b(X86 *RECOMP_CTX c) {
    {   /* 009a034b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a034c RET */
}
__attribute__((noinline)) void fn_009a0350(X86 *RECOMP_CTX c) {
    {   /* 009a0350 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a0352 PUSH 0x9fdf8c */
        uint32_t v_ = 0x9fdf8cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xada524u;  /* 009a0357 MOV ECX,0xada524 */
    {   /* 009a035c CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a0361u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a035cu; recomp_jump(c, 0x9a0361u); return;
}
__attribute__((noinline)) void fn_009a0361(X86 *RECOMP_CTX c) {
    {   /* 009a0361 PUSH 0x9dffe0 */
        uint32_t v_ = 0x9dffe0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a0366 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a036bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a0366u; recomp_jump(c, 0x9a036bu); return;
}
__attribute__((noinline)) void fn_009a036b(X86 *RECOMP_CTX c) {
    {   /* 009a036b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a036c RET */
}
__attribute__((noinline)) void fn_009a0370(X86 *RECOMP_CTX c) {
    {   /* 009a0370 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a0372 PUSH 0x9fdfa8 */
        uint32_t v_ = 0x9fdfa8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xada608u;  /* 009a0377 MOV ECX,0xada608 */
    {   /* 009a037c CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a0381u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a037cu; recomp_jump(c, 0x9a0381u); return;
}
__attribute__((noinline)) void fn_009a0381(X86 *RECOMP_CTX c) {
    {   /* 009a0381 PUSH 0x9dfff0 */
        uint32_t v_ = 0x9dfff0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a0386 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a038bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a0386u; recomp_jump(c, 0x9a038bu); return;
}
__attribute__((noinline)) void fn_009a038b(X86 *RECOMP_CTX c) {
    {   /* 009a038b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a038c RET */
}
__attribute__((noinline)) void fn_009a0390(X86 *RECOMP_CTX c) {
    {   /* 009a0390 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a0392 PUSH 0x9fdfc4 */
        uint32_t v_ = 0x9fdfc4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xada508u;  /* 009a0397 MOV ECX,0xada508 */
    {   /* 009a039c CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a03a1u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a039cu; recomp_jump(c, 0x9a03a1u); return;
}
__attribute__((noinline)) void fn_009a03a1(X86 *RECOMP_CTX c) {
    {   /* 009a03a1 PUSH 0x9e0000 */
        uint32_t v_ = 0x9e0000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a03a6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a03abu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a03a6u; recomp_jump(c, 0x9a03abu); return;
}
__attribute__((noinline)) void fn_009a03ab(X86 *RECOMP_CTX c) {
    {   /* 009a03ab POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a03ac RET */
}
__attribute__((noinline)) void fn_009a03b0(X86 *RECOMP_CTX c) {
    {   /* 009a03b0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a03b2 PUSH 0x9fdfe0 */
        uint32_t v_ = 0x9fdfe0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xada5f4u;  /* 009a03b7 MOV ECX,0xada5f4 */
    {   /* 009a03bc CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a03c1u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a03bcu; recomp_jump(c, 0x9a03c1u); return;
}
__attribute__((noinline)) void fn_009a03c1(X86 *RECOMP_CTX c) {
    {   /* 009a03c1 PUSH 0x9e0010 */
        uint32_t v_ = 0x9e0010u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a03c6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a03cbu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a03c6u; recomp_jump(c, 0x9a03cbu); return;
}
__attribute__((noinline)) void fn_009a03cb(X86 *RECOMP_CTX c) {
    {   /* 009a03cb POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a03cc RET */
}
__attribute__((noinline)) void fn_009a03d0(X86 *RECOMP_CTX c) {
    {   /* 009a03d0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a03d2 PUSH 0x9fdffc */
        uint32_t v_ = 0x9fdffcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xada510u;  /* 009a03d7 MOV ECX,0xada510 */
    {   /* 009a03dc CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a03e1u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a03dcu; recomp_jump(c, 0x9a03e1u); return;
}
__attribute__((noinline)) void fn_009a03e1(X86 *RECOMP_CTX c) {
    {   /* 009a03e1 PUSH 0x9e0020 */
        uint32_t v_ = 0x9e0020u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a03e6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a03ebu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a03e6u; recomp_jump(c, 0x9a03ebu); return;
}
__attribute__((noinline)) void fn_009a03eb(X86 *RECOMP_CTX c) {
    {   /* 009a03eb POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a03ec RET */
}
__attribute__((noinline)) void fn_009a03f0(X86 *RECOMP_CTX c) {
    {   /* 009a03f0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a03f2 PUSH 0x9fe018 */
        uint32_t v_ = 0x9fe018u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xada458u;  /* 009a03f7 MOV ECX,0xada458 */
    {   /* 009a03fc CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a0401u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a03fcu; recomp_jump(c, 0x9a0401u); return;
}
__attribute__((noinline)) void fn_009a0401(X86 *RECOMP_CTX c) {
    {   /* 009a0401 PUSH 0x9e0030 */
        uint32_t v_ = 0x9e0030u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a0406 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a040bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a0406u; recomp_jump(c, 0x9a040bu); return;
}
__attribute__((noinline)) void fn_009a040b(X86 *RECOMP_CTX c) {
    {   /* 009a040b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a040c RET */
}
__attribute__((noinline)) void fn_009a0410(X86 *RECOMP_CTX c) {
    {   /* 009a0410 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a0412 PUSH 0x9fe034 */
        uint32_t v_ = 0x9fe034u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xada3c0u;  /* 009a0417 MOV ECX,0xada3c0 */
    {   /* 009a041c CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a0421u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a041cu; recomp_jump(c, 0x9a0421u); return;
}
__attribute__((noinline)) void fn_009a0421(X86 *RECOMP_CTX c) {
    {   /* 009a0421 PUSH 0x9e0040 */
        uint32_t v_ = 0x9e0040u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a0426 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a042bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a0426u; recomp_jump(c, 0x9a042bu); return;
}
__attribute__((noinline)) void fn_009a042b(X86 *RECOMP_CTX c) {
    {   /* 009a042b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a042c RET */
}
__attribute__((noinline)) void fn_009a0430(X86 *RECOMP_CTX c) {
    {   /* 009a0430 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a0432 PUSH 0x9fe050 */
        uint32_t v_ = 0x9fe050u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xada5a0u;  /* 009a0437 MOV ECX,0xada5a0 */
    {   /* 009a043c CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a0441u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a043cu; recomp_jump(c, 0x9a0441u); return;
}
__attribute__((noinline)) void fn_009a0441(X86 *RECOMP_CTX c) {
    {   /* 009a0441 PUSH 0x9e0050 */
        uint32_t v_ = 0x9e0050u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a0446 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a044bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a0446u; recomp_jump(c, 0x9a044bu); return;
}
__attribute__((noinline)) void fn_009a044b(X86 *RECOMP_CTX c) {
    {   /* 009a044b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a044c RET */
}
__attribute__((noinline)) void fn_009a0450(X86 *RECOMP_CTX c) {
    {   /* 009a0450 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a0452 PUSH 0x9fe06c */
        uint32_t v_ = 0x9fe06cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xada3a8u;  /* 009a0457 MOV ECX,0xada3a8 */
    {   /* 009a045c CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a0461u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a045cu; recomp_jump(c, 0x9a0461u); return;
}
__attribute__((noinline)) void fn_009a0461(X86 *RECOMP_CTX c) {
    {   /* 009a0461 PUSH 0x9e0060 */
        uint32_t v_ = 0x9e0060u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a0466 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a046bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a0466u; recomp_jump(c, 0x9a046bu); return;
}
__attribute__((noinline)) void fn_009a046b(X86 *RECOMP_CTX c) {
    {   /* 009a046b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a046c RET */
}
__attribute__((noinline)) void fn_009a0470(X86 *RECOMP_CTX c) {
    {   /* 009a0470 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a0472 PUSH 0x9fe088 */
        uint32_t v_ = 0x9fe088u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xada568u;  /* 009a0477 MOV ECX,0xada568 */
    {   /* 009a047c CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a0481u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a047cu; recomp_jump(c, 0x9a0481u); return;
}
__attribute__((noinline)) void fn_009a0481(X86 *RECOMP_CTX c) {
    {   /* 009a0481 PUSH 0x9e0070 */
        uint32_t v_ = 0x9e0070u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a0486 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a048bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a0486u; recomp_jump(c, 0x9a048bu); return;
}
__attribute__((noinline)) void fn_009a048b(X86 *RECOMP_CTX c) {
    {   /* 009a048b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a048c RET */
}
__attribute__((noinline)) void fn_009a0490(X86 *RECOMP_CTX c) {
    {   /* 009a0490 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a0492 PUSH 0x9fe0a4 */
        uint32_t v_ = 0x9fe0a4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xada63cu;  /* 009a0497 MOV ECX,0xada63c */
    {   /* 009a049c CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a04a1u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a049cu; recomp_jump(c, 0x9a04a1u); return;
}
__attribute__((noinline)) void fn_009a04a1(X86 *RECOMP_CTX c) {
    {   /* 009a04a1 PUSH 0x9e0080 */
        uint32_t v_ = 0x9e0080u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a04a6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a04abu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a04a6u; recomp_jump(c, 0x9a04abu); return;
}
__attribute__((noinline)) void fn_009a04ab(X86 *RECOMP_CTX c) {
    {   /* 009a04ab POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a04ac RET */
}
__attribute__((noinline)) void fn_009a04b0(X86 *RECOMP_CTX c) {
    {   /* 009a04b0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a04b2 PUSH 0x9fe0c0 */
        uint32_t v_ = 0x9fe0c0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xada624u;  /* 009a04b7 MOV ECX,0xada624 */
    {   /* 009a04bc CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a04c1u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a04bcu; recomp_jump(c, 0x9a04c1u); return;
}
__attribute__((noinline)) void fn_009a04c1(X86 *RECOMP_CTX c) {
    {   /* 009a04c1 PUSH 0x9e0090 */
        uint32_t v_ = 0x9e0090u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a04c6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a04cbu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a04c6u; recomp_jump(c, 0x9a04cbu); return;
}
__attribute__((noinline)) void fn_009a04cb(X86 *RECOMP_CTX c) {
    {   /* 009a04cb POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a04cc RET */
}
__attribute__((noinline)) void fn_009a04d0(X86 *RECOMP_CTX c) {
    {   /* 009a04d0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a04d2 PUSH 0x9fe0dc */
        uint32_t v_ = 0x9fe0dcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xada49cu;  /* 009a04d7 MOV ECX,0xada49c */
    {   /* 009a04dc CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a04e1u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a04dcu; recomp_jump(c, 0x9a04e1u); return;
}
__attribute__((noinline)) void fn_009a04e1(X86 *RECOMP_CTX c) {
    {   /* 009a04e1 PUSH 0x9e00a0 */
        uint32_t v_ = 0x9e00a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a04e6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a04ebu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a04e6u; recomp_jump(c, 0x9a04ebu); return;
}
__attribute__((noinline)) void fn_009a04eb(X86 *RECOMP_CTX c) {
    {   /* 009a04eb POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a04ec RET */
}
__attribute__((noinline)) void fn_009a04f0(X86 *RECOMP_CTX c) {
    {   /* 009a04f0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a04f2 PUSH 0x9fe0f8 */
        uint32_t v_ = 0x9fe0f8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xada588u;  /* 009a04f7 MOV ECX,0xada588 */
    {   /* 009a04fc CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a0501u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a04fcu; recomp_jump(c, 0x9a0501u); return;
}
__attribute__((noinline)) void fn_009a0501(X86 *RECOMP_CTX c) {
    {   /* 009a0501 PUSH 0x9e00b0 */
        uint32_t v_ = 0x9e00b0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a0506 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a050bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a0506u; recomp_jump(c, 0x9a050bu); return;
}
__attribute__((noinline)) void fn_009a050b(X86 *RECOMP_CTX c) {
    {   /* 009a050b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a050c RET */
}
__attribute__((noinline)) void fn_009a0510(X86 *RECOMP_CTX c) {
    {   /* 009a0510 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a0512 PUSH 0x9fe114 */
        uint32_t v_ = 0x9fe114u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xada3c8u;  /* 009a0517 MOV ECX,0xada3c8 */
    {   /* 009a051c CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a0521u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a051cu; recomp_jump(c, 0x9a0521u); return;
}
__attribute__((noinline)) void fn_009a0521(X86 *RECOMP_CTX c) {
    {   /* 009a0521 PUSH 0x9e00c0 */
        uint32_t v_ = 0x9e00c0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a0526 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a052bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a0526u; recomp_jump(c, 0x9a052bu); return;
}
__attribute__((noinline)) void fn_009a052b(X86 *RECOMP_CTX c) {
    {   /* 009a052b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a052c RET */
}
__attribute__((noinline)) void fn_009a0530(X86 *RECOMP_CTX c) {
    {   /* 009a0530 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a0532 PUSH 0x9fe130 */
        uint32_t v_ = 0x9fe130u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xada484u;  /* 009a0537 MOV ECX,0xada484 */
    {   /* 009a053c CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a0541u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a053cu; recomp_jump(c, 0x9a0541u); return;
}
__attribute__((noinline)) void fn_009a0541(X86 *RECOMP_CTX c) {
    {   /* 009a0541 PUSH 0x9e00d0 */
        uint32_t v_ = 0x9e00d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a0546 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a054bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a0546u; recomp_jump(c, 0x9a054bu); return;
}
__attribute__((noinline)) void fn_009a054b(X86 *RECOMP_CTX c) {
    {   /* 009a054b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a054c RET */
}
__attribute__((noinline)) void fn_009a0550(X86 *RECOMP_CTX c) {
    {   /* 009a0550 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a0552 PUSH 0x9fe14c */
        uint32_t v_ = 0x9fe14cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xada5a8u;  /* 009a0557 MOV ECX,0xada5a8 */
    {   /* 009a055c CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a0561u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a055cu; recomp_jump(c, 0x9a0561u); return;
}
__attribute__((noinline)) void fn_009a0561(X86 *RECOMP_CTX c) {
    {   /* 009a0561 PUSH 0x9e00e0 */
        uint32_t v_ = 0x9e00e0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a0566 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a056bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a0566u; recomp_jump(c, 0x9a056bu); return;
}
__attribute__((noinline)) void fn_009a056b(X86 *RECOMP_CTX c) {
    {   /* 009a056b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a056c RET */
}
__attribute__((noinline)) void fn_009a0570(X86 *RECOMP_CTX c) {
    {   /* 009a0570 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a0572 PUSH 0x9fe168 */
        uint32_t v_ = 0x9fe168u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xada3f8u;  /* 009a0577 MOV ECX,0xada3f8 */
    {   /* 009a057c CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a0581u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a057cu; recomp_jump(c, 0x9a0581u); return;
}
__attribute__((noinline)) void fn_009a0581(X86 *RECOMP_CTX c) {
    {   /* 009a0581 PUSH 0x9e00f0 */
        uint32_t v_ = 0x9e00f0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a0586 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a058bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a0586u; recomp_jump(c, 0x9a058bu); return;
}
__attribute__((noinline)) void fn_009a058b(X86 *RECOMP_CTX c) {
    {   /* 009a058b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a058c RET */
}
__attribute__((noinline)) void fn_009a0590(X86 *RECOMP_CTX c) {
    {   /* 009a0590 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a0592 PUSH 0x9fe184 */
        uint32_t v_ = 0x9fe184u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xada4bcu;  /* 009a0597 MOV ECX,0xada4bc */
    {   /* 009a059c CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a05a1u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a059cu; recomp_jump(c, 0x9a05a1u); return;
}
__attribute__((noinline)) void fn_009a05a1(X86 *RECOMP_CTX c) {
    {   /* 009a05a1 PUSH 0x9e0100 */
        uint32_t v_ = 0x9e0100u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a05a6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a05abu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a05a6u; recomp_jump(c, 0x9a05abu); return;
}
__attribute__((noinline)) void fn_009a05ab(X86 *RECOMP_CTX c) {
    {   /* 009a05ab POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a05ac RET */
}
__attribute__((noinline)) void fn_009a05b0(X86 *RECOMP_CTX c) {
    {   /* 009a05b0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a05b2 PUSH 0x9fe1a0 */
        uint32_t v_ = 0x9fe1a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xada590u;  /* 009a05b7 MOV ECX,0xada590 */
    {   /* 009a05bc CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a05c1u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a05bcu; recomp_jump(c, 0x9a05c1u); return;
}
__attribute__((noinline)) void fn_009a05c1(X86 *RECOMP_CTX c) {
    {   /* 009a05c1 PUSH 0x9e0110 */
        uint32_t v_ = 0x9e0110u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a05c6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a05cbu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a05c6u; recomp_jump(c, 0x9a05cbu); return;
}
__attribute__((noinline)) void fn_009a05cb(X86 *RECOMP_CTX c) {
    {   /* 009a05cb POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a05cc RET */
}
__attribute__((noinline)) void fn_009a05d0(X86 *RECOMP_CTX c) {
    {   /* 009a05d0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a05d2 PUSH 0x9fe1bc */
        uint32_t v_ = 0x9fe1bcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xada3f0u;  /* 009a05d7 MOV ECX,0xada3f0 */
    {   /* 009a05dc CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a05e1u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a05dcu; recomp_jump(c, 0x9a05e1u); return;
}
__attribute__((noinline)) void fn_009a05e1(X86 *RECOMP_CTX c) {
    {   /* 009a05e1 PUSH 0x9e0120 */
        uint32_t v_ = 0x9e0120u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a05e6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a05ebu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a05e6u; recomp_jump(c, 0x9a05ebu); return;
}
__attribute__((noinline)) void fn_009a05eb(X86 *RECOMP_CTX c) {
    {   /* 009a05eb POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a05ec RET */
}
__attribute__((noinline)) void fn_009a05f0(X86 *RECOMP_CTX c) {
    {   /* 009a05f0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a05f2 PUSH 0x9fe1d8 */
        uint32_t v_ = 0x9fe1d8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xada62cu;  /* 009a05f7 MOV ECX,0xada62c */
    {   /* 009a05fc CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a0601u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a05fcu; recomp_jump(c, 0x9a0601u); return;
}
__attribute__((noinline)) void fn_009a0601(X86 *RECOMP_CTX c) {
    {   /* 009a0601 PUSH 0x9e0130 */
        uint32_t v_ = 0x9e0130u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a0606 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a060bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a0606u; recomp_jump(c, 0x9a060bu); return;
}
__attribute__((noinline)) void fn_009a060b(X86 *RECOMP_CTX c) {
    {   /* 009a060b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a060c RET */
}
__attribute__((noinline)) void fn_009a0610(X86 *RECOMP_CTX c) {
    {   /* 009a0610 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a0612 PUSH 0x9fe1f4 */
        uint32_t v_ = 0x9fe1f4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xada5ecu;  /* 009a0617 MOV ECX,0xada5ec */
    {   /* 009a061c CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a0621u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a061cu; recomp_jump(c, 0x9a0621u); return;
}
__attribute__((noinline)) void fn_009a0621(X86 *RECOMP_CTX c) {
    {   /* 009a0621 PUSH 0x9e0140 */
        uint32_t v_ = 0x9e0140u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a0626 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a062bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a0626u; recomp_jump(c, 0x9a062bu); return;
}
__attribute__((noinline)) void fn_009a062b(X86 *RECOMP_CTX c) {
    {   /* 009a062b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a062c RET */
}
__attribute__((noinline)) void fn_009a0630(X86 *RECOMP_CTX c) {
    {   /* 009a0630 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a0632 PUSH 0x9fe210 */
        uint32_t v_ = 0x9fe210u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xada450u;  /* 009a0637 MOV ECX,0xada450 */
    {   /* 009a063c CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a0641u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a063cu; recomp_jump(c, 0x9a0641u); return;
}
__attribute__((noinline)) void fn_009a0641(X86 *RECOMP_CTX c) {
    {   /* 009a0641 PUSH 0x9e0150 */
        uint32_t v_ = 0x9e0150u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a0646 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a064bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a0646u; recomp_jump(c, 0x9a064bu); return;
}
__attribute__((noinline)) void fn_009a064b(X86 *RECOMP_CTX c) {
    {   /* 009a064b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a064c RET */
}
__attribute__((noinline)) void fn_009a0650(X86 *RECOMP_CTX c) {
    {   /* 009a0650 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a0652 PUSH 0x9fe22c */
        uint32_t v_ = 0x9fe22cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xada4d8u;  /* 009a0657 MOV ECX,0xada4d8 */
    {   /* 009a065c CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a0661u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a065cu; recomp_jump(c, 0x9a0661u); return;
}
__attribute__((noinline)) void fn_009a0661(X86 *RECOMP_CTX c) {
    {   /* 009a0661 PUSH 0x9e0160 */
        uint32_t v_ = 0x9e0160u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a0666 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a066bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a0666u; recomp_jump(c, 0x9a066bu); return;
}
__attribute__((noinline)) void fn_009a066b(X86 *RECOMP_CTX c) {
    {   /* 009a066b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a066c RET */
}
__attribute__((noinline)) void fn_009a0670(X86 *RECOMP_CTX c) {
    {   /* 009a0670 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a0672 PUSH 0x9fe248 */
        uint32_t v_ = 0x9fe248u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xada654u;  /* 009a0677 MOV ECX,0xada654 */
    {   /* 009a067c CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a0681u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a067cu; recomp_jump(c, 0x9a0681u); return;
}
__attribute__((noinline)) void fn_009a0681(X86 *RECOMP_CTX c) {
    {   /* 009a0681 PUSH 0x9e0170 */
        uint32_t v_ = 0x9e0170u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a0686 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a068bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a0686u; recomp_jump(c, 0x9a068bu); return;
}
__attribute__((noinline)) void fn_009a068b(X86 *RECOMP_CTX c) {
    {   /* 009a068b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a068c RET */
}
__attribute__((noinline)) void fn_009a0690(X86 *RECOMP_CTX c) {
    {   /* 009a0690 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a0692 PUSH 0x9fe264 */
        uint32_t v_ = 0x9fe264u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xada530u;  /* 009a0697 MOV ECX,0xada530 */
    {   /* 009a069c CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a06a1u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a069cu; recomp_jump(c, 0x9a06a1u); return;
}
__attribute__((noinline)) void fn_009a06a1(X86 *RECOMP_CTX c) {
    {   /* 009a06a1 PUSH 0x9e0180 */
        uint32_t v_ = 0x9e0180u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a06a6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a06abu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a06a6u; recomp_jump(c, 0x9a06abu); return;
}
__attribute__((noinline)) void fn_009a06ab(X86 *RECOMP_CTX c) {
    {   /* 009a06ab POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a06ac RET */
}
__attribute__((noinline)) void fn_009a06b0(X86 *RECOMP_CTX c) {
    {   /* 009a06b0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a06b2 PUSH 0x9fe280 */
        uint32_t v_ = 0x9fe280u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xada42cu;  /* 009a06b7 MOV ECX,0xada42c */
    {   /* 009a06bc CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a06c1u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a06bcu; recomp_jump(c, 0x9a06c1u); return;
}
__attribute__((noinline)) void fn_009a06c1(X86 *RECOMP_CTX c) {
    {   /* 009a06c1 PUSH 0x9e0190 */
        uint32_t v_ = 0x9e0190u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a06c6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a06cbu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a06c6u; recomp_jump(c, 0x9a06cbu); return;
}
__attribute__((noinline)) void fn_009a06cb(X86 *RECOMP_CTX c) {
    {   /* 009a06cb POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a06cc RET */
}
__attribute__((noinline)) void fn_009a06d0(X86 *RECOMP_CTX c) {
    {   /* 009a06d0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a06d2 PUSH 0x9fe29c */
        uint32_t v_ = 0x9fe29cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xada5b0u;  /* 009a06d7 MOV ECX,0xada5b0 */
    {   /* 009a06dc CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a06e1u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a06dcu; recomp_jump(c, 0x9a06e1u); return;
}
__attribute__((noinline)) void fn_009a06e1(X86 *RECOMP_CTX c) {
    {   /* 009a06e1 PUSH 0x9e01a0 */
        uint32_t v_ = 0x9e01a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a06e6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a06ebu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a06e6u; recomp_jump(c, 0x9a06ebu); return;
}
__attribute__((noinline)) void fn_009a06eb(X86 *RECOMP_CTX c) {
    {   /* 009a06eb POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a06ec RET */
}
__attribute__((noinline)) void fn_009a06f0(X86 *RECOMP_CTX c) {
    {   /* 009a06f0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a06f2 PUSH 0x9fe2b8 */
        uint32_t v_ = 0x9fe2b8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xada3d8u;  /* 009a06f7 MOV ECX,0xada3d8 */
    {   /* 009a06fc CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a0701u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a06fcu; recomp_jump(c, 0x9a0701u); return;
}
__attribute__((noinline)) void fn_009a0701(X86 *RECOMP_CTX c) {
    {   /* 009a0701 PUSH 0x9e01b0 */
        uint32_t v_ = 0x9e01b0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a0706 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a070bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a0706u; recomp_jump(c, 0x9a070bu); return;
}
__attribute__((noinline)) void fn_009a070b(X86 *RECOMP_CTX c) {
    {   /* 009a070b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a070c RET */
}
__attribute__((noinline)) void fn_009a0710(X86 *RECOMP_CTX c) {
    {   /* 009a0710 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a0712 PUSH 0x9fe2d4 */
        uint32_t v_ = 0x9fe2d4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xada3b0u;  /* 009a0717 MOV ECX,0xada3b0 */
    {   /* 009a071c CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a0721u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a071cu; recomp_jump(c, 0x9a0721u); return;
}
__attribute__((noinline)) void fn_009a0721(X86 *RECOMP_CTX c) {
    {   /* 009a0721 PUSH 0x9e01c0 */
        uint32_t v_ = 0x9e01c0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a0726 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a072bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a0726u; recomp_jump(c, 0x9a072bu); return;
}
__attribute__((noinline)) void fn_009a072b(X86 *RECOMP_CTX c) {
    {   /* 009a072b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a072c RET */
}
__attribute__((noinline)) void fn_009a0730(X86 *RECOMP_CTX c) {
    {   /* 009a0730 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a0732 PUSH 0x9fe2f0 */
        uint32_t v_ = 0x9fe2f0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xada5c8u;  /* 009a0737 MOV ECX,0xada5c8 */
    {   /* 009a073c CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a0741u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a073cu; recomp_jump(c, 0x9a0741u); return;
}
__attribute__((noinline)) void fn_009a0741(X86 *RECOMP_CTX c) {
    {   /* 009a0741 PUSH 0x9e01d0 */
        uint32_t v_ = 0x9e01d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a0746 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a074bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a0746u; recomp_jump(c, 0x9a074bu); return;
}
__attribute__((noinline)) void fn_009a074b(X86 *RECOMP_CTX c) {
    {   /* 009a074b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a074c RET */
}
__attribute__((noinline)) void fn_009a0750(X86 *RECOMP_CTX c) {
    {   /* 009a0750 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a0752 PUSH 0x9fe30c */
        uint32_t v_ = 0x9fe30cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xada4f0u;  /* 009a0757 MOV ECX,0xada4f0 */
    {   /* 009a075c CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a0761u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a075cu; recomp_jump(c, 0x9a0761u); return;
}
__attribute__((noinline)) void fn_009a0761(X86 *RECOMP_CTX c) {
    {   /* 009a0761 PUSH 0x9e01e0 */
        uint32_t v_ = 0x9e01e0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a0766 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a076bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a0766u; recomp_jump(c, 0x9a076bu); return;
}
__attribute__((noinline)) void fn_009a076b(X86 *RECOMP_CTX c) {
    {   /* 009a076b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a076c RET */
}
__attribute__((noinline)) void fn_009a0770(X86 *RECOMP_CTX c) {
    {   /* 009a0770 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a0772 PUSH 0x9fe328 */
        uint32_t v_ = 0x9fe328u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xada660u;  /* 009a0777 MOV ECX,0xada660 */
    {   /* 009a077c CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a0781u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a077cu; recomp_jump(c, 0x9a0781u); return;
}
__attribute__((noinline)) void fn_009a0781(X86 *RECOMP_CTX c) {
    {   /* 009a0781 PUSH 0x9e01f0 */
        uint32_t v_ = 0x9e01f0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a0786 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a078bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a0786u; recomp_jump(c, 0x9a078bu); return;
}
__attribute__((noinline)) void fn_009a078b(X86 *RECOMP_CTX c) {
    {   /* 009a078b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a078c RET */
}
__attribute__((noinline)) void fn_009a0790(X86 *RECOMP_CTX c) {
    {   /* 009a0790 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a0792 PUSH 0x9fe344 */
        uint32_t v_ = 0x9fe344u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xada51cu;  /* 009a0797 MOV ECX,0xada51c */
    {   /* 009a079c CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a07a1u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a079cu; recomp_jump(c, 0x9a07a1u); return;
}
__attribute__((noinline)) void fn_009a07a1(X86 *RECOMP_CTX c) {
    {   /* 009a07a1 PUSH 0x9e0200 */
        uint32_t v_ = 0x9e0200u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a07a6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a07abu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a07a6u; recomp_jump(c, 0x9a07abu); return;
}
__attribute__((noinline)) void fn_009a07ab(X86 *RECOMP_CTX c) {
    {   /* 009a07ab POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a07ac RET */
}
__attribute__((noinline)) void fn_009a07b0(X86 *RECOMP_CTX c) {
    {   /* 009a07b0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a07b2 PUSH 0x9fe360 */
        uint32_t v_ = 0x9fe360u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xada540u;  /* 009a07b7 MOV ECX,0xada540 */
    {   /* 009a07bc CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a07c1u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a07bcu; recomp_jump(c, 0x9a07c1u); return;
}
__attribute__((noinline)) void fn_009a07c1(X86 *RECOMP_CTX c) {
    {   /* 009a07c1 PUSH 0x9e0210 */
        uint32_t v_ = 0x9e0210u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a07c6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a07cbu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a07c6u; recomp_jump(c, 0x9a07cbu); return;
}
__attribute__((noinline)) void fn_009a07cb(X86 *RECOMP_CTX c) {
    {   /* 009a07cb POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a07cc RET */
}
__attribute__((noinline)) void fn_009a07d0(X86 *RECOMP_CTX c) {
    {   /* 009a07d0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a07d2 PUSH 0x9fe37c */
        uint32_t v_ = 0x9fe37cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xada644u;  /* 009a07d7 MOV ECX,0xada644 */
    {   /* 009a07dc CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a07e1u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a07dcu; recomp_jump(c, 0x9a07e1u); return;
}
__attribute__((noinline)) void fn_009a07e1(X86 *RECOMP_CTX c) {
    {   /* 009a07e1 PUSH 0x9e0220 */
        uint32_t v_ = 0x9e0220u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a07e6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a07ebu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a07e6u; recomp_jump(c, 0x9a07ebu); return;
}
__attribute__((noinline)) void fn_009a07eb(X86 *RECOMP_CTX c) {
    {   /* 009a07eb POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a07ec RET */
}
__attribute__((noinline)) void fn_009a07f0(X86 *RECOMP_CTX c) {
    {   /* 009a07f0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a07f2 PUSH 0x9fe398 */
        uint32_t v_ = 0x9fe398u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xada48cu;  /* 009a07f7 MOV ECX,0xada48c */
    {   /* 009a07fc CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a0801u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a07fcu; recomp_jump(c, 0x9a0801u); return;
}
__attribute__((noinline)) void fn_009a0801(X86 *RECOMP_CTX c) {
    {   /* 009a0801 PUSH 0x9e0230 */
        uint32_t v_ = 0x9e0230u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a0806 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a080bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a0806u; recomp_jump(c, 0x9a080bu); return;
}
__attribute__((noinline)) void fn_009a080b(X86 *RECOMP_CTX c) {
    {   /* 009a080b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a080c RET */
}
__attribute__((noinline)) void fn_009a0810(X86 *RECOMP_CTX c) {
    {   /* 009a0810 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a0812 PUSH 0x9fe3b4 */
        uint32_t v_ = 0x9fe3b4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xada66cu;  /* 009a0817 MOV ECX,0xada66c */
    {   /* 009a081c CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a0821u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a081cu; recomp_jump(c, 0x9a0821u); return;
}
__attribute__((noinline)) void fn_009a0821(X86 *RECOMP_CTX c) {
    {   /* 009a0821 PUSH 0x9e0240 */
        uint32_t v_ = 0x9e0240u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a0826 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a082bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a0826u; recomp_jump(c, 0x9a082bu); return;
}
__attribute__((noinline)) void fn_009a082b(X86 *RECOMP_CTX c) {
    {   /* 009a082b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a082c RET */
}
__attribute__((noinline)) void fn_009a0830(X86 *RECOMP_CTX c) {
    {   /* 009a0830 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a0832 PUSH 0x9fe3d0 */
        uint32_t v_ = 0x9fe3d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xada400u;  /* 009a0837 MOV ECX,0xada400 */
    {   /* 009a083c CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a0841u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a083cu; recomp_jump(c, 0x9a0841u); return;
}
__attribute__((noinline)) void fn_009a0841(X86 *RECOMP_CTX c) {
    {   /* 009a0841 PUSH 0x9e0250 */
        uint32_t v_ = 0x9e0250u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a0846 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a084bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a0846u; recomp_jump(c, 0x9a084bu); return;
}
__attribute__((noinline)) void fn_009a084b(X86 *RECOMP_CTX c) {
    {   /* 009a084b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a084c RET */
}
__attribute__((noinline)) void fn_009a0850(X86 *RECOMP_CTX c) {
    {   /* 009a0850 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a0852 PUSH 0x9fe3ec */
        uint32_t v_ = 0x9fe3ecu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xada4acu;  /* 009a0857 MOV ECX,0xada4ac */
    {   /* 009a085c CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a0861u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a085cu; recomp_jump(c, 0x9a0861u); return;
}
__attribute__((noinline)) void fn_009a0861(X86 *RECOMP_CTX c) {
    {   /* 009a0861 PUSH 0x9e0260 */
        uint32_t v_ = 0x9e0260u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a0866 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a086bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a0866u; recomp_jump(c, 0x9a086bu); return;
}
__attribute__((noinline)) void fn_009a086b(X86 *RECOMP_CTX c) {
    {   /* 009a086b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a086c RET */
}
__attribute__((noinline)) void fn_009a0870(X86 *RECOMP_CTX c) {
    {   /* 009a0870 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a0872 PUSH 0x9fe408 */
        uint32_t v_ = 0x9fe408u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xada444u;  /* 009a0877 MOV ECX,0xada444 */
    {   /* 009a087c CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a0881u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a087cu; recomp_jump(c, 0x9a0881u); return;
}
__attribute__((noinline)) void fn_009a0881(X86 *RECOMP_CTX c) {
    {   /* 009a0881 PUSH 0x9e0270 */
        uint32_t v_ = 0x9e0270u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a0886 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a088bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a0886u; recomp_jump(c, 0x9a088bu); return;
}
__attribute__((noinline)) void fn_009a088b(X86 *RECOMP_CTX c) {
    {   /* 009a088b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a088c RET */
}
__attribute__((noinline)) void fn_009a0890(X86 *RECOMP_CTX c) {
    {   /* 009a0890 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a0892 PUSH 0x9fe424 */
        uint32_t v_ = 0x9fe424u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xada618u;  /* 009a0897 MOV ECX,0xada618 */
    {   /* 009a089c CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a08a1u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a089cu; recomp_jump(c, 0x9a08a1u); return;
}
__attribute__((noinline)) void fn_009a08a1(X86 *RECOMP_CTX c) {
    {   /* 009a08a1 PUSH 0x9e0280 */
        uint32_t v_ = 0x9e0280u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a08a6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a08abu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a08a6u; recomp_jump(c, 0x9a08abu); return;
}
__attribute__((noinline)) void fn_009a08ab(X86 *RECOMP_CTX c) {
    {   /* 009a08ab POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a08ac RET */
}
__attribute__((noinline)) void fn_009a08b0(X86 *RECOMP_CTX c) {
    {   /* 009a08b0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a08b2 PUSH 0x9fe440 */
        uint32_t v_ = 0x9fe440u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xada3b8u;  /* 009a08b7 MOV ECX,0xada3b8 */
    {   /* 009a08bc CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a08c1u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a08bcu; recomp_jump(c, 0x9a08c1u); return;
}
__attribute__((noinline)) void fn_009a08c1(X86 *RECOMP_CTX c) {
    {   /* 009a08c1 PUSH 0x9e0290 */
        uint32_t v_ = 0x9e0290u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a08c6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a08cbu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a08c6u; recomp_jump(c, 0x9a08cbu); return;
}
__attribute__((noinline)) void fn_009a08cb(X86 *RECOMP_CTX c) {
    {   /* 009a08cb POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a08cc RET */
}
__attribute__((noinline)) void fn_009a08d0(X86 *RECOMP_CTX c) {
    {   /* 009a08d0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a08d2 PUSH 0x9fe460 */
        uint32_t v_ = 0x9fe460u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xada558u;  /* 009a08d7 MOV ECX,0xada558 */
    {   /* 009a08dc CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a08e1u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a08dcu; recomp_jump(c, 0x9a08e1u); return;
}
__attribute__((noinline)) void fn_009a08e1(X86 *RECOMP_CTX c) {
    {   /* 009a08e1 PUSH 0x9e02a0 */
        uint32_t v_ = 0x9e02a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a08e6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a08ebu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a08e6u; recomp_jump(c, 0x9a08ebu); return;
}
__attribute__((noinline)) void fn_009a08eb(X86 *RECOMP_CTX c) {
    {   /* 009a08eb POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a08ec RET */
}
__attribute__((noinline)) void fn_009a08f0(X86 *RECOMP_CTX c) {
    {   /* 009a08f0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a08f2 PUSH 0x9fe480 */
        uint32_t v_ = 0x9fe480u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xada64cu;  /* 009a08f7 MOV ECX,0xada64c */
    {   /* 009a08fc CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a0901u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a08fcu; recomp_jump(c, 0x9a0901u); return;
}
__attribute__((noinline)) void fn_009a0901(X86 *RECOMP_CTX c) {
    {   /* 009a0901 PUSH 0x9e02b0 */
        uint32_t v_ = 0x9e02b0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a0906 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a090bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a0906u; recomp_jump(c, 0x9a090bu); return;
}
__attribute__((noinline)) void fn_009a090b(X86 *RECOMP_CTX c) {
    {   /* 009a090b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a090c RET */
}
__attribute__((noinline)) void fn_009a0910(X86 *RECOMP_CTX c) {
    {   /* 009a0910 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a0912 PUSH 0x9fe4a0 */
        uint32_t v_ = 0x9fe4a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xada474u;  /* 009a0917 MOV ECX,0xada474 */
    {   /* 009a091c CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a0921u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a091cu; recomp_jump(c, 0x9a0921u); return;
}
__attribute__((noinline)) void fn_009a0921(X86 *RECOMP_CTX c) {
    {   /* 009a0921 PUSH 0x9e02c0 */
        uint32_t v_ = 0x9e02c0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a0926 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a092bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a0926u; recomp_jump(c, 0x9a092bu); return;
}
__attribute__((noinline)) void fn_009a092b(X86 *RECOMP_CTX c) {
    {   /* 009a092b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a092c RET */
}
__attribute__((noinline)) void fn_009a0930(X86 *RECOMP_CTX c) {
    {   /* 009a0930 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a0932 PUSH 0x9fe4c0 */
        uint32_t v_ = 0x9fe4c0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xada4e0u;  /* 009a0937 MOV ECX,0xada4e0 */
    {   /* 009a093c CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a0941u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a093cu; recomp_jump(c, 0x9a0941u); return;
}
__attribute__((noinline)) void fn_009a0941(X86 *RECOMP_CTX c) {
    {   /* 009a0941 PUSH 0x9e02d0 */
        uint32_t v_ = 0x9e02d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a0946 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a094bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a0946u; recomp_jump(c, 0x9a094bu); return;
}
__attribute__((noinline)) void fn_009a094b(X86 *RECOMP_CTX c) {
    {   /* 009a094b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a094c RET */
}
__attribute__((noinline)) void fn_009a0950(X86 *RECOMP_CTX c) {
    {   /* 009a0950 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a0952 PUSH 0x9fe4e0 */
        uint32_t v_ = 0x9fe4e0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xada5c0u;  /* 009a0957 MOV ECX,0xada5c0 */
    {   /* 009a095c CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a0961u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a095cu; recomp_jump(c, 0x9a0961u); return;
}
__attribute__((noinline)) void fn_009a0961(X86 *RECOMP_CTX c) {
    {   /* 009a0961 PUSH 0x9e02e0 */
        uint32_t v_ = 0x9e02e0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a0966 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a096bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a0966u; recomp_jump(c, 0x9a096bu); return;
}
__attribute__((noinline)) void fn_009a096b(X86 *RECOMP_CTX c) {
    {   /* 009a096b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a096c RET */
}
__attribute__((noinline)) void fn_009a0970(X86 *RECOMP_CTX c) {
    {   /* 009a0970 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a0972 PUSH 0x9fe500 */
        uint32_t v_ = 0x9fe500u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xada47cu;  /* 009a0977 MOV ECX,0xada47c */
    {   /* 009a097c CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a0981u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a097cu; recomp_jump(c, 0x9a0981u); return;
}
__attribute__((noinline)) void fn_009a0981(X86 *RECOMP_CTX c) {
    {   /* 009a0981 PUSH 0x9e02f0 */
        uint32_t v_ = 0x9e02f0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a0986 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a098bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a0986u; recomp_jump(c, 0x9a098bu); return;
}
__attribute__((noinline)) void fn_009a098b(X86 *RECOMP_CTX c) {
    {   /* 009a098b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a098c RET */
}
__attribute__((noinline)) void fn_009a0990(X86 *RECOMP_CTX c) {
    {   /* 009a0990 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a0992 PUSH 0x9fe520 */
        uint32_t v_ = 0x9fe520u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xada3d0u;  /* 009a0997 MOV ECX,0xada3d0 */
    {   /* 009a099c CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a09a1u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a099cu; recomp_jump(c, 0x9a09a1u); return;
}
__attribute__((noinline)) void fn_009a09a1(X86 *RECOMP_CTX c) {
    {   /* 009a09a1 PUSH 0x9e0300 */
        uint32_t v_ = 0x9e0300u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a09a6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a09abu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a09a6u; recomp_jump(c, 0x9a09abu); return;
}
__attribute__((noinline)) void fn_009a09ab(X86 *RECOMP_CTX c) {
    {   /* 009a09ab POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a09ac RET */
}
__attribute__((noinline)) void fn_009a09b0(X86 *RECOMP_CTX c) {
    {   /* 009a09b0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a09b2 PUSH 0x9fe540 */
        uint32_t v_ = 0x9fe540u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xada570u;  /* 009a09b7 MOV ECX,0xada570 */
    {   /* 009a09bc CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a09c1u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a09bcu; recomp_jump(c, 0x9a09c1u); return;
}
__attribute__((noinline)) void fn_009a09c1(X86 *RECOMP_CTX c) {
    {   /* 009a09c1 PUSH 0x9e0310 */
        uint32_t v_ = 0x9e0310u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a09c6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a09cbu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a09c6u; recomp_jump(c, 0x9a09cbu); return;
}
__attribute__((noinline)) void fn_009a09cb(X86 *RECOMP_CTX c) {
    {   /* 009a09cb POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a09cc RET */
}
__attribute__((noinline)) void fn_009a09d0(X86 *RECOMP_CTX c) {
    {   /* 009a09d0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a09d2 PUSH 0x9fe560 */
        uint32_t v_ = 0x9fe560u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xada424u;  /* 009a09d7 MOV ECX,0xada424 */
    {   /* 009a09dc CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a09e1u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a09dcu; recomp_jump(c, 0x9a09e1u); return;
}
__attribute__((noinline)) void fn_009a09e1(X86 *RECOMP_CTX c) {
    {   /* 009a09e1 PUSH 0x9e0320 */
        uint32_t v_ = 0x9e0320u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a09e6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a09ebu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a09e6u; recomp_jump(c, 0x9a09ebu); return;
}
__attribute__((noinline)) void fn_009a09eb(X86 *RECOMP_CTX c) {
    {   /* 009a09eb POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a09ec RET */
}
__attribute__((noinline)) void fn_009a09f0(X86 *RECOMP_CTX c) {
    {   /* 009a09f0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a09f2 PUSH 0x9fe580 */
        uint32_t v_ = 0x9fe580u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xada560u;  /* 009a09f7 MOV ECX,0xada560 */
    {   /* 009a09fc CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a0a01u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a09fcu; recomp_jump(c, 0x9a0a01u); return;
}
__attribute__((noinline)) void fn_009a0a01(X86 *RECOMP_CTX c) {
    {   /* 009a0a01 PUSH 0x9e0330 */
        uint32_t v_ = 0x9e0330u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a0a06 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a0a0bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a0a06u; recomp_jump(c, 0x9a0a0bu); return;
}
__attribute__((noinline)) void fn_009a0a0b(X86 *RECOMP_CTX c) {
    {   /* 009a0a0b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a0a0c RET */
}
__attribute__((noinline)) void fn_009a0a10(X86 *RECOMP_CTX c) {
    {   /* 009a0a10 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a0a12 PUSH 0x9fe5a0 */
        uint32_t v_ = 0x9fe5a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xada4a4u;  /* 009a0a17 MOV ECX,0xada4a4 */
    {   /* 009a0a1c CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a0a21u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a0a1cu; recomp_jump(c, 0x9a0a21u); return;
}
__attribute__((noinline)) void fn_009a0a21(X86 *RECOMP_CTX c) {
    {   /* 009a0a21 PUSH 0x9e0340 */
        uint32_t v_ = 0x9e0340u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a0a26 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a0a2bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a0a26u; recomp_jump(c, 0x9a0a2bu); return;
}
__attribute__((noinline)) void fn_009a0a2b(X86 *RECOMP_CTX c) {
    {   /* 009a0a2b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a0a2c RET */
}
__attribute__((noinline)) void fn_009a0a30(X86 *RECOMP_CTX c) {
    {   /* 009a0a30 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a0a32 PUSH 0x9fe5c0 */
        uint32_t v_ = 0x9fe5c0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xada5e4u;  /* 009a0a37 MOV ECX,0xada5e4 */
    {   /* 009a0a3c CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a0a41u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a0a3cu; recomp_jump(c, 0x9a0a41u); return;
}
__attribute__((noinline)) void fn_009a0a41(X86 *RECOMP_CTX c) {
    {   /* 009a0a41 PUSH 0x9e0350 */
        uint32_t v_ = 0x9e0350u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a0a46 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a0a4bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a0a46u; recomp_jump(c, 0x9a0a4bu); return;
}
__attribute__((noinline)) void fn_009a0a4b(X86 *RECOMP_CTX c) {
    {   /* 009a0a4b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a0a4c RET */
}
__attribute__((noinline)) void fn_009a0a50(X86 *RECOMP_CTX c) {
    {   /* 009a0a50 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a0a52 PUSH 0x9fe5e0 */
        uint32_t v_ = 0x9fe5e0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xada468u;  /* 009a0a57 MOV ECX,0xada468 */
    {   /* 009a0a5c CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a0a61u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a0a5cu; recomp_jump(c, 0x9a0a61u); return;
}
__attribute__((noinline)) void fn_009a0a61(X86 *RECOMP_CTX c) {
    {   /* 009a0a61 PUSH 0x9e0360 */
        uint32_t v_ = 0x9e0360u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a0a66 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a0a6bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a0a66u; recomp_jump(c, 0x9a0a6bu); return;
}
__attribute__((noinline)) void fn_009a0a6b(X86 *RECOMP_CTX c) {
    {   /* 009a0a6b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a0a6c RET */
}
__attribute__((noinline)) void fn_009a0a70(X86 *RECOMP_CTX c) {
    {   /* 009a0a70 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a0a72 PUSH 0x9fe600 */
        uint32_t v_ = 0x9fe600u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xada3e0u;  /* 009a0a77 MOV ECX,0xada3e0 */
    {   /* 009a0a7c CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a0a81u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a0a7cu; recomp_jump(c, 0x9a0a81u); return;
}
__attribute__((noinline)) void fn_009a0a81(X86 *RECOMP_CTX c) {
    {   /* 009a0a81 PUSH 0x9e0370 */
        uint32_t v_ = 0x9e0370u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a0a86 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a0a8bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a0a86u; recomp_jump(c, 0x9a0a8bu); return;
}
__attribute__((noinline)) void fn_009a0a8b(X86 *RECOMP_CTX c) {
    {   /* 009a0a8b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a0a8c RET */
}
__attribute__((noinline)) void fn_009a0a90(X86 *RECOMP_CTX c) {
    {   /* 009a0a90 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a0a92 PUSH 0x9fe620 */
        uint32_t v_ = 0x9fe620u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xada548u;  /* 009a0a97 MOV ECX,0xada548 */
    {   /* 009a0a9c CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a0aa1u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a0a9cu; recomp_jump(c, 0x9a0aa1u); return;
}
__attribute__((noinline)) void fn_009a0aa1(X86 *RECOMP_CTX c) {
    {   /* 009a0aa1 PUSH 0x9e0380 */
        uint32_t v_ = 0x9e0380u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a0aa6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a0aabu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a0aa6u; recomp_jump(c, 0x9a0aabu); return;
}
__attribute__((noinline)) void fn_009a0aab(X86 *RECOMP_CTX c) {
    {   /* 009a0aab POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a0aac RET */
}
__attribute__((noinline)) void fn_009a0ab0(X86 *RECOMP_CTX c) {
    {   /* 009a0ab0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a0ab2 PUSH 0x9fe640 */
        uint32_t v_ = 0x9fe640u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xada4b4u;  /* 009a0ab7 MOV ECX,0xada4b4 */
    {   /* 009a0abc CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a0ac1u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a0abcu; recomp_jump(c, 0x9a0ac1u); return;
}
__attribute__((noinline)) void fn_009a0ac1(X86 *RECOMP_CTX c) {
    {   /* 009a0ac1 PUSH 0x9e0390 */
        uint32_t v_ = 0x9e0390u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a0ac6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a0acbu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a0ac6u; recomp_jump(c, 0x9a0acbu); return;
}
__attribute__((noinline)) void fn_009a0acb(X86 *RECOMP_CTX c) {
    {   /* 009a0acb POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a0acc RET */
}
__attribute__((noinline)) void fn_009a0ad0(X86 *RECOMP_CTX c) {
    {   /* 009a0ad0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a0ad2 PUSH 0x9fe660 */
        uint32_t v_ = 0x9fe660u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xada460u;  /* 009a0ad7 MOV ECX,0xada460 */
    {   /* 009a0adc CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a0ae1u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a0adcu; recomp_jump(c, 0x9a0ae1u); return;
}
__attribute__((noinline)) void fn_009a0ae1(X86 *RECOMP_CTX c) {
    {   /* 009a0ae1 PUSH 0x9e03a0 */
        uint32_t v_ = 0x9e03a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a0ae6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a0aebu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a0ae6u; recomp_jump(c, 0x9a0aebu); return;
}
__attribute__((noinline)) void fn_009a0aeb(X86 *RECOMP_CTX c) {
    {   /* 009a0aeb POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a0aec RET */
}
__attribute__((noinline)) void fn_009a0af0(X86 *RECOMP_CTX c) {
    {   /* 009a0af0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a0af2 PUSH 0x9fe680 */
        uint32_t v_ = 0x9fe680u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xada550u;  /* 009a0af7 MOV ECX,0xada550 */
    {   /* 009a0afc CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a0b01u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a0afcu; recomp_jump(c, 0x9a0b01u); return;
}
__attribute__((noinline)) void fn_009a0b01(X86 *RECOMP_CTX c) {
    {   /* 009a0b01 PUSH 0x9e03b0 */
        uint32_t v_ = 0x9e03b0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a0b06 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a0b0bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a0b06u; recomp_jump(c, 0x9a0b0bu); return;
}
__attribute__((noinline)) void fn_009a0b0b(X86 *RECOMP_CTX c) {
    {   /* 009a0b0b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a0b0c RET */
}
__attribute__((noinline)) void fn_009a0b10(X86 *RECOMP_CTX c) {
    {   /* 009a0b10 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a0b12 PUSH 0x9fe6a0 */
        uint32_t v_ = 0x9fe6a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xada3e8u;  /* 009a0b17 MOV ECX,0xada3e8 */
    {   /* 009a0b1c CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a0b21u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a0b1cu; recomp_jump(c, 0x9a0b21u); return;
}
__attribute__((noinline)) void fn_009a0b21(X86 *RECOMP_CTX c) {
    {   /* 009a0b21 PUSH 0x9e03c0 */
        uint32_t v_ = 0x9e03c0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a0b26 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a0b2bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a0b26u; recomp_jump(c, 0x9a0b2bu); return;
}
__attribute__((noinline)) void fn_009a0b2b(X86 *RECOMP_CTX c) {
    {   /* 009a0b2b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a0b2c RET */
}
__attribute__((noinline)) void fn_009a0b30(X86 *RECOMP_CTX c) {
    {   /* 009a0b30 PUSH 0x3fe00000 */
        uint32_t v_ = 0x3fe00000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a0b35 PUSH 0x9fe878 */
        uint32_t v_ = 0x9fe878u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xada678u;  /* 009a0b3a MOV ECX,0xada678 */
    {   /* 009a0b3f CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a0b44u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9a0b3fu; recomp_jump(c, 0x9a0b44u); return;
}
__attribute__((noinline)) void fn_009a0b44(X86 *RECOMP_CTX c) {
    {   /* 009a0b44 PUSH 0x9e03d0 */
        uint32_t v_ = 0x9e03d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a0b49 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a0b4eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a0b49u; recomp_jump(c, 0x9a0b4eu); return;
}
__attribute__((noinline)) void fn_009a0b4e(X86 *RECOMP_CTX c) {
    {   /* 009a0b4e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a0b4f RET */
}
__attribute__((noinline)) void fn_009a0b50(X86 *RECOMP_CTX c) {
    {   /* 009a0b50 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a0b55u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9a0b50u; recomp_jump(c, 0x9a0b55u); return;
}
__attribute__((noinline)) void fn_009a0b55(X86 *RECOMP_CTX c) {
    wr32(0xada6a0u, (uint32_t)(c->r[0]));  /* 009a0b55 MOV dword ptr [0xada6a0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a0b5a RET */
}
__attribute__((noinline)) void fn_009a0b60(X86 *RECOMP_CTX c) {
    {   /* 009a0b60 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a0b65u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9a0b60u; recomp_jump(c, 0x9a0b65u); return;
}
__attribute__((noinline)) void fn_009a0b65(X86 *RECOMP_CTX c) {
    wr32(0xada684u, (uint32_t)(c->r[0]));  /* 009a0b65 MOV dword ptr [0xada684],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a0b6a RET */
}
__attribute__((noinline)) void fn_009a0b70(X86 *RECOMP_CTX c) {
    {   /* 009a0b70 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a0b75u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9a0b70u; recomp_jump(c, 0x9a0b75u); return;
}
__attribute__((noinline)) void fn_009a0b75(X86 *RECOMP_CTX c) {
    wr32(0xada69cu, (uint32_t)(c->r[0]));  /* 009a0b75 MOV dword ptr [0xada69c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a0b7a RET */
}
__attribute__((noinline)) void fn_009a0b80(X86 *RECOMP_CTX c) {
    {   /* 009a0b80 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a0b85u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9a0b80u; recomp_jump(c, 0x9a0b85u); return;
}
__attribute__((noinline)) void fn_009a0b85(X86 *RECOMP_CTX c) {
    wr32(0xada6ccu, (uint32_t)(c->r[0]));  /* 009a0b85 MOV dword ptr [0xada6cc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a0b8a RET */
}
__attribute__((noinline)) void fn_009a0b90(X86 *RECOMP_CTX c) {
    {   /* 009a0b90 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a0b95u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9a0b90u; recomp_jump(c, 0x9a0b95u); return;
}
__attribute__((noinline)) void fn_009a0b95(X86 *RECOMP_CTX c) {
    wr32(0xada6a8u, (uint32_t)(c->r[0]));  /* 009a0b95 MOV dword ptr [0xada6a8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a0b9a RET */
}
__attribute__((noinline)) void fn_009a0ba0(X86 *RECOMP_CTX c) {
    {   /* 009a0ba0 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a0ba5u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9a0ba0u; recomp_jump(c, 0x9a0ba5u); return;
}
__attribute__((noinline)) void fn_009a0ba5(X86 *RECOMP_CTX c) {
    wr32(0xada680u, (uint32_t)(c->r[0]));  /* 009a0ba5 MOV dword ptr [0xada680],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a0baa RET */
}
__attribute__((noinline)) void fn_009a0bb0(X86 *RECOMP_CTX c) {
    {   /* 009a0bb0 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a0bb5u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9a0bb0u; recomp_jump(c, 0x9a0bb5u); return;
}
__attribute__((noinline)) void fn_009a0bb5(X86 *RECOMP_CTX c) {
    wr32(0xada6d8u, (uint32_t)(c->r[0]));  /* 009a0bb5 MOV dword ptr [0xada6d8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a0bba RET */
}
__attribute__((noinline)) void fn_009a0bc0(X86 *RECOMP_CTX c) {
    {   /* 009a0bc0 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a0bc5u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9a0bc0u; recomp_jump(c, 0x9a0bc5u); return;
}
__attribute__((noinline)) void fn_009a0bc5(X86 *RECOMP_CTX c) {
    wr32(0xada68cu, (uint32_t)(c->r[0]));  /* 009a0bc5 MOV dword ptr [0xada68c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a0bca RET */
}
__attribute__((noinline)) void fn_009a0bd0(X86 *RECOMP_CTX c) {
    {   /* 009a0bd0 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a0bd5u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9a0bd0u; recomp_jump(c, 0x9a0bd5u); return;
}
__attribute__((noinline)) void fn_009a0bd5(X86 *RECOMP_CTX c) {
    wr32(0xada694u, (uint32_t)(c->r[0]));  /* 009a0bd5 MOV dword ptr [0xada694],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a0bda RET */
}
__attribute__((noinline)) void fn_009a0be0(X86 *RECOMP_CTX c) {
    {   /* 009a0be0 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a0be5u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9a0be0u; recomp_jump(c, 0x9a0be5u); return;
}
__attribute__((noinline)) void fn_009a0be5(X86 *RECOMP_CTX c) {
    wr32(0xada6dcu, (uint32_t)(c->r[0]));  /* 009a0be5 MOV dword ptr [0xada6dc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a0bea RET */
}
__attribute__((noinline)) void fn_009a0bf0(X86 *RECOMP_CTX c) {
    {   /* 009a0bf0 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a0bf5u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9a0bf0u; recomp_jump(c, 0x9a0bf5u); return;
}
__attribute__((noinline)) void fn_009a0bf5(X86 *RECOMP_CTX c) {
    wr32(0xada6c4u, (uint32_t)(c->r[0]));  /* 009a0bf5 MOV dword ptr [0xada6c4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a0bfa RET */
}
__attribute__((noinline)) void fn_009a0c00(X86 *RECOMP_CTX c) {
    {   /* 009a0c00 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a0c05u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9a0c00u; recomp_jump(c, 0x9a0c05u); return;
}
__attribute__((noinline)) void fn_009a0c05(X86 *RECOMP_CTX c) {
    wr32(0xada690u, (uint32_t)(c->r[0]));  /* 009a0c05 MOV dword ptr [0xada690],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a0c0a RET */
}
__attribute__((noinline)) void fn_009a0c10(X86 *RECOMP_CTX c) {
    {   /* 009a0c10 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a0c15u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9a0c10u; recomp_jump(c, 0x9a0c15u); return;
}
__attribute__((noinline)) void fn_009a0c15(X86 *RECOMP_CTX c) {
    wr32(0xada6d4u, (uint32_t)(c->r[0]));  /* 009a0c15 MOV dword ptr [0xada6d4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a0c1a RET */
}
__attribute__((noinline)) void fn_009a0c20(X86 *RECOMP_CTX c) {
    {   /* 009a0c20 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a0c25u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9a0c20u; recomp_jump(c, 0x9a0c25u); return;
}
__attribute__((noinline)) void fn_009a0c25(X86 *RECOMP_CTX c) {
    wr32(0xada688u, (uint32_t)(c->r[0]));  /* 009a0c25 MOV dword ptr [0xada688],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a0c2a RET */
}
__attribute__((noinline)) void fn_009a0c30(X86 *RECOMP_CTX c) {
    {   /* 009a0c30 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a0c35u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9a0c30u; recomp_jump(c, 0x9a0c35u); return;
}
__attribute__((noinline)) void fn_009a0c35(X86 *RECOMP_CTX c) {
    wr32(0xada6a4u, (uint32_t)(c->r[0]));  /* 009a0c35 MOV dword ptr [0xada6a4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a0c3a RET */
}
__attribute__((noinline)) void fn_009a0c40(X86 *RECOMP_CTX c) {
    {   /* 009a0c40 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a0c45u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9a0c40u; recomp_jump(c, 0x9a0c45u); return;
}
__attribute__((noinline)) void fn_009a0c45(X86 *RECOMP_CTX c) {
    wr32(0xada6b4u, (uint32_t)(c->r[0]));  /* 009a0c45 MOV dword ptr [0xada6b4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a0c4a RET */
}
__attribute__((noinline)) void fn_009a0c50(X86 *RECOMP_CTX c) {
    {   /* 009a0c50 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a0c55u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9a0c50u; recomp_jump(c, 0x9a0c55u); return;
}
__attribute__((noinline)) void fn_009a0c55(X86 *RECOMP_CTX c) {
    wr32(0xada6b0u, (uint32_t)(c->r[0]));  /* 009a0c55 MOV dword ptr [0xada6b0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a0c5a RET */
}
__attribute__((noinline)) void fn_009a0c60(X86 *RECOMP_CTX c) {
    {   /* 009a0c60 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a0c65u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9a0c60u; recomp_jump(c, 0x9a0c65u); return;
}
__attribute__((noinline)) void fn_009a0c65(X86 *RECOMP_CTX c) {
    wr32(0xada6c0u, (uint32_t)(c->r[0]));  /* 009a0c65 MOV dword ptr [0xada6c0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a0c6a RET */
}
__attribute__((noinline)) void fn_009a0c70(X86 *RECOMP_CTX c) {
    {   /* 009a0c70 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a0c75u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9a0c70u; recomp_jump(c, 0x9a0c75u); return;
}
__attribute__((noinline)) void fn_009a0c75(X86 *RECOMP_CTX c) {
    wr32(0xada6acu, (uint32_t)(c->r[0]));  /* 009a0c75 MOV dword ptr [0xada6ac],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a0c7a RET */
}
__attribute__((noinline)) void fn_009a0c80(X86 *RECOMP_CTX c) {
    {   /* 009a0c80 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a0c85u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9a0c80u; recomp_jump(c, 0x9a0c85u); return;
}
__attribute__((noinline)) void fn_009a0c85(X86 *RECOMP_CTX c) {
    wr32(0xada698u, (uint32_t)(c->r[0]));  /* 009a0c85 MOV dword ptr [0xada698],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a0c8a RET */
}
__attribute__((noinline)) void fn_009a0c90(X86 *RECOMP_CTX c) {
    {   /* 009a0c90 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a0c95u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9a0c90u; recomp_jump(c, 0x9a0c95u); return;
}
__attribute__((noinline)) void fn_009a0c95(X86 *RECOMP_CTX c) {
    wr32(0xada6c8u, (uint32_t)(c->r[0]));  /* 009a0c95 MOV dword ptr [0xada6c8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a0c9a RET */
}
__attribute__((noinline)) void fn_009a0ca0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xada6d0u;  /* 009a0ca0 MOV ECX,0xada6d0 */
    c->eip = 0x9a0ca5u; recomp_jump(c, 0x6f0c20u); return;  /* 009a0ca5 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009a0cb0(X86 *RECOMP_CTX c) {
    {   /* 009a0cb0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a0cb2 PUSH 0x9fec78 */
        uint32_t v_ = 0x9fec78u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xada6b8u;  /* 009a0cb7 MOV ECX,0xada6b8 */
    {   /* 009a0cbc CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a0cc1u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x9a0cbcu; recomp_jump(c, 0x9a0cc1u); return;
}
__attribute__((noinline)) void fn_009a0cc1(X86 *RECOMP_CTX c) {
    {   /* 009a0cc1 PUSH 0x9e03e0 */
        uint32_t v_ = 0x9e03e0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a0cc6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a0ccbu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a0cc6u; recomp_jump(c, 0x9a0ccbu); return;
}
__attribute__((noinline)) void fn_009a0ccb(X86 *RECOMP_CTX c) {
    {   /* 009a0ccb POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a0ccc RET */
}
__attribute__((noinline)) void fn_009a0cd0(X86 *RECOMP_CTX c) {
    {   /* 009a0cd0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a0cd2 PUSH 0x9feddc */
        uint32_t v_ = 0x9feddcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xada6e0u;  /* 009a0cd7 MOV ECX,0xada6e0 */
    {   /* 009a0cdc CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a0ce1u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x9a0cdcu; recomp_jump(c, 0x9a0ce1u); return;
}
__attribute__((noinline)) void fn_009a0ce1(X86 *RECOMP_CTX c) {
    {   /* 009a0ce1 PUSH 0x9e03f0 */
        uint32_t v_ = 0x9e03f0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a0ce6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a0cebu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a0ce6u; recomp_jump(c, 0x9a0cebu); return;
}
__attribute__((noinline)) void fn_009a0ceb(X86 *RECOMP_CTX c) {
    {   /* 009a0ceb POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a0cec RET */
}
__attribute__((noinline)) void fn_009a0cf0(X86 *RECOMP_CTX c) {
    {   /* 009a0cf0 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a0cf5u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9a0cf0u; recomp_jump(c, 0x9a0cf5u); return;
}
__attribute__((noinline)) void fn_009a0cf5(X86 *RECOMP_CTX c) {
    wr32(0xada708u, (uint32_t)(c->r[0]));  /* 009a0cf5 MOV dword ptr [0xada708],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a0cfa RET */
}
__attribute__((noinline)) void fn_009a0d00(X86 *RECOMP_CTX c) {
    {   /* 009a0d00 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a0d05u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9a0d00u; recomp_jump(c, 0x9a0d05u); return;
}
__attribute__((noinline)) void fn_009a0d05(X86 *RECOMP_CTX c) {
    wr32(0xada6ecu, (uint32_t)(c->r[0]));  /* 009a0d05 MOV dword ptr [0xada6ec],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a0d0a RET */
}
__attribute__((noinline)) void fn_009a0d10(X86 *RECOMP_CTX c) {
    {   /* 009a0d10 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a0d15u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9a0d10u; recomp_jump(c, 0x9a0d15u); return;
}
__attribute__((noinline)) void fn_009a0d15(X86 *RECOMP_CTX c) {
    wr32(0xada704u, (uint32_t)(c->r[0]));  /* 009a0d15 MOV dword ptr [0xada704],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a0d1a RET */
}
__attribute__((noinline)) void fn_009a0d20(X86 *RECOMP_CTX c) {
    {   /* 009a0d20 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a0d25u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9a0d20u; recomp_jump(c, 0x9a0d25u); return;
}
__attribute__((noinline)) void fn_009a0d25(X86 *RECOMP_CTX c) {
    wr32(0xada72cu, (uint32_t)(c->r[0]));  /* 009a0d25 MOV dword ptr [0xada72c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a0d2a RET */
}
__attribute__((noinline)) void fn_009a0d30(X86 *RECOMP_CTX c) {
    {   /* 009a0d30 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a0d35u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9a0d30u; recomp_jump(c, 0x9a0d35u); return;
}
__attribute__((noinline)) void fn_009a0d35(X86 *RECOMP_CTX c) {
    wr32(0xada710u, (uint32_t)(c->r[0]));  /* 009a0d35 MOV dword ptr [0xada710],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a0d3a RET */
}
__attribute__((noinline)) void fn_009a0d40(X86 *RECOMP_CTX c) {
    {   /* 009a0d40 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a0d45u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9a0d40u; recomp_jump(c, 0x9a0d45u); return;
}
__attribute__((noinline)) void fn_009a0d45(X86 *RECOMP_CTX c) {
    wr32(0xada6e8u, (uint32_t)(c->r[0]));  /* 009a0d45 MOV dword ptr [0xada6e8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a0d4a RET */
}
__attribute__((noinline)) void fn_009a0d50(X86 *RECOMP_CTX c) {
    {   /* 009a0d50 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a0d55u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9a0d50u; recomp_jump(c, 0x9a0d55u); return;
}
__attribute__((noinline)) void fn_009a0d55(X86 *RECOMP_CTX c) {
    wr32(0xada738u, (uint32_t)(c->r[0]));  /* 009a0d55 MOV dword ptr [0xada738],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a0d5a RET */
}
__attribute__((noinline)) void fn_009a0d60(X86 *RECOMP_CTX c) {
    {   /* 009a0d60 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a0d65u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9a0d60u; recomp_jump(c, 0x9a0d65u); return;
}
__attribute__((noinline)) void fn_009a0d65(X86 *RECOMP_CTX c) {
    wr32(0xada6f4u, (uint32_t)(c->r[0]));  /* 009a0d65 MOV dword ptr [0xada6f4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a0d6a RET */
}
__attribute__((noinline)) void fn_009a0d70(X86 *RECOMP_CTX c) {
    {   /* 009a0d70 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a0d75u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9a0d70u; recomp_jump(c, 0x9a0d75u); return;
}
__attribute__((noinline)) void fn_009a0d75(X86 *RECOMP_CTX c) {
    wr32(0xada6fcu, (uint32_t)(c->r[0]));  /* 009a0d75 MOV dword ptr [0xada6fc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a0d7a RET */
}
__attribute__((noinline)) void fn_009a0d80(X86 *RECOMP_CTX c) {
    {   /* 009a0d80 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a0d85u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9a0d80u; recomp_jump(c, 0x9a0d85u); return;
}
__attribute__((noinline)) void fn_009a0d85(X86 *RECOMP_CTX c) {
    wr32(0xada73cu, (uint32_t)(c->r[0]));  /* 009a0d85 MOV dword ptr [0xada73c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a0d8a RET */
}
__attribute__((noinline)) void fn_009a0d90(X86 *RECOMP_CTX c) {
    {   /* 009a0d90 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a0d95u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9a0d90u; recomp_jump(c, 0x9a0d95u); return;
}
__attribute__((noinline)) void fn_009a0d95(X86 *RECOMP_CTX c) {
    wr32(0xada724u, (uint32_t)(c->r[0]));  /* 009a0d95 MOV dword ptr [0xada724],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a0d9a RET */
}
__attribute__((noinline)) void fn_009a0da0(X86 *RECOMP_CTX c) {
    {   /* 009a0da0 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a0da5u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9a0da0u; recomp_jump(c, 0x9a0da5u); return;
}
__attribute__((noinline)) void fn_009a0da5(X86 *RECOMP_CTX c) {
    wr32(0xada6f8u, (uint32_t)(c->r[0]));  /* 009a0da5 MOV dword ptr [0xada6f8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a0daa RET */
}
__attribute__((noinline)) void fn_009a0db0(X86 *RECOMP_CTX c) {
    {   /* 009a0db0 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a0db5u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9a0db0u; recomp_jump(c, 0x9a0db5u); return;
}
__attribute__((noinline)) void fn_009a0db5(X86 *RECOMP_CTX c) {
    wr32(0xada734u, (uint32_t)(c->r[0]));  /* 009a0db5 MOV dword ptr [0xada734],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a0dba RET */
}
__attribute__((noinline)) void fn_009a0dc0(X86 *RECOMP_CTX c) {
    {   /* 009a0dc0 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a0dc5u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9a0dc0u; recomp_jump(c, 0x9a0dc5u); return;
}
__attribute__((noinline)) void fn_009a0dc5(X86 *RECOMP_CTX c) {
    wr32(0xada6f0u, (uint32_t)(c->r[0]));  /* 009a0dc5 MOV dword ptr [0xada6f0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a0dca RET */
}
__attribute__((noinline)) void fn_009a0dd0(X86 *RECOMP_CTX c) {
    {   /* 009a0dd0 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a0dd5u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9a0dd0u; recomp_jump(c, 0x9a0dd5u); return;
}
__attribute__((noinline)) void fn_009a0dd5(X86 *RECOMP_CTX c) {
    wr32(0xada70cu, (uint32_t)(c->r[0]));  /* 009a0dd5 MOV dword ptr [0xada70c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a0dda RET */
}
__attribute__((noinline)) void fn_009a0de0(X86 *RECOMP_CTX c) {
    {   /* 009a0de0 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a0de5u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9a0de0u; recomp_jump(c, 0x9a0de5u); return;
}
__attribute__((noinline)) void fn_009a0de5(X86 *RECOMP_CTX c) {
    wr32(0xada71cu, (uint32_t)(c->r[0]));  /* 009a0de5 MOV dword ptr [0xada71c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a0dea RET */
}
__attribute__((noinline)) void fn_009a0df0(X86 *RECOMP_CTX c) {
    {   /* 009a0df0 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a0df5u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9a0df0u; recomp_jump(c, 0x9a0df5u); return;
}
__attribute__((noinline)) void fn_009a0df5(X86 *RECOMP_CTX c) {
    wr32(0xada718u, (uint32_t)(c->r[0]));  /* 009a0df5 MOV dword ptr [0xada718],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a0dfa RET */
}
__attribute__((noinline)) void fn_009a0e00(X86 *RECOMP_CTX c) {
    {   /* 009a0e00 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a0e05u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9a0e00u; recomp_jump(c, 0x9a0e05u); return;
}
__attribute__((noinline)) void fn_009a0e05(X86 *RECOMP_CTX c) {
    wr32(0xada720u, (uint32_t)(c->r[0]));  /* 009a0e05 MOV dword ptr [0xada720],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a0e0a RET */
}
__attribute__((noinline)) void fn_009a0e10(X86 *RECOMP_CTX c) {
    {   /* 009a0e10 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a0e15u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9a0e10u; recomp_jump(c, 0x9a0e15u); return;
}
__attribute__((noinline)) void fn_009a0e15(X86 *RECOMP_CTX c) {
    wr32(0xada714u, (uint32_t)(c->r[0]));  /* 009a0e15 MOV dword ptr [0xada714],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a0e1a RET */
}
__attribute__((noinline)) void fn_009a0e20(X86 *RECOMP_CTX c) {
    {   /* 009a0e20 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a0e25u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9a0e20u; recomp_jump(c, 0x9a0e25u); return;
}
__attribute__((noinline)) void fn_009a0e25(X86 *RECOMP_CTX c) {
    wr32(0xada700u, (uint32_t)(c->r[0]));  /* 009a0e25 MOV dword ptr [0xada700],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a0e2a RET */
}
__attribute__((noinline)) void fn_009a0e30(X86 *RECOMP_CTX c) {
    {   /* 009a0e30 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a0e35u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9a0e30u; recomp_jump(c, 0x9a0e35u); return;
}
__attribute__((noinline)) void fn_009a0e35(X86 *RECOMP_CTX c) {
    wr32(0xada728u, (uint32_t)(c->r[0]));  /* 009a0e35 MOV dword ptr [0xada728],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a0e3a RET */
}
__attribute__((noinline)) void fn_009a0e40(X86 *RECOMP_CTX c) {
    c->r[1] = 0xada730u;  /* 009a0e40 MOV ECX,0xada730 */
    c->eip = 0x9a0e45u; recomp_jump(c, 0x6f0c20u); return;  /* 009a0e45 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009a0e50(X86 *RECOMP_CTX c) {
    {   /* 009a0e50 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a0e55u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9a0e50u; recomp_jump(c, 0x9a0e55u); return;
}
__attribute__((noinline)) void fn_009a0e55(X86 *RECOMP_CTX c) {
    wr32(0xada784u, (uint32_t)(c->r[0]));  /* 009a0e55 MOV dword ptr [0xada784],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a0e5a RET */
}
__attribute__((noinline)) void fn_009a0e60(X86 *RECOMP_CTX c) {
    {   /* 009a0e60 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a0e65u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9a0e60u; recomp_jump(c, 0x9a0e65u); return;
}
__attribute__((noinline)) void fn_009a0e65(X86 *RECOMP_CTX c) {
    wr32(0xada768u, (uint32_t)(c->r[0]));  /* 009a0e65 MOV dword ptr [0xada768],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a0e6a RET */
}
__attribute__((noinline)) void fn_009a0e70(X86 *RECOMP_CTX c) {
    {   /* 009a0e70 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a0e75u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9a0e70u; recomp_jump(c, 0x9a0e75u); return;
}
__attribute__((noinline)) void fn_009a0e75(X86 *RECOMP_CTX c) {
    wr32(0xada780u, (uint32_t)(c->r[0]));  /* 009a0e75 MOV dword ptr [0xada780],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a0e7a RET */
}
__attribute__((noinline)) void fn_009a0e80(X86 *RECOMP_CTX c) {
    {   /* 009a0e80 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a0e85u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9a0e80u; recomp_jump(c, 0x9a0e85u); return;
}
__attribute__((noinline)) void fn_009a0e85(X86 *RECOMP_CTX c) {
    wr32(0xada7d4u, (uint32_t)(c->r[0]));  /* 009a0e85 MOV dword ptr [0xada7d4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a0e8a RET */
}
__attribute__((noinline)) void fn_009a0e90(X86 *RECOMP_CTX c) {
    {   /* 009a0e90 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a0e95u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9a0e90u; recomp_jump(c, 0x9a0e95u); return;
}
__attribute__((noinline)) void fn_009a0e95(X86 *RECOMP_CTX c) {
    wr32(0xada7a0u, (uint32_t)(c->r[0]));  /* 009a0e95 MOV dword ptr [0xada7a0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a0e9a RET */
}
__attribute__((noinline)) void fn_009a0ea0(X86 *RECOMP_CTX c) {
    {   /* 009a0ea0 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a0ea5u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9a0ea0u; recomp_jump(c, 0x9a0ea5u); return;
}
__attribute__((noinline)) void fn_009a0ea5(X86 *RECOMP_CTX c) {
    wr32(0xada75cu, (uint32_t)(c->r[0]));  /* 009a0ea5 MOV dword ptr [0xada75c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a0eaa RET */
}
__attribute__((noinline)) void fn_009a0eb0(X86 *RECOMP_CTX c) {
    {   /* 009a0eb0 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a0eb5u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9a0eb0u; recomp_jump(c, 0x9a0eb5u); return;
}
__attribute__((noinline)) void fn_009a0eb5(X86 *RECOMP_CTX c) {
    wr32(0xada7f8u, (uint32_t)(c->r[0]));  /* 009a0eb5 MOV dword ptr [0xada7f8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a0eba RET */
}
__attribute__((noinline)) void fn_009a0ec0(X86 *RECOMP_CTX c) {
    {   /* 009a0ec0 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a0ec5u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9a0ec0u; recomp_jump(c, 0x9a0ec5u); return;
}
__attribute__((noinline)) void fn_009a0ec5(X86 *RECOMP_CTX c) {
    wr32(0xada770u, (uint32_t)(c->r[0]));  /* 009a0ec5 MOV dword ptr [0xada770],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a0eca RET */
}
__attribute__((noinline)) void fn_009a0ed0(X86 *RECOMP_CTX c) {
    {   /* 009a0ed0 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a0ed5u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9a0ed0u; recomp_jump(c, 0x9a0ed5u); return;
}
__attribute__((noinline)) void fn_009a0ed5(X86 *RECOMP_CTX c) {
    wr32(0xada778u, (uint32_t)(c->r[0]));  /* 009a0ed5 MOV dword ptr [0xada778],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a0eda RET */
}
__attribute__((noinline)) void fn_009a0ee0(X86 *RECOMP_CTX c) {
    {   /* 009a0ee0 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a0ee5u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9a0ee0u; recomp_jump(c, 0x9a0ee5u); return;
}
__attribute__((noinline)) void fn_009a0ee5(X86 *RECOMP_CTX c) {
    wr32(0xada7fcu, (uint32_t)(c->r[0]));  /* 009a0ee5 MOV dword ptr [0xada7fc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a0eea RET */
}
__attribute__((noinline)) void fn_009a0ef0(X86 *RECOMP_CTX c) {
    {   /* 009a0ef0 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a0ef5u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9a0ef0u; recomp_jump(c, 0x9a0ef5u); return;
}
__attribute__((noinline)) void fn_009a0ef5(X86 *RECOMP_CTX c) {
    wr32(0xada7ccu, (uint32_t)(c->r[0]));  /* 009a0ef5 MOV dword ptr [0xada7cc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a0efa RET */
}
__attribute__((noinline)) void fn_009a0f00(X86 *RECOMP_CTX c) {
    {   /* 009a0f00 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a0f05u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9a0f00u; recomp_jump(c, 0x9a0f05u); return;
}
__attribute__((noinline)) void fn_009a0f05(X86 *RECOMP_CTX c) {
    wr32(0xada774u, (uint32_t)(c->r[0]));  /* 009a0f05 MOV dword ptr [0xada774],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a0f0a RET */
}
__attribute__((noinline)) void fn_009a0f10(X86 *RECOMP_CTX c) {
    {   /* 009a0f10 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a0f15u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9a0f10u; recomp_jump(c, 0x9a0f15u); return;
}
__attribute__((noinline)) void fn_009a0f15(X86 *RECOMP_CTX c) {
    wr32(0xada7f4u, (uint32_t)(c->r[0]));  /* 009a0f15 MOV dword ptr [0xada7f4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a0f1a RET */
}
__attribute__((noinline)) void fn_009a0f20(X86 *RECOMP_CTX c) {
    {   /* 009a0f20 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a0f25u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9a0f20u; recomp_jump(c, 0x9a0f25u); return;
}
__attribute__((noinline)) void fn_009a0f25(X86 *RECOMP_CTX c) {
    wr32(0xada76cu, (uint32_t)(c->r[0]));  /* 009a0f25 MOV dword ptr [0xada76c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a0f2a RET */
}
__attribute__((noinline)) void fn_009a0f30(X86 *RECOMP_CTX c) {
    {   /* 009a0f30 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a0f35u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9a0f30u; recomp_jump(c, 0x9a0f35u); return;
}
__attribute__((noinline)) void fn_009a0f35(X86 *RECOMP_CTX c) {
    wr32(0xada790u, (uint32_t)(c->r[0]));  /* 009a0f35 MOV dword ptr [0xada790],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a0f3a RET */
}
__attribute__((noinline)) void fn_009a0f40(X86 *RECOMP_CTX c) {
    {   /* 009a0f40 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a0f45u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9a0f40u; recomp_jump(c, 0x9a0f45u); return;
}
__attribute__((noinline)) void fn_009a0f45(X86 *RECOMP_CTX c) {
    wr32(0xada7b4u, (uint32_t)(c->r[0]));  /* 009a0f45 MOV dword ptr [0xada7b4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a0f4a RET */
}
__attribute__((noinline)) void fn_009a0f50(X86 *RECOMP_CTX c) {
    {   /* 009a0f50 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a0f55u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9a0f50u; recomp_jump(c, 0x9a0f55u); return;
}
__attribute__((noinline)) void fn_009a0f55(X86 *RECOMP_CTX c) {
    wr32(0xada7b0u, (uint32_t)(c->r[0]));  /* 009a0f55 MOV dword ptr [0xada7b0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a0f5a RET */
}
__attribute__((noinline)) void fn_009a0f60(X86 *RECOMP_CTX c) {
    {   /* 009a0f60 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a0f65u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9a0f60u; recomp_jump(c, 0x9a0f65u); return;
}
__attribute__((noinline)) void fn_009a0f65(X86 *RECOMP_CTX c) {
    wr32(0xada7c8u, (uint32_t)(c->r[0]));  /* 009a0f65 MOV dword ptr [0xada7c8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a0f6a RET */
}
__attribute__((noinline)) void fn_009a0f70(X86 *RECOMP_CTX c) {
    {   /* 009a0f70 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a0f75u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9a0f70u; recomp_jump(c, 0x9a0f75u); return;
}
__attribute__((noinline)) void fn_009a0f75(X86 *RECOMP_CTX c) {
    wr32(0xada7a4u, (uint32_t)(c->r[0]));  /* 009a0f75 MOV dword ptr [0xada7a4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a0f7a RET */
}
__attribute__((noinline)) void fn_009a0f80(X86 *RECOMP_CTX c) {
    {   /* 009a0f80 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a0f85u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9a0f80u; recomp_jump(c, 0x9a0f85u); return;
}
__attribute__((noinline)) void fn_009a0f85(X86 *RECOMP_CTX c) {
    wr32(0xada77cu, (uint32_t)(c->r[0]));  /* 009a0f85 MOV dword ptr [0xada77c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a0f8a RET */
}
__attribute__((noinline)) void fn_009a0f90(X86 *RECOMP_CTX c) {
    {   /* 009a0f90 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a0f95u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9a0f90u; recomp_jump(c, 0x9a0f95u); return;
}
__attribute__((noinline)) void fn_009a0f95(X86 *RECOMP_CTX c) {
    wr32(0xada7d0u, (uint32_t)(c->r[0]));  /* 009a0f95 MOV dword ptr [0xada7d0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a0f9a RET */
}
__attribute__((noinline)) void fn_009a0fa0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xada7e8u;  /* 009a0fa0 MOV ECX,0xada7e8 */
    c->eip = 0x9a0fa5u; recomp_jump(c, 0x6f0c20u); return;  /* 009a0fa5 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009a0fb0(X86 *RECOMP_CTX c) {
    {   /* 009a0fb0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a0fb2 PUSH 0x9ff20c */
        uint32_t v_ = 0x9ff20cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xada7e0u;  /* 009a0fb7 MOV ECX,0xada7e0 */
    {   /* 009a0fbc CALL 0x4042f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a0fc1u);
        recomp_call(c, 0x4042f0u);
    }
    c->eip = 0x9a0fbcu; recomp_jump(c, 0x9a0fc1u); return;
}
__attribute__((noinline)) void fn_009a0fc1(X86 *RECOMP_CTX c) {
    {   /* 009a0fc1 PUSH 0x9e0400 */
        uint32_t v_ = 0x9e0400u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a0fc6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a0fcbu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a0fc6u; recomp_jump(c, 0x9a0fcbu); return;
}
__attribute__((noinline)) void fn_009a0fcb(X86 *RECOMP_CTX c) {
    {   /* 009a0fcb POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a0fcc RET */
}
__attribute__((noinline)) void fn_009a0fd0(X86 *RECOMP_CTX c) {
    {   /* 009a0fd0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a0fd2 PUSH 0x9ff22c */
        uint32_t v_ = 0x9ff22cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xada794u;  /* 009a0fd7 MOV ECX,0xada794 */
    {   /* 009a0fdc CALL 0x4042f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a0fe1u);
        recomp_call(c, 0x4042f0u);
    }
    c->eip = 0x9a0fdcu; recomp_jump(c, 0x9a0fe1u); return;
}
__attribute__((noinline)) void fn_009a0fe1(X86 *RECOMP_CTX c) {
    {   /* 009a0fe1 PUSH 0x9e0410 */
        uint32_t v_ = 0x9e0410u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a0fe6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a0febu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a0fe6u; recomp_jump(c, 0x9a0febu); return;
}
__attribute__((noinline)) void fn_009a0feb(X86 *RECOMP_CTX c) {
    {   /* 009a0feb POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a0fec RET */
}
__attribute__((noinline)) void fn_009a0ff0(X86 *RECOMP_CTX c) {
    {   /* 009a0ff0 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a0ff2 PUSH 0x9ff24c */
        uint32_t v_ = 0x9ff24cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xada7c0u;  /* 009a0ff7 MOV ECX,0xada7c0 */
    {   /* 009a0ffc CALL 0x4042f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a1001u);
        recomp_call(c, 0x4042f0u);
    }
    c->eip = 0x9a0ffcu; recomp_jump(c, 0x9a1001u); return;
}
__attribute__((noinline)) void fn_009a1001(X86 *RECOMP_CTX c) {
    {   /* 009a1001 PUSH 0x9e0420 */
        uint32_t v_ = 0x9e0420u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a1006 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a100bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a1006u; recomp_jump(c, 0x9a100bu); return;
}
__attribute__((noinline)) void fn_009a100b(X86 *RECOMP_CTX c) {
    {   /* 009a100b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a100c RET */
}
__attribute__((noinline)) void fn_009a1010(X86 *RECOMP_CTX c) {
    {   /* 009a1010 PUSH 0x41000000 */
        uint32_t v_ = 0x41000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a1015 PUSH 0x9ff26c */
        uint32_t v_ = 0x9ff26cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xada754u;  /* 009a101a MOV ECX,0xada754 */
    {   /* 009a101f CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a1024u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9a101fu; recomp_jump(c, 0x9a1024u); return;
}
__attribute__((noinline)) void fn_009a1024(X86 *RECOMP_CTX c) {
    {   /* 009a1024 PUSH 0x9e0430 */
        uint32_t v_ = 0x9e0430u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a1029 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a102eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a1029u; recomp_jump(c, 0x9a102eu); return;
}
__attribute__((noinline)) void fn_009a102e(X86 *RECOMP_CTX c) {
    {   /* 009a102e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a102f RET */
}
__attribute__((noinline)) void fn_009a1030(X86 *RECOMP_CTX c) {
    {   /* 009a1030 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a1032 PUSH 0x9ff290 */
        uint32_t v_ = 0x9ff290u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xada7d8u;  /* 009a1037 MOV ECX,0xada7d8 */
    {   /* 009a103c CALL 0x441630 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a1041u);
        recomp_call(c, 0x441630u);
    }
    c->eip = 0x9a103cu; recomp_jump(c, 0x9a1041u); return;
}
__attribute__((noinline)) void fn_009a1041(X86 *RECOMP_CTX c) {
    {   /* 009a1041 PUSH 0x9e0440 */
        uint32_t v_ = 0x9e0440u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a1046 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a104bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a1046u; recomp_jump(c, 0x9a104bu); return;
}
__attribute__((noinline)) void fn_009a104b(X86 *RECOMP_CTX c) {
    {   /* 009a104b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a104c RET */
}
__attribute__((noinline)) void fn_009a1050(X86 *RECOMP_CTX c) {
    {   /* 009a1050 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a1052 PUSH 0x9ff2b0 */
        uint32_t v_ = 0x9ff2b0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xada7ecu;  /* 009a1057 MOV ECX,0xada7ec */
    {   /* 009a105c CALL 0x441630 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a1061u);
        recomp_call(c, 0x441630u);
    }
    c->eip = 0x9a105cu; recomp_jump(c, 0x9a1061u); return;
}
__attribute__((noinline)) void fn_009a1061(X86 *RECOMP_CTX c) {
    {   /* 009a1061 PUSH 0x9e0450 */
        uint32_t v_ = 0x9e0450u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a1066 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a106bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a1066u; recomp_jump(c, 0x9a106bu); return;
}
__attribute__((noinline)) void fn_009a106b(X86 *RECOMP_CTX c) {
    {   /* 009a106b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a106c RET */
}
__attribute__((noinline)) void fn_009a1070(X86 *RECOMP_CTX c) {
    {   /* 009a1070 PUSH 0x40400000 */
        uint32_t v_ = 0x40400000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a1075 PUSH 0x9ff2d4 */
        uint32_t v_ = 0x9ff2d4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xada760u;  /* 009a107a MOV ECX,0xada760 */
    {   /* 009a107f CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a1084u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9a107fu; recomp_jump(c, 0x9a1084u); return;
}
__attribute__((noinline)) void fn_009a1084(X86 *RECOMP_CTX c) {
    {   /* 009a1084 PUSH 0x9e0460 */
        uint32_t v_ = 0x9e0460u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a1089 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a108eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a1089u; recomp_jump(c, 0x9a108eu); return;
}
__attribute__((noinline)) void fn_009a108e(X86 *RECOMP_CTX c) {
    {   /* 009a108e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a108f RET */
}
__attribute__((noinline)) void fn_009a1090(X86 *RECOMP_CTX c) {
    {   /* 009a1090 PUSH 0x41800000 */
        uint32_t v_ = 0x41800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a1095 PUSH 0x9ff2f4 */
        uint32_t v_ = 0x9ff2f4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xada7a8u;  /* 009a109a MOV ECX,0xada7a8 */
    {   /* 009a109f CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a10a4u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9a109fu; recomp_jump(c, 0x9a10a4u); return;
}
__attribute__((noinline)) void fn_009a10a4(X86 *RECOMP_CTX c) {
    {   /* 009a10a4 PUSH 0x9e0470 */
        uint32_t v_ = 0x9e0470u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a10a9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a10aeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a10a9u; recomp_jump(c, 0x9a10aeu); return;
}
__attribute__((noinline)) void fn_009a10ae(X86 *RECOMP_CTX c) {
    {   /* 009a10ae POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a10af RET */
}
__attribute__((noinline)) void fn_009a10b0(X86 *RECOMP_CTX c) {
    {   /* 009a10b0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a10b2 PUSH 0x9ff318 */
        uint32_t v_ = 0x9ff318u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xada74cu;  /* 009a10b7 MOV ECX,0xada74c */
    {   /* 009a10bc CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a10c1u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9a10bcu; recomp_jump(c, 0x9a10c1u); return;
}
__attribute__((noinline)) void fn_009a10c1(X86 *RECOMP_CTX c) {
    {   /* 009a10c1 PUSH 0x9e0480 */
        uint32_t v_ = 0x9e0480u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a10c6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a10cbu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a10c6u; recomp_jump(c, 0x9a10cbu); return;
}
__attribute__((noinline)) void fn_009a10cb(X86 *RECOMP_CTX c) {
    {   /* 009a10cb POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a10cc RET */
}
__attribute__((noinline)) void fn_009a10d0(X86 *RECOMP_CTX c) {
    {   /* 009a10d0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a10d2 PUSH 0x9ff33c */
        uint32_t v_ = 0x9ff33cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xada788u;  /* 009a10d7 MOV ECX,0xada788 */
    {   /* 009a10dc CALL 0x4042f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a10e1u);
        recomp_call(c, 0x4042f0u);
    }
    c->eip = 0x9a10dcu; recomp_jump(c, 0x9a10e1u); return;
}
__attribute__((noinline)) void fn_009a10e1(X86 *RECOMP_CTX c) {
    {   /* 009a10e1 PUSH 0x9e0490 */
        uint32_t v_ = 0x9e0490u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a10e6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a10ebu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a10e6u; recomp_jump(c, 0x9a10ebu); return;
}
__attribute__((noinline)) void fn_009a10eb(X86 *RECOMP_CTX c) {
    {   /* 009a10eb POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a10ec RET */
}
__attribute__((noinline)) void fn_009a10f0(X86 *RECOMP_CTX c) {
    {   /* 009a10f0 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a10f5 PUSH 0x9ff35c */
        uint32_t v_ = 0x9ff35cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xada744u;  /* 009a10fa MOV ECX,0xada744 */
    {   /* 009a10ff CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a1104u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9a10ffu; recomp_jump(c, 0x9a1104u); return;
}
__attribute__((noinline)) void fn_009a1104(X86 *RECOMP_CTX c) {
    {   /* 009a1104 PUSH 0x9e04a0 */
        uint32_t v_ = 0x9e04a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a1109 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a110eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a1109u; recomp_jump(c, 0x9a110eu); return;
}
__attribute__((noinline)) void fn_009a110e(X86 *RECOMP_CTX c) {
    {   /* 009a110e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a110f RET */
}
__attribute__((noinline)) void fn_009a1110(X86 *RECOMP_CTX c) {
    {   /* 009a1110 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a1115 PUSH 0x9ff380 */
        uint32_t v_ = 0x9ff380u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xada7b8u;  /* 009a111a MOV ECX,0xada7b8 */
    {   /* 009a111f CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a1124u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9a111fu; recomp_jump(c, 0x9a1124u); return;
}
__attribute__((noinline)) void fn_009a1124(X86 *RECOMP_CTX c) {
    {   /* 009a1124 PUSH 0x9e04b0 */
        uint32_t v_ = 0x9e04b0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a1129 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a112eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a1129u; recomp_jump(c, 0x9a112eu); return;
}
__attribute__((noinline)) void fn_009a112e(X86 *RECOMP_CTX c) {
    {   /* 009a112e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a112f RET */
}
__attribute__((noinline)) void fn_009a1130(X86 *RECOMP_CTX c) {
    {   /* 009a1130 CALL 0x4a93a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a1135u);
        recomp_call(c, 0x4a93a0u);
    }
    c->eip = 0x9a1130u; recomp_jump(c, 0x9a1135u); return;
}
__attribute__((noinline)) void fn_009a1135(X86 *RECOMP_CTX c) {
    wr8(0xada79cu, (uint8_t)((uint8_t)c->r[0]));  /* 009a1135 MOV byte ptr [0xada79c],AL */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a113a RET */
}
__attribute__((noinline)) void fn_009a1140(X86 *RECOMP_CTX c) {
    {   /* 009a1140 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a1145u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9a1140u; recomp_jump(c, 0x9a1145u); return;
}
__attribute__((noinline)) void fn_009a1145(X86 *RECOMP_CTX c) {
    wr32(0xada840u, (uint32_t)(c->r[0]));  /* 009a1145 MOV dword ptr [0xada840],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a114a RET */
}
__attribute__((noinline)) void fn_009a1150(X86 *RECOMP_CTX c) {
    {   /* 009a1150 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a1155u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9a1150u; recomp_jump(c, 0x9a1155u); return;
}
__attribute__((noinline)) void fn_009a1155(X86 *RECOMP_CTX c) {
    wr32(0xada824u, (uint32_t)(c->r[0]));  /* 009a1155 MOV dword ptr [0xada824],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a115a RET */
}
__attribute__((noinline)) void fn_009a1160(X86 *RECOMP_CTX c) {
    {   /* 009a1160 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a1165u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9a1160u; recomp_jump(c, 0x9a1165u); return;
}
__attribute__((noinline)) void fn_009a1165(X86 *RECOMP_CTX c) {
    wr32(0xada83cu, (uint32_t)(c->r[0]));  /* 009a1165 MOV dword ptr [0xada83c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a116a RET */
}
__attribute__((noinline)) void fn_009a1170(X86 *RECOMP_CTX c) {
    {   /* 009a1170 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a1175u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9a1170u; recomp_jump(c, 0x9a1175u); return;
}
__attribute__((noinline)) void fn_009a1175(X86 *RECOMP_CTX c) {
    wr32(0xada864u, (uint32_t)(c->r[0]));  /* 009a1175 MOV dword ptr [0xada864],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a117a RET */
}
__attribute__((noinline)) void fn_009a1180(X86 *RECOMP_CTX c) {
    {   /* 009a1180 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a1185u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9a1180u; recomp_jump(c, 0x9a1185u); return;
}
__attribute__((noinline)) void fn_009a1185(X86 *RECOMP_CTX c) {
    wr32(0xada848u, (uint32_t)(c->r[0]));  /* 009a1185 MOV dword ptr [0xada848],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a118a RET */
}
__attribute__((noinline)) void fn_009a1190(X86 *RECOMP_CTX c) {
    {   /* 009a1190 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a1195u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9a1190u; recomp_jump(c, 0x9a1195u); return;
}
__attribute__((noinline)) void fn_009a1195(X86 *RECOMP_CTX c) {
    wr32(0xada820u, (uint32_t)(c->r[0]));  /* 009a1195 MOV dword ptr [0xada820],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a119a RET */
}
__attribute__((noinline)) void fn_009a11a0(X86 *RECOMP_CTX c) {
    {   /* 009a11a0 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a11a5u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9a11a0u; recomp_jump(c, 0x9a11a5u); return;
}
__attribute__((noinline)) void fn_009a11a5(X86 *RECOMP_CTX c) {
    wr32(0xadab08u, (uint32_t)(c->r[0]));  /* 009a11a5 MOV dword ptr [0xadab08],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a11aa RET */
}
__attribute__((noinline)) void fn_009a11b0(X86 *RECOMP_CTX c) {
    {   /* 009a11b0 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a11b5u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9a11b0u; recomp_jump(c, 0x9a11b5u); return;
}
__attribute__((noinline)) void fn_009a11b5(X86 *RECOMP_CTX c) {
    wr32(0xada82cu, (uint32_t)(c->r[0]));  /* 009a11b5 MOV dword ptr [0xada82c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a11ba RET */
}
__attribute__((noinline)) void fn_009a11c0(X86 *RECOMP_CTX c) {
    {   /* 009a11c0 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a11c5u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9a11c0u; recomp_jump(c, 0x9a11c5u); return;
}
__attribute__((noinline)) void fn_009a11c5(X86 *RECOMP_CTX c) {
    wr32(0xada834u, (uint32_t)(c->r[0]));  /* 009a11c5 MOV dword ptr [0xada834],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a11ca RET */
}
__attribute__((noinline)) void fn_009a11d0(X86 *RECOMP_CTX c) {
    {   /* 009a11d0 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a11d5u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9a11d0u; recomp_jump(c, 0x9a11d5u); return;
}
__attribute__((noinline)) void fn_009a11d5(X86 *RECOMP_CTX c) {
    wr32(0xadab0cu, (uint32_t)(c->r[0]));  /* 009a11d5 MOV dword ptr [0xadab0c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a11da RET */
}
__attribute__((noinline)) void fn_009a11e0(X86 *RECOMP_CTX c) {
    {   /* 009a11e0 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a11e5u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9a11e0u; recomp_jump(c, 0x9a11e5u); return;
}
__attribute__((noinline)) void fn_009a11e5(X86 *RECOMP_CTX c) {
    wr32(0xada85cu, (uint32_t)(c->r[0]));  /* 009a11e5 MOV dword ptr [0xada85c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a11ea RET */
}
__attribute__((noinline)) void fn_009a11f0(X86 *RECOMP_CTX c) {
    {   /* 009a11f0 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a11f5u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9a11f0u; recomp_jump(c, 0x9a11f5u); return;
}
__attribute__((noinline)) void fn_009a11f5(X86 *RECOMP_CTX c) {
    wr32(0xada830u, (uint32_t)(c->r[0]));  /* 009a11f5 MOV dword ptr [0xada830],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a11fa RET */
}
__attribute__((noinline)) void fn_009a1200(X86 *RECOMP_CTX c) {
    {   /* 009a1200 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a1205u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9a1200u; recomp_jump(c, 0x9a1205u); return;
}
__attribute__((noinline)) void fn_009a1205(X86 *RECOMP_CTX c) {
    wr32(0xadab04u, (uint32_t)(c->r[0]));  /* 009a1205 MOV dword ptr [0xadab04],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a120a RET */
}
__attribute__((noinline)) void fn_009a1210(X86 *RECOMP_CTX c) {
    {   /* 009a1210 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a1215u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9a1210u; recomp_jump(c, 0x9a1215u); return;
}
__attribute__((noinline)) void fn_009a1215(X86 *RECOMP_CTX c) {
    wr32(0xada828u, (uint32_t)(c->r[0]));  /* 009a1215 MOV dword ptr [0xada828],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a121a RET */
}
__attribute__((noinline)) void fn_009a1220(X86 *RECOMP_CTX c) {
    {   /* 009a1220 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a1225u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9a1220u; recomp_jump(c, 0x9a1225u); return;
}
__attribute__((noinline)) void fn_009a1225(X86 *RECOMP_CTX c) {
    wr32(0xada844u, (uint32_t)(c->r[0]));  /* 009a1225 MOV dword ptr [0xada844],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a122a RET */
}
__attribute__((noinline)) void fn_009a1230(X86 *RECOMP_CTX c) {
    {   /* 009a1230 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a1235u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9a1230u; recomp_jump(c, 0x9a1235u); return;
}
__attribute__((noinline)) void fn_009a1235(X86 *RECOMP_CTX c) {
    wr32(0xada854u, (uint32_t)(c->r[0]));  /* 009a1235 MOV dword ptr [0xada854],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a123a RET */
}
__attribute__((noinline)) void fn_009a1240(X86 *RECOMP_CTX c) {
    {   /* 009a1240 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a1245u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9a1240u; recomp_jump(c, 0x9a1245u); return;
}
__attribute__((noinline)) void fn_009a1245(X86 *RECOMP_CTX c) {
    wr32(0xada850u, (uint32_t)(c->r[0]));  /* 009a1245 MOV dword ptr [0xada850],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a124a RET */
}
__attribute__((noinline)) void fn_009a1250(X86 *RECOMP_CTX c) {
    {   /* 009a1250 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a1255u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9a1250u; recomp_jump(c, 0x9a1255u); return;
}
__attribute__((noinline)) void fn_009a1255(X86 *RECOMP_CTX c) {
    wr32(0xada858u, (uint32_t)(c->r[0]));  /* 009a1255 MOV dword ptr [0xada858],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a125a RET */
}
__attribute__((noinline)) void fn_009a1260(X86 *RECOMP_CTX c) {
    {   /* 009a1260 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a1265u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9a1260u; recomp_jump(c, 0x9a1265u); return;
}
__attribute__((noinline)) void fn_009a1265(X86 *RECOMP_CTX c) {
    wr32(0xada84cu, (uint32_t)(c->r[0]));  /* 009a1265 MOV dword ptr [0xada84c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a126a RET */
}
__attribute__((noinline)) void fn_009a1270(X86 *RECOMP_CTX c) {
    {   /* 009a1270 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a1275u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9a1270u; recomp_jump(c, 0x9a1275u); return;
}
__attribute__((noinline)) void fn_009a1275(X86 *RECOMP_CTX c) {
    wr32(0xada838u, (uint32_t)(c->r[0]));  /* 009a1275 MOV dword ptr [0xada838],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a127a RET */
}
__attribute__((noinline)) void fn_009a1280(X86 *RECOMP_CTX c) {
    {   /* 009a1280 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a1285u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9a1280u; recomp_jump(c, 0x9a1285u); return;
}
__attribute__((noinline)) void fn_009a1285(X86 *RECOMP_CTX c) {
    wr32(0xada860u, (uint32_t)(c->r[0]));  /* 009a1285 MOV dword ptr [0xada860],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a128a RET */
}
__attribute__((noinline)) void fn_009a1290(X86 *RECOMP_CTX c) {
    c->r[1] = 0xadab00u;  /* 009a1290 MOV ECX,0xadab00 */
    c->eip = 0x9a1295u; recomp_jump(c, 0x6f0c20u); return;  /* 009a1295 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009a12a0(X86 *RECOMP_CTX c) {
    {   /* 009a12a0 PUSH 0xb49394 */
        uint32_t v_ = 0xb49394u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a12a5 PUSH 0x9ffac0 */
        uint32_t v_ = 0x9ffac0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xada818u;  /* 009a12aa MOV ECX,0xada818 */
    {   /* 009a12af CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a12b4u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9a12afu; recomp_jump(c, 0x9a12b4u); return;
}
__attribute__((noinline)) void fn_009a12b4(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a12b4 RET */
}
__attribute__((noinline)) void fn_009a12c0(X86 *RECOMP_CTX c) {
    {   /* 009a12c0 PUSH 0x25 */
        uint32_t v_ = 0x25u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xada808u;  /* 009a12c2 MOV ECX,0xada808 */
    {   /* 009a12c7 CALL 0x4aaf70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a12ccu);
        recomp_call(c, 0x4aaf70u);
    }
    c->eip = 0x9a12c7u; recomp_jump(c, 0x9a12ccu); return;
}
__attribute__((noinline)) void fn_009a12cc(X86 *RECOMP_CTX c) {
    {   /* 009a12cc PUSH 0x9e04d0 */
        uint32_t v_ = 0x9e04d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a12d1 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a12d6u);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a12d1u; recomp_jump(c, 0x9a12d6u); return;
}
__attribute__((noinline)) void fn_009a12d6(X86 *RECOMP_CTX c) {
    {   /* 009a12d6 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a12d7 RET */
}
__attribute__((noinline)) void fn_009a12e0(X86 *RECOMP_CTX c) {
    {   /* 009a12e0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xada880u;  /* 009a12e2 MOV ECX,0xada880 */
    {   /* 009a12e7 CALL 0x702600 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a12ecu);
        recomp_call(c, 0x702600u);
    }
    c->eip = 0x9a12e7u; recomp_jump(c, 0x9a12ecu); return;
}
__attribute__((noinline)) void fn_009a12ec(X86 *RECOMP_CTX c) {
    {   /* 009a12ec PUSH 0x9e04c0 */
        uint32_t v_ = 0x9e04c0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a12f1 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a12f6u);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a12f1u; recomp_jump(c, 0x9a12f6u); return;
}
__attribute__((noinline)) void fn_009a12f6(X86 *RECOMP_CTX c) {
    {   /* 009a12f6 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a12f7 RET */
}
__attribute__((noinline)) void fn_009a1300(X86 *RECOMP_CTX c) {
    {   /* 009a1300 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a1305u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9a1300u; recomp_jump(c, 0x9a1305u); return;
}
__attribute__((noinline)) void fn_009a1305(X86 *RECOMP_CTX c) {
    wr32(0xadab30u, (uint32_t)(c->r[0]));  /* 009a1305 MOV dword ptr [0xadab30],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a130a RET */
}
__attribute__((noinline)) void fn_009a1310(X86 *RECOMP_CTX c) {
    {   /* 009a1310 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a1315u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9a1310u; recomp_jump(c, 0x9a1315u); return;
}
__attribute__((noinline)) void fn_009a1315(X86 *RECOMP_CTX c) {
    wr32(0xadab14u, (uint32_t)(c->r[0]));  /* 009a1315 MOV dword ptr [0xadab14],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a131a RET */
}
__attribute__((noinline)) void fn_009a1320(X86 *RECOMP_CTX c) {
    {   /* 009a1320 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a1325u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9a1320u; recomp_jump(c, 0x9a1325u); return;
}
__attribute__((noinline)) void fn_009a1325(X86 *RECOMP_CTX c) {
    wr32(0xadab2cu, (uint32_t)(c->r[0]));  /* 009a1325 MOV dword ptr [0xadab2c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a132a RET */
}
__attribute__((noinline)) void fn_009a1330(X86 *RECOMP_CTX c) {
    {   /* 009a1330 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a1335u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9a1330u; recomp_jump(c, 0x9a1335u); return;
}
__attribute__((noinline)) void fn_009a1335(X86 *RECOMP_CTX c) {
    wr32(0xadab54u, (uint32_t)(c->r[0]));  /* 009a1335 MOV dword ptr [0xadab54],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a133a RET */
}
__attribute__((noinline)) void fn_009a1340(X86 *RECOMP_CTX c) {
    {   /* 009a1340 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a1345u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9a1340u; recomp_jump(c, 0x9a1345u); return;
}
__attribute__((noinline)) void fn_009a1345(X86 *RECOMP_CTX c) {
    wr32(0xadab38u, (uint32_t)(c->r[0]));  /* 009a1345 MOV dword ptr [0xadab38],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a134a RET */
}
__attribute__((noinline)) void fn_009a1350(X86 *RECOMP_CTX c) {
    {   /* 009a1350 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a1355u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9a1350u; recomp_jump(c, 0x9a1355u); return;
}
__attribute__((noinline)) void fn_009a1355(X86 *RECOMP_CTX c) {
    wr32(0xadab10u, (uint32_t)(c->r[0]));  /* 009a1355 MOV dword ptr [0xadab10],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a135a RET */
}
__attribute__((noinline)) void fn_009a1360(X86 *RECOMP_CTX c) {
    {   /* 009a1360 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a1365u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9a1360u; recomp_jump(c, 0x9a1365u); return;
}
__attribute__((noinline)) void fn_009a1365(X86 *RECOMP_CTX c) {
    wr32(0xadab60u, (uint32_t)(c->r[0]));  /* 009a1365 MOV dword ptr [0xadab60],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a136a RET */
}
__attribute__((noinline)) void fn_009a1370(X86 *RECOMP_CTX c) {
    {   /* 009a1370 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a1375u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9a1370u; recomp_jump(c, 0x9a1375u); return;
}
__attribute__((noinline)) void fn_009a1375(X86 *RECOMP_CTX c) {
    wr32(0xadab1cu, (uint32_t)(c->r[0]));  /* 009a1375 MOV dword ptr [0xadab1c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a137a RET */
}
__attribute__((noinline)) void fn_009a1380(X86 *RECOMP_CTX c) {
    {   /* 009a1380 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a1385u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9a1380u; recomp_jump(c, 0x9a1385u); return;
}
__attribute__((noinline)) void fn_009a1385(X86 *RECOMP_CTX c) {
    wr32(0xadab24u, (uint32_t)(c->r[0]));  /* 009a1385 MOV dword ptr [0xadab24],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a138a RET */
}
__attribute__((noinline)) void fn_009a1390(X86 *RECOMP_CTX c) {
    {   /* 009a1390 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a1395u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9a1390u; recomp_jump(c, 0x9a1395u); return;
}
__attribute__((noinline)) void fn_009a1395(X86 *RECOMP_CTX c) {
    wr32(0xadab64u, (uint32_t)(c->r[0]));  /* 009a1395 MOV dword ptr [0xadab64],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a139a RET */
}
__attribute__((noinline)) void fn_009a13a0(X86 *RECOMP_CTX c) {
    {   /* 009a13a0 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a13a5u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9a13a0u; recomp_jump(c, 0x9a13a5u); return;
}
__attribute__((noinline)) void fn_009a13a5(X86 *RECOMP_CTX c) {
    wr32(0xadab4cu, (uint32_t)(c->r[0]));  /* 009a13a5 MOV dword ptr [0xadab4c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a13aa RET */
}
__attribute__((noinline)) void fn_009a13b0(X86 *RECOMP_CTX c) {
    {   /* 009a13b0 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a13b5u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9a13b0u; recomp_jump(c, 0x9a13b5u); return;
}
__attribute__((noinline)) void fn_009a13b5(X86 *RECOMP_CTX c) {
    wr32(0xadab20u, (uint32_t)(c->r[0]));  /* 009a13b5 MOV dword ptr [0xadab20],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a13ba RET */
}
__attribute__((noinline)) void fn_009a13c0(X86 *RECOMP_CTX c) {
    {   /* 009a13c0 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a13c5u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9a13c0u; recomp_jump(c, 0x9a13c5u); return;
}
__attribute__((noinline)) void fn_009a13c5(X86 *RECOMP_CTX c) {
    wr32(0xadab5cu, (uint32_t)(c->r[0]));  /* 009a13c5 MOV dword ptr [0xadab5c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a13ca RET */
}
__attribute__((noinline)) void fn_009a13d0(X86 *RECOMP_CTX c) {
    {   /* 009a13d0 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a13d5u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9a13d0u; recomp_jump(c, 0x9a13d5u); return;
}
__attribute__((noinline)) void fn_009a13d5(X86 *RECOMP_CTX c) {
    wr32(0xadab18u, (uint32_t)(c->r[0]));  /* 009a13d5 MOV dword ptr [0xadab18],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a13da RET */
}
__attribute__((noinline)) void fn_009a13e0(X86 *RECOMP_CTX c) {
    {   /* 009a13e0 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a13e5u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9a13e0u; recomp_jump(c, 0x9a13e5u); return;
}
__attribute__((noinline)) void fn_009a13e5(X86 *RECOMP_CTX c) {
    wr32(0xadab34u, (uint32_t)(c->r[0]));  /* 009a13e5 MOV dword ptr [0xadab34],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a13ea RET */
}
__attribute__((noinline)) void fn_009a13f0(X86 *RECOMP_CTX c) {
    {   /* 009a13f0 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a13f5u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9a13f0u; recomp_jump(c, 0x9a13f5u); return;
}
__attribute__((noinline)) void fn_009a13f5(X86 *RECOMP_CTX c) {
    wr32(0xadab44u, (uint32_t)(c->r[0]));  /* 009a13f5 MOV dword ptr [0xadab44],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a13fa RET */
}
__attribute__((noinline)) void fn_009a1400(X86 *RECOMP_CTX c) {
    {   /* 009a1400 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a1405u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9a1400u; recomp_jump(c, 0x9a1405u); return;
}
__attribute__((noinline)) void fn_009a1405(X86 *RECOMP_CTX c) {
    wr32(0xadab40u, (uint32_t)(c->r[0]));  /* 009a1405 MOV dword ptr [0xadab40],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a140a RET */
}
__attribute__((noinline)) void fn_009a1410(X86 *RECOMP_CTX c) {
    {   /* 009a1410 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a1415u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9a1410u; recomp_jump(c, 0x9a1415u); return;
}
__attribute__((noinline)) void fn_009a1415(X86 *RECOMP_CTX c) {
    wr32(0xadab48u, (uint32_t)(c->r[0]));  /* 009a1415 MOV dword ptr [0xadab48],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a141a RET */
}
__attribute__((noinline)) void fn_009a1420(X86 *RECOMP_CTX c) {
    {   /* 009a1420 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a1425u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9a1420u; recomp_jump(c, 0x9a1425u); return;
}
__attribute__((noinline)) void fn_009a1425(X86 *RECOMP_CTX c) {
    wr32(0xadab3cu, (uint32_t)(c->r[0]));  /* 009a1425 MOV dword ptr [0xadab3c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a142a RET */
}
__attribute__((noinline)) void fn_009a1430(X86 *RECOMP_CTX c) {
    {   /* 009a1430 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a1435u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9a1430u; recomp_jump(c, 0x9a1435u); return;
}
__attribute__((noinline)) void fn_009a1435(X86 *RECOMP_CTX c) {
    wr32(0xadab28u, (uint32_t)(c->r[0]));  /* 009a1435 MOV dword ptr [0xadab28],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a143a RET */
}
__attribute__((noinline)) void fn_009a1440(X86 *RECOMP_CTX c) {
    {   /* 009a1440 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a1445u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9a1440u; recomp_jump(c, 0x9a1445u); return;
}
__attribute__((noinline)) void fn_009a1445(X86 *RECOMP_CTX c) {
    wr32(0xadab50u, (uint32_t)(c->r[0]));  /* 009a1445 MOV dword ptr [0xadab50],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a144a RET */
}
__attribute__((noinline)) void fn_009a1450(X86 *RECOMP_CTX c) {
    c->r[1] = 0xadab58u;  /* 009a1450 MOV ECX,0xadab58 */
    c->eip = 0x9a1455u; recomp_jump(c, 0x6f0c20u); return;  /* 009a1455 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009a1460(X86 *RECOMP_CTX c) {
    {   /* 009a1460 PUSH 0x9ef6b4 */
        uint32_t v_ = 0x9ef6b4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a1465 PUSH 0xa00194 */
        uint32_t v_ = 0xa00194u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadab78u;  /* 009a146a MOV ECX,0xadab78 */
    {   /* 009a146f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a1474u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9a146fu; recomp_jump(c, 0x9a1474u); return;
}
__attribute__((noinline)) void fn_009a1474(X86 *RECOMP_CTX c) {
    {   /* 009a1474 PUSH 0x9e04e0 */
        uint32_t v_ = 0x9e04e0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a1479 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a147eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a1479u; recomp_jump(c, 0x9a147eu); return;
}
__attribute__((noinline)) void fn_009a147e(X86 *RECOMP_CTX c) {
    {   /* 009a147e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a147f RET */
}
__attribute__((noinline)) void fn_009a1480(X86 *RECOMP_CTX c) {
    {   /* 009a1480 PUSH 0xa001bc */
        uint32_t v_ = 0xa001bcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a1485 PUSH 0xa001a8 */
        uint32_t v_ = 0xa001a8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadab88u;  /* 009a148a MOV ECX,0xadab88 */
    {   /* 009a148f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a1494u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9a148fu; recomp_jump(c, 0x9a1494u); return;
}
__attribute__((noinline)) void fn_009a1494(X86 *RECOMP_CTX c) {
    {   /* 009a1494 PUSH 0x9e04f0 */
        uint32_t v_ = 0x9e04f0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a1499 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a149eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a1499u; recomp_jump(c, 0x9a149eu); return;
}
__attribute__((noinline)) void fn_009a149e(X86 *RECOMP_CTX c) {
    {   /* 009a149e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a149f RET */
}
__attribute__((noinline)) void fn_009a14a0(X86 *RECOMP_CTX c) {
    {   /* 009a14a0 PUSH 0x5 */
        uint32_t v_ = 0x5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a14a2 PUSH 0xa001c4 */
        uint32_t v_ = 0xa001c4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadab90u;  /* 009a14a7 MOV ECX,0xadab90 */
    {   /* 009a14ac CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a14b1u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x9a14acu; recomp_jump(c, 0x9a14b1u); return;
}
__attribute__((noinline)) void fn_009a14b1(X86 *RECOMP_CTX c) {
    {   /* 009a14b1 PUSH 0x9e0500 */
        uint32_t v_ = 0x9e0500u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a14b6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a14bbu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a14b6u; recomp_jump(c, 0x9a14bbu); return;
}
__attribute__((noinline)) void fn_009a14bb(X86 *RECOMP_CTX c) {
    {   /* 009a14bb POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a14bc RET */
}
__attribute__((noinline)) void fn_009a14c0(X86 *RECOMP_CTX c) {
    {   /* 009a14c0 PUSH 0x1e */
        uint32_t v_ = 0x1eu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a14c2 PUSH 0xa001d8 */
        uint32_t v_ = 0xa001d8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadab68u;  /* 009a14c7 MOV ECX,0xadab68 */
    {   /* 009a14cc CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a14d1u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x9a14ccu; recomp_jump(c, 0x9a14d1u); return;
}
__attribute__((noinline)) void fn_009a14d1(X86 *RECOMP_CTX c) {
    {   /* 009a14d1 PUSH 0x9e0510 */
        uint32_t v_ = 0x9e0510u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a14d6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a14dbu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a14d6u; recomp_jump(c, 0x9a14dbu); return;
}
__attribute__((noinline)) void fn_009a14db(X86 *RECOMP_CTX c) {
    {   /* 009a14db POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a14dc RET */
}
__attribute__((noinline)) void fn_009a14e0(X86 *RECOMP_CTX c) {
    {   /* 009a14e0 PUSH 0xf */
        uint32_t v_ = 0xfu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a14e2 PUSH 0xa001ec */
        uint32_t v_ = 0xa001ecu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadab98u;  /* 009a14e7 MOV ECX,0xadab98 */
    {   /* 009a14ec CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a14f1u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x9a14ecu; recomp_jump(c, 0x9a14f1u); return;
}
__attribute__((noinline)) void fn_009a14f1(X86 *RECOMP_CTX c) {
    {   /* 009a14f1 PUSH 0x9e0520 */
        uint32_t v_ = 0x9e0520u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a14f6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a14fbu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a14f6u; recomp_jump(c, 0x9a14fbu); return;
}
__attribute__((noinline)) void fn_009a14fb(X86 *RECOMP_CTX c) {
    {   /* 009a14fb POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a14fc RET */
}
__attribute__((noinline)) void fn_009a1500(X86 *RECOMP_CTX c) {
    {   /* 009a1500 PUSH 0x5 */
        uint32_t v_ = 0x5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a1502 PUSH 0xa00200 */
        uint32_t v_ = 0xa00200u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadab70u;  /* 009a1507 MOV ECX,0xadab70 */
    {   /* 009a150c CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a1511u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x9a150cu; recomp_jump(c, 0x9a1511u); return;
}
__attribute__((noinline)) void fn_009a1511(X86 *RECOMP_CTX c) {
    {   /* 009a1511 PUSH 0x9e0530 */
        uint32_t v_ = 0x9e0530u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a1516 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a151bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a1516u; recomp_jump(c, 0x9a151bu); return;
}
__attribute__((noinline)) void fn_009a151b(X86 *RECOMP_CTX c) {
    {   /* 009a151b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a151c RET */
}
__attribute__((noinline)) void fn_009a1520(X86 *RECOMP_CTX c) {
    {   /* 009a1520 PUSH 0x14 */
        uint32_t v_ = 0x14u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a1522 PUSH 0xa00218 */
        uint32_t v_ = 0xa00218u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadaba0u;  /* 009a1527 MOV ECX,0xadaba0 */
    {   /* 009a152c CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a1531u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x9a152cu; recomp_jump(c, 0x9a1531u); return;
}
__attribute__((noinline)) void fn_009a1531(X86 *RECOMP_CTX c) {
    {   /* 009a1531 PUSH 0x9e0540 */
        uint32_t v_ = 0x9e0540u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a1536 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a153bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a1536u; recomp_jump(c, 0x9a153bu); return;
}
__attribute__((noinline)) void fn_009a153b(X86 *RECOMP_CTX c) {
    {   /* 009a153b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a153c RET */
}
__attribute__((noinline)) void fn_009a1540(X86 *RECOMP_CTX c) {
    {   /* 009a1540 PUSH 0xf */
        uint32_t v_ = 0xfu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a1542 PUSH 0xa0022c */
        uint32_t v_ = 0xa0022cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadab80u;  /* 009a1547 MOV ECX,0xadab80 */
    {   /* 009a154c CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a1551u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x9a154cu; recomp_jump(c, 0x9a1551u); return;
}
__attribute__((noinline)) void fn_009a1551(X86 *RECOMP_CTX c) {
    {   /* 009a1551 PUSH 0x9e0550 */
        uint32_t v_ = 0x9e0550u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a1556 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a155bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a1556u; recomp_jump(c, 0x9a155bu); return;
}
__attribute__((noinline)) void fn_009a155b(X86 *RECOMP_CTX c) {
    {   /* 009a155b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a155c RET */
}
__attribute__((noinline)) void fn_009a1560(X86 *RECOMP_CTX c) {
    {   /* 009a1560 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a1565u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9a1560u; recomp_jump(c, 0x9a1565u); return;
}
__attribute__((noinline)) void fn_009a1565(X86 *RECOMP_CTX c) {
    wr32(0xadabc8u, (uint32_t)(c->r[0]));  /* 009a1565 MOV dword ptr [0xadabc8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a156a RET */
}
__attribute__((noinline)) void fn_009a1570(X86 *RECOMP_CTX c) {
    {   /* 009a1570 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a1575u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9a1570u; recomp_jump(c, 0x9a1575u); return;
}
__attribute__((noinline)) void fn_009a1575(X86 *RECOMP_CTX c) {
    wr32(0xadabacu, (uint32_t)(c->r[0]));  /* 009a1575 MOV dword ptr [0xadabac],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a157a RET */
}
__attribute__((noinline)) void fn_009a1580(X86 *RECOMP_CTX c) {
    {   /* 009a1580 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a1585u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9a1580u; recomp_jump(c, 0x9a1585u); return;
}
__attribute__((noinline)) void fn_009a1585(X86 *RECOMP_CTX c) {
    wr32(0xadabc4u, (uint32_t)(c->r[0]));  /* 009a1585 MOV dword ptr [0xadabc4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a158a RET */
}
__attribute__((noinline)) void fn_009a1590(X86 *RECOMP_CTX c) {
    {   /* 009a1590 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a1595u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9a1590u; recomp_jump(c, 0x9a1595u); return;
}
__attribute__((noinline)) void fn_009a1595(X86 *RECOMP_CTX c) {
    wr32(0xadabecu, (uint32_t)(c->r[0]));  /* 009a1595 MOV dword ptr [0xadabec],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a159a RET */
}
__attribute__((noinline)) void fn_009a15a0(X86 *RECOMP_CTX c) {
    {   /* 009a15a0 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a15a5u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9a15a0u; recomp_jump(c, 0x9a15a5u); return;
}
__attribute__((noinline)) void fn_009a15a5(X86 *RECOMP_CTX c) {
    wr32(0xadabd0u, (uint32_t)(c->r[0]));  /* 009a15a5 MOV dword ptr [0xadabd0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a15aa RET */
}
__attribute__((noinline)) void fn_009a15b0(X86 *RECOMP_CTX c) {
    {   /* 009a15b0 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a15b5u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9a15b0u; recomp_jump(c, 0x9a15b5u); return;
}
__attribute__((noinline)) void fn_009a15b5(X86 *RECOMP_CTX c) {
    wr32(0xadaba8u, (uint32_t)(c->r[0]));  /* 009a15b5 MOV dword ptr [0xadaba8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a15ba RET */
}
__attribute__((noinline)) void fn_009a15c0(X86 *RECOMP_CTX c) {
    {   /* 009a15c0 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a15c5u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9a15c0u; recomp_jump(c, 0x9a15c5u); return;
}
__attribute__((noinline)) void fn_009a15c5(X86 *RECOMP_CTX c) {
    wr32(0xadabf8u, (uint32_t)(c->r[0]));  /* 009a15c5 MOV dword ptr [0xadabf8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a15ca RET */
}
__attribute__((noinline)) void fn_009a15d0(X86 *RECOMP_CTX c) {
    {   /* 009a15d0 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a15d5u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9a15d0u; recomp_jump(c, 0x9a15d5u); return;
}
__attribute__((noinline)) void fn_009a15d5(X86 *RECOMP_CTX c) {
    wr32(0xadabb4u, (uint32_t)(c->r[0]));  /* 009a15d5 MOV dword ptr [0xadabb4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a15da RET */
}
__attribute__((noinline)) void fn_009a15e0(X86 *RECOMP_CTX c) {
    {   /* 009a15e0 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a15e5u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9a15e0u; recomp_jump(c, 0x9a15e5u); return;
}
__attribute__((noinline)) void fn_009a15e5(X86 *RECOMP_CTX c) {
    wr32(0xadabbcu, (uint32_t)(c->r[0]));  /* 009a15e5 MOV dword ptr [0xadabbc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a15ea RET */
}
__attribute__((noinline)) void fn_009a15f0(X86 *RECOMP_CTX c) {
    {   /* 009a15f0 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a15f5u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9a15f0u; recomp_jump(c, 0x9a15f5u); return;
}
__attribute__((noinline)) void fn_009a15f5(X86 *RECOMP_CTX c) {
    wr32(0xadabfcu, (uint32_t)(c->r[0]));  /* 009a15f5 MOV dword ptr [0xadabfc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a15fa RET */
}
__attribute__((noinline)) void fn_009a1600(X86 *RECOMP_CTX c) {
    {   /* 009a1600 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a1605u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9a1600u; recomp_jump(c, 0x9a1605u); return;
}
__attribute__((noinline)) void fn_009a1605(X86 *RECOMP_CTX c) {
    wr32(0xadabe4u, (uint32_t)(c->r[0]));  /* 009a1605 MOV dword ptr [0xadabe4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a160a RET */
}
__attribute__((noinline)) void fn_009a1610(X86 *RECOMP_CTX c) {
    {   /* 009a1610 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a1615u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9a1610u; recomp_jump(c, 0x9a1615u); return;
}
__attribute__((noinline)) void fn_009a1615(X86 *RECOMP_CTX c) {
    wr32(0xadabb8u, (uint32_t)(c->r[0]));  /* 009a1615 MOV dword ptr [0xadabb8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a161a RET */
}
__attribute__((noinline)) void fn_009a1620(X86 *RECOMP_CTX c) {
    {   /* 009a1620 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a1625u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9a1620u; recomp_jump(c, 0x9a1625u); return;
}
__attribute__((noinline)) void fn_009a1625(X86 *RECOMP_CTX c) {
    wr32(0xadabf4u, (uint32_t)(c->r[0]));  /* 009a1625 MOV dword ptr [0xadabf4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a162a RET */
}
__attribute__((noinline)) void fn_009a1630(X86 *RECOMP_CTX c) {
    {   /* 009a1630 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a1635u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9a1630u; recomp_jump(c, 0x9a1635u); return;
}
__attribute__((noinline)) void fn_009a1635(X86 *RECOMP_CTX c) {
    wr32(0xadabb0u, (uint32_t)(c->r[0]));  /* 009a1635 MOV dword ptr [0xadabb0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a163a RET */
}
__attribute__((noinline)) void fn_009a1640(X86 *RECOMP_CTX c) {
    {   /* 009a1640 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a1645u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9a1640u; recomp_jump(c, 0x9a1645u); return;
}
__attribute__((noinline)) void fn_009a1645(X86 *RECOMP_CTX c) {
    wr32(0xadabccu, (uint32_t)(c->r[0]));  /* 009a1645 MOV dword ptr [0xadabcc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a164a RET */
}
__attribute__((noinline)) void fn_009a1650(X86 *RECOMP_CTX c) {
    {   /* 009a1650 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a1655u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9a1650u; recomp_jump(c, 0x9a1655u); return;
}
__attribute__((noinline)) void fn_009a1655(X86 *RECOMP_CTX c) {
    wr32(0xadabdcu, (uint32_t)(c->r[0]));  /* 009a1655 MOV dword ptr [0xadabdc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a165a RET */
}
__attribute__((noinline)) void fn_009a1660(X86 *RECOMP_CTX c) {
    {   /* 009a1660 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a1665u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9a1660u; recomp_jump(c, 0x9a1665u); return;
}
__attribute__((noinline)) void fn_009a1665(X86 *RECOMP_CTX c) {
    wr32(0xadabd8u, (uint32_t)(c->r[0]));  /* 009a1665 MOV dword ptr [0xadabd8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a166a RET */
}
__attribute__((noinline)) void fn_009a1670(X86 *RECOMP_CTX c) {
    {   /* 009a1670 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a1675u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9a1670u; recomp_jump(c, 0x9a1675u); return;
}
__attribute__((noinline)) void fn_009a1675(X86 *RECOMP_CTX c) {
    wr32(0xadabe0u, (uint32_t)(c->r[0]));  /* 009a1675 MOV dword ptr [0xadabe0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a167a RET */
}
__attribute__((noinline)) void fn_009a1680(X86 *RECOMP_CTX c) {
    {   /* 009a1680 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a1685u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9a1680u; recomp_jump(c, 0x9a1685u); return;
}
__attribute__((noinline)) void fn_009a1685(X86 *RECOMP_CTX c) {
    wr32(0xadabd4u, (uint32_t)(c->r[0]));  /* 009a1685 MOV dword ptr [0xadabd4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a168a RET */
}
__attribute__((noinline)) void fn_009a1690(X86 *RECOMP_CTX c) {
    {   /* 009a1690 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a1695u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9a1690u; recomp_jump(c, 0x9a1695u); return;
}
__attribute__((noinline)) void fn_009a1695(X86 *RECOMP_CTX c) {
    wr32(0xadabc0u, (uint32_t)(c->r[0]));  /* 009a1695 MOV dword ptr [0xadabc0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a169a RET */
}
__attribute__((noinline)) void fn_009a16a0(X86 *RECOMP_CTX c) {
    {   /* 009a16a0 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a16a5u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9a16a0u; recomp_jump(c, 0x9a16a5u); return;
}
__attribute__((noinline)) void fn_009a16a5(X86 *RECOMP_CTX c) {
    wr32(0xadabe8u, (uint32_t)(c->r[0]));  /* 009a16a5 MOV dword ptr [0xadabe8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a16aa RET */
}
__attribute__((noinline)) void fn_009a16b0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xadabf0u;  /* 009a16b0 MOV ECX,0xadabf0 */
    c->eip = 0x9a16b5u; recomp_jump(c, 0x6f0c20u); return;  /* 009a16b5 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009a16c0(X86 *RECOMP_CTX c) {
    {   /* 009a16c0 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a16c5u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9a16c0u; recomp_jump(c, 0x9a16c5u); return;
}
__attribute__((noinline)) void fn_009a16c5(X86 *RECOMP_CTX c) {
    wr32(0xadac24u, (uint32_t)(c->r[0]));  /* 009a16c5 MOV dword ptr [0xadac24],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a16ca RET */
}
__attribute__((noinline)) void fn_009a16d0(X86 *RECOMP_CTX c) {
    {   /* 009a16d0 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a16d5u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9a16d0u; recomp_jump(c, 0x9a16d5u); return;
}
__attribute__((noinline)) void fn_009a16d5(X86 *RECOMP_CTX c) {
    wr32(0xadac08u, (uint32_t)(c->r[0]));  /* 009a16d5 MOV dword ptr [0xadac08],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a16da RET */
}
__attribute__((noinline)) void fn_009a16e0(X86 *RECOMP_CTX c) {
    {   /* 009a16e0 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a16e5u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9a16e0u; recomp_jump(c, 0x9a16e5u); return;
}
__attribute__((noinline)) void fn_009a16e5(X86 *RECOMP_CTX c) {
    wr32(0xadac20u, (uint32_t)(c->r[0]));  /* 009a16e5 MOV dword ptr [0xadac20],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a16ea RET */
}
__attribute__((noinline)) void fn_009a16f0(X86 *RECOMP_CTX c) {
    {   /* 009a16f0 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a16f5u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9a16f0u; recomp_jump(c, 0x9a16f5u); return;
}
__attribute__((noinline)) void fn_009a16f5(X86 *RECOMP_CTX c) {
    wr32(0xadac48u, (uint32_t)(c->r[0]));  /* 009a16f5 MOV dword ptr [0xadac48],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a16fa RET */
}
__attribute__((noinline)) void fn_009a1700(X86 *RECOMP_CTX c) {
    {   /* 009a1700 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a1705u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9a1700u; recomp_jump(c, 0x9a1705u); return;
}
__attribute__((noinline)) void fn_009a1705(X86 *RECOMP_CTX c) {
    wr32(0xadac2cu, (uint32_t)(c->r[0]));  /* 009a1705 MOV dword ptr [0xadac2c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a170a RET */
}
__attribute__((noinline)) void fn_009a1710(X86 *RECOMP_CTX c) {
    {   /* 009a1710 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a1715u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9a1710u; recomp_jump(c, 0x9a1715u); return;
}
__attribute__((noinline)) void fn_009a1715(X86 *RECOMP_CTX c) {
    wr32(0xadac04u, (uint32_t)(c->r[0]));  /* 009a1715 MOV dword ptr [0xadac04],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a171a RET */
}
__attribute__((noinline)) void fn_009a1720(X86 *RECOMP_CTX c) {
    {   /* 009a1720 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a1725u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9a1720u; recomp_jump(c, 0x9a1725u); return;
}
__attribute__((noinline)) void fn_009a1725(X86 *RECOMP_CTX c) {
    wr32(0xadac54u, (uint32_t)(c->r[0]));  /* 009a1725 MOV dword ptr [0xadac54],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a172a RET */
}
__attribute__((noinline)) void fn_009a1730(X86 *RECOMP_CTX c) {
    {   /* 009a1730 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a1735u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9a1730u; recomp_jump(c, 0x9a1735u); return;
}
__attribute__((noinline)) void fn_009a1735(X86 *RECOMP_CTX c) {
    wr32(0xadac10u, (uint32_t)(c->r[0]));  /* 009a1735 MOV dword ptr [0xadac10],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a173a RET */
}
__attribute__((noinline)) void fn_009a1740(X86 *RECOMP_CTX c) {
    {   /* 009a1740 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a1745u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9a1740u; recomp_jump(c, 0x9a1745u); return;
}
__attribute__((noinline)) void fn_009a1745(X86 *RECOMP_CTX c) {
    wr32(0xadac18u, (uint32_t)(c->r[0]));  /* 009a1745 MOV dword ptr [0xadac18],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a174a RET */
}
__attribute__((noinline)) void fn_009a1750(X86 *RECOMP_CTX c) {
    {   /* 009a1750 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a1755u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9a1750u; recomp_jump(c, 0x9a1755u); return;
}
__attribute__((noinline)) void fn_009a1755(X86 *RECOMP_CTX c) {
    wr32(0xadac58u, (uint32_t)(c->r[0]));  /* 009a1755 MOV dword ptr [0xadac58],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a175a RET */
}
__attribute__((noinline)) void fn_009a1760(X86 *RECOMP_CTX c) {
    {   /* 009a1760 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a1765u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9a1760u; recomp_jump(c, 0x9a1765u); return;
}
__attribute__((noinline)) void fn_009a1765(X86 *RECOMP_CTX c) {
    wr32(0xadac40u, (uint32_t)(c->r[0]));  /* 009a1765 MOV dword ptr [0xadac40],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a176a RET */
}
__attribute__((noinline)) void fn_009a1770(X86 *RECOMP_CTX c) {
    {   /* 009a1770 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a1775u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9a1770u; recomp_jump(c, 0x9a1775u); return;
}
__attribute__((noinline)) void fn_009a1775(X86 *RECOMP_CTX c) {
    wr32(0xadac14u, (uint32_t)(c->r[0]));  /* 009a1775 MOV dword ptr [0xadac14],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a177a RET */
}
__attribute__((noinline)) void fn_009a1780(X86 *RECOMP_CTX c) {
    {   /* 009a1780 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a1785u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9a1780u; recomp_jump(c, 0x9a1785u); return;
}
__attribute__((noinline)) void fn_009a1785(X86 *RECOMP_CTX c) {
    wr32(0xadac50u, (uint32_t)(c->r[0]));  /* 009a1785 MOV dword ptr [0xadac50],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a178a RET */
}
__attribute__((noinline)) void fn_009a1790(X86 *RECOMP_CTX c) {
    {   /* 009a1790 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a1795u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9a1790u; recomp_jump(c, 0x9a1795u); return;
}
__attribute__((noinline)) void fn_009a1795(X86 *RECOMP_CTX c) {
    wr32(0xadac0cu, (uint32_t)(c->r[0]));  /* 009a1795 MOV dword ptr [0xadac0c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a179a RET */
}
__attribute__((noinline)) void fn_009a17a0(X86 *RECOMP_CTX c) {
    {   /* 009a17a0 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a17a5u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9a17a0u; recomp_jump(c, 0x9a17a5u); return;
}
__attribute__((noinline)) void fn_009a17a5(X86 *RECOMP_CTX c) {
    wr32(0xadac28u, (uint32_t)(c->r[0]));  /* 009a17a5 MOV dword ptr [0xadac28],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a17aa RET */
}
__attribute__((noinline)) void fn_009a17b0(X86 *RECOMP_CTX c) {
    {   /* 009a17b0 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a17b5u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9a17b0u; recomp_jump(c, 0x9a17b5u); return;
}
__attribute__((noinline)) void fn_009a17b5(X86 *RECOMP_CTX c) {
    wr32(0xadac38u, (uint32_t)(c->r[0]));  /* 009a17b5 MOV dword ptr [0xadac38],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a17ba RET */
}
__attribute__((noinline)) void fn_009a17c0(X86 *RECOMP_CTX c) {
    {   /* 009a17c0 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a17c5u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9a17c0u; recomp_jump(c, 0x9a17c5u); return;
}
__attribute__((noinline)) void fn_009a17c5(X86 *RECOMP_CTX c) {
    wr32(0xadac34u, (uint32_t)(c->r[0]));  /* 009a17c5 MOV dword ptr [0xadac34],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a17ca RET */
}
__attribute__((noinline)) void fn_009a17d0(X86 *RECOMP_CTX c) {
    {   /* 009a17d0 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a17d5u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9a17d0u; recomp_jump(c, 0x9a17d5u); return;
}
__attribute__((noinline)) void fn_009a17d5(X86 *RECOMP_CTX c) {
    wr32(0xadac3cu, (uint32_t)(c->r[0]));  /* 009a17d5 MOV dword ptr [0xadac3c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a17da RET */
}
__attribute__((noinline)) void fn_009a17e0(X86 *RECOMP_CTX c) {
    {   /* 009a17e0 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a17e5u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9a17e0u; recomp_jump(c, 0x9a17e5u); return;
}
__attribute__((noinline)) void fn_009a17e5(X86 *RECOMP_CTX c) {
    wr32(0xadac30u, (uint32_t)(c->r[0]));  /* 009a17e5 MOV dword ptr [0xadac30],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a17ea RET */
}
__attribute__((noinline)) void fn_009a17f0(X86 *RECOMP_CTX c) {
    {   /* 009a17f0 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a17f5u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9a17f0u; recomp_jump(c, 0x9a17f5u); return;
}
__attribute__((noinline)) void fn_009a17f5(X86 *RECOMP_CTX c) {
    wr32(0xadac1cu, (uint32_t)(c->r[0]));  /* 009a17f5 MOV dword ptr [0xadac1c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a17fa RET */
}
__attribute__((noinline)) void fn_009a1800(X86 *RECOMP_CTX c) {
    {   /* 009a1800 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a1805u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9a1800u; recomp_jump(c, 0x9a1805u); return;
}
__attribute__((noinline)) void fn_009a1805(X86 *RECOMP_CTX c) {
    wr32(0xadac44u, (uint32_t)(c->r[0]));  /* 009a1805 MOV dword ptr [0xadac44],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a180a RET */
}
__attribute__((noinline)) void fn_009a1810(X86 *RECOMP_CTX c) {
    c->r[1] = 0xadac4cu;  /* 009a1810 MOV ECX,0xadac4c */
    c->eip = 0x9a1815u; recomp_jump(c, 0x6f0c20u); return;  /* 009a1815 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009a1820(X86 *RECOMP_CTX c) {
    {   /* 009a1820 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a1825u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9a1820u; recomp_jump(c, 0x9a1825u); return;
}
__attribute__((noinline)) void fn_009a1825(X86 *RECOMP_CTX c) {
    wr32(0xadac80u, (uint32_t)(c->r[0]));  /* 009a1825 MOV dword ptr [0xadac80],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a182a RET */
}
__attribute__((noinline)) void fn_009a1830(X86 *RECOMP_CTX c) {
    {   /* 009a1830 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a1835u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9a1830u; recomp_jump(c, 0x9a1835u); return;
}
__attribute__((noinline)) void fn_009a1835(X86 *RECOMP_CTX c) {
    wr32(0xadac64u, (uint32_t)(c->r[0]));  /* 009a1835 MOV dword ptr [0xadac64],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a183a RET */
}
__attribute__((noinline)) void fn_009a1840(X86 *RECOMP_CTX c) {
    {   /* 009a1840 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a1845u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9a1840u; recomp_jump(c, 0x9a1845u); return;
}
__attribute__((noinline)) void fn_009a1845(X86 *RECOMP_CTX c) {
    wr32(0xadac7cu, (uint32_t)(c->r[0]));  /* 009a1845 MOV dword ptr [0xadac7c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a184a RET */
}
__attribute__((noinline)) void fn_009a1850(X86 *RECOMP_CTX c) {
    {   /* 009a1850 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a1855u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9a1850u; recomp_jump(c, 0x9a1855u); return;
}
__attribute__((noinline)) void fn_009a1855(X86 *RECOMP_CTX c) {
    wr32(0xadacbcu, (uint32_t)(c->r[0]));  /* 009a1855 MOV dword ptr [0xadacbc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a185a RET */
}
__attribute__((noinline)) void fn_009a1860(X86 *RECOMP_CTX c) {
    {   /* 009a1860 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a1865u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9a1860u; recomp_jump(c, 0x9a1865u); return;
}
__attribute__((noinline)) void fn_009a1865(X86 *RECOMP_CTX c) {
    wr32(0xadac98u, (uint32_t)(c->r[0]));  /* 009a1865 MOV dword ptr [0xadac98],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a186a RET */
}
__attribute__((noinline)) void fn_009a1870(X86 *RECOMP_CTX c) {
    {   /* 009a1870 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a1875u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9a1870u; recomp_jump(c, 0x9a1875u); return;
}
__attribute__((noinline)) void fn_009a1875(X86 *RECOMP_CTX c) {
    wr32(0xadac60u, (uint32_t)(c->r[0]));  /* 009a1875 MOV dword ptr [0xadac60],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a187a RET */
}
__attribute__((noinline)) void fn_009a1880(X86 *RECOMP_CTX c) {
    {   /* 009a1880 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a1885u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9a1880u; recomp_jump(c, 0x9a1885u); return;
}
__attribute__((noinline)) void fn_009a1885(X86 *RECOMP_CTX c) {
    wr32(0xadacc8u, (uint32_t)(c->r[0]));  /* 009a1885 MOV dword ptr [0xadacc8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a188a RET */
}
__attribute__((noinline)) void fn_009a1890(X86 *RECOMP_CTX c) {
    {   /* 009a1890 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a1895u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9a1890u; recomp_jump(c, 0x9a1895u); return;
}
__attribute__((noinline)) void fn_009a1895(X86 *RECOMP_CTX c) {
    wr32(0xadac6cu, (uint32_t)(c->r[0]));  /* 009a1895 MOV dword ptr [0xadac6c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a189a RET */
}
__attribute__((noinline)) void fn_009a18a0(X86 *RECOMP_CTX c) {
    {   /* 009a18a0 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a18a5u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9a18a0u; recomp_jump(c, 0x9a18a5u); return;
}
__attribute__((noinline)) void fn_009a18a5(X86 *RECOMP_CTX c) {
    wr32(0xadac74u, (uint32_t)(c->r[0]));  /* 009a18a5 MOV dword ptr [0xadac74],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a18aa RET */
}
__attribute__((noinline)) void fn_009a18b0(X86 *RECOMP_CTX c) {
    {   /* 009a18b0 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a18b5u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9a18b0u; recomp_jump(c, 0x9a18b5u); return;
}
__attribute__((noinline)) void fn_009a18b5(X86 *RECOMP_CTX c) {
    wr32(0xadacccu, (uint32_t)(c->r[0]));  /* 009a18b5 MOV dword ptr [0xadaccc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a18ba RET */
}
__attribute__((noinline)) void fn_009a18c0(X86 *RECOMP_CTX c) {
    {   /* 009a18c0 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a18c5u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9a18c0u; recomp_jump(c, 0x9a18c5u); return;
}
__attribute__((noinline)) void fn_009a18c5(X86 *RECOMP_CTX c) {
    wr32(0xadacb4u, (uint32_t)(c->r[0]));  /* 009a18c5 MOV dword ptr [0xadacb4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a18ca RET */
}
__attribute__((noinline)) void fn_009a18d0(X86 *RECOMP_CTX c) {
    {   /* 009a18d0 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a18d5u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9a18d0u; recomp_jump(c, 0x9a18d5u); return;
}
__attribute__((noinline)) void fn_009a18d5(X86 *RECOMP_CTX c) {
    wr32(0xadac70u, (uint32_t)(c->r[0]));  /* 009a18d5 MOV dword ptr [0xadac70],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a18da RET */
}
__attribute__((noinline)) void fn_009a18e0(X86 *RECOMP_CTX c) {
    {   /* 009a18e0 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a18e5u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9a18e0u; recomp_jump(c, 0x9a18e5u); return;
}
__attribute__((noinline)) void fn_009a18e5(X86 *RECOMP_CTX c) {
    wr32(0xadacc4u, (uint32_t)(c->r[0]));  /* 009a18e5 MOV dword ptr [0xadacc4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a18ea RET */
}
__attribute__((noinline)) void fn_009a18f0(X86 *RECOMP_CTX c) {
    {   /* 009a18f0 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a18f5u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9a18f0u; recomp_jump(c, 0x9a18f5u); return;
}
__attribute__((noinline)) void fn_009a18f5(X86 *RECOMP_CTX c) {
    wr32(0xadac68u, (uint32_t)(c->r[0]));  /* 009a18f5 MOV dword ptr [0xadac68],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a18fa RET */
}
__attribute__((noinline)) void fn_009a1900(X86 *RECOMP_CTX c) {
    {   /* 009a1900 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a1905u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9a1900u; recomp_jump(c, 0x9a1905u); return;
}
__attribute__((noinline)) void fn_009a1905(X86 *RECOMP_CTX c) {
    wr32(0xadac84u, (uint32_t)(c->r[0]));  /* 009a1905 MOV dword ptr [0xadac84],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a190a RET */
}
__attribute__((noinline)) void fn_009a1910(X86 *RECOMP_CTX c) {
    {   /* 009a1910 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a1915u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9a1910u; recomp_jump(c, 0x9a1915u); return;
}
__attribute__((noinline)) void fn_009a1915(X86 *RECOMP_CTX c) {
    wr32(0xadaca4u, (uint32_t)(c->r[0]));  /* 009a1915 MOV dword ptr [0xadaca4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a191a RET */
}
__attribute__((noinline)) void fn_009a1920(X86 *RECOMP_CTX c) {
    {   /* 009a1920 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a1925u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9a1920u; recomp_jump(c, 0x9a1925u); return;
}
__attribute__((noinline)) void fn_009a1925(X86 *RECOMP_CTX c) {
    wr32(0xadaca0u, (uint32_t)(c->r[0]));  /* 009a1925 MOV dword ptr [0xadaca0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a192a RET */
}
__attribute__((noinline)) void fn_009a1930(X86 *RECOMP_CTX c) {
    {   /* 009a1930 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a1935u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9a1930u; recomp_jump(c, 0x9a1935u); return;
}
__attribute__((noinline)) void fn_009a1935(X86 *RECOMP_CTX c) {
    wr32(0xadacb0u, (uint32_t)(c->r[0]));  /* 009a1935 MOV dword ptr [0xadacb0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a193a RET */
}
__attribute__((noinline)) void fn_009a1940(X86 *RECOMP_CTX c) {
    {   /* 009a1940 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a1945u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9a1940u; recomp_jump(c, 0x9a1945u); return;
}
__attribute__((noinline)) void fn_009a1945(X86 *RECOMP_CTX c) {
    wr32(0xadac9cu, (uint32_t)(c->r[0]));  /* 009a1945 MOV dword ptr [0xadac9c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a194a RET */
}
__attribute__((noinline)) void fn_009a1950(X86 *RECOMP_CTX c) {
    {   /* 009a1950 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a1955u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9a1950u; recomp_jump(c, 0x9a1955u); return;
}
__attribute__((noinline)) void fn_009a1955(X86 *RECOMP_CTX c) {
    wr32(0xadac78u, (uint32_t)(c->r[0]));  /* 009a1955 MOV dword ptr [0xadac78],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a195a RET */
}
__attribute__((noinline)) void fn_009a1960(X86 *RECOMP_CTX c) {
    {   /* 009a1960 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a1965u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9a1960u; recomp_jump(c, 0x9a1965u); return;
}
__attribute__((noinline)) void fn_009a1965(X86 *RECOMP_CTX c) {
    wr32(0xadacb8u, (uint32_t)(c->r[0]));  /* 009a1965 MOV dword ptr [0xadacb8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a196a RET */
}
__attribute__((noinline)) void fn_009a1970(X86 *RECOMP_CTX c) {
    c->r[1] = 0xadacc0u;  /* 009a1970 MOV ECX,0xadacc0 */
    c->eip = 0x9a1975u; recomp_jump(c, 0x6f0c20u); return;  /* 009a1975 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009a1980(X86 *RECOMP_CTX c) {
    {   /* 009a1980 PUSH 0x43160000 */
        uint32_t v_ = 0x43160000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a1985 PUSH 0xa00a70 */
        uint32_t v_ = 0xa00a70u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadaca8u;  /* 009a198a MOV ECX,0xadaca8 */
    {   /* 009a198f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a1994u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a198fu; recomp_jump(c, 0x9a1994u); return;
}
__attribute__((noinline)) void fn_009a1994(X86 *RECOMP_CTX c) {
    {   /* 009a1994 PUSH 0x9e0560 */
        uint32_t v_ = 0x9e0560u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a1999 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a199eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a1999u; recomp_jump(c, 0x9a199eu); return;
}
__attribute__((noinline)) void fn_009a199e(X86 *RECOMP_CTX c) {
    {   /* 009a199e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a199f RET */
}
__attribute__((noinline)) void fn_009a19a0(X86 *RECOMP_CTX c) {
    {   /* 009a19a0 PUSH 0x43960000 */
        uint32_t v_ = 0x43960000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a19a5 PUSH 0xa00a84 */
        uint32_t v_ = 0xa00a84u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadac90u;  /* 009a19aa MOV ECX,0xadac90 */
    {   /* 009a19af CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a19b4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a19afu; recomp_jump(c, 0x9a19b4u); return;
}
__attribute__((noinline)) void fn_009a19b4(X86 *RECOMP_CTX c) {
    {   /* 009a19b4 PUSH 0x9e0570 */
        uint32_t v_ = 0x9e0570u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a19b9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a19beu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a19b9u; recomp_jump(c, 0x9a19beu); return;
}
__attribute__((noinline)) void fn_009a19be(X86 *RECOMP_CTX c) {
    {   /* 009a19be POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a19bf RET */
}
__attribute__((noinline)) void fn_009a19c0(X86 *RECOMP_CTX c) {
    {   /* 009a19c0 PUSH 0xa00ac4 */
        uint32_t v_ = 0xa00ac4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a19c5 PUSH 0xa00aa0 */
        uint32_t v_ = 0xa00aa0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadac88u;  /* 009a19ca MOV ECX,0xadac88 */
    {   /* 009a19cf CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a19d4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9a19cfu; recomp_jump(c, 0x9a19d4u); return;
}
__attribute__((noinline)) void fn_009a19d4(X86 *RECOMP_CTX c) {
    {   /* 009a19d4 PUSH 0x9e0580 */
        uint32_t v_ = 0x9e0580u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a19d9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a19deu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a19d9u; recomp_jump(c, 0x9a19deu); return;
}
__attribute__((noinline)) void fn_009a19de(X86 *RECOMP_CTX c) {
    {   /* 009a19de POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a19df RET */
}
__attribute__((noinline)) void fn_009a19e0(X86 *RECOMP_CTX c) {
    {   /* 009a19e0 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a19e5u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9a19e0u; recomp_jump(c, 0x9a19e5u); return;
}
__attribute__((noinline)) void fn_009a19e5(X86 *RECOMP_CTX c) {
    wr32(0xadacf0u, (uint32_t)(c->r[0]));  /* 009a19e5 MOV dword ptr [0xadacf0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a19ea RET */
}
__attribute__((noinline)) void fn_009a19f0(X86 *RECOMP_CTX c) {
    {   /* 009a19f0 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a19f5u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9a19f0u; recomp_jump(c, 0x9a19f5u); return;
}
__attribute__((noinline)) void fn_009a19f5(X86 *RECOMP_CTX c) {
    wr32(0xadacd4u, (uint32_t)(c->r[0]));  /* 009a19f5 MOV dword ptr [0xadacd4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a19fa RET */
}
__attribute__((noinline)) void fn_009a1a00(X86 *RECOMP_CTX c) {
    {   /* 009a1a00 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a1a05u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9a1a00u; recomp_jump(c, 0x9a1a05u); return;
}
__attribute__((noinline)) void fn_009a1a05(X86 *RECOMP_CTX c) {
    wr32(0xadacecu, (uint32_t)(c->r[0]));  /* 009a1a05 MOV dword ptr [0xadacec],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a1a0a RET */
}
__attribute__((noinline)) void fn_009a1a10(X86 *RECOMP_CTX c) {
    {   /* 009a1a10 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a1a15u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9a1a10u; recomp_jump(c, 0x9a1a15u); return;
}
__attribute__((noinline)) void fn_009a1a15(X86 *RECOMP_CTX c) {
    wr32(0xadad14u, (uint32_t)(c->r[0]));  /* 009a1a15 MOV dword ptr [0xadad14],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a1a1a RET */
}
__attribute__((noinline)) void fn_009a1a20(X86 *RECOMP_CTX c) {
    {   /* 009a1a20 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a1a25u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9a1a20u; recomp_jump(c, 0x9a1a25u); return;
}
__attribute__((noinline)) void fn_009a1a25(X86 *RECOMP_CTX c) {
    wr32(0xadacf8u, (uint32_t)(c->r[0]));  /* 009a1a25 MOV dword ptr [0xadacf8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a1a2a RET */
}
__attribute__((noinline)) void fn_009a1a30(X86 *RECOMP_CTX c) {
    {   /* 009a1a30 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a1a35u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9a1a30u; recomp_jump(c, 0x9a1a35u); return;
}
__attribute__((noinline)) void fn_009a1a35(X86 *RECOMP_CTX c) {
    wr32(0xadacd0u, (uint32_t)(c->r[0]));  /* 009a1a35 MOV dword ptr [0xadacd0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a1a3a RET */
}
__attribute__((noinline)) void fn_009a1a40(X86 *RECOMP_CTX c) {
    {   /* 009a1a40 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a1a45u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9a1a40u; recomp_jump(c, 0x9a1a45u); return;
}
__attribute__((noinline)) void fn_009a1a45(X86 *RECOMP_CTX c) {
    wr32(0xadad20u, (uint32_t)(c->r[0]));  /* 009a1a45 MOV dword ptr [0xadad20],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a1a4a RET */
}
__attribute__((noinline)) void fn_009a1a50(X86 *RECOMP_CTX c) {
    {   /* 009a1a50 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a1a55u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9a1a50u; recomp_jump(c, 0x9a1a55u); return;
}
__attribute__((noinline)) void fn_009a1a55(X86 *RECOMP_CTX c) {
    wr32(0xadacdcu, (uint32_t)(c->r[0]));  /* 009a1a55 MOV dword ptr [0xadacdc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a1a5a RET */
}
__attribute__((noinline)) void fn_009a1a60(X86 *RECOMP_CTX c) {
    {   /* 009a1a60 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a1a65u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9a1a60u; recomp_jump(c, 0x9a1a65u); return;
}
__attribute__((noinline)) void fn_009a1a65(X86 *RECOMP_CTX c) {
    wr32(0xadace4u, (uint32_t)(c->r[0]));  /* 009a1a65 MOV dword ptr [0xadace4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a1a6a RET */
}
__attribute__((noinline)) void fn_009a1a70(X86 *RECOMP_CTX c) {
    {   /* 009a1a70 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a1a75u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9a1a70u; recomp_jump(c, 0x9a1a75u); return;
}
__attribute__((noinline)) void fn_009a1a75(X86 *RECOMP_CTX c) {
    wr32(0xadad24u, (uint32_t)(c->r[0]));  /* 009a1a75 MOV dword ptr [0xadad24],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a1a7a RET */
}
__attribute__((noinline)) void fn_009a1a80(X86 *RECOMP_CTX c) {
    {   /* 009a1a80 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a1a85u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9a1a80u; recomp_jump(c, 0x9a1a85u); return;
}
__attribute__((noinline)) void fn_009a1a85(X86 *RECOMP_CTX c) {
    wr32(0xadad0cu, (uint32_t)(c->r[0]));  /* 009a1a85 MOV dword ptr [0xadad0c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a1a8a RET */
}
__attribute__((noinline)) void fn_009a1a90(X86 *RECOMP_CTX c) {
    {   /* 009a1a90 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a1a95u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9a1a90u; recomp_jump(c, 0x9a1a95u); return;
}
__attribute__((noinline)) void fn_009a1a95(X86 *RECOMP_CTX c) {
    wr32(0xadace0u, (uint32_t)(c->r[0]));  /* 009a1a95 MOV dword ptr [0xadace0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a1a9a RET */
}
__attribute__((noinline)) void fn_009a1aa0(X86 *RECOMP_CTX c) {
    {   /* 009a1aa0 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a1aa5u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9a1aa0u; recomp_jump(c, 0x9a1aa5u); return;
}
__attribute__((noinline)) void fn_009a1aa5(X86 *RECOMP_CTX c) {
    wr32(0xadad1cu, (uint32_t)(c->r[0]));  /* 009a1aa5 MOV dword ptr [0xadad1c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a1aaa RET */
}
__attribute__((noinline)) void fn_009a1ab0(X86 *RECOMP_CTX c) {
    {   /* 009a1ab0 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a1ab5u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9a1ab0u; recomp_jump(c, 0x9a1ab5u); return;
}
__attribute__((noinline)) void fn_009a1ab5(X86 *RECOMP_CTX c) {
    wr32(0xadacd8u, (uint32_t)(c->r[0]));  /* 009a1ab5 MOV dword ptr [0xadacd8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a1aba RET */
}
__attribute__((noinline)) void fn_009a1ac0(X86 *RECOMP_CTX c) {
    {   /* 009a1ac0 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a1ac5u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9a1ac0u; recomp_jump(c, 0x9a1ac5u); return;
}
__attribute__((noinline)) void fn_009a1ac5(X86 *RECOMP_CTX c) {
    wr32(0xadacf4u, (uint32_t)(c->r[0]));  /* 009a1ac5 MOV dword ptr [0xadacf4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a1aca RET */
}
__attribute__((noinline)) void fn_009a1ad0(X86 *RECOMP_CTX c) {
    {   /* 009a1ad0 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a1ad5u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9a1ad0u; recomp_jump(c, 0x9a1ad5u); return;
}
__attribute__((noinline)) void fn_009a1ad5(X86 *RECOMP_CTX c) {
    wr32(0xadad04u, (uint32_t)(c->r[0]));  /* 009a1ad5 MOV dword ptr [0xadad04],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a1ada RET */
}
__attribute__((noinline)) void fn_009a1ae0(X86 *RECOMP_CTX c) {
    {   /* 009a1ae0 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a1ae5u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9a1ae0u; recomp_jump(c, 0x9a1ae5u); return;
}
__attribute__((noinline)) void fn_009a1ae5(X86 *RECOMP_CTX c) {
    wr32(0xadad00u, (uint32_t)(c->r[0]));  /* 009a1ae5 MOV dword ptr [0xadad00],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a1aea RET */
}
__attribute__((noinline)) void fn_009a1af0(X86 *RECOMP_CTX c) {
    {   /* 009a1af0 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a1af5u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9a1af0u; recomp_jump(c, 0x9a1af5u); return;
}
__attribute__((noinline)) void fn_009a1af5(X86 *RECOMP_CTX c) {
    wr32(0xadad08u, (uint32_t)(c->r[0]));  /* 009a1af5 MOV dword ptr [0xadad08],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a1afa RET */
}
__attribute__((noinline)) void fn_009a1b00(X86 *RECOMP_CTX c) {
    {   /* 009a1b00 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a1b05u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9a1b00u; recomp_jump(c, 0x9a1b05u); return;
}
__attribute__((noinline)) void fn_009a1b05(X86 *RECOMP_CTX c) {
    wr32(0xadacfcu, (uint32_t)(c->r[0]));  /* 009a1b05 MOV dword ptr [0xadacfc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a1b0a RET */
}
__attribute__((noinline)) void fn_009a1b10(X86 *RECOMP_CTX c) {
    {   /* 009a1b10 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a1b15u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9a1b10u; recomp_jump(c, 0x9a1b15u); return;
}
__attribute__((noinline)) void fn_009a1b15(X86 *RECOMP_CTX c) {
    wr32(0xadace8u, (uint32_t)(c->r[0]));  /* 009a1b15 MOV dword ptr [0xadace8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a1b1a RET */
}
__attribute__((noinline)) void fn_009a1b20(X86 *RECOMP_CTX c) {
    {   /* 009a1b20 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a1b25u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9a1b20u; recomp_jump(c, 0x9a1b25u); return;
}
__attribute__((noinline)) void fn_009a1b25(X86 *RECOMP_CTX c) {
    wr32(0xadad10u, (uint32_t)(c->r[0]));  /* 009a1b25 MOV dword ptr [0xadad10],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a1b2a RET */
}
__attribute__((noinline)) void fn_009a1b30(X86 *RECOMP_CTX c) {
    c->r[1] = 0xadad18u;  /* 009a1b30 MOV ECX,0xadad18 */
    c->eip = 0x9a1b35u; recomp_jump(c, 0x6f0c20u); return;  /* 009a1b35 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009a1b40(X86 *RECOMP_CTX c) {
    {   /* 009a1b40 PUSH 0xa01730 */
        uint32_t v_ = 0xa01730u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a1b45 PUSH 0xa0171c */
        uint32_t v_ = 0xa0171cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadad38u;  /* 009a1b4a MOV ECX,0xadad38 */
    {   /* 009a1b4f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a1b54u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9a1b4fu; recomp_jump(c, 0x9a1b54u); return;
}
__attribute__((noinline)) void fn_009a1b54(X86 *RECOMP_CTX c) {
    {   /* 009a1b54 PUSH 0x9e0590 */
        uint32_t v_ = 0x9e0590u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a1b59 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a1b5eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a1b59u; recomp_jump(c, 0x9a1b5eu); return;
}
__attribute__((noinline)) void fn_009a1b5e(X86 *RECOMP_CTX c) {
    {   /* 009a1b5e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a1b5f RET */
}
__attribute__((noinline)) void fn_009a1b60(X86 *RECOMP_CTX c) {
    {   /* 009a1b60 PUSH 0xfa */
        uint32_t v_ = 0xfau;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a1b65 PUSH 0xa01738 */
        uint32_t v_ = 0xa01738u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadad40u;  /* 009a1b6a MOV ECX,0xadad40 */
    {   /* 009a1b6f CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a1b74u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x9a1b6fu; recomp_jump(c, 0x9a1b74u); return;
}
__attribute__((noinline)) void fn_009a1b74(X86 *RECOMP_CTX c) {
    {   /* 009a1b74 PUSH 0x9e05a0 */
        uint32_t v_ = 0x9e05a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a1b79 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a1b7eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a1b79u; recomp_jump(c, 0x9a1b7eu); return;
}
__attribute__((noinline)) void fn_009a1b7e(X86 *RECOMP_CTX c) {
    {   /* 009a1b7e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a1b7f RET */
}
__attribute__((noinline)) void fn_009a1b80(X86 *RECOMP_CTX c) {
    {   /* 009a1b80 PUSH 0xa01768 */
        uint32_t v_ = 0xa01768u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a1b85 PUSH 0xa01750 */
        uint32_t v_ = 0xa01750u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadad50u;  /* 009a1b8a MOV ECX,0xadad50 */
    {   /* 009a1b8f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a1b94u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9a1b8fu; recomp_jump(c, 0x9a1b94u); return;
}
__attribute__((noinline)) void fn_009a1b94(X86 *RECOMP_CTX c) {
    {   /* 009a1b94 PUSH 0x9e05b0 */
        uint32_t v_ = 0x9e05b0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a1b99 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a1b9eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a1b99u; recomp_jump(c, 0x9a1b9eu); return;
}
__attribute__((noinline)) void fn_009a1b9e(X86 *RECOMP_CTX c) {
    {   /* 009a1b9e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a1b9f RET */
}
__attribute__((noinline)) void fn_009a1ba0(X86 *RECOMP_CTX c) {
    {   /* 009a1ba0 PUSH 0x1f4 */
        uint32_t v_ = 0x1f4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a1ba5 PUSH 0xa01770 */
        uint32_t v_ = 0xa01770u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadad48u;  /* 009a1baa MOV ECX,0xadad48 */
    {   /* 009a1baf CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a1bb4u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x9a1bafu; recomp_jump(c, 0x9a1bb4u); return;
}
__attribute__((noinline)) void fn_009a1bb4(X86 *RECOMP_CTX c) {
    {   /* 009a1bb4 PUSH 0x9e05c0 */
        uint32_t v_ = 0x9e05c0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a1bb9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a1bbeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a1bb9u; recomp_jump(c, 0x9a1bbeu); return;
}
__attribute__((noinline)) void fn_009a1bbe(X86 *RECOMP_CTX c) {
    {   /* 009a1bbe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a1bbf RET */
}
__attribute__((noinline)) void fn_009a1bc0(X86 *RECOMP_CTX c) {
    {   /* 009a1bc0 PUSH 0xa017a0 */
        uint32_t v_ = 0xa017a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a1bc5 PUSH 0xa01788 */
        uint32_t v_ = 0xa01788u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadad58u;  /* 009a1bca MOV ECX,0xadad58 */
    {   /* 009a1bcf CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a1bd4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9a1bcfu; recomp_jump(c, 0x9a1bd4u); return;
}
__attribute__((noinline)) void fn_009a1bd4(X86 *RECOMP_CTX c) {
    {   /* 009a1bd4 PUSH 0x9e05d0 */
        uint32_t v_ = 0x9e05d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a1bd9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a1bdeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a1bd9u; recomp_jump(c, 0x9a1bdeu); return;
}
__attribute__((noinline)) void fn_009a1bde(X86 *RECOMP_CTX c) {
    {   /* 009a1bde POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a1bdf RET */
}
__attribute__((noinline)) void fn_009a1be0(X86 *RECOMP_CTX c) {
    {   /* 009a1be0 PUSH 0x3e8 */
        uint32_t v_ = 0x3e8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a1be5 PUSH 0xa017a8 */
        uint32_t v_ = 0xa017a8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadad70u;  /* 009a1bea MOV ECX,0xadad70 */
    {   /* 009a1bef CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a1bf4u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x9a1befu; recomp_jump(c, 0x9a1bf4u); return;
}
__attribute__((noinline)) void fn_009a1bf4(X86 *RECOMP_CTX c) {
    {   /* 009a1bf4 PUSH 0x9e05e0 */
        uint32_t v_ = 0x9e05e0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a1bf9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a1bfeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a1bf9u; recomp_jump(c, 0x9a1bfeu); return;
}
__attribute__((noinline)) void fn_009a1bfe(X86 *RECOMP_CTX c) {
    {   /* 009a1bfe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a1bff RET */
}
__attribute__((noinline)) void fn_009a1c00(X86 *RECOMP_CTX c) {
    {   /* 009a1c00 PUSH 0xa017d8 */
        uint32_t v_ = 0xa017d8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a1c05 PUSH 0xa017c0 */
        uint32_t v_ = 0xa017c0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadad68u;  /* 009a1c0a MOV ECX,0xadad68 */
    {   /* 009a1c0f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a1c14u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9a1c0fu; recomp_jump(c, 0x9a1c14u); return;
}
__attribute__((noinline)) void fn_009a1c14(X86 *RECOMP_CTX c) {
    {   /* 009a1c14 PUSH 0x9e05f0 */
        uint32_t v_ = 0x9e05f0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a1c19 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a1c1eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a1c19u; recomp_jump(c, 0x9a1c1eu); return;
}
__attribute__((noinline)) void fn_009a1c1e(X86 *RECOMP_CTX c) {
    {   /* 009a1c1e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a1c1f RET */
}
__attribute__((noinline)) void fn_009a1c20(X86 *RECOMP_CTX c) {
    {   /* 009a1c20 PUSH 0x7d0 */
        uint32_t v_ = 0x7d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a1c25 PUSH 0xa017e0 */
        uint32_t v_ = 0xa017e0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadad30u;  /* 009a1c2a MOV ECX,0xadad30 */
    {   /* 009a1c2f CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a1c34u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x9a1c2fu; recomp_jump(c, 0x9a1c34u); return;
}
__attribute__((noinline)) void fn_009a1c34(X86 *RECOMP_CTX c) {
    {   /* 009a1c34 PUSH 0x9e0600 */
        uint32_t v_ = 0x9e0600u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a1c39 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a1c3eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a1c39u; recomp_jump(c, 0x9a1c3eu); return;
}
__attribute__((noinline)) void fn_009a1c3e(X86 *RECOMP_CTX c) {
    {   /* 009a1c3e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a1c3f RET */
}
__attribute__((noinline)) void fn_009a1c40(X86 *RECOMP_CTX c) {
    {   /* 009a1c40 PUSH 0xa0180c */
        uint32_t v_ = 0xa0180cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a1c45 PUSH 0xa017f8 */
        uint32_t v_ = 0xa017f8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadad60u;  /* 009a1c4a MOV ECX,0xadad60 */
    {   /* 009a1c4f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a1c54u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9a1c4fu; recomp_jump(c, 0x9a1c54u); return;
}
__attribute__((noinline)) void fn_009a1c54(X86 *RECOMP_CTX c) {
    {   /* 009a1c54 PUSH 0x9e0610 */
        uint32_t v_ = 0x9e0610u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a1c59 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a1c5eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a1c59u; recomp_jump(c, 0x9a1c5eu); return;
}
__attribute__((noinline)) void fn_009a1c5e(X86 *RECOMP_CTX c) {
    {   /* 009a1c5e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a1c5f RET */
}
__attribute__((noinline)) void fn_009a1c60(X86 *RECOMP_CTX c) {
    {   /* 009a1c60 PUSH 0xbb8 */
        uint32_t v_ = 0xbb8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a1c65 PUSH 0xa01814 */
        uint32_t v_ = 0xa01814u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadad28u;  /* 009a1c6a MOV ECX,0xadad28 */
    {   /* 009a1c6f CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a1c74u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x9a1c6fu; recomp_jump(c, 0x9a1c74u); return;
}
__attribute__((noinline)) void fn_009a1c74(X86 *RECOMP_CTX c) {
    {   /* 009a1c74 PUSH 0x9e0620 */
        uint32_t v_ = 0x9e0620u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a1c79 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a1c7eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a1c79u; recomp_jump(c, 0x9a1c7eu); return;
}
__attribute__((noinline)) void fn_009a1c7e(X86 *RECOMP_CTX c) {
    {   /* 009a1c7e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a1c7f RET */
}
__attribute__((noinline)) void fn_009a1c80(X86 *RECOMP_CTX c) {
    {   /* 009a1c80 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a1c85u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9a1c80u; recomp_jump(c, 0x9a1c85u); return;
}
__attribute__((noinline)) void fn_009a1c85(X86 *RECOMP_CTX c) {
    wr32(0xadada4u, (uint32_t)(c->r[0]));  /* 009a1c85 MOV dword ptr [0xadada4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a1c8a RET */
}
__attribute__((noinline)) void fn_009a1c90(X86 *RECOMP_CTX c) {
    {   /* 009a1c90 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a1c95u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9a1c90u; recomp_jump(c, 0x9a1c95u); return;
}
__attribute__((noinline)) void fn_009a1c95(X86 *RECOMP_CTX c) {
    wr32(0xadad88u, (uint32_t)(c->r[0]));  /* 009a1c95 MOV dword ptr [0xadad88],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a1c9a RET */
}
__attribute__((noinline)) void fn_009a1ca0(X86 *RECOMP_CTX c) {
    {   /* 009a1ca0 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a1ca5u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9a1ca0u; recomp_jump(c, 0x9a1ca5u); return;
}
__attribute__((noinline)) void fn_009a1ca5(X86 *RECOMP_CTX c) {
    wr32(0xadada0u, (uint32_t)(c->r[0]));  /* 009a1ca5 MOV dword ptr [0xadada0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a1caa RET */
}
__attribute__((noinline)) void fn_009a1cb0(X86 *RECOMP_CTX c) {
    {   /* 009a1cb0 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a1cb5u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9a1cb0u; recomp_jump(c, 0x9a1cb5u); return;
}
__attribute__((noinline)) void fn_009a1cb5(X86 *RECOMP_CTX c) {
    wr32(0xadae8cu, (uint32_t)(c->r[0]));  /* 009a1cb5 MOV dword ptr [0xadae8c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a1cba RET */
}
__attribute__((noinline)) void fn_009a1cc0(X86 *RECOMP_CTX c) {
    {   /* 009a1cc0 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a1cc5u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9a1cc0u; recomp_jump(c, 0x9a1cc5u); return;
}
__attribute__((noinline)) void fn_009a1cc5(X86 *RECOMP_CTX c) {
    wr32(0xadadacu, (uint32_t)(c->r[0]));  /* 009a1cc5 MOV dword ptr [0xadadac],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a1cca RET */
}
__attribute__((noinline)) void fn_009a1cd0(X86 *RECOMP_CTX c) {
    {   /* 009a1cd0 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a1cd5u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9a1cd0u; recomp_jump(c, 0x9a1cd5u); return;
}
__attribute__((noinline)) void fn_009a1cd5(X86 *RECOMP_CTX c) {
    wr32(0xadad84u, (uint32_t)(c->r[0]));  /* 009a1cd5 MOV dword ptr [0xadad84],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a1cda RET */
}
__attribute__((noinline)) void fn_009a1ce0(X86 *RECOMP_CTX c) {
    {   /* 009a1ce0 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a1ce5u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9a1ce0u; recomp_jump(c, 0x9a1ce5u); return;
}
__attribute__((noinline)) void fn_009a1ce5(X86 *RECOMP_CTX c) {
    wr32(0xadae98u, (uint32_t)(c->r[0]));  /* 009a1ce5 MOV dword ptr [0xadae98],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a1cea RET */
}
__attribute__((noinline)) void fn_009a1cf0(X86 *RECOMP_CTX c) {
    {   /* 009a1cf0 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a1cf5u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9a1cf0u; recomp_jump(c, 0x9a1cf5u); return;
}
__attribute__((noinline)) void fn_009a1cf5(X86 *RECOMP_CTX c) {
    wr32(0xadad90u, (uint32_t)(c->r[0]));  /* 009a1cf5 MOV dword ptr [0xadad90],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a1cfa RET */
}
__attribute__((noinline)) void fn_009a1d00(X86 *RECOMP_CTX c) {
    {   /* 009a1d00 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a1d05u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9a1d00u; recomp_jump(c, 0x9a1d05u); return;
}
__attribute__((noinline)) void fn_009a1d05(X86 *RECOMP_CTX c) {
    wr32(0xadad98u, (uint32_t)(c->r[0]));  /* 009a1d05 MOV dword ptr [0xadad98],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a1d0a RET */
}
__attribute__((noinline)) void fn_009a1d10(X86 *RECOMP_CTX c) {
    {   /* 009a1d10 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a1d15u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9a1d10u; recomp_jump(c, 0x9a1d15u); return;
}
__attribute__((noinline)) void fn_009a1d15(X86 *RECOMP_CTX c) {
    wr32(0xadae9cu, (uint32_t)(c->r[0]));  /* 009a1d15 MOV dword ptr [0xadae9c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a1d1a RET */
}
__attribute__((noinline)) void fn_009a1d20(X86 *RECOMP_CTX c) {
    {   /* 009a1d20 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a1d25u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9a1d20u; recomp_jump(c, 0x9a1d25u); return;
}
__attribute__((noinline)) void fn_009a1d25(X86 *RECOMP_CTX c) {
    wr32(0xadae84u, (uint32_t)(c->r[0]));  /* 009a1d25 MOV dword ptr [0xadae84],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a1d2a RET */
}
__attribute__((noinline)) void fn_009a1d30(X86 *RECOMP_CTX c) {
    {   /* 009a1d30 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a1d35u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9a1d30u; recomp_jump(c, 0x9a1d35u); return;
}
__attribute__((noinline)) void fn_009a1d35(X86 *RECOMP_CTX c) {
    wr32(0xadad94u, (uint32_t)(c->r[0]));  /* 009a1d35 MOV dword ptr [0xadad94],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a1d3a RET */
}
__attribute__((noinline)) void fn_009a1d40(X86 *RECOMP_CTX c) {
    {   /* 009a1d40 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a1d45u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9a1d40u; recomp_jump(c, 0x9a1d45u); return;
}
__attribute__((noinline)) void fn_009a1d45(X86 *RECOMP_CTX c) {
    wr32(0xadae94u, (uint32_t)(c->r[0]));  /* 009a1d45 MOV dword ptr [0xadae94],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a1d4a RET */
}
__attribute__((noinline)) void fn_009a1d50(X86 *RECOMP_CTX c) {
    {   /* 009a1d50 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a1d55u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9a1d50u; recomp_jump(c, 0x9a1d55u); return;
}
__attribute__((noinline)) void fn_009a1d55(X86 *RECOMP_CTX c) {
    wr32(0xadad8cu, (uint32_t)(c->r[0]));  /* 009a1d55 MOV dword ptr [0xadad8c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a1d5a RET */
}
__attribute__((noinline)) void fn_009a1d60(X86 *RECOMP_CTX c) {
    {   /* 009a1d60 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a1d65u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9a1d60u; recomp_jump(c, 0x9a1d65u); return;
}
__attribute__((noinline)) void fn_009a1d65(X86 *RECOMP_CTX c) {
    wr32(0xadada8u, (uint32_t)(c->r[0]));  /* 009a1d65 MOV dword ptr [0xadada8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a1d6a RET */
}
__attribute__((noinline)) void fn_009a1d70(X86 *RECOMP_CTX c) {
    {   /* 009a1d70 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a1d75u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9a1d70u; recomp_jump(c, 0x9a1d75u); return;
}
__attribute__((noinline)) void fn_009a1d75(X86 *RECOMP_CTX c) {
    wr32(0xadadb8u, (uint32_t)(c->r[0]));  /* 009a1d75 MOV dword ptr [0xadadb8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a1d7a RET */
}
__attribute__((noinline)) void fn_009a1d80(X86 *RECOMP_CTX c) {
    {   /* 009a1d80 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a1d85u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9a1d80u; recomp_jump(c, 0x9a1d85u); return;
}
__attribute__((noinline)) void fn_009a1d85(X86 *RECOMP_CTX c) {
    wr32(0xadadb4u, (uint32_t)(c->r[0]));  /* 009a1d85 MOV dword ptr [0xadadb4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a1d8a RET */
}
__attribute__((noinline)) void fn_009a1d90(X86 *RECOMP_CTX c) {
    {   /* 009a1d90 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a1d95u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9a1d90u; recomp_jump(c, 0x9a1d95u); return;
}
__attribute__((noinline)) void fn_009a1d95(X86 *RECOMP_CTX c) {
    wr32(0xadae80u, (uint32_t)(c->r[0]));  /* 009a1d95 MOV dword ptr [0xadae80],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a1d9a RET */
}
__attribute__((noinline)) void fn_009a1da0(X86 *RECOMP_CTX c) {
    {   /* 009a1da0 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a1da5u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9a1da0u; recomp_jump(c, 0x9a1da5u); return;
}
__attribute__((noinline)) void fn_009a1da5(X86 *RECOMP_CTX c) {
    wr32(0xadadb0u, (uint32_t)(c->r[0]));  /* 009a1da5 MOV dword ptr [0xadadb0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a1daa RET */
}
__attribute__((noinline)) void fn_009a1db0(X86 *RECOMP_CTX c) {
    {   /* 009a1db0 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a1db5u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9a1db0u; recomp_jump(c, 0x9a1db5u); return;
}
__attribute__((noinline)) void fn_009a1db5(X86 *RECOMP_CTX c) {
    wr32(0xadad9cu, (uint32_t)(c->r[0]));  /* 009a1db5 MOV dword ptr [0xadad9c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a1dba RET */
}
__attribute__((noinline)) void fn_009a1dc0(X86 *RECOMP_CTX c) {
    {   /* 009a1dc0 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a1dc5u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9a1dc0u; recomp_jump(c, 0x9a1dc5u); return;
}
__attribute__((noinline)) void fn_009a1dc5(X86 *RECOMP_CTX c) {
    wr32(0xadae88u, (uint32_t)(c->r[0]));  /* 009a1dc5 MOV dword ptr [0xadae88],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a1dca RET */
}
__attribute__((noinline)) void fn_009a1dd0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xadae90u;  /* 009a1dd0 MOV ECX,0xadae90 */
    c->eip = 0x9a1dd5u; recomp_jump(c, 0x6f0c20u); return;  /* 009a1dd5 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009a1de0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xadae00u;  /* 009a1de0 MOV ECX,0xadae00 */
    {   /* 009a1de5 CALL 0x497b00 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a1deau);
        recomp_call(c, 0x497b00u);
    }
    c->eip = 0x9a1de5u; recomp_jump(c, 0x9a1deau); return;
}
__attribute__((noinline)) void fn_009a1dea(X86 *RECOMP_CTX c) {
    {   /* 009a1dea PUSH 0x9e0630 */
        uint32_t v_ = 0x9e0630u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a1def CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a1df4u);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a1defu; recomp_jump(c, 0x9a1df4u); return;
}
__attribute__((noinline)) void fn_009a1df4(X86 *RECOMP_CTX c) {
    {   /* 009a1df4 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a1df5 RET */
}
__attribute__((noinline)) void fn_009a1e00(X86 *RECOMP_CTX c) {
    {   /* 009a1e00 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a1e05u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9a1e00u; recomp_jump(c, 0x9a1e05u); return;
}
__attribute__((noinline)) void fn_009a1e05(X86 *RECOMP_CTX c) {
    wr32(0xadaf24u, (uint32_t)(c->r[0]));  /* 009a1e05 MOV dword ptr [0xadaf24],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a1e0a RET */
}
__attribute__((noinline)) void fn_009a1e10(X86 *RECOMP_CTX c) {
    {   /* 009a1e10 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a1e15u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9a1e10u; recomp_jump(c, 0x9a1e15u); return;
}
__attribute__((noinline)) void fn_009a1e15(X86 *RECOMP_CTX c) {
    wr32(0xadaf08u, (uint32_t)(c->r[0]));  /* 009a1e15 MOV dword ptr [0xadaf08],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a1e1a RET */
}
__attribute__((noinline)) void fn_009a1e20(X86 *RECOMP_CTX c) {
    {   /* 009a1e20 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a1e25u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9a1e20u; recomp_jump(c, 0x9a1e25u); return;
}
__attribute__((noinline)) void fn_009a1e25(X86 *RECOMP_CTX c) {
    wr32(0xadaf20u, (uint32_t)(c->r[0]));  /* 009a1e25 MOV dword ptr [0xadaf20],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a1e2a RET */
}
__attribute__((noinline)) void fn_009a1e30(X86 *RECOMP_CTX c) {
    {   /* 009a1e30 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a1e35u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9a1e30u; recomp_jump(c, 0x9a1e35u); return;
}
__attribute__((noinline)) void fn_009a1e35(X86 *RECOMP_CTX c) {
    wr32(0xadb00cu, (uint32_t)(c->r[0]));  /* 009a1e35 MOV dword ptr [0xadb00c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a1e3a RET */
}
__attribute__((noinline)) void fn_009a1e40(X86 *RECOMP_CTX c) {
    {   /* 009a1e40 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a1e45u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9a1e40u; recomp_jump(c, 0x9a1e45u); return;
}
__attribute__((noinline)) void fn_009a1e45(X86 *RECOMP_CTX c) {
    wr32(0xadaf34u, (uint32_t)(c->r[0]));  /* 009a1e45 MOV dword ptr [0xadaf34],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a1e4a RET */
}
__attribute__((noinline)) void fn_009a1e50(X86 *RECOMP_CTX c) {
    {   /* 009a1e50 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a1e55u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9a1e50u; recomp_jump(c, 0x9a1e55u); return;
}
__attribute__((noinline)) void fn_009a1e55(X86 *RECOMP_CTX c) {
    wr32(0xadaf04u, (uint32_t)(c->r[0]));  /* 009a1e55 MOV dword ptr [0xadaf04],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a1e5a RET */
}
__attribute__((noinline)) void fn_009a1e60(X86 *RECOMP_CTX c) {
    {   /* 009a1e60 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a1e65u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9a1e60u; recomp_jump(c, 0x9a1e65u); return;
}
__attribute__((noinline)) void fn_009a1e65(X86 *RECOMP_CTX c) {
    wr32(0xadb018u, (uint32_t)(c->r[0]));  /* 009a1e65 MOV dword ptr [0xadb018],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a1e6a RET */
}
__attribute__((noinline)) void fn_009a1e70(X86 *RECOMP_CTX c) {
    {   /* 009a1e70 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a1e75u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9a1e70u; recomp_jump(c, 0x9a1e75u); return;
}
__attribute__((noinline)) void fn_009a1e75(X86 *RECOMP_CTX c) {
    wr32(0xadaf10u, (uint32_t)(c->r[0]));  /* 009a1e75 MOV dword ptr [0xadaf10],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a1e7a RET */
}
__attribute__((noinline)) void fn_009a1e80(X86 *RECOMP_CTX c) {
    {   /* 009a1e80 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a1e85u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9a1e80u; recomp_jump(c, 0x9a1e85u); return;
}
__attribute__((noinline)) void fn_009a1e85(X86 *RECOMP_CTX c) {
    wr32(0xadaf18u, (uint32_t)(c->r[0]));  /* 009a1e85 MOV dword ptr [0xadaf18],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a1e8a RET */
}
__attribute__((noinline)) void fn_009a1e90(X86 *RECOMP_CTX c) {
    {   /* 009a1e90 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a1e95u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9a1e90u; recomp_jump(c, 0x9a1e95u); return;
}
__attribute__((noinline)) void fn_009a1e95(X86 *RECOMP_CTX c) {
    wr32(0xadb01cu, (uint32_t)(c->r[0]));  /* 009a1e95 MOV dword ptr [0xadb01c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a1e9a RET */
}
__attribute__((noinline)) void fn_009a1ea0(X86 *RECOMP_CTX c) {
    {   /* 009a1ea0 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a1ea5u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9a1ea0u; recomp_jump(c, 0x9a1ea5u); return;
}
__attribute__((noinline)) void fn_009a1ea5(X86 *RECOMP_CTX c) {
    wr32(0xadb004u, (uint32_t)(c->r[0]));  /* 009a1ea5 MOV dword ptr [0xadb004],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a1eaa RET */
}
__attribute__((noinline)) void fn_009a1eb0(X86 *RECOMP_CTX c) {
    {   /* 009a1eb0 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a1eb5u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9a1eb0u; recomp_jump(c, 0x9a1eb5u); return;
}
__attribute__((noinline)) void fn_009a1eb5(X86 *RECOMP_CTX c) {
    wr32(0xadaf14u, (uint32_t)(c->r[0]));  /* 009a1eb5 MOV dword ptr [0xadaf14],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a1eba RET */
}
__attribute__((noinline)) void fn_009a1ec0(X86 *RECOMP_CTX c) {
    {   /* 009a1ec0 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a1ec5u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9a1ec0u; recomp_jump(c, 0x9a1ec5u); return;
}
__attribute__((noinline)) void fn_009a1ec5(X86 *RECOMP_CTX c) {
    wr32(0xadb014u, (uint32_t)(c->r[0]));  /* 009a1ec5 MOV dword ptr [0xadb014],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a1eca RET */
}
__attribute__((noinline)) void fn_009a1ed0(X86 *RECOMP_CTX c) {
    {   /* 009a1ed0 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a1ed5u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9a1ed0u; recomp_jump(c, 0x9a1ed5u); return;
}
__attribute__((noinline)) void fn_009a1ed5(X86 *RECOMP_CTX c) {
    wr32(0xadaf0cu, (uint32_t)(c->r[0]));  /* 009a1ed5 MOV dword ptr [0xadaf0c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a1eda RET */
}
__attribute__((noinline)) void fn_009a1ee0(X86 *RECOMP_CTX c) {
    {   /* 009a1ee0 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a1ee5u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9a1ee0u; recomp_jump(c, 0x9a1ee5u); return;
}
__attribute__((noinline)) void fn_009a1ee5(X86 *RECOMP_CTX c) {
    wr32(0xadaf28u, (uint32_t)(c->r[0]));  /* 009a1ee5 MOV dword ptr [0xadaf28],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a1eea RET */
}
__attribute__((noinline)) void fn_009a1ef0(X86 *RECOMP_CTX c) {
    {   /* 009a1ef0 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a1ef5u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9a1ef0u; recomp_jump(c, 0x9a1ef5u); return;
}
__attribute__((noinline)) void fn_009a1ef5(X86 *RECOMP_CTX c) {
    wr32(0xadaf40u, (uint32_t)(c->r[0]));  /* 009a1ef5 MOV dword ptr [0xadaf40],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a1efa RET */
}
__attribute__((noinline)) void fn_009a1f00(X86 *RECOMP_CTX c) {
    {   /* 009a1f00 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a1f05u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9a1f00u; recomp_jump(c, 0x9a1f05u); return;
}
__attribute__((noinline)) void fn_009a1f05(X86 *RECOMP_CTX c) {
    wr32(0xadaf3cu, (uint32_t)(c->r[0]));  /* 009a1f05 MOV dword ptr [0xadaf3c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a1f0a RET */
}
__attribute__((noinline)) void fn_009a1f10(X86 *RECOMP_CTX c) {
    {   /* 009a1f10 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a1f15u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9a1f10u; recomp_jump(c, 0x9a1f15u); return;
}
__attribute__((noinline)) void fn_009a1f15(X86 *RECOMP_CTX c) {
    wr32(0xadb000u, (uint32_t)(c->r[0]));  /* 009a1f15 MOV dword ptr [0xadb000],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a1f1a RET */
}
__attribute__((noinline)) void fn_009a1f20(X86 *RECOMP_CTX c) {
    {   /* 009a1f20 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a1f25u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9a1f20u; recomp_jump(c, 0x9a1f25u); return;
}
__attribute__((noinline)) void fn_009a1f25(X86 *RECOMP_CTX c) {
    wr32(0xadaf38u, (uint32_t)(c->r[0]));  /* 009a1f25 MOV dword ptr [0xadaf38],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a1f2a RET */
}
__attribute__((noinline)) void fn_009a1f30(X86 *RECOMP_CTX c) {
    {   /* 009a1f30 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a1f35u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9a1f30u; recomp_jump(c, 0x9a1f35u); return;
}
__attribute__((noinline)) void fn_009a1f35(X86 *RECOMP_CTX c) {
    wr32(0xadaf1cu, (uint32_t)(c->r[0]));  /* 009a1f35 MOV dword ptr [0xadaf1c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a1f3a RET */
}
__attribute__((noinline)) void fn_009a1f40(X86 *RECOMP_CTX c) {
    {   /* 009a1f40 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a1f45u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9a1f40u; recomp_jump(c, 0x9a1f45u); return;
}
__attribute__((noinline)) void fn_009a1f45(X86 *RECOMP_CTX c) {
    wr32(0xadb008u, (uint32_t)(c->r[0]));  /* 009a1f45 MOV dword ptr [0xadb008],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a1f4a RET */
}
__attribute__((noinline)) void fn_009a1f50(X86 *RECOMP_CTX c) {
    c->r[1] = 0xadb010u;  /* 009a1f50 MOV ECX,0xadb010 */
    c->eip = 0x9a1f55u; recomp_jump(c, 0x6f0c20u); return;  /* 009a1f55 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009a1f60(X86 *RECOMP_CTX c) {
    c->r[1] = 0xadaf80u;  /* 009a1f60 MOV ECX,0xadaf80 */
    {   /* 009a1f65 CALL 0x497b00 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a1f6au);
        recomp_call(c, 0x497b00u);
    }
    c->eip = 0x9a1f65u; recomp_jump(c, 0x9a1f6au); return;
}
__attribute__((noinline)) void fn_009a1f6a(X86 *RECOMP_CTX c) {
    {   /* 009a1f6a PUSH 0x9e0640 */
        uint32_t v_ = 0x9e0640u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a1f6f CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a1f74u);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a1f6fu; recomp_jump(c, 0x9a1f74u); return;
}
__attribute__((noinline)) void fn_009a1f74(X86 *RECOMP_CTX c) {
    {   /* 009a1f74 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a1f75 RET */
}
__attribute__((noinline)) void fn_009a1f80(X86 *RECOMP_CTX c) {
    {   /* 009a1f80 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a1f82 PUSH 0xa01af8 */
        uint32_t v_ = 0xa01af8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadaf2cu;  /* 009a1f87 MOV ECX,0xadaf2c */
    {   /* 009a1f8c CALL 0x4042f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a1f91u);
        recomp_call(c, 0x4042f0u);
    }
    c->eip = 0x9a1f8cu; recomp_jump(c, 0x9a1f91u); return;
}
__attribute__((noinline)) void fn_009a1f91(X86 *RECOMP_CTX c) {
    {   /* 009a1f91 PUSH 0x9e0650 */
        uint32_t v_ = 0x9e0650u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a1f96 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a1f9bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a1f96u; recomp_jump(c, 0x9a1f9bu); return;
}
__attribute__((noinline)) void fn_009a1f9b(X86 *RECOMP_CTX c) {
    {   /* 009a1f9b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a1f9c RET */
}
__attribute__((noinline)) void fn_009a1fa0(X86 *RECOMP_CTX c) {
    {   /* 009a1fa0 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a1fa5u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9a1fa0u; recomp_jump(c, 0x9a1fa5u); return;
}
__attribute__((noinline)) void fn_009a1fa5(X86 *RECOMP_CTX c) {
    wr32(0xadb0b4u, (uint32_t)(c->r[0]));  /* 009a1fa5 MOV dword ptr [0xadb0b4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a1faa RET */
}
__attribute__((noinline)) void fn_009a1fb0(X86 *RECOMP_CTX c) {
    {   /* 009a1fb0 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a1fb5u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9a1fb0u; recomp_jump(c, 0x9a1fb5u); return;
}
__attribute__((noinline)) void fn_009a1fb5(X86 *RECOMP_CTX c) {
    wr32(0xadb090u, (uint32_t)(c->r[0]));  /* 009a1fb5 MOV dword ptr [0xadb090],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a1fba RET */
}
__attribute__((noinline)) void fn_009a1fc0(X86 *RECOMP_CTX c) {
    {   /* 009a1fc0 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a1fc5u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9a1fc0u; recomp_jump(c, 0x9a1fc5u); return;
}
__attribute__((noinline)) void fn_009a1fc5(X86 *RECOMP_CTX c) {
    wr32(0xadb0a8u, (uint32_t)(c->r[0]));  /* 009a1fc5 MOV dword ptr [0xadb0a8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a1fca RET */
}
__attribute__((noinline)) void fn_009a1fd0(X86 *RECOMP_CTX c) {
    {   /* 009a1fd0 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a1fd5u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9a1fd0u; recomp_jump(c, 0x9a1fd5u); return;
}
__attribute__((noinline)) void fn_009a1fd5(X86 *RECOMP_CTX c) {
    wr32(0xadb110u, (uint32_t)(c->r[0]));  /* 009a1fd5 MOV dword ptr [0xadb110],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a1fda RET */
}
__attribute__((noinline)) void fn_009a1fe0(X86 *RECOMP_CTX c) {
    {   /* 009a1fe0 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a1fe5u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9a1fe0u; recomp_jump(c, 0x9a1fe5u); return;
}
__attribute__((noinline)) void fn_009a1fe5(X86 *RECOMP_CTX c) {
    wr32(0xadb0ccu, (uint32_t)(c->r[0]));  /* 009a1fe5 MOV dword ptr [0xadb0cc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a1fea RET */
}
__attribute__((noinline)) void fn_009a1ff0(X86 *RECOMP_CTX c) {
    {   /* 009a1ff0 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a1ff5u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9a1ff0u; recomp_jump(c, 0x9a1ff5u); return;
}
__attribute__((noinline)) void fn_009a1ff5(X86 *RECOMP_CTX c) {
    wr32(0xadb084u, (uint32_t)(c->r[0]));  /* 009a1ff5 MOV dword ptr [0xadb084],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a1ffa RET */
}
__attribute__((noinline)) void fn_009a2000(X86 *RECOMP_CTX c) {
    {   /* 009a2000 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a2005u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9a2000u; recomp_jump(c, 0x9a2005u); return;
}
__attribute__((noinline)) void fn_009a2005(X86 *RECOMP_CTX c) {
    wr32(0xadb124u, (uint32_t)(c->r[0]));  /* 009a2005 MOV dword ptr [0xadb124],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a200a RET */
}
__attribute__((noinline)) void fn_009a2010(X86 *RECOMP_CTX c) {
    {   /* 009a2010 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a2015u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9a2010u; recomp_jump(c, 0x9a2015u); return;
}
__attribute__((noinline)) void fn_009a2015(X86 *RECOMP_CTX c) {
    wr32(0xadb098u, (uint32_t)(c->r[0]));  /* 009a2015 MOV dword ptr [0xadb098],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a201a RET */
}
__attribute__((noinline)) void fn_009a2020(X86 *RECOMP_CTX c) {
    {   /* 009a2020 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a2025u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9a2020u; recomp_jump(c, 0x9a2025u); return;
}
__attribute__((noinline)) void fn_009a2025(X86 *RECOMP_CTX c) {
    wr32(0xadb0a0u, (uint32_t)(c->r[0]));  /* 009a2025 MOV dword ptr [0xadb0a0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a202a RET */
}
__attribute__((noinline)) void fn_009a2030(X86 *RECOMP_CTX c) {
    {   /* 009a2030 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a2035u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9a2030u; recomp_jump(c, 0x9a2035u); return;
}
__attribute__((noinline)) void fn_009a2035(X86 *RECOMP_CTX c) {
    wr32(0xadb130u, (uint32_t)(c->r[0]));  /* 009a2035 MOV dword ptr [0xadb130],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a203a RET */
}
__attribute__((noinline)) void fn_009a2040(X86 *RECOMP_CTX c) {
    {   /* 009a2040 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a2045u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9a2040u; recomp_jump(c, 0x9a2045u); return;
}
__attribute__((noinline)) void fn_009a2045(X86 *RECOMP_CTX c) {
    wr32(0xadb108u, (uint32_t)(c->r[0]));  /* 009a2045 MOV dword ptr [0xadb108],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a204a RET */
}
__attribute__((noinline)) void fn_009a2050(X86 *RECOMP_CTX c) {
    {   /* 009a2050 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a2055u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9a2050u; recomp_jump(c, 0x9a2055u); return;
}
__attribute__((noinline)) void fn_009a2055(X86 *RECOMP_CTX c) {
    wr32(0xadb09cu, (uint32_t)(c->r[0]));  /* 009a2055 MOV dword ptr [0xadb09c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a205a RET */
}
__attribute__((noinline)) void fn_009a2060(X86 *RECOMP_CTX c) {
    {   /* 009a2060 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a2065u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9a2060u; recomp_jump(c, 0x9a2065u); return;
}
__attribute__((noinline)) void fn_009a2065(X86 *RECOMP_CTX c) {
    wr32(0xadb120u, (uint32_t)(c->r[0]));  /* 009a2065 MOV dword ptr [0xadb120],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a206a RET */
}
__attribute__((noinline)) void fn_009a2070(X86 *RECOMP_CTX c) {
    {   /* 009a2070 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a2075u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9a2070u; recomp_jump(c, 0x9a2075u); return;
}
__attribute__((noinline)) void fn_009a2075(X86 *RECOMP_CTX c) {
    wr32(0xadb094u, (uint32_t)(c->r[0]));  /* 009a2075 MOV dword ptr [0xadb094],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a207a RET */
}
__attribute__((noinline)) void fn_009a2080(X86 *RECOMP_CTX c) {
    {   /* 009a2080 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a2085u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9a2080u; recomp_jump(c, 0x9a2085u); return;
}
__attribute__((noinline)) void fn_009a2085(X86 *RECOMP_CTX c) {
    wr32(0xadb0b8u, (uint32_t)(c->r[0]));  /* 009a2085 MOV dword ptr [0xadb0b8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a208a RET */
}
__attribute__((noinline)) void fn_009a2090(X86 *RECOMP_CTX c) {
    {   /* 009a2090 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a2095u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9a2090u; recomp_jump(c, 0x9a2095u); return;
}
__attribute__((noinline)) void fn_009a2095(X86 *RECOMP_CTX c) {
    wr32(0xadb0e0u, (uint32_t)(c->r[0]));  /* 009a2095 MOV dword ptr [0xadb0e0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a209a RET */
}
__attribute__((noinline)) void fn_009a20a0(X86 *RECOMP_CTX c) {
    {   /* 009a20a0 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a20a5u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9a20a0u; recomp_jump(c, 0x9a20a5u); return;
}
__attribute__((noinline)) void fn_009a20a5(X86 *RECOMP_CTX c) {
    wr32(0xadb0dcu, (uint32_t)(c->r[0]));  /* 009a20a5 MOV dword ptr [0xadb0dc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a20aa RET */
}
__attribute__((noinline)) void fn_009a20b0(X86 *RECOMP_CTX c) {
    {   /* 009a20b0 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a20b5u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9a20b0u; recomp_jump(c, 0x9a20b5u); return;
}
__attribute__((noinline)) void fn_009a20b5(X86 *RECOMP_CTX c) {
    wr32(0xadb104u, (uint32_t)(c->r[0]));  /* 009a20b5 MOV dword ptr [0xadb104],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a20ba RET */
}
__attribute__((noinline)) void fn_009a20c0(X86 *RECOMP_CTX c) {
    {   /* 009a20c0 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a20c5u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9a20c0u; recomp_jump(c, 0x9a20c5u); return;
}
__attribute__((noinline)) void fn_009a20c5(X86 *RECOMP_CTX c) {
    wr32(0xadb0d0u, (uint32_t)(c->r[0]));  /* 009a20c5 MOV dword ptr [0xadb0d0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a20ca RET */
}
__attribute__((noinline)) void fn_009a20d0(X86 *RECOMP_CTX c) {
    {   /* 009a20d0 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a20d5u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9a20d0u; recomp_jump(c, 0x9a20d5u); return;
}
__attribute__((noinline)) void fn_009a20d5(X86 *RECOMP_CTX c) {
    wr32(0xadb0a4u, (uint32_t)(c->r[0]));  /* 009a20d5 MOV dword ptr [0xadb0a4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a20da RET */
}
__attribute__((noinline)) void fn_009a20e0(X86 *RECOMP_CTX c) {
    {   /* 009a20e0 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a20e5u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9a20e0u; recomp_jump(c, 0x9a20e5u); return;
}
__attribute__((noinline)) void fn_009a20e5(X86 *RECOMP_CTX c) {
    wr32(0xadb10cu, (uint32_t)(c->r[0]));  /* 009a20e5 MOV dword ptr [0xadb10c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a20ea RET */
}
__attribute__((noinline)) void fn_009a20f0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xadb11cu;  /* 009a20f0 MOV ECX,0xadb11c */
    c->eip = 0x9a20f5u; recomp_jump(c, 0x6f0c20u); return;  /* 009a20f5 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009a2100(X86 *RECOMP_CTX c) {
    {   /* 009a2100 PUSH 0x9e0660 */
        uint32_t v_ = 0x9e0660u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a2105 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a210au);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a2105u; recomp_jump(c, 0x9a210au); return;
}
__attribute__((noinline)) void fn_009a210a(X86 *RECOMP_CTX c) {
    {   /* 009a210a POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a210b RET */
}
__attribute__((noinline)) void fn_009a2110(X86 *RECOMP_CTX c) {
    {   /* 009a2110 PUSH 0x40000000 */
        uint32_t v_ = 0x40000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a2115 PUSH 0xa02230 */
        uint32_t v_ = 0xa02230u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadb0bcu;  /* 009a211a MOV ECX,0xadb0bc */
    {   /* 009a211f CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a2124u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9a211fu; recomp_jump(c, 0x9a2124u); return;
}
__attribute__((noinline)) void fn_009a2124(X86 *RECOMP_CTX c) {
    {   /* 009a2124 PUSH 0x9e0690 */
        uint32_t v_ = 0x9e0690u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a2129 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a212eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a2129u; recomp_jump(c, 0x9a212eu); return;
}
__attribute__((noinline)) void fn_009a212e(X86 *RECOMP_CTX c) {
    {   /* 009a212e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a212f RET */
}
__attribute__((noinline)) void fn_009a2130(X86 *RECOMP_CTX c) {
    {   /* 009a2130 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a2132 PUSH 0xa02254 */
        uint32_t v_ = 0xa02254u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadb0c4u;  /* 009a2137 MOV ECX,0xadb0c4 */
    {   /* 009a213c CALL 0x4042f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a2141u);
        recomp_call(c, 0x4042f0u);
    }
    c->eip = 0x9a213cu; recomp_jump(c, 0x9a2141u); return;
}
__attribute__((noinline)) void fn_009a2141(X86 *RECOMP_CTX c) {
    {   /* 009a2141 PUSH 0x9e06a0 */
        uint32_t v_ = 0x9e06a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a2146 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a214bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a2146u; recomp_jump(c, 0x9a214bu); return;
}
__attribute__((noinline)) void fn_009a214b(X86 *RECOMP_CTX c) {
    {   /* 009a214b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a214c RET */
}
__attribute__((noinline)) void fn_009a2150(X86 *RECOMP_CTX c) {
    {   /* 009a2150 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a2152 PUSH 0xa02274 */
        uint32_t v_ = 0xa02274u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadb07cu;  /* 009a2157 MOV ECX,0xadb07c */
    {   /* 009a215c CALL 0x4042f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a2161u);
        recomp_call(c, 0x4042f0u);
    }
    c->eip = 0x9a215cu; recomp_jump(c, 0x9a2161u); return;
}
__attribute__((noinline)) void fn_009a2161(X86 *RECOMP_CTX c) {
    {   /* 009a2161 PUSH 0x9e06b0 */
        uint32_t v_ = 0x9e06b0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a2166 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a216bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a2166u; recomp_jump(c, 0x9a216bu); return;
}
__attribute__((noinline)) void fn_009a216b(X86 *RECOMP_CTX c) {
    {   /* 009a216b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a216c RET */
}
__attribute__((noinline)) void fn_009a2170(X86 *RECOMP_CTX c) {
    {   /* 009a2170 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a2172 PUSH 0xa02290 */
        uint32_t v_ = 0xa02290u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadb074u;  /* 009a2177 MOV ECX,0xadb074 */
    {   /* 009a217c CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a2181u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9a217cu; recomp_jump(c, 0x9a2181u); return;
}
__attribute__((noinline)) void fn_009a2181(X86 *RECOMP_CTX c) {
    {   /* 009a2181 PUSH 0x9e06c0 */
        uint32_t v_ = 0x9e06c0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a2186 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a218bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a2186u; recomp_jump(c, 0x9a218bu); return;
}
__attribute__((noinline)) void fn_009a218b(X86 *RECOMP_CTX c) {
    {   /* 009a218b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a218c RET */
}
__attribute__((noinline)) void fn_009a2190(X86 *RECOMP_CTX c) {
    {   /* 009a2190 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a2192 PUSH 0xa022b0 */
        uint32_t v_ = 0xa022b0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadb0f0u;  /* 009a2197 MOV ECX,0xadb0f0 */
    {   /* 009a219c CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a21a1u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9a219cu; recomp_jump(c, 0x9a21a1u); return;
}
__attribute__((noinline)) void fn_009a21a1(X86 *RECOMP_CTX c) {
    {   /* 009a21a1 PUSH 0x9e06d0 */
        uint32_t v_ = 0x9e06d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a21a6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a21abu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a21a6u; recomp_jump(c, 0x9a21abu); return;
}
__attribute__((noinline)) void fn_009a21ab(X86 *RECOMP_CTX c) {
    {   /* 009a21ab POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a21ac RET */
}
__attribute__((noinline)) void fn_009a21b0(X86 *RECOMP_CTX c) {
    {   /* 009a21b0 PUSH 0x3e99999a */
        uint32_t v_ = 0x3e99999au;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a21b5 PUSH 0xa022cc */
        uint32_t v_ = 0xa022ccu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadb088u;  /* 009a21ba MOV ECX,0xadb088 */
    {   /* 009a21bf CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a21c4u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9a21bfu; recomp_jump(c, 0x9a21c4u); return;
}
__attribute__((noinline)) void fn_009a21c4(X86 *RECOMP_CTX c) {
    {   /* 009a21c4 PUSH 0x9e06e0 */
        uint32_t v_ = 0x9e06e0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a21c9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a21ceu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a21c9u; recomp_jump(c, 0x9a21ceu); return;
}
__attribute__((noinline)) void fn_009a21ce(X86 *RECOMP_CTX c) {
    {   /* 009a21ce POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a21cf RET */
}
__attribute__((noinline)) void fn_009a21d0(X86 *RECOMP_CTX c) {
    {   /* 009a21d0 PUSH 0xff */
        uint32_t v_ = 0xffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a21d5 PUSH 0xa022e8 */
        uint32_t v_ = 0xa022e8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadb0d4u;  /* 009a21da MOV ECX,0xadb0d4 */
    {   /* 009a21df CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a21e4u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9a21dfu; recomp_jump(c, 0x9a21e4u); return;
}
__attribute__((noinline)) void fn_009a21e4(X86 *RECOMP_CTX c) {
    {   /* 009a21e4 PUSH 0x9e06f0 */
        uint32_t v_ = 0x9e06f0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a21e9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a21eeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a21e9u; recomp_jump(c, 0x9a21eeu); return;
}
__attribute__((noinline)) void fn_009a21ee(X86 *RECOMP_CTX c) {
    {   /* 009a21ee POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a21ef RET */
}
__attribute__((noinline)) void fn_009a21f0(X86 *RECOMP_CTX c) {
    {   /* 009a21f0 PUSH 0xff */
        uint32_t v_ = 0xffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a21f5 PUSH 0xa02300 */
        uint32_t v_ = 0xa02300u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadb0acu;  /* 009a21fa MOV ECX,0xadb0ac */
    {   /* 009a21ff CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a2204u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9a21ffu; recomp_jump(c, 0x9a2204u); return;
}
__attribute__((noinline)) void fn_009a2204(X86 *RECOMP_CTX c) {
    {   /* 009a2204 PUSH 0x9e0700 */
        uint32_t v_ = 0x9e0700u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a2209 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a220eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a2209u; recomp_jump(c, 0x9a220eu); return;
}
__attribute__((noinline)) void fn_009a220e(X86 *RECOMP_CTX c) {
    {   /* 009a220e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a220f RET */
}
__attribute__((noinline)) void fn_009a2210(X86 *RECOMP_CTX c) {
    {   /* 009a2210 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a2212 PUSH 0xa02318 */
        uint32_t v_ = 0xa02318u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadb0f8u;  /* 009a2217 MOV ECX,0xadb0f8 */
    {   /* 009a221c CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a2221u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9a221cu; recomp_jump(c, 0x9a2221u); return;
}
__attribute__((noinline)) void fn_009a2221(X86 *RECOMP_CTX c) {
    {   /* 009a2221 PUSH 0x9e0710 */
        uint32_t v_ = 0x9e0710u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a2226 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a222bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a2226u; recomp_jump(c, 0x9a222bu); return;
}
__attribute__((noinline)) void fn_009a222b(X86 *RECOMP_CTX c) {
    {   /* 009a222b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a222c RET */
}
__attribute__((noinline)) void fn_009a2230(X86 *RECOMP_CTX c) {
    {   /* 009a2230 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a2232 PUSH 0xa02330 */
        uint32_t v_ = 0xa02330u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadb114u;  /* 009a2237 MOV ECX,0xadb114 */
    {   /* 009a223c CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a2241u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9a223cu; recomp_jump(c, 0x9a2241u); return;
}
__attribute__((noinline)) void fn_009a2241(X86 *RECOMP_CTX c) {
    {   /* 009a2241 PUSH 0x9e0720 */
        uint32_t v_ = 0x9e0720u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a2246 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a224bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a2246u; recomp_jump(c, 0x9a224bu); return;
}
__attribute__((noinline)) void fn_009a224b(X86 *RECOMP_CTX c) {
    {   /* 009a224b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a224c RET */
}
__attribute__((noinline)) void fn_009a2250(X86 *RECOMP_CTX c) {
    {   /* 009a2250 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a2252 PUSH 0xa02348 */
        uint32_t v_ = 0xa02348u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadb128u;  /* 009a2257 MOV ECX,0xadb128 */
    {   /* 009a225c CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a2261u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9a225cu; recomp_jump(c, 0x9a2261u); return;
}
__attribute__((noinline)) void fn_009a2261(X86 *RECOMP_CTX c) {
    {   /* 009a2261 PUSH 0x9e0730 */
        uint32_t v_ = 0x9e0730u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a2266 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a226bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a2266u; recomp_jump(c, 0x9a226bu); return;
}
__attribute__((noinline)) void fn_009a226b(X86 *RECOMP_CTX c) {
    {   /* 009a226b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a226c RET */
}
__attribute__((noinline)) void fn_009a2270(X86 *RECOMP_CTX c) {
    {   /* 009a2270 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a2272 PUSH 0xa02360 */
        uint32_t v_ = 0xa02360u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadb0e4u;  /* 009a2277 MOV ECX,0xadb0e4 */
    {   /* 009a227c CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a2281u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9a227cu; recomp_jump(c, 0x9a2281u); return;
}
__attribute__((noinline)) void fn_009a2281(X86 *RECOMP_CTX c) {
    {   /* 009a2281 PUSH 0x9e0740 */
        uint32_t v_ = 0x9e0740u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a2286 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a228bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a2286u; recomp_jump(c, 0x9a228bu); return;
}
__attribute__((noinline)) void fn_009a228b(X86 *RECOMP_CTX c) {
    {   /* 009a228b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a228c RET */
}
__attribute__((noinline)) void fn_009a2290(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadb0f0u);  /* 009a2290 MOV EAX,dword ptr [0xadb0f0] */
    wr32(0xadb100u, (uint32_t)(c->r[0]));  /* 009a2295 MOV dword ptr [0xadb100],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a229a RET */
}
__attribute__((noinline)) void fn_009a22a0(X86 *RECOMP_CTX c) {
    {   /* 009a22a0 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a22a5u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9a22a0u; recomp_jump(c, 0x9a22a5u); return;
}
__attribute__((noinline)) void fn_009a22a5(X86 *RECOMP_CTX c) {
    wr32(0xadb1c0u, (uint32_t)(c->r[0]));  /* 009a22a5 MOV dword ptr [0xadb1c0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a22aa RET */
}
__attribute__((noinline)) void fn_009a22b0(X86 *RECOMP_CTX c) {
    {   /* 009a22b0 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a22b5u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9a22b0u; recomp_jump(c, 0x9a22b5u); return;
}
__attribute__((noinline)) void fn_009a22b5(X86 *RECOMP_CTX c) {
    wr32(0xadb19cu, (uint32_t)(c->r[0]));  /* 009a22b5 MOV dword ptr [0xadb19c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a22ba RET */
}
__attribute__((noinline)) void fn_009a22c0(X86 *RECOMP_CTX c) {
    {   /* 009a22c0 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a22c5u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9a22c0u; recomp_jump(c, 0x9a22c5u); return;
}
__attribute__((noinline)) void fn_009a22c5(X86 *RECOMP_CTX c) {
    wr32(0xadb1bcu, (uint32_t)(c->r[0]));  /* 009a22c5 MOV dword ptr [0xadb1bc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a22ca RET */
}
__attribute__((noinline)) void fn_009a22d0(X86 *RECOMP_CTX c) {
    {   /* 009a22d0 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a22d5u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9a22d0u; recomp_jump(c, 0x9a22d5u); return;
}
__attribute__((noinline)) void fn_009a22d5(X86 *RECOMP_CTX c) {
    wr32(0xadb3acu, (uint32_t)(c->r[0]));  /* 009a22d5 MOV dword ptr [0xadb3ac],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a22da RET */
}
__attribute__((noinline)) void fn_009a22e0(X86 *RECOMP_CTX c) {
    {   /* 009a22e0 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a22e5u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9a22e0u; recomp_jump(c, 0x9a22e5u); return;
}
__attribute__((noinline)) void fn_009a22e5(X86 *RECOMP_CTX c) {
    wr32(0xadb380u, (uint32_t)(c->r[0]));  /* 009a22e5 MOV dword ptr [0xadb380],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a22ea RET */
}
__attribute__((noinline)) void fn_009a22f0(X86 *RECOMP_CTX c) {
    {   /* 009a22f0 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a22f5u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9a22f0u; recomp_jump(c, 0x9a22f5u); return;
}
__attribute__((noinline)) void fn_009a22f5(X86 *RECOMP_CTX c) {
    wr32(0xadb198u, (uint32_t)(c->r[0]));  /* 009a22f5 MOV dword ptr [0xadb198],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a22fa RET */
}
__attribute__((noinline)) void fn_009a2300(X86 *RECOMP_CTX c) {
    {   /* 009a2300 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a2305u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9a2300u; recomp_jump(c, 0x9a2305u); return;
}
__attribute__((noinline)) void fn_009a2305(X86 *RECOMP_CTX c) {
    wr32(0xadb3c8u, (uint32_t)(c->r[0]));  /* 009a2305 MOV dword ptr [0xadb3c8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a230a RET */
}
__attribute__((noinline)) void fn_009a2310(X86 *RECOMP_CTX c) {
    {   /* 009a2310 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a2315u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9a2310u; recomp_jump(c, 0x9a2315u); return;
}
__attribute__((noinline)) void fn_009a2315(X86 *RECOMP_CTX c) {
    wr32(0xadb1a4u, (uint32_t)(c->r[0]));  /* 009a2315 MOV dword ptr [0xadb1a4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a231a RET */
}
__attribute__((noinline)) void fn_009a2320(X86 *RECOMP_CTX c) {
    {   /* 009a2320 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a2325u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9a2320u; recomp_jump(c, 0x9a2325u); return;
}
__attribute__((noinline)) void fn_009a2325(X86 *RECOMP_CTX c) {
    wr32(0xadb1acu, (uint32_t)(c->r[0]));  /* 009a2325 MOV dword ptr [0xadb1ac],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a232a RET */
}
__attribute__((noinline)) void fn_009a2330(X86 *RECOMP_CTX c) {
    {   /* 009a2330 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a2335u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9a2330u; recomp_jump(c, 0x9a2335u); return;
}
__attribute__((noinline)) void fn_009a2335(X86 *RECOMP_CTX c) {
    wr32(0xadb3ccu, (uint32_t)(c->r[0]));  /* 009a2335 MOV dword ptr [0xadb3cc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a233a RET */
}
__attribute__((noinline)) void fn_009a2340(X86 *RECOMP_CTX c) {
    {   /* 009a2340 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a2345u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9a2340u; recomp_jump(c, 0x9a2345u); return;
}
__attribute__((noinline)) void fn_009a2345(X86 *RECOMP_CTX c) {
    wr32(0xadb39cu, (uint32_t)(c->r[0]));  /* 009a2345 MOV dword ptr [0xadb39c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a234a RET */
}
__attribute__((noinline)) void fn_009a2350(X86 *RECOMP_CTX c) {
    {   /* 009a2350 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a2355u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9a2350u; recomp_jump(c, 0x9a2355u); return;
}
__attribute__((noinline)) void fn_009a2355(X86 *RECOMP_CTX c) {
    wr32(0xadb1a8u, (uint32_t)(c->r[0]));  /* 009a2355 MOV dword ptr [0xadb1a8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a235a RET */
}
__attribute__((noinline)) void fn_009a2360(X86 *RECOMP_CTX c) {
    {   /* 009a2360 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a2365u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9a2360u; recomp_jump(c, 0x9a2365u); return;
}
__attribute__((noinline)) void fn_009a2365(X86 *RECOMP_CTX c) {
    wr32(0xadb3c4u, (uint32_t)(c->r[0]));  /* 009a2365 MOV dword ptr [0xadb3c4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a236a RET */
}
__attribute__((noinline)) void fn_009a2370(X86 *RECOMP_CTX c) {
    {   /* 009a2370 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a2375u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9a2370u; recomp_jump(c, 0x9a2375u); return;
}
__attribute__((noinline)) void fn_009a2375(X86 *RECOMP_CTX c) {
    wr32(0xadb1a0u, (uint32_t)(c->r[0]));  /* 009a2375 MOV dword ptr [0xadb1a0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a237a RET */
}
__attribute__((noinline)) void fn_009a2380(X86 *RECOMP_CTX c) {
    {   /* 009a2380 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a2385u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9a2380u; recomp_jump(c, 0x9a2385u); return;
}
__attribute__((noinline)) void fn_009a2385(X86 *RECOMP_CTX c) {
    wr32(0xadb1ccu, (uint32_t)(c->r[0]));  /* 009a2385 MOV dword ptr [0xadb1cc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a238a RET */
}
__attribute__((noinline)) void fn_009a2390(X86 *RECOMP_CTX c) {
    {   /* 009a2390 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a2395u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9a2390u; recomp_jump(c, 0x9a2395u); return;
}
__attribute__((noinline)) void fn_009a2395(X86 *RECOMP_CTX c) {
    wr32(0xadb38cu, (uint32_t)(c->r[0]));  /* 009a2395 MOV dword ptr [0xadb38c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a239a RET */
}
__attribute__((noinline)) void fn_009a23a0(X86 *RECOMP_CTX c) {
    {   /* 009a23a0 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a23a5u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9a23a0u; recomp_jump(c, 0x9a23a5u); return;
}
__attribute__((noinline)) void fn_009a23a5(X86 *RECOMP_CTX c) {
    wr32(0xadb388u, (uint32_t)(c->r[0]));  /* 009a23a5 MOV dword ptr [0xadb388],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a23aa RET */
}
__attribute__((noinline)) void fn_009a23b0(X86 *RECOMP_CTX c) {
    {   /* 009a23b0 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a23b5u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9a23b0u; recomp_jump(c, 0x9a23b5u); return;
}
__attribute__((noinline)) void fn_009a23b5(X86 *RECOMP_CTX c) {
    wr32(0xadb398u, (uint32_t)(c->r[0]));  /* 009a23b5 MOV dword ptr [0xadb398],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a23ba RET */
}
__attribute__((noinline)) void fn_009a23c0(X86 *RECOMP_CTX c) {
    {   /* 009a23c0 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a23c5u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9a23c0u; recomp_jump(c, 0x9a23c5u); return;
}
__attribute__((noinline)) void fn_009a23c5(X86 *RECOMP_CTX c) {
    wr32(0xadb384u, (uint32_t)(c->r[0]));  /* 009a23c5 MOV dword ptr [0xadb384],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a23ca RET */
}
__attribute__((noinline)) void fn_009a23d0(X86 *RECOMP_CTX c) {
    {   /* 009a23d0 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a23d5u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9a23d0u; recomp_jump(c, 0x9a23d5u); return;
}
__attribute__((noinline)) void fn_009a23d5(X86 *RECOMP_CTX c) {
    wr32(0xadb1b0u, (uint32_t)(c->r[0]));  /* 009a23d5 MOV dword ptr [0xadb1b0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a23da RET */
}
__attribute__((noinline)) void fn_009a23e0(X86 *RECOMP_CTX c) {
    {   /* 009a23e0 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a23e5u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9a23e0u; recomp_jump(c, 0x9a23e5u); return;
}
__attribute__((noinline)) void fn_009a23e5(X86 *RECOMP_CTX c) {
    wr32(0xadb3a0u, (uint32_t)(c->r[0]));  /* 009a23e5 MOV dword ptr [0xadb3a0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a23ea RET */
}
__attribute__((noinline)) void fn_009a23f0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xadb3c0u;  /* 009a23f0 MOV ECX,0xadb3c0 */
    c->eip = 0x9a23f5u; recomp_jump(c, 0x6f0c20u); return;  /* 009a23f5 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009a2400(X86 *RECOMP_CTX c) {
    {   /* 009a2400 PUSH 0xa029d4 */
        uint32_t v_ = 0xa029d4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a2405 PUSH 0xa029c0 */
        uint32_t v_ = 0xa029c0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadb390u;  /* 009a240a MOV ECX,0xadb390 */
    {   /* 009a240f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a2414u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9a240fu; recomp_jump(c, 0x9a2414u); return;
}
__attribute__((noinline)) void fn_009a2414(X86 *RECOMP_CTX c) {
    {   /* 009a2414 PUSH 0x9e07a0 */
        uint32_t v_ = 0x9e07a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a2419 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a241eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a2419u; recomp_jump(c, 0x9a241eu); return;
}
__attribute__((noinline)) void fn_009a241e(X86 *RECOMP_CTX c) {
    {   /* 009a241e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a241f RET */
}
__attribute__((noinline)) void fn_009a2420(X86 *RECOMP_CTX c) {
    {   /* 009a2420 PUSH 0x44800000 */
        uint32_t v_ = 0x44800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a2425 PUSH 0xa029e0 */
        uint32_t v_ = 0xa029e0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadb1d0u;  /* 009a242a MOV ECX,0xadb1d0 */
    {   /* 009a242f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a2434u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a242fu; recomp_jump(c, 0x9a2434u); return;
}
__attribute__((noinline)) void fn_009a2434(X86 *RECOMP_CTX c) {
    {   /* 009a2434 PUSH 0x9e07b0 */
        uint32_t v_ = 0x9e07b0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a2439 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a243eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a2439u; recomp_jump(c, 0x9a243eu); return;
}
__attribute__((noinline)) void fn_009a243e(X86 *RECOMP_CTX c) {
    {   /* 009a243e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a243f RET */
}
__attribute__((noinline)) void fn_009a2440(X86 *RECOMP_CTX c) {
    {   /* 009a2440 PUSH 0x48 */
        uint32_t v_ = 0x48u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a2442 PUSH 0xa029f8 */
        uint32_t v_ = 0xa029f8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadb3b0u;  /* 009a2447 MOV ECX,0xadb3b0 */
    {   /* 009a244c CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a2451u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x9a244cu; recomp_jump(c, 0x9a2451u); return;
}
__attribute__((noinline)) void fn_009a2451(X86 *RECOMP_CTX c) {
    {   /* 009a2451 PUSH 0x9e07c0 */
        uint32_t v_ = 0x9e07c0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a2456 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a245bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a2456u; recomp_jump(c, 0x9a245bu); return;
}
__attribute__((noinline)) void fn_009a245b(X86 *RECOMP_CTX c) {
    {   /* 009a245b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a245c RET */
}
__attribute__((noinline)) void fn_009a2460(X86 *RECOMP_CTX c) {
    {   /* 009a2460 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a2462 PUSH 0xa02a0c */
        uint32_t v_ = 0xa02a0cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadb1c4u;  /* 009a2467 MOV ECX,0xadb1c4 */
    {   /* 009a246c CALL 0x4042f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a2471u);
        recomp_call(c, 0x4042f0u);
    }
    c->eip = 0x9a246cu; recomp_jump(c, 0x9a2471u); return;
}
__attribute__((noinline)) void fn_009a2471(X86 *RECOMP_CTX c) {
    {   /* 009a2471 PUSH 0x9e07d0 */
        uint32_t v_ = 0x9e07d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a2476 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a247bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a2476u; recomp_jump(c, 0x9a247bu); return;
}
__attribute__((noinline)) void fn_009a247b(X86 *RECOMP_CTX c) {
    {   /* 009a247b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a247c RET */
}
__attribute__((noinline)) void fn_009a2480(X86 *RECOMP_CTX c) {
    {   /* 009a2480 PUSH 0x3c888889 */
        uint32_t v_ = 0x3c888889u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a2485 PUSH 0xa02a20 */
        uint32_t v_ = 0xa02a20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadb3a4u;  /* 009a248a MOV ECX,0xadb3a4 */
    {   /* 009a248f CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a2494u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9a248fu; recomp_jump(c, 0x9a2494u); return;
}
__attribute__((noinline)) void fn_009a2494(X86 *RECOMP_CTX c) {
    {   /* 009a2494 PUSH 0x9e07e0 */
        uint32_t v_ = 0x9e07e0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a2499 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a249eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a2499u; recomp_jump(c, 0x9a249eu); return;
}
__attribute__((noinline)) void fn_009a249e(X86 *RECOMP_CTX c) {
    {   /* 009a249e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a249f RET */
}
__attribute__((noinline)) void fn_009a24a0(X86 *RECOMP_CTX c) {
    {   /* 009a24a0 PUSH 0x41200000 */
        uint32_t v_ = 0x41200000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a24a5 PUSH 0xa02a30 */
        uint32_t v_ = 0xa02a30u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadb1d8u;  /* 009a24aa MOV ECX,0xadb1d8 */
    {   /* 009a24af CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a24b4u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9a24afu; recomp_jump(c, 0x9a24b4u); return;
}
__attribute__((noinline)) void fn_009a24b4(X86 *RECOMP_CTX c) {
    {   /* 009a24b4 PUSH 0x9e07f0 */
        uint32_t v_ = 0x9e07f0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a24b9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a24beu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a24b9u; recomp_jump(c, 0x9a24beu); return;
}
__attribute__((noinline)) void fn_009a24be(X86 *RECOMP_CTX c) {
    {   /* 009a24be POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a24bf RET */
}
__attribute__((noinline)) void fn_009a24c0(X86 *RECOMP_CTX c) {
    {   /* 009a24c0 PUSH 0xa */
        uint32_t v_ = 0xau;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a24c2 PUSH 0xa02a48 */
        uint32_t v_ = 0xa02a48u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadb1b4u;  /* 009a24c7 MOV ECX,0xadb1b4 */
    {   /* 009a24cc CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a24d1u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9a24ccu; recomp_jump(c, 0x9a24d1u); return;
}
__attribute__((noinline)) void fn_009a24d1(X86 *RECOMP_CTX c) {
    {   /* 009a24d1 PUSH 0x9e0800 */
        uint32_t v_ = 0x9e0800u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a24d6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a24dbu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a24d6u; recomp_jump(c, 0x9a24dbu); return;
}
__attribute__((noinline)) void fn_009a24db(X86 *RECOMP_CTX c) {
    {   /* 009a24db POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a24dc RET */
}
__attribute__((noinline)) void fn_009a24e0(X86 *RECOMP_CTX c) {
    {   /* 009a24e0 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a24e2 PUSH 0xa02a64 */
        uint32_t v_ = 0xa02a64u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadb3b8u;  /* 009a24e7 MOV ECX,0xadb3b8 */
    {   /* 009a24ec CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a24f1u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9a24ecu; recomp_jump(c, 0x9a24f1u); return;
}
__attribute__((noinline)) void fn_009a24f1(X86 *RECOMP_CTX c) {
    {   /* 009a24f1 PUSH 0x9e0810 */
        uint32_t v_ = 0x9e0810u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a24f6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a24fbu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a24f6u; recomp_jump(c, 0x9a24fbu); return;
}
__attribute__((noinline)) void fn_009a24fb(X86 *RECOMP_CTX c) {
    {   /* 009a24fb POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a24fc RET */
}
__attribute__((noinline)) void fn_009a2500(X86 *RECOMP_CTX c) {
    {   /* 009a2500 PUSH 0x9e0760 */
        uint32_t v_ = 0x9e0760u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a2505 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a250au);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a2505u; recomp_jump(c, 0x9a250au); return;
}
__attribute__((noinline)) void fn_009a250a(X86 *RECOMP_CTX c) {
    {   /* 009a250a POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a250b RET */
}
__attribute__((noinline)) void fn_009a2510(X86 *RECOMP_CTX c) {
    c->r[1] = 0xadb200u;  /* 009a2510 MOV ECX,0xadb200 */
    {   /* 009a2515 CALL 0x48fcb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a251au);
        recomp_call(c, 0x48fcb0u);
    }
    c->eip = 0x9a2515u; recomp_jump(c, 0x9a251au); return;
}
__attribute__((noinline)) void fn_009a251a(X86 *RECOMP_CTX c) {
    {   /* 009a251a PUSH 0x9e0750 */
        uint32_t v_ = 0x9e0750u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a251f CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a2524u);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a251fu; recomp_jump(c, 0x9a2524u); return;
}
__attribute__((noinline)) void fn_009a2524(X86 *RECOMP_CTX c) {
    {   /* 009a2524 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a2525 RET */
}
__attribute__((noinline)) void fn_009a2530(X86 *RECOMP_CTX c) {
    {   /* 009a2530 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a2532 PUSH 0xa02a7c */
        uint32_t v_ = 0xa02a7cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadb18cu;  /* 009a2537 MOV ECX,0xadb18c */
    {   /* 009a253c CALL 0x4042f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a2541u);
        recomp_call(c, 0x4042f0u);
    }
    c->eip = 0x9a253cu; recomp_jump(c, 0x9a2541u); return;
}
__attribute__((noinline)) void fn_009a2541(X86 *RECOMP_CTX c) {
    {   /* 009a2541 PUSH 0x9e0820 */
        uint32_t v_ = 0x9e0820u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a2546 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a254bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a2546u; recomp_jump(c, 0x9a254bu); return;
}
__attribute__((noinline)) void fn_009a254b(X86 *RECOMP_CTX c) {
    {   /* 009a254b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a254c RET */
}
__attribute__((noinline)) void fn_009a2550(X86 *RECOMP_CTX c) {
    {   /* 009a2550 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a2555u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9a2550u; recomp_jump(c, 0x9a2555u); return;
}
__attribute__((noinline)) void fn_009a2555(X86 *RECOMP_CTX c) {
    wr32(0xadb4e4u, (uint32_t)(c->r[0]));  /* 009a2555 MOV dword ptr [0xadb4e4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a255a RET */
}
__attribute__((noinline)) void fn_009a2560(X86 *RECOMP_CTX c) {
    {   /* 009a2560 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a2565u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9a2560u; recomp_jump(c, 0x9a2565u); return;
}
__attribute__((noinline)) void fn_009a2565(X86 *RECOMP_CTX c) {
    wr32(0xadb4bcu, (uint32_t)(c->r[0]));  /* 009a2565 MOV dword ptr [0xadb4bc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a256a RET */
}
__attribute__((noinline)) void fn_009a2570(X86 *RECOMP_CTX c) {
    {   /* 009a2570 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a2575u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9a2570u; recomp_jump(c, 0x9a2575u); return;
}
__attribute__((noinline)) void fn_009a2575(X86 *RECOMP_CTX c) {
    wr32(0xadb4e0u, (uint32_t)(c->r[0]));  /* 009a2575 MOV dword ptr [0xadb4e0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a257a RET */
}
__attribute__((noinline)) void fn_009a2580(X86 *RECOMP_CTX c) {
    {   /* 009a2580 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a2585u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9a2580u; recomp_jump(c, 0x9a2585u); return;
}
__attribute__((noinline)) void fn_009a2585(X86 *RECOMP_CTX c) {
    wr32(0xadb524u, (uint32_t)(c->r[0]));  /* 009a2585 MOV dword ptr [0xadb524],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a258a RET */
}
__attribute__((noinline)) void fn_009a2590(X86 *RECOMP_CTX c) {
    {   /* 009a2590 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a2595u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9a2590u; recomp_jump(c, 0x9a2595u); return;
}
__attribute__((noinline)) void fn_009a2595(X86 *RECOMP_CTX c) {
    wr32(0xadb4ecu, (uint32_t)(c->r[0]));  /* 009a2595 MOV dword ptr [0xadb4ec],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a259a RET */
}
__attribute__((noinline)) void fn_009a25a0(X86 *RECOMP_CTX c) {
    {   /* 009a25a0 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a25a5u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9a25a0u; recomp_jump(c, 0x9a25a5u); return;
}
__attribute__((noinline)) void fn_009a25a5(X86 *RECOMP_CTX c) {
    wr32(0xadb4b8u, (uint32_t)(c->r[0]));  /* 009a25a5 MOV dword ptr [0xadb4b8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a25aa RET */
}
__attribute__((noinline)) void fn_009a25b0(X86 *RECOMP_CTX c) {
    {   /* 009a25b0 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a25b5u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9a25b0u; recomp_jump(c, 0x9a25b5u); return;
}
__attribute__((noinline)) void fn_009a25b5(X86 *RECOMP_CTX c) {
    wr32(0xadb530u, (uint32_t)(c->r[0]));  /* 009a25b5 MOV dword ptr [0xadb530],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a25ba RET */
}
__attribute__((noinline)) void fn_009a25c0(X86 *RECOMP_CTX c) {
    {   /* 009a25c0 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a25c5u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9a25c0u; recomp_jump(c, 0x9a25c5u); return;
}
__attribute__((noinline)) void fn_009a25c5(X86 *RECOMP_CTX c) {
    wr32(0xadb4d0u, (uint32_t)(c->r[0]));  /* 009a25c5 MOV dword ptr [0xadb4d0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a25ca RET */
}
__attribute__((noinline)) void fn_009a25d0(X86 *RECOMP_CTX c) {
    {   /* 009a25d0 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a25d5u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9a25d0u; recomp_jump(c, 0x9a25d5u); return;
}
__attribute__((noinline)) void fn_009a25d5(X86 *RECOMP_CTX c) {
    wr32(0xadb4d8u, (uint32_t)(c->r[0]));  /* 009a25d5 MOV dword ptr [0xadb4d8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a25da RET */
}
__attribute__((noinline)) void fn_009a25e0(X86 *RECOMP_CTX c) {
    {   /* 009a25e0 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a25e5u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9a25e0u; recomp_jump(c, 0x9a25e5u); return;
}
__attribute__((noinline)) void fn_009a25e5(X86 *RECOMP_CTX c) {
    wr32(0xadb534u, (uint32_t)(c->r[0]));  /* 009a25e5 MOV dword ptr [0xadb534],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a25ea RET */
}
__attribute__((noinline)) void fn_009a25f0(X86 *RECOMP_CTX c) {
    {   /* 009a25f0 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a25f5u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9a25f0u; recomp_jump(c, 0x9a25f5u); return;
}
__attribute__((noinline)) void fn_009a25f5(X86 *RECOMP_CTX c) {
    wr32(0xadb51cu, (uint32_t)(c->r[0]));  /* 009a25f5 MOV dword ptr [0xadb51c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a25fa RET */
}
__attribute__((noinline)) void fn_009a2600(X86 *RECOMP_CTX c) {
    {   /* 009a2600 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a2605u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9a2600u; recomp_jump(c, 0x9a2605u); return;
}
__attribute__((noinline)) void fn_009a2605(X86 *RECOMP_CTX c) {
    wr32(0xadb4d4u, (uint32_t)(c->r[0]));  /* 009a2605 MOV dword ptr [0xadb4d4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a260a RET */
}
__attribute__((noinline)) void fn_009a2610(X86 *RECOMP_CTX c) {
    {   /* 009a2610 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a2615u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9a2610u; recomp_jump(c, 0x9a2615u); return;
}
__attribute__((noinline)) void fn_009a2615(X86 *RECOMP_CTX c) {
    wr32(0xadb52cu, (uint32_t)(c->r[0]));  /* 009a2615 MOV dword ptr [0xadb52c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a261a RET */
}
__attribute__((noinline)) void fn_009a2620(X86 *RECOMP_CTX c) {
    {   /* 009a2620 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a2625u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9a2620u; recomp_jump(c, 0x9a2625u); return;
}
__attribute__((noinline)) void fn_009a2625(X86 *RECOMP_CTX c) {
    wr32(0xadb4c0u, (uint32_t)(c->r[0]));  /* 009a2625 MOV dword ptr [0xadb4c0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a262a RET */
}
__attribute__((noinline)) void fn_009a2630(X86 *RECOMP_CTX c) {
    {   /* 009a2630 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a2635u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9a2630u; recomp_jump(c, 0x9a2635u); return;
}
__attribute__((noinline)) void fn_009a2635(X86 *RECOMP_CTX c) {
    wr32(0xadb4e8u, (uint32_t)(c->r[0]));  /* 009a2635 MOV dword ptr [0xadb4e8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a263a RET */
}
__attribute__((noinline)) void fn_009a2640(X86 *RECOMP_CTX c) {
    {   /* 009a2640 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a2645u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9a2640u; recomp_jump(c, 0x9a2645u); return;
}
__attribute__((noinline)) void fn_009a2645(X86 *RECOMP_CTX c) {
    wr32(0xadb4f8u, (uint32_t)(c->r[0]));  /* 009a2645 MOV dword ptr [0xadb4f8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a264a RET */
}
__attribute__((noinline)) void fn_009a2650(X86 *RECOMP_CTX c) {
    {   /* 009a2650 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a2655u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9a2650u; recomp_jump(c, 0x9a2655u); return;
}
__attribute__((noinline)) void fn_009a2655(X86 *RECOMP_CTX c) {
    wr32(0xadb4f4u, (uint32_t)(c->r[0]));  /* 009a2655 MOV dword ptr [0xadb4f4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a265a RET */
}
__attribute__((noinline)) void fn_009a2660(X86 *RECOMP_CTX c) {
    {   /* 009a2660 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a2665u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9a2660u; recomp_jump(c, 0x9a2665u); return;
}
__attribute__((noinline)) void fn_009a2665(X86 *RECOMP_CTX c) {
    wr32(0xadb510u, (uint32_t)(c->r[0]));  /* 009a2665 MOV dword ptr [0xadb510],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a266a RET */
}
__attribute__((noinline)) void fn_009a2670(X86 *RECOMP_CTX c) {
    {   /* 009a2670 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a2675u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9a2670u; recomp_jump(c, 0x9a2675u); return;
}
__attribute__((noinline)) void fn_009a2675(X86 *RECOMP_CTX c) {
    wr32(0xadb4f0u, (uint32_t)(c->r[0]));  /* 009a2675 MOV dword ptr [0xadb4f0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a267a RET */
}
__attribute__((noinline)) void fn_009a2680(X86 *RECOMP_CTX c) {
    {   /* 009a2680 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a2685u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9a2680u; recomp_jump(c, 0x9a2685u); return;
}
__attribute__((noinline)) void fn_009a2685(X86 *RECOMP_CTX c) {
    wr32(0xadb4dcu, (uint32_t)(c->r[0]));  /* 009a2685 MOV dword ptr [0xadb4dc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a268a RET */
}
__attribute__((noinline)) void fn_009a2690(X86 *RECOMP_CTX c) {
    {   /* 009a2690 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a2695u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9a2690u; recomp_jump(c, 0x9a2695u); return;
}
__attribute__((noinline)) void fn_009a2695(X86 *RECOMP_CTX c) {
    wr32(0xadb520u, (uint32_t)(c->r[0]));  /* 009a2695 MOV dword ptr [0xadb520],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a269a RET */
}
__attribute__((noinline)) void fn_009a26a0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xadb528u;  /* 009a26a0 MOV ECX,0xadb528 */
    c->eip = 0x9a26a5u; recomp_jump(c, 0x6f0c20u); return;  /* 009a26a5 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009a26b0(X86 *RECOMP_CTX c) {
    {   /* 009a26b0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a26b2 PUSH 0xa033f0 */
        uint32_t v_ = 0xa033f0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadb4fcu;  /* 009a26b7 MOV ECX,0xadb4fc */
    {   /* 009a26bc CALL 0x4042f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a26c1u);
        recomp_call(c, 0x4042f0u);
    }
    c->eip = 0x9a26bcu; recomp_jump(c, 0x9a26c1u); return;
}
__attribute__((noinline)) void fn_009a26c1(X86 *RECOMP_CTX c) {
    {   /* 009a26c1 PUSH 0x9e0830 */
        uint32_t v_ = 0x9e0830u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a26c6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a26cbu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a26c6u; recomp_jump(c, 0x9a26cbu); return;
}
__attribute__((noinline)) void fn_009a26cb(X86 *RECOMP_CTX c) {
    {   /* 009a26cb POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a26cc RET */
}
__attribute__((noinline)) void fn_009a26d0(X86 *RECOMP_CTX c) {
    {   /* 009a26d0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a26d2 PUSH 0xa03410 */
        uint32_t v_ = 0xa03410u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadb514u;  /* 009a26d7 MOV ECX,0xadb514 */
    {   /* 009a26dc CALL 0x4042f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a26e1u);
        recomp_call(c, 0x4042f0u);
    }
    c->eip = 0x9a26dcu; recomp_jump(c, 0x9a26e1u); return;
}
__attribute__((noinline)) void fn_009a26e1(X86 *RECOMP_CTX c) {
    {   /* 009a26e1 PUSH 0x9e0840 */
        uint32_t v_ = 0x9e0840u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a26e6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a26ebu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a26e6u; recomp_jump(c, 0x9a26ebu); return;
}
__attribute__((noinline)) void fn_009a26eb(X86 *RECOMP_CTX c) {
    {   /* 009a26eb POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a26ec RET */
}
__attribute__((noinline)) void fn_009a26f0(X86 *RECOMP_CTX c) {
    {   /* 009a26f0 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a26f5u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9a26f0u; recomp_jump(c, 0x9a26f5u); return;
}
__attribute__((noinline)) void fn_009a26f5(X86 *RECOMP_CTX c) {
    wr32(0xadb568u, (uint32_t)(c->r[0]));  /* 009a26f5 MOV dword ptr [0xadb568],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a26fa RET */
}
__attribute__((noinline)) void fn_009a2700(X86 *RECOMP_CTX c) {
    {   /* 009a2700 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a2705u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9a2700u; recomp_jump(c, 0x9a2705u); return;
}
__attribute__((noinline)) void fn_009a2705(X86 *RECOMP_CTX c) {
    wr32(0xadb54cu, (uint32_t)(c->r[0]));  /* 009a2705 MOV dword ptr [0xadb54c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a270a RET */
}
__attribute__((noinline)) void fn_009a2710(X86 *RECOMP_CTX c) {
    {   /* 009a2710 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a2715u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9a2710u; recomp_jump(c, 0x9a2715u); return;
}
__attribute__((noinline)) void fn_009a2715(X86 *RECOMP_CTX c) {
    wr32(0xadb564u, (uint32_t)(c->r[0]));  /* 009a2715 MOV dword ptr [0xadb564],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a271a RET */
}
__attribute__((noinline)) void fn_009a2720(X86 *RECOMP_CTX c) {
    {   /* 009a2720 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a2725u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9a2720u; recomp_jump(c, 0x9a2725u); return;
}
__attribute__((noinline)) void fn_009a2725(X86 *RECOMP_CTX c) {
    wr32(0xadb594u, (uint32_t)(c->r[0]));  /* 009a2725 MOV dword ptr [0xadb594],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a272a RET */
}
__attribute__((noinline)) void fn_009a2730(X86 *RECOMP_CTX c) {
    {   /* 009a2730 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a2735u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9a2730u; recomp_jump(c, 0x9a2735u); return;
}
__attribute__((noinline)) void fn_009a2735(X86 *RECOMP_CTX c) {
    wr32(0xadb574u, (uint32_t)(c->r[0]));  /* 009a2735 MOV dword ptr [0xadb574],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a273a RET */
}
__attribute__((noinline)) void fn_009a2740(X86 *RECOMP_CTX c) {
    {   /* 009a2740 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a2745u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9a2740u; recomp_jump(c, 0x9a2745u); return;
}
__attribute__((noinline)) void fn_009a2745(X86 *RECOMP_CTX c) {
    wr32(0xadb548u, (uint32_t)(c->r[0]));  /* 009a2745 MOV dword ptr [0xadb548],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a274a RET */
}
__attribute__((noinline)) void fn_009a2750(X86 *RECOMP_CTX c) {
    {   /* 009a2750 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a2755u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9a2750u; recomp_jump(c, 0x9a2755u); return;
}
__attribute__((noinline)) void fn_009a2755(X86 *RECOMP_CTX c) {
    wr32(0xadb5a0u, (uint32_t)(c->r[0]));  /* 009a2755 MOV dword ptr [0xadb5a0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a275a RET */
}
__attribute__((noinline)) void fn_009a2760(X86 *RECOMP_CTX c) {
    {   /* 009a2760 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a2765u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9a2760u; recomp_jump(c, 0x9a2765u); return;
}
__attribute__((noinline)) void fn_009a2765(X86 *RECOMP_CTX c) {
    wr32(0xadb554u, (uint32_t)(c->r[0]));  /* 009a2765 MOV dword ptr [0xadb554],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a276a RET */
}
__attribute__((noinline)) void fn_009a2770(X86 *RECOMP_CTX c) {
    {   /* 009a2770 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a2775u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9a2770u; recomp_jump(c, 0x9a2775u); return;
}
__attribute__((noinline)) void fn_009a2775(X86 *RECOMP_CTX c) {
    wr32(0xadb55cu, (uint32_t)(c->r[0]));  /* 009a2775 MOV dword ptr [0xadb55c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a277a RET */
}
__attribute__((noinline)) void fn_009a2780(X86 *RECOMP_CTX c) {
    {   /* 009a2780 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a2785u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9a2780u; recomp_jump(c, 0x9a2785u); return;
}
__attribute__((noinline)) void fn_009a2785(X86 *RECOMP_CTX c) {
    wr32(0xadb5a4u, (uint32_t)(c->r[0]));  /* 009a2785 MOV dword ptr [0xadb5a4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a278a RET */
}
__attribute__((noinline)) void fn_009a2790(X86 *RECOMP_CTX c) {
    {   /* 009a2790 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a2795u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9a2790u; recomp_jump(c, 0x9a2795u); return;
}
__attribute__((noinline)) void fn_009a2795(X86 *RECOMP_CTX c) {
    wr32(0xadb58cu, (uint32_t)(c->r[0]));  /* 009a2795 MOV dword ptr [0xadb58c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a279a RET */
}
__attribute__((noinline)) void fn_009a27a0(X86 *RECOMP_CTX c) {
    {   /* 009a27a0 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a27a5u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9a27a0u; recomp_jump(c, 0x9a27a5u); return;
}
__attribute__((noinline)) void fn_009a27a5(X86 *RECOMP_CTX c) {
    wr32(0xadb558u, (uint32_t)(c->r[0]));  /* 009a27a5 MOV dword ptr [0xadb558],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a27aa RET */
}
__attribute__((noinline)) void fn_009a27b0(X86 *RECOMP_CTX c) {
    {   /* 009a27b0 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a27b5u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9a27b0u; recomp_jump(c, 0x9a27b5u); return;
}
__attribute__((noinline)) void fn_009a27b5(X86 *RECOMP_CTX c) {
    wr32(0xadb59cu, (uint32_t)(c->r[0]));  /* 009a27b5 MOV dword ptr [0xadb59c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a27ba RET */
}
__attribute__((noinline)) void fn_009a27c0(X86 *RECOMP_CTX c) {
    {   /* 009a27c0 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a27c5u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9a27c0u; recomp_jump(c, 0x9a27c5u); return;
}
__attribute__((noinline)) void fn_009a27c5(X86 *RECOMP_CTX c) {
    wr32(0xadb550u, (uint32_t)(c->r[0]));  /* 009a27c5 MOV dword ptr [0xadb550],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a27ca RET */
}
__attribute__((noinline)) void fn_009a27d0(X86 *RECOMP_CTX c) {
    {   /* 009a27d0 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a27d5u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9a27d0u; recomp_jump(c, 0x9a27d5u); return;
}
__attribute__((noinline)) void fn_009a27d5(X86 *RECOMP_CTX c) {
    wr32(0xadb56cu, (uint32_t)(c->r[0]));  /* 009a27d5 MOV dword ptr [0xadb56c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a27da RET */
}
__attribute__((noinline)) void fn_009a27e0(X86 *RECOMP_CTX c) {
    {   /* 009a27e0 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a27e5u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9a27e0u; recomp_jump(c, 0x9a27e5u); return;
}
__attribute__((noinline)) void fn_009a27e5(X86 *RECOMP_CTX c) {
    wr32(0xadb580u, (uint32_t)(c->r[0]));  /* 009a27e5 MOV dword ptr [0xadb580],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a27ea RET */
}
__attribute__((noinline)) void fn_009a27f0(X86 *RECOMP_CTX c) {
    {   /* 009a27f0 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a27f5u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9a27f0u; recomp_jump(c, 0x9a27f5u); return;
}
__attribute__((noinline)) void fn_009a27f5(X86 *RECOMP_CTX c) {
    wr32(0xadb57cu, (uint32_t)(c->r[0]));  /* 009a27f5 MOV dword ptr [0xadb57c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a27fa RET */
}
__attribute__((noinline)) void fn_009a2800(X86 *RECOMP_CTX c) {
    {   /* 009a2800 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a2805u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9a2800u; recomp_jump(c, 0x9a2805u); return;
}
__attribute__((noinline)) void fn_009a2805(X86 *RECOMP_CTX c) {
    wr32(0xadb588u, (uint32_t)(c->r[0]));  /* 009a2805 MOV dword ptr [0xadb588],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a280a RET */
}
__attribute__((noinline)) void fn_009a2810(X86 *RECOMP_CTX c) {
    {   /* 009a2810 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a2815u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9a2810u; recomp_jump(c, 0x9a2815u); return;
}
__attribute__((noinline)) void fn_009a2815(X86 *RECOMP_CTX c) {
    wr32(0xadb578u, (uint32_t)(c->r[0]));  /* 009a2815 MOV dword ptr [0xadb578],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a281a RET */
}
__attribute__((noinline)) void fn_009a2820(X86 *RECOMP_CTX c) {
    {   /* 009a2820 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a2825u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9a2820u; recomp_jump(c, 0x9a2825u); return;
}
__attribute__((noinline)) void fn_009a2825(X86 *RECOMP_CTX c) {
    wr32(0xadb560u, (uint32_t)(c->r[0]));  /* 009a2825 MOV dword ptr [0xadb560],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a282a RET */
}
__attribute__((noinline)) void fn_009a2830(X86 *RECOMP_CTX c) {
    {   /* 009a2830 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a2835u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9a2830u; recomp_jump(c, 0x9a2835u); return;
}
__attribute__((noinline)) void fn_009a2835(X86 *RECOMP_CTX c) {
    wr32(0xadb590u, (uint32_t)(c->r[0]));  /* 009a2835 MOV dword ptr [0xadb590],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a283a RET */
}
__attribute__((noinline)) void fn_009a2840(X86 *RECOMP_CTX c) {
    c->r[1] = 0xadb598u;  /* 009a2840 MOV ECX,0xadb598 */
    c->eip = 0x9a2845u; recomp_jump(c, 0x6f0c20u); return;  /* 009a2845 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009a2850(X86 *RECOMP_CTX c) {
    {   /* 009a2850 PUSH 0x9e0850 */
        uint32_t v_ = 0x9e0850u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a2855 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a285au);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a2855u; recomp_jump(c, 0x9a285au); return;
}
__attribute__((noinline)) void fn_009a285a(X86 *RECOMP_CTX c) {
    {   /* 009a285a POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a285b RET */
}
__attribute__((noinline)) void fn_009a2860(X86 *RECOMP_CTX c) {
    {   /* 009a2860 PUSH 0x9e0880 */
        uint32_t v_ = 0x9e0880u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a2865 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a286au);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a2865u; recomp_jump(c, 0x9a286au); return;
}
__attribute__((noinline)) void fn_009a286a(X86 *RECOMP_CTX c) {
    {   /* 009a286a POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a286b RET */
}
__attribute__((noinline)) void fn_009a2870(X86 *RECOMP_CTX c) {
    {   /* 009a2870 PUSH 0x9e08b0 */
        uint32_t v_ = 0x9e08b0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a2875 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a287au);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a2875u; recomp_jump(c, 0x9a287au); return;
}
__attribute__((noinline)) void fn_009a287a(X86 *RECOMP_CTX c) {
    {   /* 009a287a POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a287b RET */
}
__attribute__((noinline)) void fn_009a2880(X86 *RECOMP_CTX c) {
    {   /* 009a2880 PUSH 0x9e08e0 */
        uint32_t v_ = 0x9e08e0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a2885 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a288au);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a2885u; recomp_jump(c, 0x9a288au); return;
}
__attribute__((noinline)) void fn_009a288a(X86 *RECOMP_CTX c) {
    {   /* 009a288a POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a288b RET */
}
__attribute__((noinline)) void fn_009a2890(X86 *RECOMP_CTX c) {
    {   /* 009a2890 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a2895u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9a2890u; recomp_jump(c, 0x9a2895u); return;
}
__attribute__((noinline)) void fn_009a2895(X86 *RECOMP_CTX c) {
    wr32(0xadb610u, (uint32_t)(c->r[0]));  /* 009a2895 MOV dword ptr [0xadb610],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a289a RET */
}
__attribute__((noinline)) void fn_009a28a0(X86 *RECOMP_CTX c) {
    {   /* 009a28a0 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a28a5u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9a28a0u; recomp_jump(c, 0x9a28a5u); return;
}
__attribute__((noinline)) void fn_009a28a5(X86 *RECOMP_CTX c) {
    wr32(0xadb5ecu, (uint32_t)(c->r[0]));  /* 009a28a5 MOV dword ptr [0xadb5ec],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a28aa RET */
}
__attribute__((noinline)) void fn_009a28b0(X86 *RECOMP_CTX c) {
    {   /* 009a28b0 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a28b5u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9a28b0u; recomp_jump(c, 0x9a28b5u); return;
}
__attribute__((noinline)) void fn_009a28b5(X86 *RECOMP_CTX c) {
    wr32(0xadb60cu, (uint32_t)(c->r[0]));  /* 009a28b5 MOV dword ptr [0xadb60c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a28ba RET */
}
__attribute__((noinline)) void fn_009a28c0(X86 *RECOMP_CTX c) {
    {   /* 009a28c0 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a28c5u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9a28c0u; recomp_jump(c, 0x9a28c5u); return;
}
__attribute__((noinline)) void fn_009a28c5(X86 *RECOMP_CTX c) {
    wr32(0xadb66cu, (uint32_t)(c->r[0]));  /* 009a28c5 MOV dword ptr [0xadb66c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a28ca RET */
}
__attribute__((noinline)) void fn_009a28d0(X86 *RECOMP_CTX c) {
    {   /* 009a28d0 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a28d5u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9a28d0u; recomp_jump(c, 0x9a28d5u); return;
}
__attribute__((noinline)) void fn_009a28d5(X86 *RECOMP_CTX c) {
    wr32(0xadb638u, (uint32_t)(c->r[0]));  /* 009a28d5 MOV dword ptr [0xadb638],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a28da RET */
}
__attribute__((noinline)) void fn_009a28e0(X86 *RECOMP_CTX c) {
    {   /* 009a28e0 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a28e5u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9a28e0u; recomp_jump(c, 0x9a28e5u); return;
}
__attribute__((noinline)) void fn_009a28e5(X86 *RECOMP_CTX c) {
    wr32(0xadb5e0u, (uint32_t)(c->r[0]));  /* 009a28e5 MOV dword ptr [0xadb5e0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a28ea RET */
}
__attribute__((noinline)) void fn_009a28f0(X86 *RECOMP_CTX c) {
    {   /* 009a28f0 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a28f5u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9a28f0u; recomp_jump(c, 0x9a28f5u); return;
}
__attribute__((noinline)) void fn_009a28f5(X86 *RECOMP_CTX c) {
    wr32(0xadb688u, (uint32_t)(c->r[0]));  /* 009a28f5 MOV dword ptr [0xadb688],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a28fa RET */
}
__attribute__((noinline)) void fn_009a2900(X86 *RECOMP_CTX c) {
    {   /* 009a2900 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a2905u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9a2900u; recomp_jump(c, 0x9a2905u); return;
}
__attribute__((noinline)) void fn_009a2905(X86 *RECOMP_CTX c) {
    wr32(0xadb5fcu, (uint32_t)(c->r[0]));  /* 009a2905 MOV dword ptr [0xadb5fc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a290a RET */
}
__attribute__((noinline)) void fn_009a2910(X86 *RECOMP_CTX c) {
    {   /* 009a2910 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a2915u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9a2910u; recomp_jump(c, 0x9a2915u); return;
}
__attribute__((noinline)) void fn_009a2915(X86 *RECOMP_CTX c) {
    wr32(0xadb604u, (uint32_t)(c->r[0]));  /* 009a2915 MOV dword ptr [0xadb604],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a291a RET */
}
__attribute__((noinline)) void fn_009a2920(X86 *RECOMP_CTX c) {
    {   /* 009a2920 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a2925u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9a2920u; recomp_jump(c, 0x9a2925u); return;
}
__attribute__((noinline)) void fn_009a2925(X86 *RECOMP_CTX c) {
    wr32(0xadb68cu, (uint32_t)(c->r[0]));  /* 009a2925 MOV dword ptr [0xadb68c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a292a RET */
}
__attribute__((noinline)) void fn_009a2930(X86 *RECOMP_CTX c) {
    {   /* 009a2930 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a2935u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9a2930u; recomp_jump(c, 0x9a2935u); return;
}
__attribute__((noinline)) void fn_009a2935(X86 *RECOMP_CTX c) {
    wr32(0xadb664u, (uint32_t)(c->r[0]));  /* 009a2935 MOV dword ptr [0xadb664],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a293a RET */
}
__attribute__((noinline)) void fn_009a2940(X86 *RECOMP_CTX c) {
    {   /* 009a2940 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a2945u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9a2940u; recomp_jump(c, 0x9a2945u); return;
}
__attribute__((noinline)) void fn_009a2945(X86 *RECOMP_CTX c) {
    wr32(0xadb600u, (uint32_t)(c->r[0]));  /* 009a2945 MOV dword ptr [0xadb600],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a294a RET */
}
__attribute__((noinline)) void fn_009a2950(X86 *RECOMP_CTX c) {
    {   /* 009a2950 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a2955u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9a2950u; recomp_jump(c, 0x9a2955u); return;
}
__attribute__((noinline)) void fn_009a2955(X86 *RECOMP_CTX c) {
    wr32(0xadb67cu, (uint32_t)(c->r[0]));  /* 009a2955 MOV dword ptr [0xadb67c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a295a RET */
}
__attribute__((noinline)) void fn_009a2960(X86 *RECOMP_CTX c) {
    {   /* 009a2960 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a2965u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9a2960u; recomp_jump(c, 0x9a2965u); return;
}
__attribute__((noinline)) void fn_009a2965(X86 *RECOMP_CTX c) {
    wr32(0xadb5f0u, (uint32_t)(c->r[0]));  /* 009a2965 MOV dword ptr [0xadb5f0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a296a RET */
}
__attribute__((noinline)) void fn_009a2970(X86 *RECOMP_CTX c) {
    {   /* 009a2970 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a2975u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9a2970u; recomp_jump(c, 0x9a2975u); return;
}
__attribute__((noinline)) void fn_009a2975(X86 *RECOMP_CTX c) {
    wr32(0xadb624u, (uint32_t)(c->r[0]));  /* 009a2975 MOV dword ptr [0xadb624],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a297a RET */
}
__attribute__((noinline)) void fn_009a2980(X86 *RECOMP_CTX c) {
    {   /* 009a2980 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a2985u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9a2980u; recomp_jump(c, 0x9a2985u); return;
}
__attribute__((noinline)) void fn_009a2985(X86 *RECOMP_CTX c) {
    wr32(0xadb64cu, (uint32_t)(c->r[0]));  /* 009a2985 MOV dword ptr [0xadb64c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a298a RET */
}
__attribute__((noinline)) void fn_009a2990(X86 *RECOMP_CTX c) {
    {   /* 009a2990 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a2995u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9a2990u; recomp_jump(c, 0x9a2995u); return;
}
__attribute__((noinline)) void fn_009a2995(X86 *RECOMP_CTX c) {
    wr32(0xadb648u, (uint32_t)(c->r[0]));  /* 009a2995 MOV dword ptr [0xadb648],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a299a RET */
}
__attribute__((noinline)) void fn_009a29a0(X86 *RECOMP_CTX c) {
    {   /* 009a29a0 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a29a5u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9a29a0u; recomp_jump(c, 0x9a29a5u); return;
}
__attribute__((noinline)) void fn_009a29a5(X86 *RECOMP_CTX c) {
    wr32(0xadb660u, (uint32_t)(c->r[0]));  /* 009a29a5 MOV dword ptr [0xadb660],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a29aa RET */
}
__attribute__((noinline)) void fn_009a29b0(X86 *RECOMP_CTX c) {
    {   /* 009a29b0 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a29b5u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9a29b0u; recomp_jump(c, 0x9a29b5u); return;
}
__attribute__((noinline)) void fn_009a29b5(X86 *RECOMP_CTX c) {
    wr32(0xadb63cu, (uint32_t)(c->r[0]));  /* 009a29b5 MOV dword ptr [0xadb63c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a29ba RET */
}
__attribute__((noinline)) void fn_009a29c0(X86 *RECOMP_CTX c) {
    {   /* 009a29c0 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a29c5u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9a29c0u; recomp_jump(c, 0x9a29c5u); return;
}
__attribute__((noinline)) void fn_009a29c5(X86 *RECOMP_CTX c) {
    wr32(0xadb608u, (uint32_t)(c->r[0]));  /* 009a29c5 MOV dword ptr [0xadb608],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a29ca RET */
}
__attribute__((noinline)) void fn_009a29d0(X86 *RECOMP_CTX c) {
    {   /* 009a29d0 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a29d5u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9a29d0u; recomp_jump(c, 0x9a29d5u); return;
}
__attribute__((noinline)) void fn_009a29d5(X86 *RECOMP_CTX c) {
    wr32(0xadb668u, (uint32_t)(c->r[0]));  /* 009a29d5 MOV dword ptr [0xadb668],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a29da RET */
}
__attribute__((noinline)) void fn_009a29e0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xadb678u;  /* 009a29e0 MOV ECX,0xadb678 */
    c->eip = 0x9a29e5u; recomp_jump(c, 0x6f0c20u); return;  /* 009a29e5 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009a29f0(X86 *RECOMP_CTX c) {
    {   /* 009a29f0 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a29f2 PUSH 0xa039ec */
        uint32_t v_ = 0xa039ecu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadb650u;  /* 009a29f7 MOV ECX,0xadb650 */
    {   /* 009a29fc CALL 0x4042f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a2a01u);
        recomp_call(c, 0x4042f0u);
    }
    c->eip = 0x9a29fcu; recomp_jump(c, 0x9a2a01u); return;
}
__attribute__((noinline)) void fn_009a2a01(X86 *RECOMP_CTX c) {
    {   /* 009a2a01 PUSH 0x9e0910 */
        uint32_t v_ = 0x9e0910u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a2a06 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a2a0bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a2a06u; recomp_jump(c, 0x9a2a0bu); return;
}
__attribute__((noinline)) void fn_009a2a0b(X86 *RECOMP_CTX c) {
    {   /* 009a2a0b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a2a0c RET */
}
__attribute__((noinline)) void fn_009a2a10(X86 *RECOMP_CTX c) {
    {   /* 009a2a10 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a2a12 PUSH 0xa03a08 */
        uint32_t v_ = 0xa03a08u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadb680u;  /* 009a2a17 MOV ECX,0xadb680 */
    {   /* 009a2a1c CALL 0x4042f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a2a21u);
        recomp_call(c, 0x4042f0u);
    }
    c->eip = 0x9a2a1cu; recomp_jump(c, 0x9a2a21u); return;
}
__attribute__((noinline)) void fn_009a2a21(X86 *RECOMP_CTX c) {
    {   /* 009a2a21 PUSH 0x9e0920 */
        uint32_t v_ = 0x9e0920u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a2a26 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a2a2bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a2a26u; recomp_jump(c, 0x9a2a2bu); return;
}
__attribute__((noinline)) void fn_009a2a2b(X86 *RECOMP_CTX c) {
    {   /* 009a2a2b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a2a2c RET */
}
__attribute__((noinline)) void fn_009a2a30(X86 *RECOMP_CTX c) {
    {   /* 009a2a30 PUSH 0x47800000 */
        uint32_t v_ = 0x47800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a2a35 PUSH 0xa03a20 */
        uint32_t v_ = 0xa03a20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadb628u;  /* 009a2a3a MOV ECX,0xadb628 */
    {   /* 009a2a3f CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a2a44u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9a2a3fu; recomp_jump(c, 0x9a2a44u); return;
}
__attribute__((noinline)) void fn_009a2a44(X86 *RECOMP_CTX c) {
    {   /* 009a2a44 PUSH 0x9e0930 */
        uint32_t v_ = 0x9e0930u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a2a49 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a2a4eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a2a49u; recomp_jump(c, 0x9a2a4eu); return;
}
__attribute__((noinline)) void fn_009a2a4e(X86 *RECOMP_CTX c) {
    {   /* 009a2a4e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a2a4f RET */
}
__attribute__((noinline)) void fn_009a2a50(X86 *RECOMP_CTX c) {
    {   /* 009a2a50 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a2a52 PUSH 0xa03a3c */
        uint32_t v_ = 0xa03a3cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadb5d8u;  /* 009a2a57 MOV ECX,0xadb5d8 */
    {   /* 009a2a5c CALL 0x4042f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a2a61u);
        recomp_call(c, 0x4042f0u);
    }
    c->eip = 0x9a2a5cu; recomp_jump(c, 0x9a2a61u); return;
}
__attribute__((noinline)) void fn_009a2a61(X86 *RECOMP_CTX c) {
    {   /* 009a2a61 PUSH 0x9e0940 */
        uint32_t v_ = 0x9e0940u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a2a66 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a2a6bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a2a66u; recomp_jump(c, 0x9a2a6bu); return;
}
__attribute__((noinline)) void fn_009a2a6b(X86 *RECOMP_CTX c) {
    {   /* 009a2a6b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a2a6c RET */
}
__attribute__((noinline)) void fn_009a2a70(X86 *RECOMP_CTX c) {
    {   /* 009a2a70 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a2a72 PUSH 0xa03a54 */
        uint32_t v_ = 0xa03a54u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadb614u;  /* 009a2a77 MOV ECX,0xadb614 */
    {   /* 009a2a7c CALL 0x4042f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a2a81u);
        recomp_call(c, 0x4042f0u);
    }
    c->eip = 0x9a2a7cu; recomp_jump(c, 0x9a2a81u); return;
}
__attribute__((noinline)) void fn_009a2a81(X86 *RECOMP_CTX c) {
    {   /* 009a2a81 PUSH 0x9e0950 */
        uint32_t v_ = 0x9e0950u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a2a86 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a2a8bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a2a86u; recomp_jump(c, 0x9a2a8bu); return;
}
__attribute__((noinline)) void fn_009a2a8b(X86 *RECOMP_CTX c) {
    {   /* 009a2a8b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a2a8c RET */
}
__attribute__((noinline)) void fn_009a2a90(X86 *RECOMP_CTX c) {
    {   /* 009a2a90 PUSH 0x44fa0000 */
        uint32_t v_ = 0x44fa0000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a2a95 PUSH 0xa03a70 */
        uint32_t v_ = 0xa03a70u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadb630u;  /* 009a2a9a MOV ECX,0xadb630 */
    {   /* 009a2a9f CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a2aa4u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9a2a9fu; recomp_jump(c, 0x9a2aa4u); return;
}
__attribute__((noinline)) void fn_009a2aa4(X86 *RECOMP_CTX c) {
    {   /* 009a2aa4 PUSH 0x9e0960 */
        uint32_t v_ = 0x9e0960u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a2aa9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a2aaeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a2aa9u; recomp_jump(c, 0x9a2aaeu); return;
}
__attribute__((noinline)) void fn_009a2aae(X86 *RECOMP_CTX c) {
    {   /* 009a2aae POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a2aaf RET */
}
__attribute__((noinline)) void fn_009a2ab0(X86 *RECOMP_CTX c) {
    {   /* 009a2ab0 PUSH 0x453b8000 */
        uint32_t v_ = 0x453b8000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a2ab5 PUSH 0xa03a90 */
        uint32_t v_ = 0xa03a90u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadb5e4u;  /* 009a2aba MOV ECX,0xadb5e4 */
    {   /* 009a2abf CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a2ac4u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9a2abfu; recomp_jump(c, 0x9a2ac4u); return;
}
__attribute__((noinline)) void fn_009a2ac4(X86 *RECOMP_CTX c) {
    {   /* 009a2ac4 PUSH 0x9e0970 */
        uint32_t v_ = 0x9e0970u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a2ac9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a2aceu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a2ac9u; recomp_jump(c, 0x9a2aceu); return;
}
__attribute__((noinline)) void fn_009a2ace(X86 *RECOMP_CTX c) {
    {   /* 009a2ace POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a2acf RET */
}
__attribute__((noinline)) void fn_009a2ad0(X86 *RECOMP_CTX c) {
    {   /* 009a2ad0 PUSH 0x50 */
        uint32_t v_ = 0x50u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a2ad2 PUSH 0xa03aa8 */
        uint32_t v_ = 0xa03aa8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadb640u;  /* 009a2ad7 MOV ECX,0xadb640 */
    {   /* 009a2adc CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a2ae1u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9a2adcu; recomp_jump(c, 0x9a2ae1u); return;
}
__attribute__((noinline)) void fn_009a2ae1(X86 *RECOMP_CTX c) {
    {   /* 009a2ae1 PUSH 0x9e0980 */
        uint32_t v_ = 0x9e0980u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a2ae6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a2aebu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a2ae6u; recomp_jump(c, 0x9a2aebu); return;
}
__attribute__((noinline)) void fn_009a2aeb(X86 *RECOMP_CTX c) {
    {   /* 009a2aeb POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a2aec RET */
}
__attribute__((noinline)) void fn_009a2af0(X86 *RECOMP_CTX c) {
    {   /* 009a2af0 PUSH 0x40a00000 */
        uint32_t v_ = 0x40a00000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a2af5 PUSH 0xa03abc */
        uint32_t v_ = 0xa03abcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadb61cu;  /* 009a2afa MOV ECX,0xadb61c */
    {   /* 009a2aff CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a2b04u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9a2affu; recomp_jump(c, 0x9a2b04u); return;
}
__attribute__((noinline)) void fn_009a2b04(X86 *RECOMP_CTX c) {
    {   /* 009a2b04 PUSH 0x9e0990 */
        uint32_t v_ = 0x9e0990u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a2b09 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a2b0eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a2b09u; recomp_jump(c, 0x9a2b0eu); return;
}
__attribute__((noinline)) void fn_009a2b0e(X86 *RECOMP_CTX c) {
    {   /* 009a2b0e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a2b0f RET */
}
__attribute__((noinline)) void fn_009a2b10(X86 *RECOMP_CTX c) {
    {   /* 009a2b10 PUSH 0x42fa0000 */
        uint32_t v_ = 0x42fa0000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a2b15 PUSH 0xa03adc */
        uint32_t v_ = 0xa03adcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadb670u;  /* 009a2b1a MOV ECX,0xadb670 */
    {   /* 009a2b1f CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a2b24u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9a2b1fu; recomp_jump(c, 0x9a2b24u); return;
}
__attribute__((noinline)) void fn_009a2b24(X86 *RECOMP_CTX c) {
    {   /* 009a2b24 PUSH 0x9e09a0 */
        uint32_t v_ = 0x9e09a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a2b29 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a2b2eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a2b29u; recomp_jump(c, 0x9a2b2eu); return;
}
__attribute__((noinline)) void fn_009a2b2e(X86 *RECOMP_CTX c) {
    {   /* 009a2b2e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a2b2f RET */
}
__attribute__((noinline)) void fn_009a2b30(X86 *RECOMP_CTX c) {
    {   /* 009a2b30 PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a2b32 PUSH 0xa03afc */
        uint32_t v_ = 0xa03afcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadb5d0u;  /* 009a2b37 MOV ECX,0xadb5d0 */
    {   /* 009a2b3c CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a2b41u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9a2b3cu; recomp_jump(c, 0x9a2b41u); return;
}
__attribute__((noinline)) void fn_009a2b41(X86 *RECOMP_CTX c) {
    {   /* 009a2b41 PUSH 0x9e09b0 */
        uint32_t v_ = 0x9e09b0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a2b46 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a2b4bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a2b46u; recomp_jump(c, 0x9a2b4bu); return;
}
__attribute__((noinline)) void fn_009a2b4b(X86 *RECOMP_CTX c) {
    {   /* 009a2b4b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a2b4c RET */
}
__attribute__((noinline)) void fn_009a2b50(X86 *RECOMP_CTX c) {
    {   /* 009a2b50 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a2b52 PUSH 0xa03b14 */
        uint32_t v_ = 0xa03b14u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadb658u;  /* 009a2b57 MOV ECX,0xadb658 */
    {   /* 009a2b5c CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a2b61u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9a2b5cu; recomp_jump(c, 0x9a2b61u); return;
}
__attribute__((noinline)) void fn_009a2b61(X86 *RECOMP_CTX c) {
    {   /* 009a2b61 PUSH 0x9e09c0 */
        uint32_t v_ = 0x9e09c0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a2b66 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a2b6bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a2b66u; recomp_jump(c, 0x9a2b6bu); return;
}
__attribute__((noinline)) void fn_009a2b6b(X86 *RECOMP_CTX c) {
    {   /* 009a2b6b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a2b6c RET */
}
__attribute__((noinline)) void fn_009a2b70(X86 *RECOMP_CTX c) {
    {   /* 009a2b70 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a2b72 PUSH 0xa03b2c */
        uint32_t v_ = 0xa03b2cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadb5f4u;  /* 009a2b77 MOV ECX,0xadb5f4 */
    {   /* 009a2b7c CALL 0x4042f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a2b81u);
        recomp_call(c, 0x4042f0u);
    }
    c->eip = 0x9a2b7cu; recomp_jump(c, 0x9a2b81u); return;
}
__attribute__((noinline)) void fn_009a2b81(X86 *RECOMP_CTX c) {
    {   /* 009a2b81 PUSH 0x9e09d0 */
        uint32_t v_ = 0x9e09d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a2b86 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a2b8bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a2b86u; recomp_jump(c, 0x9a2b8bu); return;
}
__attribute__((noinline)) void fn_009a2b8b(X86 *RECOMP_CTX c) {
    {   /* 009a2b8b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a2b8c RET */
}
__attribute__((noinline)) void fn_009a2b90(X86 *RECOMP_CTX c) {
    {   /* 009a2b90 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a2b92 PUSH 0xa03cb0 */
        uint32_t v_ = 0xa03cb0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadb698u;  /* 009a2b97 MOV ECX,0xadb698 */
    {   /* 009a2b9c CALL 0x4042f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a2ba1u);
        recomp_call(c, 0x4042f0u);
    }
    c->eip = 0x9a2b9cu; recomp_jump(c, 0x9a2ba1u); return;
}
__attribute__((noinline)) void fn_009a2ba1(X86 *RECOMP_CTX c) {
    {   /* 009a2ba1 PUSH 0x9e09e0 */
        uint32_t v_ = 0x9e09e0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a2ba6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a2babu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a2ba6u; recomp_jump(c, 0x9a2babu); return;
}
__attribute__((noinline)) void fn_009a2bab(X86 *RECOMP_CTX c) {
    {   /* 009a2bab POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a2bac RET */
}
__attribute__((noinline)) void fn_009a2bb0(X86 *RECOMP_CTX c) {
    {   /* 009a2bb0 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a2bb5u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9a2bb0u; recomp_jump(c, 0x9a2bb5u); return;
}
__attribute__((noinline)) void fn_009a2bb5(X86 *RECOMP_CTX c) {
    wr32(0xadb6c4u, (uint32_t)(c->r[0]));  /* 009a2bb5 MOV dword ptr [0xadb6c4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a2bba RET */
}
__attribute__((noinline)) void fn_009a2bc0(X86 *RECOMP_CTX c) {
    {   /* 009a2bc0 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a2bc5u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9a2bc0u; recomp_jump(c, 0x9a2bc5u); return;
}
__attribute__((noinline)) void fn_009a2bc5(X86 *RECOMP_CTX c) {
    wr32(0xadb6a8u, (uint32_t)(c->r[0]));  /* 009a2bc5 MOV dword ptr [0xadb6a8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a2bca RET */
}
__attribute__((noinline)) void fn_009a2bd0(X86 *RECOMP_CTX c) {
    {   /* 009a2bd0 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a2bd5u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9a2bd0u; recomp_jump(c, 0x9a2bd5u); return;
}
__attribute__((noinline)) void fn_009a2bd5(X86 *RECOMP_CTX c) {
    wr32(0xadb6c0u, (uint32_t)(c->r[0]));  /* 009a2bd5 MOV dword ptr [0xadb6c0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a2bda RET */
}
__attribute__((noinline)) void fn_009a2be0(X86 *RECOMP_CTX c) {
    {   /* 009a2be0 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a2be5u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9a2be0u; recomp_jump(c, 0x9a2be5u); return;
}
__attribute__((noinline)) void fn_009a2be5(X86 *RECOMP_CTX c) {
    wr32(0xadb6e8u, (uint32_t)(c->r[0]));  /* 009a2be5 MOV dword ptr [0xadb6e8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a2bea RET */
}
__attribute__((noinline)) void fn_009a2bf0(X86 *RECOMP_CTX c) {
    {   /* 009a2bf0 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a2bf5u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9a2bf0u; recomp_jump(c, 0x9a2bf5u); return;
}
__attribute__((noinline)) void fn_009a2bf5(X86 *RECOMP_CTX c) {
    wr32(0xadb6ccu, (uint32_t)(c->r[0]));  /* 009a2bf5 MOV dword ptr [0xadb6cc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a2bfa RET */
}
__attribute__((noinline)) void fn_009a2c00(X86 *RECOMP_CTX c) {
    {   /* 009a2c00 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a2c05u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9a2c00u; recomp_jump(c, 0x9a2c05u); return;
}
__attribute__((noinline)) void fn_009a2c05(X86 *RECOMP_CTX c) {
    wr32(0xadb6a4u, (uint32_t)(c->r[0]));  /* 009a2c05 MOV dword ptr [0xadb6a4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a2c0a RET */
}
__attribute__((noinline)) void fn_009a2c10(X86 *RECOMP_CTX c) {
    {   /* 009a2c10 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a2c15u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9a2c10u; recomp_jump(c, 0x9a2c15u); return;
}
__attribute__((noinline)) void fn_009a2c15(X86 *RECOMP_CTX c) {
    wr32(0xadb6f4u, (uint32_t)(c->r[0]));  /* 009a2c15 MOV dword ptr [0xadb6f4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a2c1a RET */
}
__attribute__((noinline)) void fn_009a2c20(X86 *RECOMP_CTX c) {
    {   /* 009a2c20 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a2c25u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9a2c20u; recomp_jump(c, 0x9a2c25u); return;
}
__attribute__((noinline)) void fn_009a2c25(X86 *RECOMP_CTX c) {
    wr32(0xadb6b0u, (uint32_t)(c->r[0]));  /* 009a2c25 MOV dword ptr [0xadb6b0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a2c2a RET */
}
__attribute__((noinline)) void fn_009a2c30(X86 *RECOMP_CTX c) {
    {   /* 009a2c30 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a2c35u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9a2c30u; recomp_jump(c, 0x9a2c35u); return;
}
__attribute__((noinline)) void fn_009a2c35(X86 *RECOMP_CTX c) {
    wr32(0xadb6b8u, (uint32_t)(c->r[0]));  /* 009a2c35 MOV dword ptr [0xadb6b8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a2c3a RET */
}
__attribute__((noinline)) void fn_009a2c40(X86 *RECOMP_CTX c) {
    {   /* 009a2c40 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a2c45u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9a2c40u; recomp_jump(c, 0x9a2c45u); return;
}
__attribute__((noinline)) void fn_009a2c45(X86 *RECOMP_CTX c) {
    wr32(0xadb6f8u, (uint32_t)(c->r[0]));  /* 009a2c45 MOV dword ptr [0xadb6f8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a2c4a RET */
}
__attribute__((noinline)) void fn_009a2c50(X86 *RECOMP_CTX c) {
    {   /* 009a2c50 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a2c55u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9a2c50u; recomp_jump(c, 0x9a2c55u); return;
}
__attribute__((noinline)) void fn_009a2c55(X86 *RECOMP_CTX c) {
    wr32(0xadb6e0u, (uint32_t)(c->r[0]));  /* 009a2c55 MOV dword ptr [0xadb6e0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a2c5a RET */
}
__attribute__((noinline)) void fn_009a2c60(X86 *RECOMP_CTX c) {
    {   /* 009a2c60 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a2c65u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9a2c60u; recomp_jump(c, 0x9a2c65u); return;
}
__attribute__((noinline)) void fn_009a2c65(X86 *RECOMP_CTX c) {
    wr32(0xadb6b4u, (uint32_t)(c->r[0]));  /* 009a2c65 MOV dword ptr [0xadb6b4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a2c6a RET */
}
__attribute__((noinline)) void fn_009a2c70(X86 *RECOMP_CTX c) {
    {   /* 009a2c70 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a2c75u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9a2c70u; recomp_jump(c, 0x9a2c75u); return;
}
__attribute__((noinline)) void fn_009a2c75(X86 *RECOMP_CTX c) {
    wr32(0xadb6f0u, (uint32_t)(c->r[0]));  /* 009a2c75 MOV dword ptr [0xadb6f0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a2c7a RET */
}
__attribute__((noinline)) void fn_009a2c80(X86 *RECOMP_CTX c) {
    {   /* 009a2c80 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a2c85u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9a2c80u; recomp_jump(c, 0x9a2c85u); return;
}
__attribute__((noinline)) void fn_009a2c85(X86 *RECOMP_CTX c) {
    wr32(0xadb6acu, (uint32_t)(c->r[0]));  /* 009a2c85 MOV dword ptr [0xadb6ac],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a2c8a RET */
}
__attribute__((noinline)) void fn_009a2c90(X86 *RECOMP_CTX c) {
    {   /* 009a2c90 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a2c95u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9a2c90u; recomp_jump(c, 0x9a2c95u); return;
}
__attribute__((noinline)) void fn_009a2c95(X86 *RECOMP_CTX c) {
    wr32(0xadb6c8u, (uint32_t)(c->r[0]));  /* 009a2c95 MOV dword ptr [0xadb6c8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a2c9a RET */
}
__attribute__((noinline)) void fn_009a2ca0(X86 *RECOMP_CTX c) {
    {   /* 009a2ca0 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a2ca5u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9a2ca0u; recomp_jump(c, 0x9a2ca5u); return;
}
__attribute__((noinline)) void fn_009a2ca5(X86 *RECOMP_CTX c) {
    wr32(0xadb6d8u, (uint32_t)(c->r[0]));  /* 009a2ca5 MOV dword ptr [0xadb6d8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a2caa RET */
}
__attribute__((noinline)) void fn_009a2cb0(X86 *RECOMP_CTX c) {
    {   /* 009a2cb0 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a2cb5u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9a2cb0u; recomp_jump(c, 0x9a2cb5u); return;
}
__attribute__((noinline)) void fn_009a2cb5(X86 *RECOMP_CTX c) {
    wr32(0xadb6d4u, (uint32_t)(c->r[0]));  /* 009a2cb5 MOV dword ptr [0xadb6d4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a2cba RET */
}
__attribute__((noinline)) void fn_009a2cc0(X86 *RECOMP_CTX c) {
    {   /* 009a2cc0 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a2cc5u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9a2cc0u; recomp_jump(c, 0x9a2cc5u); return;
}
__attribute__((noinline)) void fn_009a2cc5(X86 *RECOMP_CTX c) {
    wr32(0xadb6dcu, (uint32_t)(c->r[0]));  /* 009a2cc5 MOV dword ptr [0xadb6dc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a2cca RET */
}
__attribute__((noinline)) void fn_009a2cd0(X86 *RECOMP_CTX c) {
    {   /* 009a2cd0 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a2cd5u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9a2cd0u; recomp_jump(c, 0x9a2cd5u); return;
}
__attribute__((noinline)) void fn_009a2cd5(X86 *RECOMP_CTX c) {
    wr32(0xadb6d0u, (uint32_t)(c->r[0]));  /* 009a2cd5 MOV dword ptr [0xadb6d0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a2cda RET */
}
__attribute__((noinline)) void fn_009a2ce0(X86 *RECOMP_CTX c) {
    {   /* 009a2ce0 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a2ce5u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9a2ce0u; recomp_jump(c, 0x9a2ce5u); return;
}
__attribute__((noinline)) void fn_009a2ce5(X86 *RECOMP_CTX c) {
    wr32(0xadb6bcu, (uint32_t)(c->r[0]));  /* 009a2ce5 MOV dword ptr [0xadb6bc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a2cea RET */
}
__attribute__((noinline)) void fn_009a2cf0(X86 *RECOMP_CTX c) {
    {   /* 009a2cf0 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a2cf5u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9a2cf0u; recomp_jump(c, 0x9a2cf5u); return;
}
__attribute__((noinline)) void fn_009a2cf5(X86 *RECOMP_CTX c) {
    wr32(0xadb6e4u, (uint32_t)(c->r[0]));  /* 009a2cf5 MOV dword ptr [0xadb6e4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a2cfa RET */
}
__attribute__((noinline)) void fn_009a2d00(X86 *RECOMP_CTX c) {
    c->r[1] = 0xadb6ecu;  /* 009a2d00 MOV ECX,0xadb6ec */
    c->eip = 0x9a2d05u; recomp_jump(c, 0x6f0c20u); return;  /* 009a2d05 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009a2d10(X86 *RECOMP_CTX c) {
    {   /* 009a2d10 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a2d12 PUSH 0xa044b8 */
        uint32_t v_ = 0xa044b8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadb800u;  /* 009a2d17 MOV ECX,0xadb800 */
    {   /* 009a2d1c CALL 0x4042f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a2d21u);
        recomp_call(c, 0x4042f0u);
    }
    c->eip = 0x9a2d1cu; recomp_jump(c, 0x9a2d21u); return;
}
__attribute__((noinline)) void fn_009a2d21(X86 *RECOMP_CTX c) {
    {   /* 009a2d21 PUSH 0x9e0a00 */
        uint32_t v_ = 0x9e0a00u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a2d26 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a2d2bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a2d26u; recomp_jump(c, 0x9a2d2bu); return;
}
__attribute__((noinline)) void fn_009a2d2b(X86 *RECOMP_CTX c) {
    {   /* 009a2d2b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a2d2c RET */
}
__attribute__((noinline)) void fn_009a2d30(X86 *RECOMP_CTX c) {
    c->r[1] = 0xadb780u;  /* 009a2d30 MOV ECX,0xadb780 */
    {   /* 009a2d35 CALL 0x401000 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a2d3au);
        recomp_call(c, 0x401000u);
    }
    c->eip = 0x9a2d35u; recomp_jump(c, 0x9a2d3au); return;
}
__attribute__((noinline)) void fn_009a2d3a(X86 *RECOMP_CTX c) {
    {   /* 009a2d3a PUSH 0x9e09f0 */
        uint32_t v_ = 0x9e09f0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a2d3f CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a2d44u);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a2d3fu; recomp_jump(c, 0x9a2d44u); return;
}
__attribute__((noinline)) void fn_009a2d44(X86 *RECOMP_CTX c) {
    {   /* 009a2d44 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a2d45 RET */
}
__attribute__((noinline)) void fn_009a2d50(X86 *RECOMP_CTX c) {
    {   /* 009a2d50 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a2d52 PUSH 0xa044d8 */
        uint32_t v_ = 0xa044d8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadb808u;  /* 009a2d57 MOV ECX,0xadb808 */
    {   /* 009a2d5c CALL 0x4042f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a2d61u);
        recomp_call(c, 0x4042f0u);
    }
    c->eip = 0x9a2d5cu; recomp_jump(c, 0x9a2d61u); return;
}
__attribute__((noinline)) void fn_009a2d61(X86 *RECOMP_CTX c) {
    {   /* 009a2d61 PUSH 0x9e0a10 */
        uint32_t v_ = 0x9e0a10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a2d66 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a2d6bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a2d66u; recomp_jump(c, 0x9a2d6bu); return;
}
__attribute__((noinline)) void fn_009a2d6b(X86 *RECOMP_CTX c) {
    {   /* 009a2d6b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a2d6c RET */
}
__attribute__((noinline)) void fn_009a2d70(X86 *RECOMP_CTX c) {
    {   /* 009a2d70 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a2d75u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9a2d70u; recomp_jump(c, 0x9a2d75u); return;
}
__attribute__((noinline)) void fn_009a2d75(X86 *RECOMP_CTX c) {
    wr32(0xadb85cu, (uint32_t)(c->r[0]));  /* 009a2d75 MOV dword ptr [0xadb85c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a2d7a RET */
}
__attribute__((noinline)) void fn_009a2d80(X86 *RECOMP_CTX c) {
    {   /* 009a2d80 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a2d85u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9a2d80u; recomp_jump(c, 0x9a2d85u); return;
}
__attribute__((noinline)) void fn_009a2d85(X86 *RECOMP_CTX c) {
    wr32(0xadb840u, (uint32_t)(c->r[0]));  /* 009a2d85 MOV dword ptr [0xadb840],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a2d8a RET */
}
__attribute__((noinline)) void fn_009a2d90(X86 *RECOMP_CTX c) {
    {   /* 009a2d90 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a2d95u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9a2d90u; recomp_jump(c, 0x9a2d95u); return;
}
__attribute__((noinline)) void fn_009a2d95(X86 *RECOMP_CTX c) {
    wr32(0xadb858u, (uint32_t)(c->r[0]));  /* 009a2d95 MOV dword ptr [0xadb858],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a2d9a RET */
}
__attribute__((noinline)) void fn_009a2da0(X86 *RECOMP_CTX c) {
    {   /* 009a2da0 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a2da5u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9a2da0u; recomp_jump(c, 0x9a2da5u); return;
}
__attribute__((noinline)) void fn_009a2da5(X86 *RECOMP_CTX c) {
    wr32(0xadb880u, (uint32_t)(c->r[0]));  /* 009a2da5 MOV dword ptr [0xadb880],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a2daa RET */
}
__attribute__((noinline)) void fn_009a2db0(X86 *RECOMP_CTX c) {
    {   /* 009a2db0 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a2db5u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9a2db0u; recomp_jump(c, 0x9a2db5u); return;
}
__attribute__((noinline)) void fn_009a2db5(X86 *RECOMP_CTX c) {
    wr32(0xadb864u, (uint32_t)(c->r[0]));  /* 009a2db5 MOV dword ptr [0xadb864],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a2dba RET */
}
__attribute__((noinline)) void fn_009a2dc0(X86 *RECOMP_CTX c) {
    {   /* 009a2dc0 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a2dc5u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9a2dc0u; recomp_jump(c, 0x9a2dc5u); return;
}
__attribute__((noinline)) void fn_009a2dc5(X86 *RECOMP_CTX c) {
    wr32(0xadb83cu, (uint32_t)(c->r[0]));  /* 009a2dc5 MOV dword ptr [0xadb83c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a2dca RET */
}
__attribute__((noinline)) void fn_009a2dd0(X86 *RECOMP_CTX c) {
    {   /* 009a2dd0 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a2dd5u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9a2dd0u; recomp_jump(c, 0x9a2dd5u); return;
}
__attribute__((noinline)) void fn_009a2dd5(X86 *RECOMP_CTX c) {
    wr32(0xadb88cu, (uint32_t)(c->r[0]));  /* 009a2dd5 MOV dword ptr [0xadb88c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a2dda RET */
}
__attribute__((noinline)) void fn_009a2de0(X86 *RECOMP_CTX c) {
    {   /* 009a2de0 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a2de5u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9a2de0u; recomp_jump(c, 0x9a2de5u); return;
}
__attribute__((noinline)) void fn_009a2de5(X86 *RECOMP_CTX c) {
    wr32(0xadb848u, (uint32_t)(c->r[0]));  /* 009a2de5 MOV dword ptr [0xadb848],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a2dea RET */
}
__attribute__((noinline)) void fn_009a2df0(X86 *RECOMP_CTX c) {
    {   /* 009a2df0 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a2df5u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9a2df0u; recomp_jump(c, 0x9a2df5u); return;
}
__attribute__((noinline)) void fn_009a2df5(X86 *RECOMP_CTX c) {
    wr32(0xadb850u, (uint32_t)(c->r[0]));  /* 009a2df5 MOV dword ptr [0xadb850],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a2dfa RET */
}
__attribute__((noinline)) void fn_009a2e00(X86 *RECOMP_CTX c) {
    {   /* 009a2e00 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a2e05u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9a2e00u; recomp_jump(c, 0x9a2e05u); return;
}
__attribute__((noinline)) void fn_009a2e05(X86 *RECOMP_CTX c) {
    wr32(0xadb890u, (uint32_t)(c->r[0]));  /* 009a2e05 MOV dword ptr [0xadb890],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a2e0a RET */
}
__attribute__((noinline)) void fn_009a2e10(X86 *RECOMP_CTX c) {
    {   /* 009a2e10 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a2e15u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9a2e10u; recomp_jump(c, 0x9a2e15u); return;
}
__attribute__((noinline)) void fn_009a2e15(X86 *RECOMP_CTX c) {
    wr32(0xadb878u, (uint32_t)(c->r[0]));  /* 009a2e15 MOV dword ptr [0xadb878],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a2e1a RET */
}
__attribute__((noinline)) void fn_009a2e20(X86 *RECOMP_CTX c) {
    {   /* 009a2e20 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a2e25u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9a2e20u; recomp_jump(c, 0x9a2e25u); return;
}
__attribute__((noinline)) void fn_009a2e25(X86 *RECOMP_CTX c) {
    wr32(0xadb84cu, (uint32_t)(c->r[0]));  /* 009a2e25 MOV dword ptr [0xadb84c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a2e2a RET */
}
__attribute__((noinline)) void fn_009a2e30(X86 *RECOMP_CTX c) {
    {   /* 009a2e30 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a2e35u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9a2e30u; recomp_jump(c, 0x9a2e35u); return;
}
__attribute__((noinline)) void fn_009a2e35(X86 *RECOMP_CTX c) {
    wr32(0xadb888u, (uint32_t)(c->r[0]));  /* 009a2e35 MOV dword ptr [0xadb888],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a2e3a RET */
}
__attribute__((noinline)) void fn_009a2e40(X86 *RECOMP_CTX c) {
    {   /* 009a2e40 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a2e45u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9a2e40u; recomp_jump(c, 0x9a2e45u); return;
}
__attribute__((noinline)) void fn_009a2e45(X86 *RECOMP_CTX c) {
    wr32(0xadb844u, (uint32_t)(c->r[0]));  /* 009a2e45 MOV dword ptr [0xadb844],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a2e4a RET */
}
__attribute__((noinline)) void fn_009a2e50(X86 *RECOMP_CTX c) {
    {   /* 009a2e50 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a2e55u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9a2e50u; recomp_jump(c, 0x9a2e55u); return;
}
__attribute__((noinline)) void fn_009a2e55(X86 *RECOMP_CTX c) {
    wr32(0xadb860u, (uint32_t)(c->r[0]));  /* 009a2e55 MOV dword ptr [0xadb860],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a2e5a RET */
}
__attribute__((noinline)) void fn_009a2e60(X86 *RECOMP_CTX c) {
    {   /* 009a2e60 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a2e65u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9a2e60u; recomp_jump(c, 0x9a2e65u); return;
}
__attribute__((noinline)) void fn_009a2e65(X86 *RECOMP_CTX c) {
    wr32(0xadb870u, (uint32_t)(c->r[0]));  /* 009a2e65 MOV dword ptr [0xadb870],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a2e6a RET */
}
__attribute__((noinline)) void fn_009a2e70(X86 *RECOMP_CTX c) {
    {   /* 009a2e70 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a2e75u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9a2e70u; recomp_jump(c, 0x9a2e75u); return;
}
__attribute__((noinline)) void fn_009a2e75(X86 *RECOMP_CTX c) {
    wr32(0xadb86cu, (uint32_t)(c->r[0]));  /* 009a2e75 MOV dword ptr [0xadb86c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a2e7a RET */
}
__attribute__((noinline)) void fn_009a2e80(X86 *RECOMP_CTX c) {
    {   /* 009a2e80 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a2e85u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9a2e80u; recomp_jump(c, 0x9a2e85u); return;
}
__attribute__((noinline)) void fn_009a2e85(X86 *RECOMP_CTX c) {
    wr32(0xadb874u, (uint32_t)(c->r[0]));  /* 009a2e85 MOV dword ptr [0xadb874],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a2e8a RET */
}
__attribute__((noinline)) void fn_009a2e90(X86 *RECOMP_CTX c) {
    {   /* 009a2e90 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a2e95u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9a2e90u; recomp_jump(c, 0x9a2e95u); return;
}
__attribute__((noinline)) void fn_009a2e95(X86 *RECOMP_CTX c) {
    wr32(0xadb868u, (uint32_t)(c->r[0]));  /* 009a2e95 MOV dword ptr [0xadb868],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a2e9a RET */
}
__attribute__((noinline)) void fn_009a2ea0(X86 *RECOMP_CTX c) {
    {   /* 009a2ea0 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a2ea5u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9a2ea0u; recomp_jump(c, 0x9a2ea5u); return;
}
__attribute__((noinline)) void fn_009a2ea5(X86 *RECOMP_CTX c) {
    wr32(0xadb854u, (uint32_t)(c->r[0]));  /* 009a2ea5 MOV dword ptr [0xadb854],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a2eaa RET */
}
__attribute__((noinline)) void fn_009a2eb0(X86 *RECOMP_CTX c) {
    {   /* 009a2eb0 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a2eb5u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9a2eb0u; recomp_jump(c, 0x9a2eb5u); return;
}
__attribute__((noinline)) void fn_009a2eb5(X86 *RECOMP_CTX c) {
    wr32(0xadb87cu, (uint32_t)(c->r[0]));  /* 009a2eb5 MOV dword ptr [0xadb87c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a2eba RET */
}
__attribute__((noinline)) void fn_009a2ec0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xadb884u;  /* 009a2ec0 MOV ECX,0xadb884 */
    c->eip = 0x9a2ec5u; recomp_jump(c, 0x6f0c20u); return;  /* 009a2ec5 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009a2ed0(X86 *RECOMP_CTX c) {
    {   /* 009a2ed0 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a2ed5u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9a2ed0u; recomp_jump(c, 0x9a2ed5u); return;
}
__attribute__((noinline)) void fn_009a2ed5(X86 *RECOMP_CTX c) {
    wr32(0xadb8dcu, (uint32_t)(c->r[0]));  /* 009a2ed5 MOV dword ptr [0xadb8dc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a2eda RET */
}
__attribute__((noinline)) void fn_009a2ee0(X86 *RECOMP_CTX c) {
    {   /* 009a2ee0 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a2ee5u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9a2ee0u; recomp_jump(c, 0x9a2ee5u); return;
}
__attribute__((noinline)) void fn_009a2ee5(X86 *RECOMP_CTX c) {
    wr32(0xadb8b8u, (uint32_t)(c->r[0]));  /* 009a2ee5 MOV dword ptr [0xadb8b8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a2eea RET */
}
__attribute__((noinline)) void fn_009a2ef0(X86 *RECOMP_CTX c) {
    {   /* 009a2ef0 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a2ef5u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9a2ef0u; recomp_jump(c, 0x9a2ef5u); return;
}
__attribute__((noinline)) void fn_009a2ef5(X86 *RECOMP_CTX c) {
    wr32(0xadb8d0u, (uint32_t)(c->r[0]));  /* 009a2ef5 MOV dword ptr [0xadb8d0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a2efa RET */
}
__attribute__((noinline)) void fn_009a2f00(X86 *RECOMP_CTX c) {
    {   /* 009a2f00 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a2f05u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9a2f00u; recomp_jump(c, 0x9a2f05u); return;
}
__attribute__((noinline)) void fn_009a2f05(X86 *RECOMP_CTX c) {
    wr32(0xadb908u, (uint32_t)(c->r[0]));  /* 009a2f05 MOV dword ptr [0xadb908],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a2f0a RET */
}
__attribute__((noinline)) void fn_009a2f10(X86 *RECOMP_CTX c) {
    {   /* 009a2f10 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a2f15u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9a2f10u; recomp_jump(c, 0x9a2f15u); return;
}
__attribute__((noinline)) void fn_009a2f15(X86 *RECOMP_CTX c) {
    wr32(0xadb8e4u, (uint32_t)(c->r[0]));  /* 009a2f15 MOV dword ptr [0xadb8e4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a2f1a RET */
}
__attribute__((noinline)) void fn_009a2f20(X86 *RECOMP_CTX c) {
    {   /* 009a2f20 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a2f25u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9a2f20u; recomp_jump(c, 0x9a2f25u); return;
}
__attribute__((noinline)) void fn_009a2f25(X86 *RECOMP_CTX c) {
    wr32(0xadb8b4u, (uint32_t)(c->r[0]));  /* 009a2f25 MOV dword ptr [0xadb8b4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a2f2a RET */
}
__attribute__((noinline)) void fn_009a2f30(X86 *RECOMP_CTX c) {
    {   /* 009a2f30 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a2f35u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9a2f30u; recomp_jump(c, 0x9a2f35u); return;
}
__attribute__((noinline)) void fn_009a2f35(X86 *RECOMP_CTX c) {
    wr32(0xadb914u, (uint32_t)(c->r[0]));  /* 009a2f35 MOV dword ptr [0xadb914],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a2f3a RET */
}
__attribute__((noinline)) void fn_009a2f40(X86 *RECOMP_CTX c) {
    {   /* 009a2f40 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a2f45u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9a2f40u; recomp_jump(c, 0x9a2f45u); return;
}
__attribute__((noinline)) void fn_009a2f45(X86 *RECOMP_CTX c) {
    wr32(0xadb8c0u, (uint32_t)(c->r[0]));  /* 009a2f45 MOV dword ptr [0xadb8c0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a2f4a RET */
}
__attribute__((noinline)) void fn_009a2f50(X86 *RECOMP_CTX c) {
    {   /* 009a2f50 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a2f55u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9a2f50u; recomp_jump(c, 0x9a2f55u); return;
}
__attribute__((noinline)) void fn_009a2f55(X86 *RECOMP_CTX c) {
    wr32(0xadb8c8u, (uint32_t)(c->r[0]));  /* 009a2f55 MOV dword ptr [0xadb8c8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a2f5a RET */
}
__attribute__((noinline)) void fn_009a2f60(X86 *RECOMP_CTX c) {
    {   /* 009a2f60 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a2f65u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9a2f60u; recomp_jump(c, 0x9a2f65u); return;
}
__attribute__((noinline)) void fn_009a2f65(X86 *RECOMP_CTX c) {
    wr32(0xadb918u, (uint32_t)(c->r[0]));  /* 009a2f65 MOV dword ptr [0xadb918],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a2f6a RET */
}
__attribute__((noinline)) void fn_009a2f70(X86 *RECOMP_CTX c) {
    {   /* 009a2f70 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a2f75u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9a2f70u; recomp_jump(c, 0x9a2f75u); return;
}
__attribute__((noinline)) void fn_009a2f75(X86 *RECOMP_CTX c) {
    wr32(0xadb900u, (uint32_t)(c->r[0]));  /* 009a2f75 MOV dword ptr [0xadb900],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a2f7a RET */
}
__attribute__((noinline)) void fn_009a2f80(X86 *RECOMP_CTX c) {
    {   /* 009a2f80 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a2f85u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9a2f80u; recomp_jump(c, 0x9a2f85u); return;
}
__attribute__((noinline)) void fn_009a2f85(X86 *RECOMP_CTX c) {
    wr32(0xadb8c4u, (uint32_t)(c->r[0]));  /* 009a2f85 MOV dword ptr [0xadb8c4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a2f8a RET */
}
__attribute__((noinline)) void fn_009a2f90(X86 *RECOMP_CTX c) {
    {   /* 009a2f90 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a2f95u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9a2f90u; recomp_jump(c, 0x9a2f95u); return;
}
__attribute__((noinline)) void fn_009a2f95(X86 *RECOMP_CTX c) {
    wr32(0xadb910u, (uint32_t)(c->r[0]));  /* 009a2f95 MOV dword ptr [0xadb910],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a2f9a RET */
}
__attribute__((noinline)) void fn_009a2fa0(X86 *RECOMP_CTX c) {
    {   /* 009a2fa0 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a2fa5u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9a2fa0u; recomp_jump(c, 0x9a2fa5u); return;
}
__attribute__((noinline)) void fn_009a2fa5(X86 *RECOMP_CTX c) {
    wr32(0xadb8bcu, (uint32_t)(c->r[0]));  /* 009a2fa5 MOV dword ptr [0xadb8bc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a2faa RET */
}
__attribute__((noinline)) void fn_009a2fb0(X86 *RECOMP_CTX c) {
    {   /* 009a2fb0 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a2fb5u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9a2fb0u; recomp_jump(c, 0x9a2fb5u); return;
}
__attribute__((noinline)) void fn_009a2fb5(X86 *RECOMP_CTX c) {
    wr32(0xadb8e0u, (uint32_t)(c->r[0]));  /* 009a2fb5 MOV dword ptr [0xadb8e0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a2fba RET */
}
__attribute__((noinline)) void fn_009a2fc0(X86 *RECOMP_CTX c) {
    {   /* 009a2fc0 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a2fc5u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9a2fc0u; recomp_jump(c, 0x9a2fc5u); return;
}
__attribute__((noinline)) void fn_009a2fc5(X86 *RECOMP_CTX c) {
    wr32(0xadb8f0u, (uint32_t)(c->r[0]));  /* 009a2fc5 MOV dword ptr [0xadb8f0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a2fca RET */
}
__attribute__((noinline)) void fn_009a2fd0(X86 *RECOMP_CTX c) {
    {   /* 009a2fd0 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a2fd5u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9a2fd0u; recomp_jump(c, 0x9a2fd5u); return;
}
__attribute__((noinline)) void fn_009a2fd5(X86 *RECOMP_CTX c) {
    wr32(0xadb8ecu, (uint32_t)(c->r[0]));  /* 009a2fd5 MOV dword ptr [0xadb8ec],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a2fda RET */
}
__attribute__((noinline)) void fn_009a2fe0(X86 *RECOMP_CTX c) {
    {   /* 009a2fe0 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a2fe5u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9a2fe0u; recomp_jump(c, 0x9a2fe5u); return;
}
__attribute__((noinline)) void fn_009a2fe5(X86 *RECOMP_CTX c) {
    wr32(0xadb8fcu, (uint32_t)(c->r[0]));  /* 009a2fe5 MOV dword ptr [0xadb8fc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a2fea RET */
}
__attribute__((noinline)) void fn_009a2ff0(X86 *RECOMP_CTX c) {
    {   /* 009a2ff0 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a2ff5u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9a2ff0u; recomp_jump(c, 0x9a2ff5u); return;
}
__attribute__((noinline)) void fn_009a2ff5(X86 *RECOMP_CTX c) {
    wr32(0xadb8e8u, (uint32_t)(c->r[0]));  /* 009a2ff5 MOV dword ptr [0xadb8e8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a2ffa RET */
}
__attribute__((noinline)) void fn_009a3000(X86 *RECOMP_CTX c) {
    {   /* 009a3000 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a3005u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9a3000u; recomp_jump(c, 0x9a3005u); return;
}
__attribute__((noinline)) void fn_009a3005(X86 *RECOMP_CTX c) {
    wr32(0xadb8ccu, (uint32_t)(c->r[0]));  /* 009a3005 MOV dword ptr [0xadb8cc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a300a RET */
}
__attribute__((noinline)) void fn_009a3010(X86 *RECOMP_CTX c) {
    {   /* 009a3010 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a3015u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9a3010u; recomp_jump(c, 0x9a3015u); return;
}
__attribute__((noinline)) void fn_009a3015(X86 *RECOMP_CTX c) {
    wr32(0xadb904u, (uint32_t)(c->r[0]));  /* 009a3015 MOV dword ptr [0xadb904],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a301a RET */
}
__attribute__((noinline)) void fn_009a3020(X86 *RECOMP_CTX c) {
    c->r[1] = 0xadb90cu;  /* 009a3020 MOV ECX,0xadb90c */
    c->eip = 0x9a3025u; recomp_jump(c, 0x6f0c20u); return;  /* 009a3025 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009a3030(X86 *RECOMP_CTX c) {
    {   /* 009a3030 PUSH 0x40a00000 */
        uint32_t v_ = 0x40a00000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a3035 PUSH 0xa05fcc */
        uint32_t v_ = 0xa05fccu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadb8f4u;  /* 009a303a MOV ECX,0xadb8f4 */
    {   /* 009a303f CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a3044u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9a303fu; recomp_jump(c, 0x9a3044u); return;
}
__attribute__((noinline)) void fn_009a3044(X86 *RECOMP_CTX c) {
    {   /* 009a3044 PUSH 0x9e0a50 */
        uint32_t v_ = 0x9e0a50u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a3049 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a304eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a3049u; recomp_jump(c, 0x9a304eu); return;
}
__attribute__((noinline)) void fn_009a304e(X86 *RECOMP_CTX c) {
    {   /* 009a304e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a304f RET */
}
__attribute__((noinline)) void fn_009a3050(X86 *RECOMP_CTX c) {
    {   /* 009a3050 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a3055u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9a3050u; recomp_jump(c, 0x9a3055u); return;
}
__attribute__((noinline)) void fn_009a3055(X86 *RECOMP_CTX c) {
    wr32(0xadb964u, (uint32_t)(c->r[0]));  /* 009a3055 MOV dword ptr [0xadb964],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a305a RET */
}
__attribute__((noinline)) void fn_009a3060(X86 *RECOMP_CTX c) {
    {   /* 009a3060 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a3065u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9a3060u; recomp_jump(c, 0x9a3065u); return;
}
__attribute__((noinline)) void fn_009a3065(X86 *RECOMP_CTX c) {
    wr32(0xadb948u, (uint32_t)(c->r[0]));  /* 009a3065 MOV dword ptr [0xadb948],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a306a RET */
}
__attribute__((noinline)) void fn_009a3070(X86 *RECOMP_CTX c) {
    {   /* 009a3070 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a3075u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9a3070u; recomp_jump(c, 0x9a3075u); return;
}
__attribute__((noinline)) void fn_009a3075(X86 *RECOMP_CTX c) {
    wr32(0xadb960u, (uint32_t)(c->r[0]));  /* 009a3075 MOV dword ptr [0xadb960],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a307a RET */
}
__attribute__((noinline)) void fn_009a3080(X86 *RECOMP_CTX c) {
    {   /* 009a3080 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a3085u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9a3080u; recomp_jump(c, 0x9a3085u); return;
}
__attribute__((noinline)) void fn_009a3085(X86 *RECOMP_CTX c) {
    wr32(0xadb990u, (uint32_t)(c->r[0]));  /* 009a3085 MOV dword ptr [0xadb990],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a308a RET */
}
__attribute__((noinline)) void fn_009a3090(X86 *RECOMP_CTX c) {
    {   /* 009a3090 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a3095u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9a3090u; recomp_jump(c, 0x9a3095u); return;
}
__attribute__((noinline)) void fn_009a3095(X86 *RECOMP_CTX c) {
    wr32(0xadb96cu, (uint32_t)(c->r[0]));  /* 009a3095 MOV dword ptr [0xadb96c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a309a RET */
}
__attribute__((noinline)) void fn_009a30a0(X86 *RECOMP_CTX c) {
    {   /* 009a30a0 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a30a5u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9a30a0u; recomp_jump(c, 0x9a30a5u); return;
}
__attribute__((noinline)) void fn_009a30a5(X86 *RECOMP_CTX c) {
    wr32(0xadb944u, (uint32_t)(c->r[0]));  /* 009a30a5 MOV dword ptr [0xadb944],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a30aa RET */
}
__attribute__((noinline)) void fn_009a30b0(X86 *RECOMP_CTX c) {
    {   /* 009a30b0 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a30b5u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9a30b0u; recomp_jump(c, 0x9a30b5u); return;
}
__attribute__((noinline)) void fn_009a30b5(X86 *RECOMP_CTX c) {
    wr32(0xadb99cu, (uint32_t)(c->r[0]));  /* 009a30b5 MOV dword ptr [0xadb99c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a30ba RET */
}
__attribute__((noinline)) void fn_009a30c0(X86 *RECOMP_CTX c) {
    {   /* 009a30c0 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a30c5u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9a30c0u; recomp_jump(c, 0x9a30c5u); return;
}
__attribute__((noinline)) void fn_009a30c5(X86 *RECOMP_CTX c) {
    wr32(0xadb950u, (uint32_t)(c->r[0]));  /* 009a30c5 MOV dword ptr [0xadb950],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a30ca RET */
}
__attribute__((noinline)) void fn_009a30d0(X86 *RECOMP_CTX c) {
    {   /* 009a30d0 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a30d5u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9a30d0u; recomp_jump(c, 0x9a30d5u); return;
}
__attribute__((noinline)) void fn_009a30d5(X86 *RECOMP_CTX c) {
    wr32(0xadb958u, (uint32_t)(c->r[0]));  /* 009a30d5 MOV dword ptr [0xadb958],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a30da RET */
}
__attribute__((noinline)) void fn_009a30e0(X86 *RECOMP_CTX c) {
    {   /* 009a30e0 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a30e5u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9a30e0u; recomp_jump(c, 0x9a30e5u); return;
}
__attribute__((noinline)) void fn_009a30e5(X86 *RECOMP_CTX c) {
    wr32(0xadb9a0u, (uint32_t)(c->r[0]));  /* 009a30e5 MOV dword ptr [0xadb9a0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a30ea RET */
}
__attribute__((noinline)) void fn_009a30f0(X86 *RECOMP_CTX c) {
    {   /* 009a30f0 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a30f5u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9a30f0u; recomp_jump(c, 0x9a30f5u); return;
}
__attribute__((noinline)) void fn_009a30f5(X86 *RECOMP_CTX c) {
    wr32(0xadb988u, (uint32_t)(c->r[0]));  /* 009a30f5 MOV dword ptr [0xadb988],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a30fa RET */
}
__attribute__((noinline)) void fn_009a3100(X86 *RECOMP_CTX c) {
    {   /* 009a3100 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a3105u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9a3100u; recomp_jump(c, 0x9a3105u); return;
}
__attribute__((noinline)) void fn_009a3105(X86 *RECOMP_CTX c) {
    wr32(0xadb954u, (uint32_t)(c->r[0]));  /* 009a3105 MOV dword ptr [0xadb954],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a310a RET */
}
__attribute__((noinline)) void fn_009a3110(X86 *RECOMP_CTX c) {
    {   /* 009a3110 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a3115u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9a3110u; recomp_jump(c, 0x9a3115u); return;
}
__attribute__((noinline)) void fn_009a3115(X86 *RECOMP_CTX c) {
    wr32(0xadb998u, (uint32_t)(c->r[0]));  /* 009a3115 MOV dword ptr [0xadb998],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a311a RET */
}
__attribute__((noinline)) void fn_009a3120(X86 *RECOMP_CTX c) {
    {   /* 009a3120 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a3125u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9a3120u; recomp_jump(c, 0x9a3125u); return;
}
__attribute__((noinline)) void fn_009a3125(X86 *RECOMP_CTX c) {
    wr32(0xadb94cu, (uint32_t)(c->r[0]));  /* 009a3125 MOV dword ptr [0xadb94c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a312a RET */
}
__attribute__((noinline)) void fn_009a3130(X86 *RECOMP_CTX c) {
    {   /* 009a3130 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a3135u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9a3130u; recomp_jump(c, 0x9a3135u); return;
}
__attribute__((noinline)) void fn_009a3135(X86 *RECOMP_CTX c) {
    wr32(0xadb968u, (uint32_t)(c->r[0]));  /* 009a3135 MOV dword ptr [0xadb968],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a313a RET */
}
__attribute__((noinline)) void fn_009a3140(X86 *RECOMP_CTX c) {
    {   /* 009a3140 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a3145u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9a3140u; recomp_jump(c, 0x9a3145u); return;
}
__attribute__((noinline)) void fn_009a3145(X86 *RECOMP_CTX c) {
    wr32(0xadb978u, (uint32_t)(c->r[0]));  /* 009a3145 MOV dword ptr [0xadb978],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a314a RET */
}
__attribute__((noinline)) void fn_009a3150(X86 *RECOMP_CTX c) {
    {   /* 009a3150 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a3155u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9a3150u; recomp_jump(c, 0x9a3155u); return;
}
__attribute__((noinline)) void fn_009a3155(X86 *RECOMP_CTX c) {
    wr32(0xadb974u, (uint32_t)(c->r[0]));  /* 009a3155 MOV dword ptr [0xadb974],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a315a RET */
}
__attribute__((noinline)) void fn_009a3160(X86 *RECOMP_CTX c) {
    {   /* 009a3160 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a3165u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9a3160u; recomp_jump(c, 0x9a3165u); return;
}
__attribute__((noinline)) void fn_009a3165(X86 *RECOMP_CTX c) {
    wr32(0xadb984u, (uint32_t)(c->r[0]));  /* 009a3165 MOV dword ptr [0xadb984],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a316a RET */
}
__attribute__((noinline)) void fn_009a3170(X86 *RECOMP_CTX c) {
    {   /* 009a3170 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a3175u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9a3170u; recomp_jump(c, 0x9a3175u); return;
}
__attribute__((noinline)) void fn_009a3175(X86 *RECOMP_CTX c) {
    wr32(0xadb970u, (uint32_t)(c->r[0]));  /* 009a3175 MOV dword ptr [0xadb970],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a317a RET */
}
__attribute__((noinline)) void fn_009a3180(X86 *RECOMP_CTX c) {
    {   /* 009a3180 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a3185u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9a3180u; recomp_jump(c, 0x9a3185u); return;
}
__attribute__((noinline)) void fn_009a3185(X86 *RECOMP_CTX c) {
    wr32(0xadb95cu, (uint32_t)(c->r[0]));  /* 009a3185 MOV dword ptr [0xadb95c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a318a RET */
}
__attribute__((noinline)) void fn_009a3190(X86 *RECOMP_CTX c) {
    {   /* 009a3190 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a3195u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9a3190u; recomp_jump(c, 0x9a3195u); return;
}
__attribute__((noinline)) void fn_009a3195(X86 *RECOMP_CTX c) {
    wr32(0xadb98cu, (uint32_t)(c->r[0]));  /* 009a3195 MOV dword ptr [0xadb98c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a319a RET */
}
__attribute__((noinline)) void fn_009a31a0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xadb994u;  /* 009a31a0 MOV ECX,0xadb994 */
    c->eip = 0x9a31a5u; recomp_jump(c, 0x6f0c20u); return;  /* 009a31a5 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009a31b0(X86 *RECOMP_CTX c) {
    {   /* 009a31b0 PUSH 0x9eb416 */
        uint32_t v_ = 0x9eb416u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a31b5 PUSH 0xa07574 */
        uint32_t v_ = 0xa07574u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadb97cu;  /* 009a31ba MOV ECX,0xadb97c */
    {   /* 009a31bf CALL 0x40d140 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a31c4u);
        recomp_call(c, 0x40d140u);
    }
    c->eip = 0x9a31bfu; recomp_jump(c, 0x9a31c4u); return;
}
__attribute__((noinline)) void fn_009a31c4(X86 *RECOMP_CTX c) {
    {   /* 009a31c4 PUSH 0x9e0a60 */
        uint32_t v_ = 0x9e0a60u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a31c9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a31ceu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a31c9u; recomp_jump(c, 0x9a31ceu); return;
}
__attribute__((noinline)) void fn_009a31ce(X86 *RECOMP_CTX c) {
    {   /* 009a31ce POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a31cf RET */
}
__attribute__((noinline)) void fn_009a31d0(X86 *RECOMP_CTX c) {
    {   /* 009a31d0 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a31d5u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9a31d0u; recomp_jump(c, 0x9a31d5u); return;
}
__attribute__((noinline)) void fn_009a31d5(X86 *RECOMP_CTX c) {
    wr32(0xadb9ccu, (uint32_t)(c->r[0]));  /* 009a31d5 MOV dword ptr [0xadb9cc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a31da RET */
}
__attribute__((noinline)) void fn_009a31e0(X86 *RECOMP_CTX c) {
    {   /* 009a31e0 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a31e5u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9a31e0u; recomp_jump(c, 0x9a31e5u); return;
}
__attribute__((noinline)) void fn_009a31e5(X86 *RECOMP_CTX c) {
    wr32(0xadb9b0u, (uint32_t)(c->r[0]));  /* 009a31e5 MOV dword ptr [0xadb9b0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a31ea RET */
}
__attribute__((noinline)) void fn_009a31f0(X86 *RECOMP_CTX c) {
    {   /* 009a31f0 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a31f5u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9a31f0u; recomp_jump(c, 0x9a31f5u); return;
}
__attribute__((noinline)) void fn_009a31f5(X86 *RECOMP_CTX c) {
    wr32(0xadb9c8u, (uint32_t)(c->r[0]));  /* 009a31f5 MOV dword ptr [0xadb9c8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a31fa RET */
}
__attribute__((noinline)) void fn_009a3200(X86 *RECOMP_CTX c) {
    {   /* 009a3200 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a3205u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9a3200u; recomp_jump(c, 0x9a3205u); return;
}
__attribute__((noinline)) void fn_009a3205(X86 *RECOMP_CTX c) {
    wr32(0xadb9f0u, (uint32_t)(c->r[0]));  /* 009a3205 MOV dword ptr [0xadb9f0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a320a RET */
}
__attribute__((noinline)) void fn_009a3210(X86 *RECOMP_CTX c) {
    {   /* 009a3210 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a3215u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9a3210u; recomp_jump(c, 0x9a3215u); return;
}
__attribute__((noinline)) void fn_009a3215(X86 *RECOMP_CTX c) {
    wr32(0xadb9d4u, (uint32_t)(c->r[0]));  /* 009a3215 MOV dword ptr [0xadb9d4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a321a RET */
}
__attribute__((noinline)) void fn_009a3220(X86 *RECOMP_CTX c) {
    {   /* 009a3220 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a3225u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9a3220u; recomp_jump(c, 0x9a3225u); return;
}
__attribute__((noinline)) void fn_009a3225(X86 *RECOMP_CTX c) {
    wr32(0xadb9acu, (uint32_t)(c->r[0]));  /* 009a3225 MOV dword ptr [0xadb9ac],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a322a RET */
}
__attribute__((noinline)) void fn_009a3230(X86 *RECOMP_CTX c) {
    {   /* 009a3230 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a3235u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9a3230u; recomp_jump(c, 0x9a3235u); return;
}
__attribute__((noinline)) void fn_009a3235(X86 *RECOMP_CTX c) {
    wr32(0xadb9fcu, (uint32_t)(c->r[0]));  /* 009a3235 MOV dword ptr [0xadb9fc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a323a RET */
}
__attribute__((noinline)) void fn_009a3240(X86 *RECOMP_CTX c) {
    {   /* 009a3240 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a3245u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9a3240u; recomp_jump(c, 0x9a3245u); return;
}
__attribute__((noinline)) void fn_009a3245(X86 *RECOMP_CTX c) {
    wr32(0xadb9b8u, (uint32_t)(c->r[0]));  /* 009a3245 MOV dword ptr [0xadb9b8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a324a RET */
}
__attribute__((noinline)) void fn_009a3250(X86 *RECOMP_CTX c) {
    {   /* 009a3250 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a3255u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9a3250u; recomp_jump(c, 0x9a3255u); return;
}
__attribute__((noinline)) void fn_009a3255(X86 *RECOMP_CTX c) {
    wr32(0xadb9c0u, (uint32_t)(c->r[0]));  /* 009a3255 MOV dword ptr [0xadb9c0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a325a RET */
}
__attribute__((noinline)) void fn_009a3260(X86 *RECOMP_CTX c) {
    {   /* 009a3260 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a3265u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9a3260u; recomp_jump(c, 0x9a3265u); return;
}
__attribute__((noinline)) void fn_009a3265(X86 *RECOMP_CTX c) {
    wr32(0xadba00u, (uint32_t)(c->r[0]));  /* 009a3265 MOV dword ptr [0xadba00],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a326a RET */
}
__attribute__((noinline)) void fn_009a3270(X86 *RECOMP_CTX c) {
    {   /* 009a3270 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a3275u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9a3270u; recomp_jump(c, 0x9a3275u); return;
}
__attribute__((noinline)) void fn_009a3275(X86 *RECOMP_CTX c) {
    wr32(0xadb9e8u, (uint32_t)(c->r[0]));  /* 009a3275 MOV dword ptr [0xadb9e8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a327a RET */
}
__attribute__((noinline)) void fn_009a3280(X86 *RECOMP_CTX c) {
    {   /* 009a3280 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a3285u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9a3280u; recomp_jump(c, 0x9a3285u); return;
}
__attribute__((noinline)) void fn_009a3285(X86 *RECOMP_CTX c) {
    wr32(0xadb9bcu, (uint32_t)(c->r[0]));  /* 009a3285 MOV dword ptr [0xadb9bc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a328a RET */
}
__attribute__((noinline)) void fn_009a3290(X86 *RECOMP_CTX c) {
    {   /* 009a3290 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a3295u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9a3290u; recomp_jump(c, 0x9a3295u); return;
}
__attribute__((noinline)) void fn_009a3295(X86 *RECOMP_CTX c) {
    wr32(0xadb9f8u, (uint32_t)(c->r[0]));  /* 009a3295 MOV dword ptr [0xadb9f8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a329a RET */
}
__attribute__((noinline)) void fn_009a32a0(X86 *RECOMP_CTX c) {
    {   /* 009a32a0 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a32a5u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9a32a0u; recomp_jump(c, 0x9a32a5u); return;
}
__attribute__((noinline)) void fn_009a32a5(X86 *RECOMP_CTX c) {
    wr32(0xadb9b4u, (uint32_t)(c->r[0]));  /* 009a32a5 MOV dword ptr [0xadb9b4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a32aa RET */
}
__attribute__((noinline)) void fn_009a32b0(X86 *RECOMP_CTX c) {
    {   /* 009a32b0 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a32b5u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9a32b0u; recomp_jump(c, 0x9a32b5u); return;
}
__attribute__((noinline)) void fn_009a32b5(X86 *RECOMP_CTX c) {
    wr32(0xadb9d0u, (uint32_t)(c->r[0]));  /* 009a32b5 MOV dword ptr [0xadb9d0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a32ba RET */
}
__attribute__((noinline)) void fn_009a32c0(X86 *RECOMP_CTX c) {
    {   /* 009a32c0 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a32c5u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9a32c0u; recomp_jump(c, 0x9a32c5u); return;
}
__attribute__((noinline)) void fn_009a32c5(X86 *RECOMP_CTX c) {
    wr32(0xadb9e0u, (uint32_t)(c->r[0]));  /* 009a32c5 MOV dword ptr [0xadb9e0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a32ca RET */
}
__attribute__((noinline)) void fn_009a32d0(X86 *RECOMP_CTX c) {
    {   /* 009a32d0 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a32d5u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9a32d0u; recomp_jump(c, 0x9a32d5u); return;
}
__attribute__((noinline)) void fn_009a32d5(X86 *RECOMP_CTX c) {
    wr32(0xadb9dcu, (uint32_t)(c->r[0]));  /* 009a32d5 MOV dword ptr [0xadb9dc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a32da RET */
}
__attribute__((noinline)) void fn_009a32e0(X86 *RECOMP_CTX c) {
    {   /* 009a32e0 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a32e5u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9a32e0u; recomp_jump(c, 0x9a32e5u); return;
}
__attribute__((noinline)) void fn_009a32e5(X86 *RECOMP_CTX c) {
    wr32(0xadb9e4u, (uint32_t)(c->r[0]));  /* 009a32e5 MOV dword ptr [0xadb9e4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a32ea RET */
}
__attribute__((noinline)) void fn_009a32f0(X86 *RECOMP_CTX c) {
    {   /* 009a32f0 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a32f5u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9a32f0u; recomp_jump(c, 0x9a32f5u); return;
}
__attribute__((noinline)) void fn_009a32f5(X86 *RECOMP_CTX c) {
    wr32(0xadb9d8u, (uint32_t)(c->r[0]));  /* 009a32f5 MOV dword ptr [0xadb9d8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a32fa RET */
}
__attribute__((noinline)) void fn_009a3300(X86 *RECOMP_CTX c) {
    {   /* 009a3300 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a3305u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9a3300u; recomp_jump(c, 0x9a3305u); return;
}
__attribute__((noinline)) void fn_009a3305(X86 *RECOMP_CTX c) {
    wr32(0xadb9c4u, (uint32_t)(c->r[0]));  /* 009a3305 MOV dword ptr [0xadb9c4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a330a RET */
}
__attribute__((noinline)) void fn_009a3310(X86 *RECOMP_CTX c) {
    {   /* 009a3310 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a3315u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9a3310u; recomp_jump(c, 0x9a3315u); return;
}
__attribute__((noinline)) void fn_009a3315(X86 *RECOMP_CTX c) {
    wr32(0xadb9ecu, (uint32_t)(c->r[0]));  /* 009a3315 MOV dword ptr [0xadb9ec],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a331a RET */
}
__attribute__((noinline)) void fn_009a3320(X86 *RECOMP_CTX c) {
    c->r[1] = 0xadb9f4u;  /* 009a3320 MOV ECX,0xadb9f4 */
    c->eip = 0x9a3325u; recomp_jump(c, 0x6f0c20u); return;  /* 009a3325 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009a3330(X86 *RECOMP_CTX c) {
    {   /* 009a3330 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a3335u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9a3330u; recomp_jump(c, 0x9a3335u); return;
}
__attribute__((noinline)) void fn_009a3335(X86 *RECOMP_CTX c) {
    wr32(0xadba28u, (uint32_t)(c->r[0]));  /* 009a3335 MOV dword ptr [0xadba28],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a333a RET */
}
__attribute__((noinline)) void fn_009a3340(X86 *RECOMP_CTX c) {
    {   /* 009a3340 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a3345u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9a3340u; recomp_jump(c, 0x9a3345u); return;
}
__attribute__((noinline)) void fn_009a3345(X86 *RECOMP_CTX c) {
    wr32(0xadba0cu, (uint32_t)(c->r[0]));  /* 009a3345 MOV dword ptr [0xadba0c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a334a RET */
}
__attribute__((noinline)) void fn_009a3350(X86 *RECOMP_CTX c) {
    {   /* 009a3350 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a3355u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9a3350u; recomp_jump(c, 0x9a3355u); return;
}
__attribute__((noinline)) void fn_009a3355(X86 *RECOMP_CTX c) {
    wr32(0xadba24u, (uint32_t)(c->r[0]));  /* 009a3355 MOV dword ptr [0xadba24],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a335a RET */
}
__attribute__((noinline)) void fn_009a3360(X86 *RECOMP_CTX c) {
    {   /* 009a3360 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a3365u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9a3360u; recomp_jump(c, 0x9a3365u); return;
}
__attribute__((noinline)) void fn_009a3365(X86 *RECOMP_CTX c) {
    wr32(0xadba4cu, (uint32_t)(c->r[0]));  /* 009a3365 MOV dword ptr [0xadba4c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a336a RET */
}
__attribute__((noinline)) void fn_009a3370(X86 *RECOMP_CTX c) {
    {   /* 009a3370 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a3375u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9a3370u; recomp_jump(c, 0x9a3375u); return;
}
__attribute__((noinline)) void fn_009a3375(X86 *RECOMP_CTX c) {
    wr32(0xadba30u, (uint32_t)(c->r[0]));  /* 009a3375 MOV dword ptr [0xadba30],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a337a RET */
}
__attribute__((noinline)) void fn_009a3380(X86 *RECOMP_CTX c) {
    {   /* 009a3380 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a3385u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9a3380u; recomp_jump(c, 0x9a3385u); return;
}
__attribute__((noinline)) void fn_009a3385(X86 *RECOMP_CTX c) {
    wr32(0xadba08u, (uint32_t)(c->r[0]));  /* 009a3385 MOV dword ptr [0xadba08],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a338a RET */
}
__attribute__((noinline)) void fn_009a3390(X86 *RECOMP_CTX c) {
    {   /* 009a3390 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a3395u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9a3390u; recomp_jump(c, 0x9a3395u); return;
}
__attribute__((noinline)) void fn_009a3395(X86 *RECOMP_CTX c) {
    wr32(0xadba58u, (uint32_t)(c->r[0]));  /* 009a3395 MOV dword ptr [0xadba58],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a339a RET */
}
__attribute__((noinline)) void fn_009a33a0(X86 *RECOMP_CTX c) {
    {   /* 009a33a0 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a33a5u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9a33a0u; recomp_jump(c, 0x9a33a5u); return;
}
__attribute__((noinline)) void fn_009a33a5(X86 *RECOMP_CTX c) {
    wr32(0xadba14u, (uint32_t)(c->r[0]));  /* 009a33a5 MOV dword ptr [0xadba14],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a33aa RET */
}
__attribute__((noinline)) void fn_009a33b0(X86 *RECOMP_CTX c) {
    {   /* 009a33b0 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a33b5u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9a33b0u; recomp_jump(c, 0x9a33b5u); return;
}
__attribute__((noinline)) void fn_009a33b5(X86 *RECOMP_CTX c) {
    wr32(0xadba1cu, (uint32_t)(c->r[0]));  /* 009a33b5 MOV dword ptr [0xadba1c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a33ba RET */
}
__attribute__((noinline)) void fn_009a33c0(X86 *RECOMP_CTX c) {
    {   /* 009a33c0 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a33c5u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9a33c0u; recomp_jump(c, 0x9a33c5u); return;
}
__attribute__((noinline)) void fn_009a33c5(X86 *RECOMP_CTX c) {
    wr32(0xadba5cu, (uint32_t)(c->r[0]));  /* 009a33c5 MOV dword ptr [0xadba5c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a33ca RET */
}
__attribute__((noinline)) void fn_009a33d0(X86 *RECOMP_CTX c) {
    {   /* 009a33d0 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a33d5u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9a33d0u; recomp_jump(c, 0x9a33d5u); return;
}
__attribute__((noinline)) void fn_009a33d5(X86 *RECOMP_CTX c) {
    wr32(0xadba44u, (uint32_t)(c->r[0]));  /* 009a33d5 MOV dword ptr [0xadba44],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a33da RET */
}
__attribute__((noinline)) void fn_009a33e0(X86 *RECOMP_CTX c) {
    {   /* 009a33e0 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a33e5u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9a33e0u; recomp_jump(c, 0x9a33e5u); return;
}
__attribute__((noinline)) void fn_009a33e5(X86 *RECOMP_CTX c) {
    wr32(0xadba18u, (uint32_t)(c->r[0]));  /* 009a33e5 MOV dword ptr [0xadba18],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a33ea RET */
}
__attribute__((noinline)) void fn_009a33f0(X86 *RECOMP_CTX c) {
    {   /* 009a33f0 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a33f5u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9a33f0u; recomp_jump(c, 0x9a33f5u); return;
}
__attribute__((noinline)) void fn_009a33f5(X86 *RECOMP_CTX c) {
    wr32(0xadba54u, (uint32_t)(c->r[0]));  /* 009a33f5 MOV dword ptr [0xadba54],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a33fa RET */
}
__attribute__((noinline)) void fn_009a3400(X86 *RECOMP_CTX c) {
    {   /* 009a3400 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a3405u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9a3400u; recomp_jump(c, 0x9a3405u); return;
}
__attribute__((noinline)) void fn_009a3405(X86 *RECOMP_CTX c) {
    wr32(0xadba10u, (uint32_t)(c->r[0]));  /* 009a3405 MOV dword ptr [0xadba10],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a340a RET */
}
__attribute__((noinline)) void fn_009a3410(X86 *RECOMP_CTX c) {
    {   /* 009a3410 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a3415u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9a3410u; recomp_jump(c, 0x9a3415u); return;
}
__attribute__((noinline)) void fn_009a3415(X86 *RECOMP_CTX c) {
    wr32(0xadba2cu, (uint32_t)(c->r[0]));  /* 009a3415 MOV dword ptr [0xadba2c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a341a RET */
}
__attribute__((noinline)) void fn_009a3420(X86 *RECOMP_CTX c) {
    {   /* 009a3420 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a3425u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9a3420u; recomp_jump(c, 0x9a3425u); return;
}
__attribute__((noinline)) void fn_009a3425(X86 *RECOMP_CTX c) {
    wr32(0xadba3cu, (uint32_t)(c->r[0]));  /* 009a3425 MOV dword ptr [0xadba3c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a342a RET */
}
__attribute__((noinline)) void fn_009a3430(X86 *RECOMP_CTX c) {
    {   /* 009a3430 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a3435u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9a3430u; recomp_jump(c, 0x9a3435u); return;
}
__attribute__((noinline)) void fn_009a3435(X86 *RECOMP_CTX c) {
    wr32(0xadba38u, (uint32_t)(c->r[0]));  /* 009a3435 MOV dword ptr [0xadba38],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a343a RET */
}
__attribute__((noinline)) void fn_009a3440(X86 *RECOMP_CTX c) {
    {   /* 009a3440 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a3445u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9a3440u; recomp_jump(c, 0x9a3445u); return;
}
__attribute__((noinline)) void fn_009a3445(X86 *RECOMP_CTX c) {
    wr32(0xadba40u, (uint32_t)(c->r[0]));  /* 009a3445 MOV dword ptr [0xadba40],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a344a RET */
}
__attribute__((noinline)) void fn_009a3450(X86 *RECOMP_CTX c) {
    {   /* 009a3450 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a3455u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9a3450u; recomp_jump(c, 0x9a3455u); return;
}
__attribute__((noinline)) void fn_009a3455(X86 *RECOMP_CTX c) {
    wr32(0xadba34u, (uint32_t)(c->r[0]));  /* 009a3455 MOV dword ptr [0xadba34],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a345a RET */
}
__attribute__((noinline)) void fn_009a3460(X86 *RECOMP_CTX c) {
    {   /* 009a3460 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a3465u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9a3460u; recomp_jump(c, 0x9a3465u); return;
}
__attribute__((noinline)) void fn_009a3465(X86 *RECOMP_CTX c) {
    wr32(0xadba20u, (uint32_t)(c->r[0]));  /* 009a3465 MOV dword ptr [0xadba20],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a346a RET */
}
__attribute__((noinline)) void fn_009a3470(X86 *RECOMP_CTX c) {
    {   /* 009a3470 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a3475u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9a3470u; recomp_jump(c, 0x9a3475u); return;
}
__attribute__((noinline)) void fn_009a3475(X86 *RECOMP_CTX c) {
    wr32(0xadba48u, (uint32_t)(c->r[0]));  /* 009a3475 MOV dword ptr [0xadba48],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a347a RET */
}
__attribute__((noinline)) void fn_009a3480(X86 *RECOMP_CTX c) {
    c->r[1] = 0xadba50u;  /* 009a3480 MOV ECX,0xadba50 */
    c->eip = 0x9a3485u; recomp_jump(c, 0x6f0c20u); return;  /* 009a3485 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009a3490(X86 *RECOMP_CTX c) {
    {   /* 009a3490 PUSH 0x3f59999a */
        uint32_t v_ = 0x3f59999au;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a3495 PUSH 0xa0e3b4 */
        uint32_t v_ = 0xa0e3b4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadbadcu;  /* 009a349a MOV ECX,0xadbadc */
    {   /* 009a349f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a34a4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a349fu; recomp_jump(c, 0x9a34a4u); return;
}
__attribute__((noinline)) void fn_009a34a4(X86 *RECOMP_CTX c) {
    {   /* 009a34a4 PUSH 0x9e0a90 */
        uint32_t v_ = 0x9e0a90u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a34a9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a34aeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a34a9u; recomp_jump(c, 0x9a34aeu); return;
}
__attribute__((noinline)) void fn_009a34ae(X86 *RECOMP_CTX c) {
    {   /* 009a34ae POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a34af RET */
}
__attribute__((noinline)) void fn_009a34b0(X86 *RECOMP_CTX c) {
    {   /* 009a34b0 PUSH 0x3f666666 */
        uint32_t v_ = 0x3f666666u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a34b5 PUSH 0xa0e3cc */
        uint32_t v_ = 0xa0e3ccu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadbad4u;  /* 009a34ba MOV ECX,0xadbad4 */
    {   /* 009a34bf CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a34c4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a34bfu; recomp_jump(c, 0x9a34c4u); return;
}
__attribute__((noinline)) void fn_009a34c4(X86 *RECOMP_CTX c) {
    {   /* 009a34c4 PUSH 0x9e0aa0 */
        uint32_t v_ = 0x9e0aa0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a34c9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a34ceu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a34c9u; recomp_jump(c, 0x9a34ceu); return;
}
__attribute__((noinline)) void fn_009a34ce(X86 *RECOMP_CTX c) {
    {   /* 009a34ce POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a34cf RET */
}
__attribute__((noinline)) void fn_009a34d0(X86 *RECOMP_CTX c) {
    {   /* 009a34d0 PUSH 0x3f4ccccd */
        uint32_t v_ = 0x3f4ccccdu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a34d5 PUSH 0xa0e3e4 */
        uint32_t v_ = 0xa0e3e4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadbae4u;  /* 009a34da MOV ECX,0xadbae4 */
    {   /* 009a34df CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a34e4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a34dfu; recomp_jump(c, 0x9a34e4u); return;
}
__attribute__((noinline)) void fn_009a34e4(X86 *RECOMP_CTX c) {
    {   /* 009a34e4 PUSH 0x9e0ab0 */
        uint32_t v_ = 0x9e0ab0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a34e9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a34eeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a34e9u; recomp_jump(c, 0x9a34eeu); return;
}
__attribute__((noinline)) void fn_009a34ee(X86 *RECOMP_CTX c) {
    {   /* 009a34ee POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a34ef RET */
}
__attribute__((noinline)) void fn_009a34f0(X86 *RECOMP_CTX c) {
    {   /* 009a34f0 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a34f5u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9a34f0u; recomp_jump(c, 0x9a34f5u); return;
}
__attribute__((noinline)) void fn_009a34f5(X86 *RECOMP_CTX c) {
    wr32(0xadbb0cu, (uint32_t)(c->r[0]));  /* 009a34f5 MOV dword ptr [0xadbb0c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a34fa RET */
}
__attribute__((noinline)) void fn_009a3500(X86 *RECOMP_CTX c) {
    {   /* 009a3500 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a3505u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9a3500u; recomp_jump(c, 0x9a3505u); return;
}
__attribute__((noinline)) void fn_009a3505(X86 *RECOMP_CTX c) {
    wr32(0xadbaf0u, (uint32_t)(c->r[0]));  /* 009a3505 MOV dword ptr [0xadbaf0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a350a RET */
}
__attribute__((noinline)) void fn_009a3510(X86 *RECOMP_CTX c) {
    {   /* 009a3510 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a3515u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9a3510u; recomp_jump(c, 0x9a3515u); return;
}
__attribute__((noinline)) void fn_009a3515(X86 *RECOMP_CTX c) {
    wr32(0xadbb08u, (uint32_t)(c->r[0]));  /* 009a3515 MOV dword ptr [0xadbb08],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a351a RET */
}
__attribute__((noinline)) void fn_009a3520(X86 *RECOMP_CTX c) {
    {   /* 009a3520 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a3525u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9a3520u; recomp_jump(c, 0x9a3525u); return;
}
__attribute__((noinline)) void fn_009a3525(X86 *RECOMP_CTX c) {
    wr32(0xadbb30u, (uint32_t)(c->r[0]));  /* 009a3525 MOV dword ptr [0xadbb30],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a352a RET */
}
__attribute__((noinline)) void fn_009a3530(X86 *RECOMP_CTX c) {
    {   /* 009a3530 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a3535u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9a3530u; recomp_jump(c, 0x9a3535u); return;
}
__attribute__((noinline)) void fn_009a3535(X86 *RECOMP_CTX c) {
    wr32(0xadbb14u, (uint32_t)(c->r[0]));  /* 009a3535 MOV dword ptr [0xadbb14],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a353a RET */
}
__attribute__((noinline)) void fn_009a3540(X86 *RECOMP_CTX c) {
    {   /* 009a3540 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a3545u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9a3540u; recomp_jump(c, 0x9a3545u); return;
}
__attribute__((noinline)) void fn_009a3545(X86 *RECOMP_CTX c) {
    wr32(0xadbaecu, (uint32_t)(c->r[0]));  /* 009a3545 MOV dword ptr [0xadbaec],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a354a RET */
}
__attribute__((noinline)) void fn_009a3550(X86 *RECOMP_CTX c) {
    {   /* 009a3550 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a3555u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9a3550u; recomp_jump(c, 0x9a3555u); return;
}
__attribute__((noinline)) void fn_009a3555(X86 *RECOMP_CTX c) {
    wr32(0xadbb3cu, (uint32_t)(c->r[0]));  /* 009a3555 MOV dword ptr [0xadbb3c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a355a RET */
}
__attribute__((noinline)) void fn_009a3560(X86 *RECOMP_CTX c) {
    {   /* 009a3560 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a3565u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9a3560u; recomp_jump(c, 0x9a3565u); return;
}
__attribute__((noinline)) void fn_009a3565(X86 *RECOMP_CTX c) {
    wr32(0xadbaf8u, (uint32_t)(c->r[0]));  /* 009a3565 MOV dword ptr [0xadbaf8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a356a RET */
}
__attribute__((noinline)) void fn_009a3570(X86 *RECOMP_CTX c) {
    {   /* 009a3570 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a3575u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9a3570u; recomp_jump(c, 0x9a3575u); return;
}
__attribute__((noinline)) void fn_009a3575(X86 *RECOMP_CTX c) {
    wr32(0xadbb00u, (uint32_t)(c->r[0]));  /* 009a3575 MOV dword ptr [0xadbb00],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a357a RET */
}
__attribute__((noinline)) void fn_009a3580(X86 *RECOMP_CTX c) {
    {   /* 009a3580 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a3585u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9a3580u; recomp_jump(c, 0x9a3585u); return;
}
__attribute__((noinline)) void fn_009a3585(X86 *RECOMP_CTX c) {
    wr32(0xadbb40u, (uint32_t)(c->r[0]));  /* 009a3585 MOV dword ptr [0xadbb40],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a358a RET */
}
__attribute__((noinline)) void fn_009a3590(X86 *RECOMP_CTX c) {
    {   /* 009a3590 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a3595u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9a3590u; recomp_jump(c, 0x9a3595u); return;
}
__attribute__((noinline)) void fn_009a3595(X86 *RECOMP_CTX c) {
    wr32(0xadbb28u, (uint32_t)(c->r[0]));  /* 009a3595 MOV dword ptr [0xadbb28],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a359a RET */
}
__attribute__((noinline)) void fn_009a35a0(X86 *RECOMP_CTX c) {
    {   /* 009a35a0 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a35a5u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9a35a0u; recomp_jump(c, 0x9a35a5u); return;
}
__attribute__((noinline)) void fn_009a35a5(X86 *RECOMP_CTX c) {
    wr32(0xadbafcu, (uint32_t)(c->r[0]));  /* 009a35a5 MOV dword ptr [0xadbafc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a35aa RET */
}
__attribute__((noinline)) void fn_009a35b0(X86 *RECOMP_CTX c) {
    {   /* 009a35b0 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a35b5u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9a35b0u; recomp_jump(c, 0x9a35b5u); return;
}
__attribute__((noinline)) void fn_009a35b5(X86 *RECOMP_CTX c) {
    wr32(0xadbb38u, (uint32_t)(c->r[0]));  /* 009a35b5 MOV dword ptr [0xadbb38],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a35ba RET */
}
__attribute__((noinline)) void fn_009a35c0(X86 *RECOMP_CTX c) {
    {   /* 009a35c0 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a35c5u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9a35c0u; recomp_jump(c, 0x9a35c5u); return;
}
__attribute__((noinline)) void fn_009a35c5(X86 *RECOMP_CTX c) {
    wr32(0xadbaf4u, (uint32_t)(c->r[0]));  /* 009a35c5 MOV dword ptr [0xadbaf4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a35ca RET */
}
__attribute__((noinline)) void fn_009a35d0(X86 *RECOMP_CTX c) {
    {   /* 009a35d0 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a35d5u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9a35d0u; recomp_jump(c, 0x9a35d5u); return;
}
__attribute__((noinline)) void fn_009a35d5(X86 *RECOMP_CTX c) {
    wr32(0xadbb10u, (uint32_t)(c->r[0]));  /* 009a35d5 MOV dword ptr [0xadbb10],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a35da RET */
}
__attribute__((noinline)) void fn_009a35e0(X86 *RECOMP_CTX c) {
    {   /* 009a35e0 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a35e5u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9a35e0u; recomp_jump(c, 0x9a35e5u); return;
}
__attribute__((noinline)) void fn_009a35e5(X86 *RECOMP_CTX c) {
    wr32(0xadbb20u, (uint32_t)(c->r[0]));  /* 009a35e5 MOV dword ptr [0xadbb20],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a35ea RET */
}
__attribute__((noinline)) void fn_009a35f0(X86 *RECOMP_CTX c) {
    {   /* 009a35f0 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a35f5u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9a35f0u; recomp_jump(c, 0x9a35f5u); return;
}
__attribute__((noinline)) void fn_009a35f5(X86 *RECOMP_CTX c) {
    wr32(0xadbb1cu, (uint32_t)(c->r[0]));  /* 009a35f5 MOV dword ptr [0xadbb1c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a35fa RET */
}
__attribute__((noinline)) void fn_009a3600(X86 *RECOMP_CTX c) {
    {   /* 009a3600 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a3605u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9a3600u; recomp_jump(c, 0x9a3605u); return;
}
__attribute__((noinline)) void fn_009a3605(X86 *RECOMP_CTX c) {
    wr32(0xadbb24u, (uint32_t)(c->r[0]));  /* 009a3605 MOV dword ptr [0xadbb24],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a360a RET */
}
__attribute__((noinline)) void fn_009a3610(X86 *RECOMP_CTX c) {
    {   /* 009a3610 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a3615u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9a3610u; recomp_jump(c, 0x9a3615u); return;
}
__attribute__((noinline)) void fn_009a3615(X86 *RECOMP_CTX c) {
    wr32(0xadbb18u, (uint32_t)(c->r[0]));  /* 009a3615 MOV dword ptr [0xadbb18],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a361a RET */
}
__attribute__((noinline)) void fn_009a3620(X86 *RECOMP_CTX c) {
    {   /* 009a3620 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a3625u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9a3620u; recomp_jump(c, 0x9a3625u); return;
}
__attribute__((noinline)) void fn_009a3625(X86 *RECOMP_CTX c) {
    wr32(0xadbb04u, (uint32_t)(c->r[0]));  /* 009a3625 MOV dword ptr [0xadbb04],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a362a RET */
}
__attribute__((noinline)) void fn_009a3630(X86 *RECOMP_CTX c) {
    {   /* 009a3630 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a3635u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9a3630u; recomp_jump(c, 0x9a3635u); return;
}
__attribute__((noinline)) void fn_009a3635(X86 *RECOMP_CTX c) {
    wr32(0xadbb2cu, (uint32_t)(c->r[0]));  /* 009a3635 MOV dword ptr [0xadbb2c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a363a RET */
}
__attribute__((noinline)) void fn_009a3640(X86 *RECOMP_CTX c) {
    c->r[1] = 0xadbb34u;  /* 009a3640 MOV ECX,0xadbb34 */
    c->eip = 0x9a3645u; recomp_jump(c, 0x6f0c20u); return;  /* 009a3645 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009a3650(X86 *RECOMP_CTX c) {
    {   /* 009a3650 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a3655u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9a3650u; recomp_jump(c, 0x9a3655u); return;
}
__attribute__((noinline)) void fn_009a3655(X86 *RECOMP_CTX c) {
    wr32(0xadbb64u, (uint32_t)(c->r[0]));  /* 009a3655 MOV dword ptr [0xadbb64],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a365a RET */
}
__attribute__((noinline)) void fn_009a3660(X86 *RECOMP_CTX c) {
    {   /* 009a3660 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a3665u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9a3660u; recomp_jump(c, 0x9a3665u); return;
}
__attribute__((noinline)) void fn_009a3665(X86 *RECOMP_CTX c) {
    wr32(0xadbb48u, (uint32_t)(c->r[0]));  /* 009a3665 MOV dword ptr [0xadbb48],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a366a RET */
}
__attribute__((noinline)) void fn_009a3670(X86 *RECOMP_CTX c) {
    {   /* 009a3670 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a3675u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9a3670u; recomp_jump(c, 0x9a3675u); return;
}
__attribute__((noinline)) void fn_009a3675(X86 *RECOMP_CTX c) {
    wr32(0xadbb60u, (uint32_t)(c->r[0]));  /* 009a3675 MOV dword ptr [0xadbb60],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a367a RET */
}
__attribute__((noinline)) void fn_009a3680(X86 *RECOMP_CTX c) {
    {   /* 009a3680 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a3685u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9a3680u; recomp_jump(c, 0x9a3685u); return;
}
__attribute__((noinline)) void fn_009a3685(X86 *RECOMP_CTX c) {
    wr32(0xadbb88u, (uint32_t)(c->r[0]));  /* 009a3685 MOV dword ptr [0xadbb88],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a368a RET */
}
__attribute__((noinline)) void fn_009a3690(X86 *RECOMP_CTX c) {
    {   /* 009a3690 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a3695u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9a3690u; recomp_jump(c, 0x9a3695u); return;
}
__attribute__((noinline)) void fn_009a3695(X86 *RECOMP_CTX c) {
    wr32(0xadbb6cu, (uint32_t)(c->r[0]));  /* 009a3695 MOV dword ptr [0xadbb6c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a369a RET */
}
__attribute__((noinline)) void fn_009a36a0(X86 *RECOMP_CTX c) {
    {   /* 009a36a0 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a36a5u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9a36a0u; recomp_jump(c, 0x9a36a5u); return;
}
__attribute__((noinline)) void fn_009a36a5(X86 *RECOMP_CTX c) {
    wr32(0xadbb44u, (uint32_t)(c->r[0]));  /* 009a36a5 MOV dword ptr [0xadbb44],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a36aa RET */
}
__attribute__((noinline)) void fn_009a36b0(X86 *RECOMP_CTX c) {
    {   /* 009a36b0 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a36b5u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9a36b0u; recomp_jump(c, 0x9a36b5u); return;
}
__attribute__((noinline)) void fn_009a36b5(X86 *RECOMP_CTX c) {
    wr32(0xadbb94u, (uint32_t)(c->r[0]));  /* 009a36b5 MOV dword ptr [0xadbb94],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a36ba RET */
}
__attribute__((noinline)) void fn_009a36c0(X86 *RECOMP_CTX c) {
    {   /* 009a36c0 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a36c5u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9a36c0u; recomp_jump(c, 0x9a36c5u); return;
}
__attribute__((noinline)) void fn_009a36c5(X86 *RECOMP_CTX c) {
    wr32(0xadbb50u, (uint32_t)(c->r[0]));  /* 009a36c5 MOV dword ptr [0xadbb50],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a36ca RET */
}
__attribute__((noinline)) void fn_009a36d0(X86 *RECOMP_CTX c) {
    {   /* 009a36d0 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a36d5u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9a36d0u; recomp_jump(c, 0x9a36d5u); return;
}
__attribute__((noinline)) void fn_009a36d5(X86 *RECOMP_CTX c) {
    wr32(0xadbb58u, (uint32_t)(c->r[0]));  /* 009a36d5 MOV dword ptr [0xadbb58],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a36da RET */
}
__attribute__((noinline)) void fn_009a36e0(X86 *RECOMP_CTX c) {
    {   /* 009a36e0 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a36e5u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9a36e0u; recomp_jump(c, 0x9a36e5u); return;
}
__attribute__((noinline)) void fn_009a36e5(X86 *RECOMP_CTX c) {
    wr32(0xadbb98u, (uint32_t)(c->r[0]));  /* 009a36e5 MOV dword ptr [0xadbb98],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a36ea RET */
}
__attribute__((noinline)) void fn_009a36f0(X86 *RECOMP_CTX c) {
    {   /* 009a36f0 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a36f5u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9a36f0u; recomp_jump(c, 0x9a36f5u); return;
}
__attribute__((noinline)) void fn_009a36f5(X86 *RECOMP_CTX c) {
    wr32(0xadbb80u, (uint32_t)(c->r[0]));  /* 009a36f5 MOV dword ptr [0xadbb80],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a36fa RET */
}
__attribute__((noinline)) void fn_009a3700(X86 *RECOMP_CTX c) {
    {   /* 009a3700 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a3705u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9a3700u; recomp_jump(c, 0x9a3705u); return;
}
__attribute__((noinline)) void fn_009a3705(X86 *RECOMP_CTX c) {
    wr32(0xadbb54u, (uint32_t)(c->r[0]));  /* 009a3705 MOV dword ptr [0xadbb54],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a370a RET */
}
__attribute__((noinline)) void fn_009a3710(X86 *RECOMP_CTX c) {
    {   /* 009a3710 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a3715u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9a3710u; recomp_jump(c, 0x9a3715u); return;
}
__attribute__((noinline)) void fn_009a3715(X86 *RECOMP_CTX c) {
    wr32(0xadbb90u, (uint32_t)(c->r[0]));  /* 009a3715 MOV dword ptr [0xadbb90],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a371a RET */
}
__attribute__((noinline)) void fn_009a3720(X86 *RECOMP_CTX c) {
    {   /* 009a3720 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a3725u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9a3720u; recomp_jump(c, 0x9a3725u); return;
}
__attribute__((noinline)) void fn_009a3725(X86 *RECOMP_CTX c) {
    wr32(0xadbb4cu, (uint32_t)(c->r[0]));  /* 009a3725 MOV dword ptr [0xadbb4c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a372a RET */
}
__attribute__((noinline)) void fn_009a3730(X86 *RECOMP_CTX c) {
    {   /* 009a3730 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a3735u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9a3730u; recomp_jump(c, 0x9a3735u); return;
}
__attribute__((noinline)) void fn_009a3735(X86 *RECOMP_CTX c) {
    wr32(0xadbb68u, (uint32_t)(c->r[0]));  /* 009a3735 MOV dword ptr [0xadbb68],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a373a RET */
}
__attribute__((noinline)) void fn_009a3740(X86 *RECOMP_CTX c) {
    {   /* 009a3740 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a3745u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9a3740u; recomp_jump(c, 0x9a3745u); return;
}
__attribute__((noinline)) void fn_009a3745(X86 *RECOMP_CTX c) {
    wr32(0xadbb78u, (uint32_t)(c->r[0]));  /* 009a3745 MOV dword ptr [0xadbb78],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a374a RET */
}
__attribute__((noinline)) void fn_009a3750(X86 *RECOMP_CTX c) {
    {   /* 009a3750 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a3755u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9a3750u; recomp_jump(c, 0x9a3755u); return;
}
__attribute__((noinline)) void fn_009a3755(X86 *RECOMP_CTX c) {
    wr32(0xadbb74u, (uint32_t)(c->r[0]));  /* 009a3755 MOV dword ptr [0xadbb74],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a375a RET */
}
__attribute__((noinline)) void fn_009a3760(X86 *RECOMP_CTX c) {
    {   /* 009a3760 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a3765u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9a3760u; recomp_jump(c, 0x9a3765u); return;
}
__attribute__((noinline)) void fn_009a3765(X86 *RECOMP_CTX c) {
    wr32(0xadbb7cu, (uint32_t)(c->r[0]));  /* 009a3765 MOV dword ptr [0xadbb7c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a376a RET */
}
__attribute__((noinline)) void fn_009a3770(X86 *RECOMP_CTX c) {
    {   /* 009a3770 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a3775u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9a3770u; recomp_jump(c, 0x9a3775u); return;
}
__attribute__((noinline)) void fn_009a3775(X86 *RECOMP_CTX c) {
    wr32(0xadbb70u, (uint32_t)(c->r[0]));  /* 009a3775 MOV dword ptr [0xadbb70],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a377a RET */
}
__attribute__((noinline)) void fn_009a3780(X86 *RECOMP_CTX c) {
    {   /* 009a3780 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a3785u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9a3780u; recomp_jump(c, 0x9a3785u); return;
}
__attribute__((noinline)) void fn_009a3785(X86 *RECOMP_CTX c) {
    wr32(0xadbb5cu, (uint32_t)(c->r[0]));  /* 009a3785 MOV dword ptr [0xadbb5c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a378a RET */
}
__attribute__((noinline)) void fn_009a3790(X86 *RECOMP_CTX c) {
    {   /* 009a3790 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a3795u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9a3790u; recomp_jump(c, 0x9a3795u); return;
}
__attribute__((noinline)) void fn_009a3795(X86 *RECOMP_CTX c) {
    wr32(0xadbb84u, (uint32_t)(c->r[0]));  /* 009a3795 MOV dword ptr [0xadbb84],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a379a RET */
}
__attribute__((noinline)) void fn_009a37a0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xadbb8cu;  /* 009a37a0 MOV ECX,0xadbb8c */
    c->eip = 0x9a37a5u; recomp_jump(c, 0x6f0c20u); return;  /* 009a37a5 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009a37b0(X86 *RECOMP_CTX c) {
    {   /* 009a37b0 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a37b5u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9a37b0u; recomp_jump(c, 0x9a37b5u); return;
}
__attribute__((noinline)) void fn_009a37b5(X86 *RECOMP_CTX c) {
    wr32(0xadbbc4u, (uint32_t)(c->r[0]));  /* 009a37b5 MOV dword ptr [0xadbbc4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a37ba RET */
}
__attribute__((noinline)) void fn_009a37c0(X86 *RECOMP_CTX c) {
    {   /* 009a37c0 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a37c5u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9a37c0u; recomp_jump(c, 0x9a37c5u); return;
}
__attribute__((noinline)) void fn_009a37c5(X86 *RECOMP_CTX c) {
    wr32(0xadbba8u, (uint32_t)(c->r[0]));  /* 009a37c5 MOV dword ptr [0xadbba8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a37ca RET */
}
__attribute__((noinline)) void fn_009a37d0(X86 *RECOMP_CTX c) {
    {   /* 009a37d0 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a37d5u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9a37d0u; recomp_jump(c, 0x9a37d5u); return;
}
__attribute__((noinline)) void fn_009a37d5(X86 *RECOMP_CTX c) {
    wr32(0xadbbc0u, (uint32_t)(c->r[0]));  /* 009a37d5 MOV dword ptr [0xadbbc0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a37da RET */
}
__attribute__((noinline)) void fn_009a37e0(X86 *RECOMP_CTX c) {
    {   /* 009a37e0 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a37e5u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9a37e0u; recomp_jump(c, 0x9a37e5u); return;
}
__attribute__((noinline)) void fn_009a37e5(X86 *RECOMP_CTX c) {
    wr32(0xadbc00u, (uint32_t)(c->r[0]));  /* 009a37e5 MOV dword ptr [0xadbc00],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a37ea RET */
}
__attribute__((noinline)) void fn_009a37f0(X86 *RECOMP_CTX c) {
    {   /* 009a37f0 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a37f5u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9a37f0u; recomp_jump(c, 0x9a37f5u); return;
}
__attribute__((noinline)) void fn_009a37f5(X86 *RECOMP_CTX c) {
    wr32(0xadbbdcu, (uint32_t)(c->r[0]));  /* 009a37f5 MOV dword ptr [0xadbbdc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a37fa RET */
}
__attribute__((noinline)) void fn_009a3800(X86 *RECOMP_CTX c) {
    {   /* 009a3800 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a3805u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9a3800u; recomp_jump(c, 0x9a3805u); return;
}
__attribute__((noinline)) void fn_009a3805(X86 *RECOMP_CTX c) {
    wr32(0xadbba4u, (uint32_t)(c->r[0]));  /* 009a3805 MOV dword ptr [0xadbba4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a380a RET */
}
__attribute__((noinline)) void fn_009a3810(X86 *RECOMP_CTX c) {
    {   /* 009a3810 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a3815u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9a3810u; recomp_jump(c, 0x9a3815u); return;
}
__attribute__((noinline)) void fn_009a3815(X86 *RECOMP_CTX c) {
    wr32(0xadbc14u, (uint32_t)(c->r[0]));  /* 009a3815 MOV dword ptr [0xadbc14],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a381a RET */
}
__attribute__((noinline)) void fn_009a3820(X86 *RECOMP_CTX c) {
    {   /* 009a3820 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a3825u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9a3820u; recomp_jump(c, 0x9a3825u); return;
}
__attribute__((noinline)) void fn_009a3825(X86 *RECOMP_CTX c) {
    wr32(0xadbbb0u, (uint32_t)(c->r[0]));  /* 009a3825 MOV dword ptr [0xadbbb0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a382a RET */
}
__attribute__((noinline)) void fn_009a3830(X86 *RECOMP_CTX c) {
    {   /* 009a3830 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a3835u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9a3830u; recomp_jump(c, 0x9a3835u); return;
}
__attribute__((noinline)) void fn_009a3835(X86 *RECOMP_CTX c) {
    wr32(0xadbbb8u, (uint32_t)(c->r[0]));  /* 009a3835 MOV dword ptr [0xadbbb8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a383a RET */
}
__attribute__((noinline)) void fn_009a3840(X86 *RECOMP_CTX c) {
    {   /* 009a3840 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a3845u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9a3840u; recomp_jump(c, 0x9a3845u); return;
}
__attribute__((noinline)) void fn_009a3845(X86 *RECOMP_CTX c) {
    wr32(0xadbc18u, (uint32_t)(c->r[0]));  /* 009a3845 MOV dword ptr [0xadbc18],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a384a RET */
}
__attribute__((noinline)) void fn_009a3850(X86 *RECOMP_CTX c) {
    {   /* 009a3850 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a3855u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9a3850u; recomp_jump(c, 0x9a3855u); return;
}
__attribute__((noinline)) void fn_009a3855(X86 *RECOMP_CTX c) {
    wr32(0xadbbf8u, (uint32_t)(c->r[0]));  /* 009a3855 MOV dword ptr [0xadbbf8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a385a RET */
}
__attribute__((noinline)) void fn_009a3860(X86 *RECOMP_CTX c) {
    {   /* 009a3860 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a3865u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9a3860u; recomp_jump(c, 0x9a3865u); return;
}
__attribute__((noinline)) void fn_009a3865(X86 *RECOMP_CTX c) {
    wr32(0xadbbb4u, (uint32_t)(c->r[0]));  /* 009a3865 MOV dword ptr [0xadbbb4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a386a RET */
}
__attribute__((noinline)) void fn_009a3870(X86 *RECOMP_CTX c) {
    {   /* 009a3870 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a3875u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9a3870u; recomp_jump(c, 0x9a3875u); return;
}
__attribute__((noinline)) void fn_009a3875(X86 *RECOMP_CTX c) {
    wr32(0xadbc10u, (uint32_t)(c->r[0]));  /* 009a3875 MOV dword ptr [0xadbc10],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a387a RET */
}
__attribute__((noinline)) void fn_009a3880(X86 *RECOMP_CTX c) {
    {   /* 009a3880 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a3885u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9a3880u; recomp_jump(c, 0x9a3885u); return;
}
__attribute__((noinline)) void fn_009a3885(X86 *RECOMP_CTX c) {
    wr32(0xadbbacu, (uint32_t)(c->r[0]));  /* 009a3885 MOV dword ptr [0xadbbac],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a388a RET */
}
__attribute__((noinline)) void fn_009a3890(X86 *RECOMP_CTX c) {
    {   /* 009a3890 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a3895u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9a3890u; recomp_jump(c, 0x9a3895u); return;
}
__attribute__((noinline)) void fn_009a3895(X86 *RECOMP_CTX c) {
    wr32(0xadbbc8u, (uint32_t)(c->r[0]));  /* 009a3895 MOV dword ptr [0xadbbc8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a389a RET */
}
__attribute__((noinline)) void fn_009a38a0(X86 *RECOMP_CTX c) {
    {   /* 009a38a0 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a38a5u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9a38a0u; recomp_jump(c, 0x9a38a5u); return;
}
__attribute__((noinline)) void fn_009a38a5(X86 *RECOMP_CTX c) {
    wr32(0xadbbe8u, (uint32_t)(c->r[0]));  /* 009a38a5 MOV dword ptr [0xadbbe8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a38aa RET */
}
__attribute__((noinline)) void fn_009a38b0(X86 *RECOMP_CTX c) {
    {   /* 009a38b0 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a38b5u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9a38b0u; recomp_jump(c, 0x9a38b5u); return;
}
__attribute__((noinline)) void fn_009a38b5(X86 *RECOMP_CTX c) {
    wr32(0xadbbe4u, (uint32_t)(c->r[0]));  /* 009a38b5 MOV dword ptr [0xadbbe4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a38ba RET */
}
__attribute__((noinline)) void fn_009a38c0(X86 *RECOMP_CTX c) {
    {   /* 009a38c0 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a38c5u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9a38c0u; recomp_jump(c, 0x9a38c5u); return;
}
__attribute__((noinline)) void fn_009a38c5(X86 *RECOMP_CTX c) {
    wr32(0xadbbf4u, (uint32_t)(c->r[0]));  /* 009a38c5 MOV dword ptr [0xadbbf4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a38ca RET */
}
__attribute__((noinline)) void fn_009a38d0(X86 *RECOMP_CTX c) {
    {   /* 009a38d0 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a38d5u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9a38d0u; recomp_jump(c, 0x9a38d5u); return;
}
__attribute__((noinline)) void fn_009a38d5(X86 *RECOMP_CTX c) {
    wr32(0xadbbe0u, (uint32_t)(c->r[0]));  /* 009a38d5 MOV dword ptr [0xadbbe0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a38da RET */
}
__attribute__((noinline)) void fn_009a38e0(X86 *RECOMP_CTX c) {
    {   /* 009a38e0 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a38e5u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9a38e0u; recomp_jump(c, 0x9a38e5u); return;
}
__attribute__((noinline)) void fn_009a38e5(X86 *RECOMP_CTX c) {
    wr32(0xadbbbcu, (uint32_t)(c->r[0]));  /* 009a38e5 MOV dword ptr [0xadbbbc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a38ea RET */
}
__attribute__((noinline)) void fn_009a38f0(X86 *RECOMP_CTX c) {
    {   /* 009a38f0 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a38f5u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9a38f0u; recomp_jump(c, 0x9a38f5u); return;
}
__attribute__((noinline)) void fn_009a38f5(X86 *RECOMP_CTX c) {
    wr32(0xadbbfcu, (uint32_t)(c->r[0]));  /* 009a38f5 MOV dword ptr [0xadbbfc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a38fa RET */
}
__attribute__((noinline)) void fn_009a3900(X86 *RECOMP_CTX c) {
    c->r[1] = 0xadbc0cu;  /* 009a3900 MOV ECX,0xadbc0c */
    c->eip = 0x9a3905u; recomp_jump(c, 0x6f0c20u); return;  /* 009a3905 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009a3910(X86 *RECOMP_CTX c) {
    {   /* 009a3910 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a3915 PUSH 0xa0f374 */
        uint32_t v_ = 0xa0f374u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadbbecu;  /* 009a391a MOV ECX,0xadbbec */
    {   /* 009a391f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a3924u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a391fu; recomp_jump(c, 0x9a3924u); return;
}
__attribute__((noinline)) void fn_009a3924(X86 *RECOMP_CTX c) {
    {   /* 009a3924 PUSH 0x9e0ac0 */
        uint32_t v_ = 0x9e0ac0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a3929 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a392eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a3929u; recomp_jump(c, 0x9a392eu); return;
}
__attribute__((noinline)) void fn_009a392e(X86 *RECOMP_CTX c) {
    {   /* 009a392e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a392f RET */
}
__attribute__((noinline)) void fn_009a3930(X86 *RECOMP_CTX c) {
    {   /* 009a3930 PUSH 0x40000000 */
        uint32_t v_ = 0x40000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a3935 PUSH 0xa0f388 */
        uint32_t v_ = 0xa0f388u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadbbd4u;  /* 009a393a MOV ECX,0xadbbd4 */
    {   /* 009a393f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a3944u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a393fu; recomp_jump(c, 0x9a3944u); return;
}
__attribute__((noinline)) void fn_009a3944(X86 *RECOMP_CTX c) {
    {   /* 009a3944 PUSH 0x9e0ad0 */
        uint32_t v_ = 0x9e0ad0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a3949 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a394eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a3949u; recomp_jump(c, 0x9a394eu); return;
}
__attribute__((noinline)) void fn_009a394e(X86 *RECOMP_CTX c) {
    {   /* 009a394e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a394f RET */
}
__attribute__((noinline)) void fn_009a3950(X86 *RECOMP_CTX c) {
    {   /* 009a3950 PUSH 0x40000000 */
        uint32_t v_ = 0x40000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a3955 PUSH 0xa0f39c */
        uint32_t v_ = 0xa0f39cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadbbccu;  /* 009a395a MOV ECX,0xadbbcc */
    {   /* 009a395f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a3964u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a395fu; recomp_jump(c, 0x9a3964u); return;
}
__attribute__((noinline)) void fn_009a3964(X86 *RECOMP_CTX c) {
    {   /* 009a3964 PUSH 0x9e0ae0 */
        uint32_t v_ = 0x9e0ae0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a3969 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a396eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a3969u; recomp_jump(c, 0x9a396eu); return;
}
__attribute__((noinline)) void fn_009a396e(X86 *RECOMP_CTX c) {
    {   /* 009a396e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a396f RET */
}
__attribute__((noinline)) void fn_009a3970(X86 *RECOMP_CTX c) {
    {   /* 009a3970 PUSH 0x40000000 */
        uint32_t v_ = 0x40000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a3975 PUSH 0xa0f3b0 */
        uint32_t v_ = 0xa0f3b0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadbc04u;  /* 009a397a MOV ECX,0xadbc04 */
    {   /* 009a397f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a3984u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a397fu; recomp_jump(c, 0x9a3984u); return;
}
__attribute__((noinline)) void fn_009a3984(X86 *RECOMP_CTX c) {
    {   /* 009a3984 PUSH 0x9e0af0 */
        uint32_t v_ = 0x9e0af0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a3989 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a398eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a3989u; recomp_jump(c, 0x9a398eu); return;
}
__attribute__((noinline)) void fn_009a398e(X86 *RECOMP_CTX c) {
    {   /* 009a398e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a398f RET */
}
__attribute__((noinline)) void fn_009a3990(X86 *RECOMP_CTX c) {
    {   /* 009a3990 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a3995u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9a3990u; recomp_jump(c, 0x9a3995u); return;
}
__attribute__((noinline)) void fn_009a3995(X86 *RECOMP_CTX c) {
    wr32(0xadbc40u, (uint32_t)(c->r[0]));  /* 009a3995 MOV dword ptr [0xadbc40],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a399a RET */
}
__attribute__((noinline)) void fn_009a39a0(X86 *RECOMP_CTX c) {
    {   /* 009a39a0 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a39a5u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9a39a0u; recomp_jump(c, 0x9a39a5u); return;
}
__attribute__((noinline)) void fn_009a39a5(X86 *RECOMP_CTX c) {
    wr32(0xadbc24u, (uint32_t)(c->r[0]));  /* 009a39a5 MOV dword ptr [0xadbc24],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a39aa RET */
}
__attribute__((noinline)) void fn_009a39b0(X86 *RECOMP_CTX c) {
    {   /* 009a39b0 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a39b5u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9a39b0u; recomp_jump(c, 0x9a39b5u); return;
}
__attribute__((noinline)) void fn_009a39b5(X86 *RECOMP_CTX c) {
    wr32(0xadbc3cu, (uint32_t)(c->r[0]));  /* 009a39b5 MOV dword ptr [0xadbc3c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a39ba RET */
}
__attribute__((noinline)) void fn_009a39c0(X86 *RECOMP_CTX c) {
    {   /* 009a39c0 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a39c5u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9a39c0u; recomp_jump(c, 0x9a39c5u); return;
}
__attribute__((noinline)) void fn_009a39c5(X86 *RECOMP_CTX c) {
    wr32(0xadbc64u, (uint32_t)(c->r[0]));  /* 009a39c5 MOV dword ptr [0xadbc64],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a39ca RET */
}
__attribute__((noinline)) void fn_009a39d0(X86 *RECOMP_CTX c) {
    {   /* 009a39d0 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a39d5u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9a39d0u; recomp_jump(c, 0x9a39d5u); return;
}
__attribute__((noinline)) void fn_009a39d5(X86 *RECOMP_CTX c) {
    wr32(0xadbc48u, (uint32_t)(c->r[0]));  /* 009a39d5 MOV dword ptr [0xadbc48],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a39da RET */
}
__attribute__((noinline)) void fn_009a39e0(X86 *RECOMP_CTX c) {
    {   /* 009a39e0 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a39e5u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9a39e0u; recomp_jump(c, 0x9a39e5u); return;
}
__attribute__((noinline)) void fn_009a39e5(X86 *RECOMP_CTX c) {
    wr32(0xadbc20u, (uint32_t)(c->r[0]));  /* 009a39e5 MOV dword ptr [0xadbc20],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a39ea RET */
}
__attribute__((noinline)) void fn_009a39f0(X86 *RECOMP_CTX c) {
    {   /* 009a39f0 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a39f5u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9a39f0u; recomp_jump(c, 0x9a39f5u); return;
}
__attribute__((noinline)) void fn_009a39f5(X86 *RECOMP_CTX c) {
    wr32(0xadbc70u, (uint32_t)(c->r[0]));  /* 009a39f5 MOV dword ptr [0xadbc70],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a39fa RET */
}
__attribute__((noinline)) void fn_009a3a00(X86 *RECOMP_CTX c) {
    {   /* 009a3a00 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a3a05u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9a3a00u; recomp_jump(c, 0x9a3a05u); return;
}
__attribute__((noinline)) void fn_009a3a05(X86 *RECOMP_CTX c) {
    wr32(0xadbc2cu, (uint32_t)(c->r[0]));  /* 009a3a05 MOV dword ptr [0xadbc2c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a3a0a RET */
}
__attribute__((noinline)) void fn_009a3a10(X86 *RECOMP_CTX c) {
    {   /* 009a3a10 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a3a15u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9a3a10u; recomp_jump(c, 0x9a3a15u); return;
}
__attribute__((noinline)) void fn_009a3a15(X86 *RECOMP_CTX c) {
    wr32(0xadbc34u, (uint32_t)(c->r[0]));  /* 009a3a15 MOV dword ptr [0xadbc34],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a3a1a RET */
}
__attribute__((noinline)) void fn_009a3a20(X86 *RECOMP_CTX c) {
    {   /* 009a3a20 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a3a25u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9a3a20u; recomp_jump(c, 0x9a3a25u); return;
}
__attribute__((noinline)) void fn_009a3a25(X86 *RECOMP_CTX c) {
    wr32(0xadbc74u, (uint32_t)(c->r[0]));  /* 009a3a25 MOV dword ptr [0xadbc74],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a3a2a RET */
}
__attribute__((noinline)) void fn_009a3a30(X86 *RECOMP_CTX c) {
    {   /* 009a3a30 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a3a35u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9a3a30u; recomp_jump(c, 0x9a3a35u); return;
}
__attribute__((noinline)) void fn_009a3a35(X86 *RECOMP_CTX c) {
    wr32(0xadbc5cu, (uint32_t)(c->r[0]));  /* 009a3a35 MOV dword ptr [0xadbc5c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a3a3a RET */
}
__attribute__((noinline)) void fn_009a3a40(X86 *RECOMP_CTX c) {
    {   /* 009a3a40 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a3a45u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9a3a40u; recomp_jump(c, 0x9a3a45u); return;
}
__attribute__((noinline)) void fn_009a3a45(X86 *RECOMP_CTX c) {
    wr32(0xadbc30u, (uint32_t)(c->r[0]));  /* 009a3a45 MOV dword ptr [0xadbc30],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a3a4a RET */
}
__attribute__((noinline)) void fn_009a3a50(X86 *RECOMP_CTX c) {
    {   /* 009a3a50 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a3a55u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9a3a50u; recomp_jump(c, 0x9a3a55u); return;
}
__attribute__((noinline)) void fn_009a3a55(X86 *RECOMP_CTX c) {
    wr32(0xadbc6cu, (uint32_t)(c->r[0]));  /* 009a3a55 MOV dword ptr [0xadbc6c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a3a5a RET */
}
__attribute__((noinline)) void fn_009a3a60(X86 *RECOMP_CTX c) {
    {   /* 009a3a60 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a3a65u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9a3a60u; recomp_jump(c, 0x9a3a65u); return;
}
__attribute__((noinline)) void fn_009a3a65(X86 *RECOMP_CTX c) {
    wr32(0xadbc28u, (uint32_t)(c->r[0]));  /* 009a3a65 MOV dword ptr [0xadbc28],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a3a6a RET */
}
__attribute__((noinline)) void fn_009a3a70(X86 *RECOMP_CTX c) {
    {   /* 009a3a70 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a3a75u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9a3a70u; recomp_jump(c, 0x9a3a75u); return;
}
__attribute__((noinline)) void fn_009a3a75(X86 *RECOMP_CTX c) {
    wr32(0xadbc44u, (uint32_t)(c->r[0]));  /* 009a3a75 MOV dword ptr [0xadbc44],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a3a7a RET */
}
__attribute__((noinline)) void fn_009a3a80(X86 *RECOMP_CTX c) {
    {   /* 009a3a80 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a3a85u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9a3a80u; recomp_jump(c, 0x9a3a85u); return;
}
__attribute__((noinline)) void fn_009a3a85(X86 *RECOMP_CTX c) {
    wr32(0xadbc54u, (uint32_t)(c->r[0]));  /* 009a3a85 MOV dword ptr [0xadbc54],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a3a8a RET */
}
__attribute__((noinline)) void fn_009a3a90(X86 *RECOMP_CTX c) {
    {   /* 009a3a90 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a3a95u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9a3a90u; recomp_jump(c, 0x9a3a95u); return;
}
__attribute__((noinline)) void fn_009a3a95(X86 *RECOMP_CTX c) {
    wr32(0xadbc50u, (uint32_t)(c->r[0]));  /* 009a3a95 MOV dword ptr [0xadbc50],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a3a9a RET */
}
__attribute__((noinline)) void fn_009a3aa0(X86 *RECOMP_CTX c) {
    {   /* 009a3aa0 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a3aa5u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9a3aa0u; recomp_jump(c, 0x9a3aa5u); return;
}
__attribute__((noinline)) void fn_009a3aa5(X86 *RECOMP_CTX c) {
    wr32(0xadbc58u, (uint32_t)(c->r[0]));  /* 009a3aa5 MOV dword ptr [0xadbc58],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a3aaa RET */
}
__attribute__((noinline)) void fn_009a3ab0(X86 *RECOMP_CTX c) {
    {   /* 009a3ab0 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a3ab5u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9a3ab0u; recomp_jump(c, 0x9a3ab5u); return;
}
__attribute__((noinline)) void fn_009a3ab5(X86 *RECOMP_CTX c) {
    wr32(0xadbc4cu, (uint32_t)(c->r[0]));  /* 009a3ab5 MOV dword ptr [0xadbc4c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a3aba RET */
}
__attribute__((noinline)) void fn_009a3ac0(X86 *RECOMP_CTX c) {
    {   /* 009a3ac0 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a3ac5u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9a3ac0u; recomp_jump(c, 0x9a3ac5u); return;
}
__attribute__((noinline)) void fn_009a3ac5(X86 *RECOMP_CTX c) {
    wr32(0xadbc38u, (uint32_t)(c->r[0]));  /* 009a3ac5 MOV dword ptr [0xadbc38],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a3aca RET */
}
__attribute__((noinline)) void fn_009a3ad0(X86 *RECOMP_CTX c) {
    {   /* 009a3ad0 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a3ad5u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9a3ad0u; recomp_jump(c, 0x9a3ad5u); return;
}
__attribute__((noinline)) void fn_009a3ad5(X86 *RECOMP_CTX c) {
    wr32(0xadbc60u, (uint32_t)(c->r[0]));  /* 009a3ad5 MOV dword ptr [0xadbc60],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a3ada RET */
}
__attribute__((noinline)) void fn_009a3ae0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xadbc68u;  /* 009a3ae0 MOV ECX,0xadbc68 */
    c->eip = 0x9a3ae5u; recomp_jump(c, 0x6f0c20u); return;  /* 009a3ae5 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009a3af0(X86 *RECOMP_CTX c) {
    {   /* 009a3af0 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a3af5u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9a3af0u; recomp_jump(c, 0x9a3af5u); return;
}
__attribute__((noinline)) void fn_009a3af5(X86 *RECOMP_CTX c) {
    wr32(0xadbcb4u, (uint32_t)(c->r[0]));  /* 009a3af5 MOV dword ptr [0xadbcb4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a3afa RET */
}
__attribute__((noinline)) void fn_009a3b00(X86 *RECOMP_CTX c) {
    {   /* 009a3b00 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a3b05u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9a3b00u; recomp_jump(c, 0x9a3b05u); return;
}
__attribute__((noinline)) void fn_009a3b05(X86 *RECOMP_CTX c) {
    wr32(0xadbc90u, (uint32_t)(c->r[0]));  /* 009a3b05 MOV dword ptr [0xadbc90],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a3b0a RET */
}
__attribute__((noinline)) void fn_009a3b10(X86 *RECOMP_CTX c) {
    {   /* 009a3b10 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a3b15u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9a3b10u; recomp_jump(c, 0x9a3b15u); return;
}
__attribute__((noinline)) void fn_009a3b15(X86 *RECOMP_CTX c) {
    wr32(0xadbca8u, (uint32_t)(c->r[0]));  /* 009a3b15 MOV dword ptr [0xadbca8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a3b1a RET */
}
__attribute__((noinline)) void fn_009a3b20(X86 *RECOMP_CTX c) {
    {   /* 009a3b20 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a3b25u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9a3b20u; recomp_jump(c, 0x9a3b25u); return;
}
__attribute__((noinline)) void fn_009a3b25(X86 *RECOMP_CTX c) {
    wr32(0xadbce8u, (uint32_t)(c->r[0]));  /* 009a3b25 MOV dword ptr [0xadbce8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a3b2a RET */
}
__attribute__((noinline)) void fn_009a3b30(X86 *RECOMP_CTX c) {
    {   /* 009a3b30 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a3b35u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9a3b30u; recomp_jump(c, 0x9a3b35u); return;
}
__attribute__((noinline)) void fn_009a3b35(X86 *RECOMP_CTX c) {
    wr32(0xadbcc4u, (uint32_t)(c->r[0]));  /* 009a3b35 MOV dword ptr [0xadbcc4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a3b3a RET */
}
__attribute__((noinline)) void fn_009a3b40(X86 *RECOMP_CTX c) {
    {   /* 009a3b40 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a3b45u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9a3b40u; recomp_jump(c, 0x9a3b45u); return;
}
__attribute__((noinline)) void fn_009a3b45(X86 *RECOMP_CTX c) {
    wr32(0xadbc8cu, (uint32_t)(c->r[0]));  /* 009a3b45 MOV dword ptr [0xadbc8c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a3b4a RET */
}
__attribute__((noinline)) void fn_009a3b50(X86 *RECOMP_CTX c) {
    {   /* 009a3b50 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a3b55u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9a3b50u; recomp_jump(c, 0x9a3b55u); return;
}
__attribute__((noinline)) void fn_009a3b55(X86 *RECOMP_CTX c) {
    wr32(0xadbcf4u, (uint32_t)(c->r[0]));  /* 009a3b55 MOV dword ptr [0xadbcf4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a3b5a RET */
}
__attribute__((noinline)) void fn_009a3b60(X86 *RECOMP_CTX c) {
    {   /* 009a3b60 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a3b65u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9a3b60u; recomp_jump(c, 0x9a3b65u); return;
}
__attribute__((noinline)) void fn_009a3b65(X86 *RECOMP_CTX c) {
    wr32(0xadbc98u, (uint32_t)(c->r[0]));  /* 009a3b65 MOV dword ptr [0xadbc98],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a3b6a RET */
}
__attribute__((noinline)) void fn_009a3b70(X86 *RECOMP_CTX c) {
    {   /* 009a3b70 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a3b75u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9a3b70u; recomp_jump(c, 0x9a3b75u); return;
}
__attribute__((noinline)) void fn_009a3b75(X86 *RECOMP_CTX c) {
    wr32(0xadbca0u, (uint32_t)(c->r[0]));  /* 009a3b75 MOV dword ptr [0xadbca0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a3b7a RET */
}
__attribute__((noinline)) void fn_009a3b80(X86 *RECOMP_CTX c) {
    {   /* 009a3b80 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a3b85u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9a3b80u; recomp_jump(c, 0x9a3b85u); return;
}
__attribute__((noinline)) void fn_009a3b85(X86 *RECOMP_CTX c) {
    wr32(0xadbd00u, (uint32_t)(c->r[0]));  /* 009a3b85 MOV dword ptr [0xadbd00],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a3b8a RET */
}
__attribute__((noinline)) void fn_009a3b90(X86 *RECOMP_CTX c) {
    {   /* 009a3b90 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a3b95u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9a3b90u; recomp_jump(c, 0x9a3b95u); return;
}
__attribute__((noinline)) void fn_009a3b95(X86 *RECOMP_CTX c) {
    wr32(0xadbce0u, (uint32_t)(c->r[0]));  /* 009a3b95 MOV dword ptr [0xadbce0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a3b9a RET */
}
__attribute__((noinline)) void fn_009a3ba0(X86 *RECOMP_CTX c) {
    {   /* 009a3ba0 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a3ba5u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9a3ba0u; recomp_jump(c, 0x9a3ba5u); return;
}
__attribute__((noinline)) void fn_009a3ba5(X86 *RECOMP_CTX c) {
    wr32(0xadbc9cu, (uint32_t)(c->r[0]));  /* 009a3ba5 MOV dword ptr [0xadbc9c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a3baa RET */
}
__attribute__((noinline)) void fn_009a3bb0(X86 *RECOMP_CTX c) {
    {   /* 009a3bb0 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a3bb5u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9a3bb0u; recomp_jump(c, 0x9a3bb5u); return;
}
__attribute__((noinline)) void fn_009a3bb5(X86 *RECOMP_CTX c) {
    wr32(0xadbcf0u, (uint32_t)(c->r[0]));  /* 009a3bb5 MOV dword ptr [0xadbcf0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a3bba RET */
}
__attribute__((noinline)) void fn_009a3bc0(X86 *RECOMP_CTX c) {
    {   /* 009a3bc0 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a3bc5u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9a3bc0u; recomp_jump(c, 0x9a3bc5u); return;
}
__attribute__((noinline)) void fn_009a3bc5(X86 *RECOMP_CTX c) {
    wr32(0xadbc94u, (uint32_t)(c->r[0]));  /* 009a3bc5 MOV dword ptr [0xadbc94],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a3bca RET */
}
__attribute__((noinline)) void fn_009a3bd0(X86 *RECOMP_CTX c) {
    {   /* 009a3bd0 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a3bd5u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9a3bd0u; recomp_jump(c, 0x9a3bd5u); return;
}
__attribute__((noinline)) void fn_009a3bd5(X86 *RECOMP_CTX c) {
    wr32(0xadbcb8u, (uint32_t)(c->r[0]));  /* 009a3bd5 MOV dword ptr [0xadbcb8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a3bda RET */
}
__attribute__((noinline)) void fn_009a3be0(X86 *RECOMP_CTX c) {
    {   /* 009a3be0 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a3be5u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9a3be0u; recomp_jump(c, 0x9a3be5u); return;
}
__attribute__((noinline)) void fn_009a3be5(X86 *RECOMP_CTX c) {
    wr32(0xadbcd0u, (uint32_t)(c->r[0]));  /* 009a3be5 MOV dword ptr [0xadbcd0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a3bea RET */
}
__attribute__((noinline)) void fn_009a3bf0(X86 *RECOMP_CTX c) {
    {   /* 009a3bf0 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a3bf5u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9a3bf0u; recomp_jump(c, 0x9a3bf5u); return;
}
__attribute__((noinline)) void fn_009a3bf5(X86 *RECOMP_CTX c) {
    wr32(0xadbcccu, (uint32_t)(c->r[0]));  /* 009a3bf5 MOV dword ptr [0xadbccc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a3bfa RET */
}
__attribute__((noinline)) void fn_009a3c00(X86 *RECOMP_CTX c) {
    {   /* 009a3c00 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a3c05u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9a3c00u; recomp_jump(c, 0x9a3c05u); return;
}
__attribute__((noinline)) void fn_009a3c05(X86 *RECOMP_CTX c) {
    wr32(0xadbcdcu, (uint32_t)(c->r[0]));  /* 009a3c05 MOV dword ptr [0xadbcdc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a3c0a RET */
}
__attribute__((noinline)) void fn_009a3c10(X86 *RECOMP_CTX c) {
    {   /* 009a3c10 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a3c15u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9a3c10u; recomp_jump(c, 0x9a3c15u); return;
}
__attribute__((noinline)) void fn_009a3c15(X86 *RECOMP_CTX c) {
    wr32(0xadbcc8u, (uint32_t)(c->r[0]));  /* 009a3c15 MOV dword ptr [0xadbcc8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a3c1a RET */
}
__attribute__((noinline)) void fn_009a3c20(X86 *RECOMP_CTX c) {
    {   /* 009a3c20 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a3c25u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9a3c20u; recomp_jump(c, 0x9a3c25u); return;
}
__attribute__((noinline)) void fn_009a3c25(X86 *RECOMP_CTX c) {
    wr32(0xadbca4u, (uint32_t)(c->r[0]));  /* 009a3c25 MOV dword ptr [0xadbca4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a3c2a RET */
}
__attribute__((noinline)) void fn_009a3c30(X86 *RECOMP_CTX c) {
    {   /* 009a3c30 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a3c35u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9a3c30u; recomp_jump(c, 0x9a3c35u); return;
}
__attribute__((noinline)) void fn_009a3c35(X86 *RECOMP_CTX c) {
    wr32(0xadbce4u, (uint32_t)(c->r[0]));  /* 009a3c35 MOV dword ptr [0xadbce4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a3c3a RET */
}
__attribute__((noinline)) void fn_009a3c40(X86 *RECOMP_CTX c) {
    c->r[1] = 0xadbcecu;  /* 009a3c40 MOV ECX,0xadbcec */
    c->eip = 0x9a3c45u; recomp_jump(c, 0x6f0c20u); return;  /* 009a3c45 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009a3c50(X86 *RECOMP_CTX c) {
    {   /* 009a3c50 PUSH 0x3f000000 */
        uint32_t v_ = 0x3f000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a3c55 PUSH 0xa100cc */
        uint32_t v_ = 0xa100ccu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadbcd4u;  /* 009a3c5a MOV ECX,0xadbcd4 */
    {   /* 009a3c5f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a3c64u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a3c5fu; recomp_jump(c, 0x9a3c64u); return;
}
__attribute__((noinline)) void fn_009a3c64(X86 *RECOMP_CTX c) {
    {   /* 009a3c64 PUSH 0x9e0b30 */
        uint32_t v_ = 0x9e0b30u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a3c69 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a3c6eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a3c69u; recomp_jump(c, 0x9a3c6eu); return;
}
__attribute__((noinline)) void fn_009a3c6e(X86 *RECOMP_CTX c) {
    {   /* 009a3c6e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a3c6f RET */
}
__attribute__((noinline)) void fn_009a3c70(X86 *RECOMP_CTX c) {
    {   /* 009a3c70 PUSH 0x14 */
        uint32_t v_ = 0x14u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a3c72 PUSH 0xa100e4 */
        uint32_t v_ = 0xa100e4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadbcbcu;  /* 009a3c77 MOV ECX,0xadbcbc */
    {   /* 009a3c7c CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a3c81u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x9a3c7cu; recomp_jump(c, 0x9a3c81u); return;
}
__attribute__((noinline)) void fn_009a3c81(X86 *RECOMP_CTX c) {
    {   /* 009a3c81 PUSH 0x9e0b40 */
        uint32_t v_ = 0x9e0b40u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a3c86 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a3c8bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a3c86u; recomp_jump(c, 0x9a3c8bu); return;
}
__attribute__((noinline)) void fn_009a3c8b(X86 *RECOMP_CTX c) {
    {   /* 009a3c8b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a3c8c RET */
}
__attribute__((noinline)) void fn_009a3c90(X86 *RECOMP_CTX c) {
    {   /* 009a3c90 PUSH 0x40a00000 */
        uint32_t v_ = 0x40a00000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a3c95 PUSH 0xa100f8 */
        uint32_t v_ = 0xa100f8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadbcf8u;  /* 009a3c9a MOV ECX,0xadbcf8 */
    {   /* 009a3c9f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a3ca4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a3c9fu; recomp_jump(c, 0x9a3ca4u); return;
}
__attribute__((noinline)) void fn_009a3ca4(X86 *RECOMP_CTX c) {
    {   /* 009a3ca4 PUSH 0x9e0b50 */
        uint32_t v_ = 0x9e0b50u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a3ca9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a3caeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a3ca9u; recomp_jump(c, 0x9a3caeu); return;
}
__attribute__((noinline)) void fn_009a3cae(X86 *RECOMP_CTX c) {
    {   /* 009a3cae POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a3caf RET */
}
__attribute__((noinline)) void fn_009a3cb0(X86 *RECOMP_CTX c) {
    {   /* 009a3cb0 PUSH 0x40a00000 */
        uint32_t v_ = 0x40a00000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a3cb5 PUSH 0xa10114 */
        uint32_t v_ = 0xa10114u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadbcacu;  /* 009a3cba MOV ECX,0xadbcac */
    {   /* 009a3cbf CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a3cc4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a3cbfu; recomp_jump(c, 0x9a3cc4u); return;
}
__attribute__((noinline)) void fn_009a3cc4(X86 *RECOMP_CTX c) {
    {   /* 009a3cc4 PUSH 0x9e0b60 */
        uint32_t v_ = 0x9e0b60u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a3cc9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a3cceu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a3cc9u; recomp_jump(c, 0x9a3cceu); return;
}
__attribute__((noinline)) void fn_009a3cce(X86 *RECOMP_CTX c) {
    {   /* 009a3cce POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a3ccf RET */
}
__attribute__((noinline)) void fn_009a3cd0(X86 *RECOMP_CTX c) {
    {   /* 009a3cd0 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a3cd5u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9a3cd0u; recomp_jump(c, 0x9a3cd5u); return;
}
__attribute__((noinline)) void fn_009a3cd5(X86 *RECOMP_CTX c) {
    wr32(0xadbd2cu, (uint32_t)(c->r[0]));  /* 009a3cd5 MOV dword ptr [0xadbd2c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a3cda RET */
}
__attribute__((noinline)) void fn_009a3ce0(X86 *RECOMP_CTX c) {
    {   /* 009a3ce0 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a3ce5u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9a3ce0u; recomp_jump(c, 0x9a3ce5u); return;
}
__attribute__((noinline)) void fn_009a3ce5(X86 *RECOMP_CTX c) {
    wr32(0xadbd10u, (uint32_t)(c->r[0]));  /* 009a3ce5 MOV dword ptr [0xadbd10],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a3cea RET */
}
__attribute__((noinline)) void fn_009a3cf0(X86 *RECOMP_CTX c) {
    {   /* 009a3cf0 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a3cf5u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9a3cf0u; recomp_jump(c, 0x9a3cf5u); return;
}
__attribute__((noinline)) void fn_009a3cf5(X86 *RECOMP_CTX c) {
    wr32(0xadbd28u, (uint32_t)(c->r[0]));  /* 009a3cf5 MOV dword ptr [0xadbd28],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a3cfa RET */
}
__attribute__((noinline)) void fn_009a3d00(X86 *RECOMP_CTX c) {
    {   /* 009a3d00 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a3d05u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9a3d00u; recomp_jump(c, 0x9a3d05u); return;
}
__attribute__((noinline)) void fn_009a3d05(X86 *RECOMP_CTX c) {
    wr32(0xadbd58u, (uint32_t)(c->r[0]));  /* 009a3d05 MOV dword ptr [0xadbd58],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a3d0a RET */
}
__attribute__((noinline)) void fn_009a3d10(X86 *RECOMP_CTX c) {
    {   /* 009a3d10 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a3d15u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9a3d10u; recomp_jump(c, 0x9a3d15u); return;
}
__attribute__((noinline)) void fn_009a3d15(X86 *RECOMP_CTX c) {
    wr32(0xadbd34u, (uint32_t)(c->r[0]));  /* 009a3d15 MOV dword ptr [0xadbd34],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a3d1a RET */
}
__attribute__((noinline)) void fn_009a3d20(X86 *RECOMP_CTX c) {
    {   /* 009a3d20 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a3d25u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9a3d20u; recomp_jump(c, 0x9a3d25u); return;
}
__attribute__((noinline)) void fn_009a3d25(X86 *RECOMP_CTX c) {
    wr32(0xadbd0cu, (uint32_t)(c->r[0]));  /* 009a3d25 MOV dword ptr [0xadbd0c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a3d2a RET */
}
__attribute__((noinline)) void fn_009a3d30(X86 *RECOMP_CTX c) {
    {   /* 009a3d30 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a3d35u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9a3d30u; recomp_jump(c, 0x9a3d35u); return;
}
__attribute__((noinline)) void fn_009a3d35(X86 *RECOMP_CTX c) {
    wr32(0xadbd64u, (uint32_t)(c->r[0]));  /* 009a3d35 MOV dword ptr [0xadbd64],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a3d3a RET */
}
__attribute__((noinline)) void fn_009a3d40(X86 *RECOMP_CTX c) {
    {   /* 009a3d40 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a3d45u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9a3d40u; recomp_jump(c, 0x9a3d45u); return;
}
__attribute__((noinline)) void fn_009a3d45(X86 *RECOMP_CTX c) {
    wr32(0xadbd18u, (uint32_t)(c->r[0]));  /* 009a3d45 MOV dword ptr [0xadbd18],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a3d4a RET */
}
__attribute__((noinline)) void fn_009a3d50(X86 *RECOMP_CTX c) {
    {   /* 009a3d50 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a3d55u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9a3d50u; recomp_jump(c, 0x9a3d55u); return;
}
__attribute__((noinline)) void fn_009a3d55(X86 *RECOMP_CTX c) {
    wr32(0xadbd20u, (uint32_t)(c->r[0]));  /* 009a3d55 MOV dword ptr [0xadbd20],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a3d5a RET */
}
__attribute__((noinline)) void fn_009a3d60(X86 *RECOMP_CTX c) {
    {   /* 009a3d60 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a3d65u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9a3d60u; recomp_jump(c, 0x9a3d65u); return;
}
__attribute__((noinline)) void fn_009a3d65(X86 *RECOMP_CTX c) {
    wr32(0xadbd68u, (uint32_t)(c->r[0]));  /* 009a3d65 MOV dword ptr [0xadbd68],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a3d6a RET */
}
__attribute__((noinline)) void fn_009a3d70(X86 *RECOMP_CTX c) {
    {   /* 009a3d70 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a3d75u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9a3d70u; recomp_jump(c, 0x9a3d75u); return;
}
__attribute__((noinline)) void fn_009a3d75(X86 *RECOMP_CTX c) {
    wr32(0xadbd50u, (uint32_t)(c->r[0]));  /* 009a3d75 MOV dword ptr [0xadbd50],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a3d7a RET */
}
__attribute__((noinline)) void fn_009a3d80(X86 *RECOMP_CTX c) {
    {   /* 009a3d80 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a3d85u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9a3d80u; recomp_jump(c, 0x9a3d85u); return;
}
__attribute__((noinline)) void fn_009a3d85(X86 *RECOMP_CTX c) {
    wr32(0xadbd1cu, (uint32_t)(c->r[0]));  /* 009a3d85 MOV dword ptr [0xadbd1c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a3d8a RET */
}
__attribute__((noinline)) void fn_009a3d90(X86 *RECOMP_CTX c) {
    {   /* 009a3d90 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a3d95u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9a3d90u; recomp_jump(c, 0x9a3d95u); return;
}
__attribute__((noinline)) void fn_009a3d95(X86 *RECOMP_CTX c) {
    wr32(0xadbd60u, (uint32_t)(c->r[0]));  /* 009a3d95 MOV dword ptr [0xadbd60],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a3d9a RET */
}
__attribute__((noinline)) void fn_009a3da0(X86 *RECOMP_CTX c) {
    {   /* 009a3da0 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a3da5u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9a3da0u; recomp_jump(c, 0x9a3da5u); return;
}
__attribute__((noinline)) void fn_009a3da5(X86 *RECOMP_CTX c) {
    wr32(0xadbd14u, (uint32_t)(c->r[0]));  /* 009a3da5 MOV dword ptr [0xadbd14],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a3daa RET */
}
__attribute__((noinline)) void fn_009a3db0(X86 *RECOMP_CTX c) {
    {   /* 009a3db0 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a3db5u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9a3db0u; recomp_jump(c, 0x9a3db5u); return;
}
__attribute__((noinline)) void fn_009a3db5(X86 *RECOMP_CTX c) {
    wr32(0xadbd30u, (uint32_t)(c->r[0]));  /* 009a3db5 MOV dword ptr [0xadbd30],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a3dba RET */
}
__attribute__((noinline)) void fn_009a3dc0(X86 *RECOMP_CTX c) {
    {   /* 009a3dc0 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a3dc5u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9a3dc0u; recomp_jump(c, 0x9a3dc5u); return;
}
__attribute__((noinline)) void fn_009a3dc5(X86 *RECOMP_CTX c) {
    wr32(0xadbd40u, (uint32_t)(c->r[0]));  /* 009a3dc5 MOV dword ptr [0xadbd40],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a3dca RET */
}
__attribute__((noinline)) void fn_009a3dd0(X86 *RECOMP_CTX c) {
    {   /* 009a3dd0 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a3dd5u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9a3dd0u; recomp_jump(c, 0x9a3dd5u); return;
}
__attribute__((noinline)) void fn_009a3dd5(X86 *RECOMP_CTX c) {
    wr32(0xadbd3cu, (uint32_t)(c->r[0]));  /* 009a3dd5 MOV dword ptr [0xadbd3c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a3dda RET */
}
__attribute__((noinline)) void fn_009a3de0(X86 *RECOMP_CTX c) {
    {   /* 009a3de0 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a3de5u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9a3de0u; recomp_jump(c, 0x9a3de5u); return;
}
__attribute__((noinline)) void fn_009a3de5(X86 *RECOMP_CTX c) {
    wr32(0xadbd4cu, (uint32_t)(c->r[0]));  /* 009a3de5 MOV dword ptr [0xadbd4c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a3dea RET */
}
__attribute__((noinline)) void fn_009a3df0(X86 *RECOMP_CTX c) {
    {   /* 009a3df0 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a3df5u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9a3df0u; recomp_jump(c, 0x9a3df5u); return;
}
__attribute__((noinline)) void fn_009a3df5(X86 *RECOMP_CTX c) {
    wr32(0xadbd38u, (uint32_t)(c->r[0]));  /* 009a3df5 MOV dword ptr [0xadbd38],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a3dfa RET */
}
__attribute__((noinline)) void fn_009a3e00(X86 *RECOMP_CTX c) {
    {   /* 009a3e00 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a3e05u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9a3e00u; recomp_jump(c, 0x9a3e05u); return;
}
__attribute__((noinline)) void fn_009a3e05(X86 *RECOMP_CTX c) {
    wr32(0xadbd24u, (uint32_t)(c->r[0]));  /* 009a3e05 MOV dword ptr [0xadbd24],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a3e0a RET */
}
__attribute__((noinline)) void fn_009a3e10(X86 *RECOMP_CTX c) {
    {   /* 009a3e10 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a3e15u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9a3e10u; recomp_jump(c, 0x9a3e15u); return;
}
__attribute__((noinline)) void fn_009a3e15(X86 *RECOMP_CTX c) {
    wr32(0xadbd54u, (uint32_t)(c->r[0]));  /* 009a3e15 MOV dword ptr [0xadbd54],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a3e1a RET */
}
__attribute__((noinline)) void fn_009a3e20(X86 *RECOMP_CTX c) {
    c->r[1] = 0xadbd5cu;  /* 009a3e20 MOV ECX,0xadbd5c */
    c->eip = 0x9a3e25u; recomp_jump(c, 0x6f0c20u); return;  /* 009a3e25 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009a3e30(X86 *RECOMP_CTX c) {
    {   /* 009a3e30 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a3e32 PUSH 0xa10300 */
        uint32_t v_ = 0xa10300u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadbd44u;  /* 009a3e37 MOV ECX,0xadbd44 */
    {   /* 009a3e3c CALL 0x4042f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a3e41u);
        recomp_call(c, 0x4042f0u);
    }
    c->eip = 0x9a3e3cu; recomp_jump(c, 0x9a3e41u); return;
}
__attribute__((noinline)) void fn_009a3e41(X86 *RECOMP_CTX c) {
    {   /* 009a3e41 PUSH 0x9e0b70 */
        uint32_t v_ = 0x9e0b70u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a3e46 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a3e4bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a3e46u; recomp_jump(c, 0x9a3e4bu); return;
}
__attribute__((noinline)) void fn_009a3e4b(X86 *RECOMP_CTX c) {
    {   /* 009a3e4b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a3e4c RET */
}
__attribute__((noinline)) void fn_009a3e50(X86 *RECOMP_CTX c) {
    {   /* 009a3e50 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a3e55u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9a3e50u; recomp_jump(c, 0x9a3e55u); return;
}
__attribute__((noinline)) void fn_009a3e55(X86 *RECOMP_CTX c) {
    wr32(0xadbd90u, (uint32_t)(c->r[0]));  /* 009a3e55 MOV dword ptr [0xadbd90],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a3e5a RET */
}
__attribute__((noinline)) void fn_009a3e60(X86 *RECOMP_CTX c) {
    {   /* 009a3e60 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a3e65u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9a3e60u; recomp_jump(c, 0x9a3e65u); return;
}
__attribute__((noinline)) void fn_009a3e65(X86 *RECOMP_CTX c) {
    wr32(0xadbd74u, (uint32_t)(c->r[0]));  /* 009a3e65 MOV dword ptr [0xadbd74],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a3e6a RET */
}
__attribute__((noinline)) void fn_009a3e70(X86 *RECOMP_CTX c) {
    {   /* 009a3e70 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a3e75u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9a3e70u; recomp_jump(c, 0x9a3e75u); return;
}
__attribute__((noinline)) void fn_009a3e75(X86 *RECOMP_CTX c) {
    wr32(0xadbd8cu, (uint32_t)(c->r[0]));  /* 009a3e75 MOV dword ptr [0xadbd8c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a3e7a RET */
}
__attribute__((noinline)) void fn_009a3e80(X86 *RECOMP_CTX c) {
    {   /* 009a3e80 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a3e85u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9a3e80u; recomp_jump(c, 0x9a3e85u); return;
}
__attribute__((noinline)) void fn_009a3e85(X86 *RECOMP_CTX c) {
    wr32(0xadbdbcu, (uint32_t)(c->r[0]));  /* 009a3e85 MOV dword ptr [0xadbdbc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a3e8a RET */
}
__attribute__((noinline)) void fn_009a3e90(X86 *RECOMP_CTX c) {
    {   /* 009a3e90 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a3e95u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9a3e90u; recomp_jump(c, 0x9a3e95u); return;
}
__attribute__((noinline)) void fn_009a3e95(X86 *RECOMP_CTX c) {
    wr32(0xadbd98u, (uint32_t)(c->r[0]));  /* 009a3e95 MOV dword ptr [0xadbd98],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a3e9a RET */
}
__attribute__((noinline)) void fn_009a3ea0(X86 *RECOMP_CTX c) {
    {   /* 009a3ea0 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a3ea5u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9a3ea0u; recomp_jump(c, 0x9a3ea5u); return;
}
__attribute__((noinline)) void fn_009a3ea5(X86 *RECOMP_CTX c) {
    wr32(0xadbd70u, (uint32_t)(c->r[0]));  /* 009a3ea5 MOV dword ptr [0xadbd70],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a3eaa RET */
}
__attribute__((noinline)) void fn_009a3eb0(X86 *RECOMP_CTX c) {
    {   /* 009a3eb0 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a3eb5u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9a3eb0u; recomp_jump(c, 0x9a3eb5u); return;
}
__attribute__((noinline)) void fn_009a3eb5(X86 *RECOMP_CTX c) {
    wr32(0xadbdc8u, (uint32_t)(c->r[0]));  /* 009a3eb5 MOV dword ptr [0xadbdc8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a3eba RET */
}
__attribute__((noinline)) void fn_009a3ec0(X86 *RECOMP_CTX c) {
    {   /* 009a3ec0 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a3ec5u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9a3ec0u; recomp_jump(c, 0x9a3ec5u); return;
}
__attribute__((noinline)) void fn_009a3ec5(X86 *RECOMP_CTX c) {
    wr32(0xadbd7cu, (uint32_t)(c->r[0]));  /* 009a3ec5 MOV dword ptr [0xadbd7c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a3eca RET */
}
__attribute__((noinline)) void fn_009a3ed0(X86 *RECOMP_CTX c) {
    {   /* 009a3ed0 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a3ed5u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9a3ed0u; recomp_jump(c, 0x9a3ed5u); return;
}
__attribute__((noinline)) void fn_009a3ed5(X86 *RECOMP_CTX c) {
    wr32(0xadbd84u, (uint32_t)(c->r[0]));  /* 009a3ed5 MOV dword ptr [0xadbd84],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a3eda RET */
}
__attribute__((noinline)) void fn_009a3ee0(X86 *RECOMP_CTX c) {
    {   /* 009a3ee0 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a3ee5u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9a3ee0u; recomp_jump(c, 0x9a3ee5u); return;
}
__attribute__((noinline)) void fn_009a3ee5(X86 *RECOMP_CTX c) {
    wr32(0xadbdccu, (uint32_t)(c->r[0]));  /* 009a3ee5 MOV dword ptr [0xadbdcc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a3eea RET */
}
__attribute__((noinline)) void fn_009a3ef0(X86 *RECOMP_CTX c) {
    {   /* 009a3ef0 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a3ef5u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9a3ef0u; recomp_jump(c, 0x9a3ef5u); return;
}
__attribute__((noinline)) void fn_009a3ef5(X86 *RECOMP_CTX c) {
    wr32(0xadbdb4u, (uint32_t)(c->r[0]));  /* 009a3ef5 MOV dword ptr [0xadbdb4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a3efa RET */
}
__attribute__((noinline)) void fn_009a3f00(X86 *RECOMP_CTX c) {
    {   /* 009a3f00 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a3f05u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9a3f00u; recomp_jump(c, 0x9a3f05u); return;
}
__attribute__((noinline)) void fn_009a3f05(X86 *RECOMP_CTX c) {
    wr32(0xadbd80u, (uint32_t)(c->r[0]));  /* 009a3f05 MOV dword ptr [0xadbd80],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a3f0a RET */
}
__attribute__((noinline)) void fn_009a3f10(X86 *RECOMP_CTX c) {
    {   /* 009a3f10 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a3f15u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9a3f10u; recomp_jump(c, 0x9a3f15u); return;
}
__attribute__((noinline)) void fn_009a3f15(X86 *RECOMP_CTX c) {
    wr32(0xadbdc4u, (uint32_t)(c->r[0]));  /* 009a3f15 MOV dword ptr [0xadbdc4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a3f1a RET */
}
__attribute__((noinline)) void fn_009a3f20(X86 *RECOMP_CTX c) {
    {   /* 009a3f20 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a3f25u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9a3f20u; recomp_jump(c, 0x9a3f25u); return;
}
__attribute__((noinline)) void fn_009a3f25(X86 *RECOMP_CTX c) {
    wr32(0xadbd78u, (uint32_t)(c->r[0]));  /* 009a3f25 MOV dword ptr [0xadbd78],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a3f2a RET */
}
__attribute__((noinline)) void fn_009a3f30(X86 *RECOMP_CTX c) {
    {   /* 009a3f30 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a3f35u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9a3f30u; recomp_jump(c, 0x9a3f35u); return;
}
__attribute__((noinline)) void fn_009a3f35(X86 *RECOMP_CTX c) {
    wr32(0xadbd94u, (uint32_t)(c->r[0]));  /* 009a3f35 MOV dword ptr [0xadbd94],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a3f3a RET */
}
__attribute__((noinline)) void fn_009a3f40(X86 *RECOMP_CTX c) {
    {   /* 009a3f40 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a3f45u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9a3f40u; recomp_jump(c, 0x9a3f45u); return;
}
__attribute__((noinline)) void fn_009a3f45(X86 *RECOMP_CTX c) {
    wr32(0xadbda4u, (uint32_t)(c->r[0]));  /* 009a3f45 MOV dword ptr [0xadbda4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a3f4a RET */
}
__attribute__((noinline)) void fn_009a3f50(X86 *RECOMP_CTX c) {
    {   /* 009a3f50 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a3f55u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9a3f50u; recomp_jump(c, 0x9a3f55u); return;
}
__attribute__((noinline)) void fn_009a3f55(X86 *RECOMP_CTX c) {
    wr32(0xadbda0u, (uint32_t)(c->r[0]));  /* 009a3f55 MOV dword ptr [0xadbda0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a3f5a RET */
}
__attribute__((noinline)) void fn_009a3f60(X86 *RECOMP_CTX c) {
    {   /* 009a3f60 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a3f65u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9a3f60u; recomp_jump(c, 0x9a3f65u); return;
}
__attribute__((noinline)) void fn_009a3f65(X86 *RECOMP_CTX c) {
    wr32(0xadbdb0u, (uint32_t)(c->r[0]));  /* 009a3f65 MOV dword ptr [0xadbdb0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a3f6a RET */
}
__attribute__((noinline)) void fn_009a3f70(X86 *RECOMP_CTX c) {
    {   /* 009a3f70 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a3f75u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9a3f70u; recomp_jump(c, 0x9a3f75u); return;
}
__attribute__((noinline)) void fn_009a3f75(X86 *RECOMP_CTX c) {
    wr32(0xadbd9cu, (uint32_t)(c->r[0]));  /* 009a3f75 MOV dword ptr [0xadbd9c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a3f7a RET */
}
__attribute__((noinline)) void fn_009a3f80(X86 *RECOMP_CTX c) {
    {   /* 009a3f80 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a3f85u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9a3f80u; recomp_jump(c, 0x9a3f85u); return;
}
__attribute__((noinline)) void fn_009a3f85(X86 *RECOMP_CTX c) {
    wr32(0xadbd88u, (uint32_t)(c->r[0]));  /* 009a3f85 MOV dword ptr [0xadbd88],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a3f8a RET */
}
__attribute__((noinline)) void fn_009a3f90(X86 *RECOMP_CTX c) {
    {   /* 009a3f90 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a3f95u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9a3f90u; recomp_jump(c, 0x9a3f95u); return;
}
__attribute__((noinline)) void fn_009a3f95(X86 *RECOMP_CTX c) {
    wr32(0xadbdb8u, (uint32_t)(c->r[0]));  /* 009a3f95 MOV dword ptr [0xadbdb8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a3f9a RET */
}
__attribute__((noinline)) void fn_009a3fa0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xadbdc0u;  /* 009a3fa0 MOV ECX,0xadbdc0 */
    c->eip = 0x9a3fa5u; recomp_jump(c, 0x6f0c20u); return;  /* 009a3fa5 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009a3fb0(X86 *RECOMP_CTX c) {
    {   /* 009a3fb0 PUSH 0x9e0b80 */
        uint32_t v_ = 0x9e0b80u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a3fb5 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a3fbau);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a3fb5u; recomp_jump(c, 0x9a3fbau); return;
}
__attribute__((noinline)) void fn_009a3fba(X86 *RECOMP_CTX c) {
    {   /* 009a3fba POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a3fbb RET */
}
__attribute__((noinline)) void fn_009a3fc0(X86 *RECOMP_CTX c) {
    {   /* 009a3fc0 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a3fc5u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9a3fc0u; recomp_jump(c, 0x9a3fc5u); return;
}
__attribute__((noinline)) void fn_009a3fc5(X86 *RECOMP_CTX c) {
    wr32(0xadbdf0u, (uint32_t)(c->r[0]));  /* 009a3fc5 MOV dword ptr [0xadbdf0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a3fca RET */
}
__attribute__((noinline)) void fn_009a3fd0(X86 *RECOMP_CTX c) {
    {   /* 009a3fd0 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a3fd5u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9a3fd0u; recomp_jump(c, 0x9a3fd5u); return;
}
__attribute__((noinline)) void fn_009a3fd5(X86 *RECOMP_CTX c) {
    wr32(0xadbdd4u, (uint32_t)(c->r[0]));  /* 009a3fd5 MOV dword ptr [0xadbdd4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a3fda RET */
}
__attribute__((noinline)) void fn_009a3fe0(X86 *RECOMP_CTX c) {
    {   /* 009a3fe0 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a3fe5u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9a3fe0u; recomp_jump(c, 0x9a3fe5u); return;
}
__attribute__((noinline)) void fn_009a3fe5(X86 *RECOMP_CTX c) {
    wr32(0xadbdecu, (uint32_t)(c->r[0]));  /* 009a3fe5 MOV dword ptr [0xadbdec],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a3fea RET */
}
__attribute__((noinline)) void fn_009a3ff0(X86 *RECOMP_CTX c) {
    {   /* 009a3ff0 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a3ff5u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9a3ff0u; recomp_jump(c, 0x9a3ff5u); return;
}
__attribute__((noinline)) void fn_009a3ff5(X86 *RECOMP_CTX c) {
    wr32(0xadbe14u, (uint32_t)(c->r[0]));  /* 009a3ff5 MOV dword ptr [0xadbe14],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a3ffa RET */
}
__attribute__((noinline)) void fn_009a4000(X86 *RECOMP_CTX c) {
    {   /* 009a4000 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a4005u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9a4000u; recomp_jump(c, 0x9a4005u); return;
}
__attribute__((noinline)) void fn_009a4005(X86 *RECOMP_CTX c) {
    wr32(0xadbdf8u, (uint32_t)(c->r[0]));  /* 009a4005 MOV dword ptr [0xadbdf8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a400a RET */
}
__attribute__((noinline)) void fn_009a4010(X86 *RECOMP_CTX c) {
    {   /* 009a4010 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a4015u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9a4010u; recomp_jump(c, 0x9a4015u); return;
}
__attribute__((noinline)) void fn_009a4015(X86 *RECOMP_CTX c) {
    wr32(0xadbdd0u, (uint32_t)(c->r[0]));  /* 009a4015 MOV dword ptr [0xadbdd0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a401a RET */
}
__attribute__((noinline)) void fn_009a4020(X86 *RECOMP_CTX c) {
    {   /* 009a4020 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a4025u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9a4020u; recomp_jump(c, 0x9a4025u); return;
}
__attribute__((noinline)) void fn_009a4025(X86 *RECOMP_CTX c) {
    wr32(0xadbe20u, (uint32_t)(c->r[0]));  /* 009a4025 MOV dword ptr [0xadbe20],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a402a RET */
}
__attribute__((noinline)) void fn_009a4030(X86 *RECOMP_CTX c) {
    {   /* 009a4030 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a4035u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9a4030u; recomp_jump(c, 0x9a4035u); return;
}
__attribute__((noinline)) void fn_009a4035(X86 *RECOMP_CTX c) {
    wr32(0xadbddcu, (uint32_t)(c->r[0]));  /* 009a4035 MOV dword ptr [0xadbddc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a403a RET */
}
__attribute__((noinline)) void fn_009a4040(X86 *RECOMP_CTX c) {
    {   /* 009a4040 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a4045u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9a4040u; recomp_jump(c, 0x9a4045u); return;
}
__attribute__((noinline)) void fn_009a4045(X86 *RECOMP_CTX c) {
    wr32(0xadbde4u, (uint32_t)(c->r[0]));  /* 009a4045 MOV dword ptr [0xadbde4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a404a RET */
}
__attribute__((noinline)) void fn_009a4050(X86 *RECOMP_CTX c) {
    {   /* 009a4050 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a4055u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9a4050u; recomp_jump(c, 0x9a4055u); return;
}
__attribute__((noinline)) void fn_009a4055(X86 *RECOMP_CTX c) {
    wr32(0xadbe24u, (uint32_t)(c->r[0]));  /* 009a4055 MOV dword ptr [0xadbe24],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a405a RET */
}
__attribute__((noinline)) void fn_009a4060(X86 *RECOMP_CTX c) {
    {   /* 009a4060 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a4065u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9a4060u; recomp_jump(c, 0x9a4065u); return;
}
__attribute__((noinline)) void fn_009a4065(X86 *RECOMP_CTX c) {
    wr32(0xadbe0cu, (uint32_t)(c->r[0]));  /* 009a4065 MOV dword ptr [0xadbe0c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a406a RET */
}
__attribute__((noinline)) void fn_009a4070(X86 *RECOMP_CTX c) {
    {   /* 009a4070 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a4075u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9a4070u; recomp_jump(c, 0x9a4075u); return;
}
__attribute__((noinline)) void fn_009a4075(X86 *RECOMP_CTX c) {
    wr32(0xadbde0u, (uint32_t)(c->r[0]));  /* 009a4075 MOV dword ptr [0xadbde0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a407a RET */
}
__attribute__((noinline)) void fn_009a4080(X86 *RECOMP_CTX c) {
    {   /* 009a4080 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a4085u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9a4080u; recomp_jump(c, 0x9a4085u); return;
}
__attribute__((noinline)) void fn_009a4085(X86 *RECOMP_CTX c) {
    wr32(0xadbe1cu, (uint32_t)(c->r[0]));  /* 009a4085 MOV dword ptr [0xadbe1c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a408a RET */
}
__attribute__((noinline)) void fn_009a4090(X86 *RECOMP_CTX c) {
    {   /* 009a4090 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a4095u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9a4090u; recomp_jump(c, 0x9a4095u); return;
}
__attribute__((noinline)) void fn_009a4095(X86 *RECOMP_CTX c) {
    wr32(0xadbdd8u, (uint32_t)(c->r[0]));  /* 009a4095 MOV dword ptr [0xadbdd8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a409a RET */
}
__attribute__((noinline)) void fn_009a40a0(X86 *RECOMP_CTX c) {
    {   /* 009a40a0 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a40a5u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9a40a0u; recomp_jump(c, 0x9a40a5u); return;
}
__attribute__((noinline)) void fn_009a40a5(X86 *RECOMP_CTX c) {
    wr32(0xadbdf4u, (uint32_t)(c->r[0]));  /* 009a40a5 MOV dword ptr [0xadbdf4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a40aa RET */
}
__attribute__((noinline)) void fn_009a40b0(X86 *RECOMP_CTX c) {
    {   /* 009a40b0 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a40b5u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9a40b0u; recomp_jump(c, 0x9a40b5u); return;
}
__attribute__((noinline)) void fn_009a40b5(X86 *RECOMP_CTX c) {
    wr32(0xadbe04u, (uint32_t)(c->r[0]));  /* 009a40b5 MOV dword ptr [0xadbe04],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a40ba RET */
}
__attribute__((noinline)) void fn_009a40c0(X86 *RECOMP_CTX c) {
    {   /* 009a40c0 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a40c5u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9a40c0u; recomp_jump(c, 0x9a40c5u); return;
}
__attribute__((noinline)) void fn_009a40c5(X86 *RECOMP_CTX c) {
    wr32(0xadbe00u, (uint32_t)(c->r[0]));  /* 009a40c5 MOV dword ptr [0xadbe00],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a40ca RET */
}
__attribute__((noinline)) void fn_009a40d0(X86 *RECOMP_CTX c) {
    {   /* 009a40d0 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a40d5u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9a40d0u; recomp_jump(c, 0x9a40d5u); return;
}
__attribute__((noinline)) void fn_009a40d5(X86 *RECOMP_CTX c) {
    wr32(0xadbe08u, (uint32_t)(c->r[0]));  /* 009a40d5 MOV dword ptr [0xadbe08],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a40da RET */
}
__attribute__((noinline)) void fn_009a40e0(X86 *RECOMP_CTX c) {
    {   /* 009a40e0 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a40e5u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9a40e0u; recomp_jump(c, 0x9a40e5u); return;
}
__attribute__((noinline)) void fn_009a40e5(X86 *RECOMP_CTX c) {
    wr32(0xadbdfcu, (uint32_t)(c->r[0]));  /* 009a40e5 MOV dword ptr [0xadbdfc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a40ea RET */
}
__attribute__((noinline)) void fn_009a40f0(X86 *RECOMP_CTX c) {
    {   /* 009a40f0 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a40f5u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9a40f0u; recomp_jump(c, 0x9a40f5u); return;
}
__attribute__((noinline)) void fn_009a40f5(X86 *RECOMP_CTX c) {
    wr32(0xadbde8u, (uint32_t)(c->r[0]));  /* 009a40f5 MOV dword ptr [0xadbde8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a40fa RET */
}
__attribute__((noinline)) void fn_009a4100(X86 *RECOMP_CTX c) {
    {   /* 009a4100 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a4105u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9a4100u; recomp_jump(c, 0x9a4105u); return;
}
__attribute__((noinline)) void fn_009a4105(X86 *RECOMP_CTX c) {
    wr32(0xadbe10u, (uint32_t)(c->r[0]));  /* 009a4105 MOV dword ptr [0xadbe10],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a410a RET */
}
__attribute__((noinline)) void fn_009a4110(X86 *RECOMP_CTX c) {
    c->r[1] = 0xadbe18u;  /* 009a4110 MOV ECX,0xadbe18 */
    c->eip = 0x9a4115u; recomp_jump(c, 0x6f0c20u); return;  /* 009a4115 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009a4120(X86 *RECOMP_CTX c) {
    {   /* 009a4120 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a4125u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9a4120u; recomp_jump(c, 0x9a4125u); return;
}
__attribute__((noinline)) void fn_009a4125(X86 *RECOMP_CTX c) {
    wr32(0xadbf70u, (uint32_t)(c->r[0]));  /* 009a4125 MOV dword ptr [0xadbf70],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a412a RET */
}
__attribute__((noinline)) void fn_009a4130(X86 *RECOMP_CTX c) {
    {   /* 009a4130 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a4135u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9a4130u; recomp_jump(c, 0x9a4135u); return;
}
__attribute__((noinline)) void fn_009a4135(X86 *RECOMP_CTX c) {
    wr32(0xadbe34u, (uint32_t)(c->r[0]));  /* 009a4135 MOV dword ptr [0xadbe34],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a413a RET */
}
__attribute__((noinline)) void fn_009a4140(X86 *RECOMP_CTX c) {
    {   /* 009a4140 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a4145u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9a4140u; recomp_jump(c, 0x9a4145u); return;
}
__attribute__((noinline)) void fn_009a4145(X86 *RECOMP_CTX c) {
    wr32(0xadbe6cu, (uint32_t)(c->r[0]));  /* 009a4145 MOV dword ptr [0xadbe6c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a414a RET */
}
__attribute__((noinline)) void fn_009a4150(X86 *RECOMP_CTX c) {
    {   /* 009a4150 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a4155u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9a4150u; recomp_jump(c, 0x9a4155u); return;
}
__attribute__((noinline)) void fn_009a4155(X86 *RECOMP_CTX c) {
    wr32(0xadc02cu, (uint32_t)(c->r[0]));  /* 009a4155 MOV dword ptr [0xadc02c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a415a RET */
}
__attribute__((noinline)) void fn_009a4160(X86 *RECOMP_CTX c) {
    {   /* 009a4160 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a4165u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9a4160u; recomp_jump(c, 0x9a4165u); return;
}
__attribute__((noinline)) void fn_009a4165(X86 *RECOMP_CTX c) {
    wr32(0xadbf98u, (uint32_t)(c->r[0]));  /* 009a4165 MOV dword ptr [0xadbf98],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a416a RET */
}
__attribute__((noinline)) void fn_009a4170(X86 *RECOMP_CTX c) {
    {   /* 009a4170 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a4175u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9a4170u; recomp_jump(c, 0x9a4175u); return;
}
__attribute__((noinline)) void fn_009a4175(X86 *RECOMP_CTX c) {
    wr32(0xadbe30u, (uint32_t)(c->r[0]));  /* 009a4175 MOV dword ptr [0xadbe30],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a417a RET */
}
__attribute__((noinline)) void fn_009a4180(X86 *RECOMP_CTX c) {
    {   /* 009a4180 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a4185u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9a4180u; recomp_jump(c, 0x9a4185u); return;
}
__attribute__((noinline)) void fn_009a4185(X86 *RECOMP_CTX c) {
    wr32(0xadc040u, (uint32_t)(c->r[0]));  /* 009a4185 MOV dword ptr [0xadc040],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a418a RET */
}
__attribute__((noinline)) void fn_009a4190(X86 *RECOMP_CTX c) {
    {   /* 009a4190 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a4195u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9a4190u; recomp_jump(c, 0x9a4195u); return;
}
__attribute__((noinline)) void fn_009a4195(X86 *RECOMP_CTX c) {
    wr32(0xadbe54u, (uint32_t)(c->r[0]));  /* 009a4195 MOV dword ptr [0xadbe54],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a419a RET */
}
__attribute__((noinline)) void fn_009a41a0(X86 *RECOMP_CTX c) {
    {   /* 009a41a0 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a41a5u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9a41a0u; recomp_jump(c, 0x9a41a5u); return;
}
__attribute__((noinline)) void fn_009a41a5(X86 *RECOMP_CTX c) {
    wr32(0xadbe5cu, (uint32_t)(c->r[0]));  /* 009a41a5 MOV dword ptr [0xadbe5c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a41aa RET */
}
__attribute__((noinline)) void fn_009a41b0(X86 *RECOMP_CTX c) {
    {   /* 009a41b0 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a41b5u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9a41b0u; recomp_jump(c, 0x9a41b5u); return;
}
__attribute__((noinline)) void fn_009a41b5(X86 *RECOMP_CTX c) {
    wr32(0xadc04cu, (uint32_t)(c->r[0]));  /* 009a41b5 MOV dword ptr [0xadc04c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a41ba RET */
}
__attribute__((noinline)) void fn_009a41c0(X86 *RECOMP_CTX c) {
    {   /* 009a41c0 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a41c5u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9a41c0u; recomp_jump(c, 0x9a41c5u); return;
}
__attribute__((noinline)) void fn_009a41c5(X86 *RECOMP_CTX c) {
    wr32(0xadc004u, (uint32_t)(c->r[0]));  /* 009a41c5 MOV dword ptr [0xadc004],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a41ca RET */
}
__attribute__((noinline)) void fn_009a41d0(X86 *RECOMP_CTX c) {
    {   /* 009a41d0 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a41d5u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9a41d0u; recomp_jump(c, 0x9a41d5u); return;
}
__attribute__((noinline)) void fn_009a41d5(X86 *RECOMP_CTX c) {
    wr32(0xadbe58u, (uint32_t)(c->r[0]));  /* 009a41d5 MOV dword ptr [0xadbe58],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a41da RET */
}
__attribute__((noinline)) void fn_009a41e0(X86 *RECOMP_CTX c) {
    {   /* 009a41e0 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a41e5u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9a41e0u; recomp_jump(c, 0x9a41e5u); return;
}
__attribute__((noinline)) void fn_009a41e5(X86 *RECOMP_CTX c) {
    wr32(0xadc034u, (uint32_t)(c->r[0]));  /* 009a41e5 MOV dword ptr [0xadc034],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a41ea RET */
}
__attribute__((noinline)) void fn_009a41f0(X86 *RECOMP_CTX c) {
    {   /* 009a41f0 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a41f5u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9a41f0u; recomp_jump(c, 0x9a41f5u); return;
}
__attribute__((noinline)) void fn_009a41f5(X86 *RECOMP_CTX c) {
    wr32(0xadbe38u, (uint32_t)(c->r[0]));  /* 009a41f5 MOV dword ptr [0xadbe38],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a41fa RET */
}
__attribute__((noinline)) void fn_009a4200(X86 *RECOMP_CTX c) {
    {   /* 009a4200 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a4205u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9a4200u; recomp_jump(c, 0x9a4205u); return;
}
__attribute__((noinline)) void fn_009a4205(X86 *RECOMP_CTX c) {
    wr32(0xadbf94u, (uint32_t)(c->r[0]));  /* 009a4205 MOV dword ptr [0xadbf94],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a420a RET */
}
__attribute__((noinline)) void fn_009a4210(X86 *RECOMP_CTX c) {
    {   /* 009a4210 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a4215u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9a4210u; recomp_jump(c, 0x9a4215u); return;
}
__attribute__((noinline)) void fn_009a4215(X86 *RECOMP_CTX c) {
    wr32(0xadbfa4u, (uint32_t)(c->r[0]));  /* 009a4215 MOV dword ptr [0xadbfa4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a421a RET */
}
__attribute__((noinline)) void fn_009a4220(X86 *RECOMP_CTX c) {
    {   /* 009a4220 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a4225u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9a4220u; recomp_jump(c, 0x9a4225u); return;
}
__attribute__((noinline)) void fn_009a4225(X86 *RECOMP_CTX c) {
    wr32(0xadbfa0u, (uint32_t)(c->r[0]));  /* 009a4225 MOV dword ptr [0xadbfa0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a422a RET */
}
__attribute__((noinline)) void fn_009a4230(X86 *RECOMP_CTX c) {
    {   /* 009a4230 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a4235u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9a4230u; recomp_jump(c, 0x9a4235u); return;
}
__attribute__((noinline)) void fn_009a4235(X86 *RECOMP_CTX c) {
    wr32(0xadc000u, (uint32_t)(c->r[0]));  /* 009a4235 MOV dword ptr [0xadc000],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a423a RET */
}
__attribute__((noinline)) void fn_009a4240(X86 *RECOMP_CTX c) {
    {   /* 009a4240 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a4245u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9a4240u; recomp_jump(c, 0x9a4245u); return;
}
__attribute__((noinline)) void fn_009a4245(X86 *RECOMP_CTX c) {
    wr32(0xadbf9cu, (uint32_t)(c->r[0]));  /* 009a4245 MOV dword ptr [0xadbf9c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a424a RET */
}
__attribute__((noinline)) void fn_009a4250(X86 *RECOMP_CTX c) {
    {   /* 009a4250 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a4255u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9a4250u; recomp_jump(c, 0x9a4255u); return;
}
__attribute__((noinline)) void fn_009a4255(X86 *RECOMP_CTX c) {
    wr32(0xadbe60u, (uint32_t)(c->r[0]));  /* 009a4255 MOV dword ptr [0xadbe60],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a425a RET */
}
__attribute__((noinline)) void fn_009a4260(X86 *RECOMP_CTX c) {
    {   /* 009a4260 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a4265u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9a4260u; recomp_jump(c, 0x9a4265u); return;
}
__attribute__((noinline)) void fn_009a4265(X86 *RECOMP_CTX c) {
    wr32(0xadc008u, (uint32_t)(c->r[0]));  /* 009a4265 MOV dword ptr [0xadc008],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a426a RET */
}
__attribute__((noinline)) void fn_009a4270(X86 *RECOMP_CTX c) {
    c->r[1] = 0xadc031u;  /* 009a4270 MOV ECX,0xadc031 */
    c->eip = 0x9a4275u; recomp_jump(c, 0x6f0c20u); return;  /* 009a4275 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009a4280(X86 *RECOMP_CTX c) {
    c->r[1] = 0xadc030u;  /* 009a4280 MOV ECX,0xadc030 */
    c->eip = 0x9a4285u; recomp_jump(c, 0x6a24c0u); return;  /* 009a4285 JMP 0x6a24c0 */
}
__attribute__((noinline)) void fn_009a4290(X86 *RECOMP_CTX c) {
    {   /* 009a4290 PUSH 0xa10b48 */
        uint32_t v_ = 0xa10b48u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a4295 PUSH 0xa10b30 */
        uint32_t v_ = 0xa10b30u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadbe78u;  /* 009a429a MOV ECX,0xadbe78 */
    {   /* 009a429f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a42a4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9a429fu; recomp_jump(c, 0x9a42a4u); return;
}
__attribute__((noinline)) void fn_009a42a4(X86 *RECOMP_CTX c) {
    {   /* 009a42a4 PUSH 0x9e0c20 */
        uint32_t v_ = 0x9e0c20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a42a9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a42aeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a42a9u; recomp_jump(c, 0x9a42aeu); return;
}
__attribute__((noinline)) void fn_009a42ae(X86 *RECOMP_CTX c) {
    {   /* 009a42ae POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a42af RET */
}
__attribute__((noinline)) void fn_009a42b0(X86 *RECOMP_CTX c) {
    {   /* 009a42b0 PUSH 0xa10b80 */
        uint32_t v_ = 0xa10b80u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a42b5 PUSH 0xa10b68 */
        uint32_t v_ = 0xa10b68u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadbe3cu;  /* 009a42ba MOV ECX,0xadbe3c */
    {   /* 009a42bf CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a42c4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9a42bfu; recomp_jump(c, 0x9a42c4u); return;
}
__attribute__((noinline)) void fn_009a42c4(X86 *RECOMP_CTX c) {
    {   /* 009a42c4 PUSH 0x9e0c30 */
        uint32_t v_ = 0x9e0c30u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a42c9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a42ceu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a42c9u; recomp_jump(c, 0x9a42ceu); return;
}
__attribute__((noinline)) void fn_009a42ce(X86 *RECOMP_CTX c) {
    {   /* 009a42ce POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a42cf RET */
}
__attribute__((noinline)) void fn_009a42d0(X86 *RECOMP_CTX c) {
    {   /* 009a42d0 PUSH 0xa10bb4 */
        uint32_t v_ = 0xa10bb4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a42d5 PUSH 0xa10ba0 */
        uint32_t v_ = 0xa10ba0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadbfa8u;  /* 009a42da MOV ECX,0xadbfa8 */
    {   /* 009a42df CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a42e4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9a42dfu; recomp_jump(c, 0x9a42e4u); return;
}
__attribute__((noinline)) void fn_009a42e4(X86 *RECOMP_CTX c) {
    {   /* 009a42e4 PUSH 0x9e0c40 */
        uint32_t v_ = 0x9e0c40u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a42e9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a42eeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a42e9u; recomp_jump(c, 0x9a42eeu); return;
}
__attribute__((noinline)) void fn_009a42ee(X86 *RECOMP_CTX c) {
    {   /* 009a42ee POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a42ef RET */
}
__attribute__((noinline)) void fn_009a42f0(X86 *RECOMP_CTX c) {
    {   /* 009a42f0 PUSH 0xa10be4 */
        uint32_t v_ = 0xa10be4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a42f5 PUSH 0xa10bd0 */
        uint32_t v_ = 0xa10bd0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadbe64u;  /* 009a42fa MOV ECX,0xadbe64 */
    {   /* 009a42ff CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a4304u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9a42ffu; recomp_jump(c, 0x9a4304u); return;
}
__attribute__((noinline)) void fn_009a4304(X86 *RECOMP_CTX c) {
    {   /* 009a4304 PUSH 0x9e0c50 */
        uint32_t v_ = 0x9e0c50u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a4309 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a430eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a4309u; recomp_jump(c, 0x9a430eu); return;
}
__attribute__((noinline)) void fn_009a430e(X86 *RECOMP_CTX c) {
    {   /* 009a430e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a430f RET */
}
__attribute__((noinline)) void fn_009a4310(X86 *RECOMP_CTX c) {
    {   /* 009a4310 PUSH 0xa10c1c */
        uint32_t v_ = 0xa10c1cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a4315 PUSH 0xa10c00 */
        uint32_t v_ = 0xa10c00u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadbfc0u;  /* 009a431a MOV ECX,0xadbfc0 */
    {   /* 009a431f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a4324u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9a431fu; recomp_jump(c, 0x9a4324u); return;
}
__attribute__((noinline)) void fn_009a4324(X86 *RECOMP_CTX c) {
    {   /* 009a4324 PUSH 0x9e0c60 */
        uint32_t v_ = 0x9e0c60u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a4329 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a432eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a4329u; recomp_jump(c, 0x9a432eu); return;
}
__attribute__((noinline)) void fn_009a432e(X86 *RECOMP_CTX c) {
    {   /* 009a432e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a432f RET */
}
__attribute__((noinline)) void fn_009a4330(X86 *RECOMP_CTX c) {
    {   /* 009a4330 PUSH 0xa10c60 */
        uint32_t v_ = 0xa10c60u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a4335 PUSH 0xa10c44 */
        uint32_t v_ = 0xa10c44u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadc044u;  /* 009a433a MOV ECX,0xadc044 */
    {   /* 009a433f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a4344u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9a433fu; recomp_jump(c, 0x9a4344u); return;
}
__attribute__((noinline)) void fn_009a4344(X86 *RECOMP_CTX c) {
    {   /* 009a4344 PUSH 0x9e0c70 */
        uint32_t v_ = 0x9e0c70u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a4349 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a434eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a4349u; recomp_jump(c, 0x9a434eu); return;
}
__attribute__((noinline)) void fn_009a434e(X86 *RECOMP_CTX c) {
    {   /* 009a434e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a434f RET */
}
__attribute__((noinline)) void fn_009a4350(X86 *RECOMP_CTX c) {
    {   /* 009a4350 PUSH 0xa10ca0 */
        uint32_t v_ = 0xa10ca0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a4355 PUSH 0xa10c88 */
        uint32_t v_ = 0xa10c88u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadbfb8u;  /* 009a435a MOV ECX,0xadbfb8 */
    {   /* 009a435f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a4364u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9a435fu; recomp_jump(c, 0x9a4364u); return;
}
__attribute__((noinline)) void fn_009a4364(X86 *RECOMP_CTX c) {
    {   /* 009a4364 PUSH 0x9e0c80 */
        uint32_t v_ = 0x9e0c80u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a4369 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a436eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a4369u; recomp_jump(c, 0x9a436eu); return;
}
__attribute__((noinline)) void fn_009a436e(X86 *RECOMP_CTX c) {
    {   /* 009a436e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a436f RET */
}
__attribute__((noinline)) void fn_009a4370(X86 *RECOMP_CTX c) {
    {   /* 009a4370 PUSH 0xa10cd8 */
        uint32_t v_ = 0xa10cd8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a4375 PUSH 0xa10cc0 */
        uint32_t v_ = 0xa10cc0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadc00cu;  /* 009a437a MOV ECX,0xadc00c */
    {   /* 009a437f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a4384u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9a437fu; recomp_jump(c, 0x9a4384u); return;
}
__attribute__((noinline)) void fn_009a4384(X86 *RECOMP_CTX c) {
    {   /* 009a4384 PUSH 0x9e0c90 */
        uint32_t v_ = 0x9e0c90u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a4389 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a438eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a4389u; recomp_jump(c, 0x9a438eu); return;
}
__attribute__((noinline)) void fn_009a438e(X86 *RECOMP_CTX c) {
    {   /* 009a438e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a438f RET */
}
__attribute__((noinline)) void fn_009a4390(X86 *RECOMP_CTX c) {
    {   /* 009a4390 PUSH 0xa10d0c */
        uint32_t v_ = 0xa10d0cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a4395 PUSH 0xa10cf8 */
        uint32_t v_ = 0xa10cf8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadbfb0u;  /* 009a439a MOV ECX,0xadbfb0 */
    {   /* 009a439f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a43a4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9a439fu; recomp_jump(c, 0x9a43a4u); return;
}
__attribute__((noinline)) void fn_009a43a4(X86 *RECOMP_CTX c) {
    {   /* 009a43a4 PUSH 0x9e0ca0 */
        uint32_t v_ = 0x9e0ca0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a43a9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a43aeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a43a9u; recomp_jump(c, 0x9a43aeu); return;
}
__attribute__((noinline)) void fn_009a43ae(X86 *RECOMP_CTX c) {
    {   /* 009a43ae POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a43af RET */
}
__attribute__((noinline)) void fn_009a43b0(X86 *RECOMP_CTX c) {
    {   /* 009a43b0 PUSH 0xa10d48 */
        uint32_t v_ = 0xa10d48u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a43b5 PUSH 0xa10d34 */
        uint32_t v_ = 0xa10d34u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadbe70u;  /* 009a43ba MOV ECX,0xadbe70 */
    {   /* 009a43bf CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a43c4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9a43bfu; recomp_jump(c, 0x9a43c4u); return;
}
__attribute__((noinline)) void fn_009a43c4(X86 *RECOMP_CTX c) {
    {   /* 009a43c4 PUSH 0x9e0cb0 */
        uint32_t v_ = 0x9e0cb0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a43c9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a43ceu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a43c9u; recomp_jump(c, 0x9a43ceu); return;
}
__attribute__((noinline)) void fn_009a43ce(X86 *RECOMP_CTX c) {
    {   /* 009a43ce POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a43cf RET */
}
__attribute__((noinline)) void fn_009a43d0(X86 *RECOMP_CTX c) {
    {   /* 009a43d0 PUSH 0xa10d90 */
        uint32_t v_ = 0xa10d90u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a43d5 PUSH 0xa10d70 */
        uint32_t v_ = 0xa10d70u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadc038u;  /* 009a43da MOV ECX,0xadc038 */
    {   /* 009a43df CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a43e4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9a43dfu; recomp_jump(c, 0x9a43e4u); return;
}
__attribute__((noinline)) void fn_009a43e4(X86 *RECOMP_CTX c) {
    {   /* 009a43e4 PUSH 0x9e0cc0 */
        uint32_t v_ = 0x9e0cc0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a43e9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a43eeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a43e9u; recomp_jump(c, 0x9a43eeu); return;
}
__attribute__((noinline)) void fn_009a43ee(X86 *RECOMP_CTX c) {
    {   /* 009a43ee POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a43ef RET */
}
__attribute__((noinline)) void fn_009a43f0(X86 *RECOMP_CTX c) {
    {   /* 009a43f0 PUSH 0xa10ddc */
        uint32_t v_ = 0xa10ddcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a43f5 PUSH 0xa10db8 */
        uint32_t v_ = 0xa10db8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadbf74u;  /* 009a43fa MOV ECX,0xadbf74 */
    {   /* 009a43ff CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a4404u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9a43ffu; recomp_jump(c, 0x9a4404u); return;
}
__attribute__((noinline)) void fn_009a4404(X86 *RECOMP_CTX c) {
    {   /* 009a4404 PUSH 0x9e0cd0 */
        uint32_t v_ = 0x9e0cd0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a4409 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a440eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a4409u; recomp_jump(c, 0x9a440eu); return;
}
__attribute__((noinline)) void fn_009a440e(X86 *RECOMP_CTX c) {
    {   /* 009a440e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a440f RET */
}
__attribute__((noinline)) void fn_009a4410(X86 *RECOMP_CTX c) {
    {   /* 009a4410 PUSH 0xa10e20 */
        uint32_t v_ = 0xa10e20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a4415 PUSH 0xa10e08 */
        uint32_t v_ = 0xa10e08u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadbfc8u;  /* 009a441a MOV ECX,0xadbfc8 */
    {   /* 009a441f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a4424u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9a441fu; recomp_jump(c, 0x9a4424u); return;
}
__attribute__((noinline)) void fn_009a4424(X86 *RECOMP_CTX c) {
    {   /* 009a4424 PUSH 0x9e0ce0 */
        uint32_t v_ = 0x9e0ce0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a4429 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a442eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a4429u; recomp_jump(c, 0x9a442eu); return;
}
__attribute__((noinline)) void fn_009a442e(X86 *RECOMP_CTX c) {
    {   /* 009a442e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a442f RET */
}
__attribute__((noinline)) void fn_009a4430(X86 *RECOMP_CTX c) {
    {   /* 009a4430 PUSH 0x3f000000 */
        uint32_t v_ = 0x3f000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a4435 PUSH 0xa10e3c */
        uint32_t v_ = 0xa10e3cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadbe4cu;  /* 009a443a MOV ECX,0xadbe4c */
    {   /* 009a443f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a4444u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a443fu; recomp_jump(c, 0x9a4444u); return;
}
__attribute__((noinline)) void fn_009a4444(X86 *RECOMP_CTX c) {
    {   /* 009a4444 PUSH 0x9e0cf0 */
        uint32_t v_ = 0x9e0cf0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a4449 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a444eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a4449u; recomp_jump(c, 0x9a444eu); return;
}
__attribute__((noinline)) void fn_009a444e(X86 *RECOMP_CTX c) {
    {   /* 009a444e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a444f RET */
}
__attribute__((noinline)) void fn_009a4450(X86 *RECOMP_CTX c) {
    {   /* 009a4450 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a4452 PUSH 0xa10e54 */
        uint32_t v_ = 0xa10e54u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadbe44u;  /* 009a4457 MOV ECX,0xadbe44 */
    {   /* 009a445c CALL 0x4042f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a4461u);
        recomp_call(c, 0x4042f0u);
    }
    c->eip = 0x9a445cu; recomp_jump(c, 0x9a4461u); return;
}
__attribute__((noinline)) void fn_009a4461(X86 *RECOMP_CTX c) {
    {   /* 009a4461 PUSH 0x9e0d00 */
        uint32_t v_ = 0x9e0d00u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a4466 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a446bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a4466u; recomp_jump(c, 0x9a446bu); return;
}
__attribute__((noinline)) void fn_009a446b(X86 *RECOMP_CTX c) {
    {   /* 009a446b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a446c RET */
}
__attribute__((noinline)) void fn_009a4470(X86 *RECOMP_CTX c) {
    {   /* 009a4470 PUSH 0x4674a0 */
        uint32_t v_ = 0x4674a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a4475 PUSH 0x467440 */
        uint32_t v_ = 0x467440u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a447a PUSH 0xa */
        uint32_t v_ = 0xau;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a447c PUSH 0x18 */
        uint32_t v_ = 0x18u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a447e PUSH 0xadbe80 */
        uint32_t v_ = 0xadbe80u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a4483 CALL 0x962f5b */
        c->r[4] -= 4; wr32(c->r[4], 0x9a4488u);
        recomp_call(c, 0x962f5bu);
    }
    c->eip = 0x9a4483u; recomp_jump(c, 0x9a4488u); return;
}
__attribute__((noinline)) void fn_009a4488(X86 *RECOMP_CTX c) {
    {   /* 009a4488 PUSH 0x9e0bb0 */
        uint32_t v_ = 0x9e0bb0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a448d CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a4492u);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a448du; recomp_jump(c, 0x9a4492u); return;
}
__attribute__((noinline)) void fn_009a4492(X86 *RECOMP_CTX c) {
    {   /* 009a4492 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a4493 RET */
}
__attribute__((noinline)) void fn_009a44a0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xadc050u;  /* 009a44a0 MOV ECX,0xadc050 */
    {   /* 009a44a5 CALL 0x467440 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a44aau);
        recomp_call(c, 0x467440u);
    }
    c->eip = 0x9a44a5u; recomp_jump(c, 0x9a44aau); return;
}
__attribute__((noinline)) void fn_009a44aa(X86 *RECOMP_CTX c) {
    {   /* 009a44aa PUSH 0x9e0bd0 */
        uint32_t v_ = 0x9e0bd0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a44af CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a44b4u);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a44afu; recomp_jump(c, 0x9a44b4u); return;
}
__attribute__((noinline)) void fn_009a44b4(X86 *RECOMP_CTX c) {
    {   /* 009a44b4 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a44b5 RET */
}
__attribute__((noinline)) void fn_009a44c0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xadc014u;  /* 009a44c0 MOV ECX,0xadc014 */
    {   /* 009a44c5 CALL 0x467440 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a44cau);
        recomp_call(c, 0x467440u);
    }
    c->eip = 0x9a44c5u; recomp_jump(c, 0x9a44cau); return;
}
__attribute__((noinline)) void fn_009a44ca(X86 *RECOMP_CTX c) {
    {   /* 009a44ca PUSH 0x9e0be0 */
        uint32_t v_ = 0x9e0be0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a44cf CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a44d4u);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a44cfu; recomp_jump(c, 0x9a44d4u); return;
}
__attribute__((noinline)) void fn_009a44d4(X86 *RECOMP_CTX c) {
    {   /* 009a44d4 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a44d5 RET */
}
__attribute__((noinline)) void fn_009a44e0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xadbfd0u;  /* 009a44e0 MOV ECX,0xadbfd0 */
    {   /* 009a44e5 CALL 0x467440 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a44eau);
        recomp_call(c, 0x467440u);
    }
    c->eip = 0x9a44e5u; recomp_jump(c, 0x9a44eau); return;
}
__attribute__((noinline)) void fn_009a44ea(X86 *RECOMP_CTX c) {
    {   /* 009a44ea PUSH 0x9e0bf0 */
        uint32_t v_ = 0x9e0bf0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a44ef CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a44f4u);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a44efu; recomp_jump(c, 0x9a44f4u); return;
}
__attribute__((noinline)) void fn_009a44f4(X86 *RECOMP_CTX c) {
    {   /* 009a44f4 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a44f5 RET */
}
__attribute__((noinline)) void fn_009a4500(X86 *RECOMP_CTX c) {
    c->r[1] = 0xadbf7cu;  /* 009a4500 MOV ECX,0xadbf7c */
    {   /* 009a4505 CALL 0x467440 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a450au);
        recomp_call(c, 0x467440u);
    }
    c->eip = 0x9a4505u; recomp_jump(c, 0x9a450au); return;
}
__attribute__((noinline)) void fn_009a450a(X86 *RECOMP_CTX c) {
    {   /* 009a450a PUSH 0x9e0c00 */
        uint32_t v_ = 0x9e0c00u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a450f CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a4514u);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a450fu; recomp_jump(c, 0x9a4514u); return;
}
__attribute__((noinline)) void fn_009a4514(X86 *RECOMP_CTX c) {
    {   /* 009a4514 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a4515 RET */
}
__attribute__((noinline)) void fn_009a4520(X86 *RECOMP_CTX c) {
    c->r[1] = 0xadbfe8u;  /* 009a4520 MOV ECX,0xadbfe8 */
    {   /* 009a4525 CALL 0x467440 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a452au);
        recomp_call(c, 0x467440u);
    }
    c->eip = 0x9a4525u; recomp_jump(c, 0x9a452au); return;
}
__attribute__((noinline)) void fn_009a452a(X86 *RECOMP_CTX c) {
    {   /* 009a452a PUSH 0x9e0c10 */
        uint32_t v_ = 0x9e0c10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a452f CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a4534u);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a452fu; recomp_jump(c, 0x9a4534u); return;
}
__attribute__((noinline)) void fn_009a4534(X86 *RECOMP_CTX c) {
    {   /* 009a4534 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a4535 RET */
}
__attribute__((noinline)) void fn_009a4540(X86 *RECOMP_CTX c) {
    {   /* 009a4540 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a4545u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9a4540u; recomp_jump(c, 0x9a4545u); return;
}
__attribute__((noinline)) void fn_009a4545(X86 *RECOMP_CTX c) {
    wr32(0xadc090u, (uint32_t)(c->r[0]));  /* 009a4545 MOV dword ptr [0xadc090],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a454a RET */
}
__attribute__((noinline)) void fn_009a4550(X86 *RECOMP_CTX c) {
    {   /* 009a4550 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a4555u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9a4550u; recomp_jump(c, 0x9a4555u); return;
}
__attribute__((noinline)) void fn_009a4555(X86 *RECOMP_CTX c) {
    wr32(0xadc074u, (uint32_t)(c->r[0]));  /* 009a4555 MOV dword ptr [0xadc074],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a455a RET */
}
__attribute__((noinline)) void fn_009a4560(X86 *RECOMP_CTX c) {
    {   /* 009a4560 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a4565u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9a4560u; recomp_jump(c, 0x9a4565u); return;
}
__attribute__((noinline)) void fn_009a4565(X86 *RECOMP_CTX c) {
    wr32(0xadc08cu, (uint32_t)(c->r[0]));  /* 009a4565 MOV dword ptr [0xadc08c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a456a RET */
}
__attribute__((noinline)) void fn_009a4570(X86 *RECOMP_CTX c) {
    {   /* 009a4570 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a4575u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9a4570u; recomp_jump(c, 0x9a4575u); return;
}
__attribute__((noinline)) void fn_009a4575(X86 *RECOMP_CTX c) {
    wr32(0xadc0ccu, (uint32_t)(c->r[0]));  /* 009a4575 MOV dword ptr [0xadc0cc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a457a RET */
}
__attribute__((noinline)) void fn_009a4580(X86 *RECOMP_CTX c) {
    {   /* 009a4580 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a4585u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9a4580u; recomp_jump(c, 0x9a4585u); return;
}
__attribute__((noinline)) void fn_009a4585(X86 *RECOMP_CTX c) {
    wr32(0xadc0a8u, (uint32_t)(c->r[0]));  /* 009a4585 MOV dword ptr [0xadc0a8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a458a RET */
}
__attribute__((noinline)) void fn_009a4590(X86 *RECOMP_CTX c) {
    {   /* 009a4590 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a4595u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9a4590u; recomp_jump(c, 0x9a4595u); return;
}
__attribute__((noinline)) void fn_009a4595(X86 *RECOMP_CTX c) {
    wr32(0xadc070u, (uint32_t)(c->r[0]));  /* 009a4595 MOV dword ptr [0xadc070],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a459a RET */
}
__attribute__((noinline)) void fn_009a45a0(X86 *RECOMP_CTX c) {
    {   /* 009a45a0 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a45a5u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9a45a0u; recomp_jump(c, 0x9a45a5u); return;
}
__attribute__((noinline)) void fn_009a45a5(X86 *RECOMP_CTX c) {
    wr32(0xadc0d8u, (uint32_t)(c->r[0]));  /* 009a45a5 MOV dword ptr [0xadc0d8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a45aa RET */
}
__attribute__((noinline)) void fn_009a45b0(X86 *RECOMP_CTX c) {
    {   /* 009a45b0 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a45b5u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9a45b0u; recomp_jump(c, 0x9a45b5u); return;
}
__attribute__((noinline)) void fn_009a45b5(X86 *RECOMP_CTX c) {
    wr32(0xadc07cu, (uint32_t)(c->r[0]));  /* 009a45b5 MOV dword ptr [0xadc07c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a45ba RET */
}
__attribute__((noinline)) void fn_009a45c0(X86 *RECOMP_CTX c) {
    {   /* 009a45c0 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a45c5u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9a45c0u; recomp_jump(c, 0x9a45c5u); return;
}
__attribute__((noinline)) void fn_009a45c5(X86 *RECOMP_CTX c) {
    wr32(0xadc084u, (uint32_t)(c->r[0]));  /* 009a45c5 MOV dword ptr [0xadc084],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a45ca RET */
}
__attribute__((noinline)) void fn_009a45d0(X86 *RECOMP_CTX c) {
    {   /* 009a45d0 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a45d5u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9a45d0u; recomp_jump(c, 0x9a45d5u); return;
}
bool unit_009a0000(X86* c, uint32_t va) {
    switch (va) {
    case 0x9a0000: fn_009a0000(c); return true;
    case 0x9a0005: fn_009a0005(c); return true;
    case 0x9a0010: fn_009a0010(c); return true;
    case 0x9a0015: fn_009a0015(c); return true;
    case 0x9a0020: fn_009a0020(c); return true;
    case 0x9a0025: fn_009a0025(c); return true;
    case 0x9a0030: fn_009a0030(c); return true;
    case 0x9a0035: fn_009a0035(c); return true;
    case 0x9a0040: fn_009a0040(c); return true;
    case 0x9a0045: fn_009a0045(c); return true;
    case 0x9a0050: fn_009a0050(c); return true;
    case 0x9a0055: fn_009a0055(c); return true;
    case 0x9a0060: fn_009a0060(c); return true;
    case 0x9a0065: fn_009a0065(c); return true;
    case 0x9a0070: fn_009a0070(c); return true;
    case 0x9a0075: fn_009a0075(c); return true;
    case 0x9a0080: fn_009a0080(c); return true;
    case 0x9a0085: fn_009a0085(c); return true;
    case 0x9a0090: fn_009a0090(c); return true;
    case 0x9a0095: fn_009a0095(c); return true;
    case 0x9a00a0: fn_009a00a0(c); return true;
    case 0x9a00a5: fn_009a00a5(c); return true;
    case 0x9a00b0: fn_009a00b0(c); return true;
    case 0x9a00b5: fn_009a00b5(c); return true;
    case 0x9a00c0: fn_009a00c0(c); return true;
    case 0x9a00c5: fn_009a00c5(c); return true;
    case 0x9a00d0: fn_009a00d0(c); return true;
    case 0x9a00d5: fn_009a00d5(c); return true;
    case 0x9a00e0: fn_009a00e0(c); return true;
    case 0x9a00e5: fn_009a00e5(c); return true;
    case 0x9a00f0: fn_009a00f0(c); return true;
    case 0x9a00f5: fn_009a00f5(c); return true;
    case 0x9a0100: fn_009a0100(c); return true;
    case 0x9a0105: fn_009a0105(c); return true;
    case 0x9a0110: fn_009a0110(c); return true;
    case 0x9a0115: fn_009a0115(c); return true;
    case 0x9a0120: fn_009a0120(c); return true;
    case 0x9a0130: fn_009a0130(c); return true;
    case 0x9a0141: fn_009a0141(c); return true;
    case 0x9a014b: fn_009a014b(c); return true;
    case 0x9a0150: fn_009a0150(c); return true;
    case 0x9a0161: fn_009a0161(c); return true;
    case 0x9a016b: fn_009a016b(c); return true;
    case 0x9a0170: fn_009a0170(c); return true;
    case 0x9a0181: fn_009a0181(c); return true;
    case 0x9a018b: fn_009a018b(c); return true;
    case 0x9a0190: fn_009a0190(c); return true;
    case 0x9a01a1: fn_009a01a1(c); return true;
    case 0x9a01ab: fn_009a01ab(c); return true;
    case 0x9a01b0: fn_009a01b0(c); return true;
    case 0x9a01c1: fn_009a01c1(c); return true;
    case 0x9a01cb: fn_009a01cb(c); return true;
    case 0x9a01d0: fn_009a01d0(c); return true;
    case 0x9a01e1: fn_009a01e1(c); return true;
    case 0x9a01eb: fn_009a01eb(c); return true;
    case 0x9a01f0: fn_009a01f0(c); return true;
    case 0x9a0201: fn_009a0201(c); return true;
    case 0x9a020b: fn_009a020b(c); return true;
    case 0x9a0210: fn_009a0210(c); return true;
    case 0x9a0221: fn_009a0221(c); return true;
    case 0x9a022b: fn_009a022b(c); return true;
    case 0x9a0230: fn_009a0230(c); return true;
    case 0x9a0241: fn_009a0241(c); return true;
    case 0x9a024b: fn_009a024b(c); return true;
    case 0x9a0250: fn_009a0250(c); return true;
    case 0x9a0261: fn_009a0261(c); return true;
    case 0x9a026b: fn_009a026b(c); return true;
    case 0x9a0270: fn_009a0270(c); return true;
    case 0x9a0281: fn_009a0281(c); return true;
    case 0x9a028b: fn_009a028b(c); return true;
    case 0x9a0290: fn_009a0290(c); return true;
    case 0x9a02a1: fn_009a02a1(c); return true;
    case 0x9a02ab: fn_009a02ab(c); return true;
    case 0x9a02b0: fn_009a02b0(c); return true;
    case 0x9a02c1: fn_009a02c1(c); return true;
    case 0x9a02cb: fn_009a02cb(c); return true;
    case 0x9a02d0: fn_009a02d0(c); return true;
    case 0x9a02e1: fn_009a02e1(c); return true;
    case 0x9a02eb: fn_009a02eb(c); return true;
    case 0x9a02f0: fn_009a02f0(c); return true;
    case 0x9a0301: fn_009a0301(c); return true;
    case 0x9a030b: fn_009a030b(c); return true;
    case 0x9a0310: fn_009a0310(c); return true;
    case 0x9a0321: fn_009a0321(c); return true;
    case 0x9a032b: fn_009a032b(c); return true;
    case 0x9a0330: fn_009a0330(c); return true;
    case 0x9a0341: fn_009a0341(c); return true;
    case 0x9a034b: fn_009a034b(c); return true;
    case 0x9a0350: fn_009a0350(c); return true;
    case 0x9a0361: fn_009a0361(c); return true;
    case 0x9a036b: fn_009a036b(c); return true;
    case 0x9a0370: fn_009a0370(c); return true;
    case 0x9a0381: fn_009a0381(c); return true;
    case 0x9a038b: fn_009a038b(c); return true;
    case 0x9a0390: fn_009a0390(c); return true;
    case 0x9a03a1: fn_009a03a1(c); return true;
    case 0x9a03ab: fn_009a03ab(c); return true;
    case 0x9a03b0: fn_009a03b0(c); return true;
    case 0x9a03c1: fn_009a03c1(c); return true;
    case 0x9a03cb: fn_009a03cb(c); return true;
    case 0x9a03d0: fn_009a03d0(c); return true;
    case 0x9a03e1: fn_009a03e1(c); return true;
    case 0x9a03eb: fn_009a03eb(c); return true;
    case 0x9a03f0: fn_009a03f0(c); return true;
    case 0x9a0401: fn_009a0401(c); return true;
    case 0x9a040b: fn_009a040b(c); return true;
    case 0x9a0410: fn_009a0410(c); return true;
    case 0x9a0421: fn_009a0421(c); return true;
    case 0x9a042b: fn_009a042b(c); return true;
    case 0x9a0430: fn_009a0430(c); return true;
    case 0x9a0441: fn_009a0441(c); return true;
    case 0x9a044b: fn_009a044b(c); return true;
    case 0x9a0450: fn_009a0450(c); return true;
    case 0x9a0461: fn_009a0461(c); return true;
    case 0x9a046b: fn_009a046b(c); return true;
    case 0x9a0470: fn_009a0470(c); return true;
    case 0x9a0481: fn_009a0481(c); return true;
    case 0x9a048b: fn_009a048b(c); return true;
    case 0x9a0490: fn_009a0490(c); return true;
    case 0x9a04a1: fn_009a04a1(c); return true;
    case 0x9a04ab: fn_009a04ab(c); return true;
    case 0x9a04b0: fn_009a04b0(c); return true;
    case 0x9a04c1: fn_009a04c1(c); return true;
    case 0x9a04cb: fn_009a04cb(c); return true;
    case 0x9a04d0: fn_009a04d0(c); return true;
    case 0x9a04e1: fn_009a04e1(c); return true;
    case 0x9a04eb: fn_009a04eb(c); return true;
    case 0x9a04f0: fn_009a04f0(c); return true;
    case 0x9a0501: fn_009a0501(c); return true;
    case 0x9a050b: fn_009a050b(c); return true;
    case 0x9a0510: fn_009a0510(c); return true;
    case 0x9a0521: fn_009a0521(c); return true;
    case 0x9a052b: fn_009a052b(c); return true;
    case 0x9a0530: fn_009a0530(c); return true;
    case 0x9a0541: fn_009a0541(c); return true;
    case 0x9a054b: fn_009a054b(c); return true;
    case 0x9a0550: fn_009a0550(c); return true;
    case 0x9a0561: fn_009a0561(c); return true;
    case 0x9a056b: fn_009a056b(c); return true;
    case 0x9a0570: fn_009a0570(c); return true;
    case 0x9a0581: fn_009a0581(c); return true;
    case 0x9a058b: fn_009a058b(c); return true;
    case 0x9a0590: fn_009a0590(c); return true;
    case 0x9a05a1: fn_009a05a1(c); return true;
    case 0x9a05ab: fn_009a05ab(c); return true;
    case 0x9a05b0: fn_009a05b0(c); return true;
    case 0x9a05c1: fn_009a05c1(c); return true;
    case 0x9a05cb: fn_009a05cb(c); return true;
    case 0x9a05d0: fn_009a05d0(c); return true;
    case 0x9a05e1: fn_009a05e1(c); return true;
    case 0x9a05eb: fn_009a05eb(c); return true;
    case 0x9a05f0: fn_009a05f0(c); return true;
    case 0x9a0601: fn_009a0601(c); return true;
    case 0x9a060b: fn_009a060b(c); return true;
    case 0x9a0610: fn_009a0610(c); return true;
    case 0x9a0621: fn_009a0621(c); return true;
    case 0x9a062b: fn_009a062b(c); return true;
    case 0x9a0630: fn_009a0630(c); return true;
    case 0x9a0641: fn_009a0641(c); return true;
    case 0x9a064b: fn_009a064b(c); return true;
    case 0x9a0650: fn_009a0650(c); return true;
    case 0x9a0661: fn_009a0661(c); return true;
    case 0x9a066b: fn_009a066b(c); return true;
    case 0x9a0670: fn_009a0670(c); return true;
    case 0x9a0681: fn_009a0681(c); return true;
    case 0x9a068b: fn_009a068b(c); return true;
    case 0x9a0690: fn_009a0690(c); return true;
    case 0x9a06a1: fn_009a06a1(c); return true;
    case 0x9a06ab: fn_009a06ab(c); return true;
    case 0x9a06b0: fn_009a06b0(c); return true;
    case 0x9a06c1: fn_009a06c1(c); return true;
    case 0x9a06cb: fn_009a06cb(c); return true;
    case 0x9a06d0: fn_009a06d0(c); return true;
    case 0x9a06e1: fn_009a06e1(c); return true;
    case 0x9a06eb: fn_009a06eb(c); return true;
    case 0x9a06f0: fn_009a06f0(c); return true;
    case 0x9a0701: fn_009a0701(c); return true;
    case 0x9a070b: fn_009a070b(c); return true;
    case 0x9a0710: fn_009a0710(c); return true;
    case 0x9a0721: fn_009a0721(c); return true;
    case 0x9a072b: fn_009a072b(c); return true;
    case 0x9a0730: fn_009a0730(c); return true;
    case 0x9a0741: fn_009a0741(c); return true;
    case 0x9a074b: fn_009a074b(c); return true;
    case 0x9a0750: fn_009a0750(c); return true;
    case 0x9a0761: fn_009a0761(c); return true;
    case 0x9a076b: fn_009a076b(c); return true;
    case 0x9a0770: fn_009a0770(c); return true;
    case 0x9a0781: fn_009a0781(c); return true;
    case 0x9a078b: fn_009a078b(c); return true;
    case 0x9a0790: fn_009a0790(c); return true;
    case 0x9a07a1: fn_009a07a1(c); return true;
    case 0x9a07ab: fn_009a07ab(c); return true;
    case 0x9a07b0: fn_009a07b0(c); return true;
    case 0x9a07c1: fn_009a07c1(c); return true;
    case 0x9a07cb: fn_009a07cb(c); return true;
    case 0x9a07d0: fn_009a07d0(c); return true;
    case 0x9a07e1: fn_009a07e1(c); return true;
    case 0x9a07eb: fn_009a07eb(c); return true;
    case 0x9a07f0: fn_009a07f0(c); return true;
    case 0x9a0801: fn_009a0801(c); return true;
    case 0x9a080b: fn_009a080b(c); return true;
    case 0x9a0810: fn_009a0810(c); return true;
    case 0x9a0821: fn_009a0821(c); return true;
    case 0x9a082b: fn_009a082b(c); return true;
    case 0x9a0830: fn_009a0830(c); return true;
    case 0x9a0841: fn_009a0841(c); return true;
    case 0x9a084b: fn_009a084b(c); return true;
    case 0x9a0850: fn_009a0850(c); return true;
    case 0x9a0861: fn_009a0861(c); return true;
    case 0x9a086b: fn_009a086b(c); return true;
    case 0x9a0870: fn_009a0870(c); return true;
    case 0x9a0881: fn_009a0881(c); return true;
    case 0x9a088b: fn_009a088b(c); return true;
    case 0x9a0890: fn_009a0890(c); return true;
    case 0x9a08a1: fn_009a08a1(c); return true;
    case 0x9a08ab: fn_009a08ab(c); return true;
    case 0x9a08b0: fn_009a08b0(c); return true;
    case 0x9a08c1: fn_009a08c1(c); return true;
    case 0x9a08cb: fn_009a08cb(c); return true;
    case 0x9a08d0: fn_009a08d0(c); return true;
    case 0x9a08e1: fn_009a08e1(c); return true;
    case 0x9a08eb: fn_009a08eb(c); return true;
    case 0x9a08f0: fn_009a08f0(c); return true;
    case 0x9a0901: fn_009a0901(c); return true;
    case 0x9a090b: fn_009a090b(c); return true;
    case 0x9a0910: fn_009a0910(c); return true;
    case 0x9a0921: fn_009a0921(c); return true;
    case 0x9a092b: fn_009a092b(c); return true;
    case 0x9a0930: fn_009a0930(c); return true;
    case 0x9a0941: fn_009a0941(c); return true;
    case 0x9a094b: fn_009a094b(c); return true;
    case 0x9a0950: fn_009a0950(c); return true;
    case 0x9a0961: fn_009a0961(c); return true;
    case 0x9a096b: fn_009a096b(c); return true;
    case 0x9a0970: fn_009a0970(c); return true;
    case 0x9a0981: fn_009a0981(c); return true;
    case 0x9a098b: fn_009a098b(c); return true;
    case 0x9a0990: fn_009a0990(c); return true;
    case 0x9a09a1: fn_009a09a1(c); return true;
    case 0x9a09ab: fn_009a09ab(c); return true;
    case 0x9a09b0: fn_009a09b0(c); return true;
    case 0x9a09c1: fn_009a09c1(c); return true;
    case 0x9a09cb: fn_009a09cb(c); return true;
    case 0x9a09d0: fn_009a09d0(c); return true;
    case 0x9a09e1: fn_009a09e1(c); return true;
    case 0x9a09eb: fn_009a09eb(c); return true;
    case 0x9a09f0: fn_009a09f0(c); return true;
    case 0x9a0a01: fn_009a0a01(c); return true;
    case 0x9a0a0b: fn_009a0a0b(c); return true;
    case 0x9a0a10: fn_009a0a10(c); return true;
    case 0x9a0a21: fn_009a0a21(c); return true;
    case 0x9a0a2b: fn_009a0a2b(c); return true;
    case 0x9a0a30: fn_009a0a30(c); return true;
    case 0x9a0a41: fn_009a0a41(c); return true;
    case 0x9a0a4b: fn_009a0a4b(c); return true;
    case 0x9a0a50: fn_009a0a50(c); return true;
    case 0x9a0a61: fn_009a0a61(c); return true;
    case 0x9a0a6b: fn_009a0a6b(c); return true;
    case 0x9a0a70: fn_009a0a70(c); return true;
    case 0x9a0a81: fn_009a0a81(c); return true;
    case 0x9a0a8b: fn_009a0a8b(c); return true;
    case 0x9a0a90: fn_009a0a90(c); return true;
    case 0x9a0aa1: fn_009a0aa1(c); return true;
    case 0x9a0aab: fn_009a0aab(c); return true;
    case 0x9a0ab0: fn_009a0ab0(c); return true;
    case 0x9a0ac1: fn_009a0ac1(c); return true;
    case 0x9a0acb: fn_009a0acb(c); return true;
    case 0x9a0ad0: fn_009a0ad0(c); return true;
    case 0x9a0ae1: fn_009a0ae1(c); return true;
    case 0x9a0aeb: fn_009a0aeb(c); return true;
    case 0x9a0af0: fn_009a0af0(c); return true;
    case 0x9a0b01: fn_009a0b01(c); return true;
    case 0x9a0b0b: fn_009a0b0b(c); return true;
    case 0x9a0b10: fn_009a0b10(c); return true;
    case 0x9a0b21: fn_009a0b21(c); return true;
    case 0x9a0b2b: fn_009a0b2b(c); return true;
    case 0x9a0b30: fn_009a0b30(c); return true;
    case 0x9a0b44: fn_009a0b44(c); return true;
    case 0x9a0b4e: fn_009a0b4e(c); return true;
    case 0x9a0b50: fn_009a0b50(c); return true;
    case 0x9a0b55: fn_009a0b55(c); return true;
    case 0x9a0b60: fn_009a0b60(c); return true;
    case 0x9a0b65: fn_009a0b65(c); return true;
    case 0x9a0b70: fn_009a0b70(c); return true;
    case 0x9a0b75: fn_009a0b75(c); return true;
    case 0x9a0b80: fn_009a0b80(c); return true;
    case 0x9a0b85: fn_009a0b85(c); return true;
    case 0x9a0b90: fn_009a0b90(c); return true;
    case 0x9a0b95: fn_009a0b95(c); return true;
    case 0x9a0ba0: fn_009a0ba0(c); return true;
    case 0x9a0ba5: fn_009a0ba5(c); return true;
    case 0x9a0bb0: fn_009a0bb0(c); return true;
    case 0x9a0bb5: fn_009a0bb5(c); return true;
    case 0x9a0bc0: fn_009a0bc0(c); return true;
    case 0x9a0bc5: fn_009a0bc5(c); return true;
    case 0x9a0bd0: fn_009a0bd0(c); return true;
    case 0x9a0bd5: fn_009a0bd5(c); return true;
    case 0x9a0be0: fn_009a0be0(c); return true;
    case 0x9a0be5: fn_009a0be5(c); return true;
    case 0x9a0bf0: fn_009a0bf0(c); return true;
    case 0x9a0bf5: fn_009a0bf5(c); return true;
    case 0x9a0c00: fn_009a0c00(c); return true;
    case 0x9a0c05: fn_009a0c05(c); return true;
    case 0x9a0c10: fn_009a0c10(c); return true;
    case 0x9a0c15: fn_009a0c15(c); return true;
    case 0x9a0c20: fn_009a0c20(c); return true;
    case 0x9a0c25: fn_009a0c25(c); return true;
    case 0x9a0c30: fn_009a0c30(c); return true;
    case 0x9a0c35: fn_009a0c35(c); return true;
    case 0x9a0c40: fn_009a0c40(c); return true;
    case 0x9a0c45: fn_009a0c45(c); return true;
    case 0x9a0c50: fn_009a0c50(c); return true;
    case 0x9a0c55: fn_009a0c55(c); return true;
    case 0x9a0c60: fn_009a0c60(c); return true;
    case 0x9a0c65: fn_009a0c65(c); return true;
    case 0x9a0c70: fn_009a0c70(c); return true;
    case 0x9a0c75: fn_009a0c75(c); return true;
    case 0x9a0c80: fn_009a0c80(c); return true;
    case 0x9a0c85: fn_009a0c85(c); return true;
    case 0x9a0c90: fn_009a0c90(c); return true;
    case 0x9a0c95: fn_009a0c95(c); return true;
    case 0x9a0ca0: fn_009a0ca0(c); return true;
    case 0x9a0cb0: fn_009a0cb0(c); return true;
    case 0x9a0cc1: fn_009a0cc1(c); return true;
    case 0x9a0ccb: fn_009a0ccb(c); return true;
    case 0x9a0cd0: fn_009a0cd0(c); return true;
    case 0x9a0ce1: fn_009a0ce1(c); return true;
    case 0x9a0ceb: fn_009a0ceb(c); return true;
    case 0x9a0cf0: fn_009a0cf0(c); return true;
    case 0x9a0cf5: fn_009a0cf5(c); return true;
    case 0x9a0d00: fn_009a0d00(c); return true;
    case 0x9a0d05: fn_009a0d05(c); return true;
    case 0x9a0d10: fn_009a0d10(c); return true;
    case 0x9a0d15: fn_009a0d15(c); return true;
    case 0x9a0d20: fn_009a0d20(c); return true;
    case 0x9a0d25: fn_009a0d25(c); return true;
    case 0x9a0d30: fn_009a0d30(c); return true;
    case 0x9a0d35: fn_009a0d35(c); return true;
    case 0x9a0d40: fn_009a0d40(c); return true;
    case 0x9a0d45: fn_009a0d45(c); return true;
    case 0x9a0d50: fn_009a0d50(c); return true;
    case 0x9a0d55: fn_009a0d55(c); return true;
    case 0x9a0d60: fn_009a0d60(c); return true;
    case 0x9a0d65: fn_009a0d65(c); return true;
    case 0x9a0d70: fn_009a0d70(c); return true;
    case 0x9a0d75: fn_009a0d75(c); return true;
    case 0x9a0d80: fn_009a0d80(c); return true;
    case 0x9a0d85: fn_009a0d85(c); return true;
    case 0x9a0d90: fn_009a0d90(c); return true;
    case 0x9a0d95: fn_009a0d95(c); return true;
    case 0x9a0da0: fn_009a0da0(c); return true;
    case 0x9a0da5: fn_009a0da5(c); return true;
    case 0x9a0db0: fn_009a0db0(c); return true;
    case 0x9a0db5: fn_009a0db5(c); return true;
    case 0x9a0dc0: fn_009a0dc0(c); return true;
    case 0x9a0dc5: fn_009a0dc5(c); return true;
    case 0x9a0dd0: fn_009a0dd0(c); return true;
    case 0x9a0dd5: fn_009a0dd5(c); return true;
    case 0x9a0de0: fn_009a0de0(c); return true;
    case 0x9a0de5: fn_009a0de5(c); return true;
    case 0x9a0df0: fn_009a0df0(c); return true;
    case 0x9a0df5: fn_009a0df5(c); return true;
    case 0x9a0e00: fn_009a0e00(c); return true;
    case 0x9a0e05: fn_009a0e05(c); return true;
    case 0x9a0e10: fn_009a0e10(c); return true;
    case 0x9a0e15: fn_009a0e15(c); return true;
    case 0x9a0e20: fn_009a0e20(c); return true;
    case 0x9a0e25: fn_009a0e25(c); return true;
    case 0x9a0e30: fn_009a0e30(c); return true;
    case 0x9a0e35: fn_009a0e35(c); return true;
    case 0x9a0e40: fn_009a0e40(c); return true;
    case 0x9a0e50: fn_009a0e50(c); return true;
    case 0x9a0e55: fn_009a0e55(c); return true;
    case 0x9a0e60: fn_009a0e60(c); return true;
    case 0x9a0e65: fn_009a0e65(c); return true;
    case 0x9a0e70: fn_009a0e70(c); return true;
    case 0x9a0e75: fn_009a0e75(c); return true;
    case 0x9a0e80: fn_009a0e80(c); return true;
    case 0x9a0e85: fn_009a0e85(c); return true;
    case 0x9a0e90: fn_009a0e90(c); return true;
    case 0x9a0e95: fn_009a0e95(c); return true;
    case 0x9a0ea0: fn_009a0ea0(c); return true;
    case 0x9a0ea5: fn_009a0ea5(c); return true;
    case 0x9a0eb0: fn_009a0eb0(c); return true;
    case 0x9a0eb5: fn_009a0eb5(c); return true;
    case 0x9a0ec0: fn_009a0ec0(c); return true;
    case 0x9a0ec5: fn_009a0ec5(c); return true;
    case 0x9a0ed0: fn_009a0ed0(c); return true;
    case 0x9a0ed5: fn_009a0ed5(c); return true;
    case 0x9a0ee0: fn_009a0ee0(c); return true;
    case 0x9a0ee5: fn_009a0ee5(c); return true;
    case 0x9a0ef0: fn_009a0ef0(c); return true;
    case 0x9a0ef5: fn_009a0ef5(c); return true;
    case 0x9a0f00: fn_009a0f00(c); return true;
    case 0x9a0f05: fn_009a0f05(c); return true;
    case 0x9a0f10: fn_009a0f10(c); return true;
    case 0x9a0f15: fn_009a0f15(c); return true;
    case 0x9a0f20: fn_009a0f20(c); return true;
    case 0x9a0f25: fn_009a0f25(c); return true;
    case 0x9a0f30: fn_009a0f30(c); return true;
    case 0x9a0f35: fn_009a0f35(c); return true;
    case 0x9a0f40: fn_009a0f40(c); return true;
    case 0x9a0f45: fn_009a0f45(c); return true;
    case 0x9a0f50: fn_009a0f50(c); return true;
    case 0x9a0f55: fn_009a0f55(c); return true;
    case 0x9a0f60: fn_009a0f60(c); return true;
    case 0x9a0f65: fn_009a0f65(c); return true;
    case 0x9a0f70: fn_009a0f70(c); return true;
    case 0x9a0f75: fn_009a0f75(c); return true;
    case 0x9a0f80: fn_009a0f80(c); return true;
    case 0x9a0f85: fn_009a0f85(c); return true;
    case 0x9a0f90: fn_009a0f90(c); return true;
    case 0x9a0f95: fn_009a0f95(c); return true;
    case 0x9a0fa0: fn_009a0fa0(c); return true;
    case 0x9a0fb0: fn_009a0fb0(c); return true;
    case 0x9a0fc1: fn_009a0fc1(c); return true;
    case 0x9a0fcb: fn_009a0fcb(c); return true;
    case 0x9a0fd0: fn_009a0fd0(c); return true;
    case 0x9a0fe1: fn_009a0fe1(c); return true;
    case 0x9a0feb: fn_009a0feb(c); return true;
    case 0x9a0ff0: fn_009a0ff0(c); return true;
    case 0x9a1001: fn_009a1001(c); return true;
    case 0x9a100b: fn_009a100b(c); return true;
    case 0x9a1010: fn_009a1010(c); return true;
    case 0x9a1024: fn_009a1024(c); return true;
    case 0x9a102e: fn_009a102e(c); return true;
    case 0x9a1030: fn_009a1030(c); return true;
    case 0x9a1041: fn_009a1041(c); return true;
    case 0x9a104b: fn_009a104b(c); return true;
    case 0x9a1050: fn_009a1050(c); return true;
    case 0x9a1061: fn_009a1061(c); return true;
    case 0x9a106b: fn_009a106b(c); return true;
    case 0x9a1070: fn_009a1070(c); return true;
    case 0x9a1084: fn_009a1084(c); return true;
    case 0x9a108e: fn_009a108e(c); return true;
    case 0x9a1090: fn_009a1090(c); return true;
    case 0x9a10a4: fn_009a10a4(c); return true;
    case 0x9a10ae: fn_009a10ae(c); return true;
    case 0x9a10b0: fn_009a10b0(c); return true;
    case 0x9a10c1: fn_009a10c1(c); return true;
    case 0x9a10cb: fn_009a10cb(c); return true;
    case 0x9a10d0: fn_009a10d0(c); return true;
    case 0x9a10e1: fn_009a10e1(c); return true;
    case 0x9a10eb: fn_009a10eb(c); return true;
    case 0x9a10f0: fn_009a10f0(c); return true;
    case 0x9a1104: fn_009a1104(c); return true;
    case 0x9a110e: fn_009a110e(c); return true;
    case 0x9a1110: fn_009a1110(c); return true;
    case 0x9a1124: fn_009a1124(c); return true;
    case 0x9a112e: fn_009a112e(c); return true;
    case 0x9a1130: fn_009a1130(c); return true;
    case 0x9a1135: fn_009a1135(c); return true;
    case 0x9a1140: fn_009a1140(c); return true;
    case 0x9a1145: fn_009a1145(c); return true;
    case 0x9a1150: fn_009a1150(c); return true;
    case 0x9a1155: fn_009a1155(c); return true;
    case 0x9a1160: fn_009a1160(c); return true;
    case 0x9a1165: fn_009a1165(c); return true;
    case 0x9a1170: fn_009a1170(c); return true;
    case 0x9a1175: fn_009a1175(c); return true;
    case 0x9a1180: fn_009a1180(c); return true;
    case 0x9a1185: fn_009a1185(c); return true;
    case 0x9a1190: fn_009a1190(c); return true;
    case 0x9a1195: fn_009a1195(c); return true;
    case 0x9a11a0: fn_009a11a0(c); return true;
    case 0x9a11a5: fn_009a11a5(c); return true;
    case 0x9a11b0: fn_009a11b0(c); return true;
    case 0x9a11b5: fn_009a11b5(c); return true;
    case 0x9a11c0: fn_009a11c0(c); return true;
    case 0x9a11c5: fn_009a11c5(c); return true;
    case 0x9a11d0: fn_009a11d0(c); return true;
    case 0x9a11d5: fn_009a11d5(c); return true;
    case 0x9a11e0: fn_009a11e0(c); return true;
    case 0x9a11e5: fn_009a11e5(c); return true;
    case 0x9a11f0: fn_009a11f0(c); return true;
    case 0x9a11f5: fn_009a11f5(c); return true;
    case 0x9a1200: fn_009a1200(c); return true;
    case 0x9a1205: fn_009a1205(c); return true;
    case 0x9a1210: fn_009a1210(c); return true;
    case 0x9a1215: fn_009a1215(c); return true;
    case 0x9a1220: fn_009a1220(c); return true;
    case 0x9a1225: fn_009a1225(c); return true;
    case 0x9a1230: fn_009a1230(c); return true;
    case 0x9a1235: fn_009a1235(c); return true;
    case 0x9a1240: fn_009a1240(c); return true;
    case 0x9a1245: fn_009a1245(c); return true;
    case 0x9a1250: fn_009a1250(c); return true;
    case 0x9a1255: fn_009a1255(c); return true;
    case 0x9a1260: fn_009a1260(c); return true;
    case 0x9a1265: fn_009a1265(c); return true;
    case 0x9a1270: fn_009a1270(c); return true;
    case 0x9a1275: fn_009a1275(c); return true;
    case 0x9a1280: fn_009a1280(c); return true;
    case 0x9a1285: fn_009a1285(c); return true;
    case 0x9a1290: fn_009a1290(c); return true;
    case 0x9a12a0: fn_009a12a0(c); return true;
    case 0x9a12b4: fn_009a12b4(c); return true;
    case 0x9a12c0: fn_009a12c0(c); return true;
    case 0x9a12cc: fn_009a12cc(c); return true;
    case 0x9a12d6: fn_009a12d6(c); return true;
    case 0x9a12e0: fn_009a12e0(c); return true;
    case 0x9a12ec: fn_009a12ec(c); return true;
    case 0x9a12f6: fn_009a12f6(c); return true;
    case 0x9a1300: fn_009a1300(c); return true;
    case 0x9a1305: fn_009a1305(c); return true;
    case 0x9a1310: fn_009a1310(c); return true;
    case 0x9a1315: fn_009a1315(c); return true;
    case 0x9a1320: fn_009a1320(c); return true;
    case 0x9a1325: fn_009a1325(c); return true;
    case 0x9a1330: fn_009a1330(c); return true;
    case 0x9a1335: fn_009a1335(c); return true;
    case 0x9a1340: fn_009a1340(c); return true;
    case 0x9a1345: fn_009a1345(c); return true;
    case 0x9a1350: fn_009a1350(c); return true;
    case 0x9a1355: fn_009a1355(c); return true;
    case 0x9a1360: fn_009a1360(c); return true;
    case 0x9a1365: fn_009a1365(c); return true;
    case 0x9a1370: fn_009a1370(c); return true;
    case 0x9a1375: fn_009a1375(c); return true;
    case 0x9a1380: fn_009a1380(c); return true;
    case 0x9a1385: fn_009a1385(c); return true;
    case 0x9a1390: fn_009a1390(c); return true;
    case 0x9a1395: fn_009a1395(c); return true;
    case 0x9a13a0: fn_009a13a0(c); return true;
    case 0x9a13a5: fn_009a13a5(c); return true;
    case 0x9a13b0: fn_009a13b0(c); return true;
    case 0x9a13b5: fn_009a13b5(c); return true;
    case 0x9a13c0: fn_009a13c0(c); return true;
    case 0x9a13c5: fn_009a13c5(c); return true;
    case 0x9a13d0: fn_009a13d0(c); return true;
    case 0x9a13d5: fn_009a13d5(c); return true;
    case 0x9a13e0: fn_009a13e0(c); return true;
    case 0x9a13e5: fn_009a13e5(c); return true;
    case 0x9a13f0: fn_009a13f0(c); return true;
    case 0x9a13f5: fn_009a13f5(c); return true;
    case 0x9a1400: fn_009a1400(c); return true;
    case 0x9a1405: fn_009a1405(c); return true;
    case 0x9a1410: fn_009a1410(c); return true;
    case 0x9a1415: fn_009a1415(c); return true;
    case 0x9a1420: fn_009a1420(c); return true;
    case 0x9a1425: fn_009a1425(c); return true;
    case 0x9a1430: fn_009a1430(c); return true;
    case 0x9a1435: fn_009a1435(c); return true;
    case 0x9a1440: fn_009a1440(c); return true;
    case 0x9a1445: fn_009a1445(c); return true;
    case 0x9a1450: fn_009a1450(c); return true;
    case 0x9a1460: fn_009a1460(c); return true;
    case 0x9a1474: fn_009a1474(c); return true;
    case 0x9a147e: fn_009a147e(c); return true;
    case 0x9a1480: fn_009a1480(c); return true;
    case 0x9a1494: fn_009a1494(c); return true;
    case 0x9a149e: fn_009a149e(c); return true;
    case 0x9a14a0: fn_009a14a0(c); return true;
    case 0x9a14b1: fn_009a14b1(c); return true;
    case 0x9a14bb: fn_009a14bb(c); return true;
    case 0x9a14c0: fn_009a14c0(c); return true;
    case 0x9a14d1: fn_009a14d1(c); return true;
    case 0x9a14db: fn_009a14db(c); return true;
    case 0x9a14e0: fn_009a14e0(c); return true;
    case 0x9a14f1: fn_009a14f1(c); return true;
    case 0x9a14fb: fn_009a14fb(c); return true;
    case 0x9a1500: fn_009a1500(c); return true;
    case 0x9a1511: fn_009a1511(c); return true;
    case 0x9a151b: fn_009a151b(c); return true;
    case 0x9a1520: fn_009a1520(c); return true;
    case 0x9a1531: fn_009a1531(c); return true;
    case 0x9a153b: fn_009a153b(c); return true;
    case 0x9a1540: fn_009a1540(c); return true;
    case 0x9a1551: fn_009a1551(c); return true;
    case 0x9a155b: fn_009a155b(c); return true;
    case 0x9a1560: fn_009a1560(c); return true;
    case 0x9a1565: fn_009a1565(c); return true;
    case 0x9a1570: fn_009a1570(c); return true;
    case 0x9a1575: fn_009a1575(c); return true;
    case 0x9a1580: fn_009a1580(c); return true;
    case 0x9a1585: fn_009a1585(c); return true;
    case 0x9a1590: fn_009a1590(c); return true;
    case 0x9a1595: fn_009a1595(c); return true;
    case 0x9a15a0: fn_009a15a0(c); return true;
    case 0x9a15a5: fn_009a15a5(c); return true;
    case 0x9a15b0: fn_009a15b0(c); return true;
    case 0x9a15b5: fn_009a15b5(c); return true;
    case 0x9a15c0: fn_009a15c0(c); return true;
    case 0x9a15c5: fn_009a15c5(c); return true;
    case 0x9a15d0: fn_009a15d0(c); return true;
    case 0x9a15d5: fn_009a15d5(c); return true;
    case 0x9a15e0: fn_009a15e0(c); return true;
    case 0x9a15e5: fn_009a15e5(c); return true;
    case 0x9a15f0: fn_009a15f0(c); return true;
    case 0x9a15f5: fn_009a15f5(c); return true;
    case 0x9a1600: fn_009a1600(c); return true;
    case 0x9a1605: fn_009a1605(c); return true;
    case 0x9a1610: fn_009a1610(c); return true;
    case 0x9a1615: fn_009a1615(c); return true;
    case 0x9a1620: fn_009a1620(c); return true;
    case 0x9a1625: fn_009a1625(c); return true;
    case 0x9a1630: fn_009a1630(c); return true;
    case 0x9a1635: fn_009a1635(c); return true;
    case 0x9a1640: fn_009a1640(c); return true;
    case 0x9a1645: fn_009a1645(c); return true;
    case 0x9a1650: fn_009a1650(c); return true;
    case 0x9a1655: fn_009a1655(c); return true;
    case 0x9a1660: fn_009a1660(c); return true;
    case 0x9a1665: fn_009a1665(c); return true;
    case 0x9a1670: fn_009a1670(c); return true;
    case 0x9a1675: fn_009a1675(c); return true;
    case 0x9a1680: fn_009a1680(c); return true;
    case 0x9a1685: fn_009a1685(c); return true;
    case 0x9a1690: fn_009a1690(c); return true;
    case 0x9a1695: fn_009a1695(c); return true;
    case 0x9a16a0: fn_009a16a0(c); return true;
    case 0x9a16a5: fn_009a16a5(c); return true;
    case 0x9a16b0: fn_009a16b0(c); return true;
    case 0x9a16c0: fn_009a16c0(c); return true;
    case 0x9a16c5: fn_009a16c5(c); return true;
    case 0x9a16d0: fn_009a16d0(c); return true;
    case 0x9a16d5: fn_009a16d5(c); return true;
    case 0x9a16e0: fn_009a16e0(c); return true;
    case 0x9a16e5: fn_009a16e5(c); return true;
    case 0x9a16f0: fn_009a16f0(c); return true;
    case 0x9a16f5: fn_009a16f5(c); return true;
    case 0x9a1700: fn_009a1700(c); return true;
    case 0x9a1705: fn_009a1705(c); return true;
    case 0x9a1710: fn_009a1710(c); return true;
    case 0x9a1715: fn_009a1715(c); return true;
    case 0x9a1720: fn_009a1720(c); return true;
    case 0x9a1725: fn_009a1725(c); return true;
    case 0x9a1730: fn_009a1730(c); return true;
    case 0x9a1735: fn_009a1735(c); return true;
    case 0x9a1740: fn_009a1740(c); return true;
    case 0x9a1745: fn_009a1745(c); return true;
    case 0x9a1750: fn_009a1750(c); return true;
    case 0x9a1755: fn_009a1755(c); return true;
    case 0x9a1760: fn_009a1760(c); return true;
    case 0x9a1765: fn_009a1765(c); return true;
    case 0x9a1770: fn_009a1770(c); return true;
    case 0x9a1775: fn_009a1775(c); return true;
    case 0x9a1780: fn_009a1780(c); return true;
    case 0x9a1785: fn_009a1785(c); return true;
    case 0x9a1790: fn_009a1790(c); return true;
    case 0x9a1795: fn_009a1795(c); return true;
    case 0x9a17a0: fn_009a17a0(c); return true;
    case 0x9a17a5: fn_009a17a5(c); return true;
    case 0x9a17b0: fn_009a17b0(c); return true;
    case 0x9a17b5: fn_009a17b5(c); return true;
    case 0x9a17c0: fn_009a17c0(c); return true;
    case 0x9a17c5: fn_009a17c5(c); return true;
    case 0x9a17d0: fn_009a17d0(c); return true;
    case 0x9a17d5: fn_009a17d5(c); return true;
    case 0x9a17e0: fn_009a17e0(c); return true;
    case 0x9a17e5: fn_009a17e5(c); return true;
    case 0x9a17f0: fn_009a17f0(c); return true;
    case 0x9a17f5: fn_009a17f5(c); return true;
    case 0x9a1800: fn_009a1800(c); return true;
    case 0x9a1805: fn_009a1805(c); return true;
    case 0x9a1810: fn_009a1810(c); return true;
    case 0x9a1820: fn_009a1820(c); return true;
    case 0x9a1825: fn_009a1825(c); return true;
    case 0x9a1830: fn_009a1830(c); return true;
    case 0x9a1835: fn_009a1835(c); return true;
    case 0x9a1840: fn_009a1840(c); return true;
    case 0x9a1845: fn_009a1845(c); return true;
    case 0x9a1850: fn_009a1850(c); return true;
    case 0x9a1855: fn_009a1855(c); return true;
    case 0x9a1860: fn_009a1860(c); return true;
    case 0x9a1865: fn_009a1865(c); return true;
    case 0x9a1870: fn_009a1870(c); return true;
    case 0x9a1875: fn_009a1875(c); return true;
    case 0x9a1880: fn_009a1880(c); return true;
    case 0x9a1885: fn_009a1885(c); return true;
    case 0x9a1890: fn_009a1890(c); return true;
    case 0x9a1895: fn_009a1895(c); return true;
    case 0x9a18a0: fn_009a18a0(c); return true;
    case 0x9a18a5: fn_009a18a5(c); return true;
    case 0x9a18b0: fn_009a18b0(c); return true;
    case 0x9a18b5: fn_009a18b5(c); return true;
    case 0x9a18c0: fn_009a18c0(c); return true;
    case 0x9a18c5: fn_009a18c5(c); return true;
    case 0x9a18d0: fn_009a18d0(c); return true;
    case 0x9a18d5: fn_009a18d5(c); return true;
    case 0x9a18e0: fn_009a18e0(c); return true;
    case 0x9a18e5: fn_009a18e5(c); return true;
    case 0x9a18f0: fn_009a18f0(c); return true;
    case 0x9a18f5: fn_009a18f5(c); return true;
    case 0x9a1900: fn_009a1900(c); return true;
    case 0x9a1905: fn_009a1905(c); return true;
    case 0x9a1910: fn_009a1910(c); return true;
    case 0x9a1915: fn_009a1915(c); return true;
    case 0x9a1920: fn_009a1920(c); return true;
    case 0x9a1925: fn_009a1925(c); return true;
    case 0x9a1930: fn_009a1930(c); return true;
    case 0x9a1935: fn_009a1935(c); return true;
    case 0x9a1940: fn_009a1940(c); return true;
    case 0x9a1945: fn_009a1945(c); return true;
    case 0x9a1950: fn_009a1950(c); return true;
    case 0x9a1955: fn_009a1955(c); return true;
    case 0x9a1960: fn_009a1960(c); return true;
    case 0x9a1965: fn_009a1965(c); return true;
    case 0x9a1970: fn_009a1970(c); return true;
    case 0x9a1980: fn_009a1980(c); return true;
    case 0x9a1994: fn_009a1994(c); return true;
    case 0x9a199e: fn_009a199e(c); return true;
    case 0x9a19a0: fn_009a19a0(c); return true;
    case 0x9a19b4: fn_009a19b4(c); return true;
    case 0x9a19be: fn_009a19be(c); return true;
    case 0x9a19c0: fn_009a19c0(c); return true;
    case 0x9a19d4: fn_009a19d4(c); return true;
    case 0x9a19de: fn_009a19de(c); return true;
    case 0x9a19e0: fn_009a19e0(c); return true;
    case 0x9a19e5: fn_009a19e5(c); return true;
    case 0x9a19f0: fn_009a19f0(c); return true;
    case 0x9a19f5: fn_009a19f5(c); return true;
    case 0x9a1a00: fn_009a1a00(c); return true;
    case 0x9a1a05: fn_009a1a05(c); return true;
    case 0x9a1a10: fn_009a1a10(c); return true;
    case 0x9a1a15: fn_009a1a15(c); return true;
    case 0x9a1a20: fn_009a1a20(c); return true;
    case 0x9a1a25: fn_009a1a25(c); return true;
    case 0x9a1a30: fn_009a1a30(c); return true;
    case 0x9a1a35: fn_009a1a35(c); return true;
    case 0x9a1a40: fn_009a1a40(c); return true;
    case 0x9a1a45: fn_009a1a45(c); return true;
    case 0x9a1a50: fn_009a1a50(c); return true;
    case 0x9a1a55: fn_009a1a55(c); return true;
    case 0x9a1a60: fn_009a1a60(c); return true;
    case 0x9a1a65: fn_009a1a65(c); return true;
    case 0x9a1a70: fn_009a1a70(c); return true;
    case 0x9a1a75: fn_009a1a75(c); return true;
    case 0x9a1a80: fn_009a1a80(c); return true;
    case 0x9a1a85: fn_009a1a85(c); return true;
    case 0x9a1a90: fn_009a1a90(c); return true;
    case 0x9a1a95: fn_009a1a95(c); return true;
    case 0x9a1aa0: fn_009a1aa0(c); return true;
    case 0x9a1aa5: fn_009a1aa5(c); return true;
    case 0x9a1ab0: fn_009a1ab0(c); return true;
    case 0x9a1ab5: fn_009a1ab5(c); return true;
    case 0x9a1ac0: fn_009a1ac0(c); return true;
    case 0x9a1ac5: fn_009a1ac5(c); return true;
    case 0x9a1ad0: fn_009a1ad0(c); return true;
    case 0x9a1ad5: fn_009a1ad5(c); return true;
    case 0x9a1ae0: fn_009a1ae0(c); return true;
    case 0x9a1ae5: fn_009a1ae5(c); return true;
    case 0x9a1af0: fn_009a1af0(c); return true;
    case 0x9a1af5: fn_009a1af5(c); return true;
    case 0x9a1b00: fn_009a1b00(c); return true;
    case 0x9a1b05: fn_009a1b05(c); return true;
    case 0x9a1b10: fn_009a1b10(c); return true;
    case 0x9a1b15: fn_009a1b15(c); return true;
    case 0x9a1b20: fn_009a1b20(c); return true;
    case 0x9a1b25: fn_009a1b25(c); return true;
    case 0x9a1b30: fn_009a1b30(c); return true;
    case 0x9a1b40: fn_009a1b40(c); return true;
    case 0x9a1b54: fn_009a1b54(c); return true;
    case 0x9a1b5e: fn_009a1b5e(c); return true;
    case 0x9a1b60: fn_009a1b60(c); return true;
    case 0x9a1b74: fn_009a1b74(c); return true;
    case 0x9a1b7e: fn_009a1b7e(c); return true;
    case 0x9a1b80: fn_009a1b80(c); return true;
    case 0x9a1b94: fn_009a1b94(c); return true;
    case 0x9a1b9e: fn_009a1b9e(c); return true;
    case 0x9a1ba0: fn_009a1ba0(c); return true;
    case 0x9a1bb4: fn_009a1bb4(c); return true;
    case 0x9a1bbe: fn_009a1bbe(c); return true;
    case 0x9a1bc0: fn_009a1bc0(c); return true;
    case 0x9a1bd4: fn_009a1bd4(c); return true;
    case 0x9a1bde: fn_009a1bde(c); return true;
    case 0x9a1be0: fn_009a1be0(c); return true;
    case 0x9a1bf4: fn_009a1bf4(c); return true;
    case 0x9a1bfe: fn_009a1bfe(c); return true;
    case 0x9a1c00: fn_009a1c00(c); return true;
    case 0x9a1c14: fn_009a1c14(c); return true;
    case 0x9a1c1e: fn_009a1c1e(c); return true;
    case 0x9a1c20: fn_009a1c20(c); return true;
    case 0x9a1c34: fn_009a1c34(c); return true;
    case 0x9a1c3e: fn_009a1c3e(c); return true;
    case 0x9a1c40: fn_009a1c40(c); return true;
    case 0x9a1c54: fn_009a1c54(c); return true;
    case 0x9a1c5e: fn_009a1c5e(c); return true;
    case 0x9a1c60: fn_009a1c60(c); return true;
    case 0x9a1c74: fn_009a1c74(c); return true;
    case 0x9a1c7e: fn_009a1c7e(c); return true;
    case 0x9a1c80: fn_009a1c80(c); return true;
    case 0x9a1c85: fn_009a1c85(c); return true;
    case 0x9a1c90: fn_009a1c90(c); return true;
    case 0x9a1c95: fn_009a1c95(c); return true;
    case 0x9a1ca0: fn_009a1ca0(c); return true;
    case 0x9a1ca5: fn_009a1ca5(c); return true;
    case 0x9a1cb0: fn_009a1cb0(c); return true;
    case 0x9a1cb5: fn_009a1cb5(c); return true;
    case 0x9a1cc0: fn_009a1cc0(c); return true;
    case 0x9a1cc5: fn_009a1cc5(c); return true;
    case 0x9a1cd0: fn_009a1cd0(c); return true;
    case 0x9a1cd5: fn_009a1cd5(c); return true;
    case 0x9a1ce0: fn_009a1ce0(c); return true;
    case 0x9a1ce5: fn_009a1ce5(c); return true;
    case 0x9a1cf0: fn_009a1cf0(c); return true;
    case 0x9a1cf5: fn_009a1cf5(c); return true;
    case 0x9a1d00: fn_009a1d00(c); return true;
    case 0x9a1d05: fn_009a1d05(c); return true;
    case 0x9a1d10: fn_009a1d10(c); return true;
    case 0x9a1d15: fn_009a1d15(c); return true;
    case 0x9a1d20: fn_009a1d20(c); return true;
    case 0x9a1d25: fn_009a1d25(c); return true;
    case 0x9a1d30: fn_009a1d30(c); return true;
    case 0x9a1d35: fn_009a1d35(c); return true;
    case 0x9a1d40: fn_009a1d40(c); return true;
    case 0x9a1d45: fn_009a1d45(c); return true;
    case 0x9a1d50: fn_009a1d50(c); return true;
    case 0x9a1d55: fn_009a1d55(c); return true;
    case 0x9a1d60: fn_009a1d60(c); return true;
    case 0x9a1d65: fn_009a1d65(c); return true;
    case 0x9a1d70: fn_009a1d70(c); return true;
    case 0x9a1d75: fn_009a1d75(c); return true;
    case 0x9a1d80: fn_009a1d80(c); return true;
    case 0x9a1d85: fn_009a1d85(c); return true;
    case 0x9a1d90: fn_009a1d90(c); return true;
    case 0x9a1d95: fn_009a1d95(c); return true;
    case 0x9a1da0: fn_009a1da0(c); return true;
    case 0x9a1da5: fn_009a1da5(c); return true;
    case 0x9a1db0: fn_009a1db0(c); return true;
    case 0x9a1db5: fn_009a1db5(c); return true;
    case 0x9a1dc0: fn_009a1dc0(c); return true;
    case 0x9a1dc5: fn_009a1dc5(c); return true;
    case 0x9a1dd0: fn_009a1dd0(c); return true;
    case 0x9a1de0: fn_009a1de0(c); return true;
    case 0x9a1dea: fn_009a1dea(c); return true;
    case 0x9a1df4: fn_009a1df4(c); return true;
    case 0x9a1e00: fn_009a1e00(c); return true;
    case 0x9a1e05: fn_009a1e05(c); return true;
    case 0x9a1e10: fn_009a1e10(c); return true;
    case 0x9a1e15: fn_009a1e15(c); return true;
    case 0x9a1e20: fn_009a1e20(c); return true;
    case 0x9a1e25: fn_009a1e25(c); return true;
    case 0x9a1e30: fn_009a1e30(c); return true;
    case 0x9a1e35: fn_009a1e35(c); return true;
    case 0x9a1e40: fn_009a1e40(c); return true;
    case 0x9a1e45: fn_009a1e45(c); return true;
    case 0x9a1e50: fn_009a1e50(c); return true;
    case 0x9a1e55: fn_009a1e55(c); return true;
    case 0x9a1e60: fn_009a1e60(c); return true;
    case 0x9a1e65: fn_009a1e65(c); return true;
    case 0x9a1e70: fn_009a1e70(c); return true;
    case 0x9a1e75: fn_009a1e75(c); return true;
    case 0x9a1e80: fn_009a1e80(c); return true;
    case 0x9a1e85: fn_009a1e85(c); return true;
    case 0x9a1e90: fn_009a1e90(c); return true;
    case 0x9a1e95: fn_009a1e95(c); return true;
    case 0x9a1ea0: fn_009a1ea0(c); return true;
    case 0x9a1ea5: fn_009a1ea5(c); return true;
    case 0x9a1eb0: fn_009a1eb0(c); return true;
    case 0x9a1eb5: fn_009a1eb5(c); return true;
    case 0x9a1ec0: fn_009a1ec0(c); return true;
    case 0x9a1ec5: fn_009a1ec5(c); return true;
    case 0x9a1ed0: fn_009a1ed0(c); return true;
    case 0x9a1ed5: fn_009a1ed5(c); return true;
    case 0x9a1ee0: fn_009a1ee0(c); return true;
    case 0x9a1ee5: fn_009a1ee5(c); return true;
    case 0x9a1ef0: fn_009a1ef0(c); return true;
    case 0x9a1ef5: fn_009a1ef5(c); return true;
    case 0x9a1f00: fn_009a1f00(c); return true;
    case 0x9a1f05: fn_009a1f05(c); return true;
    case 0x9a1f10: fn_009a1f10(c); return true;
    case 0x9a1f15: fn_009a1f15(c); return true;
    case 0x9a1f20: fn_009a1f20(c); return true;
    case 0x9a1f25: fn_009a1f25(c); return true;
    case 0x9a1f30: fn_009a1f30(c); return true;
    case 0x9a1f35: fn_009a1f35(c); return true;
    case 0x9a1f40: fn_009a1f40(c); return true;
    case 0x9a1f45: fn_009a1f45(c); return true;
    case 0x9a1f50: fn_009a1f50(c); return true;
    case 0x9a1f60: fn_009a1f60(c); return true;
    case 0x9a1f6a: fn_009a1f6a(c); return true;
    case 0x9a1f74: fn_009a1f74(c); return true;
    case 0x9a1f80: fn_009a1f80(c); return true;
    case 0x9a1f91: fn_009a1f91(c); return true;
    case 0x9a1f9b: fn_009a1f9b(c); return true;
    case 0x9a1fa0: fn_009a1fa0(c); return true;
    case 0x9a1fa5: fn_009a1fa5(c); return true;
    case 0x9a1fb0: fn_009a1fb0(c); return true;
    case 0x9a1fb5: fn_009a1fb5(c); return true;
    case 0x9a1fc0: fn_009a1fc0(c); return true;
    case 0x9a1fc5: fn_009a1fc5(c); return true;
    case 0x9a1fd0: fn_009a1fd0(c); return true;
    case 0x9a1fd5: fn_009a1fd5(c); return true;
    case 0x9a1fe0: fn_009a1fe0(c); return true;
    case 0x9a1fe5: fn_009a1fe5(c); return true;
    case 0x9a1ff0: fn_009a1ff0(c); return true;
    case 0x9a1ff5: fn_009a1ff5(c); return true;
    case 0x9a2000: fn_009a2000(c); return true;
    case 0x9a2005: fn_009a2005(c); return true;
    case 0x9a2010: fn_009a2010(c); return true;
    case 0x9a2015: fn_009a2015(c); return true;
    case 0x9a2020: fn_009a2020(c); return true;
    case 0x9a2025: fn_009a2025(c); return true;
    case 0x9a2030: fn_009a2030(c); return true;
    case 0x9a2035: fn_009a2035(c); return true;
    case 0x9a2040: fn_009a2040(c); return true;
    case 0x9a2045: fn_009a2045(c); return true;
    case 0x9a2050: fn_009a2050(c); return true;
    case 0x9a2055: fn_009a2055(c); return true;
    case 0x9a2060: fn_009a2060(c); return true;
    case 0x9a2065: fn_009a2065(c); return true;
    case 0x9a2070: fn_009a2070(c); return true;
    case 0x9a2075: fn_009a2075(c); return true;
    case 0x9a2080: fn_009a2080(c); return true;
    case 0x9a2085: fn_009a2085(c); return true;
    case 0x9a2090: fn_009a2090(c); return true;
    case 0x9a2095: fn_009a2095(c); return true;
    case 0x9a20a0: fn_009a20a0(c); return true;
    case 0x9a20a5: fn_009a20a5(c); return true;
    case 0x9a20b0: fn_009a20b0(c); return true;
    case 0x9a20b5: fn_009a20b5(c); return true;
    case 0x9a20c0: fn_009a20c0(c); return true;
    case 0x9a20c5: fn_009a20c5(c); return true;
    case 0x9a20d0: fn_009a20d0(c); return true;
    case 0x9a20d5: fn_009a20d5(c); return true;
    case 0x9a20e0: fn_009a20e0(c); return true;
    case 0x9a20e5: fn_009a20e5(c); return true;
    case 0x9a20f0: fn_009a20f0(c); return true;
    case 0x9a2100: fn_009a2100(c); return true;
    case 0x9a210a: fn_009a210a(c); return true;
    case 0x9a2110: fn_009a2110(c); return true;
    case 0x9a2124: fn_009a2124(c); return true;
    case 0x9a212e: fn_009a212e(c); return true;
    case 0x9a2130: fn_009a2130(c); return true;
    case 0x9a2141: fn_009a2141(c); return true;
    case 0x9a214b: fn_009a214b(c); return true;
    case 0x9a2150: fn_009a2150(c); return true;
    case 0x9a2161: fn_009a2161(c); return true;
    case 0x9a216b: fn_009a216b(c); return true;
    case 0x9a2170: fn_009a2170(c); return true;
    case 0x9a2181: fn_009a2181(c); return true;
    case 0x9a218b: fn_009a218b(c); return true;
    case 0x9a2190: fn_009a2190(c); return true;
    case 0x9a21a1: fn_009a21a1(c); return true;
    case 0x9a21ab: fn_009a21ab(c); return true;
    case 0x9a21b0: fn_009a21b0(c); return true;
    case 0x9a21c4: fn_009a21c4(c); return true;
    case 0x9a21ce: fn_009a21ce(c); return true;
    case 0x9a21d0: fn_009a21d0(c); return true;
    case 0x9a21e4: fn_009a21e4(c); return true;
    case 0x9a21ee: fn_009a21ee(c); return true;
    case 0x9a21f0: fn_009a21f0(c); return true;
    case 0x9a2204: fn_009a2204(c); return true;
    case 0x9a220e: fn_009a220e(c); return true;
    case 0x9a2210: fn_009a2210(c); return true;
    case 0x9a2221: fn_009a2221(c); return true;
    case 0x9a222b: fn_009a222b(c); return true;
    case 0x9a2230: fn_009a2230(c); return true;
    case 0x9a2241: fn_009a2241(c); return true;
    case 0x9a224b: fn_009a224b(c); return true;
    case 0x9a2250: fn_009a2250(c); return true;
    case 0x9a2261: fn_009a2261(c); return true;
    case 0x9a226b: fn_009a226b(c); return true;
    case 0x9a2270: fn_009a2270(c); return true;
    case 0x9a2281: fn_009a2281(c); return true;
    case 0x9a228b: fn_009a228b(c); return true;
    case 0x9a2290: fn_009a2290(c); return true;
    case 0x9a22a0: fn_009a22a0(c); return true;
    case 0x9a22a5: fn_009a22a5(c); return true;
    case 0x9a22b0: fn_009a22b0(c); return true;
    case 0x9a22b5: fn_009a22b5(c); return true;
    case 0x9a22c0: fn_009a22c0(c); return true;
    case 0x9a22c5: fn_009a22c5(c); return true;
    case 0x9a22d0: fn_009a22d0(c); return true;
    case 0x9a22d5: fn_009a22d5(c); return true;
    case 0x9a22e0: fn_009a22e0(c); return true;
    case 0x9a22e5: fn_009a22e5(c); return true;
    case 0x9a22f0: fn_009a22f0(c); return true;
    case 0x9a22f5: fn_009a22f5(c); return true;
    case 0x9a2300: fn_009a2300(c); return true;
    case 0x9a2305: fn_009a2305(c); return true;
    case 0x9a2310: fn_009a2310(c); return true;
    case 0x9a2315: fn_009a2315(c); return true;
    case 0x9a2320: fn_009a2320(c); return true;
    case 0x9a2325: fn_009a2325(c); return true;
    case 0x9a2330: fn_009a2330(c); return true;
    case 0x9a2335: fn_009a2335(c); return true;
    case 0x9a2340: fn_009a2340(c); return true;
    case 0x9a2345: fn_009a2345(c); return true;
    case 0x9a2350: fn_009a2350(c); return true;
    case 0x9a2355: fn_009a2355(c); return true;
    case 0x9a2360: fn_009a2360(c); return true;
    case 0x9a2365: fn_009a2365(c); return true;
    case 0x9a2370: fn_009a2370(c); return true;
    case 0x9a2375: fn_009a2375(c); return true;
    case 0x9a2380: fn_009a2380(c); return true;
    case 0x9a2385: fn_009a2385(c); return true;
    case 0x9a2390: fn_009a2390(c); return true;
    case 0x9a2395: fn_009a2395(c); return true;
    case 0x9a23a0: fn_009a23a0(c); return true;
    case 0x9a23a5: fn_009a23a5(c); return true;
    case 0x9a23b0: fn_009a23b0(c); return true;
    case 0x9a23b5: fn_009a23b5(c); return true;
    case 0x9a23c0: fn_009a23c0(c); return true;
    case 0x9a23c5: fn_009a23c5(c); return true;
    case 0x9a23d0: fn_009a23d0(c); return true;
    case 0x9a23d5: fn_009a23d5(c); return true;
    case 0x9a23e0: fn_009a23e0(c); return true;
    case 0x9a23e5: fn_009a23e5(c); return true;
    case 0x9a23f0: fn_009a23f0(c); return true;
    case 0x9a2400: fn_009a2400(c); return true;
    case 0x9a2414: fn_009a2414(c); return true;
    case 0x9a241e: fn_009a241e(c); return true;
    case 0x9a2420: fn_009a2420(c); return true;
    case 0x9a2434: fn_009a2434(c); return true;
    case 0x9a243e: fn_009a243e(c); return true;
    case 0x9a2440: fn_009a2440(c); return true;
    case 0x9a2451: fn_009a2451(c); return true;
    case 0x9a245b: fn_009a245b(c); return true;
    case 0x9a2460: fn_009a2460(c); return true;
    case 0x9a2471: fn_009a2471(c); return true;
    case 0x9a247b: fn_009a247b(c); return true;
    case 0x9a2480: fn_009a2480(c); return true;
    case 0x9a2494: fn_009a2494(c); return true;
    case 0x9a249e: fn_009a249e(c); return true;
    case 0x9a24a0: fn_009a24a0(c); return true;
    case 0x9a24b4: fn_009a24b4(c); return true;
    case 0x9a24be: fn_009a24be(c); return true;
    case 0x9a24c0: fn_009a24c0(c); return true;
    case 0x9a24d1: fn_009a24d1(c); return true;
    case 0x9a24db: fn_009a24db(c); return true;
    case 0x9a24e0: fn_009a24e0(c); return true;
    case 0x9a24f1: fn_009a24f1(c); return true;
    case 0x9a24fb: fn_009a24fb(c); return true;
    case 0x9a2500: fn_009a2500(c); return true;
    case 0x9a250a: fn_009a250a(c); return true;
    case 0x9a2510: fn_009a2510(c); return true;
    case 0x9a251a: fn_009a251a(c); return true;
    case 0x9a2524: fn_009a2524(c); return true;
    case 0x9a2530: fn_009a2530(c); return true;
    case 0x9a2541: fn_009a2541(c); return true;
    case 0x9a254b: fn_009a254b(c); return true;
    case 0x9a2550: fn_009a2550(c); return true;
    case 0x9a2555: fn_009a2555(c); return true;
    case 0x9a2560: fn_009a2560(c); return true;
    case 0x9a2565: fn_009a2565(c); return true;
    case 0x9a2570: fn_009a2570(c); return true;
    case 0x9a2575: fn_009a2575(c); return true;
    case 0x9a2580: fn_009a2580(c); return true;
    case 0x9a2585: fn_009a2585(c); return true;
    case 0x9a2590: fn_009a2590(c); return true;
    case 0x9a2595: fn_009a2595(c); return true;
    case 0x9a25a0: fn_009a25a0(c); return true;
    case 0x9a25a5: fn_009a25a5(c); return true;
    case 0x9a25b0: fn_009a25b0(c); return true;
    case 0x9a25b5: fn_009a25b5(c); return true;
    case 0x9a25c0: fn_009a25c0(c); return true;
    case 0x9a25c5: fn_009a25c5(c); return true;
    case 0x9a25d0: fn_009a25d0(c); return true;
    case 0x9a25d5: fn_009a25d5(c); return true;
    case 0x9a25e0: fn_009a25e0(c); return true;
    case 0x9a25e5: fn_009a25e5(c); return true;
    case 0x9a25f0: fn_009a25f0(c); return true;
    case 0x9a25f5: fn_009a25f5(c); return true;
    case 0x9a2600: fn_009a2600(c); return true;
    case 0x9a2605: fn_009a2605(c); return true;
    case 0x9a2610: fn_009a2610(c); return true;
    case 0x9a2615: fn_009a2615(c); return true;
    case 0x9a2620: fn_009a2620(c); return true;
    case 0x9a2625: fn_009a2625(c); return true;
    case 0x9a2630: fn_009a2630(c); return true;
    case 0x9a2635: fn_009a2635(c); return true;
    case 0x9a2640: fn_009a2640(c); return true;
    case 0x9a2645: fn_009a2645(c); return true;
    case 0x9a2650: fn_009a2650(c); return true;
    case 0x9a2655: fn_009a2655(c); return true;
    case 0x9a2660: fn_009a2660(c); return true;
    case 0x9a2665: fn_009a2665(c); return true;
    case 0x9a2670: fn_009a2670(c); return true;
    case 0x9a2675: fn_009a2675(c); return true;
    case 0x9a2680: fn_009a2680(c); return true;
    case 0x9a2685: fn_009a2685(c); return true;
    case 0x9a2690: fn_009a2690(c); return true;
    case 0x9a2695: fn_009a2695(c); return true;
    case 0x9a26a0: fn_009a26a0(c); return true;
    case 0x9a26b0: fn_009a26b0(c); return true;
    case 0x9a26c1: fn_009a26c1(c); return true;
    case 0x9a26cb: fn_009a26cb(c); return true;
    case 0x9a26d0: fn_009a26d0(c); return true;
    case 0x9a26e1: fn_009a26e1(c); return true;
    case 0x9a26eb: fn_009a26eb(c); return true;
    case 0x9a26f0: fn_009a26f0(c); return true;
    case 0x9a26f5: fn_009a26f5(c); return true;
    case 0x9a2700: fn_009a2700(c); return true;
    case 0x9a2705: fn_009a2705(c); return true;
    case 0x9a2710: fn_009a2710(c); return true;
    case 0x9a2715: fn_009a2715(c); return true;
    case 0x9a2720: fn_009a2720(c); return true;
    case 0x9a2725: fn_009a2725(c); return true;
    case 0x9a2730: fn_009a2730(c); return true;
    case 0x9a2735: fn_009a2735(c); return true;
    case 0x9a2740: fn_009a2740(c); return true;
    case 0x9a2745: fn_009a2745(c); return true;
    case 0x9a2750: fn_009a2750(c); return true;
    case 0x9a2755: fn_009a2755(c); return true;
    case 0x9a2760: fn_009a2760(c); return true;
    case 0x9a2765: fn_009a2765(c); return true;
    case 0x9a2770: fn_009a2770(c); return true;
    case 0x9a2775: fn_009a2775(c); return true;
    case 0x9a2780: fn_009a2780(c); return true;
    case 0x9a2785: fn_009a2785(c); return true;
    case 0x9a2790: fn_009a2790(c); return true;
    case 0x9a2795: fn_009a2795(c); return true;
    case 0x9a27a0: fn_009a27a0(c); return true;
    case 0x9a27a5: fn_009a27a5(c); return true;
    case 0x9a27b0: fn_009a27b0(c); return true;
    case 0x9a27b5: fn_009a27b5(c); return true;
    case 0x9a27c0: fn_009a27c0(c); return true;
    case 0x9a27c5: fn_009a27c5(c); return true;
    case 0x9a27d0: fn_009a27d0(c); return true;
    case 0x9a27d5: fn_009a27d5(c); return true;
    case 0x9a27e0: fn_009a27e0(c); return true;
    case 0x9a27e5: fn_009a27e5(c); return true;
    case 0x9a27f0: fn_009a27f0(c); return true;
    case 0x9a27f5: fn_009a27f5(c); return true;
    case 0x9a2800: fn_009a2800(c); return true;
    case 0x9a2805: fn_009a2805(c); return true;
    case 0x9a2810: fn_009a2810(c); return true;
    case 0x9a2815: fn_009a2815(c); return true;
    case 0x9a2820: fn_009a2820(c); return true;
    case 0x9a2825: fn_009a2825(c); return true;
    case 0x9a2830: fn_009a2830(c); return true;
    case 0x9a2835: fn_009a2835(c); return true;
    case 0x9a2840: fn_009a2840(c); return true;
    case 0x9a2850: fn_009a2850(c); return true;
    case 0x9a285a: fn_009a285a(c); return true;
    case 0x9a2860: fn_009a2860(c); return true;
    case 0x9a286a: fn_009a286a(c); return true;
    case 0x9a2870: fn_009a2870(c); return true;
    case 0x9a287a: fn_009a287a(c); return true;
    case 0x9a2880: fn_009a2880(c); return true;
    case 0x9a288a: fn_009a288a(c); return true;
    case 0x9a2890: fn_009a2890(c); return true;
    case 0x9a2895: fn_009a2895(c); return true;
    case 0x9a28a0: fn_009a28a0(c); return true;
    case 0x9a28a5: fn_009a28a5(c); return true;
    case 0x9a28b0: fn_009a28b0(c); return true;
    case 0x9a28b5: fn_009a28b5(c); return true;
    case 0x9a28c0: fn_009a28c0(c); return true;
    case 0x9a28c5: fn_009a28c5(c); return true;
    case 0x9a28d0: fn_009a28d0(c); return true;
    case 0x9a28d5: fn_009a28d5(c); return true;
    case 0x9a28e0: fn_009a28e0(c); return true;
    case 0x9a28e5: fn_009a28e5(c); return true;
    case 0x9a28f0: fn_009a28f0(c); return true;
    case 0x9a28f5: fn_009a28f5(c); return true;
    case 0x9a2900: fn_009a2900(c); return true;
    case 0x9a2905: fn_009a2905(c); return true;
    case 0x9a2910: fn_009a2910(c); return true;
    case 0x9a2915: fn_009a2915(c); return true;
    case 0x9a2920: fn_009a2920(c); return true;
    case 0x9a2925: fn_009a2925(c); return true;
    case 0x9a2930: fn_009a2930(c); return true;
    case 0x9a2935: fn_009a2935(c); return true;
    case 0x9a2940: fn_009a2940(c); return true;
    case 0x9a2945: fn_009a2945(c); return true;
    case 0x9a2950: fn_009a2950(c); return true;
    case 0x9a2955: fn_009a2955(c); return true;
    case 0x9a2960: fn_009a2960(c); return true;
    case 0x9a2965: fn_009a2965(c); return true;
    case 0x9a2970: fn_009a2970(c); return true;
    case 0x9a2975: fn_009a2975(c); return true;
    case 0x9a2980: fn_009a2980(c); return true;
    case 0x9a2985: fn_009a2985(c); return true;
    case 0x9a2990: fn_009a2990(c); return true;
    case 0x9a2995: fn_009a2995(c); return true;
    case 0x9a29a0: fn_009a29a0(c); return true;
    case 0x9a29a5: fn_009a29a5(c); return true;
    case 0x9a29b0: fn_009a29b0(c); return true;
    case 0x9a29b5: fn_009a29b5(c); return true;
    case 0x9a29c0: fn_009a29c0(c); return true;
    case 0x9a29c5: fn_009a29c5(c); return true;
    case 0x9a29d0: fn_009a29d0(c); return true;
    case 0x9a29d5: fn_009a29d5(c); return true;
    case 0x9a29e0: fn_009a29e0(c); return true;
    case 0x9a29f0: fn_009a29f0(c); return true;
    case 0x9a2a01: fn_009a2a01(c); return true;
    case 0x9a2a0b: fn_009a2a0b(c); return true;
    case 0x9a2a10: fn_009a2a10(c); return true;
    case 0x9a2a21: fn_009a2a21(c); return true;
    case 0x9a2a2b: fn_009a2a2b(c); return true;
    case 0x9a2a30: fn_009a2a30(c); return true;
    case 0x9a2a44: fn_009a2a44(c); return true;
    case 0x9a2a4e: fn_009a2a4e(c); return true;
    case 0x9a2a50: fn_009a2a50(c); return true;
    case 0x9a2a61: fn_009a2a61(c); return true;
    case 0x9a2a6b: fn_009a2a6b(c); return true;
    case 0x9a2a70: fn_009a2a70(c); return true;
    case 0x9a2a81: fn_009a2a81(c); return true;
    case 0x9a2a8b: fn_009a2a8b(c); return true;
    case 0x9a2a90: fn_009a2a90(c); return true;
    case 0x9a2aa4: fn_009a2aa4(c); return true;
    case 0x9a2aae: fn_009a2aae(c); return true;
    case 0x9a2ab0: fn_009a2ab0(c); return true;
    case 0x9a2ac4: fn_009a2ac4(c); return true;
    case 0x9a2ace: fn_009a2ace(c); return true;
    case 0x9a2ad0: fn_009a2ad0(c); return true;
    case 0x9a2ae1: fn_009a2ae1(c); return true;
    case 0x9a2aeb: fn_009a2aeb(c); return true;
    case 0x9a2af0: fn_009a2af0(c); return true;
    case 0x9a2b04: fn_009a2b04(c); return true;
    case 0x9a2b0e: fn_009a2b0e(c); return true;
    case 0x9a2b10: fn_009a2b10(c); return true;
    case 0x9a2b24: fn_009a2b24(c); return true;
    case 0x9a2b2e: fn_009a2b2e(c); return true;
    case 0x9a2b30: fn_009a2b30(c); return true;
    case 0x9a2b41: fn_009a2b41(c); return true;
    case 0x9a2b4b: fn_009a2b4b(c); return true;
    case 0x9a2b50: fn_009a2b50(c); return true;
    case 0x9a2b61: fn_009a2b61(c); return true;
    case 0x9a2b6b: fn_009a2b6b(c); return true;
    case 0x9a2b70: fn_009a2b70(c); return true;
    case 0x9a2b81: fn_009a2b81(c); return true;
    case 0x9a2b8b: fn_009a2b8b(c); return true;
    case 0x9a2b90: fn_009a2b90(c); return true;
    case 0x9a2ba1: fn_009a2ba1(c); return true;
    case 0x9a2bab: fn_009a2bab(c); return true;
    case 0x9a2bb0: fn_009a2bb0(c); return true;
    case 0x9a2bb5: fn_009a2bb5(c); return true;
    case 0x9a2bc0: fn_009a2bc0(c); return true;
    case 0x9a2bc5: fn_009a2bc5(c); return true;
    case 0x9a2bd0: fn_009a2bd0(c); return true;
    case 0x9a2bd5: fn_009a2bd5(c); return true;
    case 0x9a2be0: fn_009a2be0(c); return true;
    case 0x9a2be5: fn_009a2be5(c); return true;
    case 0x9a2bf0: fn_009a2bf0(c); return true;
    case 0x9a2bf5: fn_009a2bf5(c); return true;
    case 0x9a2c00: fn_009a2c00(c); return true;
    case 0x9a2c05: fn_009a2c05(c); return true;
    case 0x9a2c10: fn_009a2c10(c); return true;
    case 0x9a2c15: fn_009a2c15(c); return true;
    case 0x9a2c20: fn_009a2c20(c); return true;
    case 0x9a2c25: fn_009a2c25(c); return true;
    case 0x9a2c30: fn_009a2c30(c); return true;
    case 0x9a2c35: fn_009a2c35(c); return true;
    case 0x9a2c40: fn_009a2c40(c); return true;
    case 0x9a2c45: fn_009a2c45(c); return true;
    case 0x9a2c50: fn_009a2c50(c); return true;
    case 0x9a2c55: fn_009a2c55(c); return true;
    case 0x9a2c60: fn_009a2c60(c); return true;
    case 0x9a2c65: fn_009a2c65(c); return true;
    case 0x9a2c70: fn_009a2c70(c); return true;
    case 0x9a2c75: fn_009a2c75(c); return true;
    case 0x9a2c80: fn_009a2c80(c); return true;
    case 0x9a2c85: fn_009a2c85(c); return true;
    case 0x9a2c90: fn_009a2c90(c); return true;
    case 0x9a2c95: fn_009a2c95(c); return true;
    case 0x9a2ca0: fn_009a2ca0(c); return true;
    case 0x9a2ca5: fn_009a2ca5(c); return true;
    case 0x9a2cb0: fn_009a2cb0(c); return true;
    case 0x9a2cb5: fn_009a2cb5(c); return true;
    case 0x9a2cc0: fn_009a2cc0(c); return true;
    case 0x9a2cc5: fn_009a2cc5(c); return true;
    case 0x9a2cd0: fn_009a2cd0(c); return true;
    case 0x9a2cd5: fn_009a2cd5(c); return true;
    case 0x9a2ce0: fn_009a2ce0(c); return true;
    case 0x9a2ce5: fn_009a2ce5(c); return true;
    case 0x9a2cf0: fn_009a2cf0(c); return true;
    case 0x9a2cf5: fn_009a2cf5(c); return true;
    case 0x9a2d00: fn_009a2d00(c); return true;
    case 0x9a2d10: fn_009a2d10(c); return true;
    case 0x9a2d21: fn_009a2d21(c); return true;
    case 0x9a2d2b: fn_009a2d2b(c); return true;
    case 0x9a2d30: fn_009a2d30(c); return true;
    case 0x9a2d3a: fn_009a2d3a(c); return true;
    case 0x9a2d44: fn_009a2d44(c); return true;
    case 0x9a2d50: fn_009a2d50(c); return true;
    case 0x9a2d61: fn_009a2d61(c); return true;
    case 0x9a2d6b: fn_009a2d6b(c); return true;
    case 0x9a2d70: fn_009a2d70(c); return true;
    case 0x9a2d75: fn_009a2d75(c); return true;
    case 0x9a2d80: fn_009a2d80(c); return true;
    case 0x9a2d85: fn_009a2d85(c); return true;
    case 0x9a2d90: fn_009a2d90(c); return true;
    case 0x9a2d95: fn_009a2d95(c); return true;
    case 0x9a2da0: fn_009a2da0(c); return true;
    case 0x9a2da5: fn_009a2da5(c); return true;
    case 0x9a2db0: fn_009a2db0(c); return true;
    case 0x9a2db5: fn_009a2db5(c); return true;
    case 0x9a2dc0: fn_009a2dc0(c); return true;
    case 0x9a2dc5: fn_009a2dc5(c); return true;
    case 0x9a2dd0: fn_009a2dd0(c); return true;
    case 0x9a2dd5: fn_009a2dd5(c); return true;
    case 0x9a2de0: fn_009a2de0(c); return true;
    case 0x9a2de5: fn_009a2de5(c); return true;
    case 0x9a2df0: fn_009a2df0(c); return true;
    case 0x9a2df5: fn_009a2df5(c); return true;
    case 0x9a2e00: fn_009a2e00(c); return true;
    case 0x9a2e05: fn_009a2e05(c); return true;
    case 0x9a2e10: fn_009a2e10(c); return true;
    case 0x9a2e15: fn_009a2e15(c); return true;
    case 0x9a2e20: fn_009a2e20(c); return true;
    case 0x9a2e25: fn_009a2e25(c); return true;
    case 0x9a2e30: fn_009a2e30(c); return true;
    case 0x9a2e35: fn_009a2e35(c); return true;
    case 0x9a2e40: fn_009a2e40(c); return true;
    case 0x9a2e45: fn_009a2e45(c); return true;
    case 0x9a2e50: fn_009a2e50(c); return true;
    case 0x9a2e55: fn_009a2e55(c); return true;
    case 0x9a2e60: fn_009a2e60(c); return true;
    case 0x9a2e65: fn_009a2e65(c); return true;
    case 0x9a2e70: fn_009a2e70(c); return true;
    case 0x9a2e75: fn_009a2e75(c); return true;
    case 0x9a2e80: fn_009a2e80(c); return true;
    case 0x9a2e85: fn_009a2e85(c); return true;
    case 0x9a2e90: fn_009a2e90(c); return true;
    case 0x9a2e95: fn_009a2e95(c); return true;
    case 0x9a2ea0: fn_009a2ea0(c); return true;
    case 0x9a2ea5: fn_009a2ea5(c); return true;
    case 0x9a2eb0: fn_009a2eb0(c); return true;
    case 0x9a2eb5: fn_009a2eb5(c); return true;
    case 0x9a2ec0: fn_009a2ec0(c); return true;
    case 0x9a2ed0: fn_009a2ed0(c); return true;
    case 0x9a2ed5: fn_009a2ed5(c); return true;
    case 0x9a2ee0: fn_009a2ee0(c); return true;
    case 0x9a2ee5: fn_009a2ee5(c); return true;
    case 0x9a2ef0: fn_009a2ef0(c); return true;
    case 0x9a2ef5: fn_009a2ef5(c); return true;
    case 0x9a2f00: fn_009a2f00(c); return true;
    case 0x9a2f05: fn_009a2f05(c); return true;
    case 0x9a2f10: fn_009a2f10(c); return true;
    case 0x9a2f15: fn_009a2f15(c); return true;
    case 0x9a2f20: fn_009a2f20(c); return true;
    case 0x9a2f25: fn_009a2f25(c); return true;
    case 0x9a2f30: fn_009a2f30(c); return true;
    case 0x9a2f35: fn_009a2f35(c); return true;
    case 0x9a2f40: fn_009a2f40(c); return true;
    case 0x9a2f45: fn_009a2f45(c); return true;
    case 0x9a2f50: fn_009a2f50(c); return true;
    case 0x9a2f55: fn_009a2f55(c); return true;
    case 0x9a2f60: fn_009a2f60(c); return true;
    case 0x9a2f65: fn_009a2f65(c); return true;
    case 0x9a2f70: fn_009a2f70(c); return true;
    case 0x9a2f75: fn_009a2f75(c); return true;
    case 0x9a2f80: fn_009a2f80(c); return true;
    case 0x9a2f85: fn_009a2f85(c); return true;
    case 0x9a2f90: fn_009a2f90(c); return true;
    case 0x9a2f95: fn_009a2f95(c); return true;
    case 0x9a2fa0: fn_009a2fa0(c); return true;
    case 0x9a2fa5: fn_009a2fa5(c); return true;
    case 0x9a2fb0: fn_009a2fb0(c); return true;
    case 0x9a2fb5: fn_009a2fb5(c); return true;
    case 0x9a2fc0: fn_009a2fc0(c); return true;
    case 0x9a2fc5: fn_009a2fc5(c); return true;
    case 0x9a2fd0: fn_009a2fd0(c); return true;
    case 0x9a2fd5: fn_009a2fd5(c); return true;
    case 0x9a2fe0: fn_009a2fe0(c); return true;
    case 0x9a2fe5: fn_009a2fe5(c); return true;
    case 0x9a2ff0: fn_009a2ff0(c); return true;
    case 0x9a2ff5: fn_009a2ff5(c); return true;
    case 0x9a3000: fn_009a3000(c); return true;
    case 0x9a3005: fn_009a3005(c); return true;
    case 0x9a3010: fn_009a3010(c); return true;
    case 0x9a3015: fn_009a3015(c); return true;
    case 0x9a3020: fn_009a3020(c); return true;
    case 0x9a3030: fn_009a3030(c); return true;
    case 0x9a3044: fn_009a3044(c); return true;
    case 0x9a304e: fn_009a304e(c); return true;
    case 0x9a3050: fn_009a3050(c); return true;
    case 0x9a3055: fn_009a3055(c); return true;
    case 0x9a3060: fn_009a3060(c); return true;
    case 0x9a3065: fn_009a3065(c); return true;
    case 0x9a3070: fn_009a3070(c); return true;
    case 0x9a3075: fn_009a3075(c); return true;
    case 0x9a3080: fn_009a3080(c); return true;
    case 0x9a3085: fn_009a3085(c); return true;
    case 0x9a3090: fn_009a3090(c); return true;
    case 0x9a3095: fn_009a3095(c); return true;
    case 0x9a30a0: fn_009a30a0(c); return true;
    case 0x9a30a5: fn_009a30a5(c); return true;
    case 0x9a30b0: fn_009a30b0(c); return true;
    case 0x9a30b5: fn_009a30b5(c); return true;
    case 0x9a30c0: fn_009a30c0(c); return true;
    case 0x9a30c5: fn_009a30c5(c); return true;
    case 0x9a30d0: fn_009a30d0(c); return true;
    case 0x9a30d5: fn_009a30d5(c); return true;
    case 0x9a30e0: fn_009a30e0(c); return true;
    case 0x9a30e5: fn_009a30e5(c); return true;
    case 0x9a30f0: fn_009a30f0(c); return true;
    case 0x9a30f5: fn_009a30f5(c); return true;
    case 0x9a3100: fn_009a3100(c); return true;
    case 0x9a3105: fn_009a3105(c); return true;
    case 0x9a3110: fn_009a3110(c); return true;
    case 0x9a3115: fn_009a3115(c); return true;
    case 0x9a3120: fn_009a3120(c); return true;
    case 0x9a3125: fn_009a3125(c); return true;
    case 0x9a3130: fn_009a3130(c); return true;
    case 0x9a3135: fn_009a3135(c); return true;
    case 0x9a3140: fn_009a3140(c); return true;
    case 0x9a3145: fn_009a3145(c); return true;
    case 0x9a3150: fn_009a3150(c); return true;
    case 0x9a3155: fn_009a3155(c); return true;
    case 0x9a3160: fn_009a3160(c); return true;
    case 0x9a3165: fn_009a3165(c); return true;
    case 0x9a3170: fn_009a3170(c); return true;
    case 0x9a3175: fn_009a3175(c); return true;
    case 0x9a3180: fn_009a3180(c); return true;
    case 0x9a3185: fn_009a3185(c); return true;
    case 0x9a3190: fn_009a3190(c); return true;
    case 0x9a3195: fn_009a3195(c); return true;
    case 0x9a31a0: fn_009a31a0(c); return true;
    case 0x9a31b0: fn_009a31b0(c); return true;
    case 0x9a31c4: fn_009a31c4(c); return true;
    case 0x9a31ce: fn_009a31ce(c); return true;
    case 0x9a31d0: fn_009a31d0(c); return true;
    case 0x9a31d5: fn_009a31d5(c); return true;
    case 0x9a31e0: fn_009a31e0(c); return true;
    case 0x9a31e5: fn_009a31e5(c); return true;
    case 0x9a31f0: fn_009a31f0(c); return true;
    case 0x9a31f5: fn_009a31f5(c); return true;
    case 0x9a3200: fn_009a3200(c); return true;
    case 0x9a3205: fn_009a3205(c); return true;
    case 0x9a3210: fn_009a3210(c); return true;
    case 0x9a3215: fn_009a3215(c); return true;
    case 0x9a3220: fn_009a3220(c); return true;
    case 0x9a3225: fn_009a3225(c); return true;
    case 0x9a3230: fn_009a3230(c); return true;
    case 0x9a3235: fn_009a3235(c); return true;
    case 0x9a3240: fn_009a3240(c); return true;
    case 0x9a3245: fn_009a3245(c); return true;
    case 0x9a3250: fn_009a3250(c); return true;
    case 0x9a3255: fn_009a3255(c); return true;
    case 0x9a3260: fn_009a3260(c); return true;
    case 0x9a3265: fn_009a3265(c); return true;
    case 0x9a3270: fn_009a3270(c); return true;
    case 0x9a3275: fn_009a3275(c); return true;
    case 0x9a3280: fn_009a3280(c); return true;
    case 0x9a3285: fn_009a3285(c); return true;
    case 0x9a3290: fn_009a3290(c); return true;
    case 0x9a3295: fn_009a3295(c); return true;
    case 0x9a32a0: fn_009a32a0(c); return true;
    case 0x9a32a5: fn_009a32a5(c); return true;
    case 0x9a32b0: fn_009a32b0(c); return true;
    case 0x9a32b5: fn_009a32b5(c); return true;
    case 0x9a32c0: fn_009a32c0(c); return true;
    case 0x9a32c5: fn_009a32c5(c); return true;
    case 0x9a32d0: fn_009a32d0(c); return true;
    case 0x9a32d5: fn_009a32d5(c); return true;
    case 0x9a32e0: fn_009a32e0(c); return true;
    case 0x9a32e5: fn_009a32e5(c); return true;
    case 0x9a32f0: fn_009a32f0(c); return true;
    case 0x9a32f5: fn_009a32f5(c); return true;
    case 0x9a3300: fn_009a3300(c); return true;
    case 0x9a3305: fn_009a3305(c); return true;
    case 0x9a3310: fn_009a3310(c); return true;
    case 0x9a3315: fn_009a3315(c); return true;
    case 0x9a3320: fn_009a3320(c); return true;
    case 0x9a3330: fn_009a3330(c); return true;
    case 0x9a3335: fn_009a3335(c); return true;
    case 0x9a3340: fn_009a3340(c); return true;
    case 0x9a3345: fn_009a3345(c); return true;
    case 0x9a3350: fn_009a3350(c); return true;
    case 0x9a3355: fn_009a3355(c); return true;
    case 0x9a3360: fn_009a3360(c); return true;
    case 0x9a3365: fn_009a3365(c); return true;
    case 0x9a3370: fn_009a3370(c); return true;
    case 0x9a3375: fn_009a3375(c); return true;
    case 0x9a3380: fn_009a3380(c); return true;
    case 0x9a3385: fn_009a3385(c); return true;
    case 0x9a3390: fn_009a3390(c); return true;
    case 0x9a3395: fn_009a3395(c); return true;
    case 0x9a33a0: fn_009a33a0(c); return true;
    case 0x9a33a5: fn_009a33a5(c); return true;
    case 0x9a33b0: fn_009a33b0(c); return true;
    case 0x9a33b5: fn_009a33b5(c); return true;
    case 0x9a33c0: fn_009a33c0(c); return true;
    case 0x9a33c5: fn_009a33c5(c); return true;
    case 0x9a33d0: fn_009a33d0(c); return true;
    case 0x9a33d5: fn_009a33d5(c); return true;
    case 0x9a33e0: fn_009a33e0(c); return true;
    case 0x9a33e5: fn_009a33e5(c); return true;
    case 0x9a33f0: fn_009a33f0(c); return true;
    case 0x9a33f5: fn_009a33f5(c); return true;
    case 0x9a3400: fn_009a3400(c); return true;
    case 0x9a3405: fn_009a3405(c); return true;
    case 0x9a3410: fn_009a3410(c); return true;
    case 0x9a3415: fn_009a3415(c); return true;
    case 0x9a3420: fn_009a3420(c); return true;
    case 0x9a3425: fn_009a3425(c); return true;
    case 0x9a3430: fn_009a3430(c); return true;
    case 0x9a3435: fn_009a3435(c); return true;
    case 0x9a3440: fn_009a3440(c); return true;
    case 0x9a3445: fn_009a3445(c); return true;
    case 0x9a3450: fn_009a3450(c); return true;
    case 0x9a3455: fn_009a3455(c); return true;
    case 0x9a3460: fn_009a3460(c); return true;
    case 0x9a3465: fn_009a3465(c); return true;
    case 0x9a3470: fn_009a3470(c); return true;
    case 0x9a3475: fn_009a3475(c); return true;
    case 0x9a3480: fn_009a3480(c); return true;
    case 0x9a3490: fn_009a3490(c); return true;
    case 0x9a34a4: fn_009a34a4(c); return true;
    case 0x9a34ae: fn_009a34ae(c); return true;
    case 0x9a34b0: fn_009a34b0(c); return true;
    case 0x9a34c4: fn_009a34c4(c); return true;
    case 0x9a34ce: fn_009a34ce(c); return true;
    case 0x9a34d0: fn_009a34d0(c); return true;
    case 0x9a34e4: fn_009a34e4(c); return true;
    case 0x9a34ee: fn_009a34ee(c); return true;
    case 0x9a34f0: fn_009a34f0(c); return true;
    case 0x9a34f5: fn_009a34f5(c); return true;
    case 0x9a3500: fn_009a3500(c); return true;
    case 0x9a3505: fn_009a3505(c); return true;
    case 0x9a3510: fn_009a3510(c); return true;
    case 0x9a3515: fn_009a3515(c); return true;
    case 0x9a3520: fn_009a3520(c); return true;
    case 0x9a3525: fn_009a3525(c); return true;
    case 0x9a3530: fn_009a3530(c); return true;
    case 0x9a3535: fn_009a3535(c); return true;
    case 0x9a3540: fn_009a3540(c); return true;
    case 0x9a3545: fn_009a3545(c); return true;
    case 0x9a3550: fn_009a3550(c); return true;
    case 0x9a3555: fn_009a3555(c); return true;
    case 0x9a3560: fn_009a3560(c); return true;
    case 0x9a3565: fn_009a3565(c); return true;
    case 0x9a3570: fn_009a3570(c); return true;
    case 0x9a3575: fn_009a3575(c); return true;
    case 0x9a3580: fn_009a3580(c); return true;
    case 0x9a3585: fn_009a3585(c); return true;
    case 0x9a3590: fn_009a3590(c); return true;
    case 0x9a3595: fn_009a3595(c); return true;
    case 0x9a35a0: fn_009a35a0(c); return true;
    case 0x9a35a5: fn_009a35a5(c); return true;
    case 0x9a35b0: fn_009a35b0(c); return true;
    case 0x9a35b5: fn_009a35b5(c); return true;
    case 0x9a35c0: fn_009a35c0(c); return true;
    case 0x9a35c5: fn_009a35c5(c); return true;
    case 0x9a35d0: fn_009a35d0(c); return true;
    case 0x9a35d5: fn_009a35d5(c); return true;
    case 0x9a35e0: fn_009a35e0(c); return true;
    case 0x9a35e5: fn_009a35e5(c); return true;
    case 0x9a35f0: fn_009a35f0(c); return true;
    case 0x9a35f5: fn_009a35f5(c); return true;
    case 0x9a3600: fn_009a3600(c); return true;
    case 0x9a3605: fn_009a3605(c); return true;
    case 0x9a3610: fn_009a3610(c); return true;
    case 0x9a3615: fn_009a3615(c); return true;
    case 0x9a3620: fn_009a3620(c); return true;
    case 0x9a3625: fn_009a3625(c); return true;
    case 0x9a3630: fn_009a3630(c); return true;
    case 0x9a3635: fn_009a3635(c); return true;
    case 0x9a3640: fn_009a3640(c); return true;
    case 0x9a3650: fn_009a3650(c); return true;
    case 0x9a3655: fn_009a3655(c); return true;
    case 0x9a3660: fn_009a3660(c); return true;
    case 0x9a3665: fn_009a3665(c); return true;
    case 0x9a3670: fn_009a3670(c); return true;
    case 0x9a3675: fn_009a3675(c); return true;
    case 0x9a3680: fn_009a3680(c); return true;
    case 0x9a3685: fn_009a3685(c); return true;
    case 0x9a3690: fn_009a3690(c); return true;
    case 0x9a3695: fn_009a3695(c); return true;
    case 0x9a36a0: fn_009a36a0(c); return true;
    case 0x9a36a5: fn_009a36a5(c); return true;
    case 0x9a36b0: fn_009a36b0(c); return true;
    case 0x9a36b5: fn_009a36b5(c); return true;
    case 0x9a36c0: fn_009a36c0(c); return true;
    case 0x9a36c5: fn_009a36c5(c); return true;
    case 0x9a36d0: fn_009a36d0(c); return true;
    case 0x9a36d5: fn_009a36d5(c); return true;
    case 0x9a36e0: fn_009a36e0(c); return true;
    case 0x9a36e5: fn_009a36e5(c); return true;
    case 0x9a36f0: fn_009a36f0(c); return true;
    case 0x9a36f5: fn_009a36f5(c); return true;
    case 0x9a3700: fn_009a3700(c); return true;
    case 0x9a3705: fn_009a3705(c); return true;
    case 0x9a3710: fn_009a3710(c); return true;
    case 0x9a3715: fn_009a3715(c); return true;
    case 0x9a3720: fn_009a3720(c); return true;
    case 0x9a3725: fn_009a3725(c); return true;
    case 0x9a3730: fn_009a3730(c); return true;
    case 0x9a3735: fn_009a3735(c); return true;
    case 0x9a3740: fn_009a3740(c); return true;
    case 0x9a3745: fn_009a3745(c); return true;
    case 0x9a3750: fn_009a3750(c); return true;
    case 0x9a3755: fn_009a3755(c); return true;
    case 0x9a3760: fn_009a3760(c); return true;
    case 0x9a3765: fn_009a3765(c); return true;
    case 0x9a3770: fn_009a3770(c); return true;
    case 0x9a3775: fn_009a3775(c); return true;
    case 0x9a3780: fn_009a3780(c); return true;
    case 0x9a3785: fn_009a3785(c); return true;
    case 0x9a3790: fn_009a3790(c); return true;
    case 0x9a3795: fn_009a3795(c); return true;
    case 0x9a37a0: fn_009a37a0(c); return true;
    case 0x9a37b0: fn_009a37b0(c); return true;
    case 0x9a37b5: fn_009a37b5(c); return true;
    case 0x9a37c0: fn_009a37c0(c); return true;
    case 0x9a37c5: fn_009a37c5(c); return true;
    case 0x9a37d0: fn_009a37d0(c); return true;
    case 0x9a37d5: fn_009a37d5(c); return true;
    case 0x9a37e0: fn_009a37e0(c); return true;
    case 0x9a37e5: fn_009a37e5(c); return true;
    case 0x9a37f0: fn_009a37f0(c); return true;
    case 0x9a37f5: fn_009a37f5(c); return true;
    case 0x9a3800: fn_009a3800(c); return true;
    case 0x9a3805: fn_009a3805(c); return true;
    case 0x9a3810: fn_009a3810(c); return true;
    case 0x9a3815: fn_009a3815(c); return true;
    case 0x9a3820: fn_009a3820(c); return true;
    case 0x9a3825: fn_009a3825(c); return true;
    case 0x9a3830: fn_009a3830(c); return true;
    case 0x9a3835: fn_009a3835(c); return true;
    case 0x9a3840: fn_009a3840(c); return true;
    case 0x9a3845: fn_009a3845(c); return true;
    case 0x9a3850: fn_009a3850(c); return true;
    case 0x9a3855: fn_009a3855(c); return true;
    case 0x9a3860: fn_009a3860(c); return true;
    case 0x9a3865: fn_009a3865(c); return true;
    case 0x9a3870: fn_009a3870(c); return true;
    case 0x9a3875: fn_009a3875(c); return true;
    case 0x9a3880: fn_009a3880(c); return true;
    case 0x9a3885: fn_009a3885(c); return true;
    case 0x9a3890: fn_009a3890(c); return true;
    case 0x9a3895: fn_009a3895(c); return true;
    case 0x9a38a0: fn_009a38a0(c); return true;
    case 0x9a38a5: fn_009a38a5(c); return true;
    case 0x9a38b0: fn_009a38b0(c); return true;
    case 0x9a38b5: fn_009a38b5(c); return true;
    case 0x9a38c0: fn_009a38c0(c); return true;
    case 0x9a38c5: fn_009a38c5(c); return true;
    case 0x9a38d0: fn_009a38d0(c); return true;
    case 0x9a38d5: fn_009a38d5(c); return true;
    case 0x9a38e0: fn_009a38e0(c); return true;
    case 0x9a38e5: fn_009a38e5(c); return true;
    case 0x9a38f0: fn_009a38f0(c); return true;
    case 0x9a38f5: fn_009a38f5(c); return true;
    case 0x9a3900: fn_009a3900(c); return true;
    case 0x9a3910: fn_009a3910(c); return true;
    case 0x9a3924: fn_009a3924(c); return true;
    case 0x9a392e: fn_009a392e(c); return true;
    case 0x9a3930: fn_009a3930(c); return true;
    case 0x9a3944: fn_009a3944(c); return true;
    case 0x9a394e: fn_009a394e(c); return true;
    case 0x9a3950: fn_009a3950(c); return true;
    case 0x9a3964: fn_009a3964(c); return true;
    case 0x9a396e: fn_009a396e(c); return true;
    case 0x9a3970: fn_009a3970(c); return true;
    case 0x9a3984: fn_009a3984(c); return true;
    case 0x9a398e: fn_009a398e(c); return true;
    case 0x9a3990: fn_009a3990(c); return true;
    case 0x9a3995: fn_009a3995(c); return true;
    case 0x9a39a0: fn_009a39a0(c); return true;
    case 0x9a39a5: fn_009a39a5(c); return true;
    case 0x9a39b0: fn_009a39b0(c); return true;
    case 0x9a39b5: fn_009a39b5(c); return true;
    case 0x9a39c0: fn_009a39c0(c); return true;
    case 0x9a39c5: fn_009a39c5(c); return true;
    case 0x9a39d0: fn_009a39d0(c); return true;
    case 0x9a39d5: fn_009a39d5(c); return true;
    case 0x9a39e0: fn_009a39e0(c); return true;
    case 0x9a39e5: fn_009a39e5(c); return true;
    case 0x9a39f0: fn_009a39f0(c); return true;
    case 0x9a39f5: fn_009a39f5(c); return true;
    case 0x9a3a00: fn_009a3a00(c); return true;
    case 0x9a3a05: fn_009a3a05(c); return true;
    case 0x9a3a10: fn_009a3a10(c); return true;
    case 0x9a3a15: fn_009a3a15(c); return true;
    case 0x9a3a20: fn_009a3a20(c); return true;
    case 0x9a3a25: fn_009a3a25(c); return true;
    case 0x9a3a30: fn_009a3a30(c); return true;
    case 0x9a3a35: fn_009a3a35(c); return true;
    case 0x9a3a40: fn_009a3a40(c); return true;
    case 0x9a3a45: fn_009a3a45(c); return true;
    case 0x9a3a50: fn_009a3a50(c); return true;
    case 0x9a3a55: fn_009a3a55(c); return true;
    case 0x9a3a60: fn_009a3a60(c); return true;
    case 0x9a3a65: fn_009a3a65(c); return true;
    case 0x9a3a70: fn_009a3a70(c); return true;
    case 0x9a3a75: fn_009a3a75(c); return true;
    case 0x9a3a80: fn_009a3a80(c); return true;
    case 0x9a3a85: fn_009a3a85(c); return true;
    case 0x9a3a90: fn_009a3a90(c); return true;
    case 0x9a3a95: fn_009a3a95(c); return true;
    case 0x9a3aa0: fn_009a3aa0(c); return true;
    case 0x9a3aa5: fn_009a3aa5(c); return true;
    case 0x9a3ab0: fn_009a3ab0(c); return true;
    case 0x9a3ab5: fn_009a3ab5(c); return true;
    case 0x9a3ac0: fn_009a3ac0(c); return true;
    case 0x9a3ac5: fn_009a3ac5(c); return true;
    case 0x9a3ad0: fn_009a3ad0(c); return true;
    case 0x9a3ad5: fn_009a3ad5(c); return true;
    case 0x9a3ae0: fn_009a3ae0(c); return true;
    case 0x9a3af0: fn_009a3af0(c); return true;
    case 0x9a3af5: fn_009a3af5(c); return true;
    case 0x9a3b00: fn_009a3b00(c); return true;
    case 0x9a3b05: fn_009a3b05(c); return true;
    case 0x9a3b10: fn_009a3b10(c); return true;
    case 0x9a3b15: fn_009a3b15(c); return true;
    case 0x9a3b20: fn_009a3b20(c); return true;
    case 0x9a3b25: fn_009a3b25(c); return true;
    case 0x9a3b30: fn_009a3b30(c); return true;
    case 0x9a3b35: fn_009a3b35(c); return true;
    case 0x9a3b40: fn_009a3b40(c); return true;
    case 0x9a3b45: fn_009a3b45(c); return true;
    case 0x9a3b50: fn_009a3b50(c); return true;
    case 0x9a3b55: fn_009a3b55(c); return true;
    case 0x9a3b60: fn_009a3b60(c); return true;
    case 0x9a3b65: fn_009a3b65(c); return true;
    case 0x9a3b70: fn_009a3b70(c); return true;
    case 0x9a3b75: fn_009a3b75(c); return true;
    case 0x9a3b80: fn_009a3b80(c); return true;
    case 0x9a3b85: fn_009a3b85(c); return true;
    case 0x9a3b90: fn_009a3b90(c); return true;
    case 0x9a3b95: fn_009a3b95(c); return true;
    case 0x9a3ba0: fn_009a3ba0(c); return true;
    case 0x9a3ba5: fn_009a3ba5(c); return true;
    case 0x9a3bb0: fn_009a3bb0(c); return true;
    case 0x9a3bb5: fn_009a3bb5(c); return true;
    case 0x9a3bc0: fn_009a3bc0(c); return true;
    case 0x9a3bc5: fn_009a3bc5(c); return true;
    case 0x9a3bd0: fn_009a3bd0(c); return true;
    case 0x9a3bd5: fn_009a3bd5(c); return true;
    case 0x9a3be0: fn_009a3be0(c); return true;
    case 0x9a3be5: fn_009a3be5(c); return true;
    case 0x9a3bf0: fn_009a3bf0(c); return true;
    case 0x9a3bf5: fn_009a3bf5(c); return true;
    case 0x9a3c00: fn_009a3c00(c); return true;
    case 0x9a3c05: fn_009a3c05(c); return true;
    case 0x9a3c10: fn_009a3c10(c); return true;
    case 0x9a3c15: fn_009a3c15(c); return true;
    case 0x9a3c20: fn_009a3c20(c); return true;
    case 0x9a3c25: fn_009a3c25(c); return true;
    case 0x9a3c30: fn_009a3c30(c); return true;
    case 0x9a3c35: fn_009a3c35(c); return true;
    case 0x9a3c40: fn_009a3c40(c); return true;
    case 0x9a3c50: fn_009a3c50(c); return true;
    case 0x9a3c64: fn_009a3c64(c); return true;
    case 0x9a3c6e: fn_009a3c6e(c); return true;
    case 0x9a3c70: fn_009a3c70(c); return true;
    case 0x9a3c81: fn_009a3c81(c); return true;
    case 0x9a3c8b: fn_009a3c8b(c); return true;
    case 0x9a3c90: fn_009a3c90(c); return true;
    case 0x9a3ca4: fn_009a3ca4(c); return true;
    case 0x9a3cae: fn_009a3cae(c); return true;
    case 0x9a3cb0: fn_009a3cb0(c); return true;
    case 0x9a3cc4: fn_009a3cc4(c); return true;
    case 0x9a3cce: fn_009a3cce(c); return true;
    case 0x9a3cd0: fn_009a3cd0(c); return true;
    case 0x9a3cd5: fn_009a3cd5(c); return true;
    case 0x9a3ce0: fn_009a3ce0(c); return true;
    case 0x9a3ce5: fn_009a3ce5(c); return true;
    case 0x9a3cf0: fn_009a3cf0(c); return true;
    case 0x9a3cf5: fn_009a3cf5(c); return true;
    case 0x9a3d00: fn_009a3d00(c); return true;
    case 0x9a3d05: fn_009a3d05(c); return true;
    case 0x9a3d10: fn_009a3d10(c); return true;
    case 0x9a3d15: fn_009a3d15(c); return true;
    case 0x9a3d20: fn_009a3d20(c); return true;
    case 0x9a3d25: fn_009a3d25(c); return true;
    case 0x9a3d30: fn_009a3d30(c); return true;
    case 0x9a3d35: fn_009a3d35(c); return true;
    case 0x9a3d40: fn_009a3d40(c); return true;
    case 0x9a3d45: fn_009a3d45(c); return true;
    case 0x9a3d50: fn_009a3d50(c); return true;
    case 0x9a3d55: fn_009a3d55(c); return true;
    case 0x9a3d60: fn_009a3d60(c); return true;
    case 0x9a3d65: fn_009a3d65(c); return true;
    case 0x9a3d70: fn_009a3d70(c); return true;
    case 0x9a3d75: fn_009a3d75(c); return true;
    case 0x9a3d80: fn_009a3d80(c); return true;
    case 0x9a3d85: fn_009a3d85(c); return true;
    case 0x9a3d90: fn_009a3d90(c); return true;
    case 0x9a3d95: fn_009a3d95(c); return true;
    case 0x9a3da0: fn_009a3da0(c); return true;
    case 0x9a3da5: fn_009a3da5(c); return true;
    case 0x9a3db0: fn_009a3db0(c); return true;
    case 0x9a3db5: fn_009a3db5(c); return true;
    case 0x9a3dc0: fn_009a3dc0(c); return true;
    case 0x9a3dc5: fn_009a3dc5(c); return true;
    case 0x9a3dd0: fn_009a3dd0(c); return true;
    case 0x9a3dd5: fn_009a3dd5(c); return true;
    case 0x9a3de0: fn_009a3de0(c); return true;
    case 0x9a3de5: fn_009a3de5(c); return true;
    case 0x9a3df0: fn_009a3df0(c); return true;
    case 0x9a3df5: fn_009a3df5(c); return true;
    case 0x9a3e00: fn_009a3e00(c); return true;
    case 0x9a3e05: fn_009a3e05(c); return true;
    case 0x9a3e10: fn_009a3e10(c); return true;
    case 0x9a3e15: fn_009a3e15(c); return true;
    case 0x9a3e20: fn_009a3e20(c); return true;
    case 0x9a3e30: fn_009a3e30(c); return true;
    case 0x9a3e41: fn_009a3e41(c); return true;
    case 0x9a3e4b: fn_009a3e4b(c); return true;
    case 0x9a3e50: fn_009a3e50(c); return true;
    case 0x9a3e55: fn_009a3e55(c); return true;
    case 0x9a3e60: fn_009a3e60(c); return true;
    case 0x9a3e65: fn_009a3e65(c); return true;
    case 0x9a3e70: fn_009a3e70(c); return true;
    case 0x9a3e75: fn_009a3e75(c); return true;
    case 0x9a3e80: fn_009a3e80(c); return true;
    case 0x9a3e85: fn_009a3e85(c); return true;
    case 0x9a3e90: fn_009a3e90(c); return true;
    case 0x9a3e95: fn_009a3e95(c); return true;
    case 0x9a3ea0: fn_009a3ea0(c); return true;
    case 0x9a3ea5: fn_009a3ea5(c); return true;
    case 0x9a3eb0: fn_009a3eb0(c); return true;
    case 0x9a3eb5: fn_009a3eb5(c); return true;
    case 0x9a3ec0: fn_009a3ec0(c); return true;
    case 0x9a3ec5: fn_009a3ec5(c); return true;
    case 0x9a3ed0: fn_009a3ed0(c); return true;
    case 0x9a3ed5: fn_009a3ed5(c); return true;
    case 0x9a3ee0: fn_009a3ee0(c); return true;
    case 0x9a3ee5: fn_009a3ee5(c); return true;
    case 0x9a3ef0: fn_009a3ef0(c); return true;
    case 0x9a3ef5: fn_009a3ef5(c); return true;
    case 0x9a3f00: fn_009a3f00(c); return true;
    case 0x9a3f05: fn_009a3f05(c); return true;
    case 0x9a3f10: fn_009a3f10(c); return true;
    case 0x9a3f15: fn_009a3f15(c); return true;
    case 0x9a3f20: fn_009a3f20(c); return true;
    case 0x9a3f25: fn_009a3f25(c); return true;
    case 0x9a3f30: fn_009a3f30(c); return true;
    case 0x9a3f35: fn_009a3f35(c); return true;
    case 0x9a3f40: fn_009a3f40(c); return true;
    case 0x9a3f45: fn_009a3f45(c); return true;
    case 0x9a3f50: fn_009a3f50(c); return true;
    case 0x9a3f55: fn_009a3f55(c); return true;
    case 0x9a3f60: fn_009a3f60(c); return true;
    case 0x9a3f65: fn_009a3f65(c); return true;
    case 0x9a3f70: fn_009a3f70(c); return true;
    case 0x9a3f75: fn_009a3f75(c); return true;
    case 0x9a3f80: fn_009a3f80(c); return true;
    case 0x9a3f85: fn_009a3f85(c); return true;
    case 0x9a3f90: fn_009a3f90(c); return true;
    case 0x9a3f95: fn_009a3f95(c); return true;
    case 0x9a3fa0: fn_009a3fa0(c); return true;
    case 0x9a3fb0: fn_009a3fb0(c); return true;
    case 0x9a3fba: fn_009a3fba(c); return true;
    case 0x9a3fc0: fn_009a3fc0(c); return true;
    case 0x9a3fc5: fn_009a3fc5(c); return true;
    case 0x9a3fd0: fn_009a3fd0(c); return true;
    case 0x9a3fd5: fn_009a3fd5(c); return true;
    case 0x9a3fe0: fn_009a3fe0(c); return true;
    case 0x9a3fe5: fn_009a3fe5(c); return true;
    case 0x9a3ff0: fn_009a3ff0(c); return true;
    case 0x9a3ff5: fn_009a3ff5(c); return true;
    case 0x9a4000: fn_009a4000(c); return true;
    case 0x9a4005: fn_009a4005(c); return true;
    case 0x9a4010: fn_009a4010(c); return true;
    case 0x9a4015: fn_009a4015(c); return true;
    case 0x9a4020: fn_009a4020(c); return true;
    case 0x9a4025: fn_009a4025(c); return true;
    case 0x9a4030: fn_009a4030(c); return true;
    case 0x9a4035: fn_009a4035(c); return true;
    case 0x9a4040: fn_009a4040(c); return true;
    case 0x9a4045: fn_009a4045(c); return true;
    case 0x9a4050: fn_009a4050(c); return true;
    case 0x9a4055: fn_009a4055(c); return true;
    case 0x9a4060: fn_009a4060(c); return true;
    case 0x9a4065: fn_009a4065(c); return true;
    case 0x9a4070: fn_009a4070(c); return true;
    case 0x9a4075: fn_009a4075(c); return true;
    case 0x9a4080: fn_009a4080(c); return true;
    case 0x9a4085: fn_009a4085(c); return true;
    case 0x9a4090: fn_009a4090(c); return true;
    case 0x9a4095: fn_009a4095(c); return true;
    case 0x9a40a0: fn_009a40a0(c); return true;
    case 0x9a40a5: fn_009a40a5(c); return true;
    case 0x9a40b0: fn_009a40b0(c); return true;
    case 0x9a40b5: fn_009a40b5(c); return true;
    case 0x9a40c0: fn_009a40c0(c); return true;
    case 0x9a40c5: fn_009a40c5(c); return true;
    case 0x9a40d0: fn_009a40d0(c); return true;
    case 0x9a40d5: fn_009a40d5(c); return true;
    case 0x9a40e0: fn_009a40e0(c); return true;
    case 0x9a40e5: fn_009a40e5(c); return true;
    case 0x9a40f0: fn_009a40f0(c); return true;
    case 0x9a40f5: fn_009a40f5(c); return true;
    case 0x9a4100: fn_009a4100(c); return true;
    case 0x9a4105: fn_009a4105(c); return true;
    case 0x9a4110: fn_009a4110(c); return true;
    case 0x9a4120: fn_009a4120(c); return true;
    case 0x9a4125: fn_009a4125(c); return true;
    case 0x9a4130: fn_009a4130(c); return true;
    case 0x9a4135: fn_009a4135(c); return true;
    case 0x9a4140: fn_009a4140(c); return true;
    case 0x9a4145: fn_009a4145(c); return true;
    case 0x9a4150: fn_009a4150(c); return true;
    case 0x9a4155: fn_009a4155(c); return true;
    case 0x9a4160: fn_009a4160(c); return true;
    case 0x9a4165: fn_009a4165(c); return true;
    case 0x9a4170: fn_009a4170(c); return true;
    case 0x9a4175: fn_009a4175(c); return true;
    case 0x9a4180: fn_009a4180(c); return true;
    case 0x9a4185: fn_009a4185(c); return true;
    case 0x9a4190: fn_009a4190(c); return true;
    case 0x9a4195: fn_009a4195(c); return true;
    case 0x9a41a0: fn_009a41a0(c); return true;
    case 0x9a41a5: fn_009a41a5(c); return true;
    case 0x9a41b0: fn_009a41b0(c); return true;
    case 0x9a41b5: fn_009a41b5(c); return true;
    case 0x9a41c0: fn_009a41c0(c); return true;
    case 0x9a41c5: fn_009a41c5(c); return true;
    case 0x9a41d0: fn_009a41d0(c); return true;
    case 0x9a41d5: fn_009a41d5(c); return true;
    case 0x9a41e0: fn_009a41e0(c); return true;
    case 0x9a41e5: fn_009a41e5(c); return true;
    case 0x9a41f0: fn_009a41f0(c); return true;
    case 0x9a41f5: fn_009a41f5(c); return true;
    case 0x9a4200: fn_009a4200(c); return true;
    case 0x9a4205: fn_009a4205(c); return true;
    case 0x9a4210: fn_009a4210(c); return true;
    case 0x9a4215: fn_009a4215(c); return true;
    case 0x9a4220: fn_009a4220(c); return true;
    case 0x9a4225: fn_009a4225(c); return true;
    case 0x9a4230: fn_009a4230(c); return true;
    case 0x9a4235: fn_009a4235(c); return true;
    case 0x9a4240: fn_009a4240(c); return true;
    case 0x9a4245: fn_009a4245(c); return true;
    case 0x9a4250: fn_009a4250(c); return true;
    case 0x9a4255: fn_009a4255(c); return true;
    case 0x9a4260: fn_009a4260(c); return true;
    case 0x9a4265: fn_009a4265(c); return true;
    case 0x9a4270: fn_009a4270(c); return true;
    case 0x9a4280: fn_009a4280(c); return true;
    case 0x9a4290: fn_009a4290(c); return true;
    case 0x9a42a4: fn_009a42a4(c); return true;
    case 0x9a42ae: fn_009a42ae(c); return true;
    case 0x9a42b0: fn_009a42b0(c); return true;
    case 0x9a42c4: fn_009a42c4(c); return true;
    case 0x9a42ce: fn_009a42ce(c); return true;
    case 0x9a42d0: fn_009a42d0(c); return true;
    case 0x9a42e4: fn_009a42e4(c); return true;
    case 0x9a42ee: fn_009a42ee(c); return true;
    case 0x9a42f0: fn_009a42f0(c); return true;
    case 0x9a4304: fn_009a4304(c); return true;
    case 0x9a430e: fn_009a430e(c); return true;
    case 0x9a4310: fn_009a4310(c); return true;
    case 0x9a4324: fn_009a4324(c); return true;
    case 0x9a432e: fn_009a432e(c); return true;
    case 0x9a4330: fn_009a4330(c); return true;
    case 0x9a4344: fn_009a4344(c); return true;
    case 0x9a434e: fn_009a434e(c); return true;
    case 0x9a4350: fn_009a4350(c); return true;
    case 0x9a4364: fn_009a4364(c); return true;
    case 0x9a436e: fn_009a436e(c); return true;
    case 0x9a4370: fn_009a4370(c); return true;
    case 0x9a4384: fn_009a4384(c); return true;
    case 0x9a438e: fn_009a438e(c); return true;
    case 0x9a4390: fn_009a4390(c); return true;
    case 0x9a43a4: fn_009a43a4(c); return true;
    case 0x9a43ae: fn_009a43ae(c); return true;
    case 0x9a43b0: fn_009a43b0(c); return true;
    case 0x9a43c4: fn_009a43c4(c); return true;
    case 0x9a43ce: fn_009a43ce(c); return true;
    case 0x9a43d0: fn_009a43d0(c); return true;
    case 0x9a43e4: fn_009a43e4(c); return true;
    case 0x9a43ee: fn_009a43ee(c); return true;
    case 0x9a43f0: fn_009a43f0(c); return true;
    case 0x9a4404: fn_009a4404(c); return true;
    case 0x9a440e: fn_009a440e(c); return true;
    case 0x9a4410: fn_009a4410(c); return true;
    case 0x9a4424: fn_009a4424(c); return true;
    case 0x9a442e: fn_009a442e(c); return true;
    case 0x9a4430: fn_009a4430(c); return true;
    case 0x9a4444: fn_009a4444(c); return true;
    case 0x9a444e: fn_009a444e(c); return true;
    case 0x9a4450: fn_009a4450(c); return true;
    case 0x9a4461: fn_009a4461(c); return true;
    case 0x9a446b: fn_009a446b(c); return true;
    case 0x9a4470: fn_009a4470(c); return true;
    case 0x9a4488: fn_009a4488(c); return true;
    case 0x9a4492: fn_009a4492(c); return true;
    case 0x9a44a0: fn_009a44a0(c); return true;
    case 0x9a44aa: fn_009a44aa(c); return true;
    case 0x9a44b4: fn_009a44b4(c); return true;
    case 0x9a44c0: fn_009a44c0(c); return true;
    case 0x9a44ca: fn_009a44ca(c); return true;
    case 0x9a44d4: fn_009a44d4(c); return true;
    case 0x9a44e0: fn_009a44e0(c); return true;
    case 0x9a44ea: fn_009a44ea(c); return true;
    case 0x9a44f4: fn_009a44f4(c); return true;
    case 0x9a4500: fn_009a4500(c); return true;
    case 0x9a450a: fn_009a450a(c); return true;
    case 0x9a4514: fn_009a4514(c); return true;
    case 0x9a4520: fn_009a4520(c); return true;
    case 0x9a452a: fn_009a452a(c); return true;
    case 0x9a4534: fn_009a4534(c); return true;
    case 0x9a4540: fn_009a4540(c); return true;
    case 0x9a4545: fn_009a4545(c); return true;
    case 0x9a4550: fn_009a4550(c); return true;
    case 0x9a4555: fn_009a4555(c); return true;
    case 0x9a4560: fn_009a4560(c); return true;
    case 0x9a4565: fn_009a4565(c); return true;
    case 0x9a4570: fn_009a4570(c); return true;
    case 0x9a4575: fn_009a4575(c); return true;
    case 0x9a4580: fn_009a4580(c); return true;
    case 0x9a4585: fn_009a4585(c); return true;
    case 0x9a4590: fn_009a4590(c); return true;
    case 0x9a4595: fn_009a4595(c); return true;
    case 0x9a45a0: fn_009a45a0(c); return true;
    case 0x9a45a5: fn_009a45a5(c); return true;
    case 0x9a45b0: fn_009a45b0(c); return true;
    case 0x9a45b5: fn_009a45b5(c); return true;
    case 0x9a45c0: fn_009a45c0(c); return true;
    case 0x9a45c5: fn_009a45c5(c); return true;
    case 0x9a45d0: fn_009a45d0(c); return true;
    default: return false;
    }
}
