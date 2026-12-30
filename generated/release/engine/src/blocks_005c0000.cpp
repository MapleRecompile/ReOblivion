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
__attribute__((noinline)) void fn_009c0000(X86 *RECOMP_CTX c) {
    {   /* 009c0000 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c0005u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9c0000u; recomp_jump(c, 0x9c0005u); return;
}
__attribute__((noinline)) void fn_009c0005(X86 *RECOMP_CTX c) {
    wr32(0xae4178u, (uint32_t)(c->r[0]));  /* 009c0005 MOV dword ptr [0xae4178],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c000a RET */
}
__attribute__((noinline)) void fn_009c0010(X86 *RECOMP_CTX c) {
    {   /* 009c0010 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c0015u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9c0010u; recomp_jump(c, 0x9c0015u); return;
}
__attribute__((noinline)) void fn_009c0015(X86 *RECOMP_CTX c) {
    wr32(0xae41d0u, (uint32_t)(c->r[0]));  /* 009c0015 MOV dword ptr [0xae41d0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c001a RET */
}
__attribute__((noinline)) void fn_009c0020(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae41d8u;  /* 009c0020 MOV ECX,0xae41d8 */
    c->eip = 0x9c0025u; recomp_jump(c, 0x6f0c20u); return;  /* 009c0025 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009c0030(X86 *RECOMP_CTX c) {
    {   /* 009c0030 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c0032 PUSH 0xa2d814 */
        uint32_t v_ = 0xa2d814u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae41c0u;  /* 009c0037 MOV ECX,0xae41c0 */
    {   /* 009c003c CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c0041u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9c003cu; recomp_jump(c, 0x9c0041u); return;
}
__attribute__((noinline)) void fn_009c0041(X86 *RECOMP_CTX c) {
    {   /* 009c0041 PUSH 0x9e86b0 */
        uint32_t v_ = 0x9e86b0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c0046 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9c004bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9c0046u; recomp_jump(c, 0x9c004bu); return;
}
__attribute__((noinline)) void fn_009c004b(X86 *RECOMP_CTX c) {
    {   /* 009c004b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c004c RET */
}
__attribute__((noinline)) void fn_009c0050(X86 *RECOMP_CTX c) {
    {   /* 009c0050 PUSH 0x3e800000 */
        uint32_t v_ = 0x3e800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c0055 PUSH 0xa2d834 */
        uint32_t v_ = 0xa2d834u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae4198u;  /* 009c005a MOV ECX,0xae4198 */
    {   /* 009c005f CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c0064u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9c005fu; recomp_jump(c, 0x9c0064u); return;
}
__attribute__((noinline)) void fn_009c0064(X86 *RECOMP_CTX c) {
    {   /* 009c0064 PUSH 0x9e86c0 */
        uint32_t v_ = 0x9e86c0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c0069 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9c006eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9c0069u; recomp_jump(c, 0x9c006eu); return;
}
__attribute__((noinline)) void fn_009c006e(X86 *RECOMP_CTX c) {
    {   /* 009c006e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c006f RET */
}
__attribute__((noinline)) void fn_009c0070(X86 *RECOMP_CTX c) {
    {   /* 009c0070 PUSH 0x3f000000 */
        uint32_t v_ = 0x3f000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c0075 PUSH 0xa2d854 */
        uint32_t v_ = 0xa2d854u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae4190u;  /* 009c007a MOV ECX,0xae4190 */
    {   /* 009c007f CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c0084u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9c007fu; recomp_jump(c, 0x9c0084u); return;
}
__attribute__((noinline)) void fn_009c0084(X86 *RECOMP_CTX c) {
    {   /* 009c0084 PUSH 0x9e86d0 */
        uint32_t v_ = 0x9e86d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c0089 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9c008eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9c0089u; recomp_jump(c, 0x9c008eu); return;
}
__attribute__((noinline)) void fn_009c008e(X86 *RECOMP_CTX c) {
    {   /* 009c008e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c008f RET */
}
__attribute__((noinline)) void fn_009c0090(X86 *RECOMP_CTX c) {
    {   /* 009c0090 PUSH 0x447a0000 */
        uint32_t v_ = 0x447a0000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c0095 PUSH 0xa2d874 */
        uint32_t v_ = 0xa2d874u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae417cu;  /* 009c009a MOV ECX,0xae417c */
    {   /* 009c009f CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c00a4u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9c009fu; recomp_jump(c, 0x9c00a4u); return;
}
__attribute__((noinline)) void fn_009c00a4(X86 *RECOMP_CTX c) {
    {   /* 009c00a4 PUSH 0x9e86e0 */
        uint32_t v_ = 0x9e86e0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c00a9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9c00aeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9c00a9u; recomp_jump(c, 0x9c00aeu); return;
}
__attribute__((noinline)) void fn_009c00ae(X86 *RECOMP_CTX c) {
    {   /* 009c00ae POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c00af RET */
}
__attribute__((noinline)) void fn_009c00b0(X86 *RECOMP_CTX c) {
    {   /* 009c00b0 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c00b2 PUSH 0xa2d894 */
        uint32_t v_ = 0xa2d894u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae4158u;  /* 009c00b7 MOV ECX,0xae4158 */
    {   /* 009c00bc CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c00c1u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9c00bcu; recomp_jump(c, 0x9c00c1u); return;
}
__attribute__((noinline)) void fn_009c00c1(X86 *RECOMP_CTX c) {
    {   /* 009c00c1 PUSH 0x9e86f0 */
        uint32_t v_ = 0x9e86f0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c00c6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9c00cbu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9c00c6u; recomp_jump(c, 0x9c00cbu); return;
}
__attribute__((noinline)) void fn_009c00cb(X86 *RECOMP_CTX c) {
    {   /* 009c00cb POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c00cc RET */
}
__attribute__((noinline)) void fn_009c00d0(X86 *RECOMP_CTX c) {
    {   /* 009c00d0 PUSH 0x3f000000 */
        uint32_t v_ = 0x3f000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c00d5 PUSH 0xa2d8b4 */
        uint32_t v_ = 0xa2d8b4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae41a0u;  /* 009c00da MOV ECX,0xae41a0 */
    {   /* 009c00df CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c00e4u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9c00dfu; recomp_jump(c, 0x9c00e4u); return;
}
__attribute__((noinline)) void fn_009c00e4(X86 *RECOMP_CTX c) {
    {   /* 009c00e4 PUSH 0x9e8700 */
        uint32_t v_ = 0x9e8700u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c00e9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9c00eeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9c00e9u; recomp_jump(c, 0x9c00eeu); return;
}
__attribute__((noinline)) void fn_009c00ee(X86 *RECOMP_CTX c) {
    {   /* 009c00ee POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c00ef RET */
}
__attribute__((noinline)) void fn_009c00f0(X86 *RECOMP_CTX c) {
    {   /* 009c00f0 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c00f5 PUSH 0xa2d8d4 */
        uint32_t v_ = 0xa2d8d4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae41e0u;  /* 009c00fa MOV ECX,0xae41e0 */
    {   /* 009c00ff CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c0104u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9c00ffu; recomp_jump(c, 0x9c0104u); return;
}
__attribute__((noinline)) void fn_009c0104(X86 *RECOMP_CTX c) {
    {   /* 009c0104 PUSH 0x9e8710 */
        uint32_t v_ = 0x9e8710u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c0109 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9c010eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9c0109u; recomp_jump(c, 0x9c010eu); return;
}
__attribute__((noinline)) void fn_009c010e(X86 *RECOMP_CTX c) {
    {   /* 009c010e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c010f RET */
}
__attribute__((noinline)) void fn_009c0110(X86 *RECOMP_CTX c) {
    {   /* 009c0110 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c0112 PUSH 0xa2d8f8 */
        uint32_t v_ = 0xa2d8f8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae41b0u;  /* 009c0117 MOV ECX,0xae41b0 */
    {   /* 009c011c CALL 0x4042f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c0121u);
        recomp_call(c, 0x4042f0u);
    }
    c->eip = 0x9c011cu; recomp_jump(c, 0x9c0121u); return;
}
__attribute__((noinline)) void fn_009c0121(X86 *RECOMP_CTX c) {
    {   /* 009c0121 PUSH 0x9e8720 */
        uint32_t v_ = 0x9e8720u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c0126 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9c012bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9c0126u; recomp_jump(c, 0x9c012bu); return;
}
__attribute__((noinline)) void fn_009c012b(X86 *RECOMP_CTX c) {
    {   /* 009c012b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c012c RET */
}
__attribute__((noinline)) void fn_009c0130(X86 *RECOMP_CTX c) {
    {   /* 009c0130 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c0135u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9c0130u; recomp_jump(c, 0x9c0135u); return;
}
__attribute__((noinline)) void fn_009c0135(X86 *RECOMP_CTX c) {
    wr32(0xae4214u, (uint32_t)(c->r[0]));  /* 009c0135 MOV dword ptr [0xae4214],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c013a RET */
}
__attribute__((noinline)) void fn_009c0140(X86 *RECOMP_CTX c) {
    {   /* 009c0140 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c0145u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9c0140u; recomp_jump(c, 0x9c0145u); return;
}
__attribute__((noinline)) void fn_009c0145(X86 *RECOMP_CTX c) {
    wr32(0xae41f8u, (uint32_t)(c->r[0]));  /* 009c0145 MOV dword ptr [0xae41f8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c014a RET */
}
__attribute__((noinline)) void fn_009c0150(X86 *RECOMP_CTX c) {
    {   /* 009c0150 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c0155u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9c0150u; recomp_jump(c, 0x9c0155u); return;
}
__attribute__((noinline)) void fn_009c0155(X86 *RECOMP_CTX c) {
    wr32(0xae4210u, (uint32_t)(c->r[0]));  /* 009c0155 MOV dword ptr [0xae4210],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c015a RET */
}
__attribute__((noinline)) void fn_009c0160(X86 *RECOMP_CTX c) {
    {   /* 009c0160 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c0165u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9c0160u; recomp_jump(c, 0x9c0165u); return;
}
__attribute__((noinline)) void fn_009c0165(X86 *RECOMP_CTX c) {
    wr32(0xae4238u, (uint32_t)(c->r[0]));  /* 009c0165 MOV dword ptr [0xae4238],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c016a RET */
}
__attribute__((noinline)) void fn_009c0170(X86 *RECOMP_CTX c) {
    {   /* 009c0170 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c0175u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9c0170u; recomp_jump(c, 0x9c0175u); return;
}
__attribute__((noinline)) void fn_009c0175(X86 *RECOMP_CTX c) {
    wr32(0xae421cu, (uint32_t)(c->r[0]));  /* 009c0175 MOV dword ptr [0xae421c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c017a RET */
}
__attribute__((noinline)) void fn_009c0180(X86 *RECOMP_CTX c) {
    {   /* 009c0180 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c0185u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9c0180u; recomp_jump(c, 0x9c0185u); return;
}
__attribute__((noinline)) void fn_009c0185(X86 *RECOMP_CTX c) {
    wr32(0xae41f4u, (uint32_t)(c->r[0]));  /* 009c0185 MOV dword ptr [0xae41f4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c018a RET */
}
__attribute__((noinline)) void fn_009c0190(X86 *RECOMP_CTX c) {
    {   /* 009c0190 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c0195u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9c0190u; recomp_jump(c, 0x9c0195u); return;
}
__attribute__((noinline)) void fn_009c0195(X86 *RECOMP_CTX c) {
    wr32(0xae4244u, (uint32_t)(c->r[0]));  /* 009c0195 MOV dword ptr [0xae4244],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c019a RET */
}
__attribute__((noinline)) void fn_009c01a0(X86 *RECOMP_CTX c) {
    {   /* 009c01a0 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c01a5u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9c01a0u; recomp_jump(c, 0x9c01a5u); return;
}
__attribute__((noinline)) void fn_009c01a5(X86 *RECOMP_CTX c) {
    wr32(0xae4200u, (uint32_t)(c->r[0]));  /* 009c01a5 MOV dword ptr [0xae4200],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c01aa RET */
}
__attribute__((noinline)) void fn_009c01b0(X86 *RECOMP_CTX c) {
    {   /* 009c01b0 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c01b5u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9c01b0u; recomp_jump(c, 0x9c01b5u); return;
}
__attribute__((noinline)) void fn_009c01b5(X86 *RECOMP_CTX c) {
    wr32(0xae4208u, (uint32_t)(c->r[0]));  /* 009c01b5 MOV dword ptr [0xae4208],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c01ba RET */
}
__attribute__((noinline)) void fn_009c01c0(X86 *RECOMP_CTX c) {
    {   /* 009c01c0 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c01c5u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9c01c0u; recomp_jump(c, 0x9c01c5u); return;
}
__attribute__((noinline)) void fn_009c01c5(X86 *RECOMP_CTX c) {
    wr32(0xae4248u, (uint32_t)(c->r[0]));  /* 009c01c5 MOV dword ptr [0xae4248],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c01ca RET */
}
__attribute__((noinline)) void fn_009c01d0(X86 *RECOMP_CTX c) {
    {   /* 009c01d0 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c01d5u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9c01d0u; recomp_jump(c, 0x9c01d5u); return;
}
__attribute__((noinline)) void fn_009c01d5(X86 *RECOMP_CTX c) {
    wr32(0xae4230u, (uint32_t)(c->r[0]));  /* 009c01d5 MOV dword ptr [0xae4230],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c01da RET */
}
__attribute__((noinline)) void fn_009c01e0(X86 *RECOMP_CTX c) {
    {   /* 009c01e0 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c01e5u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9c01e0u; recomp_jump(c, 0x9c01e5u); return;
}
__attribute__((noinline)) void fn_009c01e5(X86 *RECOMP_CTX c) {
    wr32(0xae4204u, (uint32_t)(c->r[0]));  /* 009c01e5 MOV dword ptr [0xae4204],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c01ea RET */
}
__attribute__((noinline)) void fn_009c01f0(X86 *RECOMP_CTX c) {
    {   /* 009c01f0 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c01f5u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9c01f0u; recomp_jump(c, 0x9c01f5u); return;
}
__attribute__((noinline)) void fn_009c01f5(X86 *RECOMP_CTX c) {
    wr32(0xae4240u, (uint32_t)(c->r[0]));  /* 009c01f5 MOV dword ptr [0xae4240],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c01fa RET */
}
__attribute__((noinline)) void fn_009c0200(X86 *RECOMP_CTX c) {
    {   /* 009c0200 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c0205u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9c0200u; recomp_jump(c, 0x9c0205u); return;
}
__attribute__((noinline)) void fn_009c0205(X86 *RECOMP_CTX c) {
    wr32(0xae41fcu, (uint32_t)(c->r[0]));  /* 009c0205 MOV dword ptr [0xae41fc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c020a RET */
}
__attribute__((noinline)) void fn_009c0210(X86 *RECOMP_CTX c) {
    {   /* 009c0210 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c0215u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9c0210u; recomp_jump(c, 0x9c0215u); return;
}
__attribute__((noinline)) void fn_009c0215(X86 *RECOMP_CTX c) {
    wr32(0xae4218u, (uint32_t)(c->r[0]));  /* 009c0215 MOV dword ptr [0xae4218],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c021a RET */
}
__attribute__((noinline)) void fn_009c0220(X86 *RECOMP_CTX c) {
    {   /* 009c0220 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c0225u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9c0220u; recomp_jump(c, 0x9c0225u); return;
}
__attribute__((noinline)) void fn_009c0225(X86 *RECOMP_CTX c) {
    wr32(0xae4228u, (uint32_t)(c->r[0]));  /* 009c0225 MOV dword ptr [0xae4228],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c022a RET */
}
__attribute__((noinline)) void fn_009c0230(X86 *RECOMP_CTX c) {
    {   /* 009c0230 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c0235u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9c0230u; recomp_jump(c, 0x9c0235u); return;
}
__attribute__((noinline)) void fn_009c0235(X86 *RECOMP_CTX c) {
    wr32(0xae4224u, (uint32_t)(c->r[0]));  /* 009c0235 MOV dword ptr [0xae4224],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c023a RET */
}
__attribute__((noinline)) void fn_009c0240(X86 *RECOMP_CTX c) {
    {   /* 009c0240 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c0245u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9c0240u; recomp_jump(c, 0x9c0245u); return;
}
__attribute__((noinline)) void fn_009c0245(X86 *RECOMP_CTX c) {
    wr32(0xae422cu, (uint32_t)(c->r[0]));  /* 009c0245 MOV dword ptr [0xae422c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c024a RET */
}
__attribute__((noinline)) void fn_009c0250(X86 *RECOMP_CTX c) {
    {   /* 009c0250 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c0255u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9c0250u; recomp_jump(c, 0x9c0255u); return;
}
__attribute__((noinline)) void fn_009c0255(X86 *RECOMP_CTX c) {
    wr32(0xae4220u, (uint32_t)(c->r[0]));  /* 009c0255 MOV dword ptr [0xae4220],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c025a RET */
}
__attribute__((noinline)) void fn_009c0260(X86 *RECOMP_CTX c) {
    {   /* 009c0260 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c0265u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9c0260u; recomp_jump(c, 0x9c0265u); return;
}
__attribute__((noinline)) void fn_009c0265(X86 *RECOMP_CTX c) {
    wr32(0xae420cu, (uint32_t)(c->r[0]));  /* 009c0265 MOV dword ptr [0xae420c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c026a RET */
}
__attribute__((noinline)) void fn_009c0270(X86 *RECOMP_CTX c) {
    {   /* 009c0270 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c0275u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9c0270u; recomp_jump(c, 0x9c0275u); return;
}
__attribute__((noinline)) void fn_009c0275(X86 *RECOMP_CTX c) {
    wr32(0xae4234u, (uint32_t)(c->r[0]));  /* 009c0275 MOV dword ptr [0xae4234],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c027a RET */
}
__attribute__((noinline)) void fn_009c0280(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae423cu;  /* 009c0280 MOV ECX,0xae423c */
    c->eip = 0x9c0285u; recomp_jump(c, 0x6f0c20u); return;  /* 009c0285 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009c0290(X86 *RECOMP_CTX c) {
    {   /* 009c0290 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c0295u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9c0290u; recomp_jump(c, 0x9c0295u); return;
}
__attribute__((noinline)) void fn_009c0295(X86 *RECOMP_CTX c) {
    wr32(0xae426cu, (uint32_t)(c->r[0]));  /* 009c0295 MOV dword ptr [0xae426c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c029a RET */
}
__attribute__((noinline)) void fn_009c02a0(X86 *RECOMP_CTX c) {
    {   /* 009c02a0 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c02a5u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9c02a0u; recomp_jump(c, 0x9c02a5u); return;
}
__attribute__((noinline)) void fn_009c02a5(X86 *RECOMP_CTX c) {
    wr32(0xae4250u, (uint32_t)(c->r[0]));  /* 009c02a5 MOV dword ptr [0xae4250],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c02aa RET */
}
__attribute__((noinline)) void fn_009c02b0(X86 *RECOMP_CTX c) {
    {   /* 009c02b0 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c02b5u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9c02b0u; recomp_jump(c, 0x9c02b5u); return;
}
__attribute__((noinline)) void fn_009c02b5(X86 *RECOMP_CTX c) {
    wr32(0xae4268u, (uint32_t)(c->r[0]));  /* 009c02b5 MOV dword ptr [0xae4268],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c02ba RET */
}
__attribute__((noinline)) void fn_009c02c0(X86 *RECOMP_CTX c) {
    {   /* 009c02c0 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c02c5u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9c02c0u; recomp_jump(c, 0x9c02c5u); return;
}
__attribute__((noinline)) void fn_009c02c5(X86 *RECOMP_CTX c) {
    wr32(0xae4290u, (uint32_t)(c->r[0]));  /* 009c02c5 MOV dword ptr [0xae4290],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c02ca RET */
}
__attribute__((noinline)) void fn_009c02d0(X86 *RECOMP_CTX c) {
    {   /* 009c02d0 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c02d5u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9c02d0u; recomp_jump(c, 0x9c02d5u); return;
}
__attribute__((noinline)) void fn_009c02d5(X86 *RECOMP_CTX c) {
    wr32(0xae4274u, (uint32_t)(c->r[0]));  /* 009c02d5 MOV dword ptr [0xae4274],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c02da RET */
}
__attribute__((noinline)) void fn_009c02e0(X86 *RECOMP_CTX c) {
    {   /* 009c02e0 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c02e5u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9c02e0u; recomp_jump(c, 0x9c02e5u); return;
}
__attribute__((noinline)) void fn_009c02e5(X86 *RECOMP_CTX c) {
    wr32(0xae424cu, (uint32_t)(c->r[0]));  /* 009c02e5 MOV dword ptr [0xae424c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c02ea RET */
}
__attribute__((noinline)) void fn_009c02f0(X86 *RECOMP_CTX c) {
    {   /* 009c02f0 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c02f5u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9c02f0u; recomp_jump(c, 0x9c02f5u); return;
}
__attribute__((noinline)) void fn_009c02f5(X86 *RECOMP_CTX c) {
    wr32(0xae429cu, (uint32_t)(c->r[0]));  /* 009c02f5 MOV dword ptr [0xae429c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c02fa RET */
}
__attribute__((noinline)) void fn_009c0300(X86 *RECOMP_CTX c) {
    {   /* 009c0300 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c0305u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9c0300u; recomp_jump(c, 0x9c0305u); return;
}
__attribute__((noinline)) void fn_009c0305(X86 *RECOMP_CTX c) {
    wr32(0xae4258u, (uint32_t)(c->r[0]));  /* 009c0305 MOV dword ptr [0xae4258],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c030a RET */
}
__attribute__((noinline)) void fn_009c0310(X86 *RECOMP_CTX c) {
    {   /* 009c0310 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c0315u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9c0310u; recomp_jump(c, 0x9c0315u); return;
}
__attribute__((noinline)) void fn_009c0315(X86 *RECOMP_CTX c) {
    wr32(0xae4260u, (uint32_t)(c->r[0]));  /* 009c0315 MOV dword ptr [0xae4260],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c031a RET */
}
__attribute__((noinline)) void fn_009c0320(X86 *RECOMP_CTX c) {
    {   /* 009c0320 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c0325u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9c0320u; recomp_jump(c, 0x9c0325u); return;
}
__attribute__((noinline)) void fn_009c0325(X86 *RECOMP_CTX c) {
    wr32(0xae42a0u, (uint32_t)(c->r[0]));  /* 009c0325 MOV dword ptr [0xae42a0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c032a RET */
}
__attribute__((noinline)) void fn_009c0330(X86 *RECOMP_CTX c) {
    {   /* 009c0330 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c0335u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9c0330u; recomp_jump(c, 0x9c0335u); return;
}
__attribute__((noinline)) void fn_009c0335(X86 *RECOMP_CTX c) {
    wr32(0xae4288u, (uint32_t)(c->r[0]));  /* 009c0335 MOV dword ptr [0xae4288],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c033a RET */
}
__attribute__((noinline)) void fn_009c0340(X86 *RECOMP_CTX c) {
    {   /* 009c0340 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c0345u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9c0340u; recomp_jump(c, 0x9c0345u); return;
}
__attribute__((noinline)) void fn_009c0345(X86 *RECOMP_CTX c) {
    wr32(0xae425cu, (uint32_t)(c->r[0]));  /* 009c0345 MOV dword ptr [0xae425c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c034a RET */
}
__attribute__((noinline)) void fn_009c0350(X86 *RECOMP_CTX c) {
    {   /* 009c0350 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c0355u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9c0350u; recomp_jump(c, 0x9c0355u); return;
}
__attribute__((noinline)) void fn_009c0355(X86 *RECOMP_CTX c) {
    wr32(0xae4298u, (uint32_t)(c->r[0]));  /* 009c0355 MOV dword ptr [0xae4298],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c035a RET */
}
__attribute__((noinline)) void fn_009c0360(X86 *RECOMP_CTX c) {
    {   /* 009c0360 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c0365u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9c0360u; recomp_jump(c, 0x9c0365u); return;
}
__attribute__((noinline)) void fn_009c0365(X86 *RECOMP_CTX c) {
    wr32(0xae4254u, (uint32_t)(c->r[0]));  /* 009c0365 MOV dword ptr [0xae4254],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c036a RET */
}
__attribute__((noinline)) void fn_009c0370(X86 *RECOMP_CTX c) {
    {   /* 009c0370 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c0375u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9c0370u; recomp_jump(c, 0x9c0375u); return;
}
__attribute__((noinline)) void fn_009c0375(X86 *RECOMP_CTX c) {
    wr32(0xae4270u, (uint32_t)(c->r[0]));  /* 009c0375 MOV dword ptr [0xae4270],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c037a RET */
}
__attribute__((noinline)) void fn_009c0380(X86 *RECOMP_CTX c) {
    {   /* 009c0380 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c0385u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9c0380u; recomp_jump(c, 0x9c0385u); return;
}
__attribute__((noinline)) void fn_009c0385(X86 *RECOMP_CTX c) {
    wr32(0xae4280u, (uint32_t)(c->r[0]));  /* 009c0385 MOV dword ptr [0xae4280],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c038a RET */
}
__attribute__((noinline)) void fn_009c0390(X86 *RECOMP_CTX c) {
    {   /* 009c0390 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c0395u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9c0390u; recomp_jump(c, 0x9c0395u); return;
}
__attribute__((noinline)) void fn_009c0395(X86 *RECOMP_CTX c) {
    wr32(0xae427cu, (uint32_t)(c->r[0]));  /* 009c0395 MOV dword ptr [0xae427c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c039a RET */
}
__attribute__((noinline)) void fn_009c03a0(X86 *RECOMP_CTX c) {
    {   /* 009c03a0 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c03a5u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9c03a0u; recomp_jump(c, 0x9c03a5u); return;
}
__attribute__((noinline)) void fn_009c03a5(X86 *RECOMP_CTX c) {
    wr32(0xae4284u, (uint32_t)(c->r[0]));  /* 009c03a5 MOV dword ptr [0xae4284],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c03aa RET */
}
__attribute__((noinline)) void fn_009c03b0(X86 *RECOMP_CTX c) {
    {   /* 009c03b0 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c03b5u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9c03b0u; recomp_jump(c, 0x9c03b5u); return;
}
__attribute__((noinline)) void fn_009c03b5(X86 *RECOMP_CTX c) {
    wr32(0xae4278u, (uint32_t)(c->r[0]));  /* 009c03b5 MOV dword ptr [0xae4278],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c03ba RET */
}
__attribute__((noinline)) void fn_009c03c0(X86 *RECOMP_CTX c) {
    {   /* 009c03c0 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c03c5u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9c03c0u; recomp_jump(c, 0x9c03c5u); return;
}
__attribute__((noinline)) void fn_009c03c5(X86 *RECOMP_CTX c) {
    wr32(0xae4264u, (uint32_t)(c->r[0]));  /* 009c03c5 MOV dword ptr [0xae4264],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c03ca RET */
}
__attribute__((noinline)) void fn_009c03d0(X86 *RECOMP_CTX c) {
    {   /* 009c03d0 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c03d5u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9c03d0u; recomp_jump(c, 0x9c03d5u); return;
}
__attribute__((noinline)) void fn_009c03d5(X86 *RECOMP_CTX c) {
    wr32(0xae428cu, (uint32_t)(c->r[0]));  /* 009c03d5 MOV dword ptr [0xae428c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c03da RET */
}
__attribute__((noinline)) void fn_009c03e0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae4294u;  /* 009c03e0 MOV ECX,0xae4294 */
    c->eip = 0x9c03e5u; recomp_jump(c, 0x6f0c20u); return;  /* 009c03e5 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009c03f0(X86 *RECOMP_CTX c) {
    {   /* 009c03f0 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c03f5u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9c03f0u; recomp_jump(c, 0x9c03f5u); return;
}
__attribute__((noinline)) void fn_009c03f5(X86 *RECOMP_CTX c) {
    wr32(0xae42d0u, (uint32_t)(c->r[0]));  /* 009c03f5 MOV dword ptr [0xae42d0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c03fa RET */
}
__attribute__((noinline)) void fn_009c0400(X86 *RECOMP_CTX c) {
    {   /* 009c0400 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c0405u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9c0400u; recomp_jump(c, 0x9c0405u); return;
}
__attribute__((noinline)) void fn_009c0405(X86 *RECOMP_CTX c) {
    wr32(0xae42b4u, (uint32_t)(c->r[0]));  /* 009c0405 MOV dword ptr [0xae42b4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c040a RET */
}
__attribute__((noinline)) void fn_009c0410(X86 *RECOMP_CTX c) {
    {   /* 009c0410 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c0415u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9c0410u; recomp_jump(c, 0x9c0415u); return;
}
__attribute__((noinline)) void fn_009c0415(X86 *RECOMP_CTX c) {
    wr32(0xae42ccu, (uint32_t)(c->r[0]));  /* 009c0415 MOV dword ptr [0xae42cc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c041a RET */
}
__attribute__((noinline)) void fn_009c0420(X86 *RECOMP_CTX c) {
    {   /* 009c0420 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c0425u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9c0420u; recomp_jump(c, 0x9c0425u); return;
}
__attribute__((noinline)) void fn_009c0425(X86 *RECOMP_CTX c) {
    wr32(0xae42f4u, (uint32_t)(c->r[0]));  /* 009c0425 MOV dword ptr [0xae42f4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c042a RET */
}
__attribute__((noinline)) void fn_009c0430(X86 *RECOMP_CTX c) {
    {   /* 009c0430 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c0435u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9c0430u; recomp_jump(c, 0x9c0435u); return;
}
__attribute__((noinline)) void fn_009c0435(X86 *RECOMP_CTX c) {
    wr32(0xae42d8u, (uint32_t)(c->r[0]));  /* 009c0435 MOV dword ptr [0xae42d8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c043a RET */
}
__attribute__((noinline)) void fn_009c0440(X86 *RECOMP_CTX c) {
    {   /* 009c0440 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c0445u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9c0440u; recomp_jump(c, 0x9c0445u); return;
}
__attribute__((noinline)) void fn_009c0445(X86 *RECOMP_CTX c) {
    wr32(0xae42b0u, (uint32_t)(c->r[0]));  /* 009c0445 MOV dword ptr [0xae42b0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c044a RET */
}
__attribute__((noinline)) void fn_009c0450(X86 *RECOMP_CTX c) {
    {   /* 009c0450 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c0455u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9c0450u; recomp_jump(c, 0x9c0455u); return;
}
__attribute__((noinline)) void fn_009c0455(X86 *RECOMP_CTX c) {
    wr32(0xae4300u, (uint32_t)(c->r[0]));  /* 009c0455 MOV dword ptr [0xae4300],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c045a RET */
}
__attribute__((noinline)) void fn_009c0460(X86 *RECOMP_CTX c) {
    {   /* 009c0460 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c0465u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9c0460u; recomp_jump(c, 0x9c0465u); return;
}
__attribute__((noinline)) void fn_009c0465(X86 *RECOMP_CTX c) {
    wr32(0xae42bcu, (uint32_t)(c->r[0]));  /* 009c0465 MOV dword ptr [0xae42bc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c046a RET */
}
__attribute__((noinline)) void fn_009c0470(X86 *RECOMP_CTX c) {
    {   /* 009c0470 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c0475u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9c0470u; recomp_jump(c, 0x9c0475u); return;
}
__attribute__((noinline)) void fn_009c0475(X86 *RECOMP_CTX c) {
    wr32(0xae42c4u, (uint32_t)(c->r[0]));  /* 009c0475 MOV dword ptr [0xae42c4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c047a RET */
}
__attribute__((noinline)) void fn_009c0480(X86 *RECOMP_CTX c) {
    {   /* 009c0480 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c0485u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9c0480u; recomp_jump(c, 0x9c0485u); return;
}
__attribute__((noinline)) void fn_009c0485(X86 *RECOMP_CTX c) {
    wr32(0xae4304u, (uint32_t)(c->r[0]));  /* 009c0485 MOV dword ptr [0xae4304],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c048a RET */
}
__attribute__((noinline)) void fn_009c0490(X86 *RECOMP_CTX c) {
    {   /* 009c0490 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c0495u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9c0490u; recomp_jump(c, 0x9c0495u); return;
}
__attribute__((noinline)) void fn_009c0495(X86 *RECOMP_CTX c) {
    wr32(0xae42ecu, (uint32_t)(c->r[0]));  /* 009c0495 MOV dword ptr [0xae42ec],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c049a RET */
}
__attribute__((noinline)) void fn_009c04a0(X86 *RECOMP_CTX c) {
    {   /* 009c04a0 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c04a5u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9c04a0u; recomp_jump(c, 0x9c04a5u); return;
}
__attribute__((noinline)) void fn_009c04a5(X86 *RECOMP_CTX c) {
    wr32(0xae42c0u, (uint32_t)(c->r[0]));  /* 009c04a5 MOV dword ptr [0xae42c0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c04aa RET */
}
__attribute__((noinline)) void fn_009c04b0(X86 *RECOMP_CTX c) {
    {   /* 009c04b0 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c04b5u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9c04b0u; recomp_jump(c, 0x9c04b5u); return;
}
__attribute__((noinline)) void fn_009c04b5(X86 *RECOMP_CTX c) {
    wr32(0xae42fcu, (uint32_t)(c->r[0]));  /* 009c04b5 MOV dword ptr [0xae42fc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c04ba RET */
}
__attribute__((noinline)) void fn_009c04c0(X86 *RECOMP_CTX c) {
    {   /* 009c04c0 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c04c5u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9c04c0u; recomp_jump(c, 0x9c04c5u); return;
}
__attribute__((noinline)) void fn_009c04c5(X86 *RECOMP_CTX c) {
    wr32(0xae42b8u, (uint32_t)(c->r[0]));  /* 009c04c5 MOV dword ptr [0xae42b8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c04ca RET */
}
__attribute__((noinline)) void fn_009c04d0(X86 *RECOMP_CTX c) {
    {   /* 009c04d0 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c04d5u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9c04d0u; recomp_jump(c, 0x9c04d5u); return;
}
__attribute__((noinline)) void fn_009c04d5(X86 *RECOMP_CTX c) {
    wr32(0xae42d4u, (uint32_t)(c->r[0]));  /* 009c04d5 MOV dword ptr [0xae42d4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c04da RET */
}
__attribute__((noinline)) void fn_009c04e0(X86 *RECOMP_CTX c) {
    {   /* 009c04e0 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c04e5u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9c04e0u; recomp_jump(c, 0x9c04e5u); return;
}
__attribute__((noinline)) void fn_009c04e5(X86 *RECOMP_CTX c) {
    wr32(0xae42e4u, (uint32_t)(c->r[0]));  /* 009c04e5 MOV dword ptr [0xae42e4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c04ea RET */
}
__attribute__((noinline)) void fn_009c04f0(X86 *RECOMP_CTX c) {
    {   /* 009c04f0 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c04f5u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9c04f0u; recomp_jump(c, 0x9c04f5u); return;
}
__attribute__((noinline)) void fn_009c04f5(X86 *RECOMP_CTX c) {
    wr32(0xae42e0u, (uint32_t)(c->r[0]));  /* 009c04f5 MOV dword ptr [0xae42e0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c04fa RET */
}
__attribute__((noinline)) void fn_009c0500(X86 *RECOMP_CTX c) {
    {   /* 009c0500 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c0505u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9c0500u; recomp_jump(c, 0x9c0505u); return;
}
__attribute__((noinline)) void fn_009c0505(X86 *RECOMP_CTX c) {
    wr32(0xae42e8u, (uint32_t)(c->r[0]));  /* 009c0505 MOV dword ptr [0xae42e8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c050a RET */
}
__attribute__((noinline)) void fn_009c0510(X86 *RECOMP_CTX c) {
    {   /* 009c0510 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c0515u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9c0510u; recomp_jump(c, 0x9c0515u); return;
}
__attribute__((noinline)) void fn_009c0515(X86 *RECOMP_CTX c) {
    wr32(0xae42dcu, (uint32_t)(c->r[0]));  /* 009c0515 MOV dword ptr [0xae42dc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c051a RET */
}
__attribute__((noinline)) void fn_009c0520(X86 *RECOMP_CTX c) {
    {   /* 009c0520 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c0525u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9c0520u; recomp_jump(c, 0x9c0525u); return;
}
__attribute__((noinline)) void fn_009c0525(X86 *RECOMP_CTX c) {
    wr32(0xae42c8u, (uint32_t)(c->r[0]));  /* 009c0525 MOV dword ptr [0xae42c8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c052a RET */
}
__attribute__((noinline)) void fn_009c0530(X86 *RECOMP_CTX c) {
    {   /* 009c0530 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c0535u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9c0530u; recomp_jump(c, 0x9c0535u); return;
}
__attribute__((noinline)) void fn_009c0535(X86 *RECOMP_CTX c) {
    wr32(0xae42f0u, (uint32_t)(c->r[0]));  /* 009c0535 MOV dword ptr [0xae42f0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c053a RET */
}
__attribute__((noinline)) void fn_009c0540(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae42f8u;  /* 009c0540 MOV ECX,0xae42f8 */
    c->eip = 0x9c0545u; recomp_jump(c, 0x6f0c20u); return;  /* 009c0545 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009c0550(X86 *RECOMP_CTX c) {
    {   /* 009c0550 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c0555u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9c0550u; recomp_jump(c, 0x9c0555u); return;
}
__attribute__((noinline)) void fn_009c0555(X86 *RECOMP_CTX c) {
    wr32(0xae434cu, (uint32_t)(c->r[0]));  /* 009c0555 MOV dword ptr [0xae434c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c055a RET */
}
__attribute__((noinline)) void fn_009c0560(X86 *RECOMP_CTX c) {
    {   /* 009c0560 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c0565u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9c0560u; recomp_jump(c, 0x9c0565u); return;
}
__attribute__((noinline)) void fn_009c0565(X86 *RECOMP_CTX c) {
    wr32(0xae4328u, (uint32_t)(c->r[0]));  /* 009c0565 MOV dword ptr [0xae4328],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c056a RET */
}
__attribute__((noinline)) void fn_009c0570(X86 *RECOMP_CTX c) {
    {   /* 009c0570 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c0575u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9c0570u; recomp_jump(c, 0x9c0575u); return;
}
__attribute__((noinline)) void fn_009c0575(X86 *RECOMP_CTX c) {
    wr32(0xae4348u, (uint32_t)(c->r[0]));  /* 009c0575 MOV dword ptr [0xae4348],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c057a RET */
}
__attribute__((noinline)) void fn_009c0580(X86 *RECOMP_CTX c) {
    {   /* 009c0580 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c0585u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9c0580u; recomp_jump(c, 0x9c0585u); return;
}
__attribute__((noinline)) void fn_009c0585(X86 *RECOMP_CTX c) {
    wr32(0xae43acu, (uint32_t)(c->r[0]));  /* 009c0585 MOV dword ptr [0xae43ac],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c058a RET */
}
__attribute__((noinline)) void fn_009c0590(X86 *RECOMP_CTX c) {
    {   /* 009c0590 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c0595u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9c0590u; recomp_jump(c, 0x9c0595u); return;
}
__attribute__((noinline)) void fn_009c0595(X86 *RECOMP_CTX c) {
    wr32(0xae4370u, (uint32_t)(c->r[0]));  /* 009c0595 MOV dword ptr [0xae4370],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c059a RET */
}
__attribute__((noinline)) void fn_009c05a0(X86 *RECOMP_CTX c) {
    {   /* 009c05a0 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c05a5u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9c05a0u; recomp_jump(c, 0x9c05a5u); return;
}
__attribute__((noinline)) void fn_009c05a5(X86 *RECOMP_CTX c) {
    wr32(0xae4324u, (uint32_t)(c->r[0]));  /* 009c05a5 MOV dword ptr [0xae4324],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c05aa RET */
}
__attribute__((noinline)) void fn_009c05b0(X86 *RECOMP_CTX c) {
    {   /* 009c05b0 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c05b5u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9c05b0u; recomp_jump(c, 0x9c05b5u); return;
}
__attribute__((noinline)) void fn_009c05b5(X86 *RECOMP_CTX c) {
    wr32(0xae43b8u, (uint32_t)(c->r[0]));  /* 009c05b5 MOV dword ptr [0xae43b8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c05ba RET */
}
__attribute__((noinline)) void fn_009c05c0(X86 *RECOMP_CTX c) {
    {   /* 009c05c0 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c05c5u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9c05c0u; recomp_jump(c, 0x9c05c5u); return;
}
__attribute__((noinline)) void fn_009c05c5(X86 *RECOMP_CTX c) {
    wr32(0xae4330u, (uint32_t)(c->r[0]));  /* 009c05c5 MOV dword ptr [0xae4330],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c05ca RET */
}
__attribute__((noinline)) void fn_009c05d0(X86 *RECOMP_CTX c) {
    {   /* 009c05d0 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c05d5u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9c05d0u; recomp_jump(c, 0x9c05d5u); return;
}
__attribute__((noinline)) void fn_009c05d5(X86 *RECOMP_CTX c) {
    wr32(0xae4338u, (uint32_t)(c->r[0]));  /* 009c05d5 MOV dword ptr [0xae4338],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c05da RET */
}
__attribute__((noinline)) void fn_009c05e0(X86 *RECOMP_CTX c) {
    {   /* 009c05e0 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c05e5u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9c05e0u; recomp_jump(c, 0x9c05e5u); return;
}
__attribute__((noinline)) void fn_009c05e5(X86 *RECOMP_CTX c) {
    wr32(0xae43bcu, (uint32_t)(c->r[0]));  /* 009c05e5 MOV dword ptr [0xae43bc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c05ea RET */
}
__attribute__((noinline)) void fn_009c05f0(X86 *RECOMP_CTX c) {
    {   /* 009c05f0 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c05f5u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9c05f0u; recomp_jump(c, 0x9c05f5u); return;
}
__attribute__((noinline)) void fn_009c05f5(X86 *RECOMP_CTX c) {
    wr32(0xae439cu, (uint32_t)(c->r[0]));  /* 009c05f5 MOV dword ptr [0xae439c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c05fa RET */
}
__attribute__((noinline)) void fn_009c0600(X86 *RECOMP_CTX c) {
    {   /* 009c0600 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c0605u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9c0600u; recomp_jump(c, 0x9c0605u); return;
}
__attribute__((noinline)) void fn_009c0605(X86 *RECOMP_CTX c) {
    wr32(0xae4334u, (uint32_t)(c->r[0]));  /* 009c0605 MOV dword ptr [0xae4334],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c060a RET */
}
__attribute__((noinline)) void fn_009c0610(X86 *RECOMP_CTX c) {
    {   /* 009c0610 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c0615u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9c0610u; recomp_jump(c, 0x9c0615u); return;
}
__attribute__((noinline)) void fn_009c0615(X86 *RECOMP_CTX c) {
    wr32(0xae43b4u, (uint32_t)(c->r[0]));  /* 009c0615 MOV dword ptr [0xae43b4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c061a RET */
}
__attribute__((noinline)) void fn_009c0620(X86 *RECOMP_CTX c) {
    {   /* 009c0620 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c0625u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9c0620u; recomp_jump(c, 0x9c0625u); return;
}
__attribute__((noinline)) void fn_009c0625(X86 *RECOMP_CTX c) {
    wr32(0xae432cu, (uint32_t)(c->r[0]));  /* 009c0625 MOV dword ptr [0xae432c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c062a RET */
}
__attribute__((noinline)) void fn_009c0630(X86 *RECOMP_CTX c) {
    {   /* 009c0630 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c0635u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9c0630u; recomp_jump(c, 0x9c0635u); return;
}
__attribute__((noinline)) void fn_009c0635(X86 *RECOMP_CTX c) {
    wr32(0xae435cu, (uint32_t)(c->r[0]));  /* 009c0635 MOV dword ptr [0xae435c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c063a RET */
}
__attribute__((noinline)) void fn_009c0640(X86 *RECOMP_CTX c) {
    {   /* 009c0640 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c0645u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9c0640u; recomp_jump(c, 0x9c0645u); return;
}
__attribute__((noinline)) void fn_009c0645(X86 *RECOMP_CTX c) {
    wr32(0xae438cu, (uint32_t)(c->r[0]));  /* 009c0645 MOV dword ptr [0xae438c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c064a RET */
}
__attribute__((noinline)) void fn_009c0650(X86 *RECOMP_CTX c) {
    {   /* 009c0650 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c0655u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9c0650u; recomp_jump(c, 0x9c0655u); return;
}
__attribute__((noinline)) void fn_009c0655(X86 *RECOMP_CTX c) {
    wr32(0xae4388u, (uint32_t)(c->r[0]));  /* 009c0655 MOV dword ptr [0xae4388],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c065a RET */
}
__attribute__((noinline)) void fn_009c0660(X86 *RECOMP_CTX c) {
    {   /* 009c0660 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c0665u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9c0660u; recomp_jump(c, 0x9c0665u); return;
}
__attribute__((noinline)) void fn_009c0665(X86 *RECOMP_CTX c) {
    wr32(0xae4398u, (uint32_t)(c->r[0]));  /* 009c0665 MOV dword ptr [0xae4398],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c066a RET */
}
__attribute__((noinline)) void fn_009c0670(X86 *RECOMP_CTX c) {
    {   /* 009c0670 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c0675u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9c0670u; recomp_jump(c, 0x9c0675u); return;
}
__attribute__((noinline)) void fn_009c0675(X86 *RECOMP_CTX c) {
    wr32(0xae437cu, (uint32_t)(c->r[0]));  /* 009c0675 MOV dword ptr [0xae437c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c067a RET */
}
__attribute__((noinline)) void fn_009c0680(X86 *RECOMP_CTX c) {
    {   /* 009c0680 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c0685u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9c0680u; recomp_jump(c, 0x9c0685u); return;
}
__attribute__((noinline)) void fn_009c0685(X86 *RECOMP_CTX c) {
    wr32(0xae433cu, (uint32_t)(c->r[0]));  /* 009c0685 MOV dword ptr [0xae433c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c068a RET */
}
__attribute__((noinline)) void fn_009c0690(X86 *RECOMP_CTX c) {
    {   /* 009c0690 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c0695u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9c0690u; recomp_jump(c, 0x9c0695u); return;
}
__attribute__((noinline)) void fn_009c0695(X86 *RECOMP_CTX c) {
    wr32(0xae43a0u, (uint32_t)(c->r[0]));  /* 009c0695 MOV dword ptr [0xae43a0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c069a RET */
}
__attribute__((noinline)) void fn_009c06a0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae43b0u;  /* 009c06a0 MOV ECX,0xae43b0 */
    c->eip = 0x9c06a5u; recomp_jump(c, 0x6f0c20u); return;  /* 009c06a5 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009c06b0(X86 *RECOMP_CTX c) {
    {   /* 009c06b0 PUSH 0x42200000 */
        uint32_t v_ = 0x42200000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c06b5 PUSH 0xa2e848 */
        uint32_t v_ = 0xa2e848u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae4360u;  /* 009c06ba MOV ECX,0xae4360 */
    {   /* 009c06bf CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c06c4u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9c06bfu; recomp_jump(c, 0x9c06c4u); return;
}
__attribute__((noinline)) void fn_009c06c4(X86 *RECOMP_CTX c) {
    {   /* 009c06c4 PUSH 0x9e8730 */
        uint32_t v_ = 0x9e8730u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c06c9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9c06ceu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9c06c9u; recomp_jump(c, 0x9c06ceu); return;
}
__attribute__((noinline)) void fn_009c06ce(X86 *RECOMP_CTX c) {
    {   /* 009c06ce POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c06cf RET */
}
__attribute__((noinline)) void fn_009c06d0(X86 *RECOMP_CTX c) {
    {   /* 009c06d0 PUSH 0x40800000 */
        uint32_t v_ = 0x40800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c06d5 PUSH 0xa2e864 */
        uint32_t v_ = 0xa2e864u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae431cu;  /* 009c06da MOV ECX,0xae431c */
    {   /* 009c06df CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c06e4u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9c06dfu; recomp_jump(c, 0x9c06e4u); return;
}
__attribute__((noinline)) void fn_009c06e4(X86 *RECOMP_CTX c) {
    {   /* 009c06e4 PUSH 0x9e8740 */
        uint32_t v_ = 0x9e8740u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c06e9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9c06eeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9c06e9u; recomp_jump(c, 0x9c06eeu); return;
}
__attribute__((noinline)) void fn_009c06ee(X86 *RECOMP_CTX c) {
    {   /* 009c06ee POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c06ef RET */
}
__attribute__((noinline)) void fn_009c06f0(X86 *RECOMP_CTX c) {
    {   /* 009c06f0 PUSH 0x42a00000 */
        uint32_t v_ = 0x42a00000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c06f5 PUSH 0xa2e880 */
        uint32_t v_ = 0xa2e880u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae4374u;  /* 009c06fa MOV ECX,0xae4374 */
    {   /* 009c06ff CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c0704u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9c06ffu; recomp_jump(c, 0x9c0704u); return;
}
__attribute__((noinline)) void fn_009c0704(X86 *RECOMP_CTX c) {
    {   /* 009c0704 PUSH 0x9e8750 */
        uint32_t v_ = 0x9e8750u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c0709 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9c070eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9c0709u; recomp_jump(c, 0x9c070eu); return;
}
__attribute__((noinline)) void fn_009c070e(X86 *RECOMP_CTX c) {
    {   /* 009c070e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c070f RET */
}
__attribute__((noinline)) void fn_009c0710(X86 *RECOMP_CTX c) {
    {   /* 009c0710 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c0715 PUSH 0xa2e89c */
        uint32_t v_ = 0xa2e89cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae4368u;  /* 009c071a MOV ECX,0xae4368 */
    {   /* 009c071f CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c0724u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9c071fu; recomp_jump(c, 0x9c0724u); return;
}
__attribute__((noinline)) void fn_009c0724(X86 *RECOMP_CTX c) {
    {   /* 009c0724 PUSH 0x9e8760 */
        uint32_t v_ = 0x9e8760u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c0729 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9c072eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9c0729u; recomp_jump(c, 0x9c072eu); return;
}
__attribute__((noinline)) void fn_009c072e(X86 *RECOMP_CTX c) {
    {   /* 009c072e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c072f RET */
}
__attribute__((noinline)) void fn_009c0730(X86 *RECOMP_CTX c) {
    {   /* 009c0730 PUSH 0x3fc00000 */
        uint32_t v_ = 0x3fc00000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c0735 PUSH 0xa2e8bc */
        uint32_t v_ = 0xa2e8bcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae4340u;  /* 009c073a MOV ECX,0xae4340 */
    {   /* 009c073f CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c0744u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9c073fu; recomp_jump(c, 0x9c0744u); return;
}
__attribute__((noinline)) void fn_009c0744(X86 *RECOMP_CTX c) {
    {   /* 009c0744 PUSH 0x9e8770 */
        uint32_t v_ = 0x9e8770u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c0749 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9c074eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9c0749u; recomp_jump(c, 0x9c074eu); return;
}
__attribute__((noinline)) void fn_009c074e(X86 *RECOMP_CTX c) {
    {   /* 009c074e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c074f RET */
}
__attribute__((noinline)) void fn_009c0750(X86 *RECOMP_CTX c) {
    {   /* 009c0750 PUSH 0x3f000000 */
        uint32_t v_ = 0x3f000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c0755 PUSH 0xa2e8e0 */
        uint32_t v_ = 0xa2e8e0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae4380u;  /* 009c075a MOV ECX,0xae4380 */
    {   /* 009c075f CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c0764u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9c075fu; recomp_jump(c, 0x9c0764u); return;
}
__attribute__((noinline)) void fn_009c0764(X86 *RECOMP_CTX c) {
    {   /* 009c0764 PUSH 0x9e8780 */
        uint32_t v_ = 0x9e8780u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c0769 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9c076eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9c0769u; recomp_jump(c, 0x9c076eu); return;
}
__attribute__((noinline)) void fn_009c076e(X86 *RECOMP_CTX c) {
    {   /* 009c076e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c076f RET */
}
__attribute__((noinline)) void fn_009c0770(X86 *RECOMP_CTX c) {
    {   /* 009c0770 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c0775u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9c0770u; recomp_jump(c, 0x9c0775u); return;
}
__attribute__((noinline)) void fn_009c0775(X86 *RECOMP_CTX c) {
    wr32(0xae43e0u, (uint32_t)(c->r[0]));  /* 009c0775 MOV dword ptr [0xae43e0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c077a RET */
}
__attribute__((noinline)) void fn_009c0780(X86 *RECOMP_CTX c) {
    {   /* 009c0780 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c0785u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9c0780u; recomp_jump(c, 0x9c0785u); return;
}
__attribute__((noinline)) void fn_009c0785(X86 *RECOMP_CTX c) {
    wr32(0xae43c4u, (uint32_t)(c->r[0]));  /* 009c0785 MOV dword ptr [0xae43c4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c078a RET */
}
__attribute__((noinline)) void fn_009c0790(X86 *RECOMP_CTX c) {
    {   /* 009c0790 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c0795u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9c0790u; recomp_jump(c, 0x9c0795u); return;
}
__attribute__((noinline)) void fn_009c0795(X86 *RECOMP_CTX c) {
    wr32(0xae43dcu, (uint32_t)(c->r[0]));  /* 009c0795 MOV dword ptr [0xae43dc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c079a RET */
}
__attribute__((noinline)) void fn_009c07a0(X86 *RECOMP_CTX c) {
    {   /* 009c07a0 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c07a5u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9c07a0u; recomp_jump(c, 0x9c07a5u); return;
}
__attribute__((noinline)) void fn_009c07a5(X86 *RECOMP_CTX c) {
    wr32(0xae4404u, (uint32_t)(c->r[0]));  /* 009c07a5 MOV dword ptr [0xae4404],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c07aa RET */
}
__attribute__((noinline)) void fn_009c07b0(X86 *RECOMP_CTX c) {
    {   /* 009c07b0 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c07b5u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9c07b0u; recomp_jump(c, 0x9c07b5u); return;
}
__attribute__((noinline)) void fn_009c07b5(X86 *RECOMP_CTX c) {
    wr32(0xae43e8u, (uint32_t)(c->r[0]));  /* 009c07b5 MOV dword ptr [0xae43e8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c07ba RET */
}
__attribute__((noinline)) void fn_009c07c0(X86 *RECOMP_CTX c) {
    {   /* 009c07c0 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c07c5u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9c07c0u; recomp_jump(c, 0x9c07c5u); return;
}
__attribute__((noinline)) void fn_009c07c5(X86 *RECOMP_CTX c) {
    wr32(0xae43c0u, (uint32_t)(c->r[0]));  /* 009c07c5 MOV dword ptr [0xae43c0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c07ca RET */
}
__attribute__((noinline)) void fn_009c07d0(X86 *RECOMP_CTX c) {
    {   /* 009c07d0 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c07d5u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9c07d0u; recomp_jump(c, 0x9c07d5u); return;
}
__attribute__((noinline)) void fn_009c07d5(X86 *RECOMP_CTX c) {
    wr32(0xae4410u, (uint32_t)(c->r[0]));  /* 009c07d5 MOV dword ptr [0xae4410],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c07da RET */
}
__attribute__((noinline)) void fn_009c07e0(X86 *RECOMP_CTX c) {
    {   /* 009c07e0 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c07e5u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9c07e0u; recomp_jump(c, 0x9c07e5u); return;
}
__attribute__((noinline)) void fn_009c07e5(X86 *RECOMP_CTX c) {
    wr32(0xae43ccu, (uint32_t)(c->r[0]));  /* 009c07e5 MOV dword ptr [0xae43cc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c07ea RET */
}
__attribute__((noinline)) void fn_009c07f0(X86 *RECOMP_CTX c) {
    {   /* 009c07f0 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c07f5u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9c07f0u; recomp_jump(c, 0x9c07f5u); return;
}
__attribute__((noinline)) void fn_009c07f5(X86 *RECOMP_CTX c) {
    wr32(0xae43d4u, (uint32_t)(c->r[0]));  /* 009c07f5 MOV dword ptr [0xae43d4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c07fa RET */
}
__attribute__((noinline)) void fn_009c0800(X86 *RECOMP_CTX c) {
    {   /* 009c0800 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c0805u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9c0800u; recomp_jump(c, 0x9c0805u); return;
}
__attribute__((noinline)) void fn_009c0805(X86 *RECOMP_CTX c) {
    wr32(0xae4414u, (uint32_t)(c->r[0]));  /* 009c0805 MOV dword ptr [0xae4414],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c080a RET */
}
__attribute__((noinline)) void fn_009c0810(X86 *RECOMP_CTX c) {
    {   /* 009c0810 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c0815u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9c0810u; recomp_jump(c, 0x9c0815u); return;
}
__attribute__((noinline)) void fn_009c0815(X86 *RECOMP_CTX c) {
    wr32(0xae43fcu, (uint32_t)(c->r[0]));  /* 009c0815 MOV dword ptr [0xae43fc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c081a RET */
}
__attribute__((noinline)) void fn_009c0820(X86 *RECOMP_CTX c) {
    {   /* 009c0820 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c0825u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9c0820u; recomp_jump(c, 0x9c0825u); return;
}
__attribute__((noinline)) void fn_009c0825(X86 *RECOMP_CTX c) {
    wr32(0xae43d0u, (uint32_t)(c->r[0]));  /* 009c0825 MOV dword ptr [0xae43d0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c082a RET */
}
__attribute__((noinline)) void fn_009c0830(X86 *RECOMP_CTX c) {
    {   /* 009c0830 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c0835u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9c0830u; recomp_jump(c, 0x9c0835u); return;
}
__attribute__((noinline)) void fn_009c0835(X86 *RECOMP_CTX c) {
    wr32(0xae440cu, (uint32_t)(c->r[0]));  /* 009c0835 MOV dword ptr [0xae440c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c083a RET */
}
__attribute__((noinline)) void fn_009c0840(X86 *RECOMP_CTX c) {
    {   /* 009c0840 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c0845u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9c0840u; recomp_jump(c, 0x9c0845u); return;
}
__attribute__((noinline)) void fn_009c0845(X86 *RECOMP_CTX c) {
    wr32(0xae43c8u, (uint32_t)(c->r[0]));  /* 009c0845 MOV dword ptr [0xae43c8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c084a RET */
}
__attribute__((noinline)) void fn_009c0850(X86 *RECOMP_CTX c) {
    {   /* 009c0850 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c0855u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9c0850u; recomp_jump(c, 0x9c0855u); return;
}
__attribute__((noinline)) void fn_009c0855(X86 *RECOMP_CTX c) {
    wr32(0xae43e4u, (uint32_t)(c->r[0]));  /* 009c0855 MOV dword ptr [0xae43e4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c085a RET */
}
__attribute__((noinline)) void fn_009c0860(X86 *RECOMP_CTX c) {
    {   /* 009c0860 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c0865u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9c0860u; recomp_jump(c, 0x9c0865u); return;
}
__attribute__((noinline)) void fn_009c0865(X86 *RECOMP_CTX c) {
    wr32(0xae43f4u, (uint32_t)(c->r[0]));  /* 009c0865 MOV dword ptr [0xae43f4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c086a RET */
}
__attribute__((noinline)) void fn_009c0870(X86 *RECOMP_CTX c) {
    {   /* 009c0870 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c0875u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9c0870u; recomp_jump(c, 0x9c0875u); return;
}
__attribute__((noinline)) void fn_009c0875(X86 *RECOMP_CTX c) {
    wr32(0xae43f0u, (uint32_t)(c->r[0]));  /* 009c0875 MOV dword ptr [0xae43f0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c087a RET */
}
__attribute__((noinline)) void fn_009c0880(X86 *RECOMP_CTX c) {
    {   /* 009c0880 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c0885u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9c0880u; recomp_jump(c, 0x9c0885u); return;
}
__attribute__((noinline)) void fn_009c0885(X86 *RECOMP_CTX c) {
    wr32(0xae43f8u, (uint32_t)(c->r[0]));  /* 009c0885 MOV dword ptr [0xae43f8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c088a RET */
}
__attribute__((noinline)) void fn_009c0890(X86 *RECOMP_CTX c) {
    {   /* 009c0890 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c0895u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9c0890u; recomp_jump(c, 0x9c0895u); return;
}
__attribute__((noinline)) void fn_009c0895(X86 *RECOMP_CTX c) {
    wr32(0xae43ecu, (uint32_t)(c->r[0]));  /* 009c0895 MOV dword ptr [0xae43ec],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c089a RET */
}
__attribute__((noinline)) void fn_009c08a0(X86 *RECOMP_CTX c) {
    {   /* 009c08a0 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c08a5u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9c08a0u; recomp_jump(c, 0x9c08a5u); return;
}
__attribute__((noinline)) void fn_009c08a5(X86 *RECOMP_CTX c) {
    wr32(0xae43d8u, (uint32_t)(c->r[0]));  /* 009c08a5 MOV dword ptr [0xae43d8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c08aa RET */
}
__attribute__((noinline)) void fn_009c08b0(X86 *RECOMP_CTX c) {
    {   /* 009c08b0 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c08b5u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9c08b0u; recomp_jump(c, 0x9c08b5u); return;
}
__attribute__((noinline)) void fn_009c08b5(X86 *RECOMP_CTX c) {
    wr32(0xae4400u, (uint32_t)(c->r[0]));  /* 009c08b5 MOV dword ptr [0xae4400],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c08ba RET */
}
__attribute__((noinline)) void fn_009c08c0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae4408u;  /* 009c08c0 MOV ECX,0xae4408 */
    c->eip = 0x9c08c5u; recomp_jump(c, 0x6f0c20u); return;  /* 009c08c5 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009c08d0(X86 *RECOMP_CTX c) {
    {   /* 009c08d0 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c08d5u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9c08d0u; recomp_jump(c, 0x9c08d5u); return;
}
__attribute__((noinline)) void fn_009c08d5(X86 *RECOMP_CTX c) {
    wr32(0xae44a8u, (uint32_t)(c->r[0]));  /* 009c08d5 MOV dword ptr [0xae44a8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c08da RET */
}
__attribute__((noinline)) void fn_009c08e0(X86 *RECOMP_CTX c) {
    {   /* 009c08e0 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c08e5u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9c08e0u; recomp_jump(c, 0x9c08e5u); return;
}
__attribute__((noinline)) void fn_009c08e5(X86 *RECOMP_CTX c) {
    wr32(0xae448cu, (uint32_t)(c->r[0]));  /* 009c08e5 MOV dword ptr [0xae448c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c08ea RET */
}
__attribute__((noinline)) void fn_009c08f0(X86 *RECOMP_CTX c) {
    {   /* 009c08f0 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c08f5u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9c08f0u; recomp_jump(c, 0x9c08f5u); return;
}
__attribute__((noinline)) void fn_009c08f5(X86 *RECOMP_CTX c) {
    wr32(0xae44a4u, (uint32_t)(c->r[0]));  /* 009c08f5 MOV dword ptr [0xae44a4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c08fa RET */
}
__attribute__((noinline)) void fn_009c0900(X86 *RECOMP_CTX c) {
    {   /* 009c0900 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c0905u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9c0900u; recomp_jump(c, 0x9c0905u); return;
}
__attribute__((noinline)) void fn_009c0905(X86 *RECOMP_CTX c) {
    wr32(0xae459cu, (uint32_t)(c->r[0]));  /* 009c0905 MOV dword ptr [0xae459c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c090a RET */
}
__attribute__((noinline)) void fn_009c0910(X86 *RECOMP_CTX c) {
    {   /* 009c0910 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c0915u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9c0910u; recomp_jump(c, 0x9c0915u); return;
}
__attribute__((noinline)) void fn_009c0915(X86 *RECOMP_CTX c) {
    wr32(0xae44b0u, (uint32_t)(c->r[0]));  /* 009c0915 MOV dword ptr [0xae44b0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c091a RET */
}
__attribute__((noinline)) void fn_009c0920(X86 *RECOMP_CTX c) {
    {   /* 009c0920 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c0925u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9c0920u; recomp_jump(c, 0x9c0925u); return;
}
__attribute__((noinline)) void fn_009c0925(X86 *RECOMP_CTX c) {
    wr32(0xae4488u, (uint32_t)(c->r[0]));  /* 009c0925 MOV dword ptr [0xae4488],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c092a RET */
}
__attribute__((noinline)) void fn_009c0930(X86 *RECOMP_CTX c) {
    {   /* 009c0930 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c0935u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9c0930u; recomp_jump(c, 0x9c0935u); return;
}
__attribute__((noinline)) void fn_009c0935(X86 *RECOMP_CTX c) {
    wr32(0xae45a8u, (uint32_t)(c->r[0]));  /* 009c0935 MOV dword ptr [0xae45a8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c093a RET */
}
__attribute__((noinline)) void fn_009c0940(X86 *RECOMP_CTX c) {
    {   /* 009c0940 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c0945u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9c0940u; recomp_jump(c, 0x9c0945u); return;
}
__attribute__((noinline)) void fn_009c0945(X86 *RECOMP_CTX c) {
    wr32(0xae4494u, (uint32_t)(c->r[0]));  /* 009c0945 MOV dword ptr [0xae4494],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c094a RET */
}
__attribute__((noinline)) void fn_009c0950(X86 *RECOMP_CTX c) {
    {   /* 009c0950 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c0955u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9c0950u; recomp_jump(c, 0x9c0955u); return;
}
__attribute__((noinline)) void fn_009c0955(X86 *RECOMP_CTX c) {
    wr32(0xae449cu, (uint32_t)(c->r[0]));  /* 009c0955 MOV dword ptr [0xae449c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c095a RET */
}
__attribute__((noinline)) void fn_009c0960(X86 *RECOMP_CTX c) {
    {   /* 009c0960 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c0965u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9c0960u; recomp_jump(c, 0x9c0965u); return;
}
__attribute__((noinline)) void fn_009c0965(X86 *RECOMP_CTX c) {
    wr32(0xae45acu, (uint32_t)(c->r[0]));  /* 009c0965 MOV dword ptr [0xae45ac],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c096a RET */
}
__attribute__((noinline)) void fn_009c0970(X86 *RECOMP_CTX c) {
    {   /* 009c0970 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c0975u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9c0970u; recomp_jump(c, 0x9c0975u); return;
}
__attribute__((noinline)) void fn_009c0975(X86 *RECOMP_CTX c) {
    wr32(0xae4594u, (uint32_t)(c->r[0]));  /* 009c0975 MOV dword ptr [0xae4594],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c097a RET */
}
__attribute__((noinline)) void fn_009c0980(X86 *RECOMP_CTX c) {
    {   /* 009c0980 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c0985u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9c0980u; recomp_jump(c, 0x9c0985u); return;
}
__attribute__((noinline)) void fn_009c0985(X86 *RECOMP_CTX c) {
    wr32(0xae4498u, (uint32_t)(c->r[0]));  /* 009c0985 MOV dword ptr [0xae4498],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c098a RET */
}
__attribute__((noinline)) void fn_009c0990(X86 *RECOMP_CTX c) {
    {   /* 009c0990 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c0995u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9c0990u; recomp_jump(c, 0x9c0995u); return;
}
__attribute__((noinline)) void fn_009c0995(X86 *RECOMP_CTX c) {
    wr32(0xae45a4u, (uint32_t)(c->r[0]));  /* 009c0995 MOV dword ptr [0xae45a4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c099a RET */
}
__attribute__((noinline)) void fn_009c09a0(X86 *RECOMP_CTX c) {
    {   /* 009c09a0 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c09a5u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9c09a0u; recomp_jump(c, 0x9c09a5u); return;
}
__attribute__((noinline)) void fn_009c09a5(X86 *RECOMP_CTX c) {
    wr32(0xae4490u, (uint32_t)(c->r[0]));  /* 009c09a5 MOV dword ptr [0xae4490],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c09aa RET */
}
__attribute__((noinline)) void fn_009c09b0(X86 *RECOMP_CTX c) {
    {   /* 009c09b0 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c09b5u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9c09b0u; recomp_jump(c, 0x9c09b5u); return;
}
__attribute__((noinline)) void fn_009c09b5(X86 *RECOMP_CTX c) {
    wr32(0xae44acu, (uint32_t)(c->r[0]));  /* 009c09b5 MOV dword ptr [0xae44ac],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c09ba RET */
}
__attribute__((noinline)) void fn_009c09c0(X86 *RECOMP_CTX c) {
    {   /* 009c09c0 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c09c5u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9c09c0u; recomp_jump(c, 0x9c09c5u); return;
}
__attribute__((noinline)) void fn_009c09c5(X86 *RECOMP_CTX c) {
    wr32(0xae44bcu, (uint32_t)(c->r[0]));  /* 009c09c5 MOV dword ptr [0xae44bc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c09ca RET */
}
__attribute__((noinline)) void fn_009c09d0(X86 *RECOMP_CTX c) {
    {   /* 009c09d0 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c09d5u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9c09d0u; recomp_jump(c, 0x9c09d5u); return;
}
__attribute__((noinline)) void fn_009c09d5(X86 *RECOMP_CTX c) {
    wr32(0xae44b8u, (uint32_t)(c->r[0]));  /* 009c09d5 MOV dword ptr [0xae44b8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c09da RET */
}
__attribute__((noinline)) void fn_009c09e0(X86 *RECOMP_CTX c) {
    {   /* 009c09e0 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c09e5u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9c09e0u; recomp_jump(c, 0x9c09e5u); return;
}
__attribute__((noinline)) void fn_009c09e5(X86 *RECOMP_CTX c) {
    wr32(0xae4590u, (uint32_t)(c->r[0]));  /* 009c09e5 MOV dword ptr [0xae4590],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c09ea RET */
}
__attribute__((noinline)) void fn_009c09f0(X86 *RECOMP_CTX c) {
    {   /* 009c09f0 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c09f5u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9c09f0u; recomp_jump(c, 0x9c09f5u); return;
}
__attribute__((noinline)) void fn_009c09f5(X86 *RECOMP_CTX c) {
    wr32(0xae44b4u, (uint32_t)(c->r[0]));  /* 009c09f5 MOV dword ptr [0xae44b4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c09fa RET */
}
__attribute__((noinline)) void fn_009c0a00(X86 *RECOMP_CTX c) {
    {   /* 009c0a00 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c0a05u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9c0a00u; recomp_jump(c, 0x9c0a05u); return;
}
__attribute__((noinline)) void fn_009c0a05(X86 *RECOMP_CTX c) {
    wr32(0xae44a0u, (uint32_t)(c->r[0]));  /* 009c0a05 MOV dword ptr [0xae44a0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c0a0a RET */
}
__attribute__((noinline)) void fn_009c0a10(X86 *RECOMP_CTX c) {
    {   /* 009c0a10 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c0a15u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9c0a10u; recomp_jump(c, 0x9c0a15u); return;
}
__attribute__((noinline)) void fn_009c0a15(X86 *RECOMP_CTX c) {
    wr32(0xae4598u, (uint32_t)(c->r[0]));  /* 009c0a15 MOV dword ptr [0xae4598],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c0a1a RET */
}
__attribute__((noinline)) void fn_009c0a20(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae45a0u;  /* 009c0a20 MOV ECX,0xae45a0 */
    c->eip = 0x9c0a25u; recomp_jump(c, 0x6f0c20u); return;  /* 009c0a25 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009c0a30(X86 *RECOMP_CTX c) {
    {   /* 009c0a30 PUSH 0x25 */
        uint32_t v_ = 0x25u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae4580u;  /* 009c0a32 MOV ECX,0xae4580 */
    {   /* 009c0a37 CALL 0x637300 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c0a3cu);
        recomp_call(c, 0x637300u);
    }
    c->eip = 0x9c0a37u; recomp_jump(c, 0x9c0a3cu); return;
}
__attribute__((noinline)) void fn_009c0a3c(X86 *RECOMP_CTX c) {
    {   /* 009c0a3c PUSH 0x9e87a0 */
        uint32_t v_ = 0x9e87a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c0a41 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9c0a46u);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9c0a41u; recomp_jump(c, 0x9c0a46u); return;
}
__attribute__((noinline)) void fn_009c0a46(X86 *RECOMP_CTX c) {
    {   /* 009c0a46 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c0a47 RET */
}
__attribute__((noinline)) void fn_009c0a50(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae4500u;  /* 009c0a50 MOV ECX,0xae4500 */
    {   /* 009c0a55 CALL 0x401000 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c0a5au);
        recomp_call(c, 0x401000u);
    }
    c->eip = 0x9c0a55u; recomp_jump(c, 0x9c0a5au); return;
}
__attribute__((noinline)) void fn_009c0a5a(X86 *RECOMP_CTX c) {
    {   /* 009c0a5a PUSH 0x9e8790 */
        uint32_t v_ = 0x9e8790u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c0a5f CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9c0a64u);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9c0a5fu; recomp_jump(c, 0x9c0a64u); return;
}
__attribute__((noinline)) void fn_009c0a64(X86 *RECOMP_CTX c) {
    {   /* 009c0a64 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c0a65 RET */
}
__attribute__((noinline)) void fn_009c0a70(X86 *RECOMP_CTX c) {
    {   /* 009c0a70 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c0a75u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9c0a70u; recomp_jump(c, 0x9c0a75u); return;
}
__attribute__((noinline)) void fn_009c0a75(X86 *RECOMP_CTX c) {
    wr32(0xae45f4u, (uint32_t)(c->r[0]));  /* 009c0a75 MOV dword ptr [0xae45f4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c0a7a RET */
}
__attribute__((noinline)) void fn_009c0a80(X86 *RECOMP_CTX c) {
    {   /* 009c0a80 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c0a85u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9c0a80u; recomp_jump(c, 0x9c0a85u); return;
}
__attribute__((noinline)) void fn_009c0a85(X86 *RECOMP_CTX c) {
    wr32(0xae45d8u, (uint32_t)(c->r[0]));  /* 009c0a85 MOV dword ptr [0xae45d8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c0a8a RET */
}
__attribute__((noinline)) void fn_009c0a90(X86 *RECOMP_CTX c) {
    {   /* 009c0a90 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c0a95u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9c0a90u; recomp_jump(c, 0x9c0a95u); return;
}
__attribute__((noinline)) void fn_009c0a95(X86 *RECOMP_CTX c) {
    wr32(0xae45f0u, (uint32_t)(c->r[0]));  /* 009c0a95 MOV dword ptr [0xae45f0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c0a9a RET */
}
__attribute__((noinline)) void fn_009c0aa0(X86 *RECOMP_CTX c) {
    {   /* 009c0aa0 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c0aa5u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9c0aa0u; recomp_jump(c, 0x9c0aa5u); return;
}
__attribute__((noinline)) void fn_009c0aa5(X86 *RECOMP_CTX c) {
    wr32(0xae4618u, (uint32_t)(c->r[0]));  /* 009c0aa5 MOV dword ptr [0xae4618],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c0aaa RET */
}
__attribute__((noinline)) void fn_009c0ab0(X86 *RECOMP_CTX c) {
    {   /* 009c0ab0 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c0ab5u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9c0ab0u; recomp_jump(c, 0x9c0ab5u); return;
}
__attribute__((noinline)) void fn_009c0ab5(X86 *RECOMP_CTX c) {
    wr32(0xae45fcu, (uint32_t)(c->r[0]));  /* 009c0ab5 MOV dword ptr [0xae45fc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c0aba RET */
}
__attribute__((noinline)) void fn_009c0ac0(X86 *RECOMP_CTX c) {
    {   /* 009c0ac0 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c0ac5u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9c0ac0u; recomp_jump(c, 0x9c0ac5u); return;
}
__attribute__((noinline)) void fn_009c0ac5(X86 *RECOMP_CTX c) {
    wr32(0xae45d4u, (uint32_t)(c->r[0]));  /* 009c0ac5 MOV dword ptr [0xae45d4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c0aca RET */
}
__attribute__((noinline)) void fn_009c0ad0(X86 *RECOMP_CTX c) {
    {   /* 009c0ad0 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c0ad5u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9c0ad0u; recomp_jump(c, 0x9c0ad5u); return;
}
__attribute__((noinline)) void fn_009c0ad5(X86 *RECOMP_CTX c) {
    wr32(0xae4624u, (uint32_t)(c->r[0]));  /* 009c0ad5 MOV dword ptr [0xae4624],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c0ada RET */
}
__attribute__((noinline)) void fn_009c0ae0(X86 *RECOMP_CTX c) {
    {   /* 009c0ae0 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c0ae5u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9c0ae0u; recomp_jump(c, 0x9c0ae5u); return;
}
__attribute__((noinline)) void fn_009c0ae5(X86 *RECOMP_CTX c) {
    wr32(0xae45e0u, (uint32_t)(c->r[0]));  /* 009c0ae5 MOV dword ptr [0xae45e0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c0aea RET */
}
__attribute__((noinline)) void fn_009c0af0(X86 *RECOMP_CTX c) {
    {   /* 009c0af0 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c0af5u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9c0af0u; recomp_jump(c, 0x9c0af5u); return;
}
__attribute__((noinline)) void fn_009c0af5(X86 *RECOMP_CTX c) {
    wr32(0xae45e8u, (uint32_t)(c->r[0]));  /* 009c0af5 MOV dword ptr [0xae45e8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c0afa RET */
}
__attribute__((noinline)) void fn_009c0b00(X86 *RECOMP_CTX c) {
    {   /* 009c0b00 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c0b05u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9c0b00u; recomp_jump(c, 0x9c0b05u); return;
}
__attribute__((noinline)) void fn_009c0b05(X86 *RECOMP_CTX c) {
    wr32(0xae4628u, (uint32_t)(c->r[0]));  /* 009c0b05 MOV dword ptr [0xae4628],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c0b0a RET */
}
__attribute__((noinline)) void fn_009c0b10(X86 *RECOMP_CTX c) {
    {   /* 009c0b10 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c0b15u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9c0b10u; recomp_jump(c, 0x9c0b15u); return;
}
__attribute__((noinline)) void fn_009c0b15(X86 *RECOMP_CTX c) {
    wr32(0xae4610u, (uint32_t)(c->r[0]));  /* 009c0b15 MOV dword ptr [0xae4610],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c0b1a RET */
}
__attribute__((noinline)) void fn_009c0b20(X86 *RECOMP_CTX c) {
    {   /* 009c0b20 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c0b25u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9c0b20u; recomp_jump(c, 0x9c0b25u); return;
}
__attribute__((noinline)) void fn_009c0b25(X86 *RECOMP_CTX c) {
    wr32(0xae45e4u, (uint32_t)(c->r[0]));  /* 009c0b25 MOV dword ptr [0xae45e4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c0b2a RET */
}
__attribute__((noinline)) void fn_009c0b30(X86 *RECOMP_CTX c) {
    {   /* 009c0b30 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c0b35u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9c0b30u; recomp_jump(c, 0x9c0b35u); return;
}
__attribute__((noinline)) void fn_009c0b35(X86 *RECOMP_CTX c) {
    wr32(0xae4620u, (uint32_t)(c->r[0]));  /* 009c0b35 MOV dword ptr [0xae4620],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c0b3a RET */
}
__attribute__((noinline)) void fn_009c0b40(X86 *RECOMP_CTX c) {
    {   /* 009c0b40 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c0b45u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9c0b40u; recomp_jump(c, 0x9c0b45u); return;
}
__attribute__((noinline)) void fn_009c0b45(X86 *RECOMP_CTX c) {
    wr32(0xae45dcu, (uint32_t)(c->r[0]));  /* 009c0b45 MOV dword ptr [0xae45dc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c0b4a RET */
}
__attribute__((noinline)) void fn_009c0b50(X86 *RECOMP_CTX c) {
    {   /* 009c0b50 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c0b55u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9c0b50u; recomp_jump(c, 0x9c0b55u); return;
}
__attribute__((noinline)) void fn_009c0b55(X86 *RECOMP_CTX c) {
    wr32(0xae45f8u, (uint32_t)(c->r[0]));  /* 009c0b55 MOV dword ptr [0xae45f8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c0b5a RET */
}
__attribute__((noinline)) void fn_009c0b60(X86 *RECOMP_CTX c) {
    {   /* 009c0b60 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c0b65u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9c0b60u; recomp_jump(c, 0x9c0b65u); return;
}
__attribute__((noinline)) void fn_009c0b65(X86 *RECOMP_CTX c) {
    wr32(0xae4608u, (uint32_t)(c->r[0]));  /* 009c0b65 MOV dword ptr [0xae4608],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c0b6a RET */
}
__attribute__((noinline)) void fn_009c0b70(X86 *RECOMP_CTX c) {
    {   /* 009c0b70 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c0b75u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9c0b70u; recomp_jump(c, 0x9c0b75u); return;
}
__attribute__((noinline)) void fn_009c0b75(X86 *RECOMP_CTX c) {
    wr32(0xae4604u, (uint32_t)(c->r[0]));  /* 009c0b75 MOV dword ptr [0xae4604],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c0b7a RET */
}
__attribute__((noinline)) void fn_009c0b80(X86 *RECOMP_CTX c) {
    {   /* 009c0b80 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c0b85u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9c0b80u; recomp_jump(c, 0x9c0b85u); return;
}
__attribute__((noinline)) void fn_009c0b85(X86 *RECOMP_CTX c) {
    wr32(0xae460cu, (uint32_t)(c->r[0]));  /* 009c0b85 MOV dword ptr [0xae460c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c0b8a RET */
}
__attribute__((noinline)) void fn_009c0b90(X86 *RECOMP_CTX c) {
    {   /* 009c0b90 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c0b95u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9c0b90u; recomp_jump(c, 0x9c0b95u); return;
}
__attribute__((noinline)) void fn_009c0b95(X86 *RECOMP_CTX c) {
    wr32(0xae4600u, (uint32_t)(c->r[0]));  /* 009c0b95 MOV dword ptr [0xae4600],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c0b9a RET */
}
__attribute__((noinline)) void fn_009c0ba0(X86 *RECOMP_CTX c) {
    {   /* 009c0ba0 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c0ba5u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9c0ba0u; recomp_jump(c, 0x9c0ba5u); return;
}
__attribute__((noinline)) void fn_009c0ba5(X86 *RECOMP_CTX c) {
    wr32(0xae45ecu, (uint32_t)(c->r[0]));  /* 009c0ba5 MOV dword ptr [0xae45ec],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c0baa RET */
}
__attribute__((noinline)) void fn_009c0bb0(X86 *RECOMP_CTX c) {
    {   /* 009c0bb0 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c0bb5u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9c0bb0u; recomp_jump(c, 0x9c0bb5u); return;
}
__attribute__((noinline)) void fn_009c0bb5(X86 *RECOMP_CTX c) {
    wr32(0xae4614u, (uint32_t)(c->r[0]));  /* 009c0bb5 MOV dword ptr [0xae4614],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c0bba RET */
}
__attribute__((noinline)) void fn_009c0bc0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae461cu;  /* 009c0bc0 MOV ECX,0xae461c */
    c->eip = 0x9c0bc5u; recomp_jump(c, 0x6f0c20u); return;  /* 009c0bc5 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009c0bd0(X86 *RECOMP_CTX c) {
    {   /* 009c0bd0 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c0bd5u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9c0bd0u; recomp_jump(c, 0x9c0bd5u); return;
}
__attribute__((noinline)) void fn_009c0bd5(X86 *RECOMP_CTX c) {
    wr32(0xae464cu, (uint32_t)(c->r[0]));  /* 009c0bd5 MOV dword ptr [0xae464c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c0bda RET */
}
__attribute__((noinline)) void fn_009c0be0(X86 *RECOMP_CTX c) {
    {   /* 009c0be0 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c0be5u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9c0be0u; recomp_jump(c, 0x9c0be5u); return;
}
__attribute__((noinline)) void fn_009c0be5(X86 *RECOMP_CTX c) {
    wr32(0xae4630u, (uint32_t)(c->r[0]));  /* 009c0be5 MOV dword ptr [0xae4630],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c0bea RET */
}
__attribute__((noinline)) void fn_009c0bf0(X86 *RECOMP_CTX c) {
    {   /* 009c0bf0 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c0bf5u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9c0bf0u; recomp_jump(c, 0x9c0bf5u); return;
}
__attribute__((noinline)) void fn_009c0bf5(X86 *RECOMP_CTX c) {
    wr32(0xae4648u, (uint32_t)(c->r[0]));  /* 009c0bf5 MOV dword ptr [0xae4648],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c0bfa RET */
}
__attribute__((noinline)) void fn_009c0c00(X86 *RECOMP_CTX c) {
    {   /* 009c0c00 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c0c05u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9c0c00u; recomp_jump(c, 0x9c0c05u); return;
}
__attribute__((noinline)) void fn_009c0c05(X86 *RECOMP_CTX c) {
    wr32(0xae4670u, (uint32_t)(c->r[0]));  /* 009c0c05 MOV dword ptr [0xae4670],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c0c0a RET */
}
__attribute__((noinline)) void fn_009c0c10(X86 *RECOMP_CTX c) {
    {   /* 009c0c10 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c0c15u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9c0c10u; recomp_jump(c, 0x9c0c15u); return;
}
__attribute__((noinline)) void fn_009c0c15(X86 *RECOMP_CTX c) {
    wr32(0xae4654u, (uint32_t)(c->r[0]));  /* 009c0c15 MOV dword ptr [0xae4654],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c0c1a RET */
}
__attribute__((noinline)) void fn_009c0c20(X86 *RECOMP_CTX c) {
    {   /* 009c0c20 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c0c25u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9c0c20u; recomp_jump(c, 0x9c0c25u); return;
}
__attribute__((noinline)) void fn_009c0c25(X86 *RECOMP_CTX c) {
    wr32(0xae462cu, (uint32_t)(c->r[0]));  /* 009c0c25 MOV dword ptr [0xae462c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c0c2a RET */
}
__attribute__((noinline)) void fn_009c0c30(X86 *RECOMP_CTX c) {
    {   /* 009c0c30 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c0c35u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9c0c30u; recomp_jump(c, 0x9c0c35u); return;
}
__attribute__((noinline)) void fn_009c0c35(X86 *RECOMP_CTX c) {
    wr32(0xae467cu, (uint32_t)(c->r[0]));  /* 009c0c35 MOV dword ptr [0xae467c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c0c3a RET */
}
__attribute__((noinline)) void fn_009c0c40(X86 *RECOMP_CTX c) {
    {   /* 009c0c40 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c0c45u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9c0c40u; recomp_jump(c, 0x9c0c45u); return;
}
__attribute__((noinline)) void fn_009c0c45(X86 *RECOMP_CTX c) {
    wr32(0xae4638u, (uint32_t)(c->r[0]));  /* 009c0c45 MOV dword ptr [0xae4638],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c0c4a RET */
}
__attribute__((noinline)) void fn_009c0c50(X86 *RECOMP_CTX c) {
    {   /* 009c0c50 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c0c55u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9c0c50u; recomp_jump(c, 0x9c0c55u); return;
}
__attribute__((noinline)) void fn_009c0c55(X86 *RECOMP_CTX c) {
    wr32(0xae4640u, (uint32_t)(c->r[0]));  /* 009c0c55 MOV dword ptr [0xae4640],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c0c5a RET */
}
__attribute__((noinline)) void fn_009c0c60(X86 *RECOMP_CTX c) {
    {   /* 009c0c60 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c0c65u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9c0c60u; recomp_jump(c, 0x9c0c65u); return;
}
__attribute__((noinline)) void fn_009c0c65(X86 *RECOMP_CTX c) {
    wr32(0xae4680u, (uint32_t)(c->r[0]));  /* 009c0c65 MOV dword ptr [0xae4680],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c0c6a RET */
}
__attribute__((noinline)) void fn_009c0c70(X86 *RECOMP_CTX c) {
    {   /* 009c0c70 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c0c75u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9c0c70u; recomp_jump(c, 0x9c0c75u); return;
}
__attribute__((noinline)) void fn_009c0c75(X86 *RECOMP_CTX c) {
    wr32(0xae4668u, (uint32_t)(c->r[0]));  /* 009c0c75 MOV dword ptr [0xae4668],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c0c7a RET */
}
__attribute__((noinline)) void fn_009c0c80(X86 *RECOMP_CTX c) {
    {   /* 009c0c80 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c0c85u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9c0c80u; recomp_jump(c, 0x9c0c85u); return;
}
__attribute__((noinline)) void fn_009c0c85(X86 *RECOMP_CTX c) {
    wr32(0xae463cu, (uint32_t)(c->r[0]));  /* 009c0c85 MOV dword ptr [0xae463c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c0c8a RET */
}
__attribute__((noinline)) void fn_009c0c90(X86 *RECOMP_CTX c) {
    {   /* 009c0c90 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c0c95u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9c0c90u; recomp_jump(c, 0x9c0c95u); return;
}
__attribute__((noinline)) void fn_009c0c95(X86 *RECOMP_CTX c) {
    wr32(0xae4678u, (uint32_t)(c->r[0]));  /* 009c0c95 MOV dword ptr [0xae4678],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c0c9a RET */
}
__attribute__((noinline)) void fn_009c0ca0(X86 *RECOMP_CTX c) {
    {   /* 009c0ca0 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c0ca5u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9c0ca0u; recomp_jump(c, 0x9c0ca5u); return;
}
__attribute__((noinline)) void fn_009c0ca5(X86 *RECOMP_CTX c) {
    wr32(0xae4634u, (uint32_t)(c->r[0]));  /* 009c0ca5 MOV dword ptr [0xae4634],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c0caa RET */
}
__attribute__((noinline)) void fn_009c0cb0(X86 *RECOMP_CTX c) {
    {   /* 009c0cb0 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c0cb5u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9c0cb0u; recomp_jump(c, 0x9c0cb5u); return;
}
__attribute__((noinline)) void fn_009c0cb5(X86 *RECOMP_CTX c) {
    wr32(0xae4650u, (uint32_t)(c->r[0]));  /* 009c0cb5 MOV dword ptr [0xae4650],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c0cba RET */
}
__attribute__((noinline)) void fn_009c0cc0(X86 *RECOMP_CTX c) {
    {   /* 009c0cc0 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c0cc5u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9c0cc0u; recomp_jump(c, 0x9c0cc5u); return;
}
__attribute__((noinline)) void fn_009c0cc5(X86 *RECOMP_CTX c) {
    wr32(0xae4660u, (uint32_t)(c->r[0]));  /* 009c0cc5 MOV dword ptr [0xae4660],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c0cca RET */
}
__attribute__((noinline)) void fn_009c0cd0(X86 *RECOMP_CTX c) {
    {   /* 009c0cd0 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c0cd5u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9c0cd0u; recomp_jump(c, 0x9c0cd5u); return;
}
__attribute__((noinline)) void fn_009c0cd5(X86 *RECOMP_CTX c) {
    wr32(0xae465cu, (uint32_t)(c->r[0]));  /* 009c0cd5 MOV dword ptr [0xae465c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c0cda RET */
}
__attribute__((noinline)) void fn_009c0ce0(X86 *RECOMP_CTX c) {
    {   /* 009c0ce0 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c0ce5u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9c0ce0u; recomp_jump(c, 0x9c0ce5u); return;
}
__attribute__((noinline)) void fn_009c0ce5(X86 *RECOMP_CTX c) {
    wr32(0xae4664u, (uint32_t)(c->r[0]));  /* 009c0ce5 MOV dword ptr [0xae4664],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c0cea RET */
}
__attribute__((noinline)) void fn_009c0cf0(X86 *RECOMP_CTX c) {
    {   /* 009c0cf0 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c0cf5u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9c0cf0u; recomp_jump(c, 0x9c0cf5u); return;
}
__attribute__((noinline)) void fn_009c0cf5(X86 *RECOMP_CTX c) {
    wr32(0xae4658u, (uint32_t)(c->r[0]));  /* 009c0cf5 MOV dword ptr [0xae4658],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c0cfa RET */
}
__attribute__((noinline)) void fn_009c0d00(X86 *RECOMP_CTX c) {
    {   /* 009c0d00 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c0d05u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9c0d00u; recomp_jump(c, 0x9c0d05u); return;
}
__attribute__((noinline)) void fn_009c0d05(X86 *RECOMP_CTX c) {
    wr32(0xae4644u, (uint32_t)(c->r[0]));  /* 009c0d05 MOV dword ptr [0xae4644],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c0d0a RET */
}
__attribute__((noinline)) void fn_009c0d10(X86 *RECOMP_CTX c) {
    {   /* 009c0d10 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c0d15u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9c0d10u; recomp_jump(c, 0x9c0d15u); return;
}
__attribute__((noinline)) void fn_009c0d15(X86 *RECOMP_CTX c) {
    wr32(0xae466cu, (uint32_t)(c->r[0]));  /* 009c0d15 MOV dword ptr [0xae466c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c0d1a RET */
}
__attribute__((noinline)) void fn_009c0d20(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae4674u;  /* 009c0d20 MOV ECX,0xae4674 */
    c->eip = 0x9c0d25u; recomp_jump(c, 0x6f0c20u); return;  /* 009c0d25 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009c0d30(X86 *RECOMP_CTX c) {
    {   /* 009c0d30 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c0d35u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9c0d30u; recomp_jump(c, 0x9c0d35u); return;
}
__attribute__((noinline)) void fn_009c0d35(X86 *RECOMP_CTX c) {
    wr32(0xae46b8u, (uint32_t)(c->r[0]));  /* 009c0d35 MOV dword ptr [0xae46b8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c0d3a RET */
}
__attribute__((noinline)) void fn_009c0d40(X86 *RECOMP_CTX c) {
    {   /* 009c0d40 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c0d45u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9c0d40u; recomp_jump(c, 0x9c0d45u); return;
}
__attribute__((noinline)) void fn_009c0d45(X86 *RECOMP_CTX c) {
    wr32(0xae4690u, (uint32_t)(c->r[0]));  /* 009c0d45 MOV dword ptr [0xae4690],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c0d4a RET */
}
__attribute__((noinline)) void fn_009c0d50(X86 *RECOMP_CTX c) {
    {   /* 009c0d50 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c0d55u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9c0d50u; recomp_jump(c, 0x9c0d55u); return;
}
__attribute__((noinline)) void fn_009c0d55(X86 *RECOMP_CTX c) {
    wr32(0xae46b4u, (uint32_t)(c->r[0]));  /* 009c0d55 MOV dword ptr [0xae46b4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c0d5a RET */
}
__attribute__((noinline)) void fn_009c0d60(X86 *RECOMP_CTX c) {
    {   /* 009c0d60 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c0d65u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9c0d60u; recomp_jump(c, 0x9c0d65u); return;
}
__attribute__((noinline)) void fn_009c0d65(X86 *RECOMP_CTX c) {
    wr32(0xae46f8u, (uint32_t)(c->r[0]));  /* 009c0d65 MOV dword ptr [0xae46f8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c0d6a RET */
}
__attribute__((noinline)) void fn_009c0d70(X86 *RECOMP_CTX c) {
    {   /* 009c0d70 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c0d75u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9c0d70u; recomp_jump(c, 0x9c0d75u); return;
}
__attribute__((noinline)) void fn_009c0d75(X86 *RECOMP_CTX c) {
    wr32(0xae46d4u, (uint32_t)(c->r[0]));  /* 009c0d75 MOV dword ptr [0xae46d4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c0d7a RET */
}
__attribute__((noinline)) void fn_009c0d80(X86 *RECOMP_CTX c) {
    {   /* 009c0d80 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c0d85u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9c0d80u; recomp_jump(c, 0x9c0d85u); return;
}
__attribute__((noinline)) void fn_009c0d85(X86 *RECOMP_CTX c) {
    wr32(0xae468cu, (uint32_t)(c->r[0]));  /* 009c0d85 MOV dword ptr [0xae468c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c0d8a RET */
}
__attribute__((noinline)) void fn_009c0d90(X86 *RECOMP_CTX c) {
    {   /* 009c0d90 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c0d95u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9c0d90u; recomp_jump(c, 0x9c0d95u); return;
}
__attribute__((noinline)) void fn_009c0d95(X86 *RECOMP_CTX c) {
    wr32(0xae470cu, (uint32_t)(c->r[0]));  /* 009c0d95 MOV dword ptr [0xae470c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c0d9a RET */
}
__attribute__((noinline)) void fn_009c0da0(X86 *RECOMP_CTX c) {
    {   /* 009c0da0 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c0da5u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9c0da0u; recomp_jump(c, 0x9c0da5u); return;
}
__attribute__((noinline)) void fn_009c0da5(X86 *RECOMP_CTX c) {
    wr32(0xae46a4u, (uint32_t)(c->r[0]));  /* 009c0da5 MOV dword ptr [0xae46a4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c0daa RET */
}
__attribute__((noinline)) void fn_009c0db0(X86 *RECOMP_CTX c) {
    {   /* 009c0db0 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c0db5u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9c0db0u; recomp_jump(c, 0x9c0db5u); return;
}
__attribute__((noinline)) void fn_009c0db5(X86 *RECOMP_CTX c) {
    wr32(0xae46acu, (uint32_t)(c->r[0]));  /* 009c0db5 MOV dword ptr [0xae46ac],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c0dba RET */
}
__attribute__((noinline)) void fn_009c0dc0(X86 *RECOMP_CTX c) {
    {   /* 009c0dc0 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c0dc5u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9c0dc0u; recomp_jump(c, 0x9c0dc5u); return;
}
__attribute__((noinline)) void fn_009c0dc5(X86 *RECOMP_CTX c) {
    wr32(0xae4710u, (uint32_t)(c->r[0]));  /* 009c0dc5 MOV dword ptr [0xae4710],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c0dca RET */
}
__attribute__((noinline)) void fn_009c0dd0(X86 *RECOMP_CTX c) {
    {   /* 009c0dd0 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c0dd5u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9c0dd0u; recomp_jump(c, 0x9c0dd5u); return;
}
__attribute__((noinline)) void fn_009c0dd5(X86 *RECOMP_CTX c) {
    wr32(0xae46f0u, (uint32_t)(c->r[0]));  /* 009c0dd5 MOV dword ptr [0xae46f0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c0dda RET */
}
__attribute__((noinline)) void fn_009c0de0(X86 *RECOMP_CTX c) {
    {   /* 009c0de0 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c0de5u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9c0de0u; recomp_jump(c, 0x9c0de5u); return;
}
__attribute__((noinline)) void fn_009c0de5(X86 *RECOMP_CTX c) {
    wr32(0xae46a8u, (uint32_t)(c->r[0]));  /* 009c0de5 MOV dword ptr [0xae46a8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c0dea RET */
}
__attribute__((noinline)) void fn_009c0df0(X86 *RECOMP_CTX c) {
    {   /* 009c0df0 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c0df5u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9c0df0u; recomp_jump(c, 0x9c0df5u); return;
}
__attribute__((noinline)) void fn_009c0df5(X86 *RECOMP_CTX c) {
    wr32(0xae4708u, (uint32_t)(c->r[0]));  /* 009c0df5 MOV dword ptr [0xae4708],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c0dfa RET */
}
__attribute__((noinline)) void fn_009c0e00(X86 *RECOMP_CTX c) {
    {   /* 009c0e00 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c0e05u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9c0e00u; recomp_jump(c, 0x9c0e05u); return;
}
__attribute__((noinline)) void fn_009c0e05(X86 *RECOMP_CTX c) {
    wr32(0xae4694u, (uint32_t)(c->r[0]));  /* 009c0e05 MOV dword ptr [0xae4694],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c0e0a RET */
}
__attribute__((noinline)) void fn_009c0e10(X86 *RECOMP_CTX c) {
    {   /* 009c0e10 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c0e15u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9c0e10u; recomp_jump(c, 0x9c0e15u); return;
}
__attribute__((noinline)) void fn_009c0e15(X86 *RECOMP_CTX c) {
    wr32(0xae46c8u, (uint32_t)(c->r[0]));  /* 009c0e15 MOV dword ptr [0xae46c8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c0e1a RET */
}
__attribute__((noinline)) void fn_009c0e20(X86 *RECOMP_CTX c) {
    {   /* 009c0e20 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c0e25u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9c0e20u; recomp_jump(c, 0x9c0e25u); return;
}
__attribute__((noinline)) void fn_009c0e25(X86 *RECOMP_CTX c) {
    wr32(0xae46e0u, (uint32_t)(c->r[0]));  /* 009c0e25 MOV dword ptr [0xae46e0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c0e2a RET */
}
__attribute__((noinline)) void fn_009c0e30(X86 *RECOMP_CTX c) {
    {   /* 009c0e30 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c0e35u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9c0e30u; recomp_jump(c, 0x9c0e35u); return;
}
__attribute__((noinline)) void fn_009c0e35(X86 *RECOMP_CTX c) {
    wr32(0xae46dcu, (uint32_t)(c->r[0]));  /* 009c0e35 MOV dword ptr [0xae46dc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c0e3a RET */
}
__attribute__((noinline)) void fn_009c0e40(X86 *RECOMP_CTX c) {
    {   /* 009c0e40 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c0e45u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9c0e40u; recomp_jump(c, 0x9c0e45u); return;
}
__attribute__((noinline)) void fn_009c0e45(X86 *RECOMP_CTX c) {
    wr32(0xae46ecu, (uint32_t)(c->r[0]));  /* 009c0e45 MOV dword ptr [0xae46ec],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c0e4a RET */
}
__attribute__((noinline)) void fn_009c0e50(X86 *RECOMP_CTX c) {
    {   /* 009c0e50 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c0e55u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9c0e50u; recomp_jump(c, 0x9c0e55u); return;
}
__attribute__((noinline)) void fn_009c0e55(X86 *RECOMP_CTX c) {
    wr32(0xae46d8u, (uint32_t)(c->r[0]));  /* 009c0e55 MOV dword ptr [0xae46d8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c0e5a RET */
}
__attribute__((noinline)) void fn_009c0e60(X86 *RECOMP_CTX c) {
    {   /* 009c0e60 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c0e65u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9c0e60u; recomp_jump(c, 0x9c0e65u); return;
}
__attribute__((noinline)) void fn_009c0e65(X86 *RECOMP_CTX c) {
    wr32(0xae46b0u, (uint32_t)(c->r[0]));  /* 009c0e65 MOV dword ptr [0xae46b0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c0e6a RET */
}
__attribute__((noinline)) void fn_009c0e70(X86 *RECOMP_CTX c) {
    {   /* 009c0e70 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c0e75u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9c0e70u; recomp_jump(c, 0x9c0e75u); return;
}
__attribute__((noinline)) void fn_009c0e75(X86 *RECOMP_CTX c) {
    wr32(0xae46f4u, (uint32_t)(c->r[0]));  /* 009c0e75 MOV dword ptr [0xae46f4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c0e7a RET */
}
__attribute__((noinline)) void fn_009c0e80(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae4704u;  /* 009c0e80 MOV ECX,0xae4704 */
    c->eip = 0x9c0e85u; recomp_jump(c, 0x6f0c20u); return;  /* 009c0e85 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009c0e90(X86 *RECOMP_CTX c) {
    {   /* 009c0e90 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c0e95 PUSH 0xa2fe4c */
        uint32_t v_ = 0xa2fe4cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae46e4u;  /* 009c0e9a MOV ECX,0xae46e4 */
    {   /* 009c0e9f CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c0ea4u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9c0e9fu; recomp_jump(c, 0x9c0ea4u); return;
}
__attribute__((noinline)) void fn_009c0ea4(X86 *RECOMP_CTX c) {
    {   /* 009c0ea4 PUSH 0x9e87b0 */
        uint32_t v_ = 0x9e87b0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c0ea9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9c0eaeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9c0ea9u; recomp_jump(c, 0x9c0eaeu); return;
}
__attribute__((noinline)) void fn_009c0eae(X86 *RECOMP_CTX c) {
    {   /* 009c0eae POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c0eaf RET */
}
__attribute__((noinline)) void fn_009c0eb0(X86 *RECOMP_CTX c) {
    {   /* 009c0eb0 PUSH 0x40400000 */
        uint32_t v_ = 0x40400000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c0eb5 PUSH 0xa2fe68 */
        uint32_t v_ = 0xa2fe68u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae46fcu;  /* 009c0eba MOV ECX,0xae46fc */
    {   /* 009c0ebf CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c0ec4u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9c0ebfu; recomp_jump(c, 0x9c0ec4u); return;
}
__attribute__((noinline)) void fn_009c0ec4(X86 *RECOMP_CTX c) {
    {   /* 009c0ec4 PUSH 0x9e87c0 */
        uint32_t v_ = 0x9e87c0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c0ec9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9c0eceu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9c0ec9u; recomp_jump(c, 0x9c0eceu); return;
}
__attribute__((noinline)) void fn_009c0ece(X86 *RECOMP_CTX c) {
    {   /* 009c0ece POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c0ecf RET */
}
__attribute__((noinline)) void fn_009c0ed0(X86 *RECOMP_CTX c) {
    {   /* 009c0ed0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c0ed2 PUSH 0xa2fe80 */
        uint32_t v_ = 0xa2fe80u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae46ccu;  /* 009c0ed7 MOV ECX,0xae46cc */
    {   /* 009c0edc CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c0ee1u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9c0edcu; recomp_jump(c, 0x9c0ee1u); return;
}
__attribute__((noinline)) void fn_009c0ee1(X86 *RECOMP_CTX c) {
    {   /* 009c0ee1 PUSH 0x9e87d0 */
        uint32_t v_ = 0x9e87d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c0ee6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9c0eebu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9c0ee6u; recomp_jump(c, 0x9c0eebu); return;
}
__attribute__((noinline)) void fn_009c0eeb(X86 *RECOMP_CTX c) {
    {   /* 009c0eeb POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c0eec RET */
}
__attribute__((noinline)) void fn_009c0ef0(X86 *RECOMP_CTX c) {
    {   /* 009c0ef0 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c0ef5u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9c0ef0u; recomp_jump(c, 0x9c0ef5u); return;
}
__attribute__((noinline)) void fn_009c0ef5(X86 *RECOMP_CTX c) {
    wr32(0xae47ccu, (uint32_t)(c->r[0]));  /* 009c0ef5 MOV dword ptr [0xae47cc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c0efa RET */
}
__attribute__((noinline)) void fn_009c0f00(X86 *RECOMP_CTX c) {
    {   /* 009c0f00 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c0f05u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9c0f00u; recomp_jump(c, 0x9c0f05u); return;
}
__attribute__((noinline)) void fn_009c0f05(X86 *RECOMP_CTX c) {
    wr32(0xae47a8u, (uint32_t)(c->r[0]));  /* 009c0f05 MOV dword ptr [0xae47a8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c0f0a RET */
}
__attribute__((noinline)) void fn_009c0f10(X86 *RECOMP_CTX c) {
    {   /* 009c0f10 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c0f15u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9c0f10u; recomp_jump(c, 0x9c0f15u); return;
}
__attribute__((noinline)) void fn_009c0f15(X86 *RECOMP_CTX c) {
    wr32(0xae47c8u, (uint32_t)(c->r[0]));  /* 009c0f15 MOV dword ptr [0xae47c8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c0f1a RET */
}
__attribute__((noinline)) void fn_009c0f20(X86 *RECOMP_CTX c) {
    {   /* 009c0f20 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c0f25u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9c0f20u; recomp_jump(c, 0x9c0f25u); return;
}
__attribute__((noinline)) void fn_009c0f25(X86 *RECOMP_CTX c) {
    wr32(0xae48bcu, (uint32_t)(c->r[0]));  /* 009c0f25 MOV dword ptr [0xae48bc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c0f2a RET */
}
__attribute__((noinline)) void fn_009c0f30(X86 *RECOMP_CTX c) {
    {   /* 009c0f30 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c0f35u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9c0f30u; recomp_jump(c, 0x9c0f35u); return;
}
__attribute__((noinline)) void fn_009c0f35(X86 *RECOMP_CTX c) {
    wr32(0xae4814u, (uint32_t)(c->r[0]));  /* 009c0f35 MOV dword ptr [0xae4814],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c0f3a RET */
}
__attribute__((noinline)) void fn_009c0f40(X86 *RECOMP_CTX c) {
    {   /* 009c0f40 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c0f45u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9c0f40u; recomp_jump(c, 0x9c0f45u); return;
}
__attribute__((noinline)) void fn_009c0f45(X86 *RECOMP_CTX c) {
    wr32(0xae479cu, (uint32_t)(c->r[0]));  /* 009c0f45 MOV dword ptr [0xae479c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c0f4a RET */
}
__attribute__((noinline)) void fn_009c0f50(X86 *RECOMP_CTX c) {
    {   /* 009c0f50 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c0f55u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9c0f50u; recomp_jump(c, 0x9c0f55u); return;
}
__attribute__((noinline)) void fn_009c0f55(X86 *RECOMP_CTX c) {
    wr32(0xae48f8u, (uint32_t)(c->r[0]));  /* 009c0f55 MOV dword ptr [0xae48f8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c0f5a RET */
}
__attribute__((noinline)) void fn_009c0f60(X86 *RECOMP_CTX c) {
    {   /* 009c0f60 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c0f65u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9c0f60u; recomp_jump(c, 0x9c0f65u); return;
}
__attribute__((noinline)) void fn_009c0f65(X86 *RECOMP_CTX c) {
    wr32(0xae47b0u, (uint32_t)(c->r[0]));  /* 009c0f65 MOV dword ptr [0xae47b0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c0f6a RET */
}
__attribute__((noinline)) void fn_009c0f70(X86 *RECOMP_CTX c) {
    {   /* 009c0f70 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c0f75u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9c0f70u; recomp_jump(c, 0x9c0f75u); return;
}
__attribute__((noinline)) void fn_009c0f75(X86 *RECOMP_CTX c) {
    wr32(0xae47c0u, (uint32_t)(c->r[0]));  /* 009c0f75 MOV dword ptr [0xae47c0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c0f7a RET */
}
__attribute__((noinline)) void fn_009c0f80(X86 *RECOMP_CTX c) {
    {   /* 009c0f80 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c0f85u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9c0f80u; recomp_jump(c, 0x9c0f85u); return;
}
__attribute__((noinline)) void fn_009c0f85(X86 *RECOMP_CTX c) {
    wr32(0xae4904u, (uint32_t)(c->r[0]));  /* 009c0f85 MOV dword ptr [0xae4904],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c0f8a RET */
}
__attribute__((noinline)) void fn_009c0f90(X86 *RECOMP_CTX c) {
    {   /* 009c0f90 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c0f95u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9c0f90u; recomp_jump(c, 0x9c0f95u); return;
}
__attribute__((noinline)) void fn_009c0f95(X86 *RECOMP_CTX c) {
    wr32(0xae4878u, (uint32_t)(c->r[0]));  /* 009c0f95 MOV dword ptr [0xae4878],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c0f9a RET */
}
__attribute__((noinline)) void fn_009c0fa0(X86 *RECOMP_CTX c) {
    {   /* 009c0fa0 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c0fa5u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9c0fa0u; recomp_jump(c, 0x9c0fa5u); return;
}
__attribute__((noinline)) void fn_009c0fa5(X86 *RECOMP_CTX c) {
    wr32(0xae47bcu, (uint32_t)(c->r[0]));  /* 009c0fa5 MOV dword ptr [0xae47bc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c0faa RET */
}
__attribute__((noinline)) void fn_009c0fb0(X86 *RECOMP_CTX c) {
    {   /* 009c0fb0 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c0fb5u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9c0fb0u; recomp_jump(c, 0x9c0fb5u); return;
}
__attribute__((noinline)) void fn_009c0fb5(X86 *RECOMP_CTX c) {
    wr32(0xae48f4u, (uint32_t)(c->r[0]));  /* 009c0fb5 MOV dword ptr [0xae48f4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c0fba RET */
}
__attribute__((noinline)) void fn_009c0fc0(X86 *RECOMP_CTX c) {
    {   /* 009c0fc0 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c0fc5u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9c0fc0u; recomp_jump(c, 0x9c0fc5u); return;
}
__attribute__((noinline)) void fn_009c0fc5(X86 *RECOMP_CTX c) {
    wr32(0xae47acu, (uint32_t)(c->r[0]));  /* 009c0fc5 MOV dword ptr [0xae47ac],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c0fca RET */
}
__attribute__((noinline)) void fn_009c0fd0(X86 *RECOMP_CTX c) {
    {   /* 009c0fd0 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c0fd5u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9c0fd0u; recomp_jump(c, 0x9c0fd5u); return;
}
__attribute__((noinline)) void fn_009c0fd5(X86 *RECOMP_CTX c) {
    wr32(0xae47d8u, (uint32_t)(c->r[0]));  /* 009c0fd5 MOV dword ptr [0xae47d8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c0fda RET */
}
__attribute__((noinline)) void fn_009c0fe0(X86 *RECOMP_CTX c) {
    {   /* 009c0fe0 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c0fe5u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9c0fe0u; recomp_jump(c, 0x9c0fe5u); return;
}
__attribute__((noinline)) void fn_009c0fe5(X86 *RECOMP_CTX c) {
    wr32(0xae4828u, (uint32_t)(c->r[0]));  /* 009c0fe5 MOV dword ptr [0xae4828],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c0fea RET */
}
__attribute__((noinline)) void fn_009c0ff0(X86 *RECOMP_CTX c) {
    {   /* 009c0ff0 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c0ff5u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9c0ff0u; recomp_jump(c, 0x9c0ff5u); return;
}
__attribute__((noinline)) void fn_009c0ff5(X86 *RECOMP_CTX c) {
    wr32(0xae4824u, (uint32_t)(c->r[0]));  /* 009c0ff5 MOV dword ptr [0xae4824],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c0ffa RET */
}
__attribute__((noinline)) void fn_009c1000(X86 *RECOMP_CTX c) {
    {   /* 009c1000 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c1005u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9c1000u; recomp_jump(c, 0x9c1005u); return;
}
__attribute__((noinline)) void fn_009c1005(X86 *RECOMP_CTX c) {
    wr32(0xae4874u, (uint32_t)(c->r[0]));  /* 009c1005 MOV dword ptr [0xae4874],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c100a RET */
}
__attribute__((noinline)) void fn_009c1010(X86 *RECOMP_CTX c) {
    {   /* 009c1010 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c1015u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9c1010u; recomp_jump(c, 0x9c1015u); return;
}
__attribute__((noinline)) void fn_009c1015(X86 *RECOMP_CTX c) {
    wr32(0xae4818u, (uint32_t)(c->r[0]));  /* 009c1015 MOV dword ptr [0xae4818],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c101a RET */
}
__attribute__((noinline)) void fn_009c1020(X86 *RECOMP_CTX c) {
    {   /* 009c1020 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c1025u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9c1020u; recomp_jump(c, 0x9c1025u); return;
}
__attribute__((noinline)) void fn_009c1025(X86 *RECOMP_CTX c) {
    wr32(0xae47c4u, (uint32_t)(c->r[0]));  /* 009c1025 MOV dword ptr [0xae47c4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c102a RET */
}
__attribute__((noinline)) void fn_009c1030(X86 *RECOMP_CTX c) {
    {   /* 009c1030 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c1035u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9c1030u; recomp_jump(c, 0x9c1035u); return;
}
__attribute__((noinline)) void fn_009c1035(X86 *RECOMP_CTX c) {
    wr32(0xae4888u, (uint32_t)(c->r[0]));  /* 009c1035 MOV dword ptr [0xae4888],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c103a RET */
}
__attribute__((noinline)) void fn_009c1040(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae48c8u;  /* 009c1040 MOV ECX,0xae48c8 */
    c->eip = 0x9c1045u; recomp_jump(c, 0x6f0c20u); return;  /* 009c1045 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009c1050(X86 *RECOMP_CTX c) {
    {   /* 009c1050 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c1052 PUSH 0xa307c0 */
        uint32_t v_ = 0xa307c0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae482cu;  /* 009c1057 MOV ECX,0xae482c */
    {   /* 009c105c CALL 0x4042f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c1061u);
        recomp_call(c, 0x4042f0u);
    }
    c->eip = 0x9c105cu; recomp_jump(c, 0x9c1061u); return;
}
__attribute__((noinline)) void fn_009c1061(X86 *RECOMP_CTX c) {
    {   /* 009c1061 PUSH 0x9e8800 */
        uint32_t v_ = 0x9e8800u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c1066 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9c106bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9c1066u; recomp_jump(c, 0x9c106bu); return;
}
__attribute__((noinline)) void fn_009c106b(X86 *RECOMP_CTX c) {
    {   /* 009c106b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c106c RET */
}
__attribute__((noinline)) void fn_009c1070(X86 *RECOMP_CTX c) {
    {   /* 009c1070 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c1072 PUSH 0xa307dc */
        uint32_t v_ = 0xa307dcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae47f4u;  /* 009c1077 MOV ECX,0xae47f4 */
    {   /* 009c107c CALL 0x4042f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c1081u);
        recomp_call(c, 0x4042f0u);
    }
    c->eip = 0x9c107cu; recomp_jump(c, 0x9c1081u); return;
}
__attribute__((noinline)) void fn_009c1081(X86 *RECOMP_CTX c) {
    {   /* 009c1081 PUSH 0x9e8810 */
        uint32_t v_ = 0x9e8810u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c1086 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9c108bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9c1086u; recomp_jump(c, 0x9c108bu); return;
}
__attribute__((noinline)) void fn_009c108b(X86 *RECOMP_CTX c) {
    {   /* 009c108b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c108c RET */
}
__attribute__((noinline)) void fn_009c1090(X86 *RECOMP_CTX c) {
    {   /* 009c1090 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c1092 PUSH 0xa307f8 */
        uint32_t v_ = 0xa307f8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae47e4u;  /* 009c1097 MOV ECX,0xae47e4 */
    {   /* 009c109c CALL 0x4042f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c10a1u);
        recomp_call(c, 0x4042f0u);
    }
    c->eip = 0x9c109cu; recomp_jump(c, 0x9c10a1u); return;
}
__attribute__((noinline)) void fn_009c10a1(X86 *RECOMP_CTX c) {
    {   /* 009c10a1 PUSH 0x9e8820 */
        uint32_t v_ = 0x9e8820u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c10a6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9c10abu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9c10a6u; recomp_jump(c, 0x9c10abu); return;
}
__attribute__((noinline)) void fn_009c10ab(X86 *RECOMP_CTX c) {
    {   /* 009c10ab POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c10ac RET */
}
__attribute__((noinline)) void fn_009c10b0(X86 *RECOMP_CTX c) {
    {   /* 009c10b0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c10b2 PUSH 0xa30818 */
        uint32_t v_ = 0xa30818u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae4794u;  /* 009c10b7 MOV ECX,0xae4794 */
    {   /* 009c10bc CALL 0x4042f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c10c1u);
        recomp_call(c, 0x4042f0u);
    }
    c->eip = 0x9c10bcu; recomp_jump(c, 0x9c10c1u); return;
}
__attribute__((noinline)) void fn_009c10c1(X86 *RECOMP_CTX c) {
    {   /* 009c10c1 PUSH 0x9e8830 */
        uint32_t v_ = 0x9e8830u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c10c6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9c10cbu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9c10c6u; recomp_jump(c, 0x9c10cbu); return;
}
__attribute__((noinline)) void fn_009c10cb(X86 *RECOMP_CTX c) {
    {   /* 009c10cb POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c10cc RET */
}
__attribute__((noinline)) void fn_009c10d0(X86 *RECOMP_CTX c) {
    {   /* 009c10d0 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c10d2 PUSH 0xa3083c */
        uint32_t v_ = 0xa3083cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae47b4u;  /* 009c10d7 MOV ECX,0xae47b4 */
    {   /* 009c10dc CALL 0x4042f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c10e1u);
        recomp_call(c, 0x4042f0u);
    }
    c->eip = 0x9c10dcu; recomp_jump(c, 0x9c10e1u); return;
}
__attribute__((noinline)) void fn_009c10e1(X86 *RECOMP_CTX c) {
    {   /* 009c10e1 PUSH 0x9e8840 */
        uint32_t v_ = 0x9e8840u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c10e6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9c10ebu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9c10e6u; recomp_jump(c, 0x9c10ebu); return;
}
__attribute__((noinline)) void fn_009c10eb(X86 *RECOMP_CTX c) {
    {   /* 009c10eb POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c10ec RET */
}
__attribute__((noinline)) void fn_009c10f0(X86 *RECOMP_CTX c) {
    {   /* 009c10f0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c10f2 PUSH 0xa30854 */
        uint32_t v_ = 0xa30854u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae47ecu;  /* 009c10f7 MOV ECX,0xae47ec */
    {   /* 009c10fc CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c1101u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9c10fcu; recomp_jump(c, 0x9c1101u); return;
}
__attribute__((noinline)) void fn_009c1101(X86 *RECOMP_CTX c) {
    {   /* 009c1101 PUSH 0x9e8850 */
        uint32_t v_ = 0x9e8850u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c1106 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9c110bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9c1106u; recomp_jump(c, 0x9c110bu); return;
}
__attribute__((noinline)) void fn_009c110b(X86 *RECOMP_CTX c) {
    {   /* 009c110b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c110c RET */
}
__attribute__((noinline)) void fn_009c1110(X86 *RECOMP_CTX c) {
    {   /* 009c1110 PUSH 0x9eb416 */
        uint32_t v_ = 0x9eb416u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c1115 PUSH 0xa3086c */
        uint32_t v_ = 0xa3086cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae47a0u;  /* 009c111a MOV ECX,0xae47a0 */
    {   /* 009c111f CALL 0x40d140 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c1124u);
        recomp_call(c, 0x40d140u);
    }
    c->eip = 0x9c111fu; recomp_jump(c, 0x9c1124u); return;
}
__attribute__((noinline)) void fn_009c1124(X86 *RECOMP_CTX c) {
    {   /* 009c1124 PUSH 0x9e8860 */
        uint32_t v_ = 0x9e8860u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c1129 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9c112eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9c1129u; recomp_jump(c, 0x9c112eu); return;
}
__attribute__((noinline)) void fn_009c112e(X86 *RECOMP_CTX c) {
    {   /* 009c112e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c112f RET */
}
__attribute__((noinline)) void fn_009c1130(X86 *RECOMP_CTX c) {
    {   /* 009c1130 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c1135 PUSH 0xa30888 */
        uint32_t v_ = 0xa30888u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae481cu;  /* 009c113a MOV ECX,0xae481c */
    {   /* 009c113f CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c1144u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9c113fu; recomp_jump(c, 0x9c1144u); return;
}
__attribute__((noinline)) void fn_009c1144(X86 *RECOMP_CTX c) {
    {   /* 009c1144 PUSH 0x9e8870 */
        uint32_t v_ = 0x9e8870u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c1149 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9c114eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9c1149u; recomp_jump(c, 0x9c114eu); return;
}
__attribute__((noinline)) void fn_009c114e(X86 *RECOMP_CTX c) {
    {   /* 009c114e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c114f RET */
}
__attribute__((noinline)) void fn_009c1150(X86 *RECOMP_CTX c) {
    {   /* 009c1150 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c1152 PUSH 0xa308a0 */
        uint32_t v_ = 0xa308a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae47d0u;  /* 009c1157 MOV ECX,0xae47d0 */
    {   /* 009c115c CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c1161u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9c115cu; recomp_jump(c, 0x9c1161u); return;
}
__attribute__((noinline)) void fn_009c1161(X86 *RECOMP_CTX c) {
    {   /* 009c1161 PUSH 0x9e8880 */
        uint32_t v_ = 0x9e8880u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c1166 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9c116bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9c1166u; recomp_jump(c, 0x9c116bu); return;
}
__attribute__((noinline)) void fn_009c116b(X86 *RECOMP_CTX c) {
    {   /* 009c116b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c116c RET */
}
__attribute__((noinline)) void fn_009c1170(X86 *RECOMP_CTX c) {
    {   /* 009c1170 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c1172 PUSH 0xa308c0 */
        uint32_t v_ = 0xa308c0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae47fcu;  /* 009c1177 MOV ECX,0xae47fc */
    {   /* 009c117c CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c1181u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9c117cu; recomp_jump(c, 0x9c1181u); return;
}
__attribute__((noinline)) void fn_009c1181(X86 *RECOMP_CTX c) {
    {   /* 009c1181 PUSH 0x9e8890 */
        uint32_t v_ = 0x9e8890u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c1186 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9c118bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9c1186u; recomp_jump(c, 0x9c118bu); return;
}
__attribute__((noinline)) void fn_009c118b(X86 *RECOMP_CTX c) {
    {   /* 009c118b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c118c RET */
}
__attribute__((noinline)) void fn_009c1190(X86 *RECOMP_CTX c) {
    {   /* 009c1190 PUSH 0x6 */
        uint32_t v_ = 0x6u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c1192 PUSH 0xa308e0 */
        uint32_t v_ = 0xa308e0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae477cu;  /* 009c1197 MOV ECX,0xae477c */
    {   /* 009c119c CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c11a1u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9c119cu; recomp_jump(c, 0x9c11a1u); return;
}
__attribute__((noinline)) void fn_009c11a1(X86 *RECOMP_CTX c) {
    {   /* 009c11a1 PUSH 0x9e88a0 */
        uint32_t v_ = 0x9e88a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c11a6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9c11abu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9c11a6u; recomp_jump(c, 0x9c11abu); return;
}
__attribute__((noinline)) void fn_009c11ab(X86 *RECOMP_CTX c) {
    {   /* 009c11ab POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c11ac RET */
}
__attribute__((noinline)) void fn_009c11b0(X86 *RECOMP_CTX c) {
    {   /* 009c11b0 PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c11b2 PUSH 0xa30900 */
        uint32_t v_ = 0xa30900u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae483cu;  /* 009c11b7 MOV ECX,0xae483c */
    {   /* 009c11bc CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c11c1u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9c11bcu; recomp_jump(c, 0x9c11c1u); return;
}
__attribute__((noinline)) void fn_009c11c1(X86 *RECOMP_CTX c) {
    {   /* 009c11c1 PUSH 0x9e88b0 */
        uint32_t v_ = 0x9e88b0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c11c6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9c11cbu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9c11c6u; recomp_jump(c, 0x9c11cbu); return;
}
__attribute__((noinline)) void fn_009c11cb(X86 *RECOMP_CTX c) {
    {   /* 009c11cb POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c11cc RET */
}
__attribute__((noinline)) void fn_009c11d0(X86 *RECOMP_CTX c) {
    {   /* 009c11d0 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c11d5 PUSH 0xa30920 */
        uint32_t v_ = 0xa30920u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae48d8u;  /* 009c11da MOV ECX,0xae48d8 */
    {   /* 009c11df CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c11e4u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9c11dfu; recomp_jump(c, 0x9c11e4u); return;
}
__attribute__((noinline)) void fn_009c11e4(X86 *RECOMP_CTX c) {
    {   /* 009c11e4 PUSH 0x9e88c0 */
        uint32_t v_ = 0x9e88c0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c11e9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9c11eeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9c11e9u; recomp_jump(c, 0x9c11eeu); return;
}
__attribute__((noinline)) void fn_009c11ee(X86 *RECOMP_CTX c) {
    {   /* 009c11ee POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c11ef RET */
}
__attribute__((noinline)) void fn_009c11f0(X86 *RECOMP_CTX c) {
    {   /* 009c11f0 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c11f5 PUSH 0xa30940 */
        uint32_t v_ = 0xa30940u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae47dcu;  /* 009c11fa MOV ECX,0xae47dc */
    {   /* 009c11ff CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c1204u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9c11ffu; recomp_jump(c, 0x9c1204u); return;
}
__attribute__((noinline)) void fn_009c1204(X86 *RECOMP_CTX c) {
    {   /* 009c1204 PUSH 0x9e88d0 */
        uint32_t v_ = 0x9e88d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c1209 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9c120eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9c1209u; recomp_jump(c, 0x9c120eu); return;
}
__attribute__((noinline)) void fn_009c120e(X86 *RECOMP_CTX c) {
    {   /* 009c120e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c120f RET */
}
__attribute__((noinline)) void fn_009c1210(X86 *RECOMP_CTX c) {
    {   /* 009c1210 PUSH 0x3ca3d70a */
        uint32_t v_ = 0x3ca3d70au;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c1215 PUSH 0xa30960 */
        uint32_t v_ = 0xa30960u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae4784u;  /* 009c121a MOV ECX,0xae4784 */
    {   /* 009c121f CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c1224u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9c121fu; recomp_jump(c, 0x9c1224u); return;
}
__attribute__((noinline)) void fn_009c1224(X86 *RECOMP_CTX c) {
    {   /* 009c1224 PUSH 0x9e88e0 */
        uint32_t v_ = 0x9e88e0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c1229 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9c122eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9c1229u; recomp_jump(c, 0x9c122eu); return;
}
__attribute__((noinline)) void fn_009c122e(X86 *RECOMP_CTX c) {
    {   /* 009c122e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c122f RET */
}
__attribute__((noinline)) void fn_009c1230(X86 *RECOMP_CTX c) {
    {   /* 009c1230 PUSH 0x3ca3d70a */
        uint32_t v_ = 0x3ca3d70au;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c1235 PUSH 0xa30980 */
        uint32_t v_ = 0xa30980u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae486cu;  /* 009c123a MOV ECX,0xae486c */
    {   /* 009c123f CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c1244u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9c123fu; recomp_jump(c, 0x9c1244u); return;
}
__attribute__((noinline)) void fn_009c1244(X86 *RECOMP_CTX c) {
    {   /* 009c1244 PUSH 0x9e88f0 */
        uint32_t v_ = 0x9e88f0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c1249 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9c124eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9c1249u; recomp_jump(c, 0x9c124eu); return;
}
__attribute__((noinline)) void fn_009c124e(X86 *RECOMP_CTX c) {
    {   /* 009c124e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c124f RET */
}
__attribute__((noinline)) void fn_009c1250(X86 *RECOMP_CTX c) {
    {   /* 009c1250 PUSH 0x3b03126f */
        uint32_t v_ = 0x3b03126fu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c1255 PUSH 0xa309a0 */
        uint32_t v_ = 0xa309a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae484cu;  /* 009c125a MOV ECX,0xae484c */
    {   /* 009c125f CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c1264u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9c125fu; recomp_jump(c, 0x9c1264u); return;
}
__attribute__((noinline)) void fn_009c1264(X86 *RECOMP_CTX c) {
    {   /* 009c1264 PUSH 0x9e8900 */
        uint32_t v_ = 0x9e8900u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c1269 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9c126eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9c1269u; recomp_jump(c, 0x9c126eu); return;
}
__attribute__((noinline)) void fn_009c126e(X86 *RECOMP_CTX c) {
    {   /* 009c126e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c126f RET */
}
__attribute__((noinline)) void fn_009c1270(X86 *RECOMP_CTX c) {
    {   /* 009c1270 PUSH 0x40066666 */
        uint32_t v_ = 0x40066666u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c1275 PUSH 0xa309bc */
        uint32_t v_ = 0xa309bcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae48fcu;  /* 009c127a MOV ECX,0xae48fc */
    {   /* 009c127f CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c1284u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9c127fu; recomp_jump(c, 0x9c1284u); return;
}
__attribute__((noinline)) void fn_009c1284(X86 *RECOMP_CTX c) {
    {   /* 009c1284 PUSH 0x9e8910 */
        uint32_t v_ = 0x9e8910u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c1289 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9c128eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9c1289u; recomp_jump(c, 0x9c128eu); return;
}
__attribute__((noinline)) void fn_009c128e(X86 *RECOMP_CTX c) {
    {   /* 009c128e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c128f RET */
}
__attribute__((noinline)) void fn_009c1290(X86 *RECOMP_CTX c) {
    {   /* 009c1290 PUSH 0x40000000 */
        uint32_t v_ = 0x40000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c1295 PUSH 0xa309d0 */
        uint32_t v_ = 0xa309d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae48c0u;  /* 009c129a MOV ECX,0xae48c0 */
    {   /* 009c129f CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c12a4u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9c129fu; recomp_jump(c, 0x9c12a4u); return;
}
__attribute__((noinline)) void fn_009c12a4(X86 *RECOMP_CTX c) {
    {   /* 009c12a4 PUSH 0x9e8920 */
        uint32_t v_ = 0x9e8920u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c12a9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9c12aeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9c12a9u; recomp_jump(c, 0x9c12aeu); return;
}
__attribute__((noinline)) void fn_009c12ae(X86 *RECOMP_CTX c) {
    {   /* 009c12ae POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c12af RET */
}
__attribute__((noinline)) void fn_009c12b0(X86 *RECOMP_CTX c) {
    {   /* 009c12b0 PUSH 0x3e4ccccd */
        uint32_t v_ = 0x3e4ccccdu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c12b5 PUSH 0xa309ec */
        uint32_t v_ = 0xa309ecu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae4804u;  /* 009c12ba MOV ECX,0xae4804 */
    {   /* 009c12bf CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c12c4u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9c12bfu; recomp_jump(c, 0x9c12c4u); return;
}
__attribute__((noinline)) void fn_009c12c4(X86 *RECOMP_CTX c) {
    {   /* 009c12c4 PUSH 0x9e8930 */
        uint32_t v_ = 0x9e8930u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c12c9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9c12ceu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9c12c9u; recomp_jump(c, 0x9c12ceu); return;
}
__attribute__((noinline)) void fn_009c12ce(X86 *RECOMP_CTX c) {
    {   /* 009c12ce POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c12cf RET */
}
__attribute__((noinline)) void fn_009c12d0(X86 *RECOMP_CTX c) {
    {   /* 009c12d0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c12d2 PUSH 0xa30a08 */
        uint32_t v_ = 0xa30a08u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae478cu;  /* 009c12d7 MOV ECX,0xae478c */
    {   /* 009c12dc CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c12e1u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9c12dcu; recomp_jump(c, 0x9c12e1u); return;
}
__attribute__((noinline)) void fn_009c12e1(X86 *RECOMP_CTX c) {
    {   /* 009c12e1 PUSH 0x9e8940 */
        uint32_t v_ = 0x9e8940u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c12e6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9c12ebu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9c12e6u; recomp_jump(c, 0x9c12ebu); return;
}
__attribute__((noinline)) void fn_009c12eb(X86 *RECOMP_CTX c) {
    {   /* 009c12eb POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c12ec RET */
}
__attribute__((noinline)) void fn_009c12f0(X86 *RECOMP_CTX c) {
    {   /* 009c12f0 PUSH 0x3e99999a */
        uint32_t v_ = 0x3e99999au;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c12f5 PUSH 0xa30a20 */
        uint32_t v_ = 0xa30a20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae480cu;  /* 009c12fa MOV ECX,0xae480c */
    {   /* 009c12ff CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c1304u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9c12ffu; recomp_jump(c, 0x9c1304u); return;
}
__attribute__((noinline)) void fn_009c1304(X86 *RECOMP_CTX c) {
    {   /* 009c1304 PUSH 0x9e8950 */
        uint32_t v_ = 0x9e8950u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c1309 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9c130eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9c1309u; recomp_jump(c, 0x9c130eu); return;
}
__attribute__((noinline)) void fn_009c130e(X86 *RECOMP_CTX c) {
    {   /* 009c130e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c130f RET */
}
__attribute__((noinline)) void fn_009c1310(X86 *RECOMP_CTX c) {
    {   /* 009c1310 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c1312 PUSH 0xa30a38 */
        uint32_t v_ = 0xa30a38u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae4844u;  /* 009c1317 MOV ECX,0xae4844 */
    {   /* 009c131c CALL 0x4042f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c1321u);
        recomp_call(c, 0x4042f0u);
    }
    c->eip = 0x9c131cu; recomp_jump(c, 0x9c1321u); return;
}
__attribute__((noinline)) void fn_009c1321(X86 *RECOMP_CTX c) {
    {   /* 009c1321 PUSH 0x9e8960 */
        uint32_t v_ = 0x9e8960u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c1326 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9c132bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9c1326u; recomp_jump(c, 0x9c132bu); return;
}
__attribute__((noinline)) void fn_009c132b(X86 *RECOMP_CTX c) {
    {   /* 009c132b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c132c RET */
}
__attribute__((noinline)) void fn_009c1330(X86 *RECOMP_CTX c) {
    {   /* 009c1330 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c1332 PUSH 0xa30a50 */
        uint32_t v_ = 0xa30a50u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae48e0u;  /* 009c1337 MOV ECX,0xae48e0 */
    {   /* 009c133c CALL 0x4042f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c1341u);
        recomp_call(c, 0x4042f0u);
    }
    c->eip = 0x9c133cu; recomp_jump(c, 0x9c1341u); return;
}
__attribute__((noinline)) void fn_009c1341(X86 *RECOMP_CTX c) {
    {   /* 009c1341 PUSH 0x9e8970 */
        uint32_t v_ = 0x9e8970u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c1346 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9c134bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9c1346u; recomp_jump(c, 0x9c134bu); return;
}
__attribute__((noinline)) void fn_009c134b(X86 *RECOMP_CTX c) {
    {   /* 009c134b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c134c RET */
}
__attribute__((noinline)) void fn_009c1350(X86 *RECOMP_CTX c) {
    {   /* 009c1350 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c1352 PUSH 0xa30a70 */
        uint32_t v_ = 0xa30a70u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae4864u;  /* 009c1357 MOV ECX,0xae4864 */
    {   /* 009c135c CALL 0x4042f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c1361u);
        recomp_call(c, 0x4042f0u);
    }
    c->eip = 0x9c135cu; recomp_jump(c, 0x9c1361u); return;
}
__attribute__((noinline)) void fn_009c1361(X86 *RECOMP_CTX c) {
    {   /* 009c1361 PUSH 0x9e8980 */
        uint32_t v_ = 0x9e8980u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c1366 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9c136bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9c1366u; recomp_jump(c, 0x9c136bu); return;
}
__attribute__((noinline)) void fn_009c136b(X86 *RECOMP_CTX c) {
    {   /* 009c136b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c136c RET */
}
__attribute__((noinline)) void fn_009c1370(X86 *RECOMP_CTX c) {
    {   /* 009c1370 PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c1372 PUSH 0xa30a88 */
        uint32_t v_ = 0xa30a88u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae4854u;  /* 009c1377 MOV ECX,0xae4854 */
    {   /* 009c137c CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c1381u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9c137cu; recomp_jump(c, 0x9c1381u); return;
}
__attribute__((noinline)) void fn_009c1381(X86 *RECOMP_CTX c) {
    {   /* 009c1381 PUSH 0x9e8990 */
        uint32_t v_ = 0x9e8990u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c1386 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9c138bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9c1386u; recomp_jump(c, 0x9c138bu); return;
}
__attribute__((noinline)) void fn_009c138b(X86 *RECOMP_CTX c) {
    {   /* 009c138b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c138c RET */
}
__attribute__((noinline)) void fn_009c1390(X86 *RECOMP_CTX c) {
    {   /* 009c1390 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c1392 PUSH 0xa30aa0 */
        uint32_t v_ = 0xa30aa0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae4834u;  /* 009c1397 MOV ECX,0xae4834 */
    {   /* 009c139c CALL 0x4042f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c13a1u);
        recomp_call(c, 0x4042f0u);
    }
    c->eip = 0x9c139cu; recomp_jump(c, 0x9c13a1u); return;
}
__attribute__((noinline)) void fn_009c13a1(X86 *RECOMP_CTX c) {
    {   /* 009c13a1 PUSH 0x9e89a0 */
        uint32_t v_ = 0x9e89a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c13a6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9c13abu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9c13a6u; recomp_jump(c, 0x9c13abu); return;
}
__attribute__((noinline)) void fn_009c13ab(X86 *RECOMP_CTX c) {
    {   /* 009c13ab POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c13ac RET */
}
__attribute__((noinline)) void fn_009c13b0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb482d0u);  /* 009c13b0 MOV EAX,dword ptr [0xb482d0] */
    c->r[1] = rd32(0xb482d4u);  /* 009c13b5 MOV ECX,dword ptr [0xb482d4] */
    c->r[2] = rd32(0xb482d8u);  /* 009c13bb MOV EDX,dword ptr [0xb482d8] */
    wr32(0xae487cu, (uint32_t)(c->r[0]));  /* 009c13c1 MOV dword ptr [0xae487c],EAX */
    wr32(0xae4880u, (uint32_t)(c->r[1]));  /* 009c13c6 MOV dword ptr [0xae4880],ECX */
    wr32(0xae4884u, (uint32_t)(c->r[2]));  /* 009c13cc MOV dword ptr [0xae4884],EDX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c13d2 RET */
}
__attribute__((noinline)) void fn_009c13e0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb482d0u);  /* 009c13e0 MOV EAX,dword ptr [0xb482d0] */
    c->r[1] = rd32(0xb482d4u);  /* 009c13e5 MOV ECX,dword ptr [0xb482d4] */
    c->r[2] = rd32(0xb482d8u);  /* 009c13eb MOV EDX,dword ptr [0xb482d8] */
    wr32(0xae48e8u, (uint32_t)(c->r[0]));  /* 009c13f1 MOV dword ptr [0xae48e8],EAX */
    wr32(0xae48ecu, (uint32_t)(c->r[1]));  /* 009c13f6 MOV dword ptr [0xae48ec],ECX */
    wr32(0xae48f0u, (uint32_t)(c->r[2]));  /* 009c13fc MOV dword ptr [0xae48f0],EDX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c1402 RET */
}
__attribute__((noinline)) void fn_009c1410(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb482d0u);  /* 009c1410 MOV EAX,dword ptr [0xb482d0] */
    c->r[1] = rd32(0xb482d4u);  /* 009c1415 MOV ECX,dword ptr [0xb482d4] */
    c->r[2] = rd32(0xb482d8u);  /* 009c141b MOV EDX,dword ptr [0xb482d8] */
    wr32(0xae48ccu, (uint32_t)(c->r[0]));  /* 009c1421 MOV dword ptr [0xae48cc],EAX */
    wr32(0xae48d0u, (uint32_t)(c->r[1]));  /* 009c1426 MOV dword ptr [0xae48d0],ECX */
    wr32(0xae48d4u, (uint32_t)(c->r[2]));  /* 009c142c MOV dword ptr [0xae48d4],EDX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c1432 RET */
}
__attribute__((noinline)) void fn_009c1440(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae488cu;  /* 009c1440 MOV ECX,0xae488c */
    {   /* 009c1445 CALL 0x6a1e70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c144au);
        recomp_call(c, 0x6a1e70u);
    }
    c->eip = 0x9c1445u; recomp_jump(c, 0x9c144au); return;
}
__attribute__((noinline)) void fn_009c144a(X86 *RECOMP_CTX c) {
    {   /* 009c144a PUSH 0x9e87e0 */
        uint32_t v_ = 0x9e87e0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c144f CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9c1454u);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9c144fu; recomp_jump(c, 0x9c1454u); return;
}
__attribute__((noinline)) void fn_009c1454(X86 *RECOMP_CTX c) {
    {   /* 009c1454 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c1455 RET */
}
__attribute__((noinline)) void fn_009c1460(X86 *RECOMP_CTX c) {
    {   /* 009c1460 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c1465u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9c1460u; recomp_jump(c, 0x9c1465u); return;
}
__attribute__((noinline)) void fn_009c1465(X86 *RECOMP_CTX c) {
    wr32(0xae4c54u, (uint32_t)(c->r[0]));  /* 009c1465 MOV dword ptr [0xae4c54],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c146a RET */
}
__attribute__((noinline)) void fn_009c1470(X86 *RECOMP_CTX c) {
    {   /* 009c1470 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c1475u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9c1470u; recomp_jump(c, 0x9c1475u); return;
}
__attribute__((noinline)) void fn_009c1475(X86 *RECOMP_CTX c) {
    wr32(0xae4c38u, (uint32_t)(c->r[0]));  /* 009c1475 MOV dword ptr [0xae4c38],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c147a RET */
}
__attribute__((noinline)) void fn_009c1480(X86 *RECOMP_CTX c) {
    {   /* 009c1480 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c1485u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9c1480u; recomp_jump(c, 0x9c1485u); return;
}
__attribute__((noinline)) void fn_009c1485(X86 *RECOMP_CTX c) {
    wr32(0xae4c50u, (uint32_t)(c->r[0]));  /* 009c1485 MOV dword ptr [0xae4c50],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c148a RET */
}
__attribute__((noinline)) void fn_009c1490(X86 *RECOMP_CTX c) {
    {   /* 009c1490 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c1495u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9c1490u; recomp_jump(c, 0x9c1495u); return;
}
__attribute__((noinline)) void fn_009c1495(X86 *RECOMP_CTX c) {
    wr32(0xae4d20u, (uint32_t)(c->r[0]));  /* 009c1495 MOV dword ptr [0xae4d20],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c149a RET */
}
__attribute__((noinline)) void fn_009c14a0(X86 *RECOMP_CTX c) {
    {   /* 009c14a0 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c14a5u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9c14a0u; recomp_jump(c, 0x9c14a5u); return;
}
__attribute__((noinline)) void fn_009c14a5(X86 *RECOMP_CTX c) {
    wr32(0xae4cfcu, (uint32_t)(c->r[0]));  /* 009c14a5 MOV dword ptr [0xae4cfc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c14aa RET */
}
__attribute__((noinline)) void fn_009c14b0(X86 *RECOMP_CTX c) {
    {   /* 009c14b0 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c14b5u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9c14b0u; recomp_jump(c, 0x9c14b5u); return;
}
__attribute__((noinline)) void fn_009c14b5(X86 *RECOMP_CTX c) {
    wr32(0xae4c34u, (uint32_t)(c->r[0]));  /* 009c14b5 MOV dword ptr [0xae4c34],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c14ba RET */
}
__attribute__((noinline)) void fn_009c14c0(X86 *RECOMP_CTX c) {
    {   /* 009c14c0 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c14c5u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9c14c0u; recomp_jump(c, 0x9c14c5u); return;
}
__attribute__((noinline)) void fn_009c14c5(X86 *RECOMP_CTX c) {
    wr32(0xae4d2cu, (uint32_t)(c->r[0]));  /* 009c14c5 MOV dword ptr [0xae4d2c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c14ca RET */
}
__attribute__((noinline)) void fn_009c14d0(X86 *RECOMP_CTX c) {
    {   /* 009c14d0 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c14d5u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9c14d0u; recomp_jump(c, 0x9c14d5u); return;
}
__attribute__((noinline)) void fn_009c14d5(X86 *RECOMP_CTX c) {
    wr32(0xae4c40u, (uint32_t)(c->r[0]));  /* 009c14d5 MOV dword ptr [0xae4c40],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c14da RET */
}
__attribute__((noinline)) void fn_009c14e0(X86 *RECOMP_CTX c) {
    {   /* 009c14e0 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c14e5u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9c14e0u; recomp_jump(c, 0x9c14e5u); return;
}
__attribute__((noinline)) void fn_009c14e5(X86 *RECOMP_CTX c) {
    wr32(0xae4c48u, (uint32_t)(c->r[0]));  /* 009c14e5 MOV dword ptr [0xae4c48],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c14ea RET */
}
__attribute__((noinline)) void fn_009c14f0(X86 *RECOMP_CTX c) {
    {   /* 009c14f0 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c14f5u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9c14f0u; recomp_jump(c, 0x9c14f5u); return;
}
__attribute__((noinline)) void fn_009c14f5(X86 *RECOMP_CTX c) {
    wr32(0xae4d30u, (uint32_t)(c->r[0]));  /* 009c14f5 MOV dword ptr [0xae4d30],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c14fa RET */
}
__attribute__((noinline)) void fn_009c1500(X86 *RECOMP_CTX c) {
    {   /* 009c1500 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c1505u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9c1500u; recomp_jump(c, 0x9c1505u); return;
}
__attribute__((noinline)) void fn_009c1505(X86 *RECOMP_CTX c) {
    wr32(0xae4d18u, (uint32_t)(c->r[0]));  /* 009c1505 MOV dword ptr [0xae4d18],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c150a RET */
}
__attribute__((noinline)) void fn_009c1510(X86 *RECOMP_CTX c) {
    {   /* 009c1510 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c1515u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9c1510u; recomp_jump(c, 0x9c1515u); return;
}
__attribute__((noinline)) void fn_009c1515(X86 *RECOMP_CTX c) {
    wr32(0xae4c44u, (uint32_t)(c->r[0]));  /* 009c1515 MOV dword ptr [0xae4c44],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c151a RET */
}
__attribute__((noinline)) void fn_009c1520(X86 *RECOMP_CTX c) {
    {   /* 009c1520 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c1525u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9c1520u; recomp_jump(c, 0x9c1525u); return;
}
__attribute__((noinline)) void fn_009c1525(X86 *RECOMP_CTX c) {
    wr32(0xae4d28u, (uint32_t)(c->r[0]));  /* 009c1525 MOV dword ptr [0xae4d28],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c152a RET */
}
__attribute__((noinline)) void fn_009c1530(X86 *RECOMP_CTX c) {
    {   /* 009c1530 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c1535u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9c1530u; recomp_jump(c, 0x9c1535u); return;
}
__attribute__((noinline)) void fn_009c1535(X86 *RECOMP_CTX c) {
    wr32(0xae4c3cu, (uint32_t)(c->r[0]));  /* 009c1535 MOV dword ptr [0xae4c3c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c153a RET */
}
__attribute__((noinline)) void fn_009c1540(X86 *RECOMP_CTX c) {
    {   /* 009c1540 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c1545u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9c1540u; recomp_jump(c, 0x9c1545u); return;
}
__attribute__((noinline)) void fn_009c1545(X86 *RECOMP_CTX c) {
    wr32(0xae4c58u, (uint32_t)(c->r[0]));  /* 009c1545 MOV dword ptr [0xae4c58],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c154a RET */
}
__attribute__((noinline)) void fn_009c1550(X86 *RECOMP_CTX c) {
    {   /* 009c1550 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c1555u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9c1550u; recomp_jump(c, 0x9c1555u); return;
}
__attribute__((noinline)) void fn_009c1555(X86 *RECOMP_CTX c) {
    wr32(0xae4d08u, (uint32_t)(c->r[0]));  /* 009c1555 MOV dword ptr [0xae4d08],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c155a RET */
}
__attribute__((noinline)) void fn_009c1560(X86 *RECOMP_CTX c) {
    {   /* 009c1560 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c1565u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9c1560u; recomp_jump(c, 0x9c1565u); return;
}
__attribute__((noinline)) void fn_009c1565(X86 *RECOMP_CTX c) {
    wr32(0xae4d04u, (uint32_t)(c->r[0]));  /* 009c1565 MOV dword ptr [0xae4d04],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c156a RET */
}
__attribute__((noinline)) void fn_009c1570(X86 *RECOMP_CTX c) {
    {   /* 009c1570 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c1575u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9c1570u; recomp_jump(c, 0x9c1575u); return;
}
__attribute__((noinline)) void fn_009c1575(X86 *RECOMP_CTX c) {
    wr32(0xae4d14u, (uint32_t)(c->r[0]));  /* 009c1575 MOV dword ptr [0xae4d14],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c157a RET */
}
__attribute__((noinline)) void fn_009c1580(X86 *RECOMP_CTX c) {
    {   /* 009c1580 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c1585u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9c1580u; recomp_jump(c, 0x9c1585u); return;
}
__attribute__((noinline)) void fn_009c1585(X86 *RECOMP_CTX c) {
    wr32(0xae4d00u, (uint32_t)(c->r[0]));  /* 009c1585 MOV dword ptr [0xae4d00],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c158a RET */
}
__attribute__((noinline)) void fn_009c1590(X86 *RECOMP_CTX c) {
    {   /* 009c1590 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c1595u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9c1590u; recomp_jump(c, 0x9c1595u); return;
}
__attribute__((noinline)) void fn_009c1595(X86 *RECOMP_CTX c) {
    wr32(0xae4c4cu, (uint32_t)(c->r[0]));  /* 009c1595 MOV dword ptr [0xae4c4c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c159a RET */
}
__attribute__((noinline)) void fn_009c15a0(X86 *RECOMP_CTX c) {
    {   /* 009c15a0 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c15a5u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9c15a0u; recomp_jump(c, 0x9c15a5u); return;
}
__attribute__((noinline)) void fn_009c15a5(X86 *RECOMP_CTX c) {
    wr32(0xae4d1cu, (uint32_t)(c->r[0]));  /* 009c15a5 MOV dword ptr [0xae4d1c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c15aa RET */
}
__attribute__((noinline)) void fn_009c15b0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae4d24u;  /* 009c15b0 MOV ECX,0xae4d24 */
    c->eip = 0x9c15b5u; recomp_jump(c, 0x6f0c20u); return;  /* 009c15b5 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009c15c0(X86 *RECOMP_CTX c) {
    {   /* 009c15c0 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c15c2 PUSH 0xa30fa8 */
        uint32_t v_ = 0xa30fa8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae4d0cu;  /* 009c15c7 MOV ECX,0xae4d0c */
    {   /* 009c15cc CALL 0x4042f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c15d1u);
        recomp_call(c, 0x4042f0u);
    }
    c->eip = 0x9c15ccu; recomp_jump(c, 0x9c15d1u); return;
}
__attribute__((noinline)) void fn_009c15d1(X86 *RECOMP_CTX c) {
    {   /* 009c15d1 PUSH 0x9e89c0 */
        uint32_t v_ = 0x9e89c0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c15d6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9c15dbu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9c15d6u; recomp_jump(c, 0x9c15dbu); return;
}
__attribute__((noinline)) void fn_009c15db(X86 *RECOMP_CTX c) {
    {   /* 009c15db POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c15dc RET */
}
__attribute__((noinline)) void fn_009c15e0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae4c60u;  /* 009c15e0 MOV ECX,0xae4c60 */
    {   /* 009c15e5 CALL 0x663480 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c15eau);
        recomp_call(c, 0x663480u);
    }
    c->eip = 0x9c15e5u; recomp_jump(c, 0x9c15eau); return;
}
__attribute__((noinline)) void fn_009c15ea(X86 *RECOMP_CTX c) {
    {   /* 009c15ea PUSH 0x9e89b0 */
        uint32_t v_ = 0x9e89b0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c15ef CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9c15f4u);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9c15efu; recomp_jump(c, 0x9c15f4u); return;
}
__attribute__((noinline)) void fn_009c15f4(X86 *RECOMP_CTX c) {
    {   /* 009c15f4 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c15f5 RET */
}
__attribute__((noinline)) void fn_009c1600(X86 *RECOMP_CTX c) {
    {   /* 009c1600 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c1605u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9c1600u; recomp_jump(c, 0x9c1605u); return;
}
__attribute__((noinline)) void fn_009c1605(X86 *RECOMP_CTX c) {
    wr32(0xae4d54u, (uint32_t)(c->r[0]));  /* 009c1605 MOV dword ptr [0xae4d54],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c160a RET */
}
__attribute__((noinline)) void fn_009c1610(X86 *RECOMP_CTX c) {
    {   /* 009c1610 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c1615u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9c1610u; recomp_jump(c, 0x9c1615u); return;
}
__attribute__((noinline)) void fn_009c1615(X86 *RECOMP_CTX c) {
    wr32(0xae4d38u, (uint32_t)(c->r[0]));  /* 009c1615 MOV dword ptr [0xae4d38],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c161a RET */
}
__attribute__((noinline)) void fn_009c1620(X86 *RECOMP_CTX c) {
    {   /* 009c1620 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c1625u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9c1620u; recomp_jump(c, 0x9c1625u); return;
}
__attribute__((noinline)) void fn_009c1625(X86 *RECOMP_CTX c) {
    wr32(0xae4d50u, (uint32_t)(c->r[0]));  /* 009c1625 MOV dword ptr [0xae4d50],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c162a RET */
}
__attribute__((noinline)) void fn_009c1630(X86 *RECOMP_CTX c) {
    {   /* 009c1630 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c1635u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9c1630u; recomp_jump(c, 0x9c1635u); return;
}
__attribute__((noinline)) void fn_009c1635(X86 *RECOMP_CTX c) {
    wr32(0xae4d78u, (uint32_t)(c->r[0]));  /* 009c1635 MOV dword ptr [0xae4d78],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c163a RET */
}
__attribute__((noinline)) void fn_009c1640(X86 *RECOMP_CTX c) {
    {   /* 009c1640 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c1645u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9c1640u; recomp_jump(c, 0x9c1645u); return;
}
__attribute__((noinline)) void fn_009c1645(X86 *RECOMP_CTX c) {
    wr32(0xae4d5cu, (uint32_t)(c->r[0]));  /* 009c1645 MOV dword ptr [0xae4d5c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c164a RET */
}
__attribute__((noinline)) void fn_009c1650(X86 *RECOMP_CTX c) {
    {   /* 009c1650 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c1655u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9c1650u; recomp_jump(c, 0x9c1655u); return;
}
__attribute__((noinline)) void fn_009c1655(X86 *RECOMP_CTX c) {
    wr32(0xae4d34u, (uint32_t)(c->r[0]));  /* 009c1655 MOV dword ptr [0xae4d34],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c165a RET */
}
__attribute__((noinline)) void fn_009c1660(X86 *RECOMP_CTX c) {
    {   /* 009c1660 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c1665u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9c1660u; recomp_jump(c, 0x9c1665u); return;
}
__attribute__((noinline)) void fn_009c1665(X86 *RECOMP_CTX c) {
    wr32(0xae4d84u, (uint32_t)(c->r[0]));  /* 009c1665 MOV dword ptr [0xae4d84],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c166a RET */
}
__attribute__((noinline)) void fn_009c1670(X86 *RECOMP_CTX c) {
    {   /* 009c1670 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c1675u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9c1670u; recomp_jump(c, 0x9c1675u); return;
}
__attribute__((noinline)) void fn_009c1675(X86 *RECOMP_CTX c) {
    wr32(0xae4d40u, (uint32_t)(c->r[0]));  /* 009c1675 MOV dword ptr [0xae4d40],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c167a RET */
}
__attribute__((noinline)) void fn_009c1680(X86 *RECOMP_CTX c) {
    {   /* 009c1680 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c1685u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9c1680u; recomp_jump(c, 0x9c1685u); return;
}
__attribute__((noinline)) void fn_009c1685(X86 *RECOMP_CTX c) {
    wr32(0xae4d48u, (uint32_t)(c->r[0]));  /* 009c1685 MOV dword ptr [0xae4d48],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c168a RET */
}
__attribute__((noinline)) void fn_009c1690(X86 *RECOMP_CTX c) {
    {   /* 009c1690 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c1695u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9c1690u; recomp_jump(c, 0x9c1695u); return;
}
__attribute__((noinline)) void fn_009c1695(X86 *RECOMP_CTX c) {
    wr32(0xae4d88u, (uint32_t)(c->r[0]));  /* 009c1695 MOV dword ptr [0xae4d88],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c169a RET */
}
__attribute__((noinline)) void fn_009c16a0(X86 *RECOMP_CTX c) {
    {   /* 009c16a0 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c16a5u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9c16a0u; recomp_jump(c, 0x9c16a5u); return;
}
__attribute__((noinline)) void fn_009c16a5(X86 *RECOMP_CTX c) {
    wr32(0xae4d70u, (uint32_t)(c->r[0]));  /* 009c16a5 MOV dword ptr [0xae4d70],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c16aa RET */
}
__attribute__((noinline)) void fn_009c16b0(X86 *RECOMP_CTX c) {
    {   /* 009c16b0 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c16b5u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9c16b0u; recomp_jump(c, 0x9c16b5u); return;
}
__attribute__((noinline)) void fn_009c16b5(X86 *RECOMP_CTX c) {
    wr32(0xae4d44u, (uint32_t)(c->r[0]));  /* 009c16b5 MOV dword ptr [0xae4d44],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c16ba RET */
}
__attribute__((noinline)) void fn_009c16c0(X86 *RECOMP_CTX c) {
    {   /* 009c16c0 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c16c5u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9c16c0u; recomp_jump(c, 0x9c16c5u); return;
}
__attribute__((noinline)) void fn_009c16c5(X86 *RECOMP_CTX c) {
    wr32(0xae4d80u, (uint32_t)(c->r[0]));  /* 009c16c5 MOV dword ptr [0xae4d80],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c16ca RET */
}
__attribute__((noinline)) void fn_009c16d0(X86 *RECOMP_CTX c) {
    {   /* 009c16d0 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c16d5u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9c16d0u; recomp_jump(c, 0x9c16d5u); return;
}
__attribute__((noinline)) void fn_009c16d5(X86 *RECOMP_CTX c) {
    wr32(0xae4d3cu, (uint32_t)(c->r[0]));  /* 009c16d5 MOV dword ptr [0xae4d3c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c16da RET */
}
__attribute__((noinline)) void fn_009c16e0(X86 *RECOMP_CTX c) {
    {   /* 009c16e0 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c16e5u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9c16e0u; recomp_jump(c, 0x9c16e5u); return;
}
__attribute__((noinline)) void fn_009c16e5(X86 *RECOMP_CTX c) {
    wr32(0xae4d58u, (uint32_t)(c->r[0]));  /* 009c16e5 MOV dword ptr [0xae4d58],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c16ea RET */
}
__attribute__((noinline)) void fn_009c16f0(X86 *RECOMP_CTX c) {
    {   /* 009c16f0 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c16f5u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9c16f0u; recomp_jump(c, 0x9c16f5u); return;
}
__attribute__((noinline)) void fn_009c16f5(X86 *RECOMP_CTX c) {
    wr32(0xae4d68u, (uint32_t)(c->r[0]));  /* 009c16f5 MOV dword ptr [0xae4d68],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c16fa RET */
}
__attribute__((noinline)) void fn_009c1700(X86 *RECOMP_CTX c) {
    {   /* 009c1700 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c1705u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9c1700u; recomp_jump(c, 0x9c1705u); return;
}
__attribute__((noinline)) void fn_009c1705(X86 *RECOMP_CTX c) {
    wr32(0xae4d64u, (uint32_t)(c->r[0]));  /* 009c1705 MOV dword ptr [0xae4d64],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c170a RET */
}
__attribute__((noinline)) void fn_009c1710(X86 *RECOMP_CTX c) {
    {   /* 009c1710 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c1715u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9c1710u; recomp_jump(c, 0x9c1715u); return;
}
__attribute__((noinline)) void fn_009c1715(X86 *RECOMP_CTX c) {
    wr32(0xae4d6cu, (uint32_t)(c->r[0]));  /* 009c1715 MOV dword ptr [0xae4d6c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c171a RET */
}
__attribute__((noinline)) void fn_009c1720(X86 *RECOMP_CTX c) {
    {   /* 009c1720 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c1725u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9c1720u; recomp_jump(c, 0x9c1725u); return;
}
__attribute__((noinline)) void fn_009c1725(X86 *RECOMP_CTX c) {
    wr32(0xae4d60u, (uint32_t)(c->r[0]));  /* 009c1725 MOV dword ptr [0xae4d60],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c172a RET */
}
__attribute__((noinline)) void fn_009c1730(X86 *RECOMP_CTX c) {
    {   /* 009c1730 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c1735u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9c1730u; recomp_jump(c, 0x9c1735u); return;
}
__attribute__((noinline)) void fn_009c1735(X86 *RECOMP_CTX c) {
    wr32(0xae4d4cu, (uint32_t)(c->r[0]));  /* 009c1735 MOV dword ptr [0xae4d4c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c173a RET */
}
__attribute__((noinline)) void fn_009c1740(X86 *RECOMP_CTX c) {
    {   /* 009c1740 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c1745u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9c1740u; recomp_jump(c, 0x9c1745u); return;
}
__attribute__((noinline)) void fn_009c1745(X86 *RECOMP_CTX c) {
    wr32(0xae4d74u, (uint32_t)(c->r[0]));  /* 009c1745 MOV dword ptr [0xae4d74],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c174a RET */
}
__attribute__((noinline)) void fn_009c1750(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae4d7cu;  /* 009c1750 MOV ECX,0xae4d7c */
    c->eip = 0x9c1755u; recomp_jump(c, 0x6f0c20u); return;  /* 009c1755 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009c1760(X86 *RECOMP_CTX c) {
    {   /* 009c1760 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c1765u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9c1760u; recomp_jump(c, 0x9c1765u); return;
}
__attribute__((noinline)) void fn_009c1765(X86 *RECOMP_CTX c) {
    wr32(0xae4dacu, (uint32_t)(c->r[0]));  /* 009c1765 MOV dword ptr [0xae4dac],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c176a RET */
}
__attribute__((noinline)) void fn_009c1770(X86 *RECOMP_CTX c) {
    {   /* 009c1770 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c1775u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9c1770u; recomp_jump(c, 0x9c1775u); return;
}
__attribute__((noinline)) void fn_009c1775(X86 *RECOMP_CTX c) {
    wr32(0xae4d90u, (uint32_t)(c->r[0]));  /* 009c1775 MOV dword ptr [0xae4d90],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c177a RET */
}
__attribute__((noinline)) void fn_009c1780(X86 *RECOMP_CTX c) {
    {   /* 009c1780 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c1785u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9c1780u; recomp_jump(c, 0x9c1785u); return;
}
__attribute__((noinline)) void fn_009c1785(X86 *RECOMP_CTX c) {
    wr32(0xae4da8u, (uint32_t)(c->r[0]));  /* 009c1785 MOV dword ptr [0xae4da8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c178a RET */
}
__attribute__((noinline)) void fn_009c1790(X86 *RECOMP_CTX c) {
    {   /* 009c1790 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c1795u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9c1790u; recomp_jump(c, 0x9c1795u); return;
}
__attribute__((noinline)) void fn_009c1795(X86 *RECOMP_CTX c) {
    wr32(0xae4dd4u, (uint32_t)(c->r[0]));  /* 009c1795 MOV dword ptr [0xae4dd4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c179a RET */
}
__attribute__((noinline)) void fn_009c17a0(X86 *RECOMP_CTX c) {
    {   /* 009c17a0 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c17a5u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9c17a0u; recomp_jump(c, 0x9c17a5u); return;
}
__attribute__((noinline)) void fn_009c17a5(X86 *RECOMP_CTX c) {
    wr32(0xae4db4u, (uint32_t)(c->r[0]));  /* 009c17a5 MOV dword ptr [0xae4db4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c17aa RET */
}
__attribute__((noinline)) void fn_009c17b0(X86 *RECOMP_CTX c) {
    {   /* 009c17b0 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c17b5u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9c17b0u; recomp_jump(c, 0x9c17b5u); return;
}
__attribute__((noinline)) void fn_009c17b5(X86 *RECOMP_CTX c) {
    wr32(0xae4d8cu, (uint32_t)(c->r[0]));  /* 009c17b5 MOV dword ptr [0xae4d8c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c17ba RET */
}
__attribute__((noinline)) void fn_009c17c0(X86 *RECOMP_CTX c) {
    {   /* 009c17c0 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c17c5u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9c17c0u; recomp_jump(c, 0x9c17c5u); return;
}
__attribute__((noinline)) void fn_009c17c5(X86 *RECOMP_CTX c) {
    wr32(0xae4de0u, (uint32_t)(c->r[0]));  /* 009c17c5 MOV dword ptr [0xae4de0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c17ca RET */
}
__attribute__((noinline)) void fn_009c17d0(X86 *RECOMP_CTX c) {
    {   /* 009c17d0 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c17d5u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9c17d0u; recomp_jump(c, 0x9c17d5u); return;
}
__attribute__((noinline)) void fn_009c17d5(X86 *RECOMP_CTX c) {
    wr32(0xae4d98u, (uint32_t)(c->r[0]));  /* 009c17d5 MOV dword ptr [0xae4d98],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c17da RET */
}
__attribute__((noinline)) void fn_009c17e0(X86 *RECOMP_CTX c) {
    {   /* 009c17e0 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c17e5u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9c17e0u; recomp_jump(c, 0x9c17e5u); return;
}
__attribute__((noinline)) void fn_009c17e5(X86 *RECOMP_CTX c) {
    wr32(0xae4da0u, (uint32_t)(c->r[0]));  /* 009c17e5 MOV dword ptr [0xae4da0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c17ea RET */
}
__attribute__((noinline)) void fn_009c17f0(X86 *RECOMP_CTX c) {
    {   /* 009c17f0 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c17f5u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9c17f0u; recomp_jump(c, 0x9c17f5u); return;
}
__attribute__((noinline)) void fn_009c17f5(X86 *RECOMP_CTX c) {
    wr32(0xae4de4u, (uint32_t)(c->r[0]));  /* 009c17f5 MOV dword ptr [0xae4de4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c17fa RET */
}
__attribute__((noinline)) void fn_009c1800(X86 *RECOMP_CTX c) {
    {   /* 009c1800 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c1805u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9c1800u; recomp_jump(c, 0x9c1805u); return;
}
__attribute__((noinline)) void fn_009c1805(X86 *RECOMP_CTX c) {
    wr32(0xae4dccu, (uint32_t)(c->r[0]));  /* 009c1805 MOV dword ptr [0xae4dcc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c180a RET */
}
__attribute__((noinline)) void fn_009c1810(X86 *RECOMP_CTX c) {
    {   /* 009c1810 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c1815u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9c1810u; recomp_jump(c, 0x9c1815u); return;
}
__attribute__((noinline)) void fn_009c1815(X86 *RECOMP_CTX c) {
    wr32(0xae4d9cu, (uint32_t)(c->r[0]));  /* 009c1815 MOV dword ptr [0xae4d9c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c181a RET */
}
__attribute__((noinline)) void fn_009c1820(X86 *RECOMP_CTX c) {
    {   /* 009c1820 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c1825u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9c1820u; recomp_jump(c, 0x9c1825u); return;
}
__attribute__((noinline)) void fn_009c1825(X86 *RECOMP_CTX c) {
    wr32(0xae4ddcu, (uint32_t)(c->r[0]));  /* 009c1825 MOV dword ptr [0xae4ddc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c182a RET */
}
__attribute__((noinline)) void fn_009c1830(X86 *RECOMP_CTX c) {
    {   /* 009c1830 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c1835u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9c1830u; recomp_jump(c, 0x9c1835u); return;
}
__attribute__((noinline)) void fn_009c1835(X86 *RECOMP_CTX c) {
    wr32(0xae4d94u, (uint32_t)(c->r[0]));  /* 009c1835 MOV dword ptr [0xae4d94],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c183a RET */
}
__attribute__((noinline)) void fn_009c1840(X86 *RECOMP_CTX c) {
    {   /* 009c1840 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c1845u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9c1840u; recomp_jump(c, 0x9c1845u); return;
}
__attribute__((noinline)) void fn_009c1845(X86 *RECOMP_CTX c) {
    wr32(0xae4db0u, (uint32_t)(c->r[0]));  /* 009c1845 MOV dword ptr [0xae4db0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c184a RET */
}
__attribute__((noinline)) void fn_009c1850(X86 *RECOMP_CTX c) {
    {   /* 009c1850 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c1855u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9c1850u; recomp_jump(c, 0x9c1855u); return;
}
__attribute__((noinline)) void fn_009c1855(X86 *RECOMP_CTX c) {
    wr32(0xae4dc0u, (uint32_t)(c->r[0]));  /* 009c1855 MOV dword ptr [0xae4dc0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c185a RET */
}
__attribute__((noinline)) void fn_009c1860(X86 *RECOMP_CTX c) {
    {   /* 009c1860 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c1865u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9c1860u; recomp_jump(c, 0x9c1865u); return;
}
__attribute__((noinline)) void fn_009c1865(X86 *RECOMP_CTX c) {
    wr32(0xae4dbcu, (uint32_t)(c->r[0]));  /* 009c1865 MOV dword ptr [0xae4dbc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c186a RET */
}
__attribute__((noinline)) void fn_009c1870(X86 *RECOMP_CTX c) {
    {   /* 009c1870 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c1875u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9c1870u; recomp_jump(c, 0x9c1875u); return;
}
__attribute__((noinline)) void fn_009c1875(X86 *RECOMP_CTX c) {
    wr32(0xae4dc8u, (uint32_t)(c->r[0]));  /* 009c1875 MOV dword ptr [0xae4dc8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c187a RET */
}
__attribute__((noinline)) void fn_009c1880(X86 *RECOMP_CTX c) {
    {   /* 009c1880 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c1885u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9c1880u; recomp_jump(c, 0x9c1885u); return;
}
__attribute__((noinline)) void fn_009c1885(X86 *RECOMP_CTX c) {
    wr32(0xae4db8u, (uint32_t)(c->r[0]));  /* 009c1885 MOV dword ptr [0xae4db8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c188a RET */
}
__attribute__((noinline)) void fn_009c1890(X86 *RECOMP_CTX c) {
    {   /* 009c1890 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c1895u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9c1890u; recomp_jump(c, 0x9c1895u); return;
}
__attribute__((noinline)) void fn_009c1895(X86 *RECOMP_CTX c) {
    wr32(0xae4da4u, (uint32_t)(c->r[0]));  /* 009c1895 MOV dword ptr [0xae4da4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c189a RET */
}
__attribute__((noinline)) void fn_009c18a0(X86 *RECOMP_CTX c) {
    {   /* 009c18a0 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c18a5u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9c18a0u; recomp_jump(c, 0x9c18a5u); return;
}
__attribute__((noinline)) void fn_009c18a5(X86 *RECOMP_CTX c) {
    wr32(0xae4dd0u, (uint32_t)(c->r[0]));  /* 009c18a5 MOV dword ptr [0xae4dd0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c18aa RET */
}
__attribute__((noinline)) void fn_009c18b0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae4dd8u;  /* 009c18b0 MOV ECX,0xae4dd8 */
    c->eip = 0x9c18b5u; recomp_jump(c, 0x6f0c20u); return;  /* 009c18b5 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009c18c0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae4dc4u;  /* 009c18c0 MOV ECX,0xae4dc4 */
    {   /* 009c18c5 CALL 0x6663a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c18cau);
        recomp_call(c, 0x6663a0u);
    }
    c->eip = 0x9c18c5u; recomp_jump(c, 0x9c18cau); return;
}
__attribute__((noinline)) void fn_009c18ca(X86 *RECOMP_CTX c) {
    {   /* 009c18ca PUSH 0x9e89d0 */
        uint32_t v_ = 0x9e89d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c18cf CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9c18d4u);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9c18cfu; recomp_jump(c, 0x9c18d4u); return;
}
__attribute__((noinline)) void fn_009c18d4(X86 *RECOMP_CTX c) {
    {   /* 009c18d4 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c18d5 RET */
}
__attribute__((noinline)) void fn_009c18e0(X86 *RECOMP_CTX c) {
    {   /* 009c18e0 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c18e5u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9c18e0u; recomp_jump(c, 0x9c18e5u); return;
}
__attribute__((noinline)) void fn_009c18e5(X86 *RECOMP_CTX c) {
    wr32(0xae4e08u, (uint32_t)(c->r[0]));  /* 009c18e5 MOV dword ptr [0xae4e08],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c18ea RET */
}
__attribute__((noinline)) void fn_009c18f0(X86 *RECOMP_CTX c) {
    {   /* 009c18f0 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c18f5u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9c18f0u; recomp_jump(c, 0x9c18f5u); return;
}
__attribute__((noinline)) void fn_009c18f5(X86 *RECOMP_CTX c) {
    wr32(0xae4decu, (uint32_t)(c->r[0]));  /* 009c18f5 MOV dword ptr [0xae4dec],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c18fa RET */
}
__attribute__((noinline)) void fn_009c1900(X86 *RECOMP_CTX c) {
    {   /* 009c1900 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c1905u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9c1900u; recomp_jump(c, 0x9c1905u); return;
}
__attribute__((noinline)) void fn_009c1905(X86 *RECOMP_CTX c) {
    wr32(0xae4e04u, (uint32_t)(c->r[0]));  /* 009c1905 MOV dword ptr [0xae4e04],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c190a RET */
}
__attribute__((noinline)) void fn_009c1910(X86 *RECOMP_CTX c) {
    {   /* 009c1910 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c1915u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9c1910u; recomp_jump(c, 0x9c1915u); return;
}
__attribute__((noinline)) void fn_009c1915(X86 *RECOMP_CTX c) {
    wr32(0xae4e2cu, (uint32_t)(c->r[0]));  /* 009c1915 MOV dword ptr [0xae4e2c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c191a RET */
}
__attribute__((noinline)) void fn_009c1920(X86 *RECOMP_CTX c) {
    {   /* 009c1920 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c1925u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9c1920u; recomp_jump(c, 0x9c1925u); return;
}
__attribute__((noinline)) void fn_009c1925(X86 *RECOMP_CTX c) {
    wr32(0xae4e10u, (uint32_t)(c->r[0]));  /* 009c1925 MOV dword ptr [0xae4e10],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c192a RET */
}
__attribute__((noinline)) void fn_009c1930(X86 *RECOMP_CTX c) {
    {   /* 009c1930 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c1935u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9c1930u; recomp_jump(c, 0x9c1935u); return;
}
__attribute__((noinline)) void fn_009c1935(X86 *RECOMP_CTX c) {
    wr32(0xae4de8u, (uint32_t)(c->r[0]));  /* 009c1935 MOV dword ptr [0xae4de8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c193a RET */
}
__attribute__((noinline)) void fn_009c1940(X86 *RECOMP_CTX c) {
    {   /* 009c1940 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c1945u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9c1940u; recomp_jump(c, 0x9c1945u); return;
}
__attribute__((noinline)) void fn_009c1945(X86 *RECOMP_CTX c) {
    wr32(0xae4e38u, (uint32_t)(c->r[0]));  /* 009c1945 MOV dword ptr [0xae4e38],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c194a RET */
}
__attribute__((noinline)) void fn_009c1950(X86 *RECOMP_CTX c) {
    {   /* 009c1950 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c1955u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9c1950u; recomp_jump(c, 0x9c1955u); return;
}
__attribute__((noinline)) void fn_009c1955(X86 *RECOMP_CTX c) {
    wr32(0xae4df4u, (uint32_t)(c->r[0]));  /* 009c1955 MOV dword ptr [0xae4df4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c195a RET */
}
__attribute__((noinline)) void fn_009c1960(X86 *RECOMP_CTX c) {
    {   /* 009c1960 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c1965u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9c1960u; recomp_jump(c, 0x9c1965u); return;
}
__attribute__((noinline)) void fn_009c1965(X86 *RECOMP_CTX c) {
    wr32(0xae4dfcu, (uint32_t)(c->r[0]));  /* 009c1965 MOV dword ptr [0xae4dfc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c196a RET */
}
__attribute__((noinline)) void fn_009c1970(X86 *RECOMP_CTX c) {
    {   /* 009c1970 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c1975u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9c1970u; recomp_jump(c, 0x9c1975u); return;
}
__attribute__((noinline)) void fn_009c1975(X86 *RECOMP_CTX c) {
    wr32(0xae4e3cu, (uint32_t)(c->r[0]));  /* 009c1975 MOV dword ptr [0xae4e3c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c197a RET */
}
__attribute__((noinline)) void fn_009c1980(X86 *RECOMP_CTX c) {
    {   /* 009c1980 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c1985u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9c1980u; recomp_jump(c, 0x9c1985u); return;
}
__attribute__((noinline)) void fn_009c1985(X86 *RECOMP_CTX c) {
    wr32(0xae4e24u, (uint32_t)(c->r[0]));  /* 009c1985 MOV dword ptr [0xae4e24],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c198a RET */
}
__attribute__((noinline)) void fn_009c1990(X86 *RECOMP_CTX c) {
    {   /* 009c1990 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c1995u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9c1990u; recomp_jump(c, 0x9c1995u); return;
}
__attribute__((noinline)) void fn_009c1995(X86 *RECOMP_CTX c) {
    wr32(0xae4df8u, (uint32_t)(c->r[0]));  /* 009c1995 MOV dword ptr [0xae4df8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c199a RET */
}
__attribute__((noinline)) void fn_009c19a0(X86 *RECOMP_CTX c) {
    {   /* 009c19a0 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c19a5u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9c19a0u; recomp_jump(c, 0x9c19a5u); return;
}
__attribute__((noinline)) void fn_009c19a5(X86 *RECOMP_CTX c) {
    wr32(0xae4e34u, (uint32_t)(c->r[0]));  /* 009c19a5 MOV dword ptr [0xae4e34],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c19aa RET */
}
__attribute__((noinline)) void fn_009c19b0(X86 *RECOMP_CTX c) {
    {   /* 009c19b0 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c19b5u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9c19b0u; recomp_jump(c, 0x9c19b5u); return;
}
__attribute__((noinline)) void fn_009c19b5(X86 *RECOMP_CTX c) {
    wr32(0xae4df0u, (uint32_t)(c->r[0]));  /* 009c19b5 MOV dword ptr [0xae4df0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c19ba RET */
}
__attribute__((noinline)) void fn_009c19c0(X86 *RECOMP_CTX c) {
    {   /* 009c19c0 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c19c5u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9c19c0u; recomp_jump(c, 0x9c19c5u); return;
}
__attribute__((noinline)) void fn_009c19c5(X86 *RECOMP_CTX c) {
    wr32(0xae4e0cu, (uint32_t)(c->r[0]));  /* 009c19c5 MOV dword ptr [0xae4e0c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c19ca RET */
}
__attribute__((noinline)) void fn_009c19d0(X86 *RECOMP_CTX c) {
    {   /* 009c19d0 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c19d5u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9c19d0u; recomp_jump(c, 0x9c19d5u); return;
}
__attribute__((noinline)) void fn_009c19d5(X86 *RECOMP_CTX c) {
    wr32(0xae4e1cu, (uint32_t)(c->r[0]));  /* 009c19d5 MOV dword ptr [0xae4e1c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c19da RET */
}
__attribute__((noinline)) void fn_009c19e0(X86 *RECOMP_CTX c) {
    {   /* 009c19e0 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c19e5u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9c19e0u; recomp_jump(c, 0x9c19e5u); return;
}
__attribute__((noinline)) void fn_009c19e5(X86 *RECOMP_CTX c) {
    wr32(0xae4e18u, (uint32_t)(c->r[0]));  /* 009c19e5 MOV dword ptr [0xae4e18],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c19ea RET */
}
__attribute__((noinline)) void fn_009c19f0(X86 *RECOMP_CTX c) {
    {   /* 009c19f0 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c19f5u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9c19f0u; recomp_jump(c, 0x9c19f5u); return;
}
__attribute__((noinline)) void fn_009c19f5(X86 *RECOMP_CTX c) {
    wr32(0xae4e20u, (uint32_t)(c->r[0]));  /* 009c19f5 MOV dword ptr [0xae4e20],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c19fa RET */
}
__attribute__((noinline)) void fn_009c1a00(X86 *RECOMP_CTX c) {
    {   /* 009c1a00 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c1a05u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9c1a00u; recomp_jump(c, 0x9c1a05u); return;
}
__attribute__((noinline)) void fn_009c1a05(X86 *RECOMP_CTX c) {
    wr32(0xae4e14u, (uint32_t)(c->r[0]));  /* 009c1a05 MOV dword ptr [0xae4e14],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c1a0a RET */
}
__attribute__((noinline)) void fn_009c1a10(X86 *RECOMP_CTX c) {
    {   /* 009c1a10 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c1a15u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9c1a10u; recomp_jump(c, 0x9c1a15u); return;
}
__attribute__((noinline)) void fn_009c1a15(X86 *RECOMP_CTX c) {
    wr32(0xae4e00u, (uint32_t)(c->r[0]));  /* 009c1a15 MOV dword ptr [0xae4e00],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c1a1a RET */
}
__attribute__((noinline)) void fn_009c1a20(X86 *RECOMP_CTX c) {
    {   /* 009c1a20 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c1a25u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9c1a20u; recomp_jump(c, 0x9c1a25u); return;
}
__attribute__((noinline)) void fn_009c1a25(X86 *RECOMP_CTX c) {
    wr32(0xae4e28u, (uint32_t)(c->r[0]));  /* 009c1a25 MOV dword ptr [0xae4e28],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c1a2a RET */
}
__attribute__((noinline)) void fn_009c1a30(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae4e30u;  /* 009c1a30 MOV ECX,0xae4e30 */
    c->eip = 0x9c1a35u; recomp_jump(c, 0x6f0c20u); return;  /* 009c1a35 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009c1a40(X86 *RECOMP_CTX c) {
    {   /* 009c1a40 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c1a45u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9c1a40u; recomp_jump(c, 0x9c1a45u); return;
}
__attribute__((noinline)) void fn_009c1a45(X86 *RECOMP_CTX c) {
    wr32(0xae4e60u, (uint32_t)(c->r[0]));  /* 009c1a45 MOV dword ptr [0xae4e60],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c1a4a RET */
}
__attribute__((noinline)) void fn_009c1a50(X86 *RECOMP_CTX c) {
    {   /* 009c1a50 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c1a55u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9c1a50u; recomp_jump(c, 0x9c1a55u); return;
}
__attribute__((noinline)) void fn_009c1a55(X86 *RECOMP_CTX c) {
    wr32(0xae4e44u, (uint32_t)(c->r[0]));  /* 009c1a55 MOV dword ptr [0xae4e44],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c1a5a RET */
}
__attribute__((noinline)) void fn_009c1a60(X86 *RECOMP_CTX c) {
    {   /* 009c1a60 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c1a65u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9c1a60u; recomp_jump(c, 0x9c1a65u); return;
}
__attribute__((noinline)) void fn_009c1a65(X86 *RECOMP_CTX c) {
    wr32(0xae4e5cu, (uint32_t)(c->r[0]));  /* 009c1a65 MOV dword ptr [0xae4e5c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c1a6a RET */
}
__attribute__((noinline)) void fn_009c1a70(X86 *RECOMP_CTX c) {
    {   /* 009c1a70 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c1a75u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9c1a70u; recomp_jump(c, 0x9c1a75u); return;
}
__attribute__((noinline)) void fn_009c1a75(X86 *RECOMP_CTX c) {
    wr32(0xae4e84u, (uint32_t)(c->r[0]));  /* 009c1a75 MOV dword ptr [0xae4e84],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c1a7a RET */
}
__attribute__((noinline)) void fn_009c1a80(X86 *RECOMP_CTX c) {
    {   /* 009c1a80 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c1a85u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9c1a80u; recomp_jump(c, 0x9c1a85u); return;
}
__attribute__((noinline)) void fn_009c1a85(X86 *RECOMP_CTX c) {
    wr32(0xae4e68u, (uint32_t)(c->r[0]));  /* 009c1a85 MOV dword ptr [0xae4e68],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c1a8a RET */
}
__attribute__((noinline)) void fn_009c1a90(X86 *RECOMP_CTX c) {
    {   /* 009c1a90 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c1a95u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9c1a90u; recomp_jump(c, 0x9c1a95u); return;
}
__attribute__((noinline)) void fn_009c1a95(X86 *RECOMP_CTX c) {
    wr32(0xae4e40u, (uint32_t)(c->r[0]));  /* 009c1a95 MOV dword ptr [0xae4e40],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c1a9a RET */
}
__attribute__((noinline)) void fn_009c1aa0(X86 *RECOMP_CTX c) {
    {   /* 009c1aa0 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c1aa5u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9c1aa0u; recomp_jump(c, 0x9c1aa5u); return;
}
__attribute__((noinline)) void fn_009c1aa5(X86 *RECOMP_CTX c) {
    wr32(0xae4e90u, (uint32_t)(c->r[0]));  /* 009c1aa5 MOV dword ptr [0xae4e90],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c1aaa RET */
}
__attribute__((noinline)) void fn_009c1ab0(X86 *RECOMP_CTX c) {
    {   /* 009c1ab0 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c1ab5u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9c1ab0u; recomp_jump(c, 0x9c1ab5u); return;
}
__attribute__((noinline)) void fn_009c1ab5(X86 *RECOMP_CTX c) {
    wr32(0xae4e4cu, (uint32_t)(c->r[0]));  /* 009c1ab5 MOV dword ptr [0xae4e4c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c1aba RET */
}
__attribute__((noinline)) void fn_009c1ac0(X86 *RECOMP_CTX c) {
    {   /* 009c1ac0 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c1ac5u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9c1ac0u; recomp_jump(c, 0x9c1ac5u); return;
}
__attribute__((noinline)) void fn_009c1ac5(X86 *RECOMP_CTX c) {
    wr32(0xae4e54u, (uint32_t)(c->r[0]));  /* 009c1ac5 MOV dword ptr [0xae4e54],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c1aca RET */
}
__attribute__((noinline)) void fn_009c1ad0(X86 *RECOMP_CTX c) {
    {   /* 009c1ad0 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c1ad5u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9c1ad0u; recomp_jump(c, 0x9c1ad5u); return;
}
__attribute__((noinline)) void fn_009c1ad5(X86 *RECOMP_CTX c) {
    wr32(0xae4e94u, (uint32_t)(c->r[0]));  /* 009c1ad5 MOV dword ptr [0xae4e94],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c1ada RET */
}
__attribute__((noinline)) void fn_009c1ae0(X86 *RECOMP_CTX c) {
    {   /* 009c1ae0 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c1ae5u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9c1ae0u; recomp_jump(c, 0x9c1ae5u); return;
}
__attribute__((noinline)) void fn_009c1ae5(X86 *RECOMP_CTX c) {
    wr32(0xae4e7cu, (uint32_t)(c->r[0]));  /* 009c1ae5 MOV dword ptr [0xae4e7c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c1aea RET */
}
__attribute__((noinline)) void fn_009c1af0(X86 *RECOMP_CTX c) {
    {   /* 009c1af0 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c1af5u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9c1af0u; recomp_jump(c, 0x9c1af5u); return;
}
__attribute__((noinline)) void fn_009c1af5(X86 *RECOMP_CTX c) {
    wr32(0xae4e50u, (uint32_t)(c->r[0]));  /* 009c1af5 MOV dword ptr [0xae4e50],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c1afa RET */
}
__attribute__((noinline)) void fn_009c1b00(X86 *RECOMP_CTX c) {
    {   /* 009c1b00 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c1b05u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9c1b00u; recomp_jump(c, 0x9c1b05u); return;
}
__attribute__((noinline)) void fn_009c1b05(X86 *RECOMP_CTX c) {
    wr32(0xae4e8cu, (uint32_t)(c->r[0]));  /* 009c1b05 MOV dword ptr [0xae4e8c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c1b0a RET */
}
__attribute__((noinline)) void fn_009c1b10(X86 *RECOMP_CTX c) {
    {   /* 009c1b10 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c1b15u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9c1b10u; recomp_jump(c, 0x9c1b15u); return;
}
__attribute__((noinline)) void fn_009c1b15(X86 *RECOMP_CTX c) {
    wr32(0xae4e48u, (uint32_t)(c->r[0]));  /* 009c1b15 MOV dword ptr [0xae4e48],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c1b1a RET */
}
__attribute__((noinline)) void fn_009c1b20(X86 *RECOMP_CTX c) {
    {   /* 009c1b20 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c1b25u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9c1b20u; recomp_jump(c, 0x9c1b25u); return;
}
__attribute__((noinline)) void fn_009c1b25(X86 *RECOMP_CTX c) {
    wr32(0xae4e64u, (uint32_t)(c->r[0]));  /* 009c1b25 MOV dword ptr [0xae4e64],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c1b2a RET */
}
__attribute__((noinline)) void fn_009c1b30(X86 *RECOMP_CTX c) {
    {   /* 009c1b30 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c1b35u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9c1b30u; recomp_jump(c, 0x9c1b35u); return;
}
__attribute__((noinline)) void fn_009c1b35(X86 *RECOMP_CTX c) {
    wr32(0xae4e74u, (uint32_t)(c->r[0]));  /* 009c1b35 MOV dword ptr [0xae4e74],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c1b3a RET */
}
__attribute__((noinline)) void fn_009c1b40(X86 *RECOMP_CTX c) {
    {   /* 009c1b40 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c1b45u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9c1b40u; recomp_jump(c, 0x9c1b45u); return;
}
__attribute__((noinline)) void fn_009c1b45(X86 *RECOMP_CTX c) {
    wr32(0xae4e70u, (uint32_t)(c->r[0]));  /* 009c1b45 MOV dword ptr [0xae4e70],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c1b4a RET */
}
__attribute__((noinline)) void fn_009c1b50(X86 *RECOMP_CTX c) {
    {   /* 009c1b50 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c1b55u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9c1b50u; recomp_jump(c, 0x9c1b55u); return;
}
__attribute__((noinline)) void fn_009c1b55(X86 *RECOMP_CTX c) {
    wr32(0xae4e78u, (uint32_t)(c->r[0]));  /* 009c1b55 MOV dword ptr [0xae4e78],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c1b5a RET */
}
__attribute__((noinline)) void fn_009c1b60(X86 *RECOMP_CTX c) {
    {   /* 009c1b60 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c1b65u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9c1b60u; recomp_jump(c, 0x9c1b65u); return;
}
__attribute__((noinline)) void fn_009c1b65(X86 *RECOMP_CTX c) {
    wr32(0xae4e6cu, (uint32_t)(c->r[0]));  /* 009c1b65 MOV dword ptr [0xae4e6c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c1b6a RET */
}
__attribute__((noinline)) void fn_009c1b70(X86 *RECOMP_CTX c) {
    {   /* 009c1b70 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c1b75u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9c1b70u; recomp_jump(c, 0x9c1b75u); return;
}
__attribute__((noinline)) void fn_009c1b75(X86 *RECOMP_CTX c) {
    wr32(0xae4e58u, (uint32_t)(c->r[0]));  /* 009c1b75 MOV dword ptr [0xae4e58],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c1b7a RET */
}
__attribute__((noinline)) void fn_009c1b80(X86 *RECOMP_CTX c) {
    {   /* 009c1b80 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c1b85u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9c1b80u; recomp_jump(c, 0x9c1b85u); return;
}
__attribute__((noinline)) void fn_009c1b85(X86 *RECOMP_CTX c) {
    wr32(0xae4e80u, (uint32_t)(c->r[0]));  /* 009c1b85 MOV dword ptr [0xae4e80],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c1b8a RET */
}
__attribute__((noinline)) void fn_009c1b90(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae4e88u;  /* 009c1b90 MOV ECX,0xae4e88 */
    c->eip = 0x9c1b95u; recomp_jump(c, 0x6f0c20u); return;  /* 009c1b95 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009c1ba0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb482d0u);  /* 009c1ba0 MOV EAX,dword ptr [0xb482d0] */
    c->r[1] = rd32(0xb482d4u);  /* 009c1ba5 MOV ECX,dword ptr [0xb482d4] */
    c->r[2] = rd32(0xb482d8u);  /* 009c1bab MOV EDX,dword ptr [0xb482d8] */
    wr32(0xae5000u, (uint32_t)(c->r[0]));  /* 009c1bb1 MOV dword ptr [0xae5000],EAX */
    wr32(0xae5004u, (uint32_t)(c->r[1]));  /* 009c1bb6 MOV dword ptr [0xae5004],ECX */
    wr32(0xae5008u, (uint32_t)(c->r[2]));  /* 009c1bbc MOV dword ptr [0xae5008],EDX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c1bc2 RET */
}
__attribute__((noinline)) void fn_009c1bd0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb482d0u);  /* 009c1bd0 MOV EAX,dword ptr [0xb482d0] */
    c->r[1] = rd32(0xb482d4u);  /* 009c1bd5 MOV ECX,dword ptr [0xb482d4] */
    c->r[2] = rd32(0xb482d8u);  /* 009c1bdb MOV EDX,dword ptr [0xb482d8] */
    wr32(0xae4f18u, (uint32_t)(c->r[0]));  /* 009c1be1 MOV dword ptr [0xae4f18],EAX */
    wr32(0xae4f1cu, (uint32_t)(c->r[1]));  /* 009c1be6 MOV dword ptr [0xae4f1c],ECX */
    wr32(0xae4f20u, (uint32_t)(c->r[2]));  /* 009c1bec MOV dword ptr [0xae4f20],EDX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c1bf2 RET */
}
__attribute__((noinline)) void fn_009c1c00(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae4f80u;  /* 009c1c00 MOV ECX,0xae4f80 */
    {   /* 009c1c05 CALL 0x401000 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c1c0au);
        recomp_call(c, 0x401000u);
    }
    c->eip = 0x9c1c05u; recomp_jump(c, 0x9c1c0au); return;
}
__attribute__((noinline)) void fn_009c1c0a(X86 *RECOMP_CTX c) {
    {   /* 009c1c0a PUSH 0x9e89f0 */
        uint32_t v_ = 0x9e89f0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c1c0f CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9c1c14u);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9c1c0fu; recomp_jump(c, 0x9c1c14u); return;
}
__attribute__((noinline)) void fn_009c1c14(X86 *RECOMP_CTX c) {
    {   /* 009c1c14 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c1c15 RET */
}
__attribute__((noinline)) void fn_009c1c20(X86 *RECOMP_CTX c) {
    {   /* 009c1c20 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c1c25u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9c1c20u; recomp_jump(c, 0x9c1c25u); return;
}
__attribute__((noinline)) void fn_009c1c25(X86 *RECOMP_CTX c) {
    wr32(0xae5038u, (uint32_t)(c->r[0]));  /* 009c1c25 MOV dword ptr [0xae5038],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c1c2a RET */
}
__attribute__((noinline)) void fn_009c1c30(X86 *RECOMP_CTX c) {
    {   /* 009c1c30 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c1c35u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9c1c30u; recomp_jump(c, 0x9c1c35u); return;
}
__attribute__((noinline)) void fn_009c1c35(X86 *RECOMP_CTX c) {
    wr32(0xae501cu, (uint32_t)(c->r[0]));  /* 009c1c35 MOV dword ptr [0xae501c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c1c3a RET */
}
__attribute__((noinline)) void fn_009c1c40(X86 *RECOMP_CTX c) {
    {   /* 009c1c40 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c1c45u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9c1c40u; recomp_jump(c, 0x9c1c45u); return;
}
__attribute__((noinline)) void fn_009c1c45(X86 *RECOMP_CTX c) {
    wr32(0xae5034u, (uint32_t)(c->r[0]));  /* 009c1c45 MOV dword ptr [0xae5034],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c1c4a RET */
}
__attribute__((noinline)) void fn_009c1c50(X86 *RECOMP_CTX c) {
    {   /* 009c1c50 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c1c55u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9c1c50u; recomp_jump(c, 0x9c1c55u); return;
}
__attribute__((noinline)) void fn_009c1c55(X86 *RECOMP_CTX c) {
    wr32(0xae505cu, (uint32_t)(c->r[0]));  /* 009c1c55 MOV dword ptr [0xae505c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c1c5a RET */
}
__attribute__((noinline)) void fn_009c1c60(X86 *RECOMP_CTX c) {
    {   /* 009c1c60 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c1c65u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9c1c60u; recomp_jump(c, 0x9c1c65u); return;
}
__attribute__((noinline)) void fn_009c1c65(X86 *RECOMP_CTX c) {
    wr32(0xae5040u, (uint32_t)(c->r[0]));  /* 009c1c65 MOV dword ptr [0xae5040],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c1c6a RET */
}
__attribute__((noinline)) void fn_009c1c70(X86 *RECOMP_CTX c) {
    {   /* 009c1c70 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c1c75u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9c1c70u; recomp_jump(c, 0x9c1c75u); return;
}
__attribute__((noinline)) void fn_009c1c75(X86 *RECOMP_CTX c) {
    wr32(0xae5018u, (uint32_t)(c->r[0]));  /* 009c1c75 MOV dword ptr [0xae5018],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c1c7a RET */
}
__attribute__((noinline)) void fn_009c1c80(X86 *RECOMP_CTX c) {
    {   /* 009c1c80 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c1c85u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9c1c80u; recomp_jump(c, 0x9c1c85u); return;
}
__attribute__((noinline)) void fn_009c1c85(X86 *RECOMP_CTX c) {
    wr32(0xae5068u, (uint32_t)(c->r[0]));  /* 009c1c85 MOV dword ptr [0xae5068],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c1c8a RET */
}
__attribute__((noinline)) void fn_009c1c90(X86 *RECOMP_CTX c) {
    {   /* 009c1c90 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c1c95u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9c1c90u; recomp_jump(c, 0x9c1c95u); return;
}
__attribute__((noinline)) void fn_009c1c95(X86 *RECOMP_CTX c) {
    wr32(0xae5024u, (uint32_t)(c->r[0]));  /* 009c1c95 MOV dword ptr [0xae5024],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c1c9a RET */
}
__attribute__((noinline)) void fn_009c1ca0(X86 *RECOMP_CTX c) {
    {   /* 009c1ca0 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c1ca5u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9c1ca0u; recomp_jump(c, 0x9c1ca5u); return;
}
__attribute__((noinline)) void fn_009c1ca5(X86 *RECOMP_CTX c) {
    wr32(0xae502cu, (uint32_t)(c->r[0]));  /* 009c1ca5 MOV dword ptr [0xae502c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c1caa RET */
}
__attribute__((noinline)) void fn_009c1cb0(X86 *RECOMP_CTX c) {
    {   /* 009c1cb0 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c1cb5u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9c1cb0u; recomp_jump(c, 0x9c1cb5u); return;
}
__attribute__((noinline)) void fn_009c1cb5(X86 *RECOMP_CTX c) {
    wr32(0xae506cu, (uint32_t)(c->r[0]));  /* 009c1cb5 MOV dword ptr [0xae506c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c1cba RET */
}
__attribute__((noinline)) void fn_009c1cc0(X86 *RECOMP_CTX c) {
    {   /* 009c1cc0 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c1cc5u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9c1cc0u; recomp_jump(c, 0x9c1cc5u); return;
}
__attribute__((noinline)) void fn_009c1cc5(X86 *RECOMP_CTX c) {
    wr32(0xae5054u, (uint32_t)(c->r[0]));  /* 009c1cc5 MOV dword ptr [0xae5054],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c1cca RET */
}
__attribute__((noinline)) void fn_009c1cd0(X86 *RECOMP_CTX c) {
    {   /* 009c1cd0 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c1cd5u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9c1cd0u; recomp_jump(c, 0x9c1cd5u); return;
}
__attribute__((noinline)) void fn_009c1cd5(X86 *RECOMP_CTX c) {
    wr32(0xae5028u, (uint32_t)(c->r[0]));  /* 009c1cd5 MOV dword ptr [0xae5028],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c1cda RET */
}
__attribute__((noinline)) void fn_009c1ce0(X86 *RECOMP_CTX c) {
    {   /* 009c1ce0 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c1ce5u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9c1ce0u; recomp_jump(c, 0x9c1ce5u); return;
}
__attribute__((noinline)) void fn_009c1ce5(X86 *RECOMP_CTX c) {
    wr32(0xae5064u, (uint32_t)(c->r[0]));  /* 009c1ce5 MOV dword ptr [0xae5064],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c1cea RET */
}
__attribute__((noinline)) void fn_009c1cf0(X86 *RECOMP_CTX c) {
    {   /* 009c1cf0 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c1cf5u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9c1cf0u; recomp_jump(c, 0x9c1cf5u); return;
}
__attribute__((noinline)) void fn_009c1cf5(X86 *RECOMP_CTX c) {
    wr32(0xae5020u, (uint32_t)(c->r[0]));  /* 009c1cf5 MOV dword ptr [0xae5020],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c1cfa RET */
}
__attribute__((noinline)) void fn_009c1d00(X86 *RECOMP_CTX c) {
    {   /* 009c1d00 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c1d05u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9c1d00u; recomp_jump(c, 0x9c1d05u); return;
}
__attribute__((noinline)) void fn_009c1d05(X86 *RECOMP_CTX c) {
    wr32(0xae503cu, (uint32_t)(c->r[0]));  /* 009c1d05 MOV dword ptr [0xae503c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c1d0a RET */
}
__attribute__((noinline)) void fn_009c1d10(X86 *RECOMP_CTX c) {
    {   /* 009c1d10 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c1d15u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9c1d10u; recomp_jump(c, 0x9c1d15u); return;
}
__attribute__((noinline)) void fn_009c1d15(X86 *RECOMP_CTX c) {
    wr32(0xae504cu, (uint32_t)(c->r[0]));  /* 009c1d15 MOV dword ptr [0xae504c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c1d1a RET */
}
__attribute__((noinline)) void fn_009c1d20(X86 *RECOMP_CTX c) {
    {   /* 009c1d20 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c1d25u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9c1d20u; recomp_jump(c, 0x9c1d25u); return;
}
__attribute__((noinline)) void fn_009c1d25(X86 *RECOMP_CTX c) {
    wr32(0xae5048u, (uint32_t)(c->r[0]));  /* 009c1d25 MOV dword ptr [0xae5048],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c1d2a RET */
}
__attribute__((noinline)) void fn_009c1d30(X86 *RECOMP_CTX c) {
    {   /* 009c1d30 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c1d35u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9c1d30u; recomp_jump(c, 0x9c1d35u); return;
}
__attribute__((noinline)) void fn_009c1d35(X86 *RECOMP_CTX c) {
    wr32(0xae5050u, (uint32_t)(c->r[0]));  /* 009c1d35 MOV dword ptr [0xae5050],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c1d3a RET */
}
__attribute__((noinline)) void fn_009c1d40(X86 *RECOMP_CTX c) {
    {   /* 009c1d40 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c1d45u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9c1d40u; recomp_jump(c, 0x9c1d45u); return;
}
__attribute__((noinline)) void fn_009c1d45(X86 *RECOMP_CTX c) {
    wr32(0xae5044u, (uint32_t)(c->r[0]));  /* 009c1d45 MOV dword ptr [0xae5044],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c1d4a RET */
}
__attribute__((noinline)) void fn_009c1d50(X86 *RECOMP_CTX c) {
    {   /* 009c1d50 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c1d55u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9c1d50u; recomp_jump(c, 0x9c1d55u); return;
}
__attribute__((noinline)) void fn_009c1d55(X86 *RECOMP_CTX c) {
    wr32(0xae5030u, (uint32_t)(c->r[0]));  /* 009c1d55 MOV dword ptr [0xae5030],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c1d5a RET */
}
__attribute__((noinline)) void fn_009c1d60(X86 *RECOMP_CTX c) {
    {   /* 009c1d60 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c1d65u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9c1d60u; recomp_jump(c, 0x9c1d65u); return;
}
__attribute__((noinline)) void fn_009c1d65(X86 *RECOMP_CTX c) {
    wr32(0xae5058u, (uint32_t)(c->r[0]));  /* 009c1d65 MOV dword ptr [0xae5058],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c1d6a RET */
}
__attribute__((noinline)) void fn_009c1d70(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae5060u;  /* 009c1d70 MOV ECX,0xae5060 */
    c->eip = 0x9c1d75u; recomp_jump(c, 0x6f0c20u); return;  /* 009c1d75 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009c1d80(X86 *RECOMP_CTX c) {
    {   /* 009c1d80 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c1d85u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9c1d80u; recomp_jump(c, 0x9c1d85u); return;
}
__attribute__((noinline)) void fn_009c1d85(X86 *RECOMP_CTX c) {
    wr32(0xae5090u, (uint32_t)(c->r[0]));  /* 009c1d85 MOV dword ptr [0xae5090],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c1d8a RET */
}
__attribute__((noinline)) void fn_009c1d90(X86 *RECOMP_CTX c) {
    {   /* 009c1d90 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c1d95u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9c1d90u; recomp_jump(c, 0x9c1d95u); return;
}
__attribute__((noinline)) void fn_009c1d95(X86 *RECOMP_CTX c) {
    wr32(0xae5074u, (uint32_t)(c->r[0]));  /* 009c1d95 MOV dword ptr [0xae5074],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c1d9a RET */
}
__attribute__((noinline)) void fn_009c1da0(X86 *RECOMP_CTX c) {
    {   /* 009c1da0 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c1da5u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9c1da0u; recomp_jump(c, 0x9c1da5u); return;
}
__attribute__((noinline)) void fn_009c1da5(X86 *RECOMP_CTX c) {
    wr32(0xae508cu, (uint32_t)(c->r[0]));  /* 009c1da5 MOV dword ptr [0xae508c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c1daa RET */
}
__attribute__((noinline)) void fn_009c1db0(X86 *RECOMP_CTX c) {
    {   /* 009c1db0 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c1db5u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9c1db0u; recomp_jump(c, 0x9c1db5u); return;
}
__attribute__((noinline)) void fn_009c1db5(X86 *RECOMP_CTX c) {
    wr32(0xae50c4u, (uint32_t)(c->r[0]));  /* 009c1db5 MOV dword ptr [0xae50c4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c1dba RET */
}
__attribute__((noinline)) void fn_009c1dc0(X86 *RECOMP_CTX c) {
    {   /* 009c1dc0 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c1dc5u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9c1dc0u; recomp_jump(c, 0x9c1dc5u); return;
}
__attribute__((noinline)) void fn_009c1dc5(X86 *RECOMP_CTX c) {
    wr32(0xae50a0u, (uint32_t)(c->r[0]));  /* 009c1dc5 MOV dword ptr [0xae50a0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c1dca RET */
}
__attribute__((noinline)) void fn_009c1dd0(X86 *RECOMP_CTX c) {
    {   /* 009c1dd0 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c1dd5u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9c1dd0u; recomp_jump(c, 0x9c1dd5u); return;
}
__attribute__((noinline)) void fn_009c1dd5(X86 *RECOMP_CTX c) {
    wr32(0xae5070u, (uint32_t)(c->r[0]));  /* 009c1dd5 MOV dword ptr [0xae5070],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c1dda RET */
}
__attribute__((noinline)) void fn_009c1de0(X86 *RECOMP_CTX c) {
    {   /* 009c1de0 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c1de5u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9c1de0u; recomp_jump(c, 0x9c1de5u); return;
}
__attribute__((noinline)) void fn_009c1de5(X86 *RECOMP_CTX c) {
    wr32(0xae50d0u, (uint32_t)(c->r[0]));  /* 009c1de5 MOV dword ptr [0xae50d0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c1dea RET */
}
__attribute__((noinline)) void fn_009c1df0(X86 *RECOMP_CTX c) {
    {   /* 009c1df0 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c1df5u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9c1df0u; recomp_jump(c, 0x9c1df5u); return;
}
__attribute__((noinline)) void fn_009c1df5(X86 *RECOMP_CTX c) {
    wr32(0xae507cu, (uint32_t)(c->r[0]));  /* 009c1df5 MOV dword ptr [0xae507c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c1dfa RET */
}
__attribute__((noinline)) void fn_009c1e00(X86 *RECOMP_CTX c) {
    {   /* 009c1e00 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c1e05u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9c1e00u; recomp_jump(c, 0x9c1e05u); return;
}
__attribute__((noinline)) void fn_009c1e05(X86 *RECOMP_CTX c) {
    wr32(0xae5084u, (uint32_t)(c->r[0]));  /* 009c1e05 MOV dword ptr [0xae5084],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c1e0a RET */
}
__attribute__((noinline)) void fn_009c1e10(X86 *RECOMP_CTX c) {
    {   /* 009c1e10 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c1e15u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9c1e10u; recomp_jump(c, 0x9c1e15u); return;
}
__attribute__((noinline)) void fn_009c1e15(X86 *RECOMP_CTX c) {
    wr32(0xae50d4u, (uint32_t)(c->r[0]));  /* 009c1e15 MOV dword ptr [0xae50d4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c1e1a RET */
}
__attribute__((noinline)) void fn_009c1e20(X86 *RECOMP_CTX c) {
    {   /* 009c1e20 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c1e25u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9c1e20u; recomp_jump(c, 0x9c1e25u); return;
}
__attribute__((noinline)) void fn_009c1e25(X86 *RECOMP_CTX c) {
    wr32(0xae50bcu, (uint32_t)(c->r[0]));  /* 009c1e25 MOV dword ptr [0xae50bc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c1e2a RET */
}
__attribute__((noinline)) void fn_009c1e30(X86 *RECOMP_CTX c) {
    {   /* 009c1e30 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c1e35u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9c1e30u; recomp_jump(c, 0x9c1e35u); return;
}
__attribute__((noinline)) void fn_009c1e35(X86 *RECOMP_CTX c) {
    wr32(0xae5080u, (uint32_t)(c->r[0]));  /* 009c1e35 MOV dword ptr [0xae5080],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c1e3a RET */
}
__attribute__((noinline)) void fn_009c1e40(X86 *RECOMP_CTX c) {
    {   /* 009c1e40 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c1e45u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9c1e40u; recomp_jump(c, 0x9c1e45u); return;
}
__attribute__((noinline)) void fn_009c1e45(X86 *RECOMP_CTX c) {
    wr32(0xae50ccu, (uint32_t)(c->r[0]));  /* 009c1e45 MOV dword ptr [0xae50cc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c1e4a RET */
}
__attribute__((noinline)) void fn_009c1e50(X86 *RECOMP_CTX c) {
    {   /* 009c1e50 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c1e55u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9c1e50u; recomp_jump(c, 0x9c1e55u); return;
}
__attribute__((noinline)) void fn_009c1e55(X86 *RECOMP_CTX c) {
    wr32(0xae5078u, (uint32_t)(c->r[0]));  /* 009c1e55 MOV dword ptr [0xae5078],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c1e5a RET */
}
__attribute__((noinline)) void fn_009c1e60(X86 *RECOMP_CTX c) {
    {   /* 009c1e60 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c1e65u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9c1e60u; recomp_jump(c, 0x9c1e65u); return;
}
__attribute__((noinline)) void fn_009c1e65(X86 *RECOMP_CTX c) {
    wr32(0xae5094u, (uint32_t)(c->r[0]));  /* 009c1e65 MOV dword ptr [0xae5094],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c1e6a RET */
}
__attribute__((noinline)) void fn_009c1e70(X86 *RECOMP_CTX c) {
    {   /* 009c1e70 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c1e75u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9c1e70u; recomp_jump(c, 0x9c1e75u); return;
}
__attribute__((noinline)) void fn_009c1e75(X86 *RECOMP_CTX c) {
    wr32(0xae50acu, (uint32_t)(c->r[0]));  /* 009c1e75 MOV dword ptr [0xae50ac],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c1e7a RET */
}
__attribute__((noinline)) void fn_009c1e80(X86 *RECOMP_CTX c) {
    {   /* 009c1e80 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c1e85u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9c1e80u; recomp_jump(c, 0x9c1e85u); return;
}
__attribute__((noinline)) void fn_009c1e85(X86 *RECOMP_CTX c) {
    wr32(0xae50a8u, (uint32_t)(c->r[0]));  /* 009c1e85 MOV dword ptr [0xae50a8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c1e8a RET */
}
__attribute__((noinline)) void fn_009c1e90(X86 *RECOMP_CTX c) {
    {   /* 009c1e90 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c1e95u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9c1e90u; recomp_jump(c, 0x9c1e95u); return;
}
__attribute__((noinline)) void fn_009c1e95(X86 *RECOMP_CTX c) {
    wr32(0xae50b8u, (uint32_t)(c->r[0]));  /* 009c1e95 MOV dword ptr [0xae50b8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c1e9a RET */
}
__attribute__((noinline)) void fn_009c1ea0(X86 *RECOMP_CTX c) {
    {   /* 009c1ea0 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c1ea5u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9c1ea0u; recomp_jump(c, 0x9c1ea5u); return;
}
__attribute__((noinline)) void fn_009c1ea5(X86 *RECOMP_CTX c) {
    wr32(0xae50a4u, (uint32_t)(c->r[0]));  /* 009c1ea5 MOV dword ptr [0xae50a4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c1eaa RET */
}
__attribute__((noinline)) void fn_009c1eb0(X86 *RECOMP_CTX c) {
    {   /* 009c1eb0 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c1eb5u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9c1eb0u; recomp_jump(c, 0x9c1eb5u); return;
}
__attribute__((noinline)) void fn_009c1eb5(X86 *RECOMP_CTX c) {
    wr32(0xae5088u, (uint32_t)(c->r[0]));  /* 009c1eb5 MOV dword ptr [0xae5088],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c1eba RET */
}
__attribute__((noinline)) void fn_009c1ec0(X86 *RECOMP_CTX c) {
    {   /* 009c1ec0 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c1ec5u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9c1ec0u; recomp_jump(c, 0x9c1ec5u); return;
}
__attribute__((noinline)) void fn_009c1ec5(X86 *RECOMP_CTX c) {
    wr32(0xae50c0u, (uint32_t)(c->r[0]));  /* 009c1ec5 MOV dword ptr [0xae50c0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c1eca RET */
}
__attribute__((noinline)) void fn_009c1ed0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae50c8u;  /* 009c1ed0 MOV ECX,0xae50c8 */
    c->eip = 0x9c1ed5u; recomp_jump(c, 0x6f0c20u); return;  /* 009c1ed5 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009c1ee0(X86 *RECOMP_CTX c) {
    {   /* 009c1ee0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c1ee2 PUSH 0xa31550 */
        uint32_t v_ = 0xa31550u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae50b0u;  /* 009c1ee7 MOV ECX,0xae50b0 */
    {   /* 009c1eec CALL 0x4042f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c1ef1u);
        recomp_call(c, 0x4042f0u);
    }
    c->eip = 0x9c1eecu; recomp_jump(c, 0x9c1ef1u); return;
}
__attribute__((noinline)) void fn_009c1ef1(X86 *RECOMP_CTX c) {
    {   /* 009c1ef1 PUSH 0x9e8a00 */
        uint32_t v_ = 0x9e8a00u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c1ef6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9c1efbu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9c1ef6u; recomp_jump(c, 0x9c1efbu); return;
}
__attribute__((noinline)) void fn_009c1efb(X86 *RECOMP_CTX c) {
    {   /* 009c1efb POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c1efc RET */
}
__attribute__((noinline)) void fn_009c1f00(X86 *RECOMP_CTX c) {
    {   /* 009c1f00 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c1f02 PUSH 0xa31570 */
        uint32_t v_ = 0xa31570u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae5098u;  /* 009c1f07 MOV ECX,0xae5098 */
    {   /* 009c1f0c CALL 0x4042f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c1f11u);
        recomp_call(c, 0x4042f0u);
    }
    c->eip = 0x9c1f0cu; recomp_jump(c, 0x9c1f11u); return;
}
__attribute__((noinline)) void fn_009c1f11(X86 *RECOMP_CTX c) {
    {   /* 009c1f11 PUSH 0x9e8a10 */
        uint32_t v_ = 0x9e8a10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c1f16 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9c1f1bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9c1f16u; recomp_jump(c, 0x9c1f1bu); return;
}
__attribute__((noinline)) void fn_009c1f1b(X86 *RECOMP_CTX c) {
    {   /* 009c1f1b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c1f1c RET */
}
__attribute__((noinline)) void fn_009c1f20(X86 *RECOMP_CTX c) {
    {   /* 009c1f20 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c1f25u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9c1f20u; recomp_jump(c, 0x9c1f25u); return;
}
__attribute__((noinline)) void fn_009c1f25(X86 *RECOMP_CTX c) {
    wr32(0xae5124u, (uint32_t)(c->r[0]));  /* 009c1f25 MOV dword ptr [0xae5124],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c1f2a RET */
}
__attribute__((noinline)) void fn_009c1f30(X86 *RECOMP_CTX c) {
    {   /* 009c1f30 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c1f35u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9c1f30u; recomp_jump(c, 0x9c1f35u); return;
}
__attribute__((noinline)) void fn_009c1f35(X86 *RECOMP_CTX c) {
    wr32(0xae5108u, (uint32_t)(c->r[0]));  /* 009c1f35 MOV dword ptr [0xae5108],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c1f3a RET */
}
__attribute__((noinline)) void fn_009c1f40(X86 *RECOMP_CTX c) {
    {   /* 009c1f40 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c1f45u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9c1f40u; recomp_jump(c, 0x9c1f45u); return;
}
__attribute__((noinline)) void fn_009c1f45(X86 *RECOMP_CTX c) {
    wr32(0xae5120u, (uint32_t)(c->r[0]));  /* 009c1f45 MOV dword ptr [0xae5120],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c1f4a RET */
}
__attribute__((noinline)) void fn_009c1f50(X86 *RECOMP_CTX c) {
    {   /* 009c1f50 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c1f55u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9c1f50u; recomp_jump(c, 0x9c1f55u); return;
}
__attribute__((noinline)) void fn_009c1f55(X86 *RECOMP_CTX c) {
    wr32(0xae520cu, (uint32_t)(c->r[0]));  /* 009c1f55 MOV dword ptr [0xae520c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c1f5a RET */
}
__attribute__((noinline)) void fn_009c1f60(X86 *RECOMP_CTX c) {
    {   /* 009c1f60 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c1f65u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9c1f60u; recomp_jump(c, 0x9c1f65u); return;
}
__attribute__((noinline)) void fn_009c1f65(X86 *RECOMP_CTX c) {
    wr32(0xae5134u, (uint32_t)(c->r[0]));  /* 009c1f65 MOV dword ptr [0xae5134],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c1f6a RET */
}
__attribute__((noinline)) void fn_009c1f70(X86 *RECOMP_CTX c) {
    {   /* 009c1f70 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c1f75u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9c1f70u; recomp_jump(c, 0x9c1f75u); return;
}
__attribute__((noinline)) void fn_009c1f75(X86 *RECOMP_CTX c) {
    wr32(0xae5104u, (uint32_t)(c->r[0]));  /* 009c1f75 MOV dword ptr [0xae5104],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c1f7a RET */
}
__attribute__((noinline)) void fn_009c1f80(X86 *RECOMP_CTX c) {
    {   /* 009c1f80 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c1f85u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9c1f80u; recomp_jump(c, 0x9c1f85u); return;
}
__attribute__((noinline)) void fn_009c1f85(X86 *RECOMP_CTX c) {
    wr32(0xae5218u, (uint32_t)(c->r[0]));  /* 009c1f85 MOV dword ptr [0xae5218],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c1f8a RET */
}
__attribute__((noinline)) void fn_009c1f90(X86 *RECOMP_CTX c) {
    {   /* 009c1f90 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c1f95u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9c1f90u; recomp_jump(c, 0x9c1f95u); return;
}
__attribute__((noinline)) void fn_009c1f95(X86 *RECOMP_CTX c) {
    wr32(0xae5110u, (uint32_t)(c->r[0]));  /* 009c1f95 MOV dword ptr [0xae5110],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c1f9a RET */
}
__attribute__((noinline)) void fn_009c1fa0(X86 *RECOMP_CTX c) {
    {   /* 009c1fa0 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c1fa5u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9c1fa0u; recomp_jump(c, 0x9c1fa5u); return;
}
__attribute__((noinline)) void fn_009c1fa5(X86 *RECOMP_CTX c) {
    wr32(0xae5118u, (uint32_t)(c->r[0]));  /* 009c1fa5 MOV dword ptr [0xae5118],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c1faa RET */
}
__attribute__((noinline)) void fn_009c1fb0(X86 *RECOMP_CTX c) {
    {   /* 009c1fb0 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c1fb5u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9c1fb0u; recomp_jump(c, 0x9c1fb5u); return;
}
__attribute__((noinline)) void fn_009c1fb5(X86 *RECOMP_CTX c) {
    wr32(0xae521cu, (uint32_t)(c->r[0]));  /* 009c1fb5 MOV dword ptr [0xae521c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c1fba RET */
}
__attribute__((noinline)) void fn_009c1fc0(X86 *RECOMP_CTX c) {
    {   /* 009c1fc0 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c1fc5u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9c1fc0u; recomp_jump(c, 0x9c1fc5u); return;
}
__attribute__((noinline)) void fn_009c1fc5(X86 *RECOMP_CTX c) {
    wr32(0xae5204u, (uint32_t)(c->r[0]));  /* 009c1fc5 MOV dword ptr [0xae5204],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c1fca RET */
}
__attribute__((noinline)) void fn_009c1fd0(X86 *RECOMP_CTX c) {
    {   /* 009c1fd0 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c1fd5u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9c1fd0u; recomp_jump(c, 0x9c1fd5u); return;
}
__attribute__((noinline)) void fn_009c1fd5(X86 *RECOMP_CTX c) {
    wr32(0xae5114u, (uint32_t)(c->r[0]));  /* 009c1fd5 MOV dword ptr [0xae5114],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c1fda RET */
}
__attribute__((noinline)) void fn_009c1fe0(X86 *RECOMP_CTX c) {
    {   /* 009c1fe0 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c1fe5u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9c1fe0u; recomp_jump(c, 0x9c1fe5u); return;
}
__attribute__((noinline)) void fn_009c1fe5(X86 *RECOMP_CTX c) {
    wr32(0xae5214u, (uint32_t)(c->r[0]));  /* 009c1fe5 MOV dword ptr [0xae5214],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c1fea RET */
}
__attribute__((noinline)) void fn_009c1ff0(X86 *RECOMP_CTX c) {
    {   /* 009c1ff0 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c1ff5u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9c1ff0u; recomp_jump(c, 0x9c1ff5u); return;
}
__attribute__((noinline)) void fn_009c1ff5(X86 *RECOMP_CTX c) {
    wr32(0xae510cu, (uint32_t)(c->r[0]));  /* 009c1ff5 MOV dword ptr [0xae510c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c1ffa RET */
}
__attribute__((noinline)) void fn_009c2000(X86 *RECOMP_CTX c) {
    {   /* 009c2000 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2005u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9c2000u; recomp_jump(c, 0x9c2005u); return;
}
__attribute__((noinline)) void fn_009c2005(X86 *RECOMP_CTX c) {
    wr32(0xae5128u, (uint32_t)(c->r[0]));  /* 009c2005 MOV dword ptr [0xae5128],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c200a RET */
}
__attribute__((noinline)) void fn_009c2010(X86 *RECOMP_CTX c) {
    {   /* 009c2010 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2015u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9c2010u; recomp_jump(c, 0x9c2015u); return;
}
__attribute__((noinline)) void fn_009c2015(X86 *RECOMP_CTX c) {
    wr32(0xae5140u, (uint32_t)(c->r[0]));  /* 009c2015 MOV dword ptr [0xae5140],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c201a RET */
}
__attribute__((noinline)) void fn_009c2020(X86 *RECOMP_CTX c) {
    {   /* 009c2020 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2025u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9c2020u; recomp_jump(c, 0x9c2025u); return;
}
__attribute__((noinline)) void fn_009c2025(X86 *RECOMP_CTX c) {
    wr32(0xae513cu, (uint32_t)(c->r[0]));  /* 009c2025 MOV dword ptr [0xae513c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c202a RET */
}
__attribute__((noinline)) void fn_009c2030(X86 *RECOMP_CTX c) {
    {   /* 009c2030 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2035u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9c2030u; recomp_jump(c, 0x9c2035u); return;
}
__attribute__((noinline)) void fn_009c2035(X86 *RECOMP_CTX c) {
    wr32(0xae5200u, (uint32_t)(c->r[0]));  /* 009c2035 MOV dword ptr [0xae5200],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c203a RET */
}
__attribute__((noinline)) void fn_009c2040(X86 *RECOMP_CTX c) {
    {   /* 009c2040 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2045u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9c2040u; recomp_jump(c, 0x9c2045u); return;
}
__attribute__((noinline)) void fn_009c2045(X86 *RECOMP_CTX c) {
    wr32(0xae5138u, (uint32_t)(c->r[0]));  /* 009c2045 MOV dword ptr [0xae5138],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c204a RET */
}
__attribute__((noinline)) void fn_009c2050(X86 *RECOMP_CTX c) {
    {   /* 009c2050 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2055u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9c2050u; recomp_jump(c, 0x9c2055u); return;
}
__attribute__((noinline)) void fn_009c2055(X86 *RECOMP_CTX c) {
    wr32(0xae511cu, (uint32_t)(c->r[0]));  /* 009c2055 MOV dword ptr [0xae511c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c205a RET */
}
__attribute__((noinline)) void fn_009c2060(X86 *RECOMP_CTX c) {
    {   /* 009c2060 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2065u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9c2060u; recomp_jump(c, 0x9c2065u); return;
}
__attribute__((noinline)) void fn_009c2065(X86 *RECOMP_CTX c) {
    wr32(0xae5208u, (uint32_t)(c->r[0]));  /* 009c2065 MOV dword ptr [0xae5208],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c206a RET */
}
__attribute__((noinline)) void fn_009c2070(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae5210u;  /* 009c2070 MOV ECX,0xae5210 */
    c->eip = 0x9c2075u; recomp_jump(c, 0x6f0c20u); return;  /* 009c2075 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009c2080(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae5180u;  /* 009c2080 MOV ECX,0xae5180 */
    {   /* 009c2085 CALL 0x497b00 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c208au);
        recomp_call(c, 0x497b00u);
    }
    c->eip = 0x9c2085u; recomp_jump(c, 0x9c208au); return;
}
__attribute__((noinline)) void fn_009c208a(X86 *RECOMP_CTX c) {
    {   /* 009c208a PUSH 0x9e8a20 */
        uint32_t v_ = 0x9e8a20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c208f CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2094u);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9c208fu; recomp_jump(c, 0x9c2094u); return;
}
__attribute__((noinline)) void fn_009c2094(X86 *RECOMP_CTX c) {
    {   /* 009c2094 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c2095 RET */
}
__attribute__((noinline)) void fn_009c20a0(X86 *RECOMP_CTX c) {
    {   /* 009c20a0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c20a2 PUSH 0xa3164c */
        uint32_t v_ = 0xa3164cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae512cu;  /* 009c20a7 MOV ECX,0xae512c */
    {   /* 009c20ac CALL 0x4042f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c20b1u);
        recomp_call(c, 0x4042f0u);
    }
    c->eip = 0x9c20acu; recomp_jump(c, 0x9c20b1u); return;
}
__attribute__((noinline)) void fn_009c20b1(X86 *RECOMP_CTX c) {
    {   /* 009c20b1 PUSH 0x9e8a30 */
        uint32_t v_ = 0x9e8a30u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c20b6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9c20bbu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9c20b6u; recomp_jump(c, 0x9c20bbu); return;
}
__attribute__((noinline)) void fn_009c20bb(X86 *RECOMP_CTX c) {
    {   /* 009c20bb POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c20bc RET */
}
__attribute__((noinline)) void fn_009c20c0(X86 *RECOMP_CTX c) {
    {   /* 009c20c0 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c20c5u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9c20c0u; recomp_jump(c, 0x9c20c5u); return;
}
__attribute__((noinline)) void fn_009c20c5(X86 *RECOMP_CTX c) {
    wr32(0xae525cu, (uint32_t)(c->r[0]));  /* 009c20c5 MOV dword ptr [0xae525c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c20ca RET */
}
__attribute__((noinline)) void fn_009c20d0(X86 *RECOMP_CTX c) {
    {   /* 009c20d0 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c20d5u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9c20d0u; recomp_jump(c, 0x9c20d5u); return;
}
__attribute__((noinline)) void fn_009c20d5(X86 *RECOMP_CTX c) {
    wr32(0xae5238u, (uint32_t)(c->r[0]));  /* 009c20d5 MOV dword ptr [0xae5238],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c20da RET */
}
__attribute__((noinline)) void fn_009c20e0(X86 *RECOMP_CTX c) {
    {   /* 009c20e0 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c20e5u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9c20e0u; recomp_jump(c, 0x9c20e5u); return;
}
__attribute__((noinline)) void fn_009c20e5(X86 *RECOMP_CTX c) {
    wr32(0xae5258u, (uint32_t)(c->r[0]));  /* 009c20e5 MOV dword ptr [0xae5258],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c20ea RET */
}
__attribute__((noinline)) void fn_009c20f0(X86 *RECOMP_CTX c) {
    {   /* 009c20f0 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c20f5u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9c20f0u; recomp_jump(c, 0x9c20f5u); return;
}
__attribute__((noinline)) void fn_009c20f5(X86 *RECOMP_CTX c) {
    wr32(0xae52a8u, (uint32_t)(c->r[0]));  /* 009c20f5 MOV dword ptr [0xae52a8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c20fa RET */
}
__attribute__((noinline)) void fn_009c2100(X86 *RECOMP_CTX c) {
    {   /* 009c2100 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2105u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9c2100u; recomp_jump(c, 0x9c2105u); return;
}
__attribute__((noinline)) void fn_009c2105(X86 *RECOMP_CTX c) {
    wr32(0xae5264u, (uint32_t)(c->r[0]));  /* 009c2105 MOV dword ptr [0xae5264],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c210a RET */
}
__attribute__((noinline)) void fn_009c2110(X86 *RECOMP_CTX c) {
    {   /* 009c2110 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2115u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9c2110u; recomp_jump(c, 0x9c2115u); return;
}
__attribute__((noinline)) void fn_009c2115(X86 *RECOMP_CTX c) {
    wr32(0xae5234u, (uint32_t)(c->r[0]));  /* 009c2115 MOV dword ptr [0xae5234],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c211a RET */
}
__attribute__((noinline)) void fn_009c2120(X86 *RECOMP_CTX c) {
    {   /* 009c2120 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2125u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9c2120u; recomp_jump(c, 0x9c2125u); return;
}
__attribute__((noinline)) void fn_009c2125(X86 *RECOMP_CTX c) {
    wr32(0xae52b4u, (uint32_t)(c->r[0]));  /* 009c2125 MOV dword ptr [0xae52b4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c212a RET */
}
__attribute__((noinline)) void fn_009c2130(X86 *RECOMP_CTX c) {
    {   /* 009c2130 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2135u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9c2130u; recomp_jump(c, 0x9c2135u); return;
}
__attribute__((noinline)) void fn_009c2135(X86 *RECOMP_CTX c) {
    wr32(0xae5240u, (uint32_t)(c->r[0]));  /* 009c2135 MOV dword ptr [0xae5240],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c213a RET */
}
__attribute__((noinline)) void fn_009c2140(X86 *RECOMP_CTX c) {
    {   /* 009c2140 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2145u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9c2140u; recomp_jump(c, 0x9c2145u); return;
}
__attribute__((noinline)) void fn_009c2145(X86 *RECOMP_CTX c) {
    wr32(0xae5248u, (uint32_t)(c->r[0]));  /* 009c2145 MOV dword ptr [0xae5248],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c214a RET */
}
__attribute__((noinline)) void fn_009c2150(X86 *RECOMP_CTX c) {
    {   /* 009c2150 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2155u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9c2150u; recomp_jump(c, 0x9c2155u); return;
}
__attribute__((noinline)) void fn_009c2155(X86 *RECOMP_CTX c) {
    wr32(0xae52b8u, (uint32_t)(c->r[0]));  /* 009c2155 MOV dword ptr [0xae52b8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c215a RET */
}
__attribute__((noinline)) void fn_009c2160(X86 *RECOMP_CTX c) {
    {   /* 009c2160 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2165u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9c2160u; recomp_jump(c, 0x9c2165u); return;
}
__attribute__((noinline)) void fn_009c2165(X86 *RECOMP_CTX c) {
    wr32(0xae52a0u, (uint32_t)(c->r[0]));  /* 009c2165 MOV dword ptr [0xae52a0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c216a RET */
}
__attribute__((noinline)) void fn_009c2170(X86 *RECOMP_CTX c) {
    {   /* 009c2170 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2175u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9c2170u; recomp_jump(c, 0x9c2175u); return;
}
__attribute__((noinline)) void fn_009c2175(X86 *RECOMP_CTX c) {
    wr32(0xae5244u, (uint32_t)(c->r[0]));  /* 009c2175 MOV dword ptr [0xae5244],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c217a RET */
}
__attribute__((noinline)) void fn_009c2180(X86 *RECOMP_CTX c) {
    {   /* 009c2180 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2185u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9c2180u; recomp_jump(c, 0x9c2185u); return;
}
__attribute__((noinline)) void fn_009c2185(X86 *RECOMP_CTX c) {
    wr32(0xae52b0u, (uint32_t)(c->r[0]));  /* 009c2185 MOV dword ptr [0xae52b0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c218a RET */
}
__attribute__((noinline)) void fn_009c2190(X86 *RECOMP_CTX c) {
    {   /* 009c2190 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2195u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9c2190u; recomp_jump(c, 0x9c2195u); return;
}
__attribute__((noinline)) void fn_009c2195(X86 *RECOMP_CTX c) {
    wr32(0xae523cu, (uint32_t)(c->r[0]));  /* 009c2195 MOV dword ptr [0xae523c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c219a RET */
}
__attribute__((noinline)) void fn_009c21a0(X86 *RECOMP_CTX c) {
    {   /* 009c21a0 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c21a5u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9c21a0u; recomp_jump(c, 0x9c21a5u); return;
}
__attribute__((noinline)) void fn_009c21a5(X86 *RECOMP_CTX c) {
    wr32(0xae5260u, (uint32_t)(c->r[0]));  /* 009c21a5 MOV dword ptr [0xae5260],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c21aa RET */
}
__attribute__((noinline)) void fn_009c21b0(X86 *RECOMP_CTX c) {
    {   /* 009c21b0 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c21b5u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9c21b0u; recomp_jump(c, 0x9c21b5u); return;
}
__attribute__((noinline)) void fn_009c21b5(X86 *RECOMP_CTX c) {
    wr32(0xae5270u, (uint32_t)(c->r[0]));  /* 009c21b5 MOV dword ptr [0xae5270],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c21ba RET */
}
__attribute__((noinline)) void fn_009c21c0(X86 *RECOMP_CTX c) {
    {   /* 009c21c0 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c21c5u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9c21c0u; recomp_jump(c, 0x9c21c5u); return;
}
__attribute__((noinline)) void fn_009c21c5(X86 *RECOMP_CTX c) {
    wr32(0xae526cu, (uint32_t)(c->r[0]));  /* 009c21c5 MOV dword ptr [0xae526c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c21ca RET */
}
__attribute__((noinline)) void fn_009c21d0(X86 *RECOMP_CTX c) {
    {   /* 009c21d0 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c21d5u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9c21d0u; recomp_jump(c, 0x9c21d5u); return;
}
__attribute__((noinline)) void fn_009c21d5(X86 *RECOMP_CTX c) {
    wr32(0xae529cu, (uint32_t)(c->r[0]));  /* 009c21d5 MOV dword ptr [0xae529c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c21da RET */
}
__attribute__((noinline)) void fn_009c21e0(X86 *RECOMP_CTX c) {
    {   /* 009c21e0 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c21e5u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9c21e0u; recomp_jump(c, 0x9c21e5u); return;
}
__attribute__((noinline)) void fn_009c21e5(X86 *RECOMP_CTX c) {
    wr32(0xae5268u, (uint32_t)(c->r[0]));  /* 009c21e5 MOV dword ptr [0xae5268],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c21ea RET */
}
__attribute__((noinline)) void fn_009c21f0(X86 *RECOMP_CTX c) {
    {   /* 009c21f0 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c21f5u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9c21f0u; recomp_jump(c, 0x9c21f5u); return;
}
__attribute__((noinline)) void fn_009c21f5(X86 *RECOMP_CTX c) {
    wr32(0xae524cu, (uint32_t)(c->r[0]));  /* 009c21f5 MOV dword ptr [0xae524c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c21fa RET */
}
__attribute__((noinline)) void fn_009c2200(X86 *RECOMP_CTX c) {
    {   /* 009c2200 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2205u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9c2200u; recomp_jump(c, 0x9c2205u); return;
}
__attribute__((noinline)) void fn_009c2205(X86 *RECOMP_CTX c) {
    wr32(0xae52a4u, (uint32_t)(c->r[0]));  /* 009c2205 MOV dword ptr [0xae52a4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c220a RET */
}
__attribute__((noinline)) void fn_009c2210(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae52acu;  /* 009c2210 MOV ECX,0xae52ac */
    c->eip = 0x9c2215u; recomp_jump(c, 0x6f0c20u); return;  /* 009c2215 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009c2220(X86 *RECOMP_CTX c) {
    {   /* 009c2220 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c2222 PUSH 0xa31858 */
        uint32_t v_ = 0xa31858u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae5274u;  /* 009c2227 MOV ECX,0xae5274 */
    {   /* 009c222c CALL 0x4042f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2231u);
        recomp_call(c, 0x4042f0u);
    }
    c->eip = 0x9c222cu; recomp_jump(c, 0x9c2231u); return;
}
__attribute__((noinline)) void fn_009c2231(X86 *RECOMP_CTX c) {
    {   /* 009c2231 PUSH 0x9e8a40 */
        uint32_t v_ = 0x9e8a40u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c2236 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9c223bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9c2236u; recomp_jump(c, 0x9c223bu); return;
}
__attribute__((noinline)) void fn_009c223b(X86 *RECOMP_CTX c) {
    {   /* 009c223b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c223c RET */
}
__attribute__((noinline)) void fn_009c2240(X86 *RECOMP_CTX c) {
    {   /* 009c2240 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c2242 PUSH 0xa31874 */
        uint32_t v_ = 0xa31874u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae527cu;  /* 009c2247 MOV ECX,0xae527c */
    {   /* 009c224c CALL 0x4042f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2251u);
        recomp_call(c, 0x4042f0u);
    }
    c->eip = 0x9c224cu; recomp_jump(c, 0x9c2251u); return;
}
__attribute__((noinline)) void fn_009c2251(X86 *RECOMP_CTX c) {
    {   /* 009c2251 PUSH 0x9e8a50 */
        uint32_t v_ = 0x9e8a50u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c2256 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9c225bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9c2256u; recomp_jump(c, 0x9c225bu); return;
}
__attribute__((noinline)) void fn_009c225b(X86 *RECOMP_CTX c) {
    {   /* 009c225b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c225c RET */
}
__attribute__((noinline)) void fn_009c2260(X86 *RECOMP_CTX c) {
    {   /* 009c2260 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c2262 PUSH 0xa31890 */
        uint32_t v_ = 0xa31890u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae5284u;  /* 009c2267 MOV ECX,0xae5284 */
    {   /* 009c226c CALL 0x4042f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2271u);
        recomp_call(c, 0x4042f0u);
    }
    c->eip = 0x9c226cu; recomp_jump(c, 0x9c2271u); return;
}
__attribute__((noinline)) void fn_009c2271(X86 *RECOMP_CTX c) {
    {   /* 009c2271 PUSH 0x9e8a60 */
        uint32_t v_ = 0x9e8a60u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c2276 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9c227bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9c2276u; recomp_jump(c, 0x9c227bu); return;
}
__attribute__((noinline)) void fn_009c227b(X86 *RECOMP_CTX c) {
    {   /* 009c227b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c227c RET */
}
__attribute__((noinline)) void fn_009c2280(X86 *RECOMP_CTX c) {
    {   /* 009c2280 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c2282 PUSH 0xa318b0 */
        uint32_t v_ = 0xa318b0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae528cu;  /* 009c2287 MOV ECX,0xae528c */
    {   /* 009c228c CALL 0x4042f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2291u);
        recomp_call(c, 0x4042f0u);
    }
    c->eip = 0x9c228cu; recomp_jump(c, 0x9c2291u); return;
}
__attribute__((noinline)) void fn_009c2291(X86 *RECOMP_CTX c) {
    {   /* 009c2291 PUSH 0x9e8a70 */
        uint32_t v_ = 0x9e8a70u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c2296 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9c229bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9c2296u; recomp_jump(c, 0x9c229bu); return;
}
__attribute__((noinline)) void fn_009c229b(X86 *RECOMP_CTX c) {
    {   /* 009c229b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c229c RET */
}
__attribute__((noinline)) void fn_009c22a0(X86 *RECOMP_CTX c) {
    {   /* 009c22a0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c22a2 PUSH 0xa318d0 */
        uint32_t v_ = 0xa318d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae522cu;  /* 009c22a7 MOV ECX,0xae522c */
    {   /* 009c22ac CALL 0x4042f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c22b1u);
        recomp_call(c, 0x4042f0u);
    }
    c->eip = 0x9c22acu; recomp_jump(c, 0x9c22b1u); return;
}
__attribute__((noinline)) void fn_009c22b1(X86 *RECOMP_CTX c) {
    {   /* 009c22b1 PUSH 0x9e8a80 */
        uint32_t v_ = 0x9e8a80u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c22b6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9c22bbu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9c22b6u; recomp_jump(c, 0x9c22bbu); return;
}
__attribute__((noinline)) void fn_009c22bb(X86 *RECOMP_CTX c) {
    {   /* 009c22bb POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c22bc RET */
}
__attribute__((noinline)) void fn_009c22c0(X86 *RECOMP_CTX c) {
    {   /* 009c22c0 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c22c5u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9c22c0u; recomp_jump(c, 0x9c22c5u); return;
}
__attribute__((noinline)) void fn_009c22c5(X86 *RECOMP_CTX c) {
    wr32(0xae52dcu, (uint32_t)(c->r[0]));  /* 009c22c5 MOV dword ptr [0xae52dc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c22ca RET */
}
__attribute__((noinline)) void fn_009c22d0(X86 *RECOMP_CTX c) {
    {   /* 009c22d0 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c22d5u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9c22d0u; recomp_jump(c, 0x9c22d5u); return;
}
__attribute__((noinline)) void fn_009c22d5(X86 *RECOMP_CTX c) {
    wr32(0xae52c0u, (uint32_t)(c->r[0]));  /* 009c22d5 MOV dword ptr [0xae52c0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c22da RET */
}
__attribute__((noinline)) void fn_009c22e0(X86 *RECOMP_CTX c) {
    {   /* 009c22e0 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c22e5u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9c22e0u; recomp_jump(c, 0x9c22e5u); return;
}
__attribute__((noinline)) void fn_009c22e5(X86 *RECOMP_CTX c) {
    wr32(0xae52d8u, (uint32_t)(c->r[0]));  /* 009c22e5 MOV dword ptr [0xae52d8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c22ea RET */
}
__attribute__((noinline)) void fn_009c22f0(X86 *RECOMP_CTX c) {
    {   /* 009c22f0 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c22f5u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9c22f0u; recomp_jump(c, 0x9c22f5u); return;
}
__attribute__((noinline)) void fn_009c22f5(X86 *RECOMP_CTX c) {
    wr32(0xae5300u, (uint32_t)(c->r[0]));  /* 009c22f5 MOV dword ptr [0xae5300],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c22fa RET */
}
__attribute__((noinline)) void fn_009c2300(X86 *RECOMP_CTX c) {
    {   /* 009c2300 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2305u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9c2300u; recomp_jump(c, 0x9c2305u); return;
}
__attribute__((noinline)) void fn_009c2305(X86 *RECOMP_CTX c) {
    wr32(0xae52e4u, (uint32_t)(c->r[0]));  /* 009c2305 MOV dword ptr [0xae52e4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c230a RET */
}
__attribute__((noinline)) void fn_009c2310(X86 *RECOMP_CTX c) {
    {   /* 009c2310 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2315u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9c2310u; recomp_jump(c, 0x9c2315u); return;
}
__attribute__((noinline)) void fn_009c2315(X86 *RECOMP_CTX c) {
    wr32(0xae52bcu, (uint32_t)(c->r[0]));  /* 009c2315 MOV dword ptr [0xae52bc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c231a RET */
}
__attribute__((noinline)) void fn_009c2320(X86 *RECOMP_CTX c) {
    {   /* 009c2320 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2325u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9c2320u; recomp_jump(c, 0x9c2325u); return;
}
__attribute__((noinline)) void fn_009c2325(X86 *RECOMP_CTX c) {
    wr32(0xae530cu, (uint32_t)(c->r[0]));  /* 009c2325 MOV dword ptr [0xae530c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c232a RET */
}
__attribute__((noinline)) void fn_009c2330(X86 *RECOMP_CTX c) {
    {   /* 009c2330 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2335u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9c2330u; recomp_jump(c, 0x9c2335u); return;
}
__attribute__((noinline)) void fn_009c2335(X86 *RECOMP_CTX c) {
    wr32(0xae52c8u, (uint32_t)(c->r[0]));  /* 009c2335 MOV dword ptr [0xae52c8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c233a RET */
}
__attribute__((noinline)) void fn_009c2340(X86 *RECOMP_CTX c) {
    {   /* 009c2340 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2345u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9c2340u; recomp_jump(c, 0x9c2345u); return;
}
__attribute__((noinline)) void fn_009c2345(X86 *RECOMP_CTX c) {
    wr32(0xae52d0u, (uint32_t)(c->r[0]));  /* 009c2345 MOV dword ptr [0xae52d0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c234a RET */
}
__attribute__((noinline)) void fn_009c2350(X86 *RECOMP_CTX c) {
    {   /* 009c2350 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2355u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9c2350u; recomp_jump(c, 0x9c2355u); return;
}
__attribute__((noinline)) void fn_009c2355(X86 *RECOMP_CTX c) {
    wr32(0xae5310u, (uint32_t)(c->r[0]));  /* 009c2355 MOV dword ptr [0xae5310],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c235a RET */
}
__attribute__((noinline)) void fn_009c2360(X86 *RECOMP_CTX c) {
    {   /* 009c2360 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2365u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9c2360u; recomp_jump(c, 0x9c2365u); return;
}
__attribute__((noinline)) void fn_009c2365(X86 *RECOMP_CTX c) {
    wr32(0xae52f8u, (uint32_t)(c->r[0]));  /* 009c2365 MOV dword ptr [0xae52f8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c236a RET */
}
__attribute__((noinline)) void fn_009c2370(X86 *RECOMP_CTX c) {
    {   /* 009c2370 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2375u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9c2370u; recomp_jump(c, 0x9c2375u); return;
}
__attribute__((noinline)) void fn_009c2375(X86 *RECOMP_CTX c) {
    wr32(0xae52ccu, (uint32_t)(c->r[0]));  /* 009c2375 MOV dword ptr [0xae52cc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c237a RET */
}
__attribute__((noinline)) void fn_009c2380(X86 *RECOMP_CTX c) {
    {   /* 009c2380 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2385u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9c2380u; recomp_jump(c, 0x9c2385u); return;
}
__attribute__((noinline)) void fn_009c2385(X86 *RECOMP_CTX c) {
    wr32(0xae5308u, (uint32_t)(c->r[0]));  /* 009c2385 MOV dword ptr [0xae5308],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c238a RET */
}
__attribute__((noinline)) void fn_009c2390(X86 *RECOMP_CTX c) {
    {   /* 009c2390 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2395u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9c2390u; recomp_jump(c, 0x9c2395u); return;
}
__attribute__((noinline)) void fn_009c2395(X86 *RECOMP_CTX c) {
    wr32(0xae52c4u, (uint32_t)(c->r[0]));  /* 009c2395 MOV dword ptr [0xae52c4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c239a RET */
}
__attribute__((noinline)) void fn_009c23a0(X86 *RECOMP_CTX c) {
    {   /* 009c23a0 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c23a5u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9c23a0u; recomp_jump(c, 0x9c23a5u); return;
}
__attribute__((noinline)) void fn_009c23a5(X86 *RECOMP_CTX c) {
    wr32(0xae52e0u, (uint32_t)(c->r[0]));  /* 009c23a5 MOV dword ptr [0xae52e0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c23aa RET */
}
__attribute__((noinline)) void fn_009c23b0(X86 *RECOMP_CTX c) {
    {   /* 009c23b0 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c23b5u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9c23b0u; recomp_jump(c, 0x9c23b5u); return;
}
__attribute__((noinline)) void fn_009c23b5(X86 *RECOMP_CTX c) {
    wr32(0xae52f0u, (uint32_t)(c->r[0]));  /* 009c23b5 MOV dword ptr [0xae52f0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c23ba RET */
}
__attribute__((noinline)) void fn_009c23c0(X86 *RECOMP_CTX c) {
    {   /* 009c23c0 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c23c5u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9c23c0u; recomp_jump(c, 0x9c23c5u); return;
}
__attribute__((noinline)) void fn_009c23c5(X86 *RECOMP_CTX c) {
    wr32(0xae52ecu, (uint32_t)(c->r[0]));  /* 009c23c5 MOV dword ptr [0xae52ec],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c23ca RET */
}
__attribute__((noinline)) void fn_009c23d0(X86 *RECOMP_CTX c) {
    {   /* 009c23d0 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c23d5u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9c23d0u; recomp_jump(c, 0x9c23d5u); return;
}
__attribute__((noinline)) void fn_009c23d5(X86 *RECOMP_CTX c) {
    wr32(0xae52f4u, (uint32_t)(c->r[0]));  /* 009c23d5 MOV dword ptr [0xae52f4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c23da RET */
}
__attribute__((noinline)) void fn_009c23e0(X86 *RECOMP_CTX c) {
    {   /* 009c23e0 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c23e5u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9c23e0u; recomp_jump(c, 0x9c23e5u); return;
}
__attribute__((noinline)) void fn_009c23e5(X86 *RECOMP_CTX c) {
    wr32(0xae52e8u, (uint32_t)(c->r[0]));  /* 009c23e5 MOV dword ptr [0xae52e8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c23ea RET */
}
__attribute__((noinline)) void fn_009c23f0(X86 *RECOMP_CTX c) {
    {   /* 009c23f0 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c23f5u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9c23f0u; recomp_jump(c, 0x9c23f5u); return;
}
__attribute__((noinline)) void fn_009c23f5(X86 *RECOMP_CTX c) {
    wr32(0xae52d4u, (uint32_t)(c->r[0]));  /* 009c23f5 MOV dword ptr [0xae52d4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c23fa RET */
}
__attribute__((noinline)) void fn_009c2400(X86 *RECOMP_CTX c) {
    {   /* 009c2400 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2405u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9c2400u; recomp_jump(c, 0x9c2405u); return;
}
__attribute__((noinline)) void fn_009c2405(X86 *RECOMP_CTX c) {
    wr32(0xae52fcu, (uint32_t)(c->r[0]));  /* 009c2405 MOV dword ptr [0xae52fc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c240a RET */
}
__attribute__((noinline)) void fn_009c2410(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae5304u;  /* 009c2410 MOV ECX,0xae5304 */
    c->eip = 0x9c2415u; recomp_jump(c, 0x6f0c20u); return;  /* 009c2415 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009c2420(X86 *RECOMP_CTX c) {
    {   /* 009c2420 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2425u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9c2420u; recomp_jump(c, 0x9c2425u); return;
}
__attribute__((noinline)) void fn_009c2425(X86 *RECOMP_CTX c) {
    wr32(0xae5334u, (uint32_t)(c->r[0]));  /* 009c2425 MOV dword ptr [0xae5334],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c242a RET */
}
__attribute__((noinline)) void fn_009c2430(X86 *RECOMP_CTX c) {
    {   /* 009c2430 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2435u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9c2430u; recomp_jump(c, 0x9c2435u); return;
}
__attribute__((noinline)) void fn_009c2435(X86 *RECOMP_CTX c) {
    wr32(0xae5318u, (uint32_t)(c->r[0]));  /* 009c2435 MOV dword ptr [0xae5318],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c243a RET */
}
__attribute__((noinline)) void fn_009c2440(X86 *RECOMP_CTX c) {
    {   /* 009c2440 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2445u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9c2440u; recomp_jump(c, 0x9c2445u); return;
}
__attribute__((noinline)) void fn_009c2445(X86 *RECOMP_CTX c) {
    wr32(0xae5330u, (uint32_t)(c->r[0]));  /* 009c2445 MOV dword ptr [0xae5330],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c244a RET */
}
__attribute__((noinline)) void fn_009c2450(X86 *RECOMP_CTX c) {
    {   /* 009c2450 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2455u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9c2450u; recomp_jump(c, 0x9c2455u); return;
}
__attribute__((noinline)) void fn_009c2455(X86 *RECOMP_CTX c) {
    wr32(0xae5358u, (uint32_t)(c->r[0]));  /* 009c2455 MOV dword ptr [0xae5358],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c245a RET */
}
__attribute__((noinline)) void fn_009c2460(X86 *RECOMP_CTX c) {
    {   /* 009c2460 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2465u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9c2460u; recomp_jump(c, 0x9c2465u); return;
}
__attribute__((noinline)) void fn_009c2465(X86 *RECOMP_CTX c) {
    wr32(0xae533cu, (uint32_t)(c->r[0]));  /* 009c2465 MOV dword ptr [0xae533c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c246a RET */
}
__attribute__((noinline)) void fn_009c2470(X86 *RECOMP_CTX c) {
    {   /* 009c2470 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2475u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9c2470u; recomp_jump(c, 0x9c2475u); return;
}
__attribute__((noinline)) void fn_009c2475(X86 *RECOMP_CTX c) {
    wr32(0xae5314u, (uint32_t)(c->r[0]));  /* 009c2475 MOV dword ptr [0xae5314],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c247a RET */
}
__attribute__((noinline)) void fn_009c2480(X86 *RECOMP_CTX c) {
    {   /* 009c2480 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2485u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9c2480u; recomp_jump(c, 0x9c2485u); return;
}
__attribute__((noinline)) void fn_009c2485(X86 *RECOMP_CTX c) {
    wr32(0xae5364u, (uint32_t)(c->r[0]));  /* 009c2485 MOV dword ptr [0xae5364],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c248a RET */
}
__attribute__((noinline)) void fn_009c2490(X86 *RECOMP_CTX c) {
    {   /* 009c2490 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2495u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9c2490u; recomp_jump(c, 0x9c2495u); return;
}
__attribute__((noinline)) void fn_009c2495(X86 *RECOMP_CTX c) {
    wr32(0xae5320u, (uint32_t)(c->r[0]));  /* 009c2495 MOV dword ptr [0xae5320],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c249a RET */
}
__attribute__((noinline)) void fn_009c24a0(X86 *RECOMP_CTX c) {
    {   /* 009c24a0 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c24a5u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9c24a0u; recomp_jump(c, 0x9c24a5u); return;
}
__attribute__((noinline)) void fn_009c24a5(X86 *RECOMP_CTX c) {
    wr32(0xae5328u, (uint32_t)(c->r[0]));  /* 009c24a5 MOV dword ptr [0xae5328],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c24aa RET */
}
__attribute__((noinline)) void fn_009c24b0(X86 *RECOMP_CTX c) {
    {   /* 009c24b0 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c24b5u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9c24b0u; recomp_jump(c, 0x9c24b5u); return;
}
__attribute__((noinline)) void fn_009c24b5(X86 *RECOMP_CTX c) {
    wr32(0xae5368u, (uint32_t)(c->r[0]));  /* 009c24b5 MOV dword ptr [0xae5368],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c24ba RET */
}
__attribute__((noinline)) void fn_009c24c0(X86 *RECOMP_CTX c) {
    {   /* 009c24c0 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c24c5u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9c24c0u; recomp_jump(c, 0x9c24c5u); return;
}
__attribute__((noinline)) void fn_009c24c5(X86 *RECOMP_CTX c) {
    wr32(0xae5350u, (uint32_t)(c->r[0]));  /* 009c24c5 MOV dword ptr [0xae5350],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c24ca RET */
}
__attribute__((noinline)) void fn_009c24d0(X86 *RECOMP_CTX c) {
    {   /* 009c24d0 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c24d5u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9c24d0u; recomp_jump(c, 0x9c24d5u); return;
}
__attribute__((noinline)) void fn_009c24d5(X86 *RECOMP_CTX c) {
    wr32(0xae5324u, (uint32_t)(c->r[0]));  /* 009c24d5 MOV dword ptr [0xae5324],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c24da RET */
}
__attribute__((noinline)) void fn_009c24e0(X86 *RECOMP_CTX c) {
    {   /* 009c24e0 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c24e5u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9c24e0u; recomp_jump(c, 0x9c24e5u); return;
}
__attribute__((noinline)) void fn_009c24e5(X86 *RECOMP_CTX c) {
    wr32(0xae5360u, (uint32_t)(c->r[0]));  /* 009c24e5 MOV dword ptr [0xae5360],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c24ea RET */
}
__attribute__((noinline)) void fn_009c24f0(X86 *RECOMP_CTX c) {
    {   /* 009c24f0 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c24f5u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9c24f0u; recomp_jump(c, 0x9c24f5u); return;
}
__attribute__((noinline)) void fn_009c24f5(X86 *RECOMP_CTX c) {
    wr32(0xae531cu, (uint32_t)(c->r[0]));  /* 009c24f5 MOV dword ptr [0xae531c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c24fa RET */
}
__attribute__((noinline)) void fn_009c2500(X86 *RECOMP_CTX c) {
    {   /* 009c2500 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2505u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9c2500u; recomp_jump(c, 0x9c2505u); return;
}
__attribute__((noinline)) void fn_009c2505(X86 *RECOMP_CTX c) {
    wr32(0xae5338u, (uint32_t)(c->r[0]));  /* 009c2505 MOV dword ptr [0xae5338],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c250a RET */
}
__attribute__((noinline)) void fn_009c2510(X86 *RECOMP_CTX c) {
    {   /* 009c2510 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2515u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9c2510u; recomp_jump(c, 0x9c2515u); return;
}
__attribute__((noinline)) void fn_009c2515(X86 *RECOMP_CTX c) {
    wr32(0xae5348u, (uint32_t)(c->r[0]));  /* 009c2515 MOV dword ptr [0xae5348],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c251a RET */
}
__attribute__((noinline)) void fn_009c2520(X86 *RECOMP_CTX c) {
    {   /* 009c2520 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2525u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9c2520u; recomp_jump(c, 0x9c2525u); return;
}
__attribute__((noinline)) void fn_009c2525(X86 *RECOMP_CTX c) {
    wr32(0xae5344u, (uint32_t)(c->r[0]));  /* 009c2525 MOV dword ptr [0xae5344],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c252a RET */
}
__attribute__((noinline)) void fn_009c2530(X86 *RECOMP_CTX c) {
    {   /* 009c2530 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2535u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9c2530u; recomp_jump(c, 0x9c2535u); return;
}
__attribute__((noinline)) void fn_009c2535(X86 *RECOMP_CTX c) {
    wr32(0xae534cu, (uint32_t)(c->r[0]));  /* 009c2535 MOV dword ptr [0xae534c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c253a RET */
}
__attribute__((noinline)) void fn_009c2540(X86 *RECOMP_CTX c) {
    {   /* 009c2540 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2545u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9c2540u; recomp_jump(c, 0x9c2545u); return;
}
__attribute__((noinline)) void fn_009c2545(X86 *RECOMP_CTX c) {
    wr32(0xae5340u, (uint32_t)(c->r[0]));  /* 009c2545 MOV dword ptr [0xae5340],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c254a RET */
}
__attribute__((noinline)) void fn_009c2550(X86 *RECOMP_CTX c) {
    {   /* 009c2550 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2555u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9c2550u; recomp_jump(c, 0x9c2555u); return;
}
__attribute__((noinline)) void fn_009c2555(X86 *RECOMP_CTX c) {
    wr32(0xae532cu, (uint32_t)(c->r[0]));  /* 009c2555 MOV dword ptr [0xae532c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c255a RET */
}
__attribute__((noinline)) void fn_009c2560(X86 *RECOMP_CTX c) {
    {   /* 009c2560 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2565u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9c2560u; recomp_jump(c, 0x9c2565u); return;
}
__attribute__((noinline)) void fn_009c2565(X86 *RECOMP_CTX c) {
    wr32(0xae5354u, (uint32_t)(c->r[0]));  /* 009c2565 MOV dword ptr [0xae5354],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c256a RET */
}
__attribute__((noinline)) void fn_009c2570(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae535cu;  /* 009c2570 MOV ECX,0xae535c */
    c->eip = 0x9c2575u; recomp_jump(c, 0x6f0c20u); return;  /* 009c2575 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009c2580(X86 *RECOMP_CTX c) {
    {   /* 009c2580 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2585u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9c2580u; recomp_jump(c, 0x9c2585u); return;
}
__attribute__((noinline)) void fn_009c2585(X86 *RECOMP_CTX c) {
    wr32(0xae5390u, (uint32_t)(c->r[0]));  /* 009c2585 MOV dword ptr [0xae5390],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c258a RET */
}
__attribute__((noinline)) void fn_009c2590(X86 *RECOMP_CTX c) {
    {   /* 009c2590 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2595u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9c2590u; recomp_jump(c, 0x9c2595u); return;
}
__attribute__((noinline)) void fn_009c2595(X86 *RECOMP_CTX c) {
    wr32(0xae5374u, (uint32_t)(c->r[0]));  /* 009c2595 MOV dword ptr [0xae5374],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c259a RET */
}
__attribute__((noinline)) void fn_009c25a0(X86 *RECOMP_CTX c) {
    {   /* 009c25a0 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c25a5u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9c25a0u; recomp_jump(c, 0x9c25a5u); return;
}
__attribute__((noinline)) void fn_009c25a5(X86 *RECOMP_CTX c) {
    wr32(0xae538cu, (uint32_t)(c->r[0]));  /* 009c25a5 MOV dword ptr [0xae538c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c25aa RET */
}
__attribute__((noinline)) void fn_009c25b0(X86 *RECOMP_CTX c) {
    {   /* 009c25b0 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c25b5u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9c25b0u; recomp_jump(c, 0x9c25b5u); return;
}
__attribute__((noinline)) void fn_009c25b5(X86 *RECOMP_CTX c) {
    wr32(0xae53b8u, (uint32_t)(c->r[0]));  /* 009c25b5 MOV dword ptr [0xae53b8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c25ba RET */
}
__attribute__((noinline)) void fn_009c25c0(X86 *RECOMP_CTX c) {
    {   /* 009c25c0 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c25c5u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9c25c0u; recomp_jump(c, 0x9c25c5u); return;
}
__attribute__((noinline)) void fn_009c25c5(X86 *RECOMP_CTX c) {
    wr32(0xae5398u, (uint32_t)(c->r[0]));  /* 009c25c5 MOV dword ptr [0xae5398],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c25ca RET */
}
__attribute__((noinline)) void fn_009c25d0(X86 *RECOMP_CTX c) {
    {   /* 009c25d0 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c25d5u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9c25d0u; recomp_jump(c, 0x9c25d5u); return;
}
__attribute__((noinline)) void fn_009c25d5(X86 *RECOMP_CTX c) {
    wr32(0xae5370u, (uint32_t)(c->r[0]));  /* 009c25d5 MOV dword ptr [0xae5370],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c25da RET */
}
__attribute__((noinline)) void fn_009c25e0(X86 *RECOMP_CTX c) {
    {   /* 009c25e0 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c25e5u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9c25e0u; recomp_jump(c, 0x9c25e5u); return;
}
__attribute__((noinline)) void fn_009c25e5(X86 *RECOMP_CTX c) {
    wr32(0xae53c4u, (uint32_t)(c->r[0]));  /* 009c25e5 MOV dword ptr [0xae53c4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c25ea RET */
}
__attribute__((noinline)) void fn_009c25f0(X86 *RECOMP_CTX c) {
    {   /* 009c25f0 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c25f5u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9c25f0u; recomp_jump(c, 0x9c25f5u); return;
}
__attribute__((noinline)) void fn_009c25f5(X86 *RECOMP_CTX c) {
    wr32(0xae537cu, (uint32_t)(c->r[0]));  /* 009c25f5 MOV dword ptr [0xae537c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c25fa RET */
}
__attribute__((noinline)) void fn_009c2600(X86 *RECOMP_CTX c) {
    {   /* 009c2600 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2605u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9c2600u; recomp_jump(c, 0x9c2605u); return;
}
__attribute__((noinline)) void fn_009c2605(X86 *RECOMP_CTX c) {
    wr32(0xae5384u, (uint32_t)(c->r[0]));  /* 009c2605 MOV dword ptr [0xae5384],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c260a RET */
}
__attribute__((noinline)) void fn_009c2610(X86 *RECOMP_CTX c) {
    {   /* 009c2610 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2615u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9c2610u; recomp_jump(c, 0x9c2615u); return;
}
__attribute__((noinline)) void fn_009c2615(X86 *RECOMP_CTX c) {
    wr32(0xae53c8u, (uint32_t)(c->r[0]));  /* 009c2615 MOV dword ptr [0xae53c8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c261a RET */
}
__attribute__((noinline)) void fn_009c2620(X86 *RECOMP_CTX c) {
    {   /* 009c2620 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2625u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9c2620u; recomp_jump(c, 0x9c2625u); return;
}
__attribute__((noinline)) void fn_009c2625(X86 *RECOMP_CTX c) {
    wr32(0xae53b0u, (uint32_t)(c->r[0]));  /* 009c2625 MOV dword ptr [0xae53b0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c262a RET */
}
__attribute__((noinline)) void fn_009c2630(X86 *RECOMP_CTX c) {
    {   /* 009c2630 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2635u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9c2630u; recomp_jump(c, 0x9c2635u); return;
}
__attribute__((noinline)) void fn_009c2635(X86 *RECOMP_CTX c) {
    wr32(0xae5380u, (uint32_t)(c->r[0]));  /* 009c2635 MOV dword ptr [0xae5380],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c263a RET */
}
__attribute__((noinline)) void fn_009c2640(X86 *RECOMP_CTX c) {
    {   /* 009c2640 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2645u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9c2640u; recomp_jump(c, 0x9c2645u); return;
}
__attribute__((noinline)) void fn_009c2645(X86 *RECOMP_CTX c) {
    wr32(0xae53c0u, (uint32_t)(c->r[0]));  /* 009c2645 MOV dword ptr [0xae53c0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c264a RET */
}
__attribute__((noinline)) void fn_009c2650(X86 *RECOMP_CTX c) {
    {   /* 009c2650 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2655u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9c2650u; recomp_jump(c, 0x9c2655u); return;
}
__attribute__((noinline)) void fn_009c2655(X86 *RECOMP_CTX c) {
    wr32(0xae5378u, (uint32_t)(c->r[0]));  /* 009c2655 MOV dword ptr [0xae5378],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c265a RET */
}
__attribute__((noinline)) void fn_009c2660(X86 *RECOMP_CTX c) {
    {   /* 009c2660 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2665u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9c2660u; recomp_jump(c, 0x9c2665u); return;
}
__attribute__((noinline)) void fn_009c2665(X86 *RECOMP_CTX c) {
    wr32(0xae5394u, (uint32_t)(c->r[0]));  /* 009c2665 MOV dword ptr [0xae5394],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c266a RET */
}
__attribute__((noinline)) void fn_009c2670(X86 *RECOMP_CTX c) {
    {   /* 009c2670 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2675u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9c2670u; recomp_jump(c, 0x9c2675u); return;
}
__attribute__((noinline)) void fn_009c2675(X86 *RECOMP_CTX c) {
    wr32(0xae53a4u, (uint32_t)(c->r[0]));  /* 009c2675 MOV dword ptr [0xae53a4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c267a RET */
}
__attribute__((noinline)) void fn_009c2680(X86 *RECOMP_CTX c) {
    {   /* 009c2680 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2685u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9c2680u; recomp_jump(c, 0x9c2685u); return;
}
__attribute__((noinline)) void fn_009c2685(X86 *RECOMP_CTX c) {
    wr32(0xae53a0u, (uint32_t)(c->r[0]));  /* 009c2685 MOV dword ptr [0xae53a0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c268a RET */
}
__attribute__((noinline)) void fn_009c2690(X86 *RECOMP_CTX c) {
    {   /* 009c2690 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2695u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9c2690u; recomp_jump(c, 0x9c2695u); return;
}
__attribute__((noinline)) void fn_009c2695(X86 *RECOMP_CTX c) {
    wr32(0xae53acu, (uint32_t)(c->r[0]));  /* 009c2695 MOV dword ptr [0xae53ac],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c269a RET */
}
__attribute__((noinline)) void fn_009c26a0(X86 *RECOMP_CTX c) {
    {   /* 009c26a0 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c26a5u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9c26a0u; recomp_jump(c, 0x9c26a5u); return;
}
__attribute__((noinline)) void fn_009c26a5(X86 *RECOMP_CTX c) {
    wr32(0xae539cu, (uint32_t)(c->r[0]));  /* 009c26a5 MOV dword ptr [0xae539c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c26aa RET */
}
__attribute__((noinline)) void fn_009c26b0(X86 *RECOMP_CTX c) {
    {   /* 009c26b0 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c26b5u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9c26b0u; recomp_jump(c, 0x9c26b5u); return;
}
__attribute__((noinline)) void fn_009c26b5(X86 *RECOMP_CTX c) {
    wr32(0xae5388u, (uint32_t)(c->r[0]));  /* 009c26b5 MOV dword ptr [0xae5388],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c26ba RET */
}
__attribute__((noinline)) void fn_009c26c0(X86 *RECOMP_CTX c) {
    {   /* 009c26c0 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c26c5u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9c26c0u; recomp_jump(c, 0x9c26c5u); return;
}
__attribute__((noinline)) void fn_009c26c5(X86 *RECOMP_CTX c) {
    wr32(0xae53b4u, (uint32_t)(c->r[0]));  /* 009c26c5 MOV dword ptr [0xae53b4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c26ca RET */
}
__attribute__((noinline)) void fn_009c26d0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae53bcu;  /* 009c26d0 MOV ECX,0xae53bc */
    c->eip = 0x9c26d5u; recomp_jump(c, 0x6f0c20u); return;  /* 009c26d5 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009c26e0(X86 *RECOMP_CTX c) {
    {   /* 009c26e0 PUSH 0x9e8a90 */
        uint32_t v_ = 0x9e8a90u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c26e5 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9c26eau);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9c26e5u; recomp_jump(c, 0x9c26eau); return;
}
__attribute__((noinline)) void fn_009c26ea(X86 *RECOMP_CTX c) {
    {   /* 009c26ea POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c26eb RET */
}
__attribute__((noinline)) void fn_009c26f0(X86 *RECOMP_CTX c) {
    {   /* 009c26f0 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c26f5u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9c26f0u; recomp_jump(c, 0x9c26f5u); return;
}
__attribute__((noinline)) void fn_009c26f5(X86 *RECOMP_CTX c) {
    wr32(0xae53ecu, (uint32_t)(c->r[0]));  /* 009c26f5 MOV dword ptr [0xae53ec],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c26fa RET */
}
__attribute__((noinline)) void fn_009c2700(X86 *RECOMP_CTX c) {
    {   /* 009c2700 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2705u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9c2700u; recomp_jump(c, 0x9c2705u); return;
}
__attribute__((noinline)) void fn_009c2705(X86 *RECOMP_CTX c) {
    wr32(0xae53d0u, (uint32_t)(c->r[0]));  /* 009c2705 MOV dword ptr [0xae53d0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c270a RET */
}
__attribute__((noinline)) void fn_009c2710(X86 *RECOMP_CTX c) {
    {   /* 009c2710 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2715u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9c2710u; recomp_jump(c, 0x9c2715u); return;
}
__attribute__((noinline)) void fn_009c2715(X86 *RECOMP_CTX c) {
    wr32(0xae53e8u, (uint32_t)(c->r[0]));  /* 009c2715 MOV dword ptr [0xae53e8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c271a RET */
}
__attribute__((noinline)) void fn_009c2720(X86 *RECOMP_CTX c) {
    {   /* 009c2720 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2725u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9c2720u; recomp_jump(c, 0x9c2725u); return;
}
__attribute__((noinline)) void fn_009c2725(X86 *RECOMP_CTX c) {
    wr32(0xae5410u, (uint32_t)(c->r[0]));  /* 009c2725 MOV dword ptr [0xae5410],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c272a RET */
}
__attribute__((noinline)) void fn_009c2730(X86 *RECOMP_CTX c) {
    {   /* 009c2730 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2735u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9c2730u; recomp_jump(c, 0x9c2735u); return;
}
__attribute__((noinline)) void fn_009c2735(X86 *RECOMP_CTX c) {
    wr32(0xae53f4u, (uint32_t)(c->r[0]));  /* 009c2735 MOV dword ptr [0xae53f4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c273a RET */
}
__attribute__((noinline)) void fn_009c2740(X86 *RECOMP_CTX c) {
    {   /* 009c2740 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2745u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9c2740u; recomp_jump(c, 0x9c2745u); return;
}
__attribute__((noinline)) void fn_009c2745(X86 *RECOMP_CTX c) {
    wr32(0xae53ccu, (uint32_t)(c->r[0]));  /* 009c2745 MOV dword ptr [0xae53cc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c274a RET */
}
__attribute__((noinline)) void fn_009c2750(X86 *RECOMP_CTX c) {
    {   /* 009c2750 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2755u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9c2750u; recomp_jump(c, 0x9c2755u); return;
}
__attribute__((noinline)) void fn_009c2755(X86 *RECOMP_CTX c) {
    wr32(0xae541cu, (uint32_t)(c->r[0]));  /* 009c2755 MOV dword ptr [0xae541c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c275a RET */
}
__attribute__((noinline)) void fn_009c2760(X86 *RECOMP_CTX c) {
    {   /* 009c2760 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2765u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9c2760u; recomp_jump(c, 0x9c2765u); return;
}
__attribute__((noinline)) void fn_009c2765(X86 *RECOMP_CTX c) {
    wr32(0xae53d8u, (uint32_t)(c->r[0]));  /* 009c2765 MOV dword ptr [0xae53d8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c276a RET */
}
__attribute__((noinline)) void fn_009c2770(X86 *RECOMP_CTX c) {
    {   /* 009c2770 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2775u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9c2770u; recomp_jump(c, 0x9c2775u); return;
}
__attribute__((noinline)) void fn_009c2775(X86 *RECOMP_CTX c) {
    wr32(0xae53e0u, (uint32_t)(c->r[0]));  /* 009c2775 MOV dword ptr [0xae53e0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c277a RET */
}
__attribute__((noinline)) void fn_009c2780(X86 *RECOMP_CTX c) {
    {   /* 009c2780 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2785u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9c2780u; recomp_jump(c, 0x9c2785u); return;
}
__attribute__((noinline)) void fn_009c2785(X86 *RECOMP_CTX c) {
    wr32(0xae5420u, (uint32_t)(c->r[0]));  /* 009c2785 MOV dword ptr [0xae5420],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c278a RET */
}
__attribute__((noinline)) void fn_009c2790(X86 *RECOMP_CTX c) {
    {   /* 009c2790 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2795u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9c2790u; recomp_jump(c, 0x9c2795u); return;
}
__attribute__((noinline)) void fn_009c2795(X86 *RECOMP_CTX c) {
    wr32(0xae5408u, (uint32_t)(c->r[0]));  /* 009c2795 MOV dword ptr [0xae5408],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c279a RET */
}
__attribute__((noinline)) void fn_009c27a0(X86 *RECOMP_CTX c) {
    {   /* 009c27a0 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c27a5u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9c27a0u; recomp_jump(c, 0x9c27a5u); return;
}
__attribute__((noinline)) void fn_009c27a5(X86 *RECOMP_CTX c) {
    wr32(0xae53dcu, (uint32_t)(c->r[0]));  /* 009c27a5 MOV dword ptr [0xae53dc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c27aa RET */
}
__attribute__((noinline)) void fn_009c27b0(X86 *RECOMP_CTX c) {
    {   /* 009c27b0 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c27b5u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9c27b0u; recomp_jump(c, 0x9c27b5u); return;
}
__attribute__((noinline)) void fn_009c27b5(X86 *RECOMP_CTX c) {
    wr32(0xae5418u, (uint32_t)(c->r[0]));  /* 009c27b5 MOV dword ptr [0xae5418],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c27ba RET */
}
__attribute__((noinline)) void fn_009c27c0(X86 *RECOMP_CTX c) {
    {   /* 009c27c0 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c27c5u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9c27c0u; recomp_jump(c, 0x9c27c5u); return;
}
__attribute__((noinline)) void fn_009c27c5(X86 *RECOMP_CTX c) {
    wr32(0xae53d4u, (uint32_t)(c->r[0]));  /* 009c27c5 MOV dword ptr [0xae53d4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c27ca RET */
}
__attribute__((noinline)) void fn_009c27d0(X86 *RECOMP_CTX c) {
    {   /* 009c27d0 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c27d5u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9c27d0u; recomp_jump(c, 0x9c27d5u); return;
}
__attribute__((noinline)) void fn_009c27d5(X86 *RECOMP_CTX c) {
    wr32(0xae53f0u, (uint32_t)(c->r[0]));  /* 009c27d5 MOV dword ptr [0xae53f0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c27da RET */
}
__attribute__((noinline)) void fn_009c27e0(X86 *RECOMP_CTX c) {
    {   /* 009c27e0 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c27e5u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9c27e0u; recomp_jump(c, 0x9c27e5u); return;
}
__attribute__((noinline)) void fn_009c27e5(X86 *RECOMP_CTX c) {
    wr32(0xae5400u, (uint32_t)(c->r[0]));  /* 009c27e5 MOV dword ptr [0xae5400],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c27ea RET */
}
__attribute__((noinline)) void fn_009c27f0(X86 *RECOMP_CTX c) {
    {   /* 009c27f0 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c27f5u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9c27f0u; recomp_jump(c, 0x9c27f5u); return;
}
__attribute__((noinline)) void fn_009c27f5(X86 *RECOMP_CTX c) {
    wr32(0xae53fcu, (uint32_t)(c->r[0]));  /* 009c27f5 MOV dword ptr [0xae53fc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c27fa RET */
}
__attribute__((noinline)) void fn_009c2800(X86 *RECOMP_CTX c) {
    {   /* 009c2800 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2805u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9c2800u; recomp_jump(c, 0x9c2805u); return;
}
__attribute__((noinline)) void fn_009c2805(X86 *RECOMP_CTX c) {
    wr32(0xae5404u, (uint32_t)(c->r[0]));  /* 009c2805 MOV dword ptr [0xae5404],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c280a RET */
}
__attribute__((noinline)) void fn_009c2810(X86 *RECOMP_CTX c) {
    {   /* 009c2810 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2815u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9c2810u; recomp_jump(c, 0x9c2815u); return;
}
__attribute__((noinline)) void fn_009c2815(X86 *RECOMP_CTX c) {
    wr32(0xae53f8u, (uint32_t)(c->r[0]));  /* 009c2815 MOV dword ptr [0xae53f8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c281a RET */
}
__attribute__((noinline)) void fn_009c2820(X86 *RECOMP_CTX c) {
    {   /* 009c2820 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2825u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9c2820u; recomp_jump(c, 0x9c2825u); return;
}
__attribute__((noinline)) void fn_009c2825(X86 *RECOMP_CTX c) {
    wr32(0xae53e4u, (uint32_t)(c->r[0]));  /* 009c2825 MOV dword ptr [0xae53e4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c282a RET */
}
__attribute__((noinline)) void fn_009c2830(X86 *RECOMP_CTX c) {
    {   /* 009c2830 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2835u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9c2830u; recomp_jump(c, 0x9c2835u); return;
}
__attribute__((noinline)) void fn_009c2835(X86 *RECOMP_CTX c) {
    wr32(0xae540cu, (uint32_t)(c->r[0]));  /* 009c2835 MOV dword ptr [0xae540c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c283a RET */
}
__attribute__((noinline)) void fn_009c2840(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae5414u;  /* 009c2840 MOV ECX,0xae5414 */
    c->eip = 0x9c2845u; recomp_jump(c, 0x6f0c20u); return;  /* 009c2845 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009c2850(X86 *RECOMP_CTX c) {
    {   /* 009c2850 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2855u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9c2850u; recomp_jump(c, 0x9c2855u); return;
}
__attribute__((noinline)) void fn_009c2855(X86 *RECOMP_CTX c) {
    wr32(0xae5448u, (uint32_t)(c->r[0]));  /* 009c2855 MOV dword ptr [0xae5448],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c285a RET */
}
__attribute__((noinline)) void fn_009c2860(X86 *RECOMP_CTX c) {
    {   /* 009c2860 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2865u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9c2860u; recomp_jump(c, 0x9c2865u); return;
}
__attribute__((noinline)) void fn_009c2865(X86 *RECOMP_CTX c) {
    wr32(0xae542cu, (uint32_t)(c->r[0]));  /* 009c2865 MOV dword ptr [0xae542c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c286a RET */
}
__attribute__((noinline)) void fn_009c2870(X86 *RECOMP_CTX c) {
    {   /* 009c2870 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2875u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9c2870u; recomp_jump(c, 0x9c2875u); return;
}
__attribute__((noinline)) void fn_009c2875(X86 *RECOMP_CTX c) {
    wr32(0xae5444u, (uint32_t)(c->r[0]));  /* 009c2875 MOV dword ptr [0xae5444],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c287a RET */
}
__attribute__((noinline)) void fn_009c2880(X86 *RECOMP_CTX c) {
    {   /* 009c2880 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2885u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9c2880u; recomp_jump(c, 0x9c2885u); return;
}
__attribute__((noinline)) void fn_009c2885(X86 *RECOMP_CTX c) {
    wr32(0xae546cu, (uint32_t)(c->r[0]));  /* 009c2885 MOV dword ptr [0xae546c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c288a RET */
}
__attribute__((noinline)) void fn_009c2890(X86 *RECOMP_CTX c) {
    {   /* 009c2890 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2895u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9c2890u; recomp_jump(c, 0x9c2895u); return;
}
__attribute__((noinline)) void fn_009c2895(X86 *RECOMP_CTX c) {
    wr32(0xae5450u, (uint32_t)(c->r[0]));  /* 009c2895 MOV dword ptr [0xae5450],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c289a RET */
}
__attribute__((noinline)) void fn_009c28a0(X86 *RECOMP_CTX c) {
    {   /* 009c28a0 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c28a5u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9c28a0u; recomp_jump(c, 0x9c28a5u); return;
}
__attribute__((noinline)) void fn_009c28a5(X86 *RECOMP_CTX c) {
    wr32(0xae5428u, (uint32_t)(c->r[0]));  /* 009c28a5 MOV dword ptr [0xae5428],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c28aa RET */
}
__attribute__((noinline)) void fn_009c28b0(X86 *RECOMP_CTX c) {
    {   /* 009c28b0 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c28b5u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9c28b0u; recomp_jump(c, 0x9c28b5u); return;
}
__attribute__((noinline)) void fn_009c28b5(X86 *RECOMP_CTX c) {
    wr32(0xae5478u, (uint32_t)(c->r[0]));  /* 009c28b5 MOV dword ptr [0xae5478],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c28ba RET */
}
__attribute__((noinline)) void fn_009c28c0(X86 *RECOMP_CTX c) {
    {   /* 009c28c0 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c28c5u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9c28c0u; recomp_jump(c, 0x9c28c5u); return;
}
__attribute__((noinline)) void fn_009c28c5(X86 *RECOMP_CTX c) {
    wr32(0xae5434u, (uint32_t)(c->r[0]));  /* 009c28c5 MOV dword ptr [0xae5434],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c28ca RET */
}
__attribute__((noinline)) void fn_009c28d0(X86 *RECOMP_CTX c) {
    {   /* 009c28d0 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c28d5u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9c28d0u; recomp_jump(c, 0x9c28d5u); return;
}
__attribute__((noinline)) void fn_009c28d5(X86 *RECOMP_CTX c) {
    wr32(0xae543cu, (uint32_t)(c->r[0]));  /* 009c28d5 MOV dword ptr [0xae543c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c28da RET */
}
__attribute__((noinline)) void fn_009c28e0(X86 *RECOMP_CTX c) {
    {   /* 009c28e0 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c28e5u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9c28e0u; recomp_jump(c, 0x9c28e5u); return;
}
__attribute__((noinline)) void fn_009c28e5(X86 *RECOMP_CTX c) {
    wr32(0xae547cu, (uint32_t)(c->r[0]));  /* 009c28e5 MOV dword ptr [0xae547c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c28ea RET */
}
__attribute__((noinline)) void fn_009c28f0(X86 *RECOMP_CTX c) {
    {   /* 009c28f0 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c28f5u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9c28f0u; recomp_jump(c, 0x9c28f5u); return;
}
__attribute__((noinline)) void fn_009c28f5(X86 *RECOMP_CTX c) {
    wr32(0xae5464u, (uint32_t)(c->r[0]));  /* 009c28f5 MOV dword ptr [0xae5464],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c28fa RET */
}
__attribute__((noinline)) void fn_009c2900(X86 *RECOMP_CTX c) {
    {   /* 009c2900 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2905u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9c2900u; recomp_jump(c, 0x9c2905u); return;
}
__attribute__((noinline)) void fn_009c2905(X86 *RECOMP_CTX c) {
    wr32(0xae5438u, (uint32_t)(c->r[0]));  /* 009c2905 MOV dword ptr [0xae5438],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c290a RET */
}
__attribute__((noinline)) void fn_009c2910(X86 *RECOMP_CTX c) {
    {   /* 009c2910 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2915u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9c2910u; recomp_jump(c, 0x9c2915u); return;
}
__attribute__((noinline)) void fn_009c2915(X86 *RECOMP_CTX c) {
    wr32(0xae5474u, (uint32_t)(c->r[0]));  /* 009c2915 MOV dword ptr [0xae5474],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c291a RET */
}
__attribute__((noinline)) void fn_009c2920(X86 *RECOMP_CTX c) {
    {   /* 009c2920 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2925u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9c2920u; recomp_jump(c, 0x9c2925u); return;
}
__attribute__((noinline)) void fn_009c2925(X86 *RECOMP_CTX c) {
    wr32(0xae5430u, (uint32_t)(c->r[0]));  /* 009c2925 MOV dword ptr [0xae5430],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c292a RET */
}
__attribute__((noinline)) void fn_009c2930(X86 *RECOMP_CTX c) {
    {   /* 009c2930 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2935u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9c2930u; recomp_jump(c, 0x9c2935u); return;
}
__attribute__((noinline)) void fn_009c2935(X86 *RECOMP_CTX c) {
    wr32(0xae544cu, (uint32_t)(c->r[0]));  /* 009c2935 MOV dword ptr [0xae544c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c293a RET */
}
__attribute__((noinline)) void fn_009c2940(X86 *RECOMP_CTX c) {
    {   /* 009c2940 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2945u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9c2940u; recomp_jump(c, 0x9c2945u); return;
}
__attribute__((noinline)) void fn_009c2945(X86 *RECOMP_CTX c) {
    wr32(0xae545cu, (uint32_t)(c->r[0]));  /* 009c2945 MOV dword ptr [0xae545c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c294a RET */
}
__attribute__((noinline)) void fn_009c2950(X86 *RECOMP_CTX c) {
    {   /* 009c2950 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2955u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9c2950u; recomp_jump(c, 0x9c2955u); return;
}
__attribute__((noinline)) void fn_009c2955(X86 *RECOMP_CTX c) {
    wr32(0xae5458u, (uint32_t)(c->r[0]));  /* 009c2955 MOV dword ptr [0xae5458],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c295a RET */
}
__attribute__((noinline)) void fn_009c2960(X86 *RECOMP_CTX c) {
    {   /* 009c2960 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2965u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9c2960u; recomp_jump(c, 0x9c2965u); return;
}
__attribute__((noinline)) void fn_009c2965(X86 *RECOMP_CTX c) {
    wr32(0xae5460u, (uint32_t)(c->r[0]));  /* 009c2965 MOV dword ptr [0xae5460],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c296a RET */
}
__attribute__((noinline)) void fn_009c2970(X86 *RECOMP_CTX c) {
    {   /* 009c2970 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2975u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9c2970u; recomp_jump(c, 0x9c2975u); return;
}
__attribute__((noinline)) void fn_009c2975(X86 *RECOMP_CTX c) {
    wr32(0xae5454u, (uint32_t)(c->r[0]));  /* 009c2975 MOV dword ptr [0xae5454],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c297a RET */
}
__attribute__((noinline)) void fn_009c2980(X86 *RECOMP_CTX c) {
    {   /* 009c2980 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2985u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9c2980u; recomp_jump(c, 0x9c2985u); return;
}
__attribute__((noinline)) void fn_009c2985(X86 *RECOMP_CTX c) {
    wr32(0xae5440u, (uint32_t)(c->r[0]));  /* 009c2985 MOV dword ptr [0xae5440],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c298a RET */
}
__attribute__((noinline)) void fn_009c2990(X86 *RECOMP_CTX c) {
    {   /* 009c2990 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2995u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9c2990u; recomp_jump(c, 0x9c2995u); return;
}
__attribute__((noinline)) void fn_009c2995(X86 *RECOMP_CTX c) {
    wr32(0xae5468u, (uint32_t)(c->r[0]));  /* 009c2995 MOV dword ptr [0xae5468],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c299a RET */
}
__attribute__((noinline)) void fn_009c29a0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae5470u;  /* 009c29a0 MOV ECX,0xae5470 */
    c->eip = 0x9c29a5u; recomp_jump(c, 0x6f0c20u); return;  /* 009c29a5 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009c29b0(X86 *RECOMP_CTX c) {
    {   /* 009c29b0 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c29b5u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9c29b0u; recomp_jump(c, 0x9c29b5u); return;
}
__attribute__((noinline)) void fn_009c29b5(X86 *RECOMP_CTX c) {
    wr32(0xae54a0u, (uint32_t)(c->r[0]));  /* 009c29b5 MOV dword ptr [0xae54a0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c29ba RET */
}
__attribute__((noinline)) void fn_009c29c0(X86 *RECOMP_CTX c) {
    {   /* 009c29c0 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c29c5u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9c29c0u; recomp_jump(c, 0x9c29c5u); return;
}
__attribute__((noinline)) void fn_009c29c5(X86 *RECOMP_CTX c) {
    wr32(0xae5484u, (uint32_t)(c->r[0]));  /* 009c29c5 MOV dword ptr [0xae5484],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c29ca RET */
}
__attribute__((noinline)) void fn_009c29d0(X86 *RECOMP_CTX c) {
    {   /* 009c29d0 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c29d5u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9c29d0u; recomp_jump(c, 0x9c29d5u); return;
}
__attribute__((noinline)) void fn_009c29d5(X86 *RECOMP_CTX c) {
    wr32(0xae549cu, (uint32_t)(c->r[0]));  /* 009c29d5 MOV dword ptr [0xae549c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c29da RET */
}
__attribute__((noinline)) void fn_009c29e0(X86 *RECOMP_CTX c) {
    {   /* 009c29e0 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c29e5u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9c29e0u; recomp_jump(c, 0x9c29e5u); return;
}
__attribute__((noinline)) void fn_009c29e5(X86 *RECOMP_CTX c) {
    wr32(0xae54d4u, (uint32_t)(c->r[0]));  /* 009c29e5 MOV dword ptr [0xae54d4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c29ea RET */
}
__attribute__((noinline)) void fn_009c29f0(X86 *RECOMP_CTX c) {
    {   /* 009c29f0 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c29f5u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9c29f0u; recomp_jump(c, 0x9c29f5u); return;
}
__attribute__((noinline)) void fn_009c29f5(X86 *RECOMP_CTX c) {
    wr32(0xae54a8u, (uint32_t)(c->r[0]));  /* 009c29f5 MOV dword ptr [0xae54a8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c29fa RET */
}
__attribute__((noinline)) void fn_009c2a00(X86 *RECOMP_CTX c) {
    {   /* 009c2a00 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2a05u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9c2a00u; recomp_jump(c, 0x9c2a05u); return;
}
__attribute__((noinline)) void fn_009c2a05(X86 *RECOMP_CTX c) {
    wr32(0xae5480u, (uint32_t)(c->r[0]));  /* 009c2a05 MOV dword ptr [0xae5480],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c2a0a RET */
}
__attribute__((noinline)) void fn_009c2a10(X86 *RECOMP_CTX c) {
    {   /* 009c2a10 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2a15u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9c2a10u; recomp_jump(c, 0x9c2a15u); return;
}
__attribute__((noinline)) void fn_009c2a15(X86 *RECOMP_CTX c) {
    wr32(0xae54e0u, (uint32_t)(c->r[0]));  /* 009c2a15 MOV dword ptr [0xae54e0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c2a1a RET */
}
__attribute__((noinline)) void fn_009c2a20(X86 *RECOMP_CTX c) {
    {   /* 009c2a20 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2a25u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9c2a20u; recomp_jump(c, 0x9c2a25u); return;
}
__attribute__((noinline)) void fn_009c2a25(X86 *RECOMP_CTX c) {
    wr32(0xae548cu, (uint32_t)(c->r[0]));  /* 009c2a25 MOV dword ptr [0xae548c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c2a2a RET */
}
__attribute__((noinline)) void fn_009c2a30(X86 *RECOMP_CTX c) {
    {   /* 009c2a30 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2a35u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9c2a30u; recomp_jump(c, 0x9c2a35u); return;
}
__attribute__((noinline)) void fn_009c2a35(X86 *RECOMP_CTX c) {
    wr32(0xae5494u, (uint32_t)(c->r[0]));  /* 009c2a35 MOV dword ptr [0xae5494],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c2a3a RET */
}
__attribute__((noinline)) void fn_009c2a40(X86 *RECOMP_CTX c) {
    {   /* 009c2a40 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2a45u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9c2a40u; recomp_jump(c, 0x9c2a45u); return;
}
__attribute__((noinline)) void fn_009c2a45(X86 *RECOMP_CTX c) {
    wr32(0xae54e4u, (uint32_t)(c->r[0]));  /* 009c2a45 MOV dword ptr [0xae54e4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c2a4a RET */
}
__attribute__((noinline)) void fn_009c2a50(X86 *RECOMP_CTX c) {
    {   /* 009c2a50 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2a55u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9c2a50u; recomp_jump(c, 0x9c2a55u); return;
}
__attribute__((noinline)) void fn_009c2a55(X86 *RECOMP_CTX c) {
    wr32(0xae54ccu, (uint32_t)(c->r[0]));  /* 009c2a55 MOV dword ptr [0xae54cc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c2a5a RET */
}
__attribute__((noinline)) void fn_009c2a60(X86 *RECOMP_CTX c) {
    {   /* 009c2a60 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2a65u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9c2a60u; recomp_jump(c, 0x9c2a65u); return;
}
__attribute__((noinline)) void fn_009c2a65(X86 *RECOMP_CTX c) {
    wr32(0xae5490u, (uint32_t)(c->r[0]));  /* 009c2a65 MOV dword ptr [0xae5490],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c2a6a RET */
}
__attribute__((noinline)) void fn_009c2a70(X86 *RECOMP_CTX c) {
    {   /* 009c2a70 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2a75u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9c2a70u; recomp_jump(c, 0x9c2a75u); return;
}
__attribute__((noinline)) void fn_009c2a75(X86 *RECOMP_CTX c) {
    wr32(0xae54dcu, (uint32_t)(c->r[0]));  /* 009c2a75 MOV dword ptr [0xae54dc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c2a7a RET */
}
__attribute__((noinline)) void fn_009c2a80(X86 *RECOMP_CTX c) {
    {   /* 009c2a80 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2a85u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9c2a80u; recomp_jump(c, 0x9c2a85u); return;
}
__attribute__((noinline)) void fn_009c2a85(X86 *RECOMP_CTX c) {
    wr32(0xae5488u, (uint32_t)(c->r[0]));  /* 009c2a85 MOV dword ptr [0xae5488],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c2a8a RET */
}
__attribute__((noinline)) void fn_009c2a90(X86 *RECOMP_CTX c) {
    {   /* 009c2a90 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2a95u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9c2a90u; recomp_jump(c, 0x9c2a95u); return;
}
__attribute__((noinline)) void fn_009c2a95(X86 *RECOMP_CTX c) {
    wr32(0xae54a4u, (uint32_t)(c->r[0]));  /* 009c2a95 MOV dword ptr [0xae54a4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c2a9a RET */
}
__attribute__((noinline)) void fn_009c2aa0(X86 *RECOMP_CTX c) {
    {   /* 009c2aa0 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2aa5u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9c2aa0u; recomp_jump(c, 0x9c2aa5u); return;
}
__attribute__((noinline)) void fn_009c2aa5(X86 *RECOMP_CTX c) {
    wr32(0xae54b4u, (uint32_t)(c->r[0]));  /* 009c2aa5 MOV dword ptr [0xae54b4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c2aaa RET */
}
__attribute__((noinline)) void fn_009c2ab0(X86 *RECOMP_CTX c) {
    {   /* 009c2ab0 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2ab5u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9c2ab0u; recomp_jump(c, 0x9c2ab5u); return;
}
__attribute__((noinline)) void fn_009c2ab5(X86 *RECOMP_CTX c) {
    wr32(0xae54b0u, (uint32_t)(c->r[0]));  /* 009c2ab5 MOV dword ptr [0xae54b0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c2aba RET */
}
__attribute__((noinline)) void fn_009c2ac0(X86 *RECOMP_CTX c) {
    {   /* 009c2ac0 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2ac5u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9c2ac0u; recomp_jump(c, 0x9c2ac5u); return;
}
__attribute__((noinline)) void fn_009c2ac5(X86 *RECOMP_CTX c) {
    wr32(0xae54c8u, (uint32_t)(c->r[0]));  /* 009c2ac5 MOV dword ptr [0xae54c8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c2aca RET */
}
__attribute__((noinline)) void fn_009c2ad0(X86 *RECOMP_CTX c) {
    {   /* 009c2ad0 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2ad5u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9c2ad0u; recomp_jump(c, 0x9c2ad5u); return;
}
__attribute__((noinline)) void fn_009c2ad5(X86 *RECOMP_CTX c) {
    wr32(0xae54acu, (uint32_t)(c->r[0]));  /* 009c2ad5 MOV dword ptr [0xae54ac],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c2ada RET */
}
__attribute__((noinline)) void fn_009c2ae0(X86 *RECOMP_CTX c) {
    {   /* 009c2ae0 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2ae5u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9c2ae0u; recomp_jump(c, 0x9c2ae5u); return;
}
__attribute__((noinline)) void fn_009c2ae5(X86 *RECOMP_CTX c) {
    wr32(0xae5498u, (uint32_t)(c->r[0]));  /* 009c2ae5 MOV dword ptr [0xae5498],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c2aea RET */
}
__attribute__((noinline)) void fn_009c2af0(X86 *RECOMP_CTX c) {
    {   /* 009c2af0 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2af5u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9c2af0u; recomp_jump(c, 0x9c2af5u); return;
}
__attribute__((noinline)) void fn_009c2af5(X86 *RECOMP_CTX c) {
    wr32(0xae54d0u, (uint32_t)(c->r[0]));  /* 009c2af5 MOV dword ptr [0xae54d0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c2afa RET */
}
__attribute__((noinline)) void fn_009c2b00(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae54d8u;  /* 009c2b00 MOV ECX,0xae54d8 */
    c->eip = 0x9c2b05u; recomp_jump(c, 0x6f0c20u); return;  /* 009c2b05 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009c2b10(X86 *RECOMP_CTX c) {
    {   /* 009c2b10 PUSH 0x25 */
        uint32_t v_ = 0x25u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae54b8u;  /* 009c2b12 MOV ECX,0xae54b8 */
    {   /* 009c2b17 CALL 0x678100 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2b1cu);
        recomp_call(c, 0x678100u);
    }
    c->eip = 0x9c2b17u; recomp_jump(c, 0x9c2b1cu); return;
}
__attribute__((noinline)) void fn_009c2b1c(X86 *RECOMP_CTX c) {
    {   /* 009c2b1c PUSH 0x9e8ac0 */
        uint32_t v_ = 0x9e8ac0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c2b21 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2b26u);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9c2b21u; recomp_jump(c, 0x9c2b26u); return;
}
__attribute__((noinline)) void fn_009c2b26(X86 *RECOMP_CTX c) {
    {   /* 009c2b26 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c2b27 RET */
}
__attribute__((noinline)) void fn_009c2b30(X86 *RECOMP_CTX c) {
    {   /* 009c2b30 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2b35u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9c2b30u; recomp_jump(c, 0x9c2b35u); return;
}
__attribute__((noinline)) void fn_009c2b35(X86 *RECOMP_CTX c) {
    wr32(0xae5508u, (uint32_t)(c->r[0]));  /* 009c2b35 MOV dword ptr [0xae5508],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c2b3a RET */
}
__attribute__((noinline)) void fn_009c2b40(X86 *RECOMP_CTX c) {
    {   /* 009c2b40 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2b45u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9c2b40u; recomp_jump(c, 0x9c2b45u); return;
}
__attribute__((noinline)) void fn_009c2b45(X86 *RECOMP_CTX c) {
    wr32(0xae54ecu, (uint32_t)(c->r[0]));  /* 009c2b45 MOV dword ptr [0xae54ec],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c2b4a RET */
}
__attribute__((noinline)) void fn_009c2b50(X86 *RECOMP_CTX c) {
    {   /* 009c2b50 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2b55u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9c2b50u; recomp_jump(c, 0x9c2b55u); return;
}
__attribute__((noinline)) void fn_009c2b55(X86 *RECOMP_CTX c) {
    wr32(0xae5504u, (uint32_t)(c->r[0]));  /* 009c2b55 MOV dword ptr [0xae5504],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c2b5a RET */
}
__attribute__((noinline)) void fn_009c2b60(X86 *RECOMP_CTX c) {
    {   /* 009c2b60 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2b65u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9c2b60u; recomp_jump(c, 0x9c2b65u); return;
}
__attribute__((noinline)) void fn_009c2b65(X86 *RECOMP_CTX c) {
    wr32(0xae5534u, (uint32_t)(c->r[0]));  /* 009c2b65 MOV dword ptr [0xae5534],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c2b6a RET */
}
__attribute__((noinline)) void fn_009c2b70(X86 *RECOMP_CTX c) {
    {   /* 009c2b70 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2b75u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9c2b70u; recomp_jump(c, 0x9c2b75u); return;
}
__attribute__((noinline)) void fn_009c2b75(X86 *RECOMP_CTX c) {
    wr32(0xae5510u, (uint32_t)(c->r[0]));  /* 009c2b75 MOV dword ptr [0xae5510],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c2b7a RET */
}
__attribute__((noinline)) void fn_009c2b80(X86 *RECOMP_CTX c) {
    {   /* 009c2b80 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2b85u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9c2b80u; recomp_jump(c, 0x9c2b85u); return;
}
__attribute__((noinline)) void fn_009c2b85(X86 *RECOMP_CTX c) {
    wr32(0xae54e8u, (uint32_t)(c->r[0]));  /* 009c2b85 MOV dword ptr [0xae54e8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c2b8a RET */
}
__attribute__((noinline)) void fn_009c2b90(X86 *RECOMP_CTX c) {
    {   /* 009c2b90 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2b95u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9c2b90u; recomp_jump(c, 0x9c2b95u); return;
}
__attribute__((noinline)) void fn_009c2b95(X86 *RECOMP_CTX c) {
    wr32(0xae5540u, (uint32_t)(c->r[0]));  /* 009c2b95 MOV dword ptr [0xae5540],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c2b9a RET */
}
__attribute__((noinline)) void fn_009c2ba0(X86 *RECOMP_CTX c) {
    {   /* 009c2ba0 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2ba5u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9c2ba0u; recomp_jump(c, 0x9c2ba5u); return;
}
__attribute__((noinline)) void fn_009c2ba5(X86 *RECOMP_CTX c) {
    wr32(0xae54f4u, (uint32_t)(c->r[0]));  /* 009c2ba5 MOV dword ptr [0xae54f4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c2baa RET */
}
__attribute__((noinline)) void fn_009c2bb0(X86 *RECOMP_CTX c) {
    {   /* 009c2bb0 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2bb5u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9c2bb0u; recomp_jump(c, 0x9c2bb5u); return;
}
__attribute__((noinline)) void fn_009c2bb5(X86 *RECOMP_CTX c) {
    wr32(0xae54fcu, (uint32_t)(c->r[0]));  /* 009c2bb5 MOV dword ptr [0xae54fc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c2bba RET */
}
__attribute__((noinline)) void fn_009c2bc0(X86 *RECOMP_CTX c) {
    {   /* 009c2bc0 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2bc5u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9c2bc0u; recomp_jump(c, 0x9c2bc5u); return;
}
__attribute__((noinline)) void fn_009c2bc5(X86 *RECOMP_CTX c) {
    wr32(0xae5544u, (uint32_t)(c->r[0]));  /* 009c2bc5 MOV dword ptr [0xae5544],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c2bca RET */
}
__attribute__((noinline)) void fn_009c2bd0(X86 *RECOMP_CTX c) {
    {   /* 009c2bd0 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2bd5u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9c2bd0u; recomp_jump(c, 0x9c2bd5u); return;
}
__attribute__((noinline)) void fn_009c2bd5(X86 *RECOMP_CTX c) {
    wr32(0xae552cu, (uint32_t)(c->r[0]));  /* 009c2bd5 MOV dword ptr [0xae552c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c2bda RET */
}
__attribute__((noinline)) void fn_009c2be0(X86 *RECOMP_CTX c) {
    {   /* 009c2be0 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2be5u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9c2be0u; recomp_jump(c, 0x9c2be5u); return;
}
__attribute__((noinline)) void fn_009c2be5(X86 *RECOMP_CTX c) {
    wr32(0xae54f8u, (uint32_t)(c->r[0]));  /* 009c2be5 MOV dword ptr [0xae54f8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c2bea RET */
}
__attribute__((noinline)) void fn_009c2bf0(X86 *RECOMP_CTX c) {
    {   /* 009c2bf0 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2bf5u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9c2bf0u; recomp_jump(c, 0x9c2bf5u); return;
}
__attribute__((noinline)) void fn_009c2bf5(X86 *RECOMP_CTX c) {
    wr32(0xae553cu, (uint32_t)(c->r[0]));  /* 009c2bf5 MOV dword ptr [0xae553c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c2bfa RET */
}
__attribute__((noinline)) void fn_009c2c00(X86 *RECOMP_CTX c) {
    {   /* 009c2c00 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2c05u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9c2c00u; recomp_jump(c, 0x9c2c05u); return;
}
__attribute__((noinline)) void fn_009c2c05(X86 *RECOMP_CTX c) {
    wr32(0xae54f0u, (uint32_t)(c->r[0]));  /* 009c2c05 MOV dword ptr [0xae54f0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c2c0a RET */
}
__attribute__((noinline)) void fn_009c2c10(X86 *RECOMP_CTX c) {
    {   /* 009c2c10 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2c15u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9c2c10u; recomp_jump(c, 0x9c2c15u); return;
}
__attribute__((noinline)) void fn_009c2c15(X86 *RECOMP_CTX c) {
    wr32(0xae550cu, (uint32_t)(c->r[0]));  /* 009c2c15 MOV dword ptr [0xae550c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c2c1a RET */
}
__attribute__((noinline)) void fn_009c2c20(X86 *RECOMP_CTX c) {
    {   /* 009c2c20 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2c25u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9c2c20u; recomp_jump(c, 0x9c2c25u); return;
}
__attribute__((noinline)) void fn_009c2c25(X86 *RECOMP_CTX c) {
    wr32(0xae551cu, (uint32_t)(c->r[0]));  /* 009c2c25 MOV dword ptr [0xae551c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c2c2a RET */
}
__attribute__((noinline)) void fn_009c2c30(X86 *RECOMP_CTX c) {
    {   /* 009c2c30 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2c35u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9c2c30u; recomp_jump(c, 0x9c2c35u); return;
}
__attribute__((noinline)) void fn_009c2c35(X86 *RECOMP_CTX c) {
    wr32(0xae5518u, (uint32_t)(c->r[0]));  /* 009c2c35 MOV dword ptr [0xae5518],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c2c3a RET */
}
__attribute__((noinline)) void fn_009c2c40(X86 *RECOMP_CTX c) {
    {   /* 009c2c40 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2c45u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9c2c40u; recomp_jump(c, 0x9c2c45u); return;
}
__attribute__((noinline)) void fn_009c2c45(X86 *RECOMP_CTX c) {
    wr32(0xae5528u, (uint32_t)(c->r[0]));  /* 009c2c45 MOV dword ptr [0xae5528],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c2c4a RET */
}
__attribute__((noinline)) void fn_009c2c50(X86 *RECOMP_CTX c) {
    {   /* 009c2c50 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2c55u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9c2c50u; recomp_jump(c, 0x9c2c55u); return;
}
__attribute__((noinline)) void fn_009c2c55(X86 *RECOMP_CTX c) {
    wr32(0xae5514u, (uint32_t)(c->r[0]));  /* 009c2c55 MOV dword ptr [0xae5514],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c2c5a RET */
}
__attribute__((noinline)) void fn_009c2c60(X86 *RECOMP_CTX c) {
    {   /* 009c2c60 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2c65u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9c2c60u; recomp_jump(c, 0x9c2c65u); return;
}
__attribute__((noinline)) void fn_009c2c65(X86 *RECOMP_CTX c) {
    wr32(0xae5500u, (uint32_t)(c->r[0]));  /* 009c2c65 MOV dword ptr [0xae5500],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c2c6a RET */
}
__attribute__((noinline)) void fn_009c2c70(X86 *RECOMP_CTX c) {
    {   /* 009c2c70 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2c75u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9c2c70u; recomp_jump(c, 0x9c2c75u); return;
}
__attribute__((noinline)) void fn_009c2c75(X86 *RECOMP_CTX c) {
    wr32(0xae5530u, (uint32_t)(c->r[0]));  /* 009c2c75 MOV dword ptr [0xae5530],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c2c7a RET */
}
__attribute__((noinline)) void fn_009c2c80(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae5538u;  /* 009c2c80 MOV ECX,0xae5538 */
    c->eip = 0x9c2c85u; recomp_jump(c, 0x6f0c20u); return;  /* 009c2c85 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009c2c90(X86 *RECOMP_CTX c) {
    {   /* 009c2c90 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c2c92 PUSH 0xa31d98 */
        uint32_t v_ = 0xa31d98u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae5520u;  /* 009c2c97 MOV ECX,0xae5520 */
    {   /* 009c2c9c CALL 0x4042f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2ca1u);
        recomp_call(c, 0x4042f0u);
    }
    c->eip = 0x9c2c9cu; recomp_jump(c, 0x9c2ca1u); return;
}
__attribute__((noinline)) void fn_009c2ca1(X86 *RECOMP_CTX c) {
    {   /* 009c2ca1 PUSH 0x9e8ad0 */
        uint32_t v_ = 0x9e8ad0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c2ca6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2cabu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9c2ca6u; recomp_jump(c, 0x9c2cabu); return;
}
__attribute__((noinline)) void fn_009c2cab(X86 *RECOMP_CTX c) {
    {   /* 009c2cab POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c2cac RET */
}
__attribute__((noinline)) void fn_009c2cb0(X86 *RECOMP_CTX c) {
    {   /* 009c2cb0 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2cb5u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9c2cb0u; recomp_jump(c, 0x9c2cb5u); return;
}
__attribute__((noinline)) void fn_009c2cb5(X86 *RECOMP_CTX c) {
    wr32(0xae5568u, (uint32_t)(c->r[0]));  /* 009c2cb5 MOV dword ptr [0xae5568],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c2cba RET */
}
__attribute__((noinline)) void fn_009c2cc0(X86 *RECOMP_CTX c) {
    {   /* 009c2cc0 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2cc5u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9c2cc0u; recomp_jump(c, 0x9c2cc5u); return;
}
__attribute__((noinline)) void fn_009c2cc5(X86 *RECOMP_CTX c) {
    wr32(0xae554cu, (uint32_t)(c->r[0]));  /* 009c2cc5 MOV dword ptr [0xae554c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c2cca RET */
}
__attribute__((noinline)) void fn_009c2cd0(X86 *RECOMP_CTX c) {
    {   /* 009c2cd0 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2cd5u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9c2cd0u; recomp_jump(c, 0x9c2cd5u); return;
}
__attribute__((noinline)) void fn_009c2cd5(X86 *RECOMP_CTX c) {
    wr32(0xae5564u, (uint32_t)(c->r[0]));  /* 009c2cd5 MOV dword ptr [0xae5564],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c2cda RET */
}
__attribute__((noinline)) void fn_009c2ce0(X86 *RECOMP_CTX c) {
    {   /* 009c2ce0 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2ce5u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9c2ce0u; recomp_jump(c, 0x9c2ce5u); return;
}
__attribute__((noinline)) void fn_009c2ce5(X86 *RECOMP_CTX c) {
    wr32(0xae558cu, (uint32_t)(c->r[0]));  /* 009c2ce5 MOV dword ptr [0xae558c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c2cea RET */
}
__attribute__((noinline)) void fn_009c2cf0(X86 *RECOMP_CTX c) {
    {   /* 009c2cf0 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2cf5u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9c2cf0u; recomp_jump(c, 0x9c2cf5u); return;
}
__attribute__((noinline)) void fn_009c2cf5(X86 *RECOMP_CTX c) {
    wr32(0xae5570u, (uint32_t)(c->r[0]));  /* 009c2cf5 MOV dword ptr [0xae5570],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c2cfa RET */
}
__attribute__((noinline)) void fn_009c2d00(X86 *RECOMP_CTX c) {
    {   /* 009c2d00 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2d05u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9c2d00u; recomp_jump(c, 0x9c2d05u); return;
}
__attribute__((noinline)) void fn_009c2d05(X86 *RECOMP_CTX c) {
    wr32(0xae5548u, (uint32_t)(c->r[0]));  /* 009c2d05 MOV dword ptr [0xae5548],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c2d0a RET */
}
__attribute__((noinline)) void fn_009c2d10(X86 *RECOMP_CTX c) {
    {   /* 009c2d10 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2d15u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9c2d10u; recomp_jump(c, 0x9c2d15u); return;
}
__attribute__((noinline)) void fn_009c2d15(X86 *RECOMP_CTX c) {
    wr32(0xae5598u, (uint32_t)(c->r[0]));  /* 009c2d15 MOV dword ptr [0xae5598],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c2d1a RET */
}
__attribute__((noinline)) void fn_009c2d20(X86 *RECOMP_CTX c) {
    {   /* 009c2d20 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2d25u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9c2d20u; recomp_jump(c, 0x9c2d25u); return;
}
__attribute__((noinline)) void fn_009c2d25(X86 *RECOMP_CTX c) {
    wr32(0xae5554u, (uint32_t)(c->r[0]));  /* 009c2d25 MOV dword ptr [0xae5554],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c2d2a RET */
}
__attribute__((noinline)) void fn_009c2d30(X86 *RECOMP_CTX c) {
    {   /* 009c2d30 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2d35u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9c2d30u; recomp_jump(c, 0x9c2d35u); return;
}
__attribute__((noinline)) void fn_009c2d35(X86 *RECOMP_CTX c) {
    wr32(0xae555cu, (uint32_t)(c->r[0]));  /* 009c2d35 MOV dword ptr [0xae555c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c2d3a RET */
}
__attribute__((noinline)) void fn_009c2d40(X86 *RECOMP_CTX c) {
    {   /* 009c2d40 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2d45u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9c2d40u; recomp_jump(c, 0x9c2d45u); return;
}
__attribute__((noinline)) void fn_009c2d45(X86 *RECOMP_CTX c) {
    wr32(0xae559cu, (uint32_t)(c->r[0]));  /* 009c2d45 MOV dword ptr [0xae559c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c2d4a RET */
}
__attribute__((noinline)) void fn_009c2d50(X86 *RECOMP_CTX c) {
    {   /* 009c2d50 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2d55u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9c2d50u; recomp_jump(c, 0x9c2d55u); return;
}
__attribute__((noinline)) void fn_009c2d55(X86 *RECOMP_CTX c) {
    wr32(0xae5584u, (uint32_t)(c->r[0]));  /* 009c2d55 MOV dword ptr [0xae5584],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c2d5a RET */
}
__attribute__((noinline)) void fn_009c2d60(X86 *RECOMP_CTX c) {
    {   /* 009c2d60 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2d65u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9c2d60u; recomp_jump(c, 0x9c2d65u); return;
}
__attribute__((noinline)) void fn_009c2d65(X86 *RECOMP_CTX c) {
    wr32(0xae5558u, (uint32_t)(c->r[0]));  /* 009c2d65 MOV dword ptr [0xae5558],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c2d6a RET */
}
__attribute__((noinline)) void fn_009c2d70(X86 *RECOMP_CTX c) {
    {   /* 009c2d70 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2d75u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9c2d70u; recomp_jump(c, 0x9c2d75u); return;
}
__attribute__((noinline)) void fn_009c2d75(X86 *RECOMP_CTX c) {
    wr32(0xae5594u, (uint32_t)(c->r[0]));  /* 009c2d75 MOV dword ptr [0xae5594],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c2d7a RET */
}
__attribute__((noinline)) void fn_009c2d80(X86 *RECOMP_CTX c) {
    {   /* 009c2d80 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2d85u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9c2d80u; recomp_jump(c, 0x9c2d85u); return;
}
__attribute__((noinline)) void fn_009c2d85(X86 *RECOMP_CTX c) {
    wr32(0xae5550u, (uint32_t)(c->r[0]));  /* 009c2d85 MOV dword ptr [0xae5550],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c2d8a RET */
}
__attribute__((noinline)) void fn_009c2d90(X86 *RECOMP_CTX c) {
    {   /* 009c2d90 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2d95u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9c2d90u; recomp_jump(c, 0x9c2d95u); return;
}
__attribute__((noinline)) void fn_009c2d95(X86 *RECOMP_CTX c) {
    wr32(0xae556cu, (uint32_t)(c->r[0]));  /* 009c2d95 MOV dword ptr [0xae556c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c2d9a RET */
}
__attribute__((noinline)) void fn_009c2da0(X86 *RECOMP_CTX c) {
    {   /* 009c2da0 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2da5u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9c2da0u; recomp_jump(c, 0x9c2da5u); return;
}
__attribute__((noinline)) void fn_009c2da5(X86 *RECOMP_CTX c) {
    wr32(0xae557cu, (uint32_t)(c->r[0]));  /* 009c2da5 MOV dword ptr [0xae557c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c2daa RET */
}
__attribute__((noinline)) void fn_009c2db0(X86 *RECOMP_CTX c) {
    {   /* 009c2db0 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2db5u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9c2db0u; recomp_jump(c, 0x9c2db5u); return;
}
__attribute__((noinline)) void fn_009c2db5(X86 *RECOMP_CTX c) {
    wr32(0xae5578u, (uint32_t)(c->r[0]));  /* 009c2db5 MOV dword ptr [0xae5578],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c2dba RET */
}
__attribute__((noinline)) void fn_009c2dc0(X86 *RECOMP_CTX c) {
    {   /* 009c2dc0 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2dc5u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9c2dc0u; recomp_jump(c, 0x9c2dc5u); return;
}
__attribute__((noinline)) void fn_009c2dc5(X86 *RECOMP_CTX c) {
    wr32(0xae5580u, (uint32_t)(c->r[0]));  /* 009c2dc5 MOV dword ptr [0xae5580],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c2dca RET */
}
__attribute__((noinline)) void fn_009c2dd0(X86 *RECOMP_CTX c) {
    {   /* 009c2dd0 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2dd5u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9c2dd0u; recomp_jump(c, 0x9c2dd5u); return;
}
__attribute__((noinline)) void fn_009c2dd5(X86 *RECOMP_CTX c) {
    wr32(0xae5574u, (uint32_t)(c->r[0]));  /* 009c2dd5 MOV dword ptr [0xae5574],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c2dda RET */
}
__attribute__((noinline)) void fn_009c2de0(X86 *RECOMP_CTX c) {
    {   /* 009c2de0 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2de5u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9c2de0u; recomp_jump(c, 0x9c2de5u); return;
}
__attribute__((noinline)) void fn_009c2de5(X86 *RECOMP_CTX c) {
    wr32(0xae5560u, (uint32_t)(c->r[0]));  /* 009c2de5 MOV dword ptr [0xae5560],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c2dea RET */
}
__attribute__((noinline)) void fn_009c2df0(X86 *RECOMP_CTX c) {
    {   /* 009c2df0 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2df5u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9c2df0u; recomp_jump(c, 0x9c2df5u); return;
}
__attribute__((noinline)) void fn_009c2df5(X86 *RECOMP_CTX c) {
    wr32(0xae5588u, (uint32_t)(c->r[0]));  /* 009c2df5 MOV dword ptr [0xae5588],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c2dfa RET */
}
__attribute__((noinline)) void fn_009c2e00(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae5590u;  /* 009c2e00 MOV ECX,0xae5590 */
    c->eip = 0x9c2e05u; recomp_jump(c, 0x6f0c20u); return;  /* 009c2e05 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009c2e10(X86 *RECOMP_CTX c) {
    {   /* 009c2e10 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2e15u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9c2e10u; recomp_jump(c, 0x9c2e15u); return;
}
__attribute__((noinline)) void fn_009c2e15(X86 *RECOMP_CTX c) {
    wr32(0xae55c0u, (uint32_t)(c->r[0]));  /* 009c2e15 MOV dword ptr [0xae55c0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c2e1a RET */
}
__attribute__((noinline)) void fn_009c2e20(X86 *RECOMP_CTX c) {
    {   /* 009c2e20 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2e25u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9c2e20u; recomp_jump(c, 0x9c2e25u); return;
}
__attribute__((noinline)) void fn_009c2e25(X86 *RECOMP_CTX c) {
    wr32(0xae55a4u, (uint32_t)(c->r[0]));  /* 009c2e25 MOV dword ptr [0xae55a4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c2e2a RET */
}
__attribute__((noinline)) void fn_009c2e30(X86 *RECOMP_CTX c) {
    {   /* 009c2e30 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2e35u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9c2e30u; recomp_jump(c, 0x9c2e35u); return;
}
__attribute__((noinline)) void fn_009c2e35(X86 *RECOMP_CTX c) {
    wr32(0xae55bcu, (uint32_t)(c->r[0]));  /* 009c2e35 MOV dword ptr [0xae55bc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c2e3a RET */
}
__attribute__((noinline)) void fn_009c2e40(X86 *RECOMP_CTX c) {
    {   /* 009c2e40 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2e45u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9c2e40u; recomp_jump(c, 0x9c2e45u); return;
}
__attribute__((noinline)) void fn_009c2e45(X86 *RECOMP_CTX c) {
    wr32(0xae55e4u, (uint32_t)(c->r[0]));  /* 009c2e45 MOV dword ptr [0xae55e4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c2e4a RET */
}
__attribute__((noinline)) void fn_009c2e50(X86 *RECOMP_CTX c) {
    {   /* 009c2e50 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2e55u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9c2e50u; recomp_jump(c, 0x9c2e55u); return;
}
__attribute__((noinline)) void fn_009c2e55(X86 *RECOMP_CTX c) {
    wr32(0xae55c8u, (uint32_t)(c->r[0]));  /* 009c2e55 MOV dword ptr [0xae55c8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c2e5a RET */
}
__attribute__((noinline)) void fn_009c2e60(X86 *RECOMP_CTX c) {
    {   /* 009c2e60 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2e65u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9c2e60u; recomp_jump(c, 0x9c2e65u); return;
}
__attribute__((noinline)) void fn_009c2e65(X86 *RECOMP_CTX c) {
    wr32(0xae55a0u, (uint32_t)(c->r[0]));  /* 009c2e65 MOV dword ptr [0xae55a0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c2e6a RET */
}
__attribute__((noinline)) void fn_009c2e70(X86 *RECOMP_CTX c) {
    {   /* 009c2e70 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2e75u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9c2e70u; recomp_jump(c, 0x9c2e75u); return;
}
__attribute__((noinline)) void fn_009c2e75(X86 *RECOMP_CTX c) {
    wr32(0xae55f0u, (uint32_t)(c->r[0]));  /* 009c2e75 MOV dword ptr [0xae55f0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c2e7a RET */
}
__attribute__((noinline)) void fn_009c2e80(X86 *RECOMP_CTX c) {
    {   /* 009c2e80 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2e85u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9c2e80u; recomp_jump(c, 0x9c2e85u); return;
}
__attribute__((noinline)) void fn_009c2e85(X86 *RECOMP_CTX c) {
    wr32(0xae55acu, (uint32_t)(c->r[0]));  /* 009c2e85 MOV dword ptr [0xae55ac],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c2e8a RET */
}
__attribute__((noinline)) void fn_009c2e90(X86 *RECOMP_CTX c) {
    {   /* 009c2e90 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2e95u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9c2e90u; recomp_jump(c, 0x9c2e95u); return;
}
__attribute__((noinline)) void fn_009c2e95(X86 *RECOMP_CTX c) {
    wr32(0xae55b4u, (uint32_t)(c->r[0]));  /* 009c2e95 MOV dword ptr [0xae55b4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c2e9a RET */
}
__attribute__((noinline)) void fn_009c2ea0(X86 *RECOMP_CTX c) {
    {   /* 009c2ea0 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2ea5u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9c2ea0u; recomp_jump(c, 0x9c2ea5u); return;
}
__attribute__((noinline)) void fn_009c2ea5(X86 *RECOMP_CTX c) {
    wr32(0xae55f4u, (uint32_t)(c->r[0]));  /* 009c2ea5 MOV dword ptr [0xae55f4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c2eaa RET */
}
__attribute__((noinline)) void fn_009c2eb0(X86 *RECOMP_CTX c) {
    {   /* 009c2eb0 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2eb5u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9c2eb0u; recomp_jump(c, 0x9c2eb5u); return;
}
__attribute__((noinline)) void fn_009c2eb5(X86 *RECOMP_CTX c) {
    wr32(0xae55dcu, (uint32_t)(c->r[0]));  /* 009c2eb5 MOV dword ptr [0xae55dc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c2eba RET */
}
__attribute__((noinline)) void fn_009c2ec0(X86 *RECOMP_CTX c) {
    {   /* 009c2ec0 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2ec5u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9c2ec0u; recomp_jump(c, 0x9c2ec5u); return;
}
__attribute__((noinline)) void fn_009c2ec5(X86 *RECOMP_CTX c) {
    wr32(0xae55b0u, (uint32_t)(c->r[0]));  /* 009c2ec5 MOV dword ptr [0xae55b0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c2eca RET */
}
__attribute__((noinline)) void fn_009c2ed0(X86 *RECOMP_CTX c) {
    {   /* 009c2ed0 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2ed5u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9c2ed0u; recomp_jump(c, 0x9c2ed5u); return;
}
__attribute__((noinline)) void fn_009c2ed5(X86 *RECOMP_CTX c) {
    wr32(0xae55ecu, (uint32_t)(c->r[0]));  /* 009c2ed5 MOV dword ptr [0xae55ec],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c2eda RET */
}
__attribute__((noinline)) void fn_009c2ee0(X86 *RECOMP_CTX c) {
    {   /* 009c2ee0 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2ee5u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9c2ee0u; recomp_jump(c, 0x9c2ee5u); return;
}
__attribute__((noinline)) void fn_009c2ee5(X86 *RECOMP_CTX c) {
    wr32(0xae55a8u, (uint32_t)(c->r[0]));  /* 009c2ee5 MOV dword ptr [0xae55a8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c2eea RET */
}
__attribute__((noinline)) void fn_009c2ef0(X86 *RECOMP_CTX c) {
    {   /* 009c2ef0 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2ef5u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9c2ef0u; recomp_jump(c, 0x9c2ef5u); return;
}
__attribute__((noinline)) void fn_009c2ef5(X86 *RECOMP_CTX c) {
    wr32(0xae55c4u, (uint32_t)(c->r[0]));  /* 009c2ef5 MOV dword ptr [0xae55c4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c2efa RET */
}
__attribute__((noinline)) void fn_009c2f00(X86 *RECOMP_CTX c) {
    {   /* 009c2f00 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2f05u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9c2f00u; recomp_jump(c, 0x9c2f05u); return;
}
__attribute__((noinline)) void fn_009c2f05(X86 *RECOMP_CTX c) {
    wr32(0xae55d4u, (uint32_t)(c->r[0]));  /* 009c2f05 MOV dword ptr [0xae55d4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c2f0a RET */
}
__attribute__((noinline)) void fn_009c2f10(X86 *RECOMP_CTX c) {
    {   /* 009c2f10 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2f15u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9c2f10u; recomp_jump(c, 0x9c2f15u); return;
}
__attribute__((noinline)) void fn_009c2f15(X86 *RECOMP_CTX c) {
    wr32(0xae55d0u, (uint32_t)(c->r[0]));  /* 009c2f15 MOV dword ptr [0xae55d0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c2f1a RET */
}
__attribute__((noinline)) void fn_009c2f20(X86 *RECOMP_CTX c) {
    {   /* 009c2f20 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2f25u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9c2f20u; recomp_jump(c, 0x9c2f25u); return;
}
__attribute__((noinline)) void fn_009c2f25(X86 *RECOMP_CTX c) {
    wr32(0xae55d8u, (uint32_t)(c->r[0]));  /* 009c2f25 MOV dword ptr [0xae55d8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c2f2a RET */
}
__attribute__((noinline)) void fn_009c2f30(X86 *RECOMP_CTX c) {
    {   /* 009c2f30 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2f35u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9c2f30u; recomp_jump(c, 0x9c2f35u); return;
}
__attribute__((noinline)) void fn_009c2f35(X86 *RECOMP_CTX c) {
    wr32(0xae55ccu, (uint32_t)(c->r[0]));  /* 009c2f35 MOV dword ptr [0xae55cc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c2f3a RET */
}
__attribute__((noinline)) void fn_009c2f40(X86 *RECOMP_CTX c) {
    {   /* 009c2f40 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2f45u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9c2f40u; recomp_jump(c, 0x9c2f45u); return;
}
__attribute__((noinline)) void fn_009c2f45(X86 *RECOMP_CTX c) {
    wr32(0xae55b8u, (uint32_t)(c->r[0]));  /* 009c2f45 MOV dword ptr [0xae55b8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c2f4a RET */
}
__attribute__((noinline)) void fn_009c2f50(X86 *RECOMP_CTX c) {
    {   /* 009c2f50 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2f55u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9c2f50u; recomp_jump(c, 0x9c2f55u); return;
}
__attribute__((noinline)) void fn_009c2f55(X86 *RECOMP_CTX c) {
    wr32(0xae55e0u, (uint32_t)(c->r[0]));  /* 009c2f55 MOV dword ptr [0xae55e0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c2f5a RET */
}
__attribute__((noinline)) void fn_009c2f60(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae55e8u;  /* 009c2f60 MOV ECX,0xae55e8 */
    c->eip = 0x9c2f65u; recomp_jump(c, 0x6f0c20u); return;  /* 009c2f65 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009c2f70(X86 *RECOMP_CTX c) {
    {   /* 009c2f70 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2f75u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9c2f70u; recomp_jump(c, 0x9c2f75u); return;
}
__attribute__((noinline)) void fn_009c2f75(X86 *RECOMP_CTX c) {
    wr32(0xae5618u, (uint32_t)(c->r[0]));  /* 009c2f75 MOV dword ptr [0xae5618],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c2f7a RET */
}
__attribute__((noinline)) void fn_009c2f80(X86 *RECOMP_CTX c) {
    {   /* 009c2f80 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2f85u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9c2f80u; recomp_jump(c, 0x9c2f85u); return;
}
__attribute__((noinline)) void fn_009c2f85(X86 *RECOMP_CTX c) {
    wr32(0xae55fcu, (uint32_t)(c->r[0]));  /* 009c2f85 MOV dword ptr [0xae55fc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c2f8a RET */
}
__attribute__((noinline)) void fn_009c2f90(X86 *RECOMP_CTX c) {
    {   /* 009c2f90 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2f95u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9c2f90u; recomp_jump(c, 0x9c2f95u); return;
}
__attribute__((noinline)) void fn_009c2f95(X86 *RECOMP_CTX c) {
    wr32(0xae5614u, (uint32_t)(c->r[0]));  /* 009c2f95 MOV dword ptr [0xae5614],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c2f9a RET */
}
__attribute__((noinline)) void fn_009c2fa0(X86 *RECOMP_CTX c) {
    {   /* 009c2fa0 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2fa5u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9c2fa0u; recomp_jump(c, 0x9c2fa5u); return;
}
__attribute__((noinline)) void fn_009c2fa5(X86 *RECOMP_CTX c) {
    wr32(0xae5640u, (uint32_t)(c->r[0]));  /* 009c2fa5 MOV dword ptr [0xae5640],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c2faa RET */
}
__attribute__((noinline)) void fn_009c2fb0(X86 *RECOMP_CTX c) {
    {   /* 009c2fb0 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2fb5u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9c2fb0u; recomp_jump(c, 0x9c2fb5u); return;
}
__attribute__((noinline)) void fn_009c2fb5(X86 *RECOMP_CTX c) {
    wr32(0xae5620u, (uint32_t)(c->r[0]));  /* 009c2fb5 MOV dword ptr [0xae5620],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c2fba RET */
}
__attribute__((noinline)) void fn_009c2fc0(X86 *RECOMP_CTX c) {
    {   /* 009c2fc0 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2fc5u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9c2fc0u; recomp_jump(c, 0x9c2fc5u); return;
}
__attribute__((noinline)) void fn_009c2fc5(X86 *RECOMP_CTX c) {
    wr32(0xae55f8u, (uint32_t)(c->r[0]));  /* 009c2fc5 MOV dword ptr [0xae55f8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c2fca RET */
}
__attribute__((noinline)) void fn_009c2fd0(X86 *RECOMP_CTX c) {
    {   /* 009c2fd0 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2fd5u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9c2fd0u; recomp_jump(c, 0x9c2fd5u); return;
}
__attribute__((noinline)) void fn_009c2fd5(X86 *RECOMP_CTX c) {
    wr32(0xae564cu, (uint32_t)(c->r[0]));  /* 009c2fd5 MOV dword ptr [0xae564c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c2fda RET */
}
__attribute__((noinline)) void fn_009c2fe0(X86 *RECOMP_CTX c) {
    {   /* 009c2fe0 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2fe5u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9c2fe0u; recomp_jump(c, 0x9c2fe5u); return;
}
__attribute__((noinline)) void fn_009c2fe5(X86 *RECOMP_CTX c) {
    wr32(0xae5604u, (uint32_t)(c->r[0]));  /* 009c2fe5 MOV dword ptr [0xae5604],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c2fea RET */
}
__attribute__((noinline)) void fn_009c2ff0(X86 *RECOMP_CTX c) {
    {   /* 009c2ff0 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c2ff5u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9c2ff0u; recomp_jump(c, 0x9c2ff5u); return;
}
__attribute__((noinline)) void fn_009c2ff5(X86 *RECOMP_CTX c) {
    wr32(0xae560cu, (uint32_t)(c->r[0]));  /* 009c2ff5 MOV dword ptr [0xae560c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c2ffa RET */
}
__attribute__((noinline)) void fn_009c3000(X86 *RECOMP_CTX c) {
    {   /* 009c3000 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c3005u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9c3000u; recomp_jump(c, 0x9c3005u); return;
}
__attribute__((noinline)) void fn_009c3005(X86 *RECOMP_CTX c) {
    wr32(0xae5650u, (uint32_t)(c->r[0]));  /* 009c3005 MOV dword ptr [0xae5650],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c300a RET */
}
__attribute__((noinline)) void fn_009c3010(X86 *RECOMP_CTX c) {
    {   /* 009c3010 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c3015u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9c3010u; recomp_jump(c, 0x9c3015u); return;
}
__attribute__((noinline)) void fn_009c3015(X86 *RECOMP_CTX c) {
    wr32(0xae5638u, (uint32_t)(c->r[0]));  /* 009c3015 MOV dword ptr [0xae5638],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c301a RET */
}
__attribute__((noinline)) void fn_009c3020(X86 *RECOMP_CTX c) {
    {   /* 009c3020 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c3025u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9c3020u; recomp_jump(c, 0x9c3025u); return;
}
__attribute__((noinline)) void fn_009c3025(X86 *RECOMP_CTX c) {
    wr32(0xae5608u, (uint32_t)(c->r[0]));  /* 009c3025 MOV dword ptr [0xae5608],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c302a RET */
}
__attribute__((noinline)) void fn_009c3030(X86 *RECOMP_CTX c) {
    {   /* 009c3030 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c3035u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9c3030u; recomp_jump(c, 0x9c3035u); return;
}
__attribute__((noinline)) void fn_009c3035(X86 *RECOMP_CTX c) {
    wr32(0xae5648u, (uint32_t)(c->r[0]));  /* 009c3035 MOV dword ptr [0xae5648],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c303a RET */
}
__attribute__((noinline)) void fn_009c3040(X86 *RECOMP_CTX c) {
    {   /* 009c3040 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c3045u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9c3040u; recomp_jump(c, 0x9c3045u); return;
}
__attribute__((noinline)) void fn_009c3045(X86 *RECOMP_CTX c) {
    wr32(0xae5600u, (uint32_t)(c->r[0]));  /* 009c3045 MOV dword ptr [0xae5600],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c304a RET */
}
__attribute__((noinline)) void fn_009c3050(X86 *RECOMP_CTX c) {
    {   /* 009c3050 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c3055u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9c3050u; recomp_jump(c, 0x9c3055u); return;
}
__attribute__((noinline)) void fn_009c3055(X86 *RECOMP_CTX c) {
    wr32(0xae561cu, (uint32_t)(c->r[0]));  /* 009c3055 MOV dword ptr [0xae561c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c305a RET */
}
__attribute__((noinline)) void fn_009c3060(X86 *RECOMP_CTX c) {
    {   /* 009c3060 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c3065u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9c3060u; recomp_jump(c, 0x9c3065u); return;
}
__attribute__((noinline)) void fn_009c3065(X86 *RECOMP_CTX c) {
    wr32(0xae562cu, (uint32_t)(c->r[0]));  /* 009c3065 MOV dword ptr [0xae562c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c306a RET */
}
__attribute__((noinline)) void fn_009c3070(X86 *RECOMP_CTX c) {
    {   /* 009c3070 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c3075u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9c3070u; recomp_jump(c, 0x9c3075u); return;
}
__attribute__((noinline)) void fn_009c3075(X86 *RECOMP_CTX c) {
    wr32(0xae5628u, (uint32_t)(c->r[0]));  /* 009c3075 MOV dword ptr [0xae5628],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c307a RET */
}
__attribute__((noinline)) void fn_009c3080(X86 *RECOMP_CTX c) {
    {   /* 009c3080 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c3085u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9c3080u; recomp_jump(c, 0x9c3085u); return;
}
__attribute__((noinline)) void fn_009c3085(X86 *RECOMP_CTX c) {
    wr32(0xae5634u, (uint32_t)(c->r[0]));  /* 009c3085 MOV dword ptr [0xae5634],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c308a RET */
}
__attribute__((noinline)) void fn_009c3090(X86 *RECOMP_CTX c) {
    {   /* 009c3090 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c3095u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9c3090u; recomp_jump(c, 0x9c3095u); return;
}
__attribute__((noinline)) void fn_009c3095(X86 *RECOMP_CTX c) {
    wr32(0xae5624u, (uint32_t)(c->r[0]));  /* 009c3095 MOV dword ptr [0xae5624],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c309a RET */
}
__attribute__((noinline)) void fn_009c30a0(X86 *RECOMP_CTX c) {
    {   /* 009c30a0 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c30a5u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9c30a0u; recomp_jump(c, 0x9c30a5u); return;
}
__attribute__((noinline)) void fn_009c30a5(X86 *RECOMP_CTX c) {
    wr32(0xae5610u, (uint32_t)(c->r[0]));  /* 009c30a5 MOV dword ptr [0xae5610],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c30aa RET */
}
__attribute__((noinline)) void fn_009c30b0(X86 *RECOMP_CTX c) {
    {   /* 009c30b0 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c30b5u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9c30b0u; recomp_jump(c, 0x9c30b5u); return;
}
__attribute__((noinline)) void fn_009c30b5(X86 *RECOMP_CTX c) {
    wr32(0xae563cu, (uint32_t)(c->r[0]));  /* 009c30b5 MOV dword ptr [0xae563c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c30ba RET */
}
__attribute__((noinline)) void fn_009c30c0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae5644u;  /* 009c30c0 MOV ECX,0xae5644 */
    c->eip = 0x9c30c5u; recomp_jump(c, 0x6f0c20u); return;  /* 009c30c5 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009c30d0(X86 *RECOMP_CTX c) {
    {   /* 009c30d0 PUSH 0x67b2e0 */
        uint32_t v_ = 0x67b2e0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c30d5 PUSH 0x4d4c4143 */
        uint32_t v_ = 0x4d4c4143u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c30da CALL 0x677370 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c30dfu);
        recomp_call(c, 0x677370u);
    }
    c->eip = 0x9c30dau; recomp_jump(c, 0x9c30dfu); return;
}
__attribute__((noinline)) void fn_009c30df(X86 *RECOMP_CTX c) {
    {   /* 009c30df ADD ESP,0x8 */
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
    wr8(0xae5630u, (uint8_t)((uint8_t)c->r[0]));  /* 009c30e2 MOV byte ptr [0xae5630],AL */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c30e7 RET */
}
__attribute__((noinline)) void fn_009c30f0(X86 *RECOMP_CTX c) {
    {   /* 009c30f0 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c30f5u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9c30f0u; recomp_jump(c, 0x9c30f5u); return;
}
__attribute__((noinline)) void fn_009c30f5(X86 *RECOMP_CTX c) {
    wr32(0xae5674u, (uint32_t)(c->r[0]));  /* 009c30f5 MOV dword ptr [0xae5674],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c30fa RET */
}
__attribute__((noinline)) void fn_009c3100(X86 *RECOMP_CTX c) {
    {   /* 009c3100 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c3105u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9c3100u; recomp_jump(c, 0x9c3105u); return;
}
__attribute__((noinline)) void fn_009c3105(X86 *RECOMP_CTX c) {
    wr32(0xae5658u, (uint32_t)(c->r[0]));  /* 009c3105 MOV dword ptr [0xae5658],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c310a RET */
}
__attribute__((noinline)) void fn_009c3110(X86 *RECOMP_CTX c) {
    {   /* 009c3110 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c3115u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9c3110u; recomp_jump(c, 0x9c3115u); return;
}
__attribute__((noinline)) void fn_009c3115(X86 *RECOMP_CTX c) {
    wr32(0xae5670u, (uint32_t)(c->r[0]));  /* 009c3115 MOV dword ptr [0xae5670],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c311a RET */
}
__attribute__((noinline)) void fn_009c3120(X86 *RECOMP_CTX c) {
    {   /* 009c3120 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c3125u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9c3120u; recomp_jump(c, 0x9c3125u); return;
}
__attribute__((noinline)) void fn_009c3125(X86 *RECOMP_CTX c) {
    wr32(0xae569cu, (uint32_t)(c->r[0]));  /* 009c3125 MOV dword ptr [0xae569c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c312a RET */
}
__attribute__((noinline)) void fn_009c3130(X86 *RECOMP_CTX c) {
    {   /* 009c3130 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c3135u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9c3130u; recomp_jump(c, 0x9c3135u); return;
}
__attribute__((noinline)) void fn_009c3135(X86 *RECOMP_CTX c) {
    wr32(0xae5680u, (uint32_t)(c->r[0]));  /* 009c3135 MOV dword ptr [0xae5680],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c313a RET */
}
__attribute__((noinline)) void fn_009c3140(X86 *RECOMP_CTX c) {
    {   /* 009c3140 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c3145u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9c3140u; recomp_jump(c, 0x9c3145u); return;
}
__attribute__((noinline)) void fn_009c3145(X86 *RECOMP_CTX c) {
    wr32(0xae5654u, (uint32_t)(c->r[0]));  /* 009c3145 MOV dword ptr [0xae5654],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c314a RET */
}
__attribute__((noinline)) void fn_009c3150(X86 *RECOMP_CTX c) {
    {   /* 009c3150 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c3155u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9c3150u; recomp_jump(c, 0x9c3155u); return;
}
__attribute__((noinline)) void fn_009c3155(X86 *RECOMP_CTX c) {
    wr32(0xae56a8u, (uint32_t)(c->r[0]));  /* 009c3155 MOV dword ptr [0xae56a8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c315a RET */
}
__attribute__((noinline)) void fn_009c3160(X86 *RECOMP_CTX c) {
    {   /* 009c3160 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c3165u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9c3160u; recomp_jump(c, 0x9c3165u); return;
}
__attribute__((noinline)) void fn_009c3165(X86 *RECOMP_CTX c) {
    wr32(0xae5660u, (uint32_t)(c->r[0]));  /* 009c3165 MOV dword ptr [0xae5660],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c316a RET */
}
__attribute__((noinline)) void fn_009c3170(X86 *RECOMP_CTX c) {
    {   /* 009c3170 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c3175u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9c3170u; recomp_jump(c, 0x9c3175u); return;
}
__attribute__((noinline)) void fn_009c3175(X86 *RECOMP_CTX c) {
    wr32(0xae5668u, (uint32_t)(c->r[0]));  /* 009c3175 MOV dword ptr [0xae5668],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c317a RET */
}
__attribute__((noinline)) void fn_009c3180(X86 *RECOMP_CTX c) {
    {   /* 009c3180 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c3185u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9c3180u; recomp_jump(c, 0x9c3185u); return;
}
__attribute__((noinline)) void fn_009c3185(X86 *RECOMP_CTX c) {
    wr32(0xae56acu, (uint32_t)(c->r[0]));  /* 009c3185 MOV dword ptr [0xae56ac],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c318a RET */
}
__attribute__((noinline)) void fn_009c3190(X86 *RECOMP_CTX c) {
    {   /* 009c3190 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c3195u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9c3190u; recomp_jump(c, 0x9c3195u); return;
}
__attribute__((noinline)) void fn_009c3195(X86 *RECOMP_CTX c) {
    wr32(0xae5694u, (uint32_t)(c->r[0]));  /* 009c3195 MOV dword ptr [0xae5694],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c319a RET */
}
__attribute__((noinline)) void fn_009c31a0(X86 *RECOMP_CTX c) {
    {   /* 009c31a0 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c31a5u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9c31a0u; recomp_jump(c, 0x9c31a5u); return;
}
__attribute__((noinline)) void fn_009c31a5(X86 *RECOMP_CTX c) {
    wr32(0xae5664u, (uint32_t)(c->r[0]));  /* 009c31a5 MOV dword ptr [0xae5664],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c31aa RET */
}
__attribute__((noinline)) void fn_009c31b0(X86 *RECOMP_CTX c) {
    {   /* 009c31b0 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c31b5u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9c31b0u; recomp_jump(c, 0x9c31b5u); return;
}
__attribute__((noinline)) void fn_009c31b5(X86 *RECOMP_CTX c) {
    wr32(0xae56a4u, (uint32_t)(c->r[0]));  /* 009c31b5 MOV dword ptr [0xae56a4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c31ba RET */
}
__attribute__((noinline)) void fn_009c31c0(X86 *RECOMP_CTX c) {
    {   /* 009c31c0 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c31c5u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9c31c0u; recomp_jump(c, 0x9c31c5u); return;
}
__attribute__((noinline)) void fn_009c31c5(X86 *RECOMP_CTX c) {
    wr32(0xae565cu, (uint32_t)(c->r[0]));  /* 009c31c5 MOV dword ptr [0xae565c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c31ca RET */
}
__attribute__((noinline)) void fn_009c31d0(X86 *RECOMP_CTX c) {
    {   /* 009c31d0 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c31d5u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9c31d0u; recomp_jump(c, 0x9c31d5u); return;
}
__attribute__((noinline)) void fn_009c31d5(X86 *RECOMP_CTX c) {
    wr32(0xae567cu, (uint32_t)(c->r[0]));  /* 009c31d5 MOV dword ptr [0xae567c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c31da RET */
}
__attribute__((noinline)) void fn_009c31e0(X86 *RECOMP_CTX c) {
    {   /* 009c31e0 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c31e5u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9c31e0u; recomp_jump(c, 0x9c31e5u); return;
}
__attribute__((noinline)) void fn_009c31e5(X86 *RECOMP_CTX c) {
    wr32(0xae568cu, (uint32_t)(c->r[0]));  /* 009c31e5 MOV dword ptr [0xae568c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c31ea RET */
}
__attribute__((noinline)) void fn_009c31f0(X86 *RECOMP_CTX c) {
    {   /* 009c31f0 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c31f5u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9c31f0u; recomp_jump(c, 0x9c31f5u); return;
}
__attribute__((noinline)) void fn_009c31f5(X86 *RECOMP_CTX c) {
    wr32(0xae5688u, (uint32_t)(c->r[0]));  /* 009c31f5 MOV dword ptr [0xae5688],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c31fa RET */
}
__attribute__((noinline)) void fn_009c3200(X86 *RECOMP_CTX c) {
    {   /* 009c3200 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c3205u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9c3200u; recomp_jump(c, 0x9c3205u); return;
}
__attribute__((noinline)) void fn_009c3205(X86 *RECOMP_CTX c) {
    wr32(0xae5690u, (uint32_t)(c->r[0]));  /* 009c3205 MOV dword ptr [0xae5690],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c320a RET */
}
__attribute__((noinline)) void fn_009c3210(X86 *RECOMP_CTX c) {
    {   /* 009c3210 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c3215u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9c3210u; recomp_jump(c, 0x9c3215u); return;
}
__attribute__((noinline)) void fn_009c3215(X86 *RECOMP_CTX c) {
    wr32(0xae5684u, (uint32_t)(c->r[0]));  /* 009c3215 MOV dword ptr [0xae5684],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c321a RET */
}
__attribute__((noinline)) void fn_009c3220(X86 *RECOMP_CTX c) {
    {   /* 009c3220 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c3225u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9c3220u; recomp_jump(c, 0x9c3225u); return;
}
__attribute__((noinline)) void fn_009c3225(X86 *RECOMP_CTX c) {
    wr32(0xae566cu, (uint32_t)(c->r[0]));  /* 009c3225 MOV dword ptr [0xae566c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c322a RET */
}
__attribute__((noinline)) void fn_009c3230(X86 *RECOMP_CTX c) {
    {   /* 009c3230 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c3235u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9c3230u; recomp_jump(c, 0x9c3235u); return;
}
__attribute__((noinline)) void fn_009c3235(X86 *RECOMP_CTX c) {
    wr32(0xae5698u, (uint32_t)(c->r[0]));  /* 009c3235 MOV dword ptr [0xae5698],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c323a RET */
}
__attribute__((noinline)) void fn_009c3240(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae56a0u;  /* 009c3240 MOV ECX,0xae56a0 */
    c->eip = 0x9c3245u; recomp_jump(c, 0x6f0c20u); return;  /* 009c3245 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009c3250(X86 *RECOMP_CTX c) {
    {   /* 009c3250 PUSH 0x67b770 */
        uint32_t v_ = 0x67b770u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c3255 PUSH 0x4c4d4843 */
        uint32_t v_ = 0x4c4d4843u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c325a CALL 0x677370 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c325fu);
        recomp_call(c, 0x677370u);
    }
    c->eip = 0x9c325au; recomp_jump(c, 0x9c325fu); return;
}
__attribute__((noinline)) void fn_009c325f(X86 *RECOMP_CTX c) {
    {   /* 009c325f ADD ESP,0x8 */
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
    wr8(0xae5678u, (uint8_t)((uint8_t)c->r[0]));  /* 009c3262 MOV byte ptr [0xae5678],AL */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c3267 RET */
}
__attribute__((noinline)) void fn_009c3270(X86 *RECOMP_CTX c) {
    {   /* 009c3270 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c3275u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9c3270u; recomp_jump(c, 0x9c3275u); return;
}
__attribute__((noinline)) void fn_009c3275(X86 *RECOMP_CTX c) {
    wr32(0xae56d0u, (uint32_t)(c->r[0]));  /* 009c3275 MOV dword ptr [0xae56d0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c327a RET */
}
__attribute__((noinline)) void fn_009c3280(X86 *RECOMP_CTX c) {
    {   /* 009c3280 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c3285u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9c3280u; recomp_jump(c, 0x9c3285u); return;
}
__attribute__((noinline)) void fn_009c3285(X86 *RECOMP_CTX c) {
    wr32(0xae56b4u, (uint32_t)(c->r[0]));  /* 009c3285 MOV dword ptr [0xae56b4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c328a RET */
}
__attribute__((noinline)) void fn_009c3290(X86 *RECOMP_CTX c) {
    {   /* 009c3290 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c3295u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9c3290u; recomp_jump(c, 0x9c3295u); return;
}
__attribute__((noinline)) void fn_009c3295(X86 *RECOMP_CTX c) {
    wr32(0xae56ccu, (uint32_t)(c->r[0]));  /* 009c3295 MOV dword ptr [0xae56cc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c329a RET */
}
__attribute__((noinline)) void fn_009c32a0(X86 *RECOMP_CTX c) {
    {   /* 009c32a0 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c32a5u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9c32a0u; recomp_jump(c, 0x9c32a5u); return;
}
__attribute__((noinline)) void fn_009c32a5(X86 *RECOMP_CTX c) {
    wr32(0xae56f8u, (uint32_t)(c->r[0]));  /* 009c32a5 MOV dword ptr [0xae56f8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c32aa RET */
}
__attribute__((noinline)) void fn_009c32b0(X86 *RECOMP_CTX c) {
    {   /* 009c32b0 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c32b5u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9c32b0u; recomp_jump(c, 0x9c32b5u); return;
}
__attribute__((noinline)) void fn_009c32b5(X86 *RECOMP_CTX c) {
    wr32(0xae56dcu, (uint32_t)(c->r[0]));  /* 009c32b5 MOV dword ptr [0xae56dc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c32ba RET */
}
__attribute__((noinline)) void fn_009c32c0(X86 *RECOMP_CTX c) {
    {   /* 009c32c0 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c32c5u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9c32c0u; recomp_jump(c, 0x9c32c5u); return;
}
__attribute__((noinline)) void fn_009c32c5(X86 *RECOMP_CTX c) {
    wr32(0xae56b0u, (uint32_t)(c->r[0]));  /* 009c32c5 MOV dword ptr [0xae56b0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c32ca RET */
}
__attribute__((noinline)) void fn_009c32d0(X86 *RECOMP_CTX c) {
    {   /* 009c32d0 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c32d5u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9c32d0u; recomp_jump(c, 0x9c32d5u); return;
}
__attribute__((noinline)) void fn_009c32d5(X86 *RECOMP_CTX c) {
    wr32(0xae5704u, (uint32_t)(c->r[0]));  /* 009c32d5 MOV dword ptr [0xae5704],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c32da RET */
}
__attribute__((noinline)) void fn_009c32e0(X86 *RECOMP_CTX c) {
    {   /* 009c32e0 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c32e5u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9c32e0u; recomp_jump(c, 0x9c32e5u); return;
}
__attribute__((noinline)) void fn_009c32e5(X86 *RECOMP_CTX c) {
    wr32(0xae56bcu, (uint32_t)(c->r[0]));  /* 009c32e5 MOV dword ptr [0xae56bc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c32ea RET */
}
__attribute__((noinline)) void fn_009c32f0(X86 *RECOMP_CTX c) {
    {   /* 009c32f0 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c32f5u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9c32f0u; recomp_jump(c, 0x9c32f5u); return;
}
__attribute__((noinline)) void fn_009c32f5(X86 *RECOMP_CTX c) {
    wr32(0xae56c4u, (uint32_t)(c->r[0]));  /* 009c32f5 MOV dword ptr [0xae56c4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c32fa RET */
}
__attribute__((noinline)) void fn_009c3300(X86 *RECOMP_CTX c) {
    {   /* 009c3300 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c3305u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9c3300u; recomp_jump(c, 0x9c3305u); return;
}
__attribute__((noinline)) void fn_009c3305(X86 *RECOMP_CTX c) {
    wr32(0xae5708u, (uint32_t)(c->r[0]));  /* 009c3305 MOV dword ptr [0xae5708],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c330a RET */
}
__attribute__((noinline)) void fn_009c3310(X86 *RECOMP_CTX c) {
    {   /* 009c3310 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c3315u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9c3310u; recomp_jump(c, 0x9c3315u); return;
}
__attribute__((noinline)) void fn_009c3315(X86 *RECOMP_CTX c) {
    wr32(0xae56f0u, (uint32_t)(c->r[0]));  /* 009c3315 MOV dword ptr [0xae56f0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c331a RET */
}
__attribute__((noinline)) void fn_009c3320(X86 *RECOMP_CTX c) {
    {   /* 009c3320 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c3325u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9c3320u; recomp_jump(c, 0x9c3325u); return;
}
__attribute__((noinline)) void fn_009c3325(X86 *RECOMP_CTX c) {
    wr32(0xae56c0u, (uint32_t)(c->r[0]));  /* 009c3325 MOV dword ptr [0xae56c0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c332a RET */
}
__attribute__((noinline)) void fn_009c3330(X86 *RECOMP_CTX c) {
    {   /* 009c3330 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c3335u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9c3330u; recomp_jump(c, 0x9c3335u); return;
}
__attribute__((noinline)) void fn_009c3335(X86 *RECOMP_CTX c) {
    wr32(0xae5700u, (uint32_t)(c->r[0]));  /* 009c3335 MOV dword ptr [0xae5700],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c333a RET */
}
__attribute__((noinline)) void fn_009c3340(X86 *RECOMP_CTX c) {
    {   /* 009c3340 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c3345u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9c3340u; recomp_jump(c, 0x9c3345u); return;
}
__attribute__((noinline)) void fn_009c3345(X86 *RECOMP_CTX c) {
    wr32(0xae56b8u, (uint32_t)(c->r[0]));  /* 009c3345 MOV dword ptr [0xae56b8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c334a RET */
}
__attribute__((noinline)) void fn_009c3350(X86 *RECOMP_CTX c) {
    {   /* 009c3350 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c3355u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9c3350u; recomp_jump(c, 0x9c3355u); return;
}
__attribute__((noinline)) void fn_009c3355(X86 *RECOMP_CTX c) {
    wr32(0xae56d8u, (uint32_t)(c->r[0]));  /* 009c3355 MOV dword ptr [0xae56d8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c335a RET */
}
__attribute__((noinline)) void fn_009c3360(X86 *RECOMP_CTX c) {
    {   /* 009c3360 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c3365u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9c3360u; recomp_jump(c, 0x9c3365u); return;
}
__attribute__((noinline)) void fn_009c3365(X86 *RECOMP_CTX c) {
    wr32(0xae56e8u, (uint32_t)(c->r[0]));  /* 009c3365 MOV dword ptr [0xae56e8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c336a RET */
}
__attribute__((noinline)) void fn_009c3370(X86 *RECOMP_CTX c) {
    {   /* 009c3370 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c3375u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9c3370u; recomp_jump(c, 0x9c3375u); return;
}
__attribute__((noinline)) void fn_009c3375(X86 *RECOMP_CTX c) {
    wr32(0xae56e4u, (uint32_t)(c->r[0]));  /* 009c3375 MOV dword ptr [0xae56e4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c337a RET */
}
__attribute__((noinline)) void fn_009c3380(X86 *RECOMP_CTX c) {
    {   /* 009c3380 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c3385u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9c3380u; recomp_jump(c, 0x9c3385u); return;
}
__attribute__((noinline)) void fn_009c3385(X86 *RECOMP_CTX c) {
    wr32(0xae56ecu, (uint32_t)(c->r[0]));  /* 009c3385 MOV dword ptr [0xae56ec],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c338a RET */
}
__attribute__((noinline)) void fn_009c3390(X86 *RECOMP_CTX c) {
    {   /* 009c3390 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c3395u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9c3390u; recomp_jump(c, 0x9c3395u); return;
}
__attribute__((noinline)) void fn_009c3395(X86 *RECOMP_CTX c) {
    wr32(0xae56e0u, (uint32_t)(c->r[0]));  /* 009c3395 MOV dword ptr [0xae56e0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c339a RET */
}
__attribute__((noinline)) void fn_009c33a0(X86 *RECOMP_CTX c) {
    {   /* 009c33a0 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c33a5u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9c33a0u; recomp_jump(c, 0x9c33a5u); return;
}
__attribute__((noinline)) void fn_009c33a5(X86 *RECOMP_CTX c) {
    wr32(0xae56c8u, (uint32_t)(c->r[0]));  /* 009c33a5 MOV dword ptr [0xae56c8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c33aa RET */
}
__attribute__((noinline)) void fn_009c33b0(X86 *RECOMP_CTX c) {
    {   /* 009c33b0 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c33b5u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9c33b0u; recomp_jump(c, 0x9c33b5u); return;
}
__attribute__((noinline)) void fn_009c33b5(X86 *RECOMP_CTX c) {
    wr32(0xae56f4u, (uint32_t)(c->r[0]));  /* 009c33b5 MOV dword ptr [0xae56f4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c33ba RET */
}
__attribute__((noinline)) void fn_009c33c0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae56fcu;  /* 009c33c0 MOV ECX,0xae56fc */
    c->eip = 0x9c33c5u; recomp_jump(c, 0x6f0c20u); return;  /* 009c33c5 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009c33d0(X86 *RECOMP_CTX c) {
    {   /* 009c33d0 PUSH 0x67b8a0 */
        uint32_t v_ = 0x67b8a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c33d5 PUSH 0x52434f43 */
        uint32_t v_ = 0x52434f43u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c33da CALL 0x677370 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c33dfu);
        recomp_call(c, 0x677370u);
    }
    c->eip = 0x9c33dau; recomp_jump(c, 0x9c33dfu); return;
}
__attribute__((noinline)) void fn_009c33df(X86 *RECOMP_CTX c) {
    {   /* 009c33df ADD ESP,0x8 */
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
    wr8(0xae56d4u, (uint8_t)((uint8_t)c->r[0]));  /* 009c33e2 MOV byte ptr [0xae56d4],AL */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c33e7 RET */
}
__attribute__((noinline)) void fn_009c33f0(X86 *RECOMP_CTX c) {
    {   /* 009c33f0 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c33f5u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9c33f0u; recomp_jump(c, 0x9c33f5u); return;
}
__attribute__((noinline)) void fn_009c33f5(X86 *RECOMP_CTX c) {
    wr32(0xae572cu, (uint32_t)(c->r[0]));  /* 009c33f5 MOV dword ptr [0xae572c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c33fa RET */
}
__attribute__((noinline)) void fn_009c3400(X86 *RECOMP_CTX c) {
    {   /* 009c3400 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c3405u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9c3400u; recomp_jump(c, 0x9c3405u); return;
}
__attribute__((noinline)) void fn_009c3405(X86 *RECOMP_CTX c) {
    wr32(0xae5710u, (uint32_t)(c->r[0]));  /* 009c3405 MOV dword ptr [0xae5710],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c340a RET */
}
__attribute__((noinline)) void fn_009c3410(X86 *RECOMP_CTX c) {
    {   /* 009c3410 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c3415u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9c3410u; recomp_jump(c, 0x9c3415u); return;
}
__attribute__((noinline)) void fn_009c3415(X86 *RECOMP_CTX c) {
    wr32(0xae5728u, (uint32_t)(c->r[0]));  /* 009c3415 MOV dword ptr [0xae5728],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c341a RET */
}
__attribute__((noinline)) void fn_009c3420(X86 *RECOMP_CTX c) {
    {   /* 009c3420 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c3425u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9c3420u; recomp_jump(c, 0x9c3425u); return;
}
__attribute__((noinline)) void fn_009c3425(X86 *RECOMP_CTX c) {
    wr32(0xae5750u, (uint32_t)(c->r[0]));  /* 009c3425 MOV dword ptr [0xae5750],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c342a RET */
}
__attribute__((noinline)) void fn_009c3430(X86 *RECOMP_CTX c) {
    {   /* 009c3430 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c3435u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9c3430u; recomp_jump(c, 0x9c3435u); return;
}
__attribute__((noinline)) void fn_009c3435(X86 *RECOMP_CTX c) {
    wr32(0xae5734u, (uint32_t)(c->r[0]));  /* 009c3435 MOV dword ptr [0xae5734],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c343a RET */
}
__attribute__((noinline)) void fn_009c3440(X86 *RECOMP_CTX c) {
    {   /* 009c3440 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c3445u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9c3440u; recomp_jump(c, 0x9c3445u); return;
}
__attribute__((noinline)) void fn_009c3445(X86 *RECOMP_CTX c) {
    wr32(0xae570cu, (uint32_t)(c->r[0]));  /* 009c3445 MOV dword ptr [0xae570c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c344a RET */
}
__attribute__((noinline)) void fn_009c3450(X86 *RECOMP_CTX c) {
    {   /* 009c3450 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c3455u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9c3450u; recomp_jump(c, 0x9c3455u); return;
}
__attribute__((noinline)) void fn_009c3455(X86 *RECOMP_CTX c) {
    wr32(0xae575cu, (uint32_t)(c->r[0]));  /* 009c3455 MOV dword ptr [0xae575c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c345a RET */
}
__attribute__((noinline)) void fn_009c3460(X86 *RECOMP_CTX c) {
    {   /* 009c3460 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c3465u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9c3460u; recomp_jump(c, 0x9c3465u); return;
}
__attribute__((noinline)) void fn_009c3465(X86 *RECOMP_CTX c) {
    wr32(0xae5718u, (uint32_t)(c->r[0]));  /* 009c3465 MOV dword ptr [0xae5718],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c346a RET */
}
__attribute__((noinline)) void fn_009c3470(X86 *RECOMP_CTX c) {
    {   /* 009c3470 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c3475u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9c3470u; recomp_jump(c, 0x9c3475u); return;
}
__attribute__((noinline)) void fn_009c3475(X86 *RECOMP_CTX c) {
    wr32(0xae5720u, (uint32_t)(c->r[0]));  /* 009c3475 MOV dword ptr [0xae5720],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c347a RET */
}
__attribute__((noinline)) void fn_009c3480(X86 *RECOMP_CTX c) {
    {   /* 009c3480 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c3485u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9c3480u; recomp_jump(c, 0x9c3485u); return;
}
__attribute__((noinline)) void fn_009c3485(X86 *RECOMP_CTX c) {
    wr32(0xae5760u, (uint32_t)(c->r[0]));  /* 009c3485 MOV dword ptr [0xae5760],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c348a RET */
}
__attribute__((noinline)) void fn_009c3490(X86 *RECOMP_CTX c) {
    {   /* 009c3490 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c3495u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9c3490u; recomp_jump(c, 0x9c3495u); return;
}
__attribute__((noinline)) void fn_009c3495(X86 *RECOMP_CTX c) {
    wr32(0xae5748u, (uint32_t)(c->r[0]));  /* 009c3495 MOV dword ptr [0xae5748],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c349a RET */
}
__attribute__((noinline)) void fn_009c34a0(X86 *RECOMP_CTX c) {
    {   /* 009c34a0 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c34a5u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9c34a0u; recomp_jump(c, 0x9c34a5u); return;
}
__attribute__((noinline)) void fn_009c34a5(X86 *RECOMP_CTX c) {
    wr32(0xae571cu, (uint32_t)(c->r[0]));  /* 009c34a5 MOV dword ptr [0xae571c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c34aa RET */
}
__attribute__((noinline)) void fn_009c34b0(X86 *RECOMP_CTX c) {
    {   /* 009c34b0 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c34b5u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9c34b0u; recomp_jump(c, 0x9c34b5u); return;
}
__attribute__((noinline)) void fn_009c34b5(X86 *RECOMP_CTX c) {
    wr32(0xae5758u, (uint32_t)(c->r[0]));  /* 009c34b5 MOV dword ptr [0xae5758],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c34ba RET */
}
__attribute__((noinline)) void fn_009c34c0(X86 *RECOMP_CTX c) {
    {   /* 009c34c0 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c34c5u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9c34c0u; recomp_jump(c, 0x9c34c5u); return;
}
__attribute__((noinline)) void fn_009c34c5(X86 *RECOMP_CTX c) {
    wr32(0xae5714u, (uint32_t)(c->r[0]));  /* 009c34c5 MOV dword ptr [0xae5714],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c34ca RET */
}
__attribute__((noinline)) void fn_009c34d0(X86 *RECOMP_CTX c) {
    {   /* 009c34d0 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c34d5u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9c34d0u; recomp_jump(c, 0x9c34d5u); return;
}
__attribute__((noinline)) void fn_009c34d5(X86 *RECOMP_CTX c) {
    wr32(0xae5730u, (uint32_t)(c->r[0]));  /* 009c34d5 MOV dword ptr [0xae5730],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c34da RET */
}
__attribute__((noinline)) void fn_009c34e0(X86 *RECOMP_CTX c) {
    {   /* 009c34e0 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c34e5u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9c34e0u; recomp_jump(c, 0x9c34e5u); return;
}
__attribute__((noinline)) void fn_009c34e5(X86 *RECOMP_CTX c) {
    wr32(0xae5740u, (uint32_t)(c->r[0]));  /* 009c34e5 MOV dword ptr [0xae5740],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c34ea RET */
}
__attribute__((noinline)) void fn_009c34f0(X86 *RECOMP_CTX c) {
    {   /* 009c34f0 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c34f5u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9c34f0u; recomp_jump(c, 0x9c34f5u); return;
}
__attribute__((noinline)) void fn_009c34f5(X86 *RECOMP_CTX c) {
    wr32(0xae573cu, (uint32_t)(c->r[0]));  /* 009c34f5 MOV dword ptr [0xae573c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c34fa RET */
}
__attribute__((noinline)) void fn_009c3500(X86 *RECOMP_CTX c) {
    {   /* 009c3500 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c3505u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9c3500u; recomp_jump(c, 0x9c3505u); return;
}
__attribute__((noinline)) void fn_009c3505(X86 *RECOMP_CTX c) {
    wr32(0xae5744u, (uint32_t)(c->r[0]));  /* 009c3505 MOV dword ptr [0xae5744],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c350a RET */
}
__attribute__((noinline)) void fn_009c3510(X86 *RECOMP_CTX c) {
    {   /* 009c3510 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c3515u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9c3510u; recomp_jump(c, 0x9c3515u); return;
}
__attribute__((noinline)) void fn_009c3515(X86 *RECOMP_CTX c) {
    wr32(0xae5738u, (uint32_t)(c->r[0]));  /* 009c3515 MOV dword ptr [0xae5738],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c351a RET */
}
__attribute__((noinline)) void fn_009c3520(X86 *RECOMP_CTX c) {
    {   /* 009c3520 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c3525u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9c3520u; recomp_jump(c, 0x9c3525u); return;
}
__attribute__((noinline)) void fn_009c3525(X86 *RECOMP_CTX c) {
    wr32(0xae5724u, (uint32_t)(c->r[0]));  /* 009c3525 MOV dword ptr [0xae5724],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c352a RET */
}
__attribute__((noinline)) void fn_009c3530(X86 *RECOMP_CTX c) {
    {   /* 009c3530 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c3535u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9c3530u; recomp_jump(c, 0x9c3535u); return;
}
__attribute__((noinline)) void fn_009c3535(X86 *RECOMP_CTX c) {
    wr32(0xae574cu, (uint32_t)(c->r[0]));  /* 009c3535 MOV dword ptr [0xae574c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c353a RET */
}
__attribute__((noinline)) void fn_009c3540(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae5754u;  /* 009c3540 MOV ECX,0xae5754 */
    c->eip = 0x9c3545u; recomp_jump(c, 0x6f0c20u); return;  /* 009c3545 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009c3550(X86 *RECOMP_CTX c) {
    {   /* 009c3550 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c3555u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9c3550u; recomp_jump(c, 0x9c3555u); return;
}
__attribute__((noinline)) void fn_009c3555(X86 *RECOMP_CTX c) {
    wr32(0xae5784u, (uint32_t)(c->r[0]));  /* 009c3555 MOV dword ptr [0xae5784],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c355a RET */
}
__attribute__((noinline)) void fn_009c3560(X86 *RECOMP_CTX c) {
    {   /* 009c3560 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c3565u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9c3560u; recomp_jump(c, 0x9c3565u); return;
}
__attribute__((noinline)) void fn_009c3565(X86 *RECOMP_CTX c) {
    wr32(0xae5768u, (uint32_t)(c->r[0]));  /* 009c3565 MOV dword ptr [0xae5768],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c356a RET */
}
__attribute__((noinline)) void fn_009c3570(X86 *RECOMP_CTX c) {
    {   /* 009c3570 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c3575u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9c3570u; recomp_jump(c, 0x9c3575u); return;
}
__attribute__((noinline)) void fn_009c3575(X86 *RECOMP_CTX c) {
    wr32(0xae5780u, (uint32_t)(c->r[0]));  /* 009c3575 MOV dword ptr [0xae5780],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c357a RET */
}
__attribute__((noinline)) void fn_009c3580(X86 *RECOMP_CTX c) {
    {   /* 009c3580 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c3585u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9c3580u; recomp_jump(c, 0x9c3585u); return;
}
__attribute__((noinline)) void fn_009c3585(X86 *RECOMP_CTX c) {
    wr32(0xae57acu, (uint32_t)(c->r[0]));  /* 009c3585 MOV dword ptr [0xae57ac],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c358a RET */
}
__attribute__((noinline)) void fn_009c3590(X86 *RECOMP_CTX c) {
    {   /* 009c3590 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c3595u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9c3590u; recomp_jump(c, 0x9c3595u); return;
}
__attribute__((noinline)) void fn_009c3595(X86 *RECOMP_CTX c) {
    wr32(0xae578cu, (uint32_t)(c->r[0]));  /* 009c3595 MOV dword ptr [0xae578c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c359a RET */
}
__attribute__((noinline)) void fn_009c35a0(X86 *RECOMP_CTX c) {
    {   /* 009c35a0 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c35a5u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9c35a0u; recomp_jump(c, 0x9c35a5u); return;
}
__attribute__((noinline)) void fn_009c35a5(X86 *RECOMP_CTX c) {
    wr32(0xae5764u, (uint32_t)(c->r[0]));  /* 009c35a5 MOV dword ptr [0xae5764],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c35aa RET */
}
__attribute__((noinline)) void fn_009c35b0(X86 *RECOMP_CTX c) {
    {   /* 009c35b0 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c35b5u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9c35b0u; recomp_jump(c, 0x9c35b5u); return;
}
__attribute__((noinline)) void fn_009c35b5(X86 *RECOMP_CTX c) {
    wr32(0xae57b8u, (uint32_t)(c->r[0]));  /* 009c35b5 MOV dword ptr [0xae57b8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c35ba RET */
}
__attribute__((noinline)) void fn_009c35c0(X86 *RECOMP_CTX c) {
    {   /* 009c35c0 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c35c5u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9c35c0u; recomp_jump(c, 0x9c35c5u); return;
}
__attribute__((noinline)) void fn_009c35c5(X86 *RECOMP_CTX c) {
    wr32(0xae5770u, (uint32_t)(c->r[0]));  /* 009c35c5 MOV dword ptr [0xae5770],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c35ca RET */
}
__attribute__((noinline)) void fn_009c35d0(X86 *RECOMP_CTX c) {
    {   /* 009c35d0 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c35d5u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9c35d0u; recomp_jump(c, 0x9c35d5u); return;
}
__attribute__((noinline)) void fn_009c35d5(X86 *RECOMP_CTX c) {
    wr32(0xae5778u, (uint32_t)(c->r[0]));  /* 009c35d5 MOV dword ptr [0xae5778],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c35da RET */
}
__attribute__((noinline)) void fn_009c35e0(X86 *RECOMP_CTX c) {
    {   /* 009c35e0 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c35e5u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9c35e0u; recomp_jump(c, 0x9c35e5u); return;
}
__attribute__((noinline)) void fn_009c35e5(X86 *RECOMP_CTX c) {
    wr32(0xae57bcu, (uint32_t)(c->r[0]));  /* 009c35e5 MOV dword ptr [0xae57bc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c35ea RET */
}
__attribute__((noinline)) void fn_009c35f0(X86 *RECOMP_CTX c) {
    {   /* 009c35f0 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c35f5u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9c35f0u; recomp_jump(c, 0x9c35f5u); return;
}
__attribute__((noinline)) void fn_009c35f5(X86 *RECOMP_CTX c) {
    wr32(0xae57a4u, (uint32_t)(c->r[0]));  /* 009c35f5 MOV dword ptr [0xae57a4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c35fa RET */
}
__attribute__((noinline)) void fn_009c3600(X86 *RECOMP_CTX c) {
    {   /* 009c3600 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c3605u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9c3600u; recomp_jump(c, 0x9c3605u); return;
}
__attribute__((noinline)) void fn_009c3605(X86 *RECOMP_CTX c) {
    wr32(0xae5774u, (uint32_t)(c->r[0]));  /* 009c3605 MOV dword ptr [0xae5774],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c360a RET */
}
__attribute__((noinline)) void fn_009c3610(X86 *RECOMP_CTX c) {
    {   /* 009c3610 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c3615u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9c3610u; recomp_jump(c, 0x9c3615u); return;
}
__attribute__((noinline)) void fn_009c3615(X86 *RECOMP_CTX c) {
    wr32(0xae57b4u, (uint32_t)(c->r[0]));  /* 009c3615 MOV dword ptr [0xae57b4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c361a RET */
}
__attribute__((noinline)) void fn_009c3620(X86 *RECOMP_CTX c) {
    {   /* 009c3620 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c3625u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9c3620u; recomp_jump(c, 0x9c3625u); return;
}
__attribute__((noinline)) void fn_009c3625(X86 *RECOMP_CTX c) {
    wr32(0xae576cu, (uint32_t)(c->r[0]));  /* 009c3625 MOV dword ptr [0xae576c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c362a RET */
}
__attribute__((noinline)) void fn_009c3630(X86 *RECOMP_CTX c) {
    {   /* 009c3630 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c3635u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9c3630u; recomp_jump(c, 0x9c3635u); return;
}
__attribute__((noinline)) void fn_009c3635(X86 *RECOMP_CTX c) {
    wr32(0xae5788u, (uint32_t)(c->r[0]));  /* 009c3635 MOV dword ptr [0xae5788],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c363a RET */
}
__attribute__((noinline)) void fn_009c3640(X86 *RECOMP_CTX c) {
    {   /* 009c3640 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c3645u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9c3640u; recomp_jump(c, 0x9c3645u); return;
}
__attribute__((noinline)) void fn_009c3645(X86 *RECOMP_CTX c) {
    wr32(0xae5798u, (uint32_t)(c->r[0]));  /* 009c3645 MOV dword ptr [0xae5798],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c364a RET */
}
__attribute__((noinline)) void fn_009c3650(X86 *RECOMP_CTX c) {
    {   /* 009c3650 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c3655u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9c3650u; recomp_jump(c, 0x9c3655u); return;
}
__attribute__((noinline)) void fn_009c3655(X86 *RECOMP_CTX c) {
    wr32(0xae5794u, (uint32_t)(c->r[0]));  /* 009c3655 MOV dword ptr [0xae5794],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c365a RET */
}
__attribute__((noinline)) void fn_009c3660(X86 *RECOMP_CTX c) {
    {   /* 009c3660 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c3665u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9c3660u; recomp_jump(c, 0x9c3665u); return;
}
__attribute__((noinline)) void fn_009c3665(X86 *RECOMP_CTX c) {
    wr32(0xae57a0u, (uint32_t)(c->r[0]));  /* 009c3665 MOV dword ptr [0xae57a0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c366a RET */
}
__attribute__((noinline)) void fn_009c3670(X86 *RECOMP_CTX c) {
    {   /* 009c3670 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c3675u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9c3670u; recomp_jump(c, 0x9c3675u); return;
}
__attribute__((noinline)) void fn_009c3675(X86 *RECOMP_CTX c) {
    wr32(0xae5790u, (uint32_t)(c->r[0]));  /* 009c3675 MOV dword ptr [0xae5790],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c367a RET */
}
__attribute__((noinline)) void fn_009c3680(X86 *RECOMP_CTX c) {
    {   /* 009c3680 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c3685u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9c3680u; recomp_jump(c, 0x9c3685u); return;
}
__attribute__((noinline)) void fn_009c3685(X86 *RECOMP_CTX c) {
    wr32(0xae577cu, (uint32_t)(c->r[0]));  /* 009c3685 MOV dword ptr [0xae577c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c368a RET */
}
__attribute__((noinline)) void fn_009c3690(X86 *RECOMP_CTX c) {
    {   /* 009c3690 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c3695u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9c3690u; recomp_jump(c, 0x9c3695u); return;
}
__attribute__((noinline)) void fn_009c3695(X86 *RECOMP_CTX c) {
    wr32(0xae57a8u, (uint32_t)(c->r[0]));  /* 009c3695 MOV dword ptr [0xae57a8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c369a RET */
}
__attribute__((noinline)) void fn_009c36a0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae57b0u;  /* 009c36a0 MOV ECX,0xae57b0 */
    c->eip = 0x9c36a5u; recomp_jump(c, 0x6f0c20u); return;  /* 009c36a5 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009c36b0(X86 *RECOMP_CTX c) {
    {   /* 009c36b0 PUSH 0x67be00 */
        uint32_t v_ = 0x67be00u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c36b5 PUSH 0x55484f43 */
        uint32_t v_ = 0x55484f43u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c36ba CALL 0x677370 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c36bfu);
        recomp_call(c, 0x677370u);
    }
    c->eip = 0x9c36bau; recomp_jump(c, 0x9c36bfu); return;
}
__attribute__((noinline)) void fn_009c36bf(X86 *RECOMP_CTX c) {
    {   /* 009c36bf ADD ESP,0x8 */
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
    wr8(0xae579cu, (uint8_t)((uint8_t)c->r[0]));  /* 009c36c2 MOV byte ptr [0xae579c],AL */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c36c7 RET */
}
__attribute__((noinline)) void fn_009c36d0(X86 *RECOMP_CTX c) {
    {   /* 009c36d0 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c36d5u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9c36d0u; recomp_jump(c, 0x9c36d5u); return;
}
__attribute__((noinline)) void fn_009c36d5(X86 *RECOMP_CTX c) {
    wr32(0xae57e0u, (uint32_t)(c->r[0]));  /* 009c36d5 MOV dword ptr [0xae57e0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c36da RET */
}
__attribute__((noinline)) void fn_009c36e0(X86 *RECOMP_CTX c) {
    {   /* 009c36e0 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c36e5u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9c36e0u; recomp_jump(c, 0x9c36e5u); return;
}
__attribute__((noinline)) void fn_009c36e5(X86 *RECOMP_CTX c) {
    wr32(0xae57c4u, (uint32_t)(c->r[0]));  /* 009c36e5 MOV dword ptr [0xae57c4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c36ea RET */
}
__attribute__((noinline)) void fn_009c36f0(X86 *RECOMP_CTX c) {
    {   /* 009c36f0 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c36f5u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9c36f0u; recomp_jump(c, 0x9c36f5u); return;
}
__attribute__((noinline)) void fn_009c36f5(X86 *RECOMP_CTX c) {
    wr32(0xae57dcu, (uint32_t)(c->r[0]));  /* 009c36f5 MOV dword ptr [0xae57dc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c36fa RET */
}
__attribute__((noinline)) void fn_009c3700(X86 *RECOMP_CTX c) {
    {   /* 009c3700 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c3705u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9c3700u; recomp_jump(c, 0x9c3705u); return;
}
__attribute__((noinline)) void fn_009c3705(X86 *RECOMP_CTX c) {
    wr32(0xae5804u, (uint32_t)(c->r[0]));  /* 009c3705 MOV dword ptr [0xae5804],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c370a RET */
}
__attribute__((noinline)) void fn_009c3710(X86 *RECOMP_CTX c) {
    {   /* 009c3710 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c3715u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9c3710u; recomp_jump(c, 0x9c3715u); return;
}
__attribute__((noinline)) void fn_009c3715(X86 *RECOMP_CTX c) {
    wr32(0xae57e8u, (uint32_t)(c->r[0]));  /* 009c3715 MOV dword ptr [0xae57e8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c371a RET */
}
__attribute__((noinline)) void fn_009c3720(X86 *RECOMP_CTX c) {
    {   /* 009c3720 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c3725u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9c3720u; recomp_jump(c, 0x9c3725u); return;
}
__attribute__((noinline)) void fn_009c3725(X86 *RECOMP_CTX c) {
    wr32(0xae57c0u, (uint32_t)(c->r[0]));  /* 009c3725 MOV dword ptr [0xae57c0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c372a RET */
}
__attribute__((noinline)) void fn_009c3730(X86 *RECOMP_CTX c) {
    {   /* 009c3730 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c3735u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9c3730u; recomp_jump(c, 0x9c3735u); return;
}
__attribute__((noinline)) void fn_009c3735(X86 *RECOMP_CTX c) {
    wr32(0xae5810u, (uint32_t)(c->r[0]));  /* 009c3735 MOV dword ptr [0xae5810],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c373a RET */
}
__attribute__((noinline)) void fn_009c3740(X86 *RECOMP_CTX c) {
    {   /* 009c3740 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c3745u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9c3740u; recomp_jump(c, 0x9c3745u); return;
}
__attribute__((noinline)) void fn_009c3745(X86 *RECOMP_CTX c) {
    wr32(0xae57ccu, (uint32_t)(c->r[0]));  /* 009c3745 MOV dword ptr [0xae57cc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c374a RET */
}
__attribute__((noinline)) void fn_009c3750(X86 *RECOMP_CTX c) {
    {   /* 009c3750 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c3755u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9c3750u; recomp_jump(c, 0x9c3755u); return;
}
__attribute__((noinline)) void fn_009c3755(X86 *RECOMP_CTX c) {
    wr32(0xae57d4u, (uint32_t)(c->r[0]));  /* 009c3755 MOV dword ptr [0xae57d4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c375a RET */
}
__attribute__((noinline)) void fn_009c3760(X86 *RECOMP_CTX c) {
    {   /* 009c3760 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c3765u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9c3760u; recomp_jump(c, 0x9c3765u); return;
}
__attribute__((noinline)) void fn_009c3765(X86 *RECOMP_CTX c) {
    wr32(0xae5814u, (uint32_t)(c->r[0]));  /* 009c3765 MOV dword ptr [0xae5814],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c376a RET */
}
__attribute__((noinline)) void fn_009c3770(X86 *RECOMP_CTX c) {
    {   /* 009c3770 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c3775u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9c3770u; recomp_jump(c, 0x9c3775u); return;
}
__attribute__((noinline)) void fn_009c3775(X86 *RECOMP_CTX c) {
    wr32(0xae57fcu, (uint32_t)(c->r[0]));  /* 009c3775 MOV dword ptr [0xae57fc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c377a RET */
}
__attribute__((noinline)) void fn_009c3780(X86 *RECOMP_CTX c) {
    {   /* 009c3780 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c3785u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9c3780u; recomp_jump(c, 0x9c3785u); return;
}
__attribute__((noinline)) void fn_009c3785(X86 *RECOMP_CTX c) {
    wr32(0xae57d0u, (uint32_t)(c->r[0]));  /* 009c3785 MOV dword ptr [0xae57d0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c378a RET */
}
__attribute__((noinline)) void fn_009c3790(X86 *RECOMP_CTX c) {
    {   /* 009c3790 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c3795u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9c3790u; recomp_jump(c, 0x9c3795u); return;
}
__attribute__((noinline)) void fn_009c3795(X86 *RECOMP_CTX c) {
    wr32(0xae580cu, (uint32_t)(c->r[0]));  /* 009c3795 MOV dword ptr [0xae580c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c379a RET */
}
__attribute__((noinline)) void fn_009c37a0(X86 *RECOMP_CTX c) {
    {   /* 009c37a0 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c37a5u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9c37a0u; recomp_jump(c, 0x9c37a5u); return;
}
__attribute__((noinline)) void fn_009c37a5(X86 *RECOMP_CTX c) {
    wr32(0xae57c8u, (uint32_t)(c->r[0]));  /* 009c37a5 MOV dword ptr [0xae57c8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c37aa RET */
}
__attribute__((noinline)) void fn_009c37b0(X86 *RECOMP_CTX c) {
    {   /* 009c37b0 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c37b5u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9c37b0u; recomp_jump(c, 0x9c37b5u); return;
}
__attribute__((noinline)) void fn_009c37b5(X86 *RECOMP_CTX c) {
    wr32(0xae57e4u, (uint32_t)(c->r[0]));  /* 009c37b5 MOV dword ptr [0xae57e4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c37ba RET */
}
__attribute__((noinline)) void fn_009c37c0(X86 *RECOMP_CTX c) {
    {   /* 009c37c0 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c37c5u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9c37c0u; recomp_jump(c, 0x9c37c5u); return;
}
__attribute__((noinline)) void fn_009c37c5(X86 *RECOMP_CTX c) {
    wr32(0xae57f4u, (uint32_t)(c->r[0]));  /* 009c37c5 MOV dword ptr [0xae57f4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c37ca RET */
}
__attribute__((noinline)) void fn_009c37d0(X86 *RECOMP_CTX c) {
    {   /* 009c37d0 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c37d5u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9c37d0u; recomp_jump(c, 0x9c37d5u); return;
}
__attribute__((noinline)) void fn_009c37d5(X86 *RECOMP_CTX c) {
    wr32(0xae57f0u, (uint32_t)(c->r[0]));  /* 009c37d5 MOV dword ptr [0xae57f0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c37da RET */
}
__attribute__((noinline)) void fn_009c37e0(X86 *RECOMP_CTX c) {
    {   /* 009c37e0 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c37e5u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9c37e0u; recomp_jump(c, 0x9c37e5u); return;
}
__attribute__((noinline)) void fn_009c37e5(X86 *RECOMP_CTX c) {
    wr32(0xae57f8u, (uint32_t)(c->r[0]));  /* 009c37e5 MOV dword ptr [0xae57f8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c37ea RET */
}
__attribute__((noinline)) void fn_009c37f0(X86 *RECOMP_CTX c) {
    {   /* 009c37f0 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c37f5u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9c37f0u; recomp_jump(c, 0x9c37f5u); return;
}
__attribute__((noinline)) void fn_009c37f5(X86 *RECOMP_CTX c) {
    wr32(0xae57ecu, (uint32_t)(c->r[0]));  /* 009c37f5 MOV dword ptr [0xae57ec],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c37fa RET */
}
__attribute__((noinline)) void fn_009c3800(X86 *RECOMP_CTX c) {
    {   /* 009c3800 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c3805u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9c3800u; recomp_jump(c, 0x9c3805u); return;
}
__attribute__((noinline)) void fn_009c3805(X86 *RECOMP_CTX c) {
    wr32(0xae57d8u, (uint32_t)(c->r[0]));  /* 009c3805 MOV dword ptr [0xae57d8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c380a RET */
}
__attribute__((noinline)) void fn_009c3810(X86 *RECOMP_CTX c) {
    {   /* 009c3810 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c3815u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9c3810u; recomp_jump(c, 0x9c3815u); return;
}
__attribute__((noinline)) void fn_009c3815(X86 *RECOMP_CTX c) {
    wr32(0xae5800u, (uint32_t)(c->r[0]));  /* 009c3815 MOV dword ptr [0xae5800],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c381a RET */
}
__attribute__((noinline)) void fn_009c3820(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae5808u;  /* 009c3820 MOV ECX,0xae5808 */
    c->eip = 0x9c3825u; recomp_jump(c, 0x6f0c20u); return;  /* 009c3825 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009c3830(X86 *RECOMP_CTX c) {
    {   /* 009c3830 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c3835u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9c3830u; recomp_jump(c, 0x9c3835u); return;
}
__attribute__((noinline)) void fn_009c3835(X86 *RECOMP_CTX c) {
    wr32(0xae5838u, (uint32_t)(c->r[0]));  /* 009c3835 MOV dword ptr [0xae5838],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c383a RET */
}
__attribute__((noinline)) void fn_009c3840(X86 *RECOMP_CTX c) {
    {   /* 009c3840 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c3845u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9c3840u; recomp_jump(c, 0x9c3845u); return;
}
__attribute__((noinline)) void fn_009c3845(X86 *RECOMP_CTX c) {
    wr32(0xae581cu, (uint32_t)(c->r[0]));  /* 009c3845 MOV dword ptr [0xae581c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c384a RET */
}
__attribute__((noinline)) void fn_009c3850(X86 *RECOMP_CTX c) {
    {   /* 009c3850 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c3855u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9c3850u; recomp_jump(c, 0x9c3855u); return;
}
__attribute__((noinline)) void fn_009c3855(X86 *RECOMP_CTX c) {
    wr32(0xae5834u, (uint32_t)(c->r[0]));  /* 009c3855 MOV dword ptr [0xae5834],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c385a RET */
}
__attribute__((noinline)) void fn_009c3860(X86 *RECOMP_CTX c) {
    {   /* 009c3860 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c3865u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9c3860u; recomp_jump(c, 0x9c3865u); return;
}
__attribute__((noinline)) void fn_009c3865(X86 *RECOMP_CTX c) {
    wr32(0xae5860u, (uint32_t)(c->r[0]));  /* 009c3865 MOV dword ptr [0xae5860],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c386a RET */
}
__attribute__((noinline)) void fn_009c3870(X86 *RECOMP_CTX c) {
    {   /* 009c3870 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c3875u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9c3870u; recomp_jump(c, 0x9c3875u); return;
}
__attribute__((noinline)) void fn_009c3875(X86 *RECOMP_CTX c) {
    wr32(0xae5840u, (uint32_t)(c->r[0]));  /* 009c3875 MOV dword ptr [0xae5840],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c387a RET */
}
__attribute__((noinline)) void fn_009c3880(X86 *RECOMP_CTX c) {
    {   /* 009c3880 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c3885u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9c3880u; recomp_jump(c, 0x9c3885u); return;
}
__attribute__((noinline)) void fn_009c3885(X86 *RECOMP_CTX c) {
    wr32(0xae5818u, (uint32_t)(c->r[0]));  /* 009c3885 MOV dword ptr [0xae5818],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c388a RET */
}
__attribute__((noinline)) void fn_009c3890(X86 *RECOMP_CTX c) {
    {   /* 009c3890 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c3895u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9c3890u; recomp_jump(c, 0x9c3895u); return;
}
__attribute__((noinline)) void fn_009c3895(X86 *RECOMP_CTX c) {
    wr32(0xae586cu, (uint32_t)(c->r[0]));  /* 009c3895 MOV dword ptr [0xae586c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c389a RET */
}
__attribute__((noinline)) void fn_009c38a0(X86 *RECOMP_CTX c) {
    {   /* 009c38a0 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c38a5u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9c38a0u; recomp_jump(c, 0x9c38a5u); return;
}
__attribute__((noinline)) void fn_009c38a5(X86 *RECOMP_CTX c) {
    wr32(0xae5824u, (uint32_t)(c->r[0]));  /* 009c38a5 MOV dword ptr [0xae5824],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c38aa RET */
}
__attribute__((noinline)) void fn_009c38b0(X86 *RECOMP_CTX c) {
    {   /* 009c38b0 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c38b5u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9c38b0u; recomp_jump(c, 0x9c38b5u); return;
}
__attribute__((noinline)) void fn_009c38b5(X86 *RECOMP_CTX c) {
    wr32(0xae582cu, (uint32_t)(c->r[0]));  /* 009c38b5 MOV dword ptr [0xae582c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c38ba RET */
}
__attribute__((noinline)) void fn_009c38c0(X86 *RECOMP_CTX c) {
    {   /* 009c38c0 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c38c5u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9c38c0u; recomp_jump(c, 0x9c38c5u); return;
}
__attribute__((noinline)) void fn_009c38c5(X86 *RECOMP_CTX c) {
    wr32(0xae5870u, (uint32_t)(c->r[0]));  /* 009c38c5 MOV dword ptr [0xae5870],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c38ca RET */
}
__attribute__((noinline)) void fn_009c38d0(X86 *RECOMP_CTX c) {
    {   /* 009c38d0 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c38d5u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9c38d0u; recomp_jump(c, 0x9c38d5u); return;
}
__attribute__((noinline)) void fn_009c38d5(X86 *RECOMP_CTX c) {
    wr32(0xae5858u, (uint32_t)(c->r[0]));  /* 009c38d5 MOV dword ptr [0xae5858],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c38da RET */
}
__attribute__((noinline)) void fn_009c38e0(X86 *RECOMP_CTX c) {
    {   /* 009c38e0 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c38e5u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9c38e0u; recomp_jump(c, 0x9c38e5u); return;
}
__attribute__((noinline)) void fn_009c38e5(X86 *RECOMP_CTX c) {
    wr32(0xae5828u, (uint32_t)(c->r[0]));  /* 009c38e5 MOV dword ptr [0xae5828],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c38ea RET */
}
__attribute__((noinline)) void fn_009c38f0(X86 *RECOMP_CTX c) {
    {   /* 009c38f0 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c38f5u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9c38f0u; recomp_jump(c, 0x9c38f5u); return;
}
__attribute__((noinline)) void fn_009c38f5(X86 *RECOMP_CTX c) {
    wr32(0xae5868u, (uint32_t)(c->r[0]));  /* 009c38f5 MOV dword ptr [0xae5868],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c38fa RET */
}
__attribute__((noinline)) void fn_009c3900(X86 *RECOMP_CTX c) {
    {   /* 009c3900 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c3905u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9c3900u; recomp_jump(c, 0x9c3905u); return;
}
__attribute__((noinline)) void fn_009c3905(X86 *RECOMP_CTX c) {
    wr32(0xae5820u, (uint32_t)(c->r[0]));  /* 009c3905 MOV dword ptr [0xae5820],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c390a RET */
}
__attribute__((noinline)) void fn_009c3910(X86 *RECOMP_CTX c) {
    {   /* 009c3910 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c3915u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9c3910u; recomp_jump(c, 0x9c3915u); return;
}
__attribute__((noinline)) void fn_009c3915(X86 *RECOMP_CTX c) {
    wr32(0xae583cu, (uint32_t)(c->r[0]));  /* 009c3915 MOV dword ptr [0xae583c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c391a RET */
}
__attribute__((noinline)) void fn_009c3920(X86 *RECOMP_CTX c) {
    {   /* 009c3920 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c3925u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9c3920u; recomp_jump(c, 0x9c3925u); return;
}
__attribute__((noinline)) void fn_009c3925(X86 *RECOMP_CTX c) {
    wr32(0xae584cu, (uint32_t)(c->r[0]));  /* 009c3925 MOV dword ptr [0xae584c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c392a RET */
}
__attribute__((noinline)) void fn_009c3930(X86 *RECOMP_CTX c) {
    {   /* 009c3930 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c3935u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9c3930u; recomp_jump(c, 0x9c3935u); return;
}
__attribute__((noinline)) void fn_009c3935(X86 *RECOMP_CTX c) {
    wr32(0xae5848u, (uint32_t)(c->r[0]));  /* 009c3935 MOV dword ptr [0xae5848],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c393a RET */
}
__attribute__((noinline)) void fn_009c3940(X86 *RECOMP_CTX c) {
    {   /* 009c3940 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c3945u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9c3940u; recomp_jump(c, 0x9c3945u); return;
}
__attribute__((noinline)) void fn_009c3945(X86 *RECOMP_CTX c) {
    wr32(0xae5854u, (uint32_t)(c->r[0]));  /* 009c3945 MOV dword ptr [0xae5854],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c394a RET */
}
__attribute__((noinline)) void fn_009c3950(X86 *RECOMP_CTX c) {
    {   /* 009c3950 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c3955u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9c3950u; recomp_jump(c, 0x9c3955u); return;
}
__attribute__((noinline)) void fn_009c3955(X86 *RECOMP_CTX c) {
    wr32(0xae5844u, (uint32_t)(c->r[0]));  /* 009c3955 MOV dword ptr [0xae5844],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c395a RET */
}
__attribute__((noinline)) void fn_009c3960(X86 *RECOMP_CTX c) {
    {   /* 009c3960 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c3965u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9c3960u; recomp_jump(c, 0x9c3965u); return;
}
__attribute__((noinline)) void fn_009c3965(X86 *RECOMP_CTX c) {
    wr32(0xae5830u, (uint32_t)(c->r[0]));  /* 009c3965 MOV dword ptr [0xae5830],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c396a RET */
}
__attribute__((noinline)) void fn_009c3970(X86 *RECOMP_CTX c) {
    {   /* 009c3970 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c3975u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9c3970u; recomp_jump(c, 0x9c3975u); return;
}
__attribute__((noinline)) void fn_009c3975(X86 *RECOMP_CTX c) {
    wr32(0xae585cu, (uint32_t)(c->r[0]));  /* 009c3975 MOV dword ptr [0xae585c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c397a RET */
}
__attribute__((noinline)) void fn_009c3980(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae5864u;  /* 009c3980 MOV ECX,0xae5864 */
    c->eip = 0x9c3985u; recomp_jump(c, 0x6f0c20u); return;  /* 009c3985 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009c3990(X86 *RECOMP_CTX c) {
    {   /* 009c3990 PUSH 0x67c190 */
        uint32_t v_ = 0x67c190u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c3995 PUSH 0x4b524144 */
        uint32_t v_ = 0x4b524144u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c399a CALL 0x677370 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c399fu);
        recomp_call(c, 0x677370u);
    }
    c->eip = 0x9c399au; recomp_jump(c, 0x9c399fu); return;
}
__attribute__((noinline)) void fn_009c399f(X86 *RECOMP_CTX c) {
    {   /* 009c399f ADD ESP,0x8 */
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
    wr8(0xae5850u, (uint8_t)((uint8_t)c->r[0]));  /* 009c39a2 MOV byte ptr [0xae5850],AL */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c39a7 RET */
}
__attribute__((noinline)) void fn_009c39b0(X86 *RECOMP_CTX c) {
    {   /* 009c39b0 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c39b5u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9c39b0u; recomp_jump(c, 0x9c39b5u); return;
}
__attribute__((noinline)) void fn_009c39b5(X86 *RECOMP_CTX c) {
    wr32(0xae5898u, (uint32_t)(c->r[0]));  /* 009c39b5 MOV dword ptr [0xae5898],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c39ba RET */
}
__attribute__((noinline)) void fn_009c39c0(X86 *RECOMP_CTX c) {
    {   /* 009c39c0 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c39c5u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9c39c0u; recomp_jump(c, 0x9c39c5u); return;
}
__attribute__((noinline)) void fn_009c39c5(X86 *RECOMP_CTX c) {
    wr32(0xae587cu, (uint32_t)(c->r[0]));  /* 009c39c5 MOV dword ptr [0xae587c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c39ca RET */
}
__attribute__((noinline)) void fn_009c39d0(X86 *RECOMP_CTX c) {
    {   /* 009c39d0 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c39d5u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9c39d0u; recomp_jump(c, 0x9c39d5u); return;
}
__attribute__((noinline)) void fn_009c39d5(X86 *RECOMP_CTX c) {
    wr32(0xae5894u, (uint32_t)(c->r[0]));  /* 009c39d5 MOV dword ptr [0xae5894],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c39da RET */
}
__attribute__((noinline)) void fn_009c39e0(X86 *RECOMP_CTX c) {
    {   /* 009c39e0 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c39e5u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9c39e0u; recomp_jump(c, 0x9c39e5u); return;
}
__attribute__((noinline)) void fn_009c39e5(X86 *RECOMP_CTX c) {
    wr32(0xae58bcu, (uint32_t)(c->r[0]));  /* 009c39e5 MOV dword ptr [0xae58bc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c39ea RET */
}
__attribute__((noinline)) void fn_009c39f0(X86 *RECOMP_CTX c) {
    {   /* 009c39f0 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c39f5u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9c39f0u; recomp_jump(c, 0x9c39f5u); return;
}
__attribute__((noinline)) void fn_009c39f5(X86 *RECOMP_CTX c) {
    wr32(0xae58a0u, (uint32_t)(c->r[0]));  /* 009c39f5 MOV dword ptr [0xae58a0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c39fa RET */
}
__attribute__((noinline)) void fn_009c3a00(X86 *RECOMP_CTX c) {
    {   /* 009c3a00 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c3a05u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9c3a00u; recomp_jump(c, 0x9c3a05u); return;
}
__attribute__((noinline)) void fn_009c3a05(X86 *RECOMP_CTX c) {
    wr32(0xae5878u, (uint32_t)(c->r[0]));  /* 009c3a05 MOV dword ptr [0xae5878],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c3a0a RET */
}
__attribute__((noinline)) void fn_009c3a10(X86 *RECOMP_CTX c) {
    {   /* 009c3a10 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c3a15u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9c3a10u; recomp_jump(c, 0x9c3a15u); return;
}
__attribute__((noinline)) void fn_009c3a15(X86 *RECOMP_CTX c) {
    wr32(0xae58c8u, (uint32_t)(c->r[0]));  /* 009c3a15 MOV dword ptr [0xae58c8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c3a1a RET */
}
__attribute__((noinline)) void fn_009c3a20(X86 *RECOMP_CTX c) {
    {   /* 009c3a20 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c3a25u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9c3a20u; recomp_jump(c, 0x9c3a25u); return;
}
__attribute__((noinline)) void fn_009c3a25(X86 *RECOMP_CTX c) {
    wr32(0xae5884u, (uint32_t)(c->r[0]));  /* 009c3a25 MOV dword ptr [0xae5884],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c3a2a RET */
}
__attribute__((noinline)) void fn_009c3a30(X86 *RECOMP_CTX c) {
    {   /* 009c3a30 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c3a35u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9c3a30u; recomp_jump(c, 0x9c3a35u); return;
}
__attribute__((noinline)) void fn_009c3a35(X86 *RECOMP_CTX c) {
    wr32(0xae588cu, (uint32_t)(c->r[0]));  /* 009c3a35 MOV dword ptr [0xae588c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c3a3a RET */
}
__attribute__((noinline)) void fn_009c3a40(X86 *RECOMP_CTX c) {
    {   /* 009c3a40 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c3a45u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9c3a40u; recomp_jump(c, 0x9c3a45u); return;
}
__attribute__((noinline)) void fn_009c3a45(X86 *RECOMP_CTX c) {
    wr32(0xae58ccu, (uint32_t)(c->r[0]));  /* 009c3a45 MOV dword ptr [0xae58cc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c3a4a RET */
}
__attribute__((noinline)) void fn_009c3a50(X86 *RECOMP_CTX c) {
    {   /* 009c3a50 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c3a55u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9c3a50u; recomp_jump(c, 0x9c3a55u); return;
}
__attribute__((noinline)) void fn_009c3a55(X86 *RECOMP_CTX c) {
    wr32(0xae58b4u, (uint32_t)(c->r[0]));  /* 009c3a55 MOV dword ptr [0xae58b4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c3a5a RET */
}
__attribute__((noinline)) void fn_009c3a60(X86 *RECOMP_CTX c) {
    {   /* 009c3a60 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c3a65u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9c3a60u; recomp_jump(c, 0x9c3a65u); return;
}
__attribute__((noinline)) void fn_009c3a65(X86 *RECOMP_CTX c) {
    wr32(0xae5888u, (uint32_t)(c->r[0]));  /* 009c3a65 MOV dword ptr [0xae5888],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c3a6a RET */
}
__attribute__((noinline)) void fn_009c3a70(X86 *RECOMP_CTX c) {
    {   /* 009c3a70 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c3a75u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9c3a70u; recomp_jump(c, 0x9c3a75u); return;
}
__attribute__((noinline)) void fn_009c3a75(X86 *RECOMP_CTX c) {
    wr32(0xae58c4u, (uint32_t)(c->r[0]));  /* 009c3a75 MOV dword ptr [0xae58c4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c3a7a RET */
}
__attribute__((noinline)) void fn_009c3a80(X86 *RECOMP_CTX c) {
    {   /* 009c3a80 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c3a85u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9c3a80u; recomp_jump(c, 0x9c3a85u); return;
}
__attribute__((noinline)) void fn_009c3a85(X86 *RECOMP_CTX c) {
    wr32(0xae5880u, (uint32_t)(c->r[0]));  /* 009c3a85 MOV dword ptr [0xae5880],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c3a8a RET */
}
__attribute__((noinline)) void fn_009c3a90(X86 *RECOMP_CTX c) {
    {   /* 009c3a90 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c3a95u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9c3a90u; recomp_jump(c, 0x9c3a95u); return;
}
__attribute__((noinline)) void fn_009c3a95(X86 *RECOMP_CTX c) {
    wr32(0xae589cu, (uint32_t)(c->r[0]));  /* 009c3a95 MOV dword ptr [0xae589c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c3a9a RET */
}
__attribute__((noinline)) void fn_009c3aa0(X86 *RECOMP_CTX c) {
    {   /* 009c3aa0 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c3aa5u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9c3aa0u; recomp_jump(c, 0x9c3aa5u); return;
}
__attribute__((noinline)) void fn_009c3aa5(X86 *RECOMP_CTX c) {
    wr32(0xae58acu, (uint32_t)(c->r[0]));  /* 009c3aa5 MOV dword ptr [0xae58ac],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c3aaa RET */
}
__attribute__((noinline)) void fn_009c3ab0(X86 *RECOMP_CTX c) {
    {   /* 009c3ab0 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c3ab5u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9c3ab0u; recomp_jump(c, 0x9c3ab5u); return;
}
__attribute__((noinline)) void fn_009c3ab5(X86 *RECOMP_CTX c) {
    wr32(0xae58a8u, (uint32_t)(c->r[0]));  /* 009c3ab5 MOV dword ptr [0xae58a8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c3aba RET */
}
__attribute__((noinline)) void fn_009c3ac0(X86 *RECOMP_CTX c) {
    {   /* 009c3ac0 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c3ac5u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9c3ac0u; recomp_jump(c, 0x9c3ac5u); return;
}
__attribute__((noinline)) void fn_009c3ac5(X86 *RECOMP_CTX c) {
    wr32(0xae58b0u, (uint32_t)(c->r[0]));  /* 009c3ac5 MOV dword ptr [0xae58b0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c3aca RET */
}
__attribute__((noinline)) void fn_009c3ad0(X86 *RECOMP_CTX c) {
    {   /* 009c3ad0 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c3ad5u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9c3ad0u; recomp_jump(c, 0x9c3ad5u); return;
}
__attribute__((noinline)) void fn_009c3ad5(X86 *RECOMP_CTX c) {
    wr32(0xae58a4u, (uint32_t)(c->r[0]));  /* 009c3ad5 MOV dword ptr [0xae58a4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c3ada RET */
}
__attribute__((noinline)) void fn_009c3ae0(X86 *RECOMP_CTX c) {
    {   /* 009c3ae0 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c3ae5u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9c3ae0u; recomp_jump(c, 0x9c3ae5u); return;
}
__attribute__((noinline)) void fn_009c3ae5(X86 *RECOMP_CTX c) {
    wr32(0xae5890u, (uint32_t)(c->r[0]));  /* 009c3ae5 MOV dword ptr [0xae5890],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c3aea RET */
}
__attribute__((noinline)) void fn_009c3af0(X86 *RECOMP_CTX c) {
    {   /* 009c3af0 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c3af5u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9c3af0u; recomp_jump(c, 0x9c3af5u); return;
}
__attribute__((noinline)) void fn_009c3af5(X86 *RECOMP_CTX c) {
    wr32(0xae58b8u, (uint32_t)(c->r[0]));  /* 009c3af5 MOV dword ptr [0xae58b8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c3afa RET */
}
__attribute__((noinline)) void fn_009c3b00(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae58c0u;  /* 009c3b00 MOV ECX,0xae58c0 */
    c->eip = 0x9c3b05u; recomp_jump(c, 0x6f0c20u); return;  /* 009c3b05 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009c3b10(X86 *RECOMP_CTX c) {
    {   /* 009c3b10 PUSH 0x67c4e0 */
        uint32_t v_ = 0x67c4e0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c3b15 PUSH 0x4f4d4544 */
        uint32_t v_ = 0x4f4d4544u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c3b1a CALL 0x677370 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c3b1fu);
        recomp_call(c, 0x677370u);
    }
    c->eip = 0x9c3b1au; recomp_jump(c, 0x9c3b1fu); return;
}
__attribute__((noinline)) void fn_009c3b1f(X86 *RECOMP_CTX c) {
    {   /* 009c3b1f ADD ESP,0x8 */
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
    wr8(0xae5874u, (uint8_t)((uint8_t)c->r[0]));  /* 009c3b22 MOV byte ptr [0xae5874],AL */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c3b27 RET */
}
__attribute__((noinline)) void fn_009c3b30(X86 *RECOMP_CTX c) {
    {   /* 009c3b30 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c3b35u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9c3b30u; recomp_jump(c, 0x9c3b35u); return;
}
__attribute__((noinline)) void fn_009c3b35(X86 *RECOMP_CTX c) {
    wr32(0xae58f4u, (uint32_t)(c->r[0]));  /* 009c3b35 MOV dword ptr [0xae58f4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c3b3a RET */
}
__attribute__((noinline)) void fn_009c3b40(X86 *RECOMP_CTX c) {
    {   /* 009c3b40 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c3b45u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9c3b40u; recomp_jump(c, 0x9c3b45u); return;
}
__attribute__((noinline)) void fn_009c3b45(X86 *RECOMP_CTX c) {
    wr32(0xae58d8u, (uint32_t)(c->r[0]));  /* 009c3b45 MOV dword ptr [0xae58d8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c3b4a RET */
}
__attribute__((noinline)) void fn_009c3b50(X86 *RECOMP_CTX c) {
    {   /* 009c3b50 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c3b55u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9c3b50u; recomp_jump(c, 0x9c3b55u); return;
}
__attribute__((noinline)) void fn_009c3b55(X86 *RECOMP_CTX c) {
    wr32(0xae58f0u, (uint32_t)(c->r[0]));  /* 009c3b55 MOV dword ptr [0xae58f0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c3b5a RET */
}
__attribute__((noinline)) void fn_009c3b60(X86 *RECOMP_CTX c) {
    {   /* 009c3b60 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c3b65u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9c3b60u; recomp_jump(c, 0x9c3b65u); return;
}
__attribute__((noinline)) void fn_009c3b65(X86 *RECOMP_CTX c) {
    wr32(0xae5918u, (uint32_t)(c->r[0]));  /* 009c3b65 MOV dword ptr [0xae5918],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c3b6a RET */
}
__attribute__((noinline)) void fn_009c3b70(X86 *RECOMP_CTX c) {
    {   /* 009c3b70 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c3b75u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9c3b70u; recomp_jump(c, 0x9c3b75u); return;
}
__attribute__((noinline)) void fn_009c3b75(X86 *RECOMP_CTX c) {
    wr32(0xae58fcu, (uint32_t)(c->r[0]));  /* 009c3b75 MOV dword ptr [0xae58fc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c3b7a RET */
}
__attribute__((noinline)) void fn_009c3b80(X86 *RECOMP_CTX c) {
    {   /* 009c3b80 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c3b85u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9c3b80u; recomp_jump(c, 0x9c3b85u); return;
}
__attribute__((noinline)) void fn_009c3b85(X86 *RECOMP_CTX c) {
    wr32(0xae58d4u, (uint32_t)(c->r[0]));  /* 009c3b85 MOV dword ptr [0xae58d4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c3b8a RET */
}
__attribute__((noinline)) void fn_009c3b90(X86 *RECOMP_CTX c) {
    {   /* 009c3b90 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c3b95u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9c3b90u; recomp_jump(c, 0x9c3b95u); return;
}
__attribute__((noinline)) void fn_009c3b95(X86 *RECOMP_CTX c) {
    wr32(0xae5924u, (uint32_t)(c->r[0]));  /* 009c3b95 MOV dword ptr [0xae5924],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c3b9a RET */
}
__attribute__((noinline)) void fn_009c3ba0(X86 *RECOMP_CTX c) {
    {   /* 009c3ba0 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c3ba5u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9c3ba0u; recomp_jump(c, 0x9c3ba5u); return;
}
__attribute__((noinline)) void fn_009c3ba5(X86 *RECOMP_CTX c) {
    wr32(0xae58e0u, (uint32_t)(c->r[0]));  /* 009c3ba5 MOV dword ptr [0xae58e0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c3baa RET */
}
__attribute__((noinline)) void fn_009c3bb0(X86 *RECOMP_CTX c) {
    {   /* 009c3bb0 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c3bb5u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9c3bb0u; recomp_jump(c, 0x9c3bb5u); return;
}
__attribute__((noinline)) void fn_009c3bb5(X86 *RECOMP_CTX c) {
    wr32(0xae58e8u, (uint32_t)(c->r[0]));  /* 009c3bb5 MOV dword ptr [0xae58e8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c3bba RET */
}
__attribute__((noinline)) void fn_009c3bc0(X86 *RECOMP_CTX c) {
    {   /* 009c3bc0 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c3bc5u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9c3bc0u; recomp_jump(c, 0x9c3bc5u); return;
}
__attribute__((noinline)) void fn_009c3bc5(X86 *RECOMP_CTX c) {
    wr32(0xae5928u, (uint32_t)(c->r[0]));  /* 009c3bc5 MOV dword ptr [0xae5928],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c3bca RET */
}
__attribute__((noinline)) void fn_009c3bd0(X86 *RECOMP_CTX c) {
    {   /* 009c3bd0 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c3bd5u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9c3bd0u; recomp_jump(c, 0x9c3bd5u); return;
}
__attribute__((noinline)) void fn_009c3bd5(X86 *RECOMP_CTX c) {
    wr32(0xae5910u, (uint32_t)(c->r[0]));  /* 009c3bd5 MOV dword ptr [0xae5910],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c3bda RET */
}
__attribute__((noinline)) void fn_009c3be0(X86 *RECOMP_CTX c) {
    {   /* 009c3be0 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c3be5u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9c3be0u; recomp_jump(c, 0x9c3be5u); return;
}
__attribute__((noinline)) void fn_009c3be5(X86 *RECOMP_CTX c) {
    wr32(0xae58e4u, (uint32_t)(c->r[0]));  /* 009c3be5 MOV dword ptr [0xae58e4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c3bea RET */
}
__attribute__((noinline)) void fn_009c3bf0(X86 *RECOMP_CTX c) {
    {   /* 009c3bf0 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c3bf5u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9c3bf0u; recomp_jump(c, 0x9c3bf5u); return;
}
__attribute__((noinline)) void fn_009c3bf5(X86 *RECOMP_CTX c) {
    wr32(0xae5920u, (uint32_t)(c->r[0]));  /* 009c3bf5 MOV dword ptr [0xae5920],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c3bfa RET */
}
__attribute__((noinline)) void fn_009c3c00(X86 *RECOMP_CTX c) {
    {   /* 009c3c00 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c3c05u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9c3c00u; recomp_jump(c, 0x9c3c05u); return;
}
__attribute__((noinline)) void fn_009c3c05(X86 *RECOMP_CTX c) {
    wr32(0xae58dcu, (uint32_t)(c->r[0]));  /* 009c3c05 MOV dword ptr [0xae58dc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c3c0a RET */
}
__attribute__((noinline)) void fn_009c3c10(X86 *RECOMP_CTX c) {
    {   /* 009c3c10 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c3c15u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9c3c10u; recomp_jump(c, 0x9c3c15u); return;
}
__attribute__((noinline)) void fn_009c3c15(X86 *RECOMP_CTX c) {
    wr32(0xae58f8u, (uint32_t)(c->r[0]));  /* 009c3c15 MOV dword ptr [0xae58f8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c3c1a RET */
}
__attribute__((noinline)) void fn_009c3c20(X86 *RECOMP_CTX c) {
    {   /* 009c3c20 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c3c25u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9c3c20u; recomp_jump(c, 0x9c3c25u); return;
}
__attribute__((noinline)) void fn_009c3c25(X86 *RECOMP_CTX c) {
    wr32(0xae5908u, (uint32_t)(c->r[0]));  /* 009c3c25 MOV dword ptr [0xae5908],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c3c2a RET */
}
__attribute__((noinline)) void fn_009c3c30(X86 *RECOMP_CTX c) {
    {   /* 009c3c30 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c3c35u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9c3c30u; recomp_jump(c, 0x9c3c35u); return;
}
__attribute__((noinline)) void fn_009c3c35(X86 *RECOMP_CTX c) {
    wr32(0xae5904u, (uint32_t)(c->r[0]));  /* 009c3c35 MOV dword ptr [0xae5904],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c3c3a RET */
}
__attribute__((noinline)) void fn_009c3c40(X86 *RECOMP_CTX c) {
    {   /* 009c3c40 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c3c45u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9c3c40u; recomp_jump(c, 0x9c3c45u); return;
}
__attribute__((noinline)) void fn_009c3c45(X86 *RECOMP_CTX c) {
    wr32(0xae590cu, (uint32_t)(c->r[0]));  /* 009c3c45 MOV dword ptr [0xae590c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c3c4a RET */
}
__attribute__((noinline)) void fn_009c3c50(X86 *RECOMP_CTX c) {
    {   /* 009c3c50 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c3c55u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9c3c50u; recomp_jump(c, 0x9c3c55u); return;
}
__attribute__((noinline)) void fn_009c3c55(X86 *RECOMP_CTX c) {
    wr32(0xae5900u, (uint32_t)(c->r[0]));  /* 009c3c55 MOV dword ptr [0xae5900],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c3c5a RET */
}
__attribute__((noinline)) void fn_009c3c60(X86 *RECOMP_CTX c) {
    {   /* 009c3c60 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c3c65u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9c3c60u; recomp_jump(c, 0x9c3c65u); return;
}
__attribute__((noinline)) void fn_009c3c65(X86 *RECOMP_CTX c) {
    wr32(0xae58ecu, (uint32_t)(c->r[0]));  /* 009c3c65 MOV dword ptr [0xae58ec],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c3c6a RET */
}
__attribute__((noinline)) void fn_009c3c70(X86 *RECOMP_CTX c) {
    {   /* 009c3c70 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c3c75u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9c3c70u; recomp_jump(c, 0x9c3c75u); return;
}
__attribute__((noinline)) void fn_009c3c75(X86 *RECOMP_CTX c) {
    wr32(0xae5914u, (uint32_t)(c->r[0]));  /* 009c3c75 MOV dword ptr [0xae5914],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c3c7a RET */
}
__attribute__((noinline)) void fn_009c3c80(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae591cu;  /* 009c3c80 MOV ECX,0xae591c */
    c->eip = 0x9c3c85u; recomp_jump(c, 0x6f0c20u); return;  /* 009c3c85 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009c3c90(X86 *RECOMP_CTX c) {
    {   /* 009c3c90 PUSH 0x67c8b0 */
        uint32_t v_ = 0x67c8b0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c3c95 PUSH 0x54435444 */
        uint32_t v_ = 0x54435444u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c3c9a CALL 0x677370 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c3c9fu);
        recomp_call(c, 0x677370u);
    }
    c->eip = 0x9c3c9au; recomp_jump(c, 0x9c3c9fu); return;
}
__attribute__((noinline)) void fn_009c3c9f(X86 *RECOMP_CTX c) {
    {   /* 009c3c9f ADD ESP,0x8 */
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
    wr8(0xae58d1u, (uint8_t)((uint8_t)c->r[0]));  /* 009c3ca2 MOV byte ptr [0xae58d1],AL */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c3ca7 RET */
}
__attribute__((noinline)) void fn_009c3cb0(X86 *RECOMP_CTX c) {
    {   /* 009c3cb0 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c3cb5u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9c3cb0u; recomp_jump(c, 0x9c3cb5u); return;
}
__attribute__((noinline)) void fn_009c3cb5(X86 *RECOMP_CTX c) {
    wr32(0xae594cu, (uint32_t)(c->r[0]));  /* 009c3cb5 MOV dword ptr [0xae594c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c3cba RET */
}
__attribute__((noinline)) void fn_009c3cc0(X86 *RECOMP_CTX c) {
    {   /* 009c3cc0 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c3cc5u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9c3cc0u; recomp_jump(c, 0x9c3cc5u); return;
}
__attribute__((noinline)) void fn_009c3cc5(X86 *RECOMP_CTX c) {
    wr32(0xae5930u, (uint32_t)(c->r[0]));  /* 009c3cc5 MOV dword ptr [0xae5930],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c3cca RET */
}
__attribute__((noinline)) void fn_009c3cd0(X86 *RECOMP_CTX c) {
    {   /* 009c3cd0 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c3cd5u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9c3cd0u; recomp_jump(c, 0x9c3cd5u); return;
}
__attribute__((noinline)) void fn_009c3cd5(X86 *RECOMP_CTX c) {
    wr32(0xae5948u, (uint32_t)(c->r[0]));  /* 009c3cd5 MOV dword ptr [0xae5948],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c3cda RET */
}
__attribute__((noinline)) void fn_009c3ce0(X86 *RECOMP_CTX c) {
    {   /* 009c3ce0 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c3ce5u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9c3ce0u; recomp_jump(c, 0x9c3ce5u); return;
}
__attribute__((noinline)) void fn_009c3ce5(X86 *RECOMP_CTX c) {
    wr32(0xae5970u, (uint32_t)(c->r[0]));  /* 009c3ce5 MOV dword ptr [0xae5970],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c3cea RET */
}
__attribute__((noinline)) void fn_009c3cf0(X86 *RECOMP_CTX c) {
    {   /* 009c3cf0 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c3cf5u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9c3cf0u; recomp_jump(c, 0x9c3cf5u); return;
}
__attribute__((noinline)) void fn_009c3cf5(X86 *RECOMP_CTX c) {
    wr32(0xae5954u, (uint32_t)(c->r[0]));  /* 009c3cf5 MOV dword ptr [0xae5954],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c3cfa RET */
}
__attribute__((noinline)) void fn_009c3d00(X86 *RECOMP_CTX c) {
    {   /* 009c3d00 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c3d05u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9c3d00u; recomp_jump(c, 0x9c3d05u); return;
}
__attribute__((noinline)) void fn_009c3d05(X86 *RECOMP_CTX c) {
    wr32(0xae592cu, (uint32_t)(c->r[0]));  /* 009c3d05 MOV dword ptr [0xae592c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c3d0a RET */
}
__attribute__((noinline)) void fn_009c3d10(X86 *RECOMP_CTX c) {
    {   /* 009c3d10 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c3d15u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9c3d10u; recomp_jump(c, 0x9c3d15u); return;
}
__attribute__((noinline)) void fn_009c3d15(X86 *RECOMP_CTX c) {
    wr32(0xae597cu, (uint32_t)(c->r[0]));  /* 009c3d15 MOV dword ptr [0xae597c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c3d1a RET */
}
__attribute__((noinline)) void fn_009c3d20(X86 *RECOMP_CTX c) {
    {   /* 009c3d20 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c3d25u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9c3d20u; recomp_jump(c, 0x9c3d25u); return;
}
__attribute__((noinline)) void fn_009c3d25(X86 *RECOMP_CTX c) {
    wr32(0xae5938u, (uint32_t)(c->r[0]));  /* 009c3d25 MOV dword ptr [0xae5938],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c3d2a RET */
}
__attribute__((noinline)) void fn_009c3d30(X86 *RECOMP_CTX c) {
    {   /* 009c3d30 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c3d35u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9c3d30u; recomp_jump(c, 0x9c3d35u); return;
}
__attribute__((noinline)) void fn_009c3d35(X86 *RECOMP_CTX c) {
    wr32(0xae5940u, (uint32_t)(c->r[0]));  /* 009c3d35 MOV dword ptr [0xae5940],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c3d3a RET */
}
__attribute__((noinline)) void fn_009c3d40(X86 *RECOMP_CTX c) {
    {   /* 009c3d40 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c3d45u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9c3d40u; recomp_jump(c, 0x9c3d45u); return;
}
__attribute__((noinline)) void fn_009c3d45(X86 *RECOMP_CTX c) {
    wr32(0xae5980u, (uint32_t)(c->r[0]));  /* 009c3d45 MOV dword ptr [0xae5980],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c3d4a RET */
}
__attribute__((noinline)) void fn_009c3d50(X86 *RECOMP_CTX c) {
    {   /* 009c3d50 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c3d55u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9c3d50u; recomp_jump(c, 0x9c3d55u); return;
}
__attribute__((noinline)) void fn_009c3d55(X86 *RECOMP_CTX c) {
    wr32(0xae5968u, (uint32_t)(c->r[0]));  /* 009c3d55 MOV dword ptr [0xae5968],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c3d5a RET */
}
__attribute__((noinline)) void fn_009c3d60(X86 *RECOMP_CTX c) {
    {   /* 009c3d60 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c3d65u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9c3d60u; recomp_jump(c, 0x9c3d65u); return;
}
__attribute__((noinline)) void fn_009c3d65(X86 *RECOMP_CTX c) {
    wr32(0xae593cu, (uint32_t)(c->r[0]));  /* 009c3d65 MOV dword ptr [0xae593c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c3d6a RET */
}
__attribute__((noinline)) void fn_009c3d70(X86 *RECOMP_CTX c) {
    {   /* 009c3d70 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c3d75u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9c3d70u; recomp_jump(c, 0x9c3d75u); return;
}
__attribute__((noinline)) void fn_009c3d75(X86 *RECOMP_CTX c) {
    wr32(0xae5978u, (uint32_t)(c->r[0]));  /* 009c3d75 MOV dword ptr [0xae5978],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c3d7a RET */
}
__attribute__((noinline)) void fn_009c3d80(X86 *RECOMP_CTX c) {
    {   /* 009c3d80 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c3d85u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9c3d80u; recomp_jump(c, 0x9c3d85u); return;
}
__attribute__((noinline)) void fn_009c3d85(X86 *RECOMP_CTX c) {
    wr32(0xae5934u, (uint32_t)(c->r[0]));  /* 009c3d85 MOV dword ptr [0xae5934],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c3d8a RET */
}
__attribute__((noinline)) void fn_009c3d90(X86 *RECOMP_CTX c) {
    {   /* 009c3d90 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c3d95u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9c3d90u; recomp_jump(c, 0x9c3d95u); return;
}
__attribute__((noinline)) void fn_009c3d95(X86 *RECOMP_CTX c) {
    wr32(0xae5950u, (uint32_t)(c->r[0]));  /* 009c3d95 MOV dword ptr [0xae5950],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c3d9a RET */
}
__attribute__((noinline)) void fn_009c3da0(X86 *RECOMP_CTX c) {
    {   /* 009c3da0 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c3da5u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9c3da0u; recomp_jump(c, 0x9c3da5u); return;
}
__attribute__((noinline)) void fn_009c3da5(X86 *RECOMP_CTX c) {
    wr32(0xae5960u, (uint32_t)(c->r[0]));  /* 009c3da5 MOV dword ptr [0xae5960],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c3daa RET */
}
__attribute__((noinline)) void fn_009c3db0(X86 *RECOMP_CTX c) {
    {   /* 009c3db0 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c3db5u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9c3db0u; recomp_jump(c, 0x9c3db5u); return;
}
__attribute__((noinline)) void fn_009c3db5(X86 *RECOMP_CTX c) {
    wr32(0xae595cu, (uint32_t)(c->r[0]));  /* 009c3db5 MOV dword ptr [0xae595c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c3dba RET */
}
__attribute__((noinline)) void fn_009c3dc0(X86 *RECOMP_CTX c) {
    {   /* 009c3dc0 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c3dc5u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9c3dc0u; recomp_jump(c, 0x9c3dc5u); return;
}
__attribute__((noinline)) void fn_009c3dc5(X86 *RECOMP_CTX c) {
    wr32(0xae5964u, (uint32_t)(c->r[0]));  /* 009c3dc5 MOV dword ptr [0xae5964],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c3dca RET */
}
__attribute__((noinline)) void fn_009c3dd0(X86 *RECOMP_CTX c) {
    {   /* 009c3dd0 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c3dd5u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9c3dd0u; recomp_jump(c, 0x9c3dd5u); return;
}
__attribute__((noinline)) void fn_009c3dd5(X86 *RECOMP_CTX c) {
    wr32(0xae5958u, (uint32_t)(c->r[0]));  /* 009c3dd5 MOV dword ptr [0xae5958],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c3dda RET */
}
__attribute__((noinline)) void fn_009c3de0(X86 *RECOMP_CTX c) {
    {   /* 009c3de0 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c3de5u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9c3de0u; recomp_jump(c, 0x9c3de5u); return;
}
__attribute__((noinline)) void fn_009c3de5(X86 *RECOMP_CTX c) {
    wr32(0xae5944u, (uint32_t)(c->r[0]));  /* 009c3de5 MOV dword ptr [0xae5944],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c3dea RET */
}
__attribute__((noinline)) void fn_009c3df0(X86 *RECOMP_CTX c) {
    {   /* 009c3df0 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c3df5u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9c3df0u; recomp_jump(c, 0x9c3df5u); return;
}
__attribute__((noinline)) void fn_009c3df5(X86 *RECOMP_CTX c) {
    wr32(0xae596cu, (uint32_t)(c->r[0]));  /* 009c3df5 MOV dword ptr [0xae596c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c3dfa RET */
}
__attribute__((noinline)) void fn_009c3e00(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae5975u;  /* 009c3e00 MOV ECX,0xae5975 */
    c->eip = 0x9c3e05u; recomp_jump(c, 0x6f0c20u); return;  /* 009c3e05 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009c3e10(X86 *RECOMP_CTX c) {
    {   /* 009c3e10 PUSH 0x67ca00 */
        uint32_t v_ = 0x67ca00u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c3e15 PUSH 0x52414944 */
        uint32_t v_ = 0x52414944u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c3e1a CALL 0x677370 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c3e1fu);
        recomp_call(c, 0x677370u);
    }
    c->eip = 0x9c3e1au; recomp_jump(c, 0x9c3e1fu); return;
}
__attribute__((noinline)) void fn_009c3e1f(X86 *RECOMP_CTX c) {
    {   /* 009c3e1f ADD ESP,0x8 */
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
    wr8(0xae5974u, (uint8_t)((uint8_t)c->r[0]));  /* 009c3e22 MOV byte ptr [0xae5974],AL */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c3e27 RET */
}
__attribute__((noinline)) void fn_009c3e30(X86 *RECOMP_CTX c) {
    {   /* 009c3e30 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c3e35u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9c3e30u; recomp_jump(c, 0x9c3e35u); return;
}
__attribute__((noinline)) void fn_009c3e35(X86 *RECOMP_CTX c) {
    wr32(0xae59a8u, (uint32_t)(c->r[0]));  /* 009c3e35 MOV dword ptr [0xae59a8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c3e3a RET */
}
__attribute__((noinline)) void fn_009c3e40(X86 *RECOMP_CTX c) {
    {   /* 009c3e40 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c3e45u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9c3e40u; recomp_jump(c, 0x9c3e45u); return;
}
__attribute__((noinline)) void fn_009c3e45(X86 *RECOMP_CTX c) {
    wr32(0xae5988u, (uint32_t)(c->r[0]));  /* 009c3e45 MOV dword ptr [0xae5988],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c3e4a RET */
}
__attribute__((noinline)) void fn_009c3e50(X86 *RECOMP_CTX c) {
    {   /* 009c3e50 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c3e55u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9c3e50u; recomp_jump(c, 0x9c3e55u); return;
}
__attribute__((noinline)) void fn_009c3e55(X86 *RECOMP_CTX c) {
    wr32(0xae59a4u, (uint32_t)(c->r[0]));  /* 009c3e55 MOV dword ptr [0xae59a4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c3e5a RET */
}
__attribute__((noinline)) void fn_009c3e60(X86 *RECOMP_CTX c) {
    {   /* 009c3e60 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c3e65u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9c3e60u; recomp_jump(c, 0x9c3e65u); return;
}
__attribute__((noinline)) void fn_009c3e65(X86 *RECOMP_CTX c) {
    wr32(0xae59ccu, (uint32_t)(c->r[0]));  /* 009c3e65 MOV dword ptr [0xae59cc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c3e6a RET */
}
__attribute__((noinline)) void fn_009c3e70(X86 *RECOMP_CTX c) {
    {   /* 009c3e70 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c3e75u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9c3e70u; recomp_jump(c, 0x9c3e75u); return;
}
__attribute__((noinline)) void fn_009c3e75(X86 *RECOMP_CTX c) {
    wr32(0xae59b0u, (uint32_t)(c->r[0]));  /* 009c3e75 MOV dword ptr [0xae59b0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c3e7a RET */
}
__attribute__((noinline)) void fn_009c3e80(X86 *RECOMP_CTX c) {
    {   /* 009c3e80 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c3e85u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9c3e80u; recomp_jump(c, 0x9c3e85u); return;
}
__attribute__((noinline)) void fn_009c3e85(X86 *RECOMP_CTX c) {
    wr32(0xae5984u, (uint32_t)(c->r[0]));  /* 009c3e85 MOV dword ptr [0xae5984],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c3e8a RET */
}
__attribute__((noinline)) void fn_009c3e90(X86 *RECOMP_CTX c) {
    {   /* 009c3e90 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c3e95u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9c3e90u; recomp_jump(c, 0x9c3e95u); return;
}
__attribute__((noinline)) void fn_009c3e95(X86 *RECOMP_CTX c) {
    wr32(0xae59d8u, (uint32_t)(c->r[0]));  /* 009c3e95 MOV dword ptr [0xae59d8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c3e9a RET */
}
__attribute__((noinline)) void fn_009c3ea0(X86 *RECOMP_CTX c) {
    {   /* 009c3ea0 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c3ea5u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9c3ea0u; recomp_jump(c, 0x9c3ea5u); return;
}
__attribute__((noinline)) void fn_009c3ea5(X86 *RECOMP_CTX c) {
    wr32(0xae5994u, (uint32_t)(c->r[0]));  /* 009c3ea5 MOV dword ptr [0xae5994],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c3eaa RET */
}
__attribute__((noinline)) void fn_009c3eb0(X86 *RECOMP_CTX c) {
    {   /* 009c3eb0 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c3eb5u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9c3eb0u; recomp_jump(c, 0x9c3eb5u); return;
}
__attribute__((noinline)) void fn_009c3eb5(X86 *RECOMP_CTX c) {
    wr32(0xae599cu, (uint32_t)(c->r[0]));  /* 009c3eb5 MOV dword ptr [0xae599c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c3eba RET */
}
__attribute__((noinline)) void fn_009c3ec0(X86 *RECOMP_CTX c) {
    {   /* 009c3ec0 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c3ec5u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9c3ec0u; recomp_jump(c, 0x9c3ec5u); return;
}
__attribute__((noinline)) void fn_009c3ec5(X86 *RECOMP_CTX c) {
    wr32(0xae59dcu, (uint32_t)(c->r[0]));  /* 009c3ec5 MOV dword ptr [0xae59dc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c3eca RET */
}
__attribute__((noinline)) void fn_009c3ed0(X86 *RECOMP_CTX c) {
    {   /* 009c3ed0 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c3ed5u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9c3ed0u; recomp_jump(c, 0x9c3ed5u); return;
}
__attribute__((noinline)) void fn_009c3ed5(X86 *RECOMP_CTX c) {
    wr32(0xae59c4u, (uint32_t)(c->r[0]));  /* 009c3ed5 MOV dword ptr [0xae59c4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c3eda RET */
}
__attribute__((noinline)) void fn_009c3ee0(X86 *RECOMP_CTX c) {
    {   /* 009c3ee0 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c3ee5u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9c3ee0u; recomp_jump(c, 0x9c3ee5u); return;
}
__attribute__((noinline)) void fn_009c3ee5(X86 *RECOMP_CTX c) {
    wr32(0xae5998u, (uint32_t)(c->r[0]));  /* 009c3ee5 MOV dword ptr [0xae5998],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c3eea RET */
}
__attribute__((noinline)) void fn_009c3ef0(X86 *RECOMP_CTX c) {
    {   /* 009c3ef0 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c3ef5u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9c3ef0u; recomp_jump(c, 0x9c3ef5u); return;
}
__attribute__((noinline)) void fn_009c3ef5(X86 *RECOMP_CTX c) {
    wr32(0xae59d4u, (uint32_t)(c->r[0]));  /* 009c3ef5 MOV dword ptr [0xae59d4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c3efa RET */
}
__attribute__((noinline)) void fn_009c3f00(X86 *RECOMP_CTX c) {
    {   /* 009c3f00 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c3f05u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9c3f00u; recomp_jump(c, 0x9c3f05u); return;
}
__attribute__((noinline)) void fn_009c3f05(X86 *RECOMP_CTX c) {
    wr32(0xae598cu, (uint32_t)(c->r[0]));  /* 009c3f05 MOV dword ptr [0xae598c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c3f0a RET */
}
__attribute__((noinline)) void fn_009c3f10(X86 *RECOMP_CTX c) {
    {   /* 009c3f10 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c3f15u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9c3f10u; recomp_jump(c, 0x9c3f15u); return;
}
__attribute__((noinline)) void fn_009c3f15(X86 *RECOMP_CTX c) {
    wr32(0xae59acu, (uint32_t)(c->r[0]));  /* 009c3f15 MOV dword ptr [0xae59ac],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c3f1a RET */
}
__attribute__((noinline)) void fn_009c3f20(X86 *RECOMP_CTX c) {
    {   /* 009c3f20 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c3f25u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9c3f20u; recomp_jump(c, 0x9c3f25u); return;
}
__attribute__((noinline)) void fn_009c3f25(X86 *RECOMP_CTX c) {
    wr32(0xae59bcu, (uint32_t)(c->r[0]));  /* 009c3f25 MOV dword ptr [0xae59bc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c3f2a RET */
}
__attribute__((noinline)) void fn_009c3f30(X86 *RECOMP_CTX c) {
    {   /* 009c3f30 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c3f35u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9c3f30u; recomp_jump(c, 0x9c3f35u); return;
}
__attribute__((noinline)) void fn_009c3f35(X86 *RECOMP_CTX c) {
    wr32(0xae59b8u, (uint32_t)(c->r[0]));  /* 009c3f35 MOV dword ptr [0xae59b8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c3f3a RET */
}
__attribute__((noinline)) void fn_009c3f40(X86 *RECOMP_CTX c) {
    {   /* 009c3f40 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c3f45u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9c3f40u; recomp_jump(c, 0x9c3f45u); return;
}
__attribute__((noinline)) void fn_009c3f45(X86 *RECOMP_CTX c) {
    wr32(0xae59c0u, (uint32_t)(c->r[0]));  /* 009c3f45 MOV dword ptr [0xae59c0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c3f4a RET */
}
__attribute__((noinline)) void fn_009c3f50(X86 *RECOMP_CTX c) {
    {   /* 009c3f50 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c3f55u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9c3f50u; recomp_jump(c, 0x9c3f55u); return;
}
__attribute__((noinline)) void fn_009c3f55(X86 *RECOMP_CTX c) {
    wr32(0xae59b4u, (uint32_t)(c->r[0]));  /* 009c3f55 MOV dword ptr [0xae59b4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c3f5a RET */
}
__attribute__((noinline)) void fn_009c3f60(X86 *RECOMP_CTX c) {
    {   /* 009c3f60 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c3f65u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9c3f60u; recomp_jump(c, 0x9c3f65u); return;
}
__attribute__((noinline)) void fn_009c3f65(X86 *RECOMP_CTX c) {
    wr32(0xae59a0u, (uint32_t)(c->r[0]));  /* 009c3f65 MOV dword ptr [0xae59a0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c3f6a RET */
}
__attribute__((noinline)) void fn_009c3f70(X86 *RECOMP_CTX c) {
    {   /* 009c3f70 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c3f75u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9c3f70u; recomp_jump(c, 0x9c3f75u); return;
}
__attribute__((noinline)) void fn_009c3f75(X86 *RECOMP_CTX c) {
    wr32(0xae59c8u, (uint32_t)(c->r[0]));  /* 009c3f75 MOV dword ptr [0xae59c8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c3f7a RET */
}
__attribute__((noinline)) void fn_009c3f80(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae59d0u;  /* 009c3f80 MOV ECX,0xae59d0 */
    c->eip = 0x9c3f85u; recomp_jump(c, 0x6f0c20u); return;  /* 009c3f85 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009c3f90(X86 *RECOMP_CTX c) {
    {   /* 009c3f90 PUSH 0x67cd10 */
        uint32_t v_ = 0x67cd10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c3f95 PUSH 0x45574944 */
        uint32_t v_ = 0x45574944u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c3f9a CALL 0x677370 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c3f9fu);
        recomp_call(c, 0x677370u);
    }
    c->eip = 0x9c3f9au; recomp_jump(c, 0x9c3f9fu); return;
}
__attribute__((noinline)) void fn_009c3f9f(X86 *RECOMP_CTX c) {
    {   /* 009c3f9f ADD ESP,0x8 */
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
    wr8(0xae5990u, (uint8_t)((uint8_t)c->r[0]));  /* 009c3fa2 MOV byte ptr [0xae5990],AL */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c3fa7 RET */
}
__attribute__((noinline)) void fn_009c3fb0(X86 *RECOMP_CTX c) {
    {   /* 009c3fb0 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c3fb5u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9c3fb0u; recomp_jump(c, 0x9c3fb5u); return;
}
__attribute__((noinline)) void fn_009c3fb5(X86 *RECOMP_CTX c) {
    wr32(0xae5a00u, (uint32_t)(c->r[0]));  /* 009c3fb5 MOV dword ptr [0xae5a00],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c3fba RET */
}
__attribute__((noinline)) void fn_009c3fc0(X86 *RECOMP_CTX c) {
    {   /* 009c3fc0 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c3fc5u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9c3fc0u; recomp_jump(c, 0x9c3fc5u); return;
}
__attribute__((noinline)) void fn_009c3fc5(X86 *RECOMP_CTX c) {
    wr32(0xae59e4u, (uint32_t)(c->r[0]));  /* 009c3fc5 MOV dword ptr [0xae59e4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c3fca RET */
}
__attribute__((noinline)) void fn_009c3fd0(X86 *RECOMP_CTX c) {
    {   /* 009c3fd0 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c3fd5u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9c3fd0u; recomp_jump(c, 0x9c3fd5u); return;
}
__attribute__((noinline)) void fn_009c3fd5(X86 *RECOMP_CTX c) {
    wr32(0xae59fcu, (uint32_t)(c->r[0]));  /* 009c3fd5 MOV dword ptr [0xae59fc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c3fda RET */
}
__attribute__((noinline)) void fn_009c3fe0(X86 *RECOMP_CTX c) {
    {   /* 009c3fe0 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c3fe5u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9c3fe0u; recomp_jump(c, 0x9c3fe5u); return;
}
__attribute__((noinline)) void fn_009c3fe5(X86 *RECOMP_CTX c) {
    wr32(0xae5a28u, (uint32_t)(c->r[0]));  /* 009c3fe5 MOV dword ptr [0xae5a28],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c3fea RET */
}
__attribute__((noinline)) void fn_009c3ff0(X86 *RECOMP_CTX c) {
    {   /* 009c3ff0 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c3ff5u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9c3ff0u; recomp_jump(c, 0x9c3ff5u); return;
}
__attribute__((noinline)) void fn_009c3ff5(X86 *RECOMP_CTX c) {
    wr32(0xae5a08u, (uint32_t)(c->r[0]));  /* 009c3ff5 MOV dword ptr [0xae5a08],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c3ffa RET */
}
__attribute__((noinline)) void fn_009c4000(X86 *RECOMP_CTX c) {
    {   /* 009c4000 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c4005u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9c4000u; recomp_jump(c, 0x9c4005u); return;
}
__attribute__((noinline)) void fn_009c4005(X86 *RECOMP_CTX c) {
    wr32(0xae59e0u, (uint32_t)(c->r[0]));  /* 009c4005 MOV dword ptr [0xae59e0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c400a RET */
}
__attribute__((noinline)) void fn_009c4010(X86 *RECOMP_CTX c) {
    {   /* 009c4010 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c4015u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9c4010u; recomp_jump(c, 0x9c4015u); return;
}
__attribute__((noinline)) void fn_009c4015(X86 *RECOMP_CTX c) {
    wr32(0xae5a34u, (uint32_t)(c->r[0]));  /* 009c4015 MOV dword ptr [0xae5a34],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c401a RET */
}
__attribute__((noinline)) void fn_009c4020(X86 *RECOMP_CTX c) {
    {   /* 009c4020 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c4025u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9c4020u; recomp_jump(c, 0x9c4025u); return;
}
__attribute__((noinline)) void fn_009c4025(X86 *RECOMP_CTX c) {
    wr32(0xae59ecu, (uint32_t)(c->r[0]));  /* 009c4025 MOV dword ptr [0xae59ec],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c402a RET */
}
__attribute__((noinline)) void fn_009c4030(X86 *RECOMP_CTX c) {
    {   /* 009c4030 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c4035u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9c4030u; recomp_jump(c, 0x9c4035u); return;
}
__attribute__((noinline)) void fn_009c4035(X86 *RECOMP_CTX c) {
    wr32(0xae59f4u, (uint32_t)(c->r[0]));  /* 009c4035 MOV dword ptr [0xae59f4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c403a RET */
}
__attribute__((noinline)) void fn_009c4040(X86 *RECOMP_CTX c) {
    {   /* 009c4040 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c4045u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9c4040u; recomp_jump(c, 0x9c4045u); return;
}
__attribute__((noinline)) void fn_009c4045(X86 *RECOMP_CTX c) {
    wr32(0xae5a38u, (uint32_t)(c->r[0]));  /* 009c4045 MOV dword ptr [0xae5a38],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c404a RET */
}
__attribute__((noinline)) void fn_009c4050(X86 *RECOMP_CTX c) {
    {   /* 009c4050 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c4055u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9c4050u; recomp_jump(c, 0x9c4055u); return;
}
__attribute__((noinline)) void fn_009c4055(X86 *RECOMP_CTX c) {
    wr32(0xae5a20u, (uint32_t)(c->r[0]));  /* 009c4055 MOV dword ptr [0xae5a20],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c405a RET */
}
__attribute__((noinline)) void fn_009c4060(X86 *RECOMP_CTX c) {
    {   /* 009c4060 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c4065u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9c4060u; recomp_jump(c, 0x9c4065u); return;
}
__attribute__((noinline)) void fn_009c4065(X86 *RECOMP_CTX c) {
    wr32(0xae59f0u, (uint32_t)(c->r[0]));  /* 009c4065 MOV dword ptr [0xae59f0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c406a RET */
}
__attribute__((noinline)) void fn_009c4070(X86 *RECOMP_CTX c) {
    {   /* 009c4070 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c4075u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9c4070u; recomp_jump(c, 0x9c4075u); return;
}
__attribute__((noinline)) void fn_009c4075(X86 *RECOMP_CTX c) {
    wr32(0xae5a30u, (uint32_t)(c->r[0]));  /* 009c4075 MOV dword ptr [0xae5a30],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c407a RET */
}
__attribute__((noinline)) void fn_009c4080(X86 *RECOMP_CTX c) {
    {   /* 009c4080 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c4085u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9c4080u; recomp_jump(c, 0x9c4085u); return;
}
__attribute__((noinline)) void fn_009c4085(X86 *RECOMP_CTX c) {
    wr32(0xae59e8u, (uint32_t)(c->r[0]));  /* 009c4085 MOV dword ptr [0xae59e8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c408a RET */
}
__attribute__((noinline)) void fn_009c4090(X86 *RECOMP_CTX c) {
    {   /* 009c4090 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c4095u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9c4090u; recomp_jump(c, 0x9c4095u); return;
}
__attribute__((noinline)) void fn_009c4095(X86 *RECOMP_CTX c) {
    wr32(0xae5a04u, (uint32_t)(c->r[0]));  /* 009c4095 MOV dword ptr [0xae5a04],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c409a RET */
}
__attribute__((noinline)) void fn_009c40a0(X86 *RECOMP_CTX c) {
    {   /* 009c40a0 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c40a5u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9c40a0u; recomp_jump(c, 0x9c40a5u); return;
}
__attribute__((noinline)) void fn_009c40a5(X86 *RECOMP_CTX c) {
    wr32(0xae5a14u, (uint32_t)(c->r[0]));  /* 009c40a5 MOV dword ptr [0xae5a14],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c40aa RET */
}
__attribute__((noinline)) void fn_009c40b0(X86 *RECOMP_CTX c) {
    {   /* 009c40b0 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c40b5u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9c40b0u; recomp_jump(c, 0x9c40b5u); return;
}
__attribute__((noinline)) void fn_009c40b5(X86 *RECOMP_CTX c) {
    wr32(0xae5a10u, (uint32_t)(c->r[0]));  /* 009c40b5 MOV dword ptr [0xae5a10],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c40ba RET */
}
__attribute__((noinline)) void fn_009c40c0(X86 *RECOMP_CTX c) {
    {   /* 009c40c0 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c40c5u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9c40c0u; recomp_jump(c, 0x9c40c5u); return;
}
__attribute__((noinline)) void fn_009c40c5(X86 *RECOMP_CTX c) {
    wr32(0xae5a1cu, (uint32_t)(c->r[0]));  /* 009c40c5 MOV dword ptr [0xae5a1c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c40ca RET */
}
__attribute__((noinline)) void fn_009c40d0(X86 *RECOMP_CTX c) {
    {   /* 009c40d0 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c40d5u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9c40d0u; recomp_jump(c, 0x9c40d5u); return;
}
__attribute__((noinline)) void fn_009c40d5(X86 *RECOMP_CTX c) {
    wr32(0xae5a0cu, (uint32_t)(c->r[0]));  /* 009c40d5 MOV dword ptr [0xae5a0c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c40da RET */
}
__attribute__((noinline)) void fn_009c40e0(X86 *RECOMP_CTX c) {
    {   /* 009c40e0 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c40e5u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9c40e0u; recomp_jump(c, 0x9c40e5u); return;
}
__attribute__((noinline)) void fn_009c40e5(X86 *RECOMP_CTX c) {
    wr32(0xae59f8u, (uint32_t)(c->r[0]));  /* 009c40e5 MOV dword ptr [0xae59f8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c40ea RET */
}
__attribute__((noinline)) void fn_009c40f0(X86 *RECOMP_CTX c) {
    {   /* 009c40f0 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c40f5u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9c40f0u; recomp_jump(c, 0x9c40f5u); return;
}
__attribute__((noinline)) void fn_009c40f5(X86 *RECOMP_CTX c) {
    wr32(0xae5a24u, (uint32_t)(c->r[0]));  /* 009c40f5 MOV dword ptr [0xae5a24],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c40fa RET */
}
__attribute__((noinline)) void fn_009c4100(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae5a2cu;  /* 009c4100 MOV ECX,0xae5a2c */
    c->eip = 0x9c4105u; recomp_jump(c, 0x6f0c20u); return;  /* 009c4105 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009c4110(X86 *RECOMP_CTX c) {
    {   /* 009c4110 PUSH 0x67ce20 */
        uint32_t v_ = 0x67ce20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c4115 PUSH 0x4c505344 */
        uint32_t v_ = 0x4c505344u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c411a CALL 0x677370 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c411fu);
        recomp_call(c, 0x677370u);
    }
    c->eip = 0x9c411au; recomp_jump(c, 0x9c411fu); return;
}
__attribute__((noinline)) void fn_009c411f(X86 *RECOMP_CTX c) {
    {   /* 009c411f ADD ESP,0x8 */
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
    wr8(0xae5a18u, (uint8_t)((uint8_t)c->r[0]));  /* 009c4122 MOV byte ptr [0xae5a18],AL */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c4127 RET */
}
__attribute__((noinline)) void fn_009c4130(X86 *RECOMP_CTX c) {
    {   /* 009c4130 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c4135u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9c4130u; recomp_jump(c, 0x9c4135u); return;
}
__attribute__((noinline)) void fn_009c4135(X86 *RECOMP_CTX c) {
    wr32(0xae5a60u, (uint32_t)(c->r[0]));  /* 009c4135 MOV dword ptr [0xae5a60],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c413a RET */
}
__attribute__((noinline)) void fn_009c4140(X86 *RECOMP_CTX c) {
    {   /* 009c4140 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c4145u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9c4140u; recomp_jump(c, 0x9c4145u); return;
}
__attribute__((noinline)) void fn_009c4145(X86 *RECOMP_CTX c) {
    wr32(0xae5a44u, (uint32_t)(c->r[0]));  /* 009c4145 MOV dword ptr [0xae5a44],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c414a RET */
}
__attribute__((noinline)) void fn_009c4150(X86 *RECOMP_CTX c) {
    {   /* 009c4150 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c4155u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9c4150u; recomp_jump(c, 0x9c4155u); return;
}
__attribute__((noinline)) void fn_009c4155(X86 *RECOMP_CTX c) {
    wr32(0xae5a5cu, (uint32_t)(c->r[0]));  /* 009c4155 MOV dword ptr [0xae5a5c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c415a RET */
}
__attribute__((noinline)) void fn_009c4160(X86 *RECOMP_CTX c) {
    {   /* 009c4160 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c4165u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9c4160u; recomp_jump(c, 0x9c4165u); return;
}
__attribute__((noinline)) void fn_009c4165(X86 *RECOMP_CTX c) {
    wr32(0xae5a84u, (uint32_t)(c->r[0]));  /* 009c4165 MOV dword ptr [0xae5a84],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c416a RET */
}
__attribute__((noinline)) void fn_009c4170(X86 *RECOMP_CTX c) {
    {   /* 009c4170 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c4175u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9c4170u; recomp_jump(c, 0x9c4175u); return;
}
__attribute__((noinline)) void fn_009c4175(X86 *RECOMP_CTX c) {
    wr32(0xae5a68u, (uint32_t)(c->r[0]));  /* 009c4175 MOV dword ptr [0xae5a68],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c417a RET */
}
__attribute__((noinline)) void fn_009c4180(X86 *RECOMP_CTX c) {
    {   /* 009c4180 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c4185u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9c4180u; recomp_jump(c, 0x9c4185u); return;
}
__attribute__((noinline)) void fn_009c4185(X86 *RECOMP_CTX c) {
    wr32(0xae5a40u, (uint32_t)(c->r[0]));  /* 009c4185 MOV dword ptr [0xae5a40],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c418a RET */
}
__attribute__((noinline)) void fn_009c4190(X86 *RECOMP_CTX c) {
    {   /* 009c4190 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c4195u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9c4190u; recomp_jump(c, 0x9c4195u); return;
}
__attribute__((noinline)) void fn_009c4195(X86 *RECOMP_CTX c) {
    wr32(0xae5a90u, (uint32_t)(c->r[0]));  /* 009c4195 MOV dword ptr [0xae5a90],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c419a RET */
}
__attribute__((noinline)) void fn_009c41a0(X86 *RECOMP_CTX c) {
    {   /* 009c41a0 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c41a5u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9c41a0u; recomp_jump(c, 0x9c41a5u); return;
}
__attribute__((noinline)) void fn_009c41a5(X86 *RECOMP_CTX c) {
    wr32(0xae5a4cu, (uint32_t)(c->r[0]));  /* 009c41a5 MOV dword ptr [0xae5a4c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c41aa RET */
}
__attribute__((noinline)) void fn_009c41b0(X86 *RECOMP_CTX c) {
    {   /* 009c41b0 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c41b5u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9c41b0u; recomp_jump(c, 0x9c41b5u); return;
}
__attribute__((noinline)) void fn_009c41b5(X86 *RECOMP_CTX c) {
    wr32(0xae5a54u, (uint32_t)(c->r[0]));  /* 009c41b5 MOV dword ptr [0xae5a54],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c41ba RET */
}
__attribute__((noinline)) void fn_009c41c0(X86 *RECOMP_CTX c) {
    {   /* 009c41c0 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c41c5u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9c41c0u; recomp_jump(c, 0x9c41c5u); return;
}
__attribute__((noinline)) void fn_009c41c5(X86 *RECOMP_CTX c) {
    wr32(0xae5a94u, (uint32_t)(c->r[0]));  /* 009c41c5 MOV dword ptr [0xae5a94],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c41ca RET */
}
__attribute__((noinline)) void fn_009c41d0(X86 *RECOMP_CTX c) {
    {   /* 009c41d0 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c41d5u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9c41d0u; recomp_jump(c, 0x9c41d5u); return;
}
__attribute__((noinline)) void fn_009c41d5(X86 *RECOMP_CTX c) {
    wr32(0xae5a7cu, (uint32_t)(c->r[0]));  /* 009c41d5 MOV dword ptr [0xae5a7c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c41da RET */
}
__attribute__((noinline)) void fn_009c41e0(X86 *RECOMP_CTX c) {
    {   /* 009c41e0 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c41e5u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9c41e0u; recomp_jump(c, 0x9c41e5u); return;
}
__attribute__((noinline)) void fn_009c41e5(X86 *RECOMP_CTX c) {
    wr32(0xae5a50u, (uint32_t)(c->r[0]));  /* 009c41e5 MOV dword ptr [0xae5a50],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c41ea RET */
}
__attribute__((noinline)) void fn_009c41f0(X86 *RECOMP_CTX c) {
    {   /* 009c41f0 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c41f5u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9c41f0u; recomp_jump(c, 0x9c41f5u); return;
}
__attribute__((noinline)) void fn_009c41f5(X86 *RECOMP_CTX c) {
    wr32(0xae5a8cu, (uint32_t)(c->r[0]));  /* 009c41f5 MOV dword ptr [0xae5a8c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c41fa RET */
}
__attribute__((noinline)) void fn_009c4200(X86 *RECOMP_CTX c) {
    {   /* 009c4200 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c4205u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9c4200u; recomp_jump(c, 0x9c4205u); return;
}
__attribute__((noinline)) void fn_009c4205(X86 *RECOMP_CTX c) {
    wr32(0xae5a48u, (uint32_t)(c->r[0]));  /* 009c4205 MOV dword ptr [0xae5a48],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c420a RET */
}
__attribute__((noinline)) void fn_009c4210(X86 *RECOMP_CTX c) {
    {   /* 009c4210 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c4215u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9c4210u; recomp_jump(c, 0x9c4215u); return;
}
__attribute__((noinline)) void fn_009c4215(X86 *RECOMP_CTX c) {
    wr32(0xae5a64u, (uint32_t)(c->r[0]));  /* 009c4215 MOV dword ptr [0xae5a64],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c421a RET */
}
__attribute__((noinline)) void fn_009c4220(X86 *RECOMP_CTX c) {
    {   /* 009c4220 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c4225u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9c4220u; recomp_jump(c, 0x9c4225u); return;
}
__attribute__((noinline)) void fn_009c4225(X86 *RECOMP_CTX c) {
    wr32(0xae5a74u, (uint32_t)(c->r[0]));  /* 009c4225 MOV dword ptr [0xae5a74],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c422a RET */
}
__attribute__((noinline)) void fn_009c4230(X86 *RECOMP_CTX c) {
    {   /* 009c4230 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c4235u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9c4230u; recomp_jump(c, 0x9c4235u); return;
}
__attribute__((noinline)) void fn_009c4235(X86 *RECOMP_CTX c) {
    wr32(0xae5a70u, (uint32_t)(c->r[0]));  /* 009c4235 MOV dword ptr [0xae5a70],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c423a RET */
}
__attribute__((noinline)) void fn_009c4240(X86 *RECOMP_CTX c) {
    {   /* 009c4240 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c4245u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9c4240u; recomp_jump(c, 0x9c4245u); return;
}
__attribute__((noinline)) void fn_009c4245(X86 *RECOMP_CTX c) {
    wr32(0xae5a78u, (uint32_t)(c->r[0]));  /* 009c4245 MOV dword ptr [0xae5a78],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c424a RET */
}
__attribute__((noinline)) void fn_009c4250(X86 *RECOMP_CTX c) {
    {   /* 009c4250 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c4255u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9c4250u; recomp_jump(c, 0x9c4255u); return;
}
__attribute__((noinline)) void fn_009c4255(X86 *RECOMP_CTX c) {
    wr32(0xae5a6cu, (uint32_t)(c->r[0]));  /* 009c4255 MOV dword ptr [0xae5a6c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c425a RET */
}
__attribute__((noinline)) void fn_009c4260(X86 *RECOMP_CTX c) {
    {   /* 009c4260 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c4265u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9c4260u; recomp_jump(c, 0x9c4265u); return;
}
__attribute__((noinline)) void fn_009c4265(X86 *RECOMP_CTX c) {
    wr32(0xae5a58u, (uint32_t)(c->r[0]));  /* 009c4265 MOV dword ptr [0xae5a58],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c426a RET */
}
__attribute__((noinline)) void fn_009c4270(X86 *RECOMP_CTX c) {
    {   /* 009c4270 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c4275u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9c4270u; recomp_jump(c, 0x9c4275u); return;
}
__attribute__((noinline)) void fn_009c4275(X86 *RECOMP_CTX c) {
    wr32(0xae5a80u, (uint32_t)(c->r[0]));  /* 009c4275 MOV dword ptr [0xae5a80],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c427a RET */
}
__attribute__((noinline)) void fn_009c4280(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae5a88u;  /* 009c4280 MOV ECX,0xae5a88 */
    c->eip = 0x9c4285u; recomp_jump(c, 0x6f0c20u); return;  /* 009c4285 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009c4290(X86 *RECOMP_CTX c) {
    {   /* 009c4290 PUSH 0x67d1a0 */
        uint32_t v_ = 0x67d1a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c4295 PUSH 0x5a4e5246 */
        uint32_t v_ = 0x5a4e5246u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c429a CALL 0x677370 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c429fu);
        recomp_call(c, 0x677370u);
    }
    c->eip = 0x9c429au; recomp_jump(c, 0x9c429fu); return;
}
__attribute__((noinline)) void fn_009c429f(X86 *RECOMP_CTX c) {
    {   /* 009c429f ADD ESP,0x8 */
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
    wr8(0xae5a3cu, (uint8_t)((uint8_t)c->r[0]));  /* 009c42a2 MOV byte ptr [0xae5a3c],AL */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c42a7 RET */
}
__attribute__((noinline)) void fn_009c42b0(X86 *RECOMP_CTX c) {
    {   /* 009c42b0 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c42b5u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9c42b0u; recomp_jump(c, 0x9c42b5u); return;
}
__attribute__((noinline)) void fn_009c42b5(X86 *RECOMP_CTX c) {
    wr32(0xae5abcu, (uint32_t)(c->r[0]));  /* 009c42b5 MOV dword ptr [0xae5abc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c42ba RET */
}
__attribute__((noinline)) void fn_009c42c0(X86 *RECOMP_CTX c) {
    {   /* 009c42c0 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c42c5u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9c42c0u; recomp_jump(c, 0x9c42c5u); return;
}
__attribute__((noinline)) void fn_009c42c5(X86 *RECOMP_CTX c) {
    wr32(0xae5aa0u, (uint32_t)(c->r[0]));  /* 009c42c5 MOV dword ptr [0xae5aa0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c42ca RET */
}
__attribute__((noinline)) void fn_009c42d0(X86 *RECOMP_CTX c) {
    {   /* 009c42d0 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c42d5u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9c42d0u; recomp_jump(c, 0x9c42d5u); return;
}
__attribute__((noinline)) void fn_009c42d5(X86 *RECOMP_CTX c) {
    wr32(0xae5ab8u, (uint32_t)(c->r[0]));  /* 009c42d5 MOV dword ptr [0xae5ab8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c42da RET */
}
__attribute__((noinline)) void fn_009c42e0(X86 *RECOMP_CTX c) {
    {   /* 009c42e0 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c42e5u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9c42e0u; recomp_jump(c, 0x9c42e5u); return;
}
__attribute__((noinline)) void fn_009c42e5(X86 *RECOMP_CTX c) {
    wr32(0xae5ae0u, (uint32_t)(c->r[0]));  /* 009c42e5 MOV dword ptr [0xae5ae0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c42ea RET */
}
__attribute__((noinline)) void fn_009c42f0(X86 *RECOMP_CTX c) {
    {   /* 009c42f0 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c42f5u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9c42f0u; recomp_jump(c, 0x9c42f5u); return;
}
__attribute__((noinline)) void fn_009c42f5(X86 *RECOMP_CTX c) {
    wr32(0xae5ac4u, (uint32_t)(c->r[0]));  /* 009c42f5 MOV dword ptr [0xae5ac4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c42fa RET */
}
__attribute__((noinline)) void fn_009c4300(X86 *RECOMP_CTX c) {
    {   /* 009c4300 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c4305u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9c4300u; recomp_jump(c, 0x9c4305u); return;
}
__attribute__((noinline)) void fn_009c4305(X86 *RECOMP_CTX c) {
    wr32(0xae5a9cu, (uint32_t)(c->r[0]));  /* 009c4305 MOV dword ptr [0xae5a9c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c430a RET */
}
__attribute__((noinline)) void fn_009c4310(X86 *RECOMP_CTX c) {
    {   /* 009c4310 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c4315u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9c4310u; recomp_jump(c, 0x9c4315u); return;
}
__attribute__((noinline)) void fn_009c4315(X86 *RECOMP_CTX c) {
    wr32(0xae5aecu, (uint32_t)(c->r[0]));  /* 009c4315 MOV dword ptr [0xae5aec],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c431a RET */
}
__attribute__((noinline)) void fn_009c4320(X86 *RECOMP_CTX c) {
    {   /* 009c4320 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c4325u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9c4320u; recomp_jump(c, 0x9c4325u); return;
}
__attribute__((noinline)) void fn_009c4325(X86 *RECOMP_CTX c) {
    wr32(0xae5aa8u, (uint32_t)(c->r[0]));  /* 009c4325 MOV dword ptr [0xae5aa8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c432a RET */
}
__attribute__((noinline)) void fn_009c4330(X86 *RECOMP_CTX c) {
    {   /* 009c4330 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c4335u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9c4330u; recomp_jump(c, 0x9c4335u); return;
}
bool unit_009c0000(X86* c, uint32_t va) {
    switch (va) {
    case 0x9c0000: fn_009c0000(c); return true;
    case 0x9c0005: fn_009c0005(c); return true;
    case 0x9c0010: fn_009c0010(c); return true;
    case 0x9c0015: fn_009c0015(c); return true;
    case 0x9c0020: fn_009c0020(c); return true;
    case 0x9c0030: fn_009c0030(c); return true;
    case 0x9c0041: fn_009c0041(c); return true;
    case 0x9c004b: fn_009c004b(c); return true;
    case 0x9c0050: fn_009c0050(c); return true;
    case 0x9c0064: fn_009c0064(c); return true;
    case 0x9c006e: fn_009c006e(c); return true;
    case 0x9c0070: fn_009c0070(c); return true;
    case 0x9c0084: fn_009c0084(c); return true;
    case 0x9c008e: fn_009c008e(c); return true;
    case 0x9c0090: fn_009c0090(c); return true;
    case 0x9c00a4: fn_009c00a4(c); return true;
    case 0x9c00ae: fn_009c00ae(c); return true;
    case 0x9c00b0: fn_009c00b0(c); return true;
    case 0x9c00c1: fn_009c00c1(c); return true;
    case 0x9c00cb: fn_009c00cb(c); return true;
    case 0x9c00d0: fn_009c00d0(c); return true;
    case 0x9c00e4: fn_009c00e4(c); return true;
    case 0x9c00ee: fn_009c00ee(c); return true;
    case 0x9c00f0: fn_009c00f0(c); return true;
    case 0x9c0104: fn_009c0104(c); return true;
    case 0x9c010e: fn_009c010e(c); return true;
    case 0x9c0110: fn_009c0110(c); return true;
    case 0x9c0121: fn_009c0121(c); return true;
    case 0x9c012b: fn_009c012b(c); return true;
    case 0x9c0130: fn_009c0130(c); return true;
    case 0x9c0135: fn_009c0135(c); return true;
    case 0x9c0140: fn_009c0140(c); return true;
    case 0x9c0145: fn_009c0145(c); return true;
    case 0x9c0150: fn_009c0150(c); return true;
    case 0x9c0155: fn_009c0155(c); return true;
    case 0x9c0160: fn_009c0160(c); return true;
    case 0x9c0165: fn_009c0165(c); return true;
    case 0x9c0170: fn_009c0170(c); return true;
    case 0x9c0175: fn_009c0175(c); return true;
    case 0x9c0180: fn_009c0180(c); return true;
    case 0x9c0185: fn_009c0185(c); return true;
    case 0x9c0190: fn_009c0190(c); return true;
    case 0x9c0195: fn_009c0195(c); return true;
    case 0x9c01a0: fn_009c01a0(c); return true;
    case 0x9c01a5: fn_009c01a5(c); return true;
    case 0x9c01b0: fn_009c01b0(c); return true;
    case 0x9c01b5: fn_009c01b5(c); return true;
    case 0x9c01c0: fn_009c01c0(c); return true;
    case 0x9c01c5: fn_009c01c5(c); return true;
    case 0x9c01d0: fn_009c01d0(c); return true;
    case 0x9c01d5: fn_009c01d5(c); return true;
    case 0x9c01e0: fn_009c01e0(c); return true;
    case 0x9c01e5: fn_009c01e5(c); return true;
    case 0x9c01f0: fn_009c01f0(c); return true;
    case 0x9c01f5: fn_009c01f5(c); return true;
    case 0x9c0200: fn_009c0200(c); return true;
    case 0x9c0205: fn_009c0205(c); return true;
    case 0x9c0210: fn_009c0210(c); return true;
    case 0x9c0215: fn_009c0215(c); return true;
    case 0x9c0220: fn_009c0220(c); return true;
    case 0x9c0225: fn_009c0225(c); return true;
    case 0x9c0230: fn_009c0230(c); return true;
    case 0x9c0235: fn_009c0235(c); return true;
    case 0x9c0240: fn_009c0240(c); return true;
    case 0x9c0245: fn_009c0245(c); return true;
    case 0x9c0250: fn_009c0250(c); return true;
    case 0x9c0255: fn_009c0255(c); return true;
    case 0x9c0260: fn_009c0260(c); return true;
    case 0x9c0265: fn_009c0265(c); return true;
    case 0x9c0270: fn_009c0270(c); return true;
    case 0x9c0275: fn_009c0275(c); return true;
    case 0x9c0280: fn_009c0280(c); return true;
    case 0x9c0290: fn_009c0290(c); return true;
    case 0x9c0295: fn_009c0295(c); return true;
    case 0x9c02a0: fn_009c02a0(c); return true;
    case 0x9c02a5: fn_009c02a5(c); return true;
    case 0x9c02b0: fn_009c02b0(c); return true;
    case 0x9c02b5: fn_009c02b5(c); return true;
    case 0x9c02c0: fn_009c02c0(c); return true;
    case 0x9c02c5: fn_009c02c5(c); return true;
    case 0x9c02d0: fn_009c02d0(c); return true;
    case 0x9c02d5: fn_009c02d5(c); return true;
    case 0x9c02e0: fn_009c02e0(c); return true;
    case 0x9c02e5: fn_009c02e5(c); return true;
    case 0x9c02f0: fn_009c02f0(c); return true;
    case 0x9c02f5: fn_009c02f5(c); return true;
    case 0x9c0300: fn_009c0300(c); return true;
    case 0x9c0305: fn_009c0305(c); return true;
    case 0x9c0310: fn_009c0310(c); return true;
    case 0x9c0315: fn_009c0315(c); return true;
    case 0x9c0320: fn_009c0320(c); return true;
    case 0x9c0325: fn_009c0325(c); return true;
    case 0x9c0330: fn_009c0330(c); return true;
    case 0x9c0335: fn_009c0335(c); return true;
    case 0x9c0340: fn_009c0340(c); return true;
    case 0x9c0345: fn_009c0345(c); return true;
    case 0x9c0350: fn_009c0350(c); return true;
    case 0x9c0355: fn_009c0355(c); return true;
    case 0x9c0360: fn_009c0360(c); return true;
    case 0x9c0365: fn_009c0365(c); return true;
    case 0x9c0370: fn_009c0370(c); return true;
    case 0x9c0375: fn_009c0375(c); return true;
    case 0x9c0380: fn_009c0380(c); return true;
    case 0x9c0385: fn_009c0385(c); return true;
    case 0x9c0390: fn_009c0390(c); return true;
    case 0x9c0395: fn_009c0395(c); return true;
    case 0x9c03a0: fn_009c03a0(c); return true;
    case 0x9c03a5: fn_009c03a5(c); return true;
    case 0x9c03b0: fn_009c03b0(c); return true;
    case 0x9c03b5: fn_009c03b5(c); return true;
    case 0x9c03c0: fn_009c03c0(c); return true;
    case 0x9c03c5: fn_009c03c5(c); return true;
    case 0x9c03d0: fn_009c03d0(c); return true;
    case 0x9c03d5: fn_009c03d5(c); return true;
    case 0x9c03e0: fn_009c03e0(c); return true;
    case 0x9c03f0: fn_009c03f0(c); return true;
    case 0x9c03f5: fn_009c03f5(c); return true;
    case 0x9c0400: fn_009c0400(c); return true;
    case 0x9c0405: fn_009c0405(c); return true;
    case 0x9c0410: fn_009c0410(c); return true;
    case 0x9c0415: fn_009c0415(c); return true;
    case 0x9c0420: fn_009c0420(c); return true;
    case 0x9c0425: fn_009c0425(c); return true;
    case 0x9c0430: fn_009c0430(c); return true;
    case 0x9c0435: fn_009c0435(c); return true;
    case 0x9c0440: fn_009c0440(c); return true;
    case 0x9c0445: fn_009c0445(c); return true;
    case 0x9c0450: fn_009c0450(c); return true;
    case 0x9c0455: fn_009c0455(c); return true;
    case 0x9c0460: fn_009c0460(c); return true;
    case 0x9c0465: fn_009c0465(c); return true;
    case 0x9c0470: fn_009c0470(c); return true;
    case 0x9c0475: fn_009c0475(c); return true;
    case 0x9c0480: fn_009c0480(c); return true;
    case 0x9c0485: fn_009c0485(c); return true;
    case 0x9c0490: fn_009c0490(c); return true;
    case 0x9c0495: fn_009c0495(c); return true;
    case 0x9c04a0: fn_009c04a0(c); return true;
    case 0x9c04a5: fn_009c04a5(c); return true;
    case 0x9c04b0: fn_009c04b0(c); return true;
    case 0x9c04b5: fn_009c04b5(c); return true;
    case 0x9c04c0: fn_009c04c0(c); return true;
    case 0x9c04c5: fn_009c04c5(c); return true;
    case 0x9c04d0: fn_009c04d0(c); return true;
    case 0x9c04d5: fn_009c04d5(c); return true;
    case 0x9c04e0: fn_009c04e0(c); return true;
    case 0x9c04e5: fn_009c04e5(c); return true;
    case 0x9c04f0: fn_009c04f0(c); return true;
    case 0x9c04f5: fn_009c04f5(c); return true;
    case 0x9c0500: fn_009c0500(c); return true;
    case 0x9c0505: fn_009c0505(c); return true;
    case 0x9c0510: fn_009c0510(c); return true;
    case 0x9c0515: fn_009c0515(c); return true;
    case 0x9c0520: fn_009c0520(c); return true;
    case 0x9c0525: fn_009c0525(c); return true;
    case 0x9c0530: fn_009c0530(c); return true;
    case 0x9c0535: fn_009c0535(c); return true;
    case 0x9c0540: fn_009c0540(c); return true;
    case 0x9c0550: fn_009c0550(c); return true;
    case 0x9c0555: fn_009c0555(c); return true;
    case 0x9c0560: fn_009c0560(c); return true;
    case 0x9c0565: fn_009c0565(c); return true;
    case 0x9c0570: fn_009c0570(c); return true;
    case 0x9c0575: fn_009c0575(c); return true;
    case 0x9c0580: fn_009c0580(c); return true;
    case 0x9c0585: fn_009c0585(c); return true;
    case 0x9c0590: fn_009c0590(c); return true;
    case 0x9c0595: fn_009c0595(c); return true;
    case 0x9c05a0: fn_009c05a0(c); return true;
    case 0x9c05a5: fn_009c05a5(c); return true;
    case 0x9c05b0: fn_009c05b0(c); return true;
    case 0x9c05b5: fn_009c05b5(c); return true;
    case 0x9c05c0: fn_009c05c0(c); return true;
    case 0x9c05c5: fn_009c05c5(c); return true;
    case 0x9c05d0: fn_009c05d0(c); return true;
    case 0x9c05d5: fn_009c05d5(c); return true;
    case 0x9c05e0: fn_009c05e0(c); return true;
    case 0x9c05e5: fn_009c05e5(c); return true;
    case 0x9c05f0: fn_009c05f0(c); return true;
    case 0x9c05f5: fn_009c05f5(c); return true;
    case 0x9c0600: fn_009c0600(c); return true;
    case 0x9c0605: fn_009c0605(c); return true;
    case 0x9c0610: fn_009c0610(c); return true;
    case 0x9c0615: fn_009c0615(c); return true;
    case 0x9c0620: fn_009c0620(c); return true;
    case 0x9c0625: fn_009c0625(c); return true;
    case 0x9c0630: fn_009c0630(c); return true;
    case 0x9c0635: fn_009c0635(c); return true;
    case 0x9c0640: fn_009c0640(c); return true;
    case 0x9c0645: fn_009c0645(c); return true;
    case 0x9c0650: fn_009c0650(c); return true;
    case 0x9c0655: fn_009c0655(c); return true;
    case 0x9c0660: fn_009c0660(c); return true;
    case 0x9c0665: fn_009c0665(c); return true;
    case 0x9c0670: fn_009c0670(c); return true;
    case 0x9c0675: fn_009c0675(c); return true;
    case 0x9c0680: fn_009c0680(c); return true;
    case 0x9c0685: fn_009c0685(c); return true;
    case 0x9c0690: fn_009c0690(c); return true;
    case 0x9c0695: fn_009c0695(c); return true;
    case 0x9c06a0: fn_009c06a0(c); return true;
    case 0x9c06b0: fn_009c06b0(c); return true;
    case 0x9c06c4: fn_009c06c4(c); return true;
    case 0x9c06ce: fn_009c06ce(c); return true;
    case 0x9c06d0: fn_009c06d0(c); return true;
    case 0x9c06e4: fn_009c06e4(c); return true;
    case 0x9c06ee: fn_009c06ee(c); return true;
    case 0x9c06f0: fn_009c06f0(c); return true;
    case 0x9c0704: fn_009c0704(c); return true;
    case 0x9c070e: fn_009c070e(c); return true;
    case 0x9c0710: fn_009c0710(c); return true;
    case 0x9c0724: fn_009c0724(c); return true;
    case 0x9c072e: fn_009c072e(c); return true;
    case 0x9c0730: fn_009c0730(c); return true;
    case 0x9c0744: fn_009c0744(c); return true;
    case 0x9c074e: fn_009c074e(c); return true;
    case 0x9c0750: fn_009c0750(c); return true;
    case 0x9c0764: fn_009c0764(c); return true;
    case 0x9c076e: fn_009c076e(c); return true;
    case 0x9c0770: fn_009c0770(c); return true;
    case 0x9c0775: fn_009c0775(c); return true;
    case 0x9c0780: fn_009c0780(c); return true;
    case 0x9c0785: fn_009c0785(c); return true;
    case 0x9c0790: fn_009c0790(c); return true;
    case 0x9c0795: fn_009c0795(c); return true;
    case 0x9c07a0: fn_009c07a0(c); return true;
    case 0x9c07a5: fn_009c07a5(c); return true;
    case 0x9c07b0: fn_009c07b0(c); return true;
    case 0x9c07b5: fn_009c07b5(c); return true;
    case 0x9c07c0: fn_009c07c0(c); return true;
    case 0x9c07c5: fn_009c07c5(c); return true;
    case 0x9c07d0: fn_009c07d0(c); return true;
    case 0x9c07d5: fn_009c07d5(c); return true;
    case 0x9c07e0: fn_009c07e0(c); return true;
    case 0x9c07e5: fn_009c07e5(c); return true;
    case 0x9c07f0: fn_009c07f0(c); return true;
    case 0x9c07f5: fn_009c07f5(c); return true;
    case 0x9c0800: fn_009c0800(c); return true;
    case 0x9c0805: fn_009c0805(c); return true;
    case 0x9c0810: fn_009c0810(c); return true;
    case 0x9c0815: fn_009c0815(c); return true;
    case 0x9c0820: fn_009c0820(c); return true;
    case 0x9c0825: fn_009c0825(c); return true;
    case 0x9c0830: fn_009c0830(c); return true;
    case 0x9c0835: fn_009c0835(c); return true;
    case 0x9c0840: fn_009c0840(c); return true;
    case 0x9c0845: fn_009c0845(c); return true;
    case 0x9c0850: fn_009c0850(c); return true;
    case 0x9c0855: fn_009c0855(c); return true;
    case 0x9c0860: fn_009c0860(c); return true;
    case 0x9c0865: fn_009c0865(c); return true;
    case 0x9c0870: fn_009c0870(c); return true;
    case 0x9c0875: fn_009c0875(c); return true;
    case 0x9c0880: fn_009c0880(c); return true;
    case 0x9c0885: fn_009c0885(c); return true;
    case 0x9c0890: fn_009c0890(c); return true;
    case 0x9c0895: fn_009c0895(c); return true;
    case 0x9c08a0: fn_009c08a0(c); return true;
    case 0x9c08a5: fn_009c08a5(c); return true;
    case 0x9c08b0: fn_009c08b0(c); return true;
    case 0x9c08b5: fn_009c08b5(c); return true;
    case 0x9c08c0: fn_009c08c0(c); return true;
    case 0x9c08d0: fn_009c08d0(c); return true;
    case 0x9c08d5: fn_009c08d5(c); return true;
    case 0x9c08e0: fn_009c08e0(c); return true;
    case 0x9c08e5: fn_009c08e5(c); return true;
    case 0x9c08f0: fn_009c08f0(c); return true;
    case 0x9c08f5: fn_009c08f5(c); return true;
    case 0x9c0900: fn_009c0900(c); return true;
    case 0x9c0905: fn_009c0905(c); return true;
    case 0x9c0910: fn_009c0910(c); return true;
    case 0x9c0915: fn_009c0915(c); return true;
    case 0x9c0920: fn_009c0920(c); return true;
    case 0x9c0925: fn_009c0925(c); return true;
    case 0x9c0930: fn_009c0930(c); return true;
    case 0x9c0935: fn_009c0935(c); return true;
    case 0x9c0940: fn_009c0940(c); return true;
    case 0x9c0945: fn_009c0945(c); return true;
    case 0x9c0950: fn_009c0950(c); return true;
    case 0x9c0955: fn_009c0955(c); return true;
    case 0x9c0960: fn_009c0960(c); return true;
    case 0x9c0965: fn_009c0965(c); return true;
    case 0x9c0970: fn_009c0970(c); return true;
    case 0x9c0975: fn_009c0975(c); return true;
    case 0x9c0980: fn_009c0980(c); return true;
    case 0x9c0985: fn_009c0985(c); return true;
    case 0x9c0990: fn_009c0990(c); return true;
    case 0x9c0995: fn_009c0995(c); return true;
    case 0x9c09a0: fn_009c09a0(c); return true;
    case 0x9c09a5: fn_009c09a5(c); return true;
    case 0x9c09b0: fn_009c09b0(c); return true;
    case 0x9c09b5: fn_009c09b5(c); return true;
    case 0x9c09c0: fn_009c09c0(c); return true;
    case 0x9c09c5: fn_009c09c5(c); return true;
    case 0x9c09d0: fn_009c09d0(c); return true;
    case 0x9c09d5: fn_009c09d5(c); return true;
    case 0x9c09e0: fn_009c09e0(c); return true;
    case 0x9c09e5: fn_009c09e5(c); return true;
    case 0x9c09f0: fn_009c09f0(c); return true;
    case 0x9c09f5: fn_009c09f5(c); return true;
    case 0x9c0a00: fn_009c0a00(c); return true;
    case 0x9c0a05: fn_009c0a05(c); return true;
    case 0x9c0a10: fn_009c0a10(c); return true;
    case 0x9c0a15: fn_009c0a15(c); return true;
    case 0x9c0a20: fn_009c0a20(c); return true;
    case 0x9c0a30: fn_009c0a30(c); return true;
    case 0x9c0a3c: fn_009c0a3c(c); return true;
    case 0x9c0a46: fn_009c0a46(c); return true;
    case 0x9c0a50: fn_009c0a50(c); return true;
    case 0x9c0a5a: fn_009c0a5a(c); return true;
    case 0x9c0a64: fn_009c0a64(c); return true;
    case 0x9c0a70: fn_009c0a70(c); return true;
    case 0x9c0a75: fn_009c0a75(c); return true;
    case 0x9c0a80: fn_009c0a80(c); return true;
    case 0x9c0a85: fn_009c0a85(c); return true;
    case 0x9c0a90: fn_009c0a90(c); return true;
    case 0x9c0a95: fn_009c0a95(c); return true;
    case 0x9c0aa0: fn_009c0aa0(c); return true;
    case 0x9c0aa5: fn_009c0aa5(c); return true;
    case 0x9c0ab0: fn_009c0ab0(c); return true;
    case 0x9c0ab5: fn_009c0ab5(c); return true;
    case 0x9c0ac0: fn_009c0ac0(c); return true;
    case 0x9c0ac5: fn_009c0ac5(c); return true;
    case 0x9c0ad0: fn_009c0ad0(c); return true;
    case 0x9c0ad5: fn_009c0ad5(c); return true;
    case 0x9c0ae0: fn_009c0ae0(c); return true;
    case 0x9c0ae5: fn_009c0ae5(c); return true;
    case 0x9c0af0: fn_009c0af0(c); return true;
    case 0x9c0af5: fn_009c0af5(c); return true;
    case 0x9c0b00: fn_009c0b00(c); return true;
    case 0x9c0b05: fn_009c0b05(c); return true;
    case 0x9c0b10: fn_009c0b10(c); return true;
    case 0x9c0b15: fn_009c0b15(c); return true;
    case 0x9c0b20: fn_009c0b20(c); return true;
    case 0x9c0b25: fn_009c0b25(c); return true;
    case 0x9c0b30: fn_009c0b30(c); return true;
    case 0x9c0b35: fn_009c0b35(c); return true;
    case 0x9c0b40: fn_009c0b40(c); return true;
    case 0x9c0b45: fn_009c0b45(c); return true;
    case 0x9c0b50: fn_009c0b50(c); return true;
    case 0x9c0b55: fn_009c0b55(c); return true;
    case 0x9c0b60: fn_009c0b60(c); return true;
    case 0x9c0b65: fn_009c0b65(c); return true;
    case 0x9c0b70: fn_009c0b70(c); return true;
    case 0x9c0b75: fn_009c0b75(c); return true;
    case 0x9c0b80: fn_009c0b80(c); return true;
    case 0x9c0b85: fn_009c0b85(c); return true;
    case 0x9c0b90: fn_009c0b90(c); return true;
    case 0x9c0b95: fn_009c0b95(c); return true;
    case 0x9c0ba0: fn_009c0ba0(c); return true;
    case 0x9c0ba5: fn_009c0ba5(c); return true;
    case 0x9c0bb0: fn_009c0bb0(c); return true;
    case 0x9c0bb5: fn_009c0bb5(c); return true;
    case 0x9c0bc0: fn_009c0bc0(c); return true;
    case 0x9c0bd0: fn_009c0bd0(c); return true;
    case 0x9c0bd5: fn_009c0bd5(c); return true;
    case 0x9c0be0: fn_009c0be0(c); return true;
    case 0x9c0be5: fn_009c0be5(c); return true;
    case 0x9c0bf0: fn_009c0bf0(c); return true;
    case 0x9c0bf5: fn_009c0bf5(c); return true;
    case 0x9c0c00: fn_009c0c00(c); return true;
    case 0x9c0c05: fn_009c0c05(c); return true;
    case 0x9c0c10: fn_009c0c10(c); return true;
    case 0x9c0c15: fn_009c0c15(c); return true;
    case 0x9c0c20: fn_009c0c20(c); return true;
    case 0x9c0c25: fn_009c0c25(c); return true;
    case 0x9c0c30: fn_009c0c30(c); return true;
    case 0x9c0c35: fn_009c0c35(c); return true;
    case 0x9c0c40: fn_009c0c40(c); return true;
    case 0x9c0c45: fn_009c0c45(c); return true;
    case 0x9c0c50: fn_009c0c50(c); return true;
    case 0x9c0c55: fn_009c0c55(c); return true;
    case 0x9c0c60: fn_009c0c60(c); return true;
    case 0x9c0c65: fn_009c0c65(c); return true;
    case 0x9c0c70: fn_009c0c70(c); return true;
    case 0x9c0c75: fn_009c0c75(c); return true;
    case 0x9c0c80: fn_009c0c80(c); return true;
    case 0x9c0c85: fn_009c0c85(c); return true;
    case 0x9c0c90: fn_009c0c90(c); return true;
    case 0x9c0c95: fn_009c0c95(c); return true;
    case 0x9c0ca0: fn_009c0ca0(c); return true;
    case 0x9c0ca5: fn_009c0ca5(c); return true;
    case 0x9c0cb0: fn_009c0cb0(c); return true;
    case 0x9c0cb5: fn_009c0cb5(c); return true;
    case 0x9c0cc0: fn_009c0cc0(c); return true;
    case 0x9c0cc5: fn_009c0cc5(c); return true;
    case 0x9c0cd0: fn_009c0cd0(c); return true;
    case 0x9c0cd5: fn_009c0cd5(c); return true;
    case 0x9c0ce0: fn_009c0ce0(c); return true;
    case 0x9c0ce5: fn_009c0ce5(c); return true;
    case 0x9c0cf0: fn_009c0cf0(c); return true;
    case 0x9c0cf5: fn_009c0cf5(c); return true;
    case 0x9c0d00: fn_009c0d00(c); return true;
    case 0x9c0d05: fn_009c0d05(c); return true;
    case 0x9c0d10: fn_009c0d10(c); return true;
    case 0x9c0d15: fn_009c0d15(c); return true;
    case 0x9c0d20: fn_009c0d20(c); return true;
    case 0x9c0d30: fn_009c0d30(c); return true;
    case 0x9c0d35: fn_009c0d35(c); return true;
    case 0x9c0d40: fn_009c0d40(c); return true;
    case 0x9c0d45: fn_009c0d45(c); return true;
    case 0x9c0d50: fn_009c0d50(c); return true;
    case 0x9c0d55: fn_009c0d55(c); return true;
    case 0x9c0d60: fn_009c0d60(c); return true;
    case 0x9c0d65: fn_009c0d65(c); return true;
    case 0x9c0d70: fn_009c0d70(c); return true;
    case 0x9c0d75: fn_009c0d75(c); return true;
    case 0x9c0d80: fn_009c0d80(c); return true;
    case 0x9c0d85: fn_009c0d85(c); return true;
    case 0x9c0d90: fn_009c0d90(c); return true;
    case 0x9c0d95: fn_009c0d95(c); return true;
    case 0x9c0da0: fn_009c0da0(c); return true;
    case 0x9c0da5: fn_009c0da5(c); return true;
    case 0x9c0db0: fn_009c0db0(c); return true;
    case 0x9c0db5: fn_009c0db5(c); return true;
    case 0x9c0dc0: fn_009c0dc0(c); return true;
    case 0x9c0dc5: fn_009c0dc5(c); return true;
    case 0x9c0dd0: fn_009c0dd0(c); return true;
    case 0x9c0dd5: fn_009c0dd5(c); return true;
    case 0x9c0de0: fn_009c0de0(c); return true;
    case 0x9c0de5: fn_009c0de5(c); return true;
    case 0x9c0df0: fn_009c0df0(c); return true;
    case 0x9c0df5: fn_009c0df5(c); return true;
    case 0x9c0e00: fn_009c0e00(c); return true;
    case 0x9c0e05: fn_009c0e05(c); return true;
    case 0x9c0e10: fn_009c0e10(c); return true;
    case 0x9c0e15: fn_009c0e15(c); return true;
    case 0x9c0e20: fn_009c0e20(c); return true;
    case 0x9c0e25: fn_009c0e25(c); return true;
    case 0x9c0e30: fn_009c0e30(c); return true;
    case 0x9c0e35: fn_009c0e35(c); return true;
    case 0x9c0e40: fn_009c0e40(c); return true;
    case 0x9c0e45: fn_009c0e45(c); return true;
    case 0x9c0e50: fn_009c0e50(c); return true;
    case 0x9c0e55: fn_009c0e55(c); return true;
    case 0x9c0e60: fn_009c0e60(c); return true;
    case 0x9c0e65: fn_009c0e65(c); return true;
    case 0x9c0e70: fn_009c0e70(c); return true;
    case 0x9c0e75: fn_009c0e75(c); return true;
    case 0x9c0e80: fn_009c0e80(c); return true;
    case 0x9c0e90: fn_009c0e90(c); return true;
    case 0x9c0ea4: fn_009c0ea4(c); return true;
    case 0x9c0eae: fn_009c0eae(c); return true;
    case 0x9c0eb0: fn_009c0eb0(c); return true;
    case 0x9c0ec4: fn_009c0ec4(c); return true;
    case 0x9c0ece: fn_009c0ece(c); return true;
    case 0x9c0ed0: fn_009c0ed0(c); return true;
    case 0x9c0ee1: fn_009c0ee1(c); return true;
    case 0x9c0eeb: fn_009c0eeb(c); return true;
    case 0x9c0ef0: fn_009c0ef0(c); return true;
    case 0x9c0ef5: fn_009c0ef5(c); return true;
    case 0x9c0f00: fn_009c0f00(c); return true;
    case 0x9c0f05: fn_009c0f05(c); return true;
    case 0x9c0f10: fn_009c0f10(c); return true;
    case 0x9c0f15: fn_009c0f15(c); return true;
    case 0x9c0f20: fn_009c0f20(c); return true;
    case 0x9c0f25: fn_009c0f25(c); return true;
    case 0x9c0f30: fn_009c0f30(c); return true;
    case 0x9c0f35: fn_009c0f35(c); return true;
    case 0x9c0f40: fn_009c0f40(c); return true;
    case 0x9c0f45: fn_009c0f45(c); return true;
    case 0x9c0f50: fn_009c0f50(c); return true;
    case 0x9c0f55: fn_009c0f55(c); return true;
    case 0x9c0f60: fn_009c0f60(c); return true;
    case 0x9c0f65: fn_009c0f65(c); return true;
    case 0x9c0f70: fn_009c0f70(c); return true;
    case 0x9c0f75: fn_009c0f75(c); return true;
    case 0x9c0f80: fn_009c0f80(c); return true;
    case 0x9c0f85: fn_009c0f85(c); return true;
    case 0x9c0f90: fn_009c0f90(c); return true;
    case 0x9c0f95: fn_009c0f95(c); return true;
    case 0x9c0fa0: fn_009c0fa0(c); return true;
    case 0x9c0fa5: fn_009c0fa5(c); return true;
    case 0x9c0fb0: fn_009c0fb0(c); return true;
    case 0x9c0fb5: fn_009c0fb5(c); return true;
    case 0x9c0fc0: fn_009c0fc0(c); return true;
    case 0x9c0fc5: fn_009c0fc5(c); return true;
    case 0x9c0fd0: fn_009c0fd0(c); return true;
    case 0x9c0fd5: fn_009c0fd5(c); return true;
    case 0x9c0fe0: fn_009c0fe0(c); return true;
    case 0x9c0fe5: fn_009c0fe5(c); return true;
    case 0x9c0ff0: fn_009c0ff0(c); return true;
    case 0x9c0ff5: fn_009c0ff5(c); return true;
    case 0x9c1000: fn_009c1000(c); return true;
    case 0x9c1005: fn_009c1005(c); return true;
    case 0x9c1010: fn_009c1010(c); return true;
    case 0x9c1015: fn_009c1015(c); return true;
    case 0x9c1020: fn_009c1020(c); return true;
    case 0x9c1025: fn_009c1025(c); return true;
    case 0x9c1030: fn_009c1030(c); return true;
    case 0x9c1035: fn_009c1035(c); return true;
    case 0x9c1040: fn_009c1040(c); return true;
    case 0x9c1050: fn_009c1050(c); return true;
    case 0x9c1061: fn_009c1061(c); return true;
    case 0x9c106b: fn_009c106b(c); return true;
    case 0x9c1070: fn_009c1070(c); return true;
    case 0x9c1081: fn_009c1081(c); return true;
    case 0x9c108b: fn_009c108b(c); return true;
    case 0x9c1090: fn_009c1090(c); return true;
    case 0x9c10a1: fn_009c10a1(c); return true;
    case 0x9c10ab: fn_009c10ab(c); return true;
    case 0x9c10b0: fn_009c10b0(c); return true;
    case 0x9c10c1: fn_009c10c1(c); return true;
    case 0x9c10cb: fn_009c10cb(c); return true;
    case 0x9c10d0: fn_009c10d0(c); return true;
    case 0x9c10e1: fn_009c10e1(c); return true;
    case 0x9c10eb: fn_009c10eb(c); return true;
    case 0x9c10f0: fn_009c10f0(c); return true;
    case 0x9c1101: fn_009c1101(c); return true;
    case 0x9c110b: fn_009c110b(c); return true;
    case 0x9c1110: fn_009c1110(c); return true;
    case 0x9c1124: fn_009c1124(c); return true;
    case 0x9c112e: fn_009c112e(c); return true;
    case 0x9c1130: fn_009c1130(c); return true;
    case 0x9c1144: fn_009c1144(c); return true;
    case 0x9c114e: fn_009c114e(c); return true;
    case 0x9c1150: fn_009c1150(c); return true;
    case 0x9c1161: fn_009c1161(c); return true;
    case 0x9c116b: fn_009c116b(c); return true;
    case 0x9c1170: fn_009c1170(c); return true;
    case 0x9c1181: fn_009c1181(c); return true;
    case 0x9c118b: fn_009c118b(c); return true;
    case 0x9c1190: fn_009c1190(c); return true;
    case 0x9c11a1: fn_009c11a1(c); return true;
    case 0x9c11ab: fn_009c11ab(c); return true;
    case 0x9c11b0: fn_009c11b0(c); return true;
    case 0x9c11c1: fn_009c11c1(c); return true;
    case 0x9c11cb: fn_009c11cb(c); return true;
    case 0x9c11d0: fn_009c11d0(c); return true;
    case 0x9c11e4: fn_009c11e4(c); return true;
    case 0x9c11ee: fn_009c11ee(c); return true;
    case 0x9c11f0: fn_009c11f0(c); return true;
    case 0x9c1204: fn_009c1204(c); return true;
    case 0x9c120e: fn_009c120e(c); return true;
    case 0x9c1210: fn_009c1210(c); return true;
    case 0x9c1224: fn_009c1224(c); return true;
    case 0x9c122e: fn_009c122e(c); return true;
    case 0x9c1230: fn_009c1230(c); return true;
    case 0x9c1244: fn_009c1244(c); return true;
    case 0x9c124e: fn_009c124e(c); return true;
    case 0x9c1250: fn_009c1250(c); return true;
    case 0x9c1264: fn_009c1264(c); return true;
    case 0x9c126e: fn_009c126e(c); return true;
    case 0x9c1270: fn_009c1270(c); return true;
    case 0x9c1284: fn_009c1284(c); return true;
    case 0x9c128e: fn_009c128e(c); return true;
    case 0x9c1290: fn_009c1290(c); return true;
    case 0x9c12a4: fn_009c12a4(c); return true;
    case 0x9c12ae: fn_009c12ae(c); return true;
    case 0x9c12b0: fn_009c12b0(c); return true;
    case 0x9c12c4: fn_009c12c4(c); return true;
    case 0x9c12ce: fn_009c12ce(c); return true;
    case 0x9c12d0: fn_009c12d0(c); return true;
    case 0x9c12e1: fn_009c12e1(c); return true;
    case 0x9c12eb: fn_009c12eb(c); return true;
    case 0x9c12f0: fn_009c12f0(c); return true;
    case 0x9c1304: fn_009c1304(c); return true;
    case 0x9c130e: fn_009c130e(c); return true;
    case 0x9c1310: fn_009c1310(c); return true;
    case 0x9c1321: fn_009c1321(c); return true;
    case 0x9c132b: fn_009c132b(c); return true;
    case 0x9c1330: fn_009c1330(c); return true;
    case 0x9c1341: fn_009c1341(c); return true;
    case 0x9c134b: fn_009c134b(c); return true;
    case 0x9c1350: fn_009c1350(c); return true;
    case 0x9c1361: fn_009c1361(c); return true;
    case 0x9c136b: fn_009c136b(c); return true;
    case 0x9c1370: fn_009c1370(c); return true;
    case 0x9c1381: fn_009c1381(c); return true;
    case 0x9c138b: fn_009c138b(c); return true;
    case 0x9c1390: fn_009c1390(c); return true;
    case 0x9c13a1: fn_009c13a1(c); return true;
    case 0x9c13ab: fn_009c13ab(c); return true;
    case 0x9c13b0: fn_009c13b0(c); return true;
    case 0x9c13e0: fn_009c13e0(c); return true;
    case 0x9c1410: fn_009c1410(c); return true;
    case 0x9c1440: fn_009c1440(c); return true;
    case 0x9c144a: fn_009c144a(c); return true;
    case 0x9c1454: fn_009c1454(c); return true;
    case 0x9c1460: fn_009c1460(c); return true;
    case 0x9c1465: fn_009c1465(c); return true;
    case 0x9c1470: fn_009c1470(c); return true;
    case 0x9c1475: fn_009c1475(c); return true;
    case 0x9c1480: fn_009c1480(c); return true;
    case 0x9c1485: fn_009c1485(c); return true;
    case 0x9c1490: fn_009c1490(c); return true;
    case 0x9c1495: fn_009c1495(c); return true;
    case 0x9c14a0: fn_009c14a0(c); return true;
    case 0x9c14a5: fn_009c14a5(c); return true;
    case 0x9c14b0: fn_009c14b0(c); return true;
    case 0x9c14b5: fn_009c14b5(c); return true;
    case 0x9c14c0: fn_009c14c0(c); return true;
    case 0x9c14c5: fn_009c14c5(c); return true;
    case 0x9c14d0: fn_009c14d0(c); return true;
    case 0x9c14d5: fn_009c14d5(c); return true;
    case 0x9c14e0: fn_009c14e0(c); return true;
    case 0x9c14e5: fn_009c14e5(c); return true;
    case 0x9c14f0: fn_009c14f0(c); return true;
    case 0x9c14f5: fn_009c14f5(c); return true;
    case 0x9c1500: fn_009c1500(c); return true;
    case 0x9c1505: fn_009c1505(c); return true;
    case 0x9c1510: fn_009c1510(c); return true;
    case 0x9c1515: fn_009c1515(c); return true;
    case 0x9c1520: fn_009c1520(c); return true;
    case 0x9c1525: fn_009c1525(c); return true;
    case 0x9c1530: fn_009c1530(c); return true;
    case 0x9c1535: fn_009c1535(c); return true;
    case 0x9c1540: fn_009c1540(c); return true;
    case 0x9c1545: fn_009c1545(c); return true;
    case 0x9c1550: fn_009c1550(c); return true;
    case 0x9c1555: fn_009c1555(c); return true;
    case 0x9c1560: fn_009c1560(c); return true;
    case 0x9c1565: fn_009c1565(c); return true;
    case 0x9c1570: fn_009c1570(c); return true;
    case 0x9c1575: fn_009c1575(c); return true;
    case 0x9c1580: fn_009c1580(c); return true;
    case 0x9c1585: fn_009c1585(c); return true;
    case 0x9c1590: fn_009c1590(c); return true;
    case 0x9c1595: fn_009c1595(c); return true;
    case 0x9c15a0: fn_009c15a0(c); return true;
    case 0x9c15a5: fn_009c15a5(c); return true;
    case 0x9c15b0: fn_009c15b0(c); return true;
    case 0x9c15c0: fn_009c15c0(c); return true;
    case 0x9c15d1: fn_009c15d1(c); return true;
    case 0x9c15db: fn_009c15db(c); return true;
    case 0x9c15e0: fn_009c15e0(c); return true;
    case 0x9c15ea: fn_009c15ea(c); return true;
    case 0x9c15f4: fn_009c15f4(c); return true;
    case 0x9c1600: fn_009c1600(c); return true;
    case 0x9c1605: fn_009c1605(c); return true;
    case 0x9c1610: fn_009c1610(c); return true;
    case 0x9c1615: fn_009c1615(c); return true;
    case 0x9c1620: fn_009c1620(c); return true;
    case 0x9c1625: fn_009c1625(c); return true;
    case 0x9c1630: fn_009c1630(c); return true;
    case 0x9c1635: fn_009c1635(c); return true;
    case 0x9c1640: fn_009c1640(c); return true;
    case 0x9c1645: fn_009c1645(c); return true;
    case 0x9c1650: fn_009c1650(c); return true;
    case 0x9c1655: fn_009c1655(c); return true;
    case 0x9c1660: fn_009c1660(c); return true;
    case 0x9c1665: fn_009c1665(c); return true;
    case 0x9c1670: fn_009c1670(c); return true;
    case 0x9c1675: fn_009c1675(c); return true;
    case 0x9c1680: fn_009c1680(c); return true;
    case 0x9c1685: fn_009c1685(c); return true;
    case 0x9c1690: fn_009c1690(c); return true;
    case 0x9c1695: fn_009c1695(c); return true;
    case 0x9c16a0: fn_009c16a0(c); return true;
    case 0x9c16a5: fn_009c16a5(c); return true;
    case 0x9c16b0: fn_009c16b0(c); return true;
    case 0x9c16b5: fn_009c16b5(c); return true;
    case 0x9c16c0: fn_009c16c0(c); return true;
    case 0x9c16c5: fn_009c16c5(c); return true;
    case 0x9c16d0: fn_009c16d0(c); return true;
    case 0x9c16d5: fn_009c16d5(c); return true;
    case 0x9c16e0: fn_009c16e0(c); return true;
    case 0x9c16e5: fn_009c16e5(c); return true;
    case 0x9c16f0: fn_009c16f0(c); return true;
    case 0x9c16f5: fn_009c16f5(c); return true;
    case 0x9c1700: fn_009c1700(c); return true;
    case 0x9c1705: fn_009c1705(c); return true;
    case 0x9c1710: fn_009c1710(c); return true;
    case 0x9c1715: fn_009c1715(c); return true;
    case 0x9c1720: fn_009c1720(c); return true;
    case 0x9c1725: fn_009c1725(c); return true;
    case 0x9c1730: fn_009c1730(c); return true;
    case 0x9c1735: fn_009c1735(c); return true;
    case 0x9c1740: fn_009c1740(c); return true;
    case 0x9c1745: fn_009c1745(c); return true;
    case 0x9c1750: fn_009c1750(c); return true;
    case 0x9c1760: fn_009c1760(c); return true;
    case 0x9c1765: fn_009c1765(c); return true;
    case 0x9c1770: fn_009c1770(c); return true;
    case 0x9c1775: fn_009c1775(c); return true;
    case 0x9c1780: fn_009c1780(c); return true;
    case 0x9c1785: fn_009c1785(c); return true;
    case 0x9c1790: fn_009c1790(c); return true;
    case 0x9c1795: fn_009c1795(c); return true;
    case 0x9c17a0: fn_009c17a0(c); return true;
    case 0x9c17a5: fn_009c17a5(c); return true;
    case 0x9c17b0: fn_009c17b0(c); return true;
    case 0x9c17b5: fn_009c17b5(c); return true;
    case 0x9c17c0: fn_009c17c0(c); return true;
    case 0x9c17c5: fn_009c17c5(c); return true;
    case 0x9c17d0: fn_009c17d0(c); return true;
    case 0x9c17d5: fn_009c17d5(c); return true;
    case 0x9c17e0: fn_009c17e0(c); return true;
    case 0x9c17e5: fn_009c17e5(c); return true;
    case 0x9c17f0: fn_009c17f0(c); return true;
    case 0x9c17f5: fn_009c17f5(c); return true;
    case 0x9c1800: fn_009c1800(c); return true;
    case 0x9c1805: fn_009c1805(c); return true;
    case 0x9c1810: fn_009c1810(c); return true;
    case 0x9c1815: fn_009c1815(c); return true;
    case 0x9c1820: fn_009c1820(c); return true;
    case 0x9c1825: fn_009c1825(c); return true;
    case 0x9c1830: fn_009c1830(c); return true;
    case 0x9c1835: fn_009c1835(c); return true;
    case 0x9c1840: fn_009c1840(c); return true;
    case 0x9c1845: fn_009c1845(c); return true;
    case 0x9c1850: fn_009c1850(c); return true;
    case 0x9c1855: fn_009c1855(c); return true;
    case 0x9c1860: fn_009c1860(c); return true;
    case 0x9c1865: fn_009c1865(c); return true;
    case 0x9c1870: fn_009c1870(c); return true;
    case 0x9c1875: fn_009c1875(c); return true;
    case 0x9c1880: fn_009c1880(c); return true;
    case 0x9c1885: fn_009c1885(c); return true;
    case 0x9c1890: fn_009c1890(c); return true;
    case 0x9c1895: fn_009c1895(c); return true;
    case 0x9c18a0: fn_009c18a0(c); return true;
    case 0x9c18a5: fn_009c18a5(c); return true;
    case 0x9c18b0: fn_009c18b0(c); return true;
    case 0x9c18c0: fn_009c18c0(c); return true;
    case 0x9c18ca: fn_009c18ca(c); return true;
    case 0x9c18d4: fn_009c18d4(c); return true;
    case 0x9c18e0: fn_009c18e0(c); return true;
    case 0x9c18e5: fn_009c18e5(c); return true;
    case 0x9c18f0: fn_009c18f0(c); return true;
    case 0x9c18f5: fn_009c18f5(c); return true;
    case 0x9c1900: fn_009c1900(c); return true;
    case 0x9c1905: fn_009c1905(c); return true;
    case 0x9c1910: fn_009c1910(c); return true;
    case 0x9c1915: fn_009c1915(c); return true;
    case 0x9c1920: fn_009c1920(c); return true;
    case 0x9c1925: fn_009c1925(c); return true;
    case 0x9c1930: fn_009c1930(c); return true;
    case 0x9c1935: fn_009c1935(c); return true;
    case 0x9c1940: fn_009c1940(c); return true;
    case 0x9c1945: fn_009c1945(c); return true;
    case 0x9c1950: fn_009c1950(c); return true;
    case 0x9c1955: fn_009c1955(c); return true;
    case 0x9c1960: fn_009c1960(c); return true;
    case 0x9c1965: fn_009c1965(c); return true;
    case 0x9c1970: fn_009c1970(c); return true;
    case 0x9c1975: fn_009c1975(c); return true;
    case 0x9c1980: fn_009c1980(c); return true;
    case 0x9c1985: fn_009c1985(c); return true;
    case 0x9c1990: fn_009c1990(c); return true;
    case 0x9c1995: fn_009c1995(c); return true;
    case 0x9c19a0: fn_009c19a0(c); return true;
    case 0x9c19a5: fn_009c19a5(c); return true;
    case 0x9c19b0: fn_009c19b0(c); return true;
    case 0x9c19b5: fn_009c19b5(c); return true;
    case 0x9c19c0: fn_009c19c0(c); return true;
    case 0x9c19c5: fn_009c19c5(c); return true;
    case 0x9c19d0: fn_009c19d0(c); return true;
    case 0x9c19d5: fn_009c19d5(c); return true;
    case 0x9c19e0: fn_009c19e0(c); return true;
    case 0x9c19e5: fn_009c19e5(c); return true;
    case 0x9c19f0: fn_009c19f0(c); return true;
    case 0x9c19f5: fn_009c19f5(c); return true;
    case 0x9c1a00: fn_009c1a00(c); return true;
    case 0x9c1a05: fn_009c1a05(c); return true;
    case 0x9c1a10: fn_009c1a10(c); return true;
    case 0x9c1a15: fn_009c1a15(c); return true;
    case 0x9c1a20: fn_009c1a20(c); return true;
    case 0x9c1a25: fn_009c1a25(c); return true;
    case 0x9c1a30: fn_009c1a30(c); return true;
    case 0x9c1a40: fn_009c1a40(c); return true;
    case 0x9c1a45: fn_009c1a45(c); return true;
    case 0x9c1a50: fn_009c1a50(c); return true;
    case 0x9c1a55: fn_009c1a55(c); return true;
    case 0x9c1a60: fn_009c1a60(c); return true;
    case 0x9c1a65: fn_009c1a65(c); return true;
    case 0x9c1a70: fn_009c1a70(c); return true;
    case 0x9c1a75: fn_009c1a75(c); return true;
    case 0x9c1a80: fn_009c1a80(c); return true;
    case 0x9c1a85: fn_009c1a85(c); return true;
    case 0x9c1a90: fn_009c1a90(c); return true;
    case 0x9c1a95: fn_009c1a95(c); return true;
    case 0x9c1aa0: fn_009c1aa0(c); return true;
    case 0x9c1aa5: fn_009c1aa5(c); return true;
    case 0x9c1ab0: fn_009c1ab0(c); return true;
    case 0x9c1ab5: fn_009c1ab5(c); return true;
    case 0x9c1ac0: fn_009c1ac0(c); return true;
    case 0x9c1ac5: fn_009c1ac5(c); return true;
    case 0x9c1ad0: fn_009c1ad0(c); return true;
    case 0x9c1ad5: fn_009c1ad5(c); return true;
    case 0x9c1ae0: fn_009c1ae0(c); return true;
    case 0x9c1ae5: fn_009c1ae5(c); return true;
    case 0x9c1af0: fn_009c1af0(c); return true;
    case 0x9c1af5: fn_009c1af5(c); return true;
    case 0x9c1b00: fn_009c1b00(c); return true;
    case 0x9c1b05: fn_009c1b05(c); return true;
    case 0x9c1b10: fn_009c1b10(c); return true;
    case 0x9c1b15: fn_009c1b15(c); return true;
    case 0x9c1b20: fn_009c1b20(c); return true;
    case 0x9c1b25: fn_009c1b25(c); return true;
    case 0x9c1b30: fn_009c1b30(c); return true;
    case 0x9c1b35: fn_009c1b35(c); return true;
    case 0x9c1b40: fn_009c1b40(c); return true;
    case 0x9c1b45: fn_009c1b45(c); return true;
    case 0x9c1b50: fn_009c1b50(c); return true;
    case 0x9c1b55: fn_009c1b55(c); return true;
    case 0x9c1b60: fn_009c1b60(c); return true;
    case 0x9c1b65: fn_009c1b65(c); return true;
    case 0x9c1b70: fn_009c1b70(c); return true;
    case 0x9c1b75: fn_009c1b75(c); return true;
    case 0x9c1b80: fn_009c1b80(c); return true;
    case 0x9c1b85: fn_009c1b85(c); return true;
    case 0x9c1b90: fn_009c1b90(c); return true;
    case 0x9c1ba0: fn_009c1ba0(c); return true;
    case 0x9c1bd0: fn_009c1bd0(c); return true;
    case 0x9c1c00: fn_009c1c00(c); return true;
    case 0x9c1c0a: fn_009c1c0a(c); return true;
    case 0x9c1c14: fn_009c1c14(c); return true;
    case 0x9c1c20: fn_009c1c20(c); return true;
    case 0x9c1c25: fn_009c1c25(c); return true;
    case 0x9c1c30: fn_009c1c30(c); return true;
    case 0x9c1c35: fn_009c1c35(c); return true;
    case 0x9c1c40: fn_009c1c40(c); return true;
    case 0x9c1c45: fn_009c1c45(c); return true;
    case 0x9c1c50: fn_009c1c50(c); return true;
    case 0x9c1c55: fn_009c1c55(c); return true;
    case 0x9c1c60: fn_009c1c60(c); return true;
    case 0x9c1c65: fn_009c1c65(c); return true;
    case 0x9c1c70: fn_009c1c70(c); return true;
    case 0x9c1c75: fn_009c1c75(c); return true;
    case 0x9c1c80: fn_009c1c80(c); return true;
    case 0x9c1c85: fn_009c1c85(c); return true;
    case 0x9c1c90: fn_009c1c90(c); return true;
    case 0x9c1c95: fn_009c1c95(c); return true;
    case 0x9c1ca0: fn_009c1ca0(c); return true;
    case 0x9c1ca5: fn_009c1ca5(c); return true;
    case 0x9c1cb0: fn_009c1cb0(c); return true;
    case 0x9c1cb5: fn_009c1cb5(c); return true;
    case 0x9c1cc0: fn_009c1cc0(c); return true;
    case 0x9c1cc5: fn_009c1cc5(c); return true;
    case 0x9c1cd0: fn_009c1cd0(c); return true;
    case 0x9c1cd5: fn_009c1cd5(c); return true;
    case 0x9c1ce0: fn_009c1ce0(c); return true;
    case 0x9c1ce5: fn_009c1ce5(c); return true;
    case 0x9c1cf0: fn_009c1cf0(c); return true;
    case 0x9c1cf5: fn_009c1cf5(c); return true;
    case 0x9c1d00: fn_009c1d00(c); return true;
    case 0x9c1d05: fn_009c1d05(c); return true;
    case 0x9c1d10: fn_009c1d10(c); return true;
    case 0x9c1d15: fn_009c1d15(c); return true;
    case 0x9c1d20: fn_009c1d20(c); return true;
    case 0x9c1d25: fn_009c1d25(c); return true;
    case 0x9c1d30: fn_009c1d30(c); return true;
    case 0x9c1d35: fn_009c1d35(c); return true;
    case 0x9c1d40: fn_009c1d40(c); return true;
    case 0x9c1d45: fn_009c1d45(c); return true;
    case 0x9c1d50: fn_009c1d50(c); return true;
    case 0x9c1d55: fn_009c1d55(c); return true;
    case 0x9c1d60: fn_009c1d60(c); return true;
    case 0x9c1d65: fn_009c1d65(c); return true;
    case 0x9c1d70: fn_009c1d70(c); return true;
    case 0x9c1d80: fn_009c1d80(c); return true;
    case 0x9c1d85: fn_009c1d85(c); return true;
    case 0x9c1d90: fn_009c1d90(c); return true;
    case 0x9c1d95: fn_009c1d95(c); return true;
    case 0x9c1da0: fn_009c1da0(c); return true;
    case 0x9c1da5: fn_009c1da5(c); return true;
    case 0x9c1db0: fn_009c1db0(c); return true;
    case 0x9c1db5: fn_009c1db5(c); return true;
    case 0x9c1dc0: fn_009c1dc0(c); return true;
    case 0x9c1dc5: fn_009c1dc5(c); return true;
    case 0x9c1dd0: fn_009c1dd0(c); return true;
    case 0x9c1dd5: fn_009c1dd5(c); return true;
    case 0x9c1de0: fn_009c1de0(c); return true;
    case 0x9c1de5: fn_009c1de5(c); return true;
    case 0x9c1df0: fn_009c1df0(c); return true;
    case 0x9c1df5: fn_009c1df5(c); return true;
    case 0x9c1e00: fn_009c1e00(c); return true;
    case 0x9c1e05: fn_009c1e05(c); return true;
    case 0x9c1e10: fn_009c1e10(c); return true;
    case 0x9c1e15: fn_009c1e15(c); return true;
    case 0x9c1e20: fn_009c1e20(c); return true;
    case 0x9c1e25: fn_009c1e25(c); return true;
    case 0x9c1e30: fn_009c1e30(c); return true;
    case 0x9c1e35: fn_009c1e35(c); return true;
    case 0x9c1e40: fn_009c1e40(c); return true;
    case 0x9c1e45: fn_009c1e45(c); return true;
    case 0x9c1e50: fn_009c1e50(c); return true;
    case 0x9c1e55: fn_009c1e55(c); return true;
    case 0x9c1e60: fn_009c1e60(c); return true;
    case 0x9c1e65: fn_009c1e65(c); return true;
    case 0x9c1e70: fn_009c1e70(c); return true;
    case 0x9c1e75: fn_009c1e75(c); return true;
    case 0x9c1e80: fn_009c1e80(c); return true;
    case 0x9c1e85: fn_009c1e85(c); return true;
    case 0x9c1e90: fn_009c1e90(c); return true;
    case 0x9c1e95: fn_009c1e95(c); return true;
    case 0x9c1ea0: fn_009c1ea0(c); return true;
    case 0x9c1ea5: fn_009c1ea5(c); return true;
    case 0x9c1eb0: fn_009c1eb0(c); return true;
    case 0x9c1eb5: fn_009c1eb5(c); return true;
    case 0x9c1ec0: fn_009c1ec0(c); return true;
    case 0x9c1ec5: fn_009c1ec5(c); return true;
    case 0x9c1ed0: fn_009c1ed0(c); return true;
    case 0x9c1ee0: fn_009c1ee0(c); return true;
    case 0x9c1ef1: fn_009c1ef1(c); return true;
    case 0x9c1efb: fn_009c1efb(c); return true;
    case 0x9c1f00: fn_009c1f00(c); return true;
    case 0x9c1f11: fn_009c1f11(c); return true;
    case 0x9c1f1b: fn_009c1f1b(c); return true;
    case 0x9c1f20: fn_009c1f20(c); return true;
    case 0x9c1f25: fn_009c1f25(c); return true;
    case 0x9c1f30: fn_009c1f30(c); return true;
    case 0x9c1f35: fn_009c1f35(c); return true;
    case 0x9c1f40: fn_009c1f40(c); return true;
    case 0x9c1f45: fn_009c1f45(c); return true;
    case 0x9c1f50: fn_009c1f50(c); return true;
    case 0x9c1f55: fn_009c1f55(c); return true;
    case 0x9c1f60: fn_009c1f60(c); return true;
    case 0x9c1f65: fn_009c1f65(c); return true;
    case 0x9c1f70: fn_009c1f70(c); return true;
    case 0x9c1f75: fn_009c1f75(c); return true;
    case 0x9c1f80: fn_009c1f80(c); return true;
    case 0x9c1f85: fn_009c1f85(c); return true;
    case 0x9c1f90: fn_009c1f90(c); return true;
    case 0x9c1f95: fn_009c1f95(c); return true;
    case 0x9c1fa0: fn_009c1fa0(c); return true;
    case 0x9c1fa5: fn_009c1fa5(c); return true;
    case 0x9c1fb0: fn_009c1fb0(c); return true;
    case 0x9c1fb5: fn_009c1fb5(c); return true;
    case 0x9c1fc0: fn_009c1fc0(c); return true;
    case 0x9c1fc5: fn_009c1fc5(c); return true;
    case 0x9c1fd0: fn_009c1fd0(c); return true;
    case 0x9c1fd5: fn_009c1fd5(c); return true;
    case 0x9c1fe0: fn_009c1fe0(c); return true;
    case 0x9c1fe5: fn_009c1fe5(c); return true;
    case 0x9c1ff0: fn_009c1ff0(c); return true;
    case 0x9c1ff5: fn_009c1ff5(c); return true;
    case 0x9c2000: fn_009c2000(c); return true;
    case 0x9c2005: fn_009c2005(c); return true;
    case 0x9c2010: fn_009c2010(c); return true;
    case 0x9c2015: fn_009c2015(c); return true;
    case 0x9c2020: fn_009c2020(c); return true;
    case 0x9c2025: fn_009c2025(c); return true;
    case 0x9c2030: fn_009c2030(c); return true;
    case 0x9c2035: fn_009c2035(c); return true;
    case 0x9c2040: fn_009c2040(c); return true;
    case 0x9c2045: fn_009c2045(c); return true;
    case 0x9c2050: fn_009c2050(c); return true;
    case 0x9c2055: fn_009c2055(c); return true;
    case 0x9c2060: fn_009c2060(c); return true;
    case 0x9c2065: fn_009c2065(c); return true;
    case 0x9c2070: fn_009c2070(c); return true;
    case 0x9c2080: fn_009c2080(c); return true;
    case 0x9c208a: fn_009c208a(c); return true;
    case 0x9c2094: fn_009c2094(c); return true;
    case 0x9c20a0: fn_009c20a0(c); return true;
    case 0x9c20b1: fn_009c20b1(c); return true;
    case 0x9c20bb: fn_009c20bb(c); return true;
    case 0x9c20c0: fn_009c20c0(c); return true;
    case 0x9c20c5: fn_009c20c5(c); return true;
    case 0x9c20d0: fn_009c20d0(c); return true;
    case 0x9c20d5: fn_009c20d5(c); return true;
    case 0x9c20e0: fn_009c20e0(c); return true;
    case 0x9c20e5: fn_009c20e5(c); return true;
    case 0x9c20f0: fn_009c20f0(c); return true;
    case 0x9c20f5: fn_009c20f5(c); return true;
    case 0x9c2100: fn_009c2100(c); return true;
    case 0x9c2105: fn_009c2105(c); return true;
    case 0x9c2110: fn_009c2110(c); return true;
    case 0x9c2115: fn_009c2115(c); return true;
    case 0x9c2120: fn_009c2120(c); return true;
    case 0x9c2125: fn_009c2125(c); return true;
    case 0x9c2130: fn_009c2130(c); return true;
    case 0x9c2135: fn_009c2135(c); return true;
    case 0x9c2140: fn_009c2140(c); return true;
    case 0x9c2145: fn_009c2145(c); return true;
    case 0x9c2150: fn_009c2150(c); return true;
    case 0x9c2155: fn_009c2155(c); return true;
    case 0x9c2160: fn_009c2160(c); return true;
    case 0x9c2165: fn_009c2165(c); return true;
    case 0x9c2170: fn_009c2170(c); return true;
    case 0x9c2175: fn_009c2175(c); return true;
    case 0x9c2180: fn_009c2180(c); return true;
    case 0x9c2185: fn_009c2185(c); return true;
    case 0x9c2190: fn_009c2190(c); return true;
    case 0x9c2195: fn_009c2195(c); return true;
    case 0x9c21a0: fn_009c21a0(c); return true;
    case 0x9c21a5: fn_009c21a5(c); return true;
    case 0x9c21b0: fn_009c21b0(c); return true;
    case 0x9c21b5: fn_009c21b5(c); return true;
    case 0x9c21c0: fn_009c21c0(c); return true;
    case 0x9c21c5: fn_009c21c5(c); return true;
    case 0x9c21d0: fn_009c21d0(c); return true;
    case 0x9c21d5: fn_009c21d5(c); return true;
    case 0x9c21e0: fn_009c21e0(c); return true;
    case 0x9c21e5: fn_009c21e5(c); return true;
    case 0x9c21f0: fn_009c21f0(c); return true;
    case 0x9c21f5: fn_009c21f5(c); return true;
    case 0x9c2200: fn_009c2200(c); return true;
    case 0x9c2205: fn_009c2205(c); return true;
    case 0x9c2210: fn_009c2210(c); return true;
    case 0x9c2220: fn_009c2220(c); return true;
    case 0x9c2231: fn_009c2231(c); return true;
    case 0x9c223b: fn_009c223b(c); return true;
    case 0x9c2240: fn_009c2240(c); return true;
    case 0x9c2251: fn_009c2251(c); return true;
    case 0x9c225b: fn_009c225b(c); return true;
    case 0x9c2260: fn_009c2260(c); return true;
    case 0x9c2271: fn_009c2271(c); return true;
    case 0x9c227b: fn_009c227b(c); return true;
    case 0x9c2280: fn_009c2280(c); return true;
    case 0x9c2291: fn_009c2291(c); return true;
    case 0x9c229b: fn_009c229b(c); return true;
    case 0x9c22a0: fn_009c22a0(c); return true;
    case 0x9c22b1: fn_009c22b1(c); return true;
    case 0x9c22bb: fn_009c22bb(c); return true;
    case 0x9c22c0: fn_009c22c0(c); return true;
    case 0x9c22c5: fn_009c22c5(c); return true;
    case 0x9c22d0: fn_009c22d0(c); return true;
    case 0x9c22d5: fn_009c22d5(c); return true;
    case 0x9c22e0: fn_009c22e0(c); return true;
    case 0x9c22e5: fn_009c22e5(c); return true;
    case 0x9c22f0: fn_009c22f0(c); return true;
    case 0x9c22f5: fn_009c22f5(c); return true;
    case 0x9c2300: fn_009c2300(c); return true;
    case 0x9c2305: fn_009c2305(c); return true;
    case 0x9c2310: fn_009c2310(c); return true;
    case 0x9c2315: fn_009c2315(c); return true;
    case 0x9c2320: fn_009c2320(c); return true;
    case 0x9c2325: fn_009c2325(c); return true;
    case 0x9c2330: fn_009c2330(c); return true;
    case 0x9c2335: fn_009c2335(c); return true;
    case 0x9c2340: fn_009c2340(c); return true;
    case 0x9c2345: fn_009c2345(c); return true;
    case 0x9c2350: fn_009c2350(c); return true;
    case 0x9c2355: fn_009c2355(c); return true;
    case 0x9c2360: fn_009c2360(c); return true;
    case 0x9c2365: fn_009c2365(c); return true;
    case 0x9c2370: fn_009c2370(c); return true;
    case 0x9c2375: fn_009c2375(c); return true;
    case 0x9c2380: fn_009c2380(c); return true;
    case 0x9c2385: fn_009c2385(c); return true;
    case 0x9c2390: fn_009c2390(c); return true;
    case 0x9c2395: fn_009c2395(c); return true;
    case 0x9c23a0: fn_009c23a0(c); return true;
    case 0x9c23a5: fn_009c23a5(c); return true;
    case 0x9c23b0: fn_009c23b0(c); return true;
    case 0x9c23b5: fn_009c23b5(c); return true;
    case 0x9c23c0: fn_009c23c0(c); return true;
    case 0x9c23c5: fn_009c23c5(c); return true;
    case 0x9c23d0: fn_009c23d0(c); return true;
    case 0x9c23d5: fn_009c23d5(c); return true;
    case 0x9c23e0: fn_009c23e0(c); return true;
    case 0x9c23e5: fn_009c23e5(c); return true;
    case 0x9c23f0: fn_009c23f0(c); return true;
    case 0x9c23f5: fn_009c23f5(c); return true;
    case 0x9c2400: fn_009c2400(c); return true;
    case 0x9c2405: fn_009c2405(c); return true;
    case 0x9c2410: fn_009c2410(c); return true;
    case 0x9c2420: fn_009c2420(c); return true;
    case 0x9c2425: fn_009c2425(c); return true;
    case 0x9c2430: fn_009c2430(c); return true;
    case 0x9c2435: fn_009c2435(c); return true;
    case 0x9c2440: fn_009c2440(c); return true;
    case 0x9c2445: fn_009c2445(c); return true;
    case 0x9c2450: fn_009c2450(c); return true;
    case 0x9c2455: fn_009c2455(c); return true;
    case 0x9c2460: fn_009c2460(c); return true;
    case 0x9c2465: fn_009c2465(c); return true;
    case 0x9c2470: fn_009c2470(c); return true;
    case 0x9c2475: fn_009c2475(c); return true;
    case 0x9c2480: fn_009c2480(c); return true;
    case 0x9c2485: fn_009c2485(c); return true;
    case 0x9c2490: fn_009c2490(c); return true;
    case 0x9c2495: fn_009c2495(c); return true;
    case 0x9c24a0: fn_009c24a0(c); return true;
    case 0x9c24a5: fn_009c24a5(c); return true;
    case 0x9c24b0: fn_009c24b0(c); return true;
    case 0x9c24b5: fn_009c24b5(c); return true;
    case 0x9c24c0: fn_009c24c0(c); return true;
    case 0x9c24c5: fn_009c24c5(c); return true;
    case 0x9c24d0: fn_009c24d0(c); return true;
    case 0x9c24d5: fn_009c24d5(c); return true;
    case 0x9c24e0: fn_009c24e0(c); return true;
    case 0x9c24e5: fn_009c24e5(c); return true;
    case 0x9c24f0: fn_009c24f0(c); return true;
    case 0x9c24f5: fn_009c24f5(c); return true;
    case 0x9c2500: fn_009c2500(c); return true;
    case 0x9c2505: fn_009c2505(c); return true;
    case 0x9c2510: fn_009c2510(c); return true;
    case 0x9c2515: fn_009c2515(c); return true;
    case 0x9c2520: fn_009c2520(c); return true;
    case 0x9c2525: fn_009c2525(c); return true;
    case 0x9c2530: fn_009c2530(c); return true;
    case 0x9c2535: fn_009c2535(c); return true;
    case 0x9c2540: fn_009c2540(c); return true;
    case 0x9c2545: fn_009c2545(c); return true;
    case 0x9c2550: fn_009c2550(c); return true;
    case 0x9c2555: fn_009c2555(c); return true;
    case 0x9c2560: fn_009c2560(c); return true;
    case 0x9c2565: fn_009c2565(c); return true;
    case 0x9c2570: fn_009c2570(c); return true;
    case 0x9c2580: fn_009c2580(c); return true;
    case 0x9c2585: fn_009c2585(c); return true;
    case 0x9c2590: fn_009c2590(c); return true;
    case 0x9c2595: fn_009c2595(c); return true;
    case 0x9c25a0: fn_009c25a0(c); return true;
    case 0x9c25a5: fn_009c25a5(c); return true;
    case 0x9c25b0: fn_009c25b0(c); return true;
    case 0x9c25b5: fn_009c25b5(c); return true;
    case 0x9c25c0: fn_009c25c0(c); return true;
    case 0x9c25c5: fn_009c25c5(c); return true;
    case 0x9c25d0: fn_009c25d0(c); return true;
    case 0x9c25d5: fn_009c25d5(c); return true;
    case 0x9c25e0: fn_009c25e0(c); return true;
    case 0x9c25e5: fn_009c25e5(c); return true;
    case 0x9c25f0: fn_009c25f0(c); return true;
    case 0x9c25f5: fn_009c25f5(c); return true;
    case 0x9c2600: fn_009c2600(c); return true;
    case 0x9c2605: fn_009c2605(c); return true;
    case 0x9c2610: fn_009c2610(c); return true;
    case 0x9c2615: fn_009c2615(c); return true;
    case 0x9c2620: fn_009c2620(c); return true;
    case 0x9c2625: fn_009c2625(c); return true;
    case 0x9c2630: fn_009c2630(c); return true;
    case 0x9c2635: fn_009c2635(c); return true;
    case 0x9c2640: fn_009c2640(c); return true;
    case 0x9c2645: fn_009c2645(c); return true;
    case 0x9c2650: fn_009c2650(c); return true;
    case 0x9c2655: fn_009c2655(c); return true;
    case 0x9c2660: fn_009c2660(c); return true;
    case 0x9c2665: fn_009c2665(c); return true;
    case 0x9c2670: fn_009c2670(c); return true;
    case 0x9c2675: fn_009c2675(c); return true;
    case 0x9c2680: fn_009c2680(c); return true;
    case 0x9c2685: fn_009c2685(c); return true;
    case 0x9c2690: fn_009c2690(c); return true;
    case 0x9c2695: fn_009c2695(c); return true;
    case 0x9c26a0: fn_009c26a0(c); return true;
    case 0x9c26a5: fn_009c26a5(c); return true;
    case 0x9c26b0: fn_009c26b0(c); return true;
    case 0x9c26b5: fn_009c26b5(c); return true;
    case 0x9c26c0: fn_009c26c0(c); return true;
    case 0x9c26c5: fn_009c26c5(c); return true;
    case 0x9c26d0: fn_009c26d0(c); return true;
    case 0x9c26e0: fn_009c26e0(c); return true;
    case 0x9c26ea: fn_009c26ea(c); return true;
    case 0x9c26f0: fn_009c26f0(c); return true;
    case 0x9c26f5: fn_009c26f5(c); return true;
    case 0x9c2700: fn_009c2700(c); return true;
    case 0x9c2705: fn_009c2705(c); return true;
    case 0x9c2710: fn_009c2710(c); return true;
    case 0x9c2715: fn_009c2715(c); return true;
    case 0x9c2720: fn_009c2720(c); return true;
    case 0x9c2725: fn_009c2725(c); return true;
    case 0x9c2730: fn_009c2730(c); return true;
    case 0x9c2735: fn_009c2735(c); return true;
    case 0x9c2740: fn_009c2740(c); return true;
    case 0x9c2745: fn_009c2745(c); return true;
    case 0x9c2750: fn_009c2750(c); return true;
    case 0x9c2755: fn_009c2755(c); return true;
    case 0x9c2760: fn_009c2760(c); return true;
    case 0x9c2765: fn_009c2765(c); return true;
    case 0x9c2770: fn_009c2770(c); return true;
    case 0x9c2775: fn_009c2775(c); return true;
    case 0x9c2780: fn_009c2780(c); return true;
    case 0x9c2785: fn_009c2785(c); return true;
    case 0x9c2790: fn_009c2790(c); return true;
    case 0x9c2795: fn_009c2795(c); return true;
    case 0x9c27a0: fn_009c27a0(c); return true;
    case 0x9c27a5: fn_009c27a5(c); return true;
    case 0x9c27b0: fn_009c27b0(c); return true;
    case 0x9c27b5: fn_009c27b5(c); return true;
    case 0x9c27c0: fn_009c27c0(c); return true;
    case 0x9c27c5: fn_009c27c5(c); return true;
    case 0x9c27d0: fn_009c27d0(c); return true;
    case 0x9c27d5: fn_009c27d5(c); return true;
    case 0x9c27e0: fn_009c27e0(c); return true;
    case 0x9c27e5: fn_009c27e5(c); return true;
    case 0x9c27f0: fn_009c27f0(c); return true;
    case 0x9c27f5: fn_009c27f5(c); return true;
    case 0x9c2800: fn_009c2800(c); return true;
    case 0x9c2805: fn_009c2805(c); return true;
    case 0x9c2810: fn_009c2810(c); return true;
    case 0x9c2815: fn_009c2815(c); return true;
    case 0x9c2820: fn_009c2820(c); return true;
    case 0x9c2825: fn_009c2825(c); return true;
    case 0x9c2830: fn_009c2830(c); return true;
    case 0x9c2835: fn_009c2835(c); return true;
    case 0x9c2840: fn_009c2840(c); return true;
    case 0x9c2850: fn_009c2850(c); return true;
    case 0x9c2855: fn_009c2855(c); return true;
    case 0x9c2860: fn_009c2860(c); return true;
    case 0x9c2865: fn_009c2865(c); return true;
    case 0x9c2870: fn_009c2870(c); return true;
    case 0x9c2875: fn_009c2875(c); return true;
    case 0x9c2880: fn_009c2880(c); return true;
    case 0x9c2885: fn_009c2885(c); return true;
    case 0x9c2890: fn_009c2890(c); return true;
    case 0x9c2895: fn_009c2895(c); return true;
    case 0x9c28a0: fn_009c28a0(c); return true;
    case 0x9c28a5: fn_009c28a5(c); return true;
    case 0x9c28b0: fn_009c28b0(c); return true;
    case 0x9c28b5: fn_009c28b5(c); return true;
    case 0x9c28c0: fn_009c28c0(c); return true;
    case 0x9c28c5: fn_009c28c5(c); return true;
    case 0x9c28d0: fn_009c28d0(c); return true;
    case 0x9c28d5: fn_009c28d5(c); return true;
    case 0x9c28e0: fn_009c28e0(c); return true;
    case 0x9c28e5: fn_009c28e5(c); return true;
    case 0x9c28f0: fn_009c28f0(c); return true;
    case 0x9c28f5: fn_009c28f5(c); return true;
    case 0x9c2900: fn_009c2900(c); return true;
    case 0x9c2905: fn_009c2905(c); return true;
    case 0x9c2910: fn_009c2910(c); return true;
    case 0x9c2915: fn_009c2915(c); return true;
    case 0x9c2920: fn_009c2920(c); return true;
    case 0x9c2925: fn_009c2925(c); return true;
    case 0x9c2930: fn_009c2930(c); return true;
    case 0x9c2935: fn_009c2935(c); return true;
    case 0x9c2940: fn_009c2940(c); return true;
    case 0x9c2945: fn_009c2945(c); return true;
    case 0x9c2950: fn_009c2950(c); return true;
    case 0x9c2955: fn_009c2955(c); return true;
    case 0x9c2960: fn_009c2960(c); return true;
    case 0x9c2965: fn_009c2965(c); return true;
    case 0x9c2970: fn_009c2970(c); return true;
    case 0x9c2975: fn_009c2975(c); return true;
    case 0x9c2980: fn_009c2980(c); return true;
    case 0x9c2985: fn_009c2985(c); return true;
    case 0x9c2990: fn_009c2990(c); return true;
    case 0x9c2995: fn_009c2995(c); return true;
    case 0x9c29a0: fn_009c29a0(c); return true;
    case 0x9c29b0: fn_009c29b0(c); return true;
    case 0x9c29b5: fn_009c29b5(c); return true;
    case 0x9c29c0: fn_009c29c0(c); return true;
    case 0x9c29c5: fn_009c29c5(c); return true;
    case 0x9c29d0: fn_009c29d0(c); return true;
    case 0x9c29d5: fn_009c29d5(c); return true;
    case 0x9c29e0: fn_009c29e0(c); return true;
    case 0x9c29e5: fn_009c29e5(c); return true;
    case 0x9c29f0: fn_009c29f0(c); return true;
    case 0x9c29f5: fn_009c29f5(c); return true;
    case 0x9c2a00: fn_009c2a00(c); return true;
    case 0x9c2a05: fn_009c2a05(c); return true;
    case 0x9c2a10: fn_009c2a10(c); return true;
    case 0x9c2a15: fn_009c2a15(c); return true;
    case 0x9c2a20: fn_009c2a20(c); return true;
    case 0x9c2a25: fn_009c2a25(c); return true;
    case 0x9c2a30: fn_009c2a30(c); return true;
    case 0x9c2a35: fn_009c2a35(c); return true;
    case 0x9c2a40: fn_009c2a40(c); return true;
    case 0x9c2a45: fn_009c2a45(c); return true;
    case 0x9c2a50: fn_009c2a50(c); return true;
    case 0x9c2a55: fn_009c2a55(c); return true;
    case 0x9c2a60: fn_009c2a60(c); return true;
    case 0x9c2a65: fn_009c2a65(c); return true;
    case 0x9c2a70: fn_009c2a70(c); return true;
    case 0x9c2a75: fn_009c2a75(c); return true;
    case 0x9c2a80: fn_009c2a80(c); return true;
    case 0x9c2a85: fn_009c2a85(c); return true;
    case 0x9c2a90: fn_009c2a90(c); return true;
    case 0x9c2a95: fn_009c2a95(c); return true;
    case 0x9c2aa0: fn_009c2aa0(c); return true;
    case 0x9c2aa5: fn_009c2aa5(c); return true;
    case 0x9c2ab0: fn_009c2ab0(c); return true;
    case 0x9c2ab5: fn_009c2ab5(c); return true;
    case 0x9c2ac0: fn_009c2ac0(c); return true;
    case 0x9c2ac5: fn_009c2ac5(c); return true;
    case 0x9c2ad0: fn_009c2ad0(c); return true;
    case 0x9c2ad5: fn_009c2ad5(c); return true;
    case 0x9c2ae0: fn_009c2ae0(c); return true;
    case 0x9c2ae5: fn_009c2ae5(c); return true;
    case 0x9c2af0: fn_009c2af0(c); return true;
    case 0x9c2af5: fn_009c2af5(c); return true;
    case 0x9c2b00: fn_009c2b00(c); return true;
    case 0x9c2b10: fn_009c2b10(c); return true;
    case 0x9c2b1c: fn_009c2b1c(c); return true;
    case 0x9c2b26: fn_009c2b26(c); return true;
    case 0x9c2b30: fn_009c2b30(c); return true;
    case 0x9c2b35: fn_009c2b35(c); return true;
    case 0x9c2b40: fn_009c2b40(c); return true;
    case 0x9c2b45: fn_009c2b45(c); return true;
    case 0x9c2b50: fn_009c2b50(c); return true;
    case 0x9c2b55: fn_009c2b55(c); return true;
    case 0x9c2b60: fn_009c2b60(c); return true;
    case 0x9c2b65: fn_009c2b65(c); return true;
    case 0x9c2b70: fn_009c2b70(c); return true;
    case 0x9c2b75: fn_009c2b75(c); return true;
    case 0x9c2b80: fn_009c2b80(c); return true;
    case 0x9c2b85: fn_009c2b85(c); return true;
    case 0x9c2b90: fn_009c2b90(c); return true;
    case 0x9c2b95: fn_009c2b95(c); return true;
    case 0x9c2ba0: fn_009c2ba0(c); return true;
    case 0x9c2ba5: fn_009c2ba5(c); return true;
    case 0x9c2bb0: fn_009c2bb0(c); return true;
    case 0x9c2bb5: fn_009c2bb5(c); return true;
    case 0x9c2bc0: fn_009c2bc0(c); return true;
    case 0x9c2bc5: fn_009c2bc5(c); return true;
    case 0x9c2bd0: fn_009c2bd0(c); return true;
    case 0x9c2bd5: fn_009c2bd5(c); return true;
    case 0x9c2be0: fn_009c2be0(c); return true;
    case 0x9c2be5: fn_009c2be5(c); return true;
    case 0x9c2bf0: fn_009c2bf0(c); return true;
    case 0x9c2bf5: fn_009c2bf5(c); return true;
    case 0x9c2c00: fn_009c2c00(c); return true;
    case 0x9c2c05: fn_009c2c05(c); return true;
    case 0x9c2c10: fn_009c2c10(c); return true;
    case 0x9c2c15: fn_009c2c15(c); return true;
    case 0x9c2c20: fn_009c2c20(c); return true;
    case 0x9c2c25: fn_009c2c25(c); return true;
    case 0x9c2c30: fn_009c2c30(c); return true;
    case 0x9c2c35: fn_009c2c35(c); return true;
    case 0x9c2c40: fn_009c2c40(c); return true;
    case 0x9c2c45: fn_009c2c45(c); return true;
    case 0x9c2c50: fn_009c2c50(c); return true;
    case 0x9c2c55: fn_009c2c55(c); return true;
    case 0x9c2c60: fn_009c2c60(c); return true;
    case 0x9c2c65: fn_009c2c65(c); return true;
    case 0x9c2c70: fn_009c2c70(c); return true;
    case 0x9c2c75: fn_009c2c75(c); return true;
    case 0x9c2c80: fn_009c2c80(c); return true;
    case 0x9c2c90: fn_009c2c90(c); return true;
    case 0x9c2ca1: fn_009c2ca1(c); return true;
    case 0x9c2cab: fn_009c2cab(c); return true;
    case 0x9c2cb0: fn_009c2cb0(c); return true;
    case 0x9c2cb5: fn_009c2cb5(c); return true;
    case 0x9c2cc0: fn_009c2cc0(c); return true;
    case 0x9c2cc5: fn_009c2cc5(c); return true;
    case 0x9c2cd0: fn_009c2cd0(c); return true;
    case 0x9c2cd5: fn_009c2cd5(c); return true;
    case 0x9c2ce0: fn_009c2ce0(c); return true;
    case 0x9c2ce5: fn_009c2ce5(c); return true;
    case 0x9c2cf0: fn_009c2cf0(c); return true;
    case 0x9c2cf5: fn_009c2cf5(c); return true;
    case 0x9c2d00: fn_009c2d00(c); return true;
    case 0x9c2d05: fn_009c2d05(c); return true;
    case 0x9c2d10: fn_009c2d10(c); return true;
    case 0x9c2d15: fn_009c2d15(c); return true;
    case 0x9c2d20: fn_009c2d20(c); return true;
    case 0x9c2d25: fn_009c2d25(c); return true;
    case 0x9c2d30: fn_009c2d30(c); return true;
    case 0x9c2d35: fn_009c2d35(c); return true;
    case 0x9c2d40: fn_009c2d40(c); return true;
    case 0x9c2d45: fn_009c2d45(c); return true;
    case 0x9c2d50: fn_009c2d50(c); return true;
    case 0x9c2d55: fn_009c2d55(c); return true;
    case 0x9c2d60: fn_009c2d60(c); return true;
    case 0x9c2d65: fn_009c2d65(c); return true;
    case 0x9c2d70: fn_009c2d70(c); return true;
    case 0x9c2d75: fn_009c2d75(c); return true;
    case 0x9c2d80: fn_009c2d80(c); return true;
    case 0x9c2d85: fn_009c2d85(c); return true;
    case 0x9c2d90: fn_009c2d90(c); return true;
    case 0x9c2d95: fn_009c2d95(c); return true;
    case 0x9c2da0: fn_009c2da0(c); return true;
    case 0x9c2da5: fn_009c2da5(c); return true;
    case 0x9c2db0: fn_009c2db0(c); return true;
    case 0x9c2db5: fn_009c2db5(c); return true;
    case 0x9c2dc0: fn_009c2dc0(c); return true;
    case 0x9c2dc5: fn_009c2dc5(c); return true;
    case 0x9c2dd0: fn_009c2dd0(c); return true;
    case 0x9c2dd5: fn_009c2dd5(c); return true;
    case 0x9c2de0: fn_009c2de0(c); return true;
    case 0x9c2de5: fn_009c2de5(c); return true;
    case 0x9c2df0: fn_009c2df0(c); return true;
    case 0x9c2df5: fn_009c2df5(c); return true;
    case 0x9c2e00: fn_009c2e00(c); return true;
    case 0x9c2e10: fn_009c2e10(c); return true;
    case 0x9c2e15: fn_009c2e15(c); return true;
    case 0x9c2e20: fn_009c2e20(c); return true;
    case 0x9c2e25: fn_009c2e25(c); return true;
    case 0x9c2e30: fn_009c2e30(c); return true;
    case 0x9c2e35: fn_009c2e35(c); return true;
    case 0x9c2e40: fn_009c2e40(c); return true;
    case 0x9c2e45: fn_009c2e45(c); return true;
    case 0x9c2e50: fn_009c2e50(c); return true;
    case 0x9c2e55: fn_009c2e55(c); return true;
    case 0x9c2e60: fn_009c2e60(c); return true;
    case 0x9c2e65: fn_009c2e65(c); return true;
    case 0x9c2e70: fn_009c2e70(c); return true;
    case 0x9c2e75: fn_009c2e75(c); return true;
    case 0x9c2e80: fn_009c2e80(c); return true;
    case 0x9c2e85: fn_009c2e85(c); return true;
    case 0x9c2e90: fn_009c2e90(c); return true;
    case 0x9c2e95: fn_009c2e95(c); return true;
    case 0x9c2ea0: fn_009c2ea0(c); return true;
    case 0x9c2ea5: fn_009c2ea5(c); return true;
    case 0x9c2eb0: fn_009c2eb0(c); return true;
    case 0x9c2eb5: fn_009c2eb5(c); return true;
    case 0x9c2ec0: fn_009c2ec0(c); return true;
    case 0x9c2ec5: fn_009c2ec5(c); return true;
    case 0x9c2ed0: fn_009c2ed0(c); return true;
    case 0x9c2ed5: fn_009c2ed5(c); return true;
    case 0x9c2ee0: fn_009c2ee0(c); return true;
    case 0x9c2ee5: fn_009c2ee5(c); return true;
    case 0x9c2ef0: fn_009c2ef0(c); return true;
    case 0x9c2ef5: fn_009c2ef5(c); return true;
    case 0x9c2f00: fn_009c2f00(c); return true;
    case 0x9c2f05: fn_009c2f05(c); return true;
    case 0x9c2f10: fn_009c2f10(c); return true;
    case 0x9c2f15: fn_009c2f15(c); return true;
    case 0x9c2f20: fn_009c2f20(c); return true;
    case 0x9c2f25: fn_009c2f25(c); return true;
    case 0x9c2f30: fn_009c2f30(c); return true;
    case 0x9c2f35: fn_009c2f35(c); return true;
    case 0x9c2f40: fn_009c2f40(c); return true;
    case 0x9c2f45: fn_009c2f45(c); return true;
    case 0x9c2f50: fn_009c2f50(c); return true;
    case 0x9c2f55: fn_009c2f55(c); return true;
    case 0x9c2f60: fn_009c2f60(c); return true;
    case 0x9c2f70: fn_009c2f70(c); return true;
    case 0x9c2f75: fn_009c2f75(c); return true;
    case 0x9c2f80: fn_009c2f80(c); return true;
    case 0x9c2f85: fn_009c2f85(c); return true;
    case 0x9c2f90: fn_009c2f90(c); return true;
    case 0x9c2f95: fn_009c2f95(c); return true;
    case 0x9c2fa0: fn_009c2fa0(c); return true;
    case 0x9c2fa5: fn_009c2fa5(c); return true;
    case 0x9c2fb0: fn_009c2fb0(c); return true;
    case 0x9c2fb5: fn_009c2fb5(c); return true;
    case 0x9c2fc0: fn_009c2fc0(c); return true;
    case 0x9c2fc5: fn_009c2fc5(c); return true;
    case 0x9c2fd0: fn_009c2fd0(c); return true;
    case 0x9c2fd5: fn_009c2fd5(c); return true;
    case 0x9c2fe0: fn_009c2fe0(c); return true;
    case 0x9c2fe5: fn_009c2fe5(c); return true;
    case 0x9c2ff0: fn_009c2ff0(c); return true;
    case 0x9c2ff5: fn_009c2ff5(c); return true;
    case 0x9c3000: fn_009c3000(c); return true;
    case 0x9c3005: fn_009c3005(c); return true;
    case 0x9c3010: fn_009c3010(c); return true;
    case 0x9c3015: fn_009c3015(c); return true;
    case 0x9c3020: fn_009c3020(c); return true;
    case 0x9c3025: fn_009c3025(c); return true;
    case 0x9c3030: fn_009c3030(c); return true;
    case 0x9c3035: fn_009c3035(c); return true;
    case 0x9c3040: fn_009c3040(c); return true;
    case 0x9c3045: fn_009c3045(c); return true;
    case 0x9c3050: fn_009c3050(c); return true;
    case 0x9c3055: fn_009c3055(c); return true;
    case 0x9c3060: fn_009c3060(c); return true;
    case 0x9c3065: fn_009c3065(c); return true;
    case 0x9c3070: fn_009c3070(c); return true;
    case 0x9c3075: fn_009c3075(c); return true;
    case 0x9c3080: fn_009c3080(c); return true;
    case 0x9c3085: fn_009c3085(c); return true;
    case 0x9c3090: fn_009c3090(c); return true;
    case 0x9c3095: fn_009c3095(c); return true;
    case 0x9c30a0: fn_009c30a0(c); return true;
    case 0x9c30a5: fn_009c30a5(c); return true;
    case 0x9c30b0: fn_009c30b0(c); return true;
    case 0x9c30b5: fn_009c30b5(c); return true;
    case 0x9c30c0: fn_009c30c0(c); return true;
    case 0x9c30d0: fn_009c30d0(c); return true;
    case 0x9c30df: fn_009c30df(c); return true;
    case 0x9c30f0: fn_009c30f0(c); return true;
    case 0x9c30f5: fn_009c30f5(c); return true;
    case 0x9c3100: fn_009c3100(c); return true;
    case 0x9c3105: fn_009c3105(c); return true;
    case 0x9c3110: fn_009c3110(c); return true;
    case 0x9c3115: fn_009c3115(c); return true;
    case 0x9c3120: fn_009c3120(c); return true;
    case 0x9c3125: fn_009c3125(c); return true;
    case 0x9c3130: fn_009c3130(c); return true;
    case 0x9c3135: fn_009c3135(c); return true;
    case 0x9c3140: fn_009c3140(c); return true;
    case 0x9c3145: fn_009c3145(c); return true;
    case 0x9c3150: fn_009c3150(c); return true;
    case 0x9c3155: fn_009c3155(c); return true;
    case 0x9c3160: fn_009c3160(c); return true;
    case 0x9c3165: fn_009c3165(c); return true;
    case 0x9c3170: fn_009c3170(c); return true;
    case 0x9c3175: fn_009c3175(c); return true;
    case 0x9c3180: fn_009c3180(c); return true;
    case 0x9c3185: fn_009c3185(c); return true;
    case 0x9c3190: fn_009c3190(c); return true;
    case 0x9c3195: fn_009c3195(c); return true;
    case 0x9c31a0: fn_009c31a0(c); return true;
    case 0x9c31a5: fn_009c31a5(c); return true;
    case 0x9c31b0: fn_009c31b0(c); return true;
    case 0x9c31b5: fn_009c31b5(c); return true;
    case 0x9c31c0: fn_009c31c0(c); return true;
    case 0x9c31c5: fn_009c31c5(c); return true;
    case 0x9c31d0: fn_009c31d0(c); return true;
    case 0x9c31d5: fn_009c31d5(c); return true;
    case 0x9c31e0: fn_009c31e0(c); return true;
    case 0x9c31e5: fn_009c31e5(c); return true;
    case 0x9c31f0: fn_009c31f0(c); return true;
    case 0x9c31f5: fn_009c31f5(c); return true;
    case 0x9c3200: fn_009c3200(c); return true;
    case 0x9c3205: fn_009c3205(c); return true;
    case 0x9c3210: fn_009c3210(c); return true;
    case 0x9c3215: fn_009c3215(c); return true;
    case 0x9c3220: fn_009c3220(c); return true;
    case 0x9c3225: fn_009c3225(c); return true;
    case 0x9c3230: fn_009c3230(c); return true;
    case 0x9c3235: fn_009c3235(c); return true;
    case 0x9c3240: fn_009c3240(c); return true;
    case 0x9c3250: fn_009c3250(c); return true;
    case 0x9c325f: fn_009c325f(c); return true;
    case 0x9c3270: fn_009c3270(c); return true;
    case 0x9c3275: fn_009c3275(c); return true;
    case 0x9c3280: fn_009c3280(c); return true;
    case 0x9c3285: fn_009c3285(c); return true;
    case 0x9c3290: fn_009c3290(c); return true;
    case 0x9c3295: fn_009c3295(c); return true;
    case 0x9c32a0: fn_009c32a0(c); return true;
    case 0x9c32a5: fn_009c32a5(c); return true;
    case 0x9c32b0: fn_009c32b0(c); return true;
    case 0x9c32b5: fn_009c32b5(c); return true;
    case 0x9c32c0: fn_009c32c0(c); return true;
    case 0x9c32c5: fn_009c32c5(c); return true;
    case 0x9c32d0: fn_009c32d0(c); return true;
    case 0x9c32d5: fn_009c32d5(c); return true;
    case 0x9c32e0: fn_009c32e0(c); return true;
    case 0x9c32e5: fn_009c32e5(c); return true;
    case 0x9c32f0: fn_009c32f0(c); return true;
    case 0x9c32f5: fn_009c32f5(c); return true;
    case 0x9c3300: fn_009c3300(c); return true;
    case 0x9c3305: fn_009c3305(c); return true;
    case 0x9c3310: fn_009c3310(c); return true;
    case 0x9c3315: fn_009c3315(c); return true;
    case 0x9c3320: fn_009c3320(c); return true;
    case 0x9c3325: fn_009c3325(c); return true;
    case 0x9c3330: fn_009c3330(c); return true;
    case 0x9c3335: fn_009c3335(c); return true;
    case 0x9c3340: fn_009c3340(c); return true;
    case 0x9c3345: fn_009c3345(c); return true;
    case 0x9c3350: fn_009c3350(c); return true;
    case 0x9c3355: fn_009c3355(c); return true;
    case 0x9c3360: fn_009c3360(c); return true;
    case 0x9c3365: fn_009c3365(c); return true;
    case 0x9c3370: fn_009c3370(c); return true;
    case 0x9c3375: fn_009c3375(c); return true;
    case 0x9c3380: fn_009c3380(c); return true;
    case 0x9c3385: fn_009c3385(c); return true;
    case 0x9c3390: fn_009c3390(c); return true;
    case 0x9c3395: fn_009c3395(c); return true;
    case 0x9c33a0: fn_009c33a0(c); return true;
    case 0x9c33a5: fn_009c33a5(c); return true;
    case 0x9c33b0: fn_009c33b0(c); return true;
    case 0x9c33b5: fn_009c33b5(c); return true;
    case 0x9c33c0: fn_009c33c0(c); return true;
    case 0x9c33d0: fn_009c33d0(c); return true;
    case 0x9c33df: fn_009c33df(c); return true;
    case 0x9c33f0: fn_009c33f0(c); return true;
    case 0x9c33f5: fn_009c33f5(c); return true;
    case 0x9c3400: fn_009c3400(c); return true;
    case 0x9c3405: fn_009c3405(c); return true;
    case 0x9c3410: fn_009c3410(c); return true;
    case 0x9c3415: fn_009c3415(c); return true;
    case 0x9c3420: fn_009c3420(c); return true;
    case 0x9c3425: fn_009c3425(c); return true;
    case 0x9c3430: fn_009c3430(c); return true;
    case 0x9c3435: fn_009c3435(c); return true;
    case 0x9c3440: fn_009c3440(c); return true;
    case 0x9c3445: fn_009c3445(c); return true;
    case 0x9c3450: fn_009c3450(c); return true;
    case 0x9c3455: fn_009c3455(c); return true;
    case 0x9c3460: fn_009c3460(c); return true;
    case 0x9c3465: fn_009c3465(c); return true;
    case 0x9c3470: fn_009c3470(c); return true;
    case 0x9c3475: fn_009c3475(c); return true;
    case 0x9c3480: fn_009c3480(c); return true;
    case 0x9c3485: fn_009c3485(c); return true;
    case 0x9c3490: fn_009c3490(c); return true;
    case 0x9c3495: fn_009c3495(c); return true;
    case 0x9c34a0: fn_009c34a0(c); return true;
    case 0x9c34a5: fn_009c34a5(c); return true;
    case 0x9c34b0: fn_009c34b0(c); return true;
    case 0x9c34b5: fn_009c34b5(c); return true;
    case 0x9c34c0: fn_009c34c0(c); return true;
    case 0x9c34c5: fn_009c34c5(c); return true;
    case 0x9c34d0: fn_009c34d0(c); return true;
    case 0x9c34d5: fn_009c34d5(c); return true;
    case 0x9c34e0: fn_009c34e0(c); return true;
    case 0x9c34e5: fn_009c34e5(c); return true;
    case 0x9c34f0: fn_009c34f0(c); return true;
    case 0x9c34f5: fn_009c34f5(c); return true;
    case 0x9c3500: fn_009c3500(c); return true;
    case 0x9c3505: fn_009c3505(c); return true;
    case 0x9c3510: fn_009c3510(c); return true;
    case 0x9c3515: fn_009c3515(c); return true;
    case 0x9c3520: fn_009c3520(c); return true;
    case 0x9c3525: fn_009c3525(c); return true;
    case 0x9c3530: fn_009c3530(c); return true;
    case 0x9c3535: fn_009c3535(c); return true;
    case 0x9c3540: fn_009c3540(c); return true;
    case 0x9c3550: fn_009c3550(c); return true;
    case 0x9c3555: fn_009c3555(c); return true;
    case 0x9c3560: fn_009c3560(c); return true;
    case 0x9c3565: fn_009c3565(c); return true;
    case 0x9c3570: fn_009c3570(c); return true;
    case 0x9c3575: fn_009c3575(c); return true;
    case 0x9c3580: fn_009c3580(c); return true;
    case 0x9c3585: fn_009c3585(c); return true;
    case 0x9c3590: fn_009c3590(c); return true;
    case 0x9c3595: fn_009c3595(c); return true;
    case 0x9c35a0: fn_009c35a0(c); return true;
    case 0x9c35a5: fn_009c35a5(c); return true;
    case 0x9c35b0: fn_009c35b0(c); return true;
    case 0x9c35b5: fn_009c35b5(c); return true;
    case 0x9c35c0: fn_009c35c0(c); return true;
    case 0x9c35c5: fn_009c35c5(c); return true;
    case 0x9c35d0: fn_009c35d0(c); return true;
    case 0x9c35d5: fn_009c35d5(c); return true;
    case 0x9c35e0: fn_009c35e0(c); return true;
    case 0x9c35e5: fn_009c35e5(c); return true;
    case 0x9c35f0: fn_009c35f0(c); return true;
    case 0x9c35f5: fn_009c35f5(c); return true;
    case 0x9c3600: fn_009c3600(c); return true;
    case 0x9c3605: fn_009c3605(c); return true;
    case 0x9c3610: fn_009c3610(c); return true;
    case 0x9c3615: fn_009c3615(c); return true;
    case 0x9c3620: fn_009c3620(c); return true;
    case 0x9c3625: fn_009c3625(c); return true;
    case 0x9c3630: fn_009c3630(c); return true;
    case 0x9c3635: fn_009c3635(c); return true;
    case 0x9c3640: fn_009c3640(c); return true;
    case 0x9c3645: fn_009c3645(c); return true;
    case 0x9c3650: fn_009c3650(c); return true;
    case 0x9c3655: fn_009c3655(c); return true;
    case 0x9c3660: fn_009c3660(c); return true;
    case 0x9c3665: fn_009c3665(c); return true;
    case 0x9c3670: fn_009c3670(c); return true;
    case 0x9c3675: fn_009c3675(c); return true;
    case 0x9c3680: fn_009c3680(c); return true;
    case 0x9c3685: fn_009c3685(c); return true;
    case 0x9c3690: fn_009c3690(c); return true;
    case 0x9c3695: fn_009c3695(c); return true;
    case 0x9c36a0: fn_009c36a0(c); return true;
    case 0x9c36b0: fn_009c36b0(c); return true;
    case 0x9c36bf: fn_009c36bf(c); return true;
    case 0x9c36d0: fn_009c36d0(c); return true;
    case 0x9c36d5: fn_009c36d5(c); return true;
    case 0x9c36e0: fn_009c36e0(c); return true;
    case 0x9c36e5: fn_009c36e5(c); return true;
    case 0x9c36f0: fn_009c36f0(c); return true;
    case 0x9c36f5: fn_009c36f5(c); return true;
    case 0x9c3700: fn_009c3700(c); return true;
    case 0x9c3705: fn_009c3705(c); return true;
    case 0x9c3710: fn_009c3710(c); return true;
    case 0x9c3715: fn_009c3715(c); return true;
    case 0x9c3720: fn_009c3720(c); return true;
    case 0x9c3725: fn_009c3725(c); return true;
    case 0x9c3730: fn_009c3730(c); return true;
    case 0x9c3735: fn_009c3735(c); return true;
    case 0x9c3740: fn_009c3740(c); return true;
    case 0x9c3745: fn_009c3745(c); return true;
    case 0x9c3750: fn_009c3750(c); return true;
    case 0x9c3755: fn_009c3755(c); return true;
    case 0x9c3760: fn_009c3760(c); return true;
    case 0x9c3765: fn_009c3765(c); return true;
    case 0x9c3770: fn_009c3770(c); return true;
    case 0x9c3775: fn_009c3775(c); return true;
    case 0x9c3780: fn_009c3780(c); return true;
    case 0x9c3785: fn_009c3785(c); return true;
    case 0x9c3790: fn_009c3790(c); return true;
    case 0x9c3795: fn_009c3795(c); return true;
    case 0x9c37a0: fn_009c37a0(c); return true;
    case 0x9c37a5: fn_009c37a5(c); return true;
    case 0x9c37b0: fn_009c37b0(c); return true;
    case 0x9c37b5: fn_009c37b5(c); return true;
    case 0x9c37c0: fn_009c37c0(c); return true;
    case 0x9c37c5: fn_009c37c5(c); return true;
    case 0x9c37d0: fn_009c37d0(c); return true;
    case 0x9c37d5: fn_009c37d5(c); return true;
    case 0x9c37e0: fn_009c37e0(c); return true;
    case 0x9c37e5: fn_009c37e5(c); return true;
    case 0x9c37f0: fn_009c37f0(c); return true;
    case 0x9c37f5: fn_009c37f5(c); return true;
    case 0x9c3800: fn_009c3800(c); return true;
    case 0x9c3805: fn_009c3805(c); return true;
    case 0x9c3810: fn_009c3810(c); return true;
    case 0x9c3815: fn_009c3815(c); return true;
    case 0x9c3820: fn_009c3820(c); return true;
    case 0x9c3830: fn_009c3830(c); return true;
    case 0x9c3835: fn_009c3835(c); return true;
    case 0x9c3840: fn_009c3840(c); return true;
    case 0x9c3845: fn_009c3845(c); return true;
    case 0x9c3850: fn_009c3850(c); return true;
    case 0x9c3855: fn_009c3855(c); return true;
    case 0x9c3860: fn_009c3860(c); return true;
    case 0x9c3865: fn_009c3865(c); return true;
    case 0x9c3870: fn_009c3870(c); return true;
    case 0x9c3875: fn_009c3875(c); return true;
    case 0x9c3880: fn_009c3880(c); return true;
    case 0x9c3885: fn_009c3885(c); return true;
    case 0x9c3890: fn_009c3890(c); return true;
    case 0x9c3895: fn_009c3895(c); return true;
    case 0x9c38a0: fn_009c38a0(c); return true;
    case 0x9c38a5: fn_009c38a5(c); return true;
    case 0x9c38b0: fn_009c38b0(c); return true;
    case 0x9c38b5: fn_009c38b5(c); return true;
    case 0x9c38c0: fn_009c38c0(c); return true;
    case 0x9c38c5: fn_009c38c5(c); return true;
    case 0x9c38d0: fn_009c38d0(c); return true;
    case 0x9c38d5: fn_009c38d5(c); return true;
    case 0x9c38e0: fn_009c38e0(c); return true;
    case 0x9c38e5: fn_009c38e5(c); return true;
    case 0x9c38f0: fn_009c38f0(c); return true;
    case 0x9c38f5: fn_009c38f5(c); return true;
    case 0x9c3900: fn_009c3900(c); return true;
    case 0x9c3905: fn_009c3905(c); return true;
    case 0x9c3910: fn_009c3910(c); return true;
    case 0x9c3915: fn_009c3915(c); return true;
    case 0x9c3920: fn_009c3920(c); return true;
    case 0x9c3925: fn_009c3925(c); return true;
    case 0x9c3930: fn_009c3930(c); return true;
    case 0x9c3935: fn_009c3935(c); return true;
    case 0x9c3940: fn_009c3940(c); return true;
    case 0x9c3945: fn_009c3945(c); return true;
    case 0x9c3950: fn_009c3950(c); return true;
    case 0x9c3955: fn_009c3955(c); return true;
    case 0x9c3960: fn_009c3960(c); return true;
    case 0x9c3965: fn_009c3965(c); return true;
    case 0x9c3970: fn_009c3970(c); return true;
    case 0x9c3975: fn_009c3975(c); return true;
    case 0x9c3980: fn_009c3980(c); return true;
    case 0x9c3990: fn_009c3990(c); return true;
    case 0x9c399f: fn_009c399f(c); return true;
    case 0x9c39b0: fn_009c39b0(c); return true;
    case 0x9c39b5: fn_009c39b5(c); return true;
    case 0x9c39c0: fn_009c39c0(c); return true;
    case 0x9c39c5: fn_009c39c5(c); return true;
    case 0x9c39d0: fn_009c39d0(c); return true;
    case 0x9c39d5: fn_009c39d5(c); return true;
    case 0x9c39e0: fn_009c39e0(c); return true;
    case 0x9c39e5: fn_009c39e5(c); return true;
    case 0x9c39f0: fn_009c39f0(c); return true;
    case 0x9c39f5: fn_009c39f5(c); return true;
    case 0x9c3a00: fn_009c3a00(c); return true;
    case 0x9c3a05: fn_009c3a05(c); return true;
    case 0x9c3a10: fn_009c3a10(c); return true;
    case 0x9c3a15: fn_009c3a15(c); return true;
    case 0x9c3a20: fn_009c3a20(c); return true;
    case 0x9c3a25: fn_009c3a25(c); return true;
    case 0x9c3a30: fn_009c3a30(c); return true;
    case 0x9c3a35: fn_009c3a35(c); return true;
    case 0x9c3a40: fn_009c3a40(c); return true;
    case 0x9c3a45: fn_009c3a45(c); return true;
    case 0x9c3a50: fn_009c3a50(c); return true;
    case 0x9c3a55: fn_009c3a55(c); return true;
    case 0x9c3a60: fn_009c3a60(c); return true;
    case 0x9c3a65: fn_009c3a65(c); return true;
    case 0x9c3a70: fn_009c3a70(c); return true;
    case 0x9c3a75: fn_009c3a75(c); return true;
    case 0x9c3a80: fn_009c3a80(c); return true;
    case 0x9c3a85: fn_009c3a85(c); return true;
    case 0x9c3a90: fn_009c3a90(c); return true;
    case 0x9c3a95: fn_009c3a95(c); return true;
    case 0x9c3aa0: fn_009c3aa0(c); return true;
    case 0x9c3aa5: fn_009c3aa5(c); return true;
    case 0x9c3ab0: fn_009c3ab0(c); return true;
    case 0x9c3ab5: fn_009c3ab5(c); return true;
    case 0x9c3ac0: fn_009c3ac0(c); return true;
    case 0x9c3ac5: fn_009c3ac5(c); return true;
    case 0x9c3ad0: fn_009c3ad0(c); return true;
    case 0x9c3ad5: fn_009c3ad5(c); return true;
    case 0x9c3ae0: fn_009c3ae0(c); return true;
    case 0x9c3ae5: fn_009c3ae5(c); return true;
    case 0x9c3af0: fn_009c3af0(c); return true;
    case 0x9c3af5: fn_009c3af5(c); return true;
    case 0x9c3b00: fn_009c3b00(c); return true;
    case 0x9c3b10: fn_009c3b10(c); return true;
    case 0x9c3b1f: fn_009c3b1f(c); return true;
    case 0x9c3b30: fn_009c3b30(c); return true;
    case 0x9c3b35: fn_009c3b35(c); return true;
    case 0x9c3b40: fn_009c3b40(c); return true;
    case 0x9c3b45: fn_009c3b45(c); return true;
    case 0x9c3b50: fn_009c3b50(c); return true;
    case 0x9c3b55: fn_009c3b55(c); return true;
    case 0x9c3b60: fn_009c3b60(c); return true;
    case 0x9c3b65: fn_009c3b65(c); return true;
    case 0x9c3b70: fn_009c3b70(c); return true;
    case 0x9c3b75: fn_009c3b75(c); return true;
    case 0x9c3b80: fn_009c3b80(c); return true;
    case 0x9c3b85: fn_009c3b85(c); return true;
    case 0x9c3b90: fn_009c3b90(c); return true;
    case 0x9c3b95: fn_009c3b95(c); return true;
    case 0x9c3ba0: fn_009c3ba0(c); return true;
    case 0x9c3ba5: fn_009c3ba5(c); return true;
    case 0x9c3bb0: fn_009c3bb0(c); return true;
    case 0x9c3bb5: fn_009c3bb5(c); return true;
    case 0x9c3bc0: fn_009c3bc0(c); return true;
    case 0x9c3bc5: fn_009c3bc5(c); return true;
    case 0x9c3bd0: fn_009c3bd0(c); return true;
    case 0x9c3bd5: fn_009c3bd5(c); return true;
    case 0x9c3be0: fn_009c3be0(c); return true;
    case 0x9c3be5: fn_009c3be5(c); return true;
    case 0x9c3bf0: fn_009c3bf0(c); return true;
    case 0x9c3bf5: fn_009c3bf5(c); return true;
    case 0x9c3c00: fn_009c3c00(c); return true;
    case 0x9c3c05: fn_009c3c05(c); return true;
    case 0x9c3c10: fn_009c3c10(c); return true;
    case 0x9c3c15: fn_009c3c15(c); return true;
    case 0x9c3c20: fn_009c3c20(c); return true;
    case 0x9c3c25: fn_009c3c25(c); return true;
    case 0x9c3c30: fn_009c3c30(c); return true;
    case 0x9c3c35: fn_009c3c35(c); return true;
    case 0x9c3c40: fn_009c3c40(c); return true;
    case 0x9c3c45: fn_009c3c45(c); return true;
    case 0x9c3c50: fn_009c3c50(c); return true;
    case 0x9c3c55: fn_009c3c55(c); return true;
    case 0x9c3c60: fn_009c3c60(c); return true;
    case 0x9c3c65: fn_009c3c65(c); return true;
    case 0x9c3c70: fn_009c3c70(c); return true;
    case 0x9c3c75: fn_009c3c75(c); return true;
    case 0x9c3c80: fn_009c3c80(c); return true;
    case 0x9c3c90: fn_009c3c90(c); return true;
    case 0x9c3c9f: fn_009c3c9f(c); return true;
    case 0x9c3cb0: fn_009c3cb0(c); return true;
    case 0x9c3cb5: fn_009c3cb5(c); return true;
    case 0x9c3cc0: fn_009c3cc0(c); return true;
    case 0x9c3cc5: fn_009c3cc5(c); return true;
    case 0x9c3cd0: fn_009c3cd0(c); return true;
    case 0x9c3cd5: fn_009c3cd5(c); return true;
    case 0x9c3ce0: fn_009c3ce0(c); return true;
    case 0x9c3ce5: fn_009c3ce5(c); return true;
    case 0x9c3cf0: fn_009c3cf0(c); return true;
    case 0x9c3cf5: fn_009c3cf5(c); return true;
    case 0x9c3d00: fn_009c3d00(c); return true;
    case 0x9c3d05: fn_009c3d05(c); return true;
    case 0x9c3d10: fn_009c3d10(c); return true;
    case 0x9c3d15: fn_009c3d15(c); return true;
    case 0x9c3d20: fn_009c3d20(c); return true;
    case 0x9c3d25: fn_009c3d25(c); return true;
    case 0x9c3d30: fn_009c3d30(c); return true;
    case 0x9c3d35: fn_009c3d35(c); return true;
    case 0x9c3d40: fn_009c3d40(c); return true;
    case 0x9c3d45: fn_009c3d45(c); return true;
    case 0x9c3d50: fn_009c3d50(c); return true;
    case 0x9c3d55: fn_009c3d55(c); return true;
    case 0x9c3d60: fn_009c3d60(c); return true;
    case 0x9c3d65: fn_009c3d65(c); return true;
    case 0x9c3d70: fn_009c3d70(c); return true;
    case 0x9c3d75: fn_009c3d75(c); return true;
    case 0x9c3d80: fn_009c3d80(c); return true;
    case 0x9c3d85: fn_009c3d85(c); return true;
    case 0x9c3d90: fn_009c3d90(c); return true;
    case 0x9c3d95: fn_009c3d95(c); return true;
    case 0x9c3da0: fn_009c3da0(c); return true;
    case 0x9c3da5: fn_009c3da5(c); return true;
    case 0x9c3db0: fn_009c3db0(c); return true;
    case 0x9c3db5: fn_009c3db5(c); return true;
    case 0x9c3dc0: fn_009c3dc0(c); return true;
    case 0x9c3dc5: fn_009c3dc5(c); return true;
    case 0x9c3dd0: fn_009c3dd0(c); return true;
    case 0x9c3dd5: fn_009c3dd5(c); return true;
    case 0x9c3de0: fn_009c3de0(c); return true;
    case 0x9c3de5: fn_009c3de5(c); return true;
    case 0x9c3df0: fn_009c3df0(c); return true;
    case 0x9c3df5: fn_009c3df5(c); return true;
    case 0x9c3e00: fn_009c3e00(c); return true;
    case 0x9c3e10: fn_009c3e10(c); return true;
    case 0x9c3e1f: fn_009c3e1f(c); return true;
    case 0x9c3e30: fn_009c3e30(c); return true;
    case 0x9c3e35: fn_009c3e35(c); return true;
    case 0x9c3e40: fn_009c3e40(c); return true;
    case 0x9c3e45: fn_009c3e45(c); return true;
    case 0x9c3e50: fn_009c3e50(c); return true;
    case 0x9c3e55: fn_009c3e55(c); return true;
    case 0x9c3e60: fn_009c3e60(c); return true;
    case 0x9c3e65: fn_009c3e65(c); return true;
    case 0x9c3e70: fn_009c3e70(c); return true;
    case 0x9c3e75: fn_009c3e75(c); return true;
    case 0x9c3e80: fn_009c3e80(c); return true;
    case 0x9c3e85: fn_009c3e85(c); return true;
    case 0x9c3e90: fn_009c3e90(c); return true;
    case 0x9c3e95: fn_009c3e95(c); return true;
    case 0x9c3ea0: fn_009c3ea0(c); return true;
    case 0x9c3ea5: fn_009c3ea5(c); return true;
    case 0x9c3eb0: fn_009c3eb0(c); return true;
    case 0x9c3eb5: fn_009c3eb5(c); return true;
    case 0x9c3ec0: fn_009c3ec0(c); return true;
    case 0x9c3ec5: fn_009c3ec5(c); return true;
    case 0x9c3ed0: fn_009c3ed0(c); return true;
    case 0x9c3ed5: fn_009c3ed5(c); return true;
    case 0x9c3ee0: fn_009c3ee0(c); return true;
    case 0x9c3ee5: fn_009c3ee5(c); return true;
    case 0x9c3ef0: fn_009c3ef0(c); return true;
    case 0x9c3ef5: fn_009c3ef5(c); return true;
    case 0x9c3f00: fn_009c3f00(c); return true;
    case 0x9c3f05: fn_009c3f05(c); return true;
    case 0x9c3f10: fn_009c3f10(c); return true;
    case 0x9c3f15: fn_009c3f15(c); return true;
    case 0x9c3f20: fn_009c3f20(c); return true;
    case 0x9c3f25: fn_009c3f25(c); return true;
    case 0x9c3f30: fn_009c3f30(c); return true;
    case 0x9c3f35: fn_009c3f35(c); return true;
    case 0x9c3f40: fn_009c3f40(c); return true;
    case 0x9c3f45: fn_009c3f45(c); return true;
    case 0x9c3f50: fn_009c3f50(c); return true;
    case 0x9c3f55: fn_009c3f55(c); return true;
    case 0x9c3f60: fn_009c3f60(c); return true;
    case 0x9c3f65: fn_009c3f65(c); return true;
    case 0x9c3f70: fn_009c3f70(c); return true;
    case 0x9c3f75: fn_009c3f75(c); return true;
    case 0x9c3f80: fn_009c3f80(c); return true;
    case 0x9c3f90: fn_009c3f90(c); return true;
    case 0x9c3f9f: fn_009c3f9f(c); return true;
    case 0x9c3fb0: fn_009c3fb0(c); return true;
    case 0x9c3fb5: fn_009c3fb5(c); return true;
    case 0x9c3fc0: fn_009c3fc0(c); return true;
    case 0x9c3fc5: fn_009c3fc5(c); return true;
    case 0x9c3fd0: fn_009c3fd0(c); return true;
    case 0x9c3fd5: fn_009c3fd5(c); return true;
    case 0x9c3fe0: fn_009c3fe0(c); return true;
    case 0x9c3fe5: fn_009c3fe5(c); return true;
    case 0x9c3ff0: fn_009c3ff0(c); return true;
    case 0x9c3ff5: fn_009c3ff5(c); return true;
    case 0x9c4000: fn_009c4000(c); return true;
    case 0x9c4005: fn_009c4005(c); return true;
    case 0x9c4010: fn_009c4010(c); return true;
    case 0x9c4015: fn_009c4015(c); return true;
    case 0x9c4020: fn_009c4020(c); return true;
    case 0x9c4025: fn_009c4025(c); return true;
    case 0x9c4030: fn_009c4030(c); return true;
    case 0x9c4035: fn_009c4035(c); return true;
    case 0x9c4040: fn_009c4040(c); return true;
    case 0x9c4045: fn_009c4045(c); return true;
    case 0x9c4050: fn_009c4050(c); return true;
    case 0x9c4055: fn_009c4055(c); return true;
    case 0x9c4060: fn_009c4060(c); return true;
    case 0x9c4065: fn_009c4065(c); return true;
    case 0x9c4070: fn_009c4070(c); return true;
    case 0x9c4075: fn_009c4075(c); return true;
    case 0x9c4080: fn_009c4080(c); return true;
    case 0x9c4085: fn_009c4085(c); return true;
    case 0x9c4090: fn_009c4090(c); return true;
    case 0x9c4095: fn_009c4095(c); return true;
    case 0x9c40a0: fn_009c40a0(c); return true;
    case 0x9c40a5: fn_009c40a5(c); return true;
    case 0x9c40b0: fn_009c40b0(c); return true;
    case 0x9c40b5: fn_009c40b5(c); return true;
    case 0x9c40c0: fn_009c40c0(c); return true;
    case 0x9c40c5: fn_009c40c5(c); return true;
    case 0x9c40d0: fn_009c40d0(c); return true;
    case 0x9c40d5: fn_009c40d5(c); return true;
    case 0x9c40e0: fn_009c40e0(c); return true;
    case 0x9c40e5: fn_009c40e5(c); return true;
    case 0x9c40f0: fn_009c40f0(c); return true;
    case 0x9c40f5: fn_009c40f5(c); return true;
    case 0x9c4100: fn_009c4100(c); return true;
    case 0x9c4110: fn_009c4110(c); return true;
    case 0x9c411f: fn_009c411f(c); return true;
    case 0x9c4130: fn_009c4130(c); return true;
    case 0x9c4135: fn_009c4135(c); return true;
    case 0x9c4140: fn_009c4140(c); return true;
    case 0x9c4145: fn_009c4145(c); return true;
    case 0x9c4150: fn_009c4150(c); return true;
    case 0x9c4155: fn_009c4155(c); return true;
    case 0x9c4160: fn_009c4160(c); return true;
    case 0x9c4165: fn_009c4165(c); return true;
    case 0x9c4170: fn_009c4170(c); return true;
    case 0x9c4175: fn_009c4175(c); return true;
    case 0x9c4180: fn_009c4180(c); return true;
    case 0x9c4185: fn_009c4185(c); return true;
    case 0x9c4190: fn_009c4190(c); return true;
    case 0x9c4195: fn_009c4195(c); return true;
    case 0x9c41a0: fn_009c41a0(c); return true;
    case 0x9c41a5: fn_009c41a5(c); return true;
    case 0x9c41b0: fn_009c41b0(c); return true;
    case 0x9c41b5: fn_009c41b5(c); return true;
    case 0x9c41c0: fn_009c41c0(c); return true;
    case 0x9c41c5: fn_009c41c5(c); return true;
    case 0x9c41d0: fn_009c41d0(c); return true;
    case 0x9c41d5: fn_009c41d5(c); return true;
    case 0x9c41e0: fn_009c41e0(c); return true;
    case 0x9c41e5: fn_009c41e5(c); return true;
    case 0x9c41f0: fn_009c41f0(c); return true;
    case 0x9c41f5: fn_009c41f5(c); return true;
    case 0x9c4200: fn_009c4200(c); return true;
    case 0x9c4205: fn_009c4205(c); return true;
    case 0x9c4210: fn_009c4210(c); return true;
    case 0x9c4215: fn_009c4215(c); return true;
    case 0x9c4220: fn_009c4220(c); return true;
    case 0x9c4225: fn_009c4225(c); return true;
    case 0x9c4230: fn_009c4230(c); return true;
    case 0x9c4235: fn_009c4235(c); return true;
    case 0x9c4240: fn_009c4240(c); return true;
    case 0x9c4245: fn_009c4245(c); return true;
    case 0x9c4250: fn_009c4250(c); return true;
    case 0x9c4255: fn_009c4255(c); return true;
    case 0x9c4260: fn_009c4260(c); return true;
    case 0x9c4265: fn_009c4265(c); return true;
    case 0x9c4270: fn_009c4270(c); return true;
    case 0x9c4275: fn_009c4275(c); return true;
    case 0x9c4280: fn_009c4280(c); return true;
    case 0x9c4290: fn_009c4290(c); return true;
    case 0x9c429f: fn_009c429f(c); return true;
    case 0x9c42b0: fn_009c42b0(c); return true;
    case 0x9c42b5: fn_009c42b5(c); return true;
    case 0x9c42c0: fn_009c42c0(c); return true;
    case 0x9c42c5: fn_009c42c5(c); return true;
    case 0x9c42d0: fn_009c42d0(c); return true;
    case 0x9c42d5: fn_009c42d5(c); return true;
    case 0x9c42e0: fn_009c42e0(c); return true;
    case 0x9c42e5: fn_009c42e5(c); return true;
    case 0x9c42f0: fn_009c42f0(c); return true;
    case 0x9c42f5: fn_009c42f5(c); return true;
    case 0x9c4300: fn_009c4300(c); return true;
    case 0x9c4305: fn_009c4305(c); return true;
    case 0x9c4310: fn_009c4310(c); return true;
    case 0x9c4315: fn_009c4315(c); return true;
    case 0x9c4320: fn_009c4320(c); return true;
    case 0x9c4325: fn_009c4325(c); return true;
    case 0x9c4330: fn_009c4330(c); return true;
    default: return false;
    }
}
