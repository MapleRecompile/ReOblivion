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
__attribute__((noinline)) void fn_009d8f55(X86 *RECOMP_CTX c) {
    wr32(0xb4d49cu, (uint32_t)(c->r[0]));  /* 009d8f55 MOV dword ptr [0xb4d49c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d8f5a RET */
}
__attribute__((noinline)) void fn_009d8f60(X86 *RECOMP_CTX c) {
    {   /* 009d8f60 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d8f65u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9d8f60u; recomp_jump(c, 0x9d8f65u); return;
}
__attribute__((noinline)) void fn_009d8f65(X86 *RECOMP_CTX c) {
    wr32(0xb4d458u, (uint32_t)(c->r[0]));  /* 009d8f65 MOV dword ptr [0xb4d458],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d8f6a RET */
}
__attribute__((noinline)) void fn_009d8f70(X86 *RECOMP_CTX c) {
    {   /* 009d8f70 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d8f75u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9d8f70u; recomp_jump(c, 0x9d8f75u); return;
}
__attribute__((noinline)) void fn_009d8f75(X86 *RECOMP_CTX c) {
    wr32(0xb4d460u, (uint32_t)(c->r[0]));  /* 009d8f75 MOV dword ptr [0xb4d460],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d8f7a RET */
}
__attribute__((noinline)) void fn_009d8f80(X86 *RECOMP_CTX c) {
    {   /* 009d8f80 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d8f85u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9d8f80u; recomp_jump(c, 0x9d8f85u); return;
}
__attribute__((noinline)) void fn_009d8f85(X86 *RECOMP_CTX c) {
    wr32(0xb4d4a0u, (uint32_t)(c->r[0]));  /* 009d8f85 MOV dword ptr [0xb4d4a0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d8f8a RET */
}
__attribute__((noinline)) void fn_009d8f90(X86 *RECOMP_CTX c) {
    {   /* 009d8f90 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d8f95u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9d8f90u; recomp_jump(c, 0x9d8f95u); return;
}
__attribute__((noinline)) void fn_009d8f95(X86 *RECOMP_CTX c) {
    wr32(0xb4d488u, (uint32_t)(c->r[0]));  /* 009d8f95 MOV dword ptr [0xb4d488],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d8f9a RET */
}
__attribute__((noinline)) void fn_009d8fa0(X86 *RECOMP_CTX c) {
    {   /* 009d8fa0 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d8fa5u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9d8fa0u; recomp_jump(c, 0x9d8fa5u); return;
}
__attribute__((noinline)) void fn_009d8fa5(X86 *RECOMP_CTX c) {
    wr32(0xb4d45cu, (uint32_t)(c->r[0]));  /* 009d8fa5 MOV dword ptr [0xb4d45c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d8faa RET */
}
__attribute__((noinline)) void fn_009d8fb0(X86 *RECOMP_CTX c) {
    {   /* 009d8fb0 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d8fb5u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9d8fb0u; recomp_jump(c, 0x9d8fb5u); return;
}
__attribute__((noinline)) void fn_009d8fb5(X86 *RECOMP_CTX c) {
    wr32(0xb4d498u, (uint32_t)(c->r[0]));  /* 009d8fb5 MOV dword ptr [0xb4d498],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d8fba RET */
}
__attribute__((noinline)) void fn_009d8fc0(X86 *RECOMP_CTX c) {
    {   /* 009d8fc0 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d8fc5u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9d8fc0u; recomp_jump(c, 0x9d8fc5u); return;
}
__attribute__((noinline)) void fn_009d8fc5(X86 *RECOMP_CTX c) {
    wr32(0xb4d454u, (uint32_t)(c->r[0]));  /* 009d8fc5 MOV dword ptr [0xb4d454],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d8fca RET */
}
__attribute__((noinline)) void fn_009d8fd0(X86 *RECOMP_CTX c) {
    {   /* 009d8fd0 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d8fd5u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9d8fd0u; recomp_jump(c, 0x9d8fd5u); return;
}
__attribute__((noinline)) void fn_009d8fd5(X86 *RECOMP_CTX c) {
    wr32(0xb4d470u, (uint32_t)(c->r[0]));  /* 009d8fd5 MOV dword ptr [0xb4d470],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d8fda RET */
}
__attribute__((noinline)) void fn_009d8fe0(X86 *RECOMP_CTX c) {
    {   /* 009d8fe0 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d8fe5u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9d8fe0u; recomp_jump(c, 0x9d8fe5u); return;
}
__attribute__((noinline)) void fn_009d8fe5(X86 *RECOMP_CTX c) {
    wr32(0xb4d480u, (uint32_t)(c->r[0]));  /* 009d8fe5 MOV dword ptr [0xb4d480],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d8fea RET */
}
__attribute__((noinline)) void fn_009d8ff0(X86 *RECOMP_CTX c) {
    {   /* 009d8ff0 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d8ff5u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9d8ff0u; recomp_jump(c, 0x9d8ff5u); return;
}
__attribute__((noinline)) void fn_009d8ff5(X86 *RECOMP_CTX c) {
    wr32(0xb4d47cu, (uint32_t)(c->r[0]));  /* 009d8ff5 MOV dword ptr [0xb4d47c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d8ffa RET */
}
__attribute__((noinline)) void fn_009d9000(X86 *RECOMP_CTX c) {
    {   /* 009d9000 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d9005u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9d9000u; recomp_jump(c, 0x9d9005u); return;
}
__attribute__((noinline)) void fn_009d9005(X86 *RECOMP_CTX c) {
    wr32(0xb4d484u, (uint32_t)(c->r[0]));  /* 009d9005 MOV dword ptr [0xb4d484],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d900a RET */
}
__attribute__((noinline)) void fn_009d9010(X86 *RECOMP_CTX c) {
    {   /* 009d9010 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d9015u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9d9010u; recomp_jump(c, 0x9d9015u); return;
}
__attribute__((noinline)) void fn_009d9015(X86 *RECOMP_CTX c) {
    wr32(0xb4d478u, (uint32_t)(c->r[0]));  /* 009d9015 MOV dword ptr [0xb4d478],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d901a RET */
}
__attribute__((noinline)) void fn_009d9020(X86 *RECOMP_CTX c) {
    {   /* 009d9020 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d9025u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9d9020u; recomp_jump(c, 0x9d9025u); return;
}
__attribute__((noinline)) void fn_009d9025(X86 *RECOMP_CTX c) {
    wr32(0xb4d464u, (uint32_t)(c->r[0]));  /* 009d9025 MOV dword ptr [0xb4d464],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d902a RET */
}
__attribute__((noinline)) void fn_009d9030(X86 *RECOMP_CTX c) {
    {   /* 009d9030 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d9035u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9d9030u; recomp_jump(c, 0x9d9035u); return;
}
__attribute__((noinline)) void fn_009d9035(X86 *RECOMP_CTX c) {
    wr32(0xb4d48cu, (uint32_t)(c->r[0]));  /* 009d9035 MOV dword ptr [0xb4d48c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d903a RET */
}
__attribute__((noinline)) void fn_009d9040(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb4d494u;  /* 009d9040 MOV ECX,0xb4d494 */
    c->eip = 0x9d9045u; recomp_jump(c, 0x6f0c20u); return;  /* 009d9045 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009d9050(X86 *RECOMP_CTX c) {
    {   /* 009d9050 PUSH 0xb49324 */
        uint32_t v_ = 0xb49324u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d9055 PUSH 0xa44120 */
        uint32_t v_ = 0xa44120u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4d4b0u;  /* 009d905a MOV ECX,0xb4d4b0 */
    {   /* 009d905f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d9064u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9d905fu; recomp_jump(c, 0x9d9064u); return;
}
__attribute__((noinline)) void fn_009d9064(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d9064 RET */
}
__attribute__((noinline)) void fn_009d9070(X86 *RECOMP_CTX c) {
    {   /* 009d9070 PUSH 0xb48dac */
        uint32_t v_ = 0xb48dacu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d9075 PUSH 0xa44138 */
        uint32_t v_ = 0xa44138u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4d4b8u;  /* 009d907a MOV ECX,0xb4d4b8 */
    {   /* 009d907f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d9084u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9d907fu; recomp_jump(c, 0x9d9084u); return;
}
__attribute__((noinline)) void fn_009d9084(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d9084 RET */
}
__attribute__((noinline)) void fn_009d9090(X86 *RECOMP_CTX c) {
    {   /* 009d9090 PUSH 0xae7d38 */
        uint32_t v_ = 0xae7d38u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d9095 PUSH 0xa44110 */
        uint32_t v_ = 0xa44110u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4d4c0u;  /* 009d909a MOV ECX,0xb4d4c0 */
    {   /* 009d909f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d90a4u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9d909fu; recomp_jump(c, 0x9d90a4u); return;
}
__attribute__((noinline)) void fn_009d90a4(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d90a4 RET */
}
__attribute__((noinline)) void fn_009d90b0(X86 *RECOMP_CTX c) {
    {   /* 009d90b0 PUSH 0xb48538 */
        uint32_t v_ = 0xb48538u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d90b5 PUSH 0xa4414c */
        uint32_t v_ = 0xa4414cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4d4a8u;  /* 009d90ba MOV ECX,0xb4d4a8 */
    {   /* 009d90bf CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d90c4u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9d90bfu; recomp_jump(c, 0x9d90c4u); return;
}
__attribute__((noinline)) void fn_009d90c4(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d90c4 RET */
}
__attribute__((noinline)) void fn_009d90d0(X86 *RECOMP_CTX c) {
    {   /* 009d90d0 PUSH 0xb49394 */
        uint32_t v_ = 0xb49394u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d90d5 PUSH 0xa44178 */
        uint32_t v_ = 0xa44178u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4d4d8u;  /* 009d90da MOV ECX,0xb4d4d8 */
    {   /* 009d90df CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d90e4u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9d90dfu; recomp_jump(c, 0x9d90e4u); return;
}
__attribute__((noinline)) void fn_009d90e4(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d90e4 RET */
}
__attribute__((noinline)) void fn_009d90f0(X86 *RECOMP_CTX c) {
    {   /* 009d90f0 PUSH 0xb48ed0 */
        uint32_t v_ = 0xb48ed0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d90f5 PUSH 0xa4418c */
        uint32_t v_ = 0xa4418cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4d4e0u;  /* 009d90fa MOV ECX,0xb4d4e0 */
    {   /* 009d90ff CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d9104u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9d90ffu; recomp_jump(c, 0x9d9104u); return;
}
__attribute__((noinline)) void fn_009d9104(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d9104 RET */
}
__attribute__((noinline)) void fn_009d9110(X86 *RECOMP_CTX c) {
    {   /* 009d9110 PUSH 0xb48388 */
        uint32_t v_ = 0xb48388u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d9115 PUSH 0xa441a4 */
        uint32_t v_ = 0xa441a4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4d4e8u;  /* 009d911a MOV ECX,0xb4d4e8 */
    {   /* 009d911f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d9124u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9d911fu; recomp_jump(c, 0x9d9124u); return;
}
__attribute__((noinline)) void fn_009d9124(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d9124 RET */
}
__attribute__((noinline)) void fn_009d9130(X86 *RECOMP_CTX c) {
    {   /* 009d9130 PUSH 0xb49394 */
        uint32_t v_ = 0xb49394u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d9135 PUSH 0xa441b4 */
        uint32_t v_ = 0xa441b4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4d4f0u;  /* 009d913a MOV ECX,0xb4d4f0 */
    {   /* 009d913f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d9144u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9d913fu; recomp_jump(c, 0x9d9144u); return;
}
__attribute__((noinline)) void fn_009d9144(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d9144 RET */
}
__attribute__((noinline)) void fn_009d9150(X86 *RECOMP_CTX c) {
    {   /* 009d9150 PUSH 0xb49394 */
        uint32_t v_ = 0xb49394u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d9155 PUSH 0xa441cc */
        uint32_t v_ = 0xa441ccu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4d4f8u;  /* 009d915a MOV ECX,0xb4d4f8 */
    {   /* 009d915f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d9164u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9d915fu; recomp_jump(c, 0x9d9164u); return;
}
__attribute__((noinline)) void fn_009d9164(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d9164 RET */
}
__attribute__((noinline)) void fn_009d9170(X86 *RECOMP_CTX c) {
    {   /* 009d9170 PUSH 0xb49458 */
        uint32_t v_ = 0xb49458u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d9175 PUSH 0xa441e0 */
        uint32_t v_ = 0xa441e0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4d500u;  /* 009d917a MOV ECX,0xb4d500 */
    {   /* 009d917f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d9184u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9d917fu; recomp_jump(c, 0x9d9184u); return;
}
__attribute__((noinline)) void fn_009d9184(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d9184 RET */
}
__attribute__((noinline)) void fn_009d9190(X86 *RECOMP_CTX c) {
    {   /* 009d9190 PUSH 0xae7d2c */
        uint32_t v_ = 0xae7d2cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d9195 PUSH 0xa441ec */
        uint32_t v_ = 0xa441ecu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4d508u;  /* 009d919a MOV ECX,0xb4d508 */
    {   /* 009d919f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d91a4u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9d919fu; recomp_jump(c, 0x9d91a4u); return;
}
__attribute__((noinline)) void fn_009d91a4(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d91a4 RET */
}
__attribute__((noinline)) void fn_009d91b0(X86 *RECOMP_CTX c) {
    {   /* 009d91b0 PUSH 0x9e9450 */
        uint32_t v_ = 0x9e9450u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d91b5 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9d91bau);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9d91b5u; recomp_jump(c, 0x9d91bau); return;
}
__attribute__((noinline)) void fn_009d91ba(X86 *RECOMP_CTX c) {
    {   /* 009d91ba POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d91bb RET */
}
__attribute__((noinline)) void fn_009d91c0(X86 *RECOMP_CTX c) {
    {   /* 009d91c0 PUSH 0xb48418 */
        uint32_t v_ = 0xb48418u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d91c5 PUSH 0xa44200 */
        uint32_t v_ = 0xa44200u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4d514u;  /* 009d91ca MOV ECX,0xb4d514 */
    {   /* 009d91cf CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d91d4u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9d91cfu; recomp_jump(c, 0x9d91d4u); return;
}
__attribute__((noinline)) void fn_009d91d4(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d91d4 RET */
}
__attribute__((noinline)) void fn_009d91e0(X86 *RECOMP_CTX c) {
    {   /* 009d91e0 PUSH 0xae7d38 */
        uint32_t v_ = 0xae7d38u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d91e5 PUSH 0xa44224 */
        uint32_t v_ = 0xa44224u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4d51cu;  /* 009d91ea MOV ECX,0xb4d51c */
    {   /* 009d91ef CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d91f4u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9d91efu; recomp_jump(c, 0x9d91f4u); return;
}
__attribute__((noinline)) void fn_009d91f4(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d91f4 RET */
}
__attribute__((noinline)) void fn_009d9200(X86 *RECOMP_CTX c) {
    {   /* 009d9200 PUSH 0xb4bd00 */
        uint32_t v_ = 0xb4bd00u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d9205 PUSH 0xa44234 */
        uint32_t v_ = 0xa44234u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4d524u;  /* 009d920a MOV ECX,0xb4d524 */
    {   /* 009d920f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d9214u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9d920fu; recomp_jump(c, 0x9d9214u); return;
}
__attribute__((noinline)) void fn_009d9214(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d9214 RET */
}
__attribute__((noinline)) void fn_009d9220(X86 *RECOMP_CTX c) {
    {   /* 009d9220 PUSH 0xb4d1e4 */
        uint32_t v_ = 0xb4d1e4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d9225 PUSH 0xa4429c */
        uint32_t v_ = 0xa4429cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4d52cu;  /* 009d922a MOV ECX,0xb4d52c */
    {   /* 009d922f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d9234u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9d922fu; recomp_jump(c, 0x9d9234u); return;
}
__attribute__((noinline)) void fn_009d9234(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d9234 RET */
}
__attribute__((noinline)) void fn_009d9240(X86 *RECOMP_CTX c) {
    {   /* 009d9240 PUSH 0xb49e78 */
        uint32_t v_ = 0xb49e78u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d9245 PUSH 0xa442b4 */
        uint32_t v_ = 0xa442b4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4d534u;  /* 009d924a MOV ECX,0xb4d534 */
    {   /* 009d924f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d9254u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9d924fu; recomp_jump(c, 0x9d9254u); return;
}
__attribute__((noinline)) void fn_009d9254(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d9254 RET */
}
__attribute__((noinline)) void fn_009d9260(X86 *RECOMP_CTX c) {
    {   /* 009d9260 PUSH 0xb49394 */
        uint32_t v_ = 0xb49394u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d9265 PUSH 0xa442e0 */
        uint32_t v_ = 0xa442e0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4d53cu;  /* 009d926a MOV ECX,0xb4d53c */
    {   /* 009d926f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d9274u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9d926fu; recomp_jump(c, 0x9d9274u); return;
}
__attribute__((noinline)) void fn_009d9274(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d9274 RET */
}
__attribute__((noinline)) void fn_009d9280(X86 *RECOMP_CTX c) {
    {   /* 009d9280 PUSH 0xae7d2c */
        uint32_t v_ = 0xae7d2cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d9285 PUSH 0xa44308 */
        uint32_t v_ = 0xa44308u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4d544u;  /* 009d928a MOV ECX,0xb4d544 */
    {   /* 009d928f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d9294u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9d928fu; recomp_jump(c, 0x9d9294u); return;
}
__attribute__((noinline)) void fn_009d9294(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d9294 RET */
}
__attribute__((noinline)) void fn_009d92a0(X86 *RECOMP_CTX c) {
    {   /* 009d92a0 PUSH 0x9e9480 */
        uint32_t v_ = 0x9e9480u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d92a5 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9d92aau);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9d92a5u; recomp_jump(c, 0x9d92aau); return;
}
__attribute__((noinline)) void fn_009d92aa(X86 *RECOMP_CTX c) {
    {   /* 009d92aa POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d92ab RET */
}
__attribute__((noinline)) void fn_009d92b0(X86 *RECOMP_CTX c) {
    {   /* 009d92b0 PUSH 0xae7d2c */
        uint32_t v_ = 0xae7d2cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d92b5 PUSH 0xa4432c */
        uint32_t v_ = 0xa4432cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4d550u;  /* 009d92ba MOV ECX,0xb4d550 */
    {   /* 009d92bf CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d92c4u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9d92bfu; recomp_jump(c, 0x9d92c4u); return;
}
__attribute__((noinline)) void fn_009d92c4(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d92c4 RET */
}
__attribute__((noinline)) void fn_009d92d0(X86 *RECOMP_CTX c) {
    {   /* 009d92d0 PUSH 0x9e94b0 */
        uint32_t v_ = 0x9e94b0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d92d5 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9d92dau);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9d92d5u; recomp_jump(c, 0x9d92dau); return;
}
__attribute__((noinline)) void fn_009d92da(X86 *RECOMP_CTX c) {
    {   /* 009d92da POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d92db RET */
}
__attribute__((noinline)) void fn_009d92e0(X86 *RECOMP_CTX c) {
    {   /* 009d92e0 PUSH 0xb48418 */
        uint32_t v_ = 0xb48418u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d92e5 PUSH 0xa4436c */
        uint32_t v_ = 0xa4436cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4d55cu;  /* 009d92ea MOV ECX,0xb4d55c */
    {   /* 009d92ef CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d92f4u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9d92efu; recomp_jump(c, 0x9d92f4u); return;
}
__attribute__((noinline)) void fn_009d92f4(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d92f4 RET */
}
__attribute__((noinline)) void fn_009d9300(X86 *RECOMP_CTX c) {
    {   /* 009d9300 PUSH 0xb49394 */
        uint32_t v_ = 0xb49394u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d9305 PUSH 0xa44378 */
        uint32_t v_ = 0xa44378u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4d564u;  /* 009d930a MOV ECX,0xb4d564 */
    {   /* 009d930f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d9314u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9d930fu; recomp_jump(c, 0x9d9314u); return;
}
__attribute__((noinline)) void fn_009d9314(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d9314 RET */
}
__attribute__((noinline)) void fn_009d9320(X86 *RECOMP_CTX c) {
    {   /* 009d9320 PUSH 0xb49304 */
        uint32_t v_ = 0xb49304u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d9325 PUSH 0xa443c0 */
        uint32_t v_ = 0xa443c0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4d56cu;  /* 009d932a MOV ECX,0xb4d56c */
    {   /* 009d932f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d9334u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9d932fu; recomp_jump(c, 0x9d9334u); return;
}
__attribute__((noinline)) void fn_009d9334(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d9334 RET */
}
__attribute__((noinline)) void fn_009d9340(X86 *RECOMP_CTX c) {
    {   /* 009d9340 CMP dword ptr [0xa4e368],0x1 */
        uint32_t ad_ = 0xa4e368u;
        uint32_t a_ = rd32(ad_), b_ = 0x1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | (((c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 009d9347 SETE AL */
    wr8(0xad1709u, (uint8_t)((uint8_t)c->r[0]));  /* 009d934a MOV byte ptr [0xad1709],AL */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d934f RET */
}
__attribute__((noinline)) void fn_009d9350(X86 *RECOMP_CTX c) {
    {   /* 009d9350 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d9352 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d9354 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d9356 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d9358 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d935a PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d935c PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d935e PUSH 0xc4 */
        uint32_t v_ = 0xc4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d9363 PUSH 0xb4d864 */
        uint32_t v_ = 0xb4d864u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d9368 PUSH 0xa3e0a4 */
        uint32_t v_ = 0xa3e0a4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4d5a0u;  /* 009d936d MOV ECX,0xb4d5a0 */
    {   /* 009d9372 CALL 0x7fefb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d9377u);
        recomp_call(c, 0x7fefb0u);
    }
    c->eip = 0x9d9372u; recomp_jump(c, 0x9d9377u); return;
}
__attribute__((noinline)) void fn_009d9377(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d9377 RET */
}
__attribute__((noinline)) void fn_009d9380(X86 *RECOMP_CTX c) {
    {   /* 009d9380 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 009d9381 MOV EBP,ESP */
    {   /* 009d9383 AND ESP,0xfffffff0 */
        uint32_t r_ = (c->r[4] & 0xfffffff0u) & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 009d9386 SUB ESP,0x90 */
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
    c->r[0] = rd32(0xad3404u);  /* 009d938c MOV EAX,dword ptr [0xad3404] */
    wr32((c->r[4] + 0x8cu), (uint32_t)(c->r[0]));  /* 009d9391 MOV dword ptr [ESP + 0x8c],EAX */
    c->r[0] = 0xa4e408u;  /* 009d9398 MOV EAX,0xa4e408 */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 009d939d MOV dword ptr [ESP + 0x10],EAX */
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 009d93a1 MOV ECX,dword ptr [ESP + 0x10] */
    wr8((c->r[4] + 0xcu), (uint8_t)((uint8_t)c->r[0]));  /* 009d93a5 MOV byte ptr [ESP + 0xc],AL */
    wr8((c->r[4] + 0xdu), (uint8_t)((uint8_t)(c->r[0] >> 8)));  /* 009d93a9 MOV byte ptr [ESP + 0xd],AH */
    c->r[1] = shr32_f(c, c->r[1], 0x18u);  /* 009d93ad SHR ECX,0x18 */
    c->r[0] = shr32_f(c, c->r[0], 0x10u);  /* 009d93b0 SHR EAX,0x10 */
    wr8((c->r[4] + 0xfu), (uint8_t)((uint8_t)c->r[1]));  /* 009d93b3 MOV byte ptr [ESP + 0xf],CL */
    c->r[1] = rd32((c->r[4] + 0x8cu));  /* 009d93b7 MOV ECX,dword ptr [ESP + 0x8c] */
    wr8((c->r[4] + 0xeu), (uint8_t)((uint8_t)c->r[0]));  /* 009d93be MOV byte ptr [ESP + 0xe],AL */
    c->r[2] = rd32((c->r[4] + 0xcu));  /* 009d93c2 MOV EDX,dword ptr [ESP + 0xc] */
    wr32(0xad1714u, (uint32_t)(c->r[2]));  /* 009d93c6 MOV dword ptr [0xad1714],EDX */
    {   /* 009d93cc CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x9d93d1u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x9d93ccu; recomp_jump(c, 0x9d93d1u); return;
}
__attribute__((noinline)) void fn_009d93d1(X86 *RECOMP_CTX c) {
    c->r[4] = c->r[5];  /* 009d93d1 MOV ESP,EBP */
    {   /* 009d93d3 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d93d4 RET */
}
__attribute__((noinline)) void fn_009d93e0(X86 *RECOMP_CTX c) {
    {   /* 009d93e0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d93e2 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d93e4 PUSH 0xa4e458 */
        uint32_t v_ = 0xa4e458u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d93e9 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d93eb PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d93ed PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d93ef PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d93f1 PUSH 0x70 */
        uint32_t v_ = 0x70u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d93f3 PUSH 0xb4d5e8 */
        uint32_t v_ = 0xb4d5e8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d93f8 PUSH 0xa4e434 */
        uint32_t v_ = 0xa4e434u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4d5c4u;  /* 009d93fd MOV ECX,0xb4d5c4 */
    {   /* 009d9402 CALL 0x7fefb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d9407u);
        recomp_call(c, 0x7fefb0u);
    }
    c->eip = 0x9d9402u; recomp_jump(c, 0x9d9407u); return;
}
__attribute__((noinline)) void fn_009d9407(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d9407 RET */
}
__attribute__((noinline)) void fn_009d9410(X86 *RECOMP_CTX c) {
    {   /* 009d9410 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d9412 PUSH 0x7 */
        uint32_t v_ = 0x7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d9414 PUSH 0xa4e4a0 */
        uint32_t v_ = 0xa4e4a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d9419 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d941b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d941d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d941f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d9421 PUSH 0x60 */
        uint32_t v_ = 0x60u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d9423 PUSH 0xb4ea18 */
        uint32_t v_ = 0xb4ea18u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d9428 PUSH 0xa4e598 */
        uint32_t v_ = 0xa4e598u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4d5e8u;  /* 009d942d MOV ECX,0xb4d5e8 */
    {   /* 009d9432 CALL 0x7fefb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d9437u);
        recomp_call(c, 0x7fefb0u);
    }
    c->eip = 0x9d9432u; recomp_jump(c, 0x9d9437u); return;
}
__attribute__((noinline)) void fn_009d9437(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d9437 RET */
}
__attribute__((noinline)) void fn_009d9440(X86 *RECOMP_CTX c) {
    {   /* 009d9440 CALL 0x7fe8b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d9445u);
        recomp_call(c, 0x7fe8b0u);
    }
    c->eip = 0x9d9440u; recomp_jump(c, 0x9d9445u); return;
}
__attribute__((noinline)) void fn_009d9445(X86 *RECOMP_CTX c) {
    wr32(0xb4d60cu, (uint32_t)(0xa4e5e8u));  /* 009d9445 MOV dword ptr [0xb4d60c],0xa4e5e8 */
    wr32(0xb4d610u, (uint32_t)(0x7fe890u));  /* 009d944f MOV dword ptr [0xb4d610],0x7fe890 */
    wr32(0xb4d614u, (uint32_t)(c->r[0]));  /* 009d9459 MOV dword ptr [0xb4d614],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d945e RET */
}
__attribute__((noinline)) void fn_009d9460(X86 *RECOMP_CTX c) {
    {   /* 009d9460 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d9462 PUSH 0x6 */
        uint32_t v_ = 0x6u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d9464 PUSH 0xa4e600 */
        uint32_t v_ = 0xa4e600u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d9469 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d946b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d946d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d946f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d9471 PUSH 0x48 */
        uint32_t v_ = 0x48u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d9473 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d9475 PUSH 0xa4e6e0 */
        uint32_t v_ = 0xa4e6e0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4d618u;  /* 009d947a MOV ECX,0xb4d618 */
    {   /* 009d947f CALL 0x7fefb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d9484u);
        recomp_call(c, 0x7fefb0u);
    }
    c->eip = 0x9d947fu; recomp_jump(c, 0x9d9484u); return;
}
__attribute__((noinline)) void fn_009d9484(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d9484 RET */
}
__attribute__((noinline)) void fn_009d9490(X86 *RECOMP_CTX c) {
    {   /* 009d9490 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d9492 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d9494 PUSH 0xa4e678 */
        uint32_t v_ = 0xa4e678u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d9499 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d949b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d949d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d949f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d94a1 PUSH 0x50 */
        uint32_t v_ = 0x50u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d94a3 PUSH 0xb4d684 */
        uint32_t v_ = 0xb4d684u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d94a8 PUSH 0xa4e5e8 */
        uint32_t v_ = 0xa4e5e8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4d63cu;  /* 009d94ad MOV ECX,0xb4d63c */
    {   /* 009d94b2 CALL 0x7fefb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d94b7u);
        recomp_call(c, 0x7fefb0u);
    }
    c->eip = 0x9d94b2u; recomp_jump(c, 0x9d94b7u); return;
}
__attribute__((noinline)) void fn_009d94b7(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d94b7 RET */
}
__attribute__((noinline)) void fn_009d94c0(X86 *RECOMP_CTX c) {
    {   /* 009d94c0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d94c2 PUSH 0xd */
        uint32_t v_ = 0xdu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d94c4 PUSH 0xad1720 */
        uint32_t v_ = 0xad1720u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d94c9 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d94cb PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d94cd PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d94cf PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d94d1 PUSH 0x30 */
        uint32_t v_ = 0x30u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d94d3 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d94d5 PUSH 0xa4e8e4 */
        uint32_t v_ = 0xa4e8e4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4d660u;  /* 009d94da MOV ECX,0xb4d660 */
    {   /* 009d94df CALL 0x7fefb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d94e4u);
        recomp_call(c, 0x7fefb0u);
    }
    c->eip = 0x9d94dfu; recomp_jump(c, 0x9d94e4u); return;
}
__attribute__((noinline)) void fn_009d94e4(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d94e4 RET */
}
__attribute__((noinline)) void fn_009d94f0(X86 *RECOMP_CTX c) {
    {   /* 009d94f0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d94f2 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d94f4 PUSH 0xa4e748 */
        uint32_t v_ = 0xa4e748u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d94f9 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d94fb PUSH 0xa4e730 */
        uint32_t v_ = 0xa4e730u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d9500 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d9502 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d9504 PUSH 0x40 */
        uint32_t v_ = 0x40u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d9506 PUSH 0xb4ea3c */
        uint32_t v_ = 0xb4ea3cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d950b PUSH 0xa4e988 */
        uint32_t v_ = 0xa4e988u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4d684u;  /* 009d9510 MOV ECX,0xb4d684 */
    {   /* 009d9515 CALL 0x7fefb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d951au);
        recomp_call(c, 0x7fefb0u);
    }
    c->eip = 0x9d9515u; recomp_jump(c, 0x9d951au); return;
}
__attribute__((noinline)) void fn_009d951a(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d951a RET */
}
__attribute__((noinline)) void fn_009d9520(X86 *RECOMP_CTX c) {
    {   /* 009d9520 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d9522 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d9524 PUSH 0xa4eab8 */
        uint32_t v_ = 0xa4eab8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d9529 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d952b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d952d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d952f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d9531 PUSH 0x18 */
        uint32_t v_ = 0x18u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d9533 PUSH 0xb4eaac */
        uint32_t v_ = 0xb4eaacu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d9538 PUSH 0xa4eaf4 */
        uint32_t v_ = 0xa4eaf4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4d6a8u;  /* 009d953d MOV ECX,0xb4d6a8 */
    {   /* 009d9542 CALL 0x7fefb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d9547u);
        recomp_call(c, 0x7fefb0u);
    }
    c->eip = 0x9d9542u; recomp_jump(c, 0x9d9547u); return;
}
__attribute__((noinline)) void fn_009d9547(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d9547 RET */
}
__attribute__((noinline)) void fn_009d9550(X86 *RECOMP_CTX c) {
    {   /* 009d9550 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d9552 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d9554 PUSH 0xa4eb04 */
        uint32_t v_ = 0xa4eb04u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d9559 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d955b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d955d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d955f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d9561 PUSH 0xc */
        uint32_t v_ = 0xcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d9563 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d9565 PUSH 0xa4eb58 */
        uint32_t v_ = 0xa4eb58u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4d6ccu;  /* 009d956a MOV ECX,0xb4d6cc */
    {   /* 009d956f CALL 0x7fefb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d9574u);
        recomp_call(c, 0x7fefb0u);
    }
    c->eip = 0x9d956fu; recomp_jump(c, 0x9d9574u); return;
}
__attribute__((noinline)) void fn_009d9574(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d9574 RET */
}
__attribute__((noinline)) void fn_009d9580(X86 *RECOMP_CTX c) {
    {   /* 009d9580 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d9582 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d9584 PUSH 0xa4eb2c */
        uint32_t v_ = 0xa4eb2cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d9589 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d958b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d958d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d958f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d9591 PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d9593 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d9595 PUSH 0xa4eb68 */
        uint32_t v_ = 0xa4eb68u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4d6f0u;  /* 009d959a MOV ECX,0xb4d6f0 */
    {   /* 009d959f CALL 0x7fefb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d95a4u);
        recomp_call(c, 0x7fefb0u);
    }
    c->eip = 0x9d959fu; recomp_jump(c, 0x9d95a4u); return;
}
__attribute__((noinline)) void fn_009d95a4(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d95a4 RET */
}
__attribute__((noinline)) void fn_009d95b0(X86 *RECOMP_CTX c) {
    {   /* 009d95b0 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 009d95b1 MOV EBP,ESP */
    {   /* 009d95b3 AND ESP,0xfffffff0 */
        uint32_t r_ = (c->r[4] & 0xfffffff0u) & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 009d95b6 SUB ESP,0x40 */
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
    c->r[0] = rd32(0xad3404u);  /* 009d95b9 MOV EAX,dword ptr [0xad3404] */
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[0]));  /* 009d95be MOV dword ptr [ESP + 0x3c],EAX */
    c->r[0] = 0xa4eb88u;  /* 009d95c2 MOV EAX,0xa4eb88 */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 009d95c7 MOV dword ptr [ESP + 0x10],EAX */
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 009d95cb MOV ECX,dword ptr [ESP + 0x10] */
    wr8((c->r[4] + 0xcu), (uint8_t)((uint8_t)c->r[0]));  /* 009d95cf MOV byte ptr [ESP + 0xc],AL */
    wr8((c->r[4] + 0xdu), (uint8_t)((uint8_t)(c->r[0] >> 8)));  /* 009d95d3 MOV byte ptr [ESP + 0xd],AH */
    c->r[1] = shr32_f(c, c->r[1], 0x18u);  /* 009d95d7 SHR ECX,0x18 */
    c->r[0] = shr32_f(c, c->r[0], 0x10u);  /* 009d95da SHR EAX,0x10 */
    wr8((c->r[4] + 0xfu), (uint8_t)((uint8_t)c->r[1]));  /* 009d95dd MOV byte ptr [ESP + 0xf],CL */
    c->r[1] = rd32((c->r[4] + 0x3cu));  /* 009d95e1 MOV ECX,dword ptr [ESP + 0x3c] */
    wr8((c->r[4] + 0xeu), (uint8_t)((uint8_t)c->r[0]));  /* 009d95e5 MOV byte ptr [ESP + 0xe],AL */
    c->r[2] = rd32((c->r[4] + 0xcu));  /* 009d95e9 MOV EDX,dword ptr [ESP + 0xc] */
    wr32(0xad1838u, (uint32_t)(c->r[2]));  /* 009d95ed MOV dword ptr [0xad1838],EDX */
    {   /* 009d95f3 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x9d95f8u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x9d95f3u; recomp_jump(c, 0x9d95f8u); return;
}
__attribute__((noinline)) void fn_009d95f8(X86 *RECOMP_CTX c) {
    c->r[4] = c->r[5];  /* 009d95f8 MOV ESP,EBP */
    {   /* 009d95fa POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d95fb RET */
}
__attribute__((noinline)) void fn_009d9600(X86 *RECOMP_CTX c) {
    {   /* 009d9600 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 009d9601 MOV EBP,ESP */
    {   /* 009d9603 AND ESP,0xfffffff0 */
        uint32_t r_ = (c->r[4] & 0xfffffff0u) & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 009d9606 SUB ESP,0x150 */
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
    c->r[0] = rd32(0xad3404u);  /* 009d960c MOV EAX,dword ptr [0xad3404] */
    wr32((c->r[4] + 0x14cu), (uint32_t)(c->r[0]));  /* 009d9611 MOV dword ptr [ESP + 0x14c],EAX */
    c->r[0] = 0xa4eb98u;  /* 009d9618 MOV EAX,0xa4eb98 */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 009d961d MOV dword ptr [ESP + 0x10],EAX */
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 009d9621 MOV ECX,dword ptr [ESP + 0x10] */
    wr8((c->r[4] + 0xcu), (uint8_t)((uint8_t)c->r[0]));  /* 009d9625 MOV byte ptr [ESP + 0xc],AL */
    wr8((c->r[4] + 0xdu), (uint8_t)((uint8_t)(c->r[0] >> 8)));  /* 009d9629 MOV byte ptr [ESP + 0xd],AH */
    c->r[1] = shr32_f(c, c->r[1], 0x18u);  /* 009d962d SHR ECX,0x18 */
    c->r[0] = shr32_f(c, c->r[0], 0x10u);  /* 009d9630 SHR EAX,0x10 */
    wr8((c->r[4] + 0xfu), (uint8_t)((uint8_t)c->r[1]));  /* 009d9633 MOV byte ptr [ESP + 0xf],CL */
    c->r[1] = rd32((c->r[4] + 0x14cu));  /* 009d9637 MOV ECX,dword ptr [ESP + 0x14c] */
    wr8((c->r[4] + 0xeu), (uint8_t)((uint8_t)c->r[0]));  /* 009d963e MOV byte ptr [ESP + 0xe],AL */
    c->r[2] = rd32((c->r[4] + 0xcu));  /* 009d9642 MOV EDX,dword ptr [ESP + 0xc] */
    wr32(0xad1844u, (uint32_t)(c->r[2]));  /* 009d9646 MOV dword ptr [0xad1844],EDX */
    {   /* 009d964c CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x9d9651u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x9d964cu; recomp_jump(c, 0x9d9651u); return;
}
__attribute__((noinline)) void fn_009d9651(X86 *RECOMP_CTX c) {
    c->r[4] = c->r[5];  /* 009d9651 MOV ESP,EBP */
    {   /* 009d9653 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d9654 RET */
}
__attribute__((noinline)) void fn_009d9660(X86 *RECOMP_CTX c) {
    {   /* 009d9660 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 009d9661 MOV EBP,ESP */
    {   /* 009d9663 AND ESP,0xfffffff0 */
        uint32_t r_ = (c->r[4] & 0xfffffff0u) & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 009d9666 SUB ESP,0x80 */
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
    c->r[0] = rd32(0xad3404u);  /* 009d966c MOV EAX,dword ptr [0xad3404] */
    wr32((c->r[4] + 0x7cu), (uint32_t)(c->r[0]));  /* 009d9671 MOV dword ptr [ESP + 0x7c],EAX */
    c->r[0] = 0xa4ec10u;  /* 009d9675 MOV EAX,0xa4ec10 */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 009d967a MOV dword ptr [ESP + 0x10],EAX */
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 009d967e MOV ECX,dword ptr [ESP + 0x10] */
    wr8((c->r[4] + 0xcu), (uint8_t)((uint8_t)c->r[0]));  /* 009d9682 MOV byte ptr [ESP + 0xc],AL */
    wr8((c->r[4] + 0xdu), (uint8_t)((uint8_t)(c->r[0] >> 8)));  /* 009d9686 MOV byte ptr [ESP + 0xd],AH */
    c->r[1] = shr32_f(c, c->r[1], 0x18u);  /* 009d968a SHR ECX,0x18 */
    c->r[0] = shr32_f(c, c->r[0], 0x10u);  /* 009d968d SHR EAX,0x10 */
    wr8((c->r[4] + 0xfu), (uint8_t)((uint8_t)c->r[1]));  /* 009d9690 MOV byte ptr [ESP + 0xf],CL */
    c->r[1] = rd32((c->r[4] + 0x7cu));  /* 009d9694 MOV ECX,dword ptr [ESP + 0x7c] */
    wr8((c->r[4] + 0xeu), (uint8_t)((uint8_t)c->r[0]));  /* 009d9698 MOV byte ptr [ESP + 0xe],AL */
    c->r[2] = rd32((c->r[4] + 0xcu));  /* 009d969c MOV EDX,dword ptr [ESP + 0xc] */
    wr32(0xad1850u, (uint32_t)(c->r[2]));  /* 009d96a0 MOV dword ptr [0xad1850],EDX */
    {   /* 009d96a6 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x9d96abu);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x9d96a6u; recomp_jump(c, 0x9d96abu); return;
}
__attribute__((noinline)) void fn_009d96ab(X86 *RECOMP_CTX c) {
    c->r[4] = c->r[5];  /* 009d96ab MOV ESP,EBP */
    {   /* 009d96ad POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d96ae RET */
}
__attribute__((noinline)) void fn_009d96b0(X86 *RECOMP_CTX c) {
    {   /* 009d96b0 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 009d96b1 MOV EBP,ESP */
    {   /* 009d96b3 AND ESP,0xfffffff0 */
        uint32_t r_ = (c->r[4] & 0xfffffff0u) & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 009d96b6 SUB ESP,0x60 */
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
    c->r[0] = rd32(0xad3404u);  /* 009d96b9 MOV EAX,dword ptr [0xad3404] */
    wr32((c->r[4] + 0x5cu), (uint32_t)(c->r[0]));  /* 009d96be MOV dword ptr [ESP + 0x5c],EAX */
    c->r[0] = 0xa4ec44u;  /* 009d96c2 MOV EAX,0xa4ec44 */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 009d96c7 MOV dword ptr [ESP + 0x10],EAX */
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 009d96cb MOV ECX,dword ptr [ESP + 0x10] */
    wr8((c->r[4] + 0xcu), (uint8_t)((uint8_t)c->r[0]));  /* 009d96cf MOV byte ptr [ESP + 0xc],AL */
    wr8((c->r[4] + 0xdu), (uint8_t)((uint8_t)(c->r[0] >> 8)));  /* 009d96d3 MOV byte ptr [ESP + 0xd],AH */
    c->r[1] = shr32_f(c, c->r[1], 0x18u);  /* 009d96d7 SHR ECX,0x18 */
    c->r[0] = shr32_f(c, c->r[0], 0x10u);  /* 009d96da SHR EAX,0x10 */
    wr8((c->r[4] + 0xfu), (uint8_t)((uint8_t)c->r[1]));  /* 009d96dd MOV byte ptr [ESP + 0xf],CL */
    c->r[1] = rd32((c->r[4] + 0x5cu));  /* 009d96e1 MOV ECX,dword ptr [ESP + 0x5c] */
    wr8((c->r[4] + 0xeu), (uint8_t)((uint8_t)c->r[0]));  /* 009d96e5 MOV byte ptr [ESP + 0xe],AL */
    c->r[2] = rd32((c->r[4] + 0xcu));  /* 009d96e9 MOV EDX,dword ptr [ESP + 0xc] */
    wr32(0xad185cu, (uint32_t)(c->r[2]));  /* 009d96ed MOV dword ptr [0xad185c],EDX */
    {   /* 009d96f3 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x9d96f8u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x9d96f3u; recomp_jump(c, 0x9d96f8u); return;
}
__attribute__((noinline)) void fn_009d96f8(X86 *RECOMP_CTX c) {
    c->r[4] = c->r[5];  /* 009d96f8 MOV ESP,EBP */
    {   /* 009d96fa POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d96fb RET */
}
__attribute__((noinline)) void fn_009d9700(X86 *RECOMP_CTX c) {
    {   /* 009d9700 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 009d9701 MOV EBP,ESP */
    {   /* 009d9703 AND ESP,0xfffffff0 */
        uint32_t r_ = (c->r[4] & 0xfffffff0u) & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 009d9706 SUB ESP,0x80 */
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
    c->r[0] = rd32(0xad3404u);  /* 009d970c MOV EAX,dword ptr [0xad3404] */
    wr32((c->r[4] + 0x7cu), (uint32_t)(c->r[0]));  /* 009d9711 MOV dword ptr [ESP + 0x7c],EAX */
    c->r[0] = 0xa4ec80u;  /* 009d9715 MOV EAX,0xa4ec80 */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 009d971a MOV dword ptr [ESP + 0x10],EAX */
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 009d971e MOV ECX,dword ptr [ESP + 0x10] */
    wr8((c->r[4] + 0xcu), (uint8_t)((uint8_t)c->r[0]));  /* 009d9722 MOV byte ptr [ESP + 0xc],AL */
    wr8((c->r[4] + 0xdu), (uint8_t)((uint8_t)(c->r[0] >> 8)));  /* 009d9726 MOV byte ptr [ESP + 0xd],AH */
    c->r[1] = shr32_f(c, c->r[1], 0x18u);  /* 009d972a SHR ECX,0x18 */
    c->r[0] = shr32_f(c, c->r[0], 0x10u);  /* 009d972d SHR EAX,0x10 */
    wr8((c->r[4] + 0xfu), (uint8_t)((uint8_t)c->r[1]));  /* 009d9730 MOV byte ptr [ESP + 0xf],CL */
    c->r[1] = rd32((c->r[4] + 0x7cu));  /* 009d9734 MOV ECX,dword ptr [ESP + 0x7c] */
    wr8((c->r[4] + 0xeu), (uint8_t)((uint8_t)c->r[0]));  /* 009d9738 MOV byte ptr [ESP + 0xe],AL */
    c->r[2] = rd32((c->r[4] + 0xcu));  /* 009d973c MOV EDX,dword ptr [ESP + 0xc] */
    wr32(0xad1868u, (uint32_t)(c->r[2]));  /* 009d9740 MOV dword ptr [0xad1868],EDX */
    {   /* 009d9746 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x9d974bu);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x9d9746u; recomp_jump(c, 0x9d974bu); return;
}
__attribute__((noinline)) void fn_009d974b(X86 *RECOMP_CTX c) {
    c->r[4] = c->r[5];  /* 009d974b MOV ESP,EBP */
    {   /* 009d974d POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d974e RET */
}
__attribute__((noinline)) void fn_009d9750(X86 *RECOMP_CTX c) {
    {   /* 009d9750 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 009d9751 MOV EBP,ESP */
    {   /* 009d9753 AND ESP,0xfffffff0 */
        uint32_t r_ = (c->r[4] & 0xfffffff0u) & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 009d9756 SUB ESP,0x60 */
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
    c->r[0] = rd32(0xad3404u);  /* 009d9759 MOV EAX,dword ptr [0xad3404] */
    wr32((c->r[4] + 0x5cu), (uint32_t)(c->r[0]));  /* 009d975e MOV dword ptr [ESP + 0x5c],EAX */
    c->r[0] = 0xa44878u;  /* 009d9762 MOV EAX,0xa44878 */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 009d9767 MOV dword ptr [ESP + 0x10],EAX */
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 009d976b MOV ECX,dword ptr [ESP + 0x10] */
    wr8((c->r[4] + 0xcu), (uint8_t)((uint8_t)c->r[0]));  /* 009d976f MOV byte ptr [ESP + 0xc],AL */
    wr8((c->r[4] + 0xdu), (uint8_t)((uint8_t)(c->r[0] >> 8)));  /* 009d9773 MOV byte ptr [ESP + 0xd],AH */
    c->r[1] = shr32_f(c, c->r[1], 0x18u);  /* 009d9777 SHR ECX,0x18 */
    c->r[0] = shr32_f(c, c->r[0], 0x10u);  /* 009d977a SHR EAX,0x10 */
    wr8((c->r[4] + 0xfu), (uint8_t)((uint8_t)c->r[1]));  /* 009d977d MOV byte ptr [ESP + 0xf],CL */
    c->r[1] = rd32((c->r[4] + 0x5cu));  /* 009d9781 MOV ECX,dword ptr [ESP + 0x5c] */
    wr8((c->r[4] + 0xeu), (uint8_t)((uint8_t)c->r[0]));  /* 009d9785 MOV byte ptr [ESP + 0xe],AL */
    c->r[2] = rd32((c->r[4] + 0xcu));  /* 009d9789 MOV EDX,dword ptr [ESP + 0xc] */
    wr32(0xad1874u, (uint32_t)(c->r[2]));  /* 009d978d MOV dword ptr [0xad1874],EDX */
    {   /* 009d9793 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x9d9798u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x9d9793u; recomp_jump(c, 0x9d9798u); return;
}
__attribute__((noinline)) void fn_009d9798(X86 *RECOMP_CTX c) {
    c->r[4] = c->r[5];  /* 009d9798 MOV ESP,EBP */
    {   /* 009d979a POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d979b RET */
}
__attribute__((noinline)) void fn_009d97a0(X86 *RECOMP_CTX c) {
    {   /* 009d97a0 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 009d97a1 MOV EBP,ESP */
    {   /* 009d97a3 AND ESP,0xfffffff0 */
        uint32_t r_ = (c->r[4] & 0xfffffff0u) & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 009d97a6 SUB ESP,0x40 */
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
    c->r[0] = rd32(0xad3404u);  /* 009d97a9 MOV EAX,dword ptr [0xad3404] */
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[0]));  /* 009d97ae MOV dword ptr [ESP + 0x3c],EAX */
    c->r[0] = 0xa44938u;  /* 009d97b2 MOV EAX,0xa44938 */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 009d97b7 MOV dword ptr [ESP + 0x10],EAX */
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 009d97bb MOV ECX,dword ptr [ESP + 0x10] */
    wr8((c->r[4] + 0xcu), (uint8_t)((uint8_t)c->r[0]));  /* 009d97bf MOV byte ptr [ESP + 0xc],AL */
    wr8((c->r[4] + 0xdu), (uint8_t)((uint8_t)(c->r[0] >> 8)));  /* 009d97c3 MOV byte ptr [ESP + 0xd],AH */
    c->r[1] = shr32_f(c, c->r[1], 0x18u);  /* 009d97c7 SHR ECX,0x18 */
    c->r[0] = shr32_f(c, c->r[0], 0x10u);  /* 009d97ca SHR EAX,0x10 */
    wr8((c->r[4] + 0xfu), (uint8_t)((uint8_t)c->r[1]));  /* 009d97cd MOV byte ptr [ESP + 0xf],CL */
    c->r[1] = rd32((c->r[4] + 0x3cu));  /* 009d97d1 MOV ECX,dword ptr [ESP + 0x3c] */
    wr8((c->r[4] + 0xeu), (uint8_t)((uint8_t)c->r[0]));  /* 009d97d5 MOV byte ptr [ESP + 0xe],AL */
    c->r[2] = rd32((c->r[4] + 0xcu));  /* 009d97d9 MOV EDX,dword ptr [ESP + 0xc] */
    wr32(0xad1880u, (uint32_t)(c->r[2]));  /* 009d97dd MOV dword ptr [0xad1880],EDX */
    {   /* 009d97e3 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x9d97e8u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x9d97e3u; recomp_jump(c, 0x9d97e8u); return;
}
__attribute__((noinline)) void fn_009d97e8(X86 *RECOMP_CTX c) {
    c->r[4] = c->r[5];  /* 009d97e8 MOV ESP,EBP */
    {   /* 009d97ea POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d97eb RET */
}
__attribute__((noinline)) void fn_009d97f0(X86 *RECOMP_CTX c) {
    {   /* 009d97f0 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 009d97f1 MOV EBP,ESP */
    {   /* 009d97f3 AND ESP,0xfffffff0 */
        uint32_t r_ = (c->r[4] & 0xfffffff0u) & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 009d97f6 SUB ESP,0x40 */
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
    c->r[0] = rd32(0xad3404u);  /* 009d97f9 MOV EAX,dword ptr [0xad3404] */
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[0]));  /* 009d97fe MOV dword ptr [ESP + 0x3c],EAX */
    c->r[0] = 0xa44a44u;  /* 009d9802 MOV EAX,0xa44a44 */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 009d9807 MOV dword ptr [ESP + 0x10],EAX */
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 009d980b MOV ECX,dword ptr [ESP + 0x10] */
    wr8((c->r[4] + 0xcu), (uint8_t)((uint8_t)c->r[0]));  /* 009d980f MOV byte ptr [ESP + 0xc],AL */
    wr8((c->r[4] + 0xdu), (uint8_t)((uint8_t)(c->r[0] >> 8)));  /* 009d9813 MOV byte ptr [ESP + 0xd],AH */
    c->r[1] = shr32_f(c, c->r[1], 0x18u);  /* 009d9817 SHR ECX,0x18 */
    c->r[0] = shr32_f(c, c->r[0], 0x10u);  /* 009d981a SHR EAX,0x10 */
    wr8((c->r[4] + 0xfu), (uint8_t)((uint8_t)c->r[1]));  /* 009d981d MOV byte ptr [ESP + 0xf],CL */
    c->r[1] = rd32((c->r[4] + 0x3cu));  /* 009d9821 MOV ECX,dword ptr [ESP + 0x3c] */
    wr8((c->r[4] + 0xeu), (uint8_t)((uint8_t)c->r[0]));  /* 009d9825 MOV byte ptr [ESP + 0xe],AL */
    c->r[2] = rd32((c->r[4] + 0xcu));  /* 009d9829 MOV EDX,dword ptr [ESP + 0xc] */
    wr32(0xad188cu, (uint32_t)(c->r[2]));  /* 009d982d MOV dword ptr [0xad188c],EDX */
    {   /* 009d9833 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x9d9838u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x9d9833u; recomp_jump(c, 0x9d9838u); return;
}
__attribute__((noinline)) void fn_009d9838(X86 *RECOMP_CTX c) {
    c->r[4] = c->r[5];  /* 009d9838 MOV ESP,EBP */
    {   /* 009d983a POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d983b RET */
}
__attribute__((noinline)) void fn_009d9840(X86 *RECOMP_CTX c) {
    {   /* 009d9840 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 009d9841 MOV EBP,ESP */
    {   /* 009d9843 AND ESP,0xfffffff0 */
        uint32_t r_ = (c->r[4] & 0xfffffff0u) & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 009d9846 SUB ESP,0xc0 */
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
    c->r[0] = rd32(0xad3404u);  /* 009d984c MOV EAX,dword ptr [0xad3404] */
    wr32((c->r[4] + 0xbcu), (uint32_t)(c->r[0]));  /* 009d9851 MOV dword ptr [ESP + 0xbc],EAX */
    c->r[0] = 0xa4ed10u;  /* 009d9858 MOV EAX,0xa4ed10 */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 009d985d MOV dword ptr [ESP + 0x10],EAX */
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 009d9861 MOV ECX,dword ptr [ESP + 0x10] */
    wr8((c->r[4] + 0xcu), (uint8_t)((uint8_t)c->r[0]));  /* 009d9865 MOV byte ptr [ESP + 0xc],AL */
    wr8((c->r[4] + 0xdu), (uint8_t)((uint8_t)(c->r[0] >> 8)));  /* 009d9869 MOV byte ptr [ESP + 0xd],AH */
    c->r[1] = shr32_f(c, c->r[1], 0x18u);  /* 009d986d SHR ECX,0x18 */
    c->r[0] = shr32_f(c, c->r[0], 0x10u);  /* 009d9870 SHR EAX,0x10 */
    wr8((c->r[4] + 0xfu), (uint8_t)((uint8_t)c->r[1]));  /* 009d9873 MOV byte ptr [ESP + 0xf],CL */
    c->r[1] = rd32((c->r[4] + 0xbcu));  /* 009d9877 MOV ECX,dword ptr [ESP + 0xbc] */
    wr8((c->r[4] + 0xeu), (uint8_t)((uint8_t)c->r[0]));  /* 009d987e MOV byte ptr [ESP + 0xe],AL */
    c->r[2] = rd32((c->r[4] + 0xcu));  /* 009d9882 MOV EDX,dword ptr [ESP + 0xc] */
    wr32(0xad1898u, (uint32_t)(c->r[2]));  /* 009d9886 MOV dword ptr [0xad1898],EDX */
    {   /* 009d988c CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x9d9891u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x9d988cu; recomp_jump(c, 0x9d9891u); return;
}
__attribute__((noinline)) void fn_009d9891(X86 *RECOMP_CTX c) {
    c->r[4] = c->r[5];  /* 009d9891 MOV ESP,EBP */
    {   /* 009d9893 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d9894 RET */
}
__attribute__((noinline)) void fn_009d98a0(X86 *RECOMP_CTX c) {
    {   /* 009d98a0 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 009d98a1 MOV EBP,ESP */
    {   /* 009d98a3 AND ESP,0xfffffff0 */
        uint32_t r_ = (c->r[4] & 0xfffffff0u) & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 009d98a6 SUB ESP,0x50 */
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
    c->r[0] = rd32(0xad3404u);  /* 009d98a9 MOV EAX,dword ptr [0xad3404] */
    wr32((c->r[4] + 0x4cu), (uint32_t)(c->r[0]));  /* 009d98ae MOV dword ptr [ESP + 0x4c],EAX */
    c->r[0] = 0xa4ed4cu;  /* 009d98b2 MOV EAX,0xa4ed4c */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 009d98b7 MOV dword ptr [ESP + 0x10],EAX */
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 009d98bb MOV ECX,dword ptr [ESP + 0x10] */
    wr8((c->r[4] + 0xcu), (uint8_t)((uint8_t)c->r[0]));  /* 009d98bf MOV byte ptr [ESP + 0xc],AL */
    wr8((c->r[4] + 0xdu), (uint8_t)((uint8_t)(c->r[0] >> 8)));  /* 009d98c3 MOV byte ptr [ESP + 0xd],AH */
    c->r[1] = shr32_f(c, c->r[1], 0x18u);  /* 009d98c7 SHR ECX,0x18 */
    c->r[0] = shr32_f(c, c->r[0], 0x10u);  /* 009d98ca SHR EAX,0x10 */
    wr8((c->r[4] + 0xfu), (uint8_t)((uint8_t)c->r[1]));  /* 009d98cd MOV byte ptr [ESP + 0xf],CL */
    c->r[1] = rd32((c->r[4] + 0x4cu));  /* 009d98d1 MOV ECX,dword ptr [ESP + 0x4c] */
    wr8((c->r[4] + 0xeu), (uint8_t)((uint8_t)c->r[0]));  /* 009d98d5 MOV byte ptr [ESP + 0xe],AL */
    c->r[2] = rd32((c->r[4] + 0xcu));  /* 009d98d9 MOV EDX,dword ptr [ESP + 0xc] */
    wr32(0xad18a4u, (uint32_t)(c->r[2]));  /* 009d98dd MOV dword ptr [0xad18a4],EDX */
    {   /* 009d98e3 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x9d98e8u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x9d98e3u; recomp_jump(c, 0x9d98e8u); return;
}
__attribute__((noinline)) void fn_009d98e8(X86 *RECOMP_CTX c) {
    c->r[4] = c->r[5];  /* 009d98e8 MOV ESP,EBP */
    {   /* 009d98ea POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d98eb RET */
}
__attribute__((noinline)) void fn_009d98f0(X86 *RECOMP_CTX c) {
    {   /* 009d98f0 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 009d98f1 MOV EBP,ESP */
    {   /* 009d98f3 AND ESP,0xfffffff0 */
        uint32_t r_ = (c->r[4] & 0xfffffff0u) & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 009d98f6 SUB ESP,0xa0 */
        uint32_t a_ = c->r[4], b_ = 0xa0u;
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
    {   /* 009d98fc XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 009d98fe PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x14u);  /* 009d98ff LEA ECX,dword ptr [ESP + 0x14] */
    {   /* 009d9903 CALL 0x803180 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d9908u);
        recomp_call(c, 0x803180u);
    }
    c->eip = 0x9d9903u; recomp_jump(c, 0x9d9908u); return;
}
__attribute__((noinline)) void fn_009d9908(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x10u))) & 0xffu);  /* 009d9908 MOV AL,byte ptr [ESP + 0x10] */
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8((c->r[4] + 0x11u))) & 0xffu);  /* 009d990c MOV CL,byte ptr [ESP + 0x11] */
    c->r[2] = (c->r[2] & 0xffffff00u) | ((rd8((c->r[4] + 0x12u))) & 0xffu);  /* 009d9910 MOV DL,byte ptr [ESP + 0x12] */
    wr8((c->r[4] + 0xcu), (uint8_t)((uint8_t)c->r[0]));  /* 009d9914 MOV byte ptr [ESP + 0xc],AL */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x13u))) & 0xffu);  /* 009d9918 MOV AL,byte ptr [ESP + 0x13] */
    wr8((c->r[4] + 0xdu), (uint8_t)((uint8_t)c->r[1]));  /* 009d991c MOV byte ptr [ESP + 0xd],CL */
    wr8((c->r[4] + 0xeu), (uint8_t)((uint8_t)c->r[2]));  /* 009d9920 MOV byte ptr [ESP + 0xe],DL */
    wr8((c->r[4] + 0xfu), (uint8_t)((uint8_t)c->r[0]));  /* 009d9924 MOV byte ptr [ESP + 0xf],AL */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 009d9928 MOV ECX,dword ptr [ESP + 0xc] */
    wr32(0xb4d714u, (uint32_t)(0xa4edbcu));  /* 009d992c MOV dword ptr [0xb4d714],0xa4edbc */
    wr32(0xb4d718u, (uint32_t)(0x8031e0u));  /* 009d9936 MOV dword ptr [0xb4d718],0x8031e0 */
    wr32(0xb4d71cu, (uint32_t)(c->r[1]));  /* 009d9940 MOV dword ptr [0xb4d71c],ECX */
    c->r[4] = c->r[5];  /* 009d9946 MOV ESP,EBP */
    {   /* 009d9948 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d9949 RET */
}
__attribute__((noinline)) void fn_009d9950(X86 *RECOMP_CTX c) {
    {   /* 009d9950 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 009d9951 MOV EBP,ESP */
    {   /* 009d9953 AND ESP,0xfffffff0 */
        uint32_t r_ = (c->r[4] & 0xfffffff0u) & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 009d9956 SUB ESP,0xc0 */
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
    c->r[0] = rd32(0xad3404u);  /* 009d995c MOV EAX,dword ptr [0xad3404] */
    wr32((c->r[4] + 0xbcu), (uint32_t)(c->r[0]));  /* 009d9961 MOV dword ptr [ESP + 0xbc],EAX */
    c->r[0] = 0xa4eddcu;  /* 009d9968 MOV EAX,0xa4eddc */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 009d996d MOV dword ptr [ESP + 0x10],EAX */
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 009d9971 MOV ECX,dword ptr [ESP + 0x10] */
    wr8((c->r[4] + 0xcu), (uint8_t)((uint8_t)c->r[0]));  /* 009d9975 MOV byte ptr [ESP + 0xc],AL */
    wr8((c->r[4] + 0xdu), (uint8_t)((uint8_t)(c->r[0] >> 8)));  /* 009d9979 MOV byte ptr [ESP + 0xd],AH */
    c->r[1] = shr32_f(c, c->r[1], 0x18u);  /* 009d997d SHR ECX,0x18 */
    c->r[0] = shr32_f(c, c->r[0], 0x10u);  /* 009d9980 SHR EAX,0x10 */
    wr8((c->r[4] + 0xfu), (uint8_t)((uint8_t)c->r[1]));  /* 009d9983 MOV byte ptr [ESP + 0xf],CL */
    c->r[1] = rd32((c->r[4] + 0xbcu));  /* 009d9987 MOV ECX,dword ptr [ESP + 0xbc] */
    wr8((c->r[4] + 0xeu), (uint8_t)((uint8_t)c->r[0]));  /* 009d998e MOV byte ptr [ESP + 0xe],AL */
    c->r[2] = rd32((c->r[4] + 0xcu));  /* 009d9992 MOV EDX,dword ptr [ESP + 0xc] */
    wr32(0xad18b0u, (uint32_t)(c->r[2]));  /* 009d9996 MOV dword ptr [0xad18b0],EDX */
    {   /* 009d999c CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x9d99a1u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x9d999cu; recomp_jump(c, 0x9d99a1u); return;
}
__attribute__((noinline)) void fn_009d99a1(X86 *RECOMP_CTX c) {
    c->r[4] = c->r[5];  /* 009d99a1 MOV ESP,EBP */
    {   /* 009d99a3 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d99a4 RET */
}
__attribute__((noinline)) void fn_009d99b0(X86 *RECOMP_CTX c) {
    {   /* 009d99b0 PUSH 0xb492c8 */
        uint32_t v_ = 0xb492c8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d99b5 PUSH 0xa4ee28 */
        uint32_t v_ = 0xa4ee28u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4d728u;  /* 009d99ba MOV ECX,0xb4d728 */
    {   /* 009d99bf CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d99c4u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9d99bfu; recomp_jump(c, 0x9d99c4u); return;
}
__attribute__((noinline)) void fn_009d99c4(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d99c4 RET */
}
__attribute__((noinline)) void fn_009d99d0(X86 *RECOMP_CTX c) {
    {   /* 009d99d0 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 009d99d1 MOV EBP,ESP */
    {   /* 009d99d3 AND ESP,0xfffffff0 */
        uint32_t r_ = (c->r[4] & 0xfffffff0u) & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 009d99d6 SUB ESP,0x70 */
        uint32_t a_ = c->r[4], b_ = 0x70u;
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
    c->r[0] = rd32(0xad3404u);  /* 009d99d9 MOV EAX,dword ptr [0xad3404] */
    wr32((c->r[4] + 0x6cu), (uint32_t)(c->r[0]));  /* 009d99de MOV dword ptr [ESP + 0x6c],EAX */
    c->r[0] = 0xa4ee48u;  /* 009d99e2 MOV EAX,0xa4ee48 */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 009d99e7 MOV dword ptr [ESP + 0x10],EAX */
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 009d99eb MOV ECX,dword ptr [ESP + 0x10] */
    wr8((c->r[4] + 0xcu), (uint8_t)((uint8_t)c->r[0]));  /* 009d99ef MOV byte ptr [ESP + 0xc],AL */
    wr8((c->r[4] + 0xdu), (uint8_t)((uint8_t)(c->r[0] >> 8)));  /* 009d99f3 MOV byte ptr [ESP + 0xd],AH */
    c->r[1] = shr32_f(c, c->r[1], 0x18u);  /* 009d99f7 SHR ECX,0x18 */
    c->r[0] = shr32_f(c, c->r[0], 0x10u);  /* 009d99fa SHR EAX,0x10 */
    wr8((c->r[4] + 0xfu), (uint8_t)((uint8_t)c->r[1]));  /* 009d99fd MOV byte ptr [ESP + 0xf],CL */
    c->r[1] = rd32((c->r[4] + 0x6cu));  /* 009d9a01 MOV ECX,dword ptr [ESP + 0x6c] */
    wr8((c->r[4] + 0xeu), (uint8_t)((uint8_t)c->r[0]));  /* 009d9a05 MOV byte ptr [ESP + 0xe],AL */
    c->r[2] = rd32((c->r[4] + 0xcu));  /* 009d9a09 MOV EDX,dword ptr [ESP + 0xc] */
    wr32(0xad18d0u, (uint32_t)(c->r[2]));  /* 009d9a0d MOV dword ptr [0xad18d0],EDX */
    {   /* 009d9a13 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x9d9a18u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x9d9a13u; recomp_jump(c, 0x9d9a18u); return;
}
__attribute__((noinline)) void fn_009d9a18(X86 *RECOMP_CTX c) {
    c->r[4] = c->r[5];  /* 009d9a18 MOV ESP,EBP */
    {   /* 009d9a1a POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d9a1b RET */
}
__attribute__((noinline)) void fn_009d9a20(X86 *RECOMP_CTX c) {
    {   /* 009d9a20 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 009d9a21 MOV EBP,ESP */
    {   /* 009d9a23 AND ESP,0xfffffff0 */
        uint32_t r_ = (c->r[4] & 0xfffffff0u) & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 009d9a26 SUB ESP,0x80 */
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
    c->r[0] = rd32(0xad3404u);  /* 009d9a2c MOV EAX,dword ptr [0xad3404] */
    wr32((c->r[4] + 0x7cu), (uint32_t)(c->r[0]));  /* 009d9a31 MOV dword ptr [ESP + 0x7c],EAX */
    c->r[0] = 0xa4ee88u;  /* 009d9a35 MOV EAX,0xa4ee88 */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 009d9a3a MOV dword ptr [ESP + 0x10],EAX */
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 009d9a3e MOV ECX,dword ptr [ESP + 0x10] */
    wr8((c->r[4] + 0xcu), (uint8_t)((uint8_t)c->r[0]));  /* 009d9a42 MOV byte ptr [ESP + 0xc],AL */
    wr8((c->r[4] + 0xdu), (uint8_t)((uint8_t)(c->r[0] >> 8)));  /* 009d9a46 MOV byte ptr [ESP + 0xd],AH */
    c->r[1] = shr32_f(c, c->r[1], 0x18u);  /* 009d9a4a SHR ECX,0x18 */
    c->r[0] = shr32_f(c, c->r[0], 0x10u);  /* 009d9a4d SHR EAX,0x10 */
    wr8((c->r[4] + 0xfu), (uint8_t)((uint8_t)c->r[1]));  /* 009d9a50 MOV byte ptr [ESP + 0xf],CL */
    c->r[1] = rd32((c->r[4] + 0x7cu));  /* 009d9a54 MOV ECX,dword ptr [ESP + 0x7c] */
    wr8((c->r[4] + 0xeu), (uint8_t)((uint8_t)c->r[0]));  /* 009d9a58 MOV byte ptr [ESP + 0xe],AL */
    c->r[2] = rd32((c->r[4] + 0xcu));  /* 009d9a5c MOV EDX,dword ptr [ESP + 0xc] */
    wr32(0xad18dcu, (uint32_t)(c->r[2]));  /* 009d9a60 MOV dword ptr [0xad18dc],EDX */
    {   /* 009d9a66 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x9d9a6bu);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x9d9a66u; recomp_jump(c, 0x9d9a6bu); return;
}
__attribute__((noinline)) void fn_009d9a6b(X86 *RECOMP_CTX c) {
    c->r[4] = c->r[5];  /* 009d9a6b MOV ESP,EBP */
    {   /* 009d9a6d POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d9a6e RET */
}
__attribute__((noinline)) void fn_009d9a70(X86 *RECOMP_CTX c) {
    {   /* 009d9a70 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 009d9a71 MOV EBP,ESP */
    {   /* 009d9a73 AND ESP,0xfffffff0 */
        uint32_t r_ = (c->r[4] & 0xfffffff0u) & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 009d9a76 SUB ESP,0x50 */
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
    c->r[0] = rd32(0xad3404u);  /* 009d9a79 MOV EAX,dword ptr [0xad3404] */
    wr32((c->r[4] + 0x4cu), (uint32_t)(c->r[0]));  /* 009d9a7e MOV dword ptr [ESP + 0x4c],EAX */
    c->r[0] = 0xa4eec4u;  /* 009d9a82 MOV EAX,0xa4eec4 */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 009d9a87 MOV dword ptr [ESP + 0x10],EAX */
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 009d9a8b MOV ECX,dword ptr [ESP + 0x10] */
    wr8((c->r[4] + 0xcu), (uint8_t)((uint8_t)c->r[0]));  /* 009d9a8f MOV byte ptr [ESP + 0xc],AL */
    wr8((c->r[4] + 0xdu), (uint8_t)((uint8_t)(c->r[0] >> 8)));  /* 009d9a93 MOV byte ptr [ESP + 0xd],AH */
    c->r[1] = shr32_f(c, c->r[1], 0x18u);  /* 009d9a97 SHR ECX,0x18 */
    c->r[0] = shr32_f(c, c->r[0], 0x10u);  /* 009d9a9a SHR EAX,0x10 */
    wr8((c->r[4] + 0xfu), (uint8_t)((uint8_t)c->r[1]));  /* 009d9a9d MOV byte ptr [ESP + 0xf],CL */
    c->r[1] = rd32((c->r[4] + 0x4cu));  /* 009d9aa1 MOV ECX,dword ptr [ESP + 0x4c] */
    wr8((c->r[4] + 0xeu), (uint8_t)((uint8_t)c->r[0]));  /* 009d9aa5 MOV byte ptr [ESP + 0xe],AL */
    c->r[2] = rd32((c->r[4] + 0xcu));  /* 009d9aa9 MOV EDX,dword ptr [ESP + 0xc] */
    wr32(0xad18e8u, (uint32_t)(c->r[2]));  /* 009d9aad MOV dword ptr [0xad18e8],EDX */
    {   /* 009d9ab3 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x9d9ab8u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x9d9ab3u; recomp_jump(c, 0x9d9ab8u); return;
}
__attribute__((noinline)) void fn_009d9ab8(X86 *RECOMP_CTX c) {
    c->r[4] = c->r[5];  /* 009d9ab8 MOV ESP,EBP */
    {   /* 009d9aba POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d9abb RET */
}
__attribute__((noinline)) void fn_009d9ac0(X86 *RECOMP_CTX c) {
    {   /* 009d9ac0 PUSH 0xb4d780 */
        uint32_t v_ = 0xb4d780u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d9ac5 CALL dword ptr [0x9eb064] */
        uint32_t t_ = rd32(0x9eb064u);
        c->r[4] -= 4; wr32(c->r[4], 0x9d9acbu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x9d9ac5u; recomp_jump(c, 0x9d9acbu); return;
}
__attribute__((noinline)) void fn_009d9acb(X86 *RECOMP_CTX c) {
    {   /* 009d9acb PUSH 0x9e94e0 */
        uint32_t v_ = 0x9e94e0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d9ad0 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9d9ad5u);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9d9ad0u; recomp_jump(c, 0x9d9ad5u); return;
}
__attribute__((noinline)) void fn_009d9ad5(X86 *RECOMP_CTX c) {
    {   /* 009d9ad5 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d9ad6 RET */
}
__attribute__((noinline)) void fn_009d9ae0(X86 *RECOMP_CTX c) {
    {   /* 009d9ae0 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 009d9ae1 MOV EBP,ESP */
    {   /* 009d9ae3 AND ESP,0xfffffff0 */
        uint32_t r_ = (c->r[4] & 0xfffffff0u) & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 009d9ae6 SUB ESP,0x40 */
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
    c->r[0] = rd32(0xad3404u);  /* 009d9ae9 MOV EAX,dword ptr [0xad3404] */
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[0]));  /* 009d9aee MOV dword ptr [ESP + 0x3c],EAX */
    c->r[0] = 0xa4ef5cu;  /* 009d9af2 MOV EAX,0xa4ef5c */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 009d9af7 MOV dword ptr [ESP + 0x10],EAX */
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 009d9afb MOV ECX,dword ptr [ESP + 0x10] */
    wr8((c->r[4] + 0xcu), (uint8_t)((uint8_t)c->r[0]));  /* 009d9aff MOV byte ptr [ESP + 0xc],AL */
    wr8((c->r[4] + 0xdu), (uint8_t)((uint8_t)(c->r[0] >> 8)));  /* 009d9b03 MOV byte ptr [ESP + 0xd],AH */
    c->r[1] = shr32_f(c, c->r[1], 0x18u);  /* 009d9b07 SHR ECX,0x18 */
    c->r[0] = shr32_f(c, c->r[0], 0x10u);  /* 009d9b0a SHR EAX,0x10 */
    wr8((c->r[4] + 0xfu), (uint8_t)((uint8_t)c->r[1]));  /* 009d9b0d MOV byte ptr [ESP + 0xf],CL */
    c->r[1] = rd32((c->r[4] + 0x3cu));  /* 009d9b11 MOV ECX,dword ptr [ESP + 0x3c] */
    wr8((c->r[4] + 0xeu), (uint8_t)((uint8_t)c->r[0]));  /* 009d9b15 MOV byte ptr [ESP + 0xe],AL */
    c->r[2] = rd32((c->r[4] + 0xcu));  /* 009d9b19 MOV EDX,dword ptr [ESP + 0xc] */
    wr32(0xad18f8u, (uint32_t)(c->r[2]));  /* 009d9b1d MOV dword ptr [0xad18f8],EDX */
    {   /* 009d9b23 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x9d9b28u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x9d9b23u; recomp_jump(c, 0x9d9b28u); return;
}
__attribute__((noinline)) void fn_009d9b28(X86 *RECOMP_CTX c) {
    c->r[4] = c->r[5];  /* 009d9b28 MOV ESP,EBP */
    {   /* 009d9b2a POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d9b2b RET */
}
__attribute__((noinline)) void fn_009d9b30(X86 *RECOMP_CTX c) {
    {   /* 009d9b30 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 009d9b31 MOV EBP,ESP */
    {   /* 009d9b33 AND ESP,0xfffffff0 */
        uint32_t r_ = (c->r[4] & 0xfffffff0u) & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 009d9b36 SUB ESP,0x60 */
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
    c->r[0] = rd32(0xad3404u);  /* 009d9b39 MOV EAX,dword ptr [0xad3404] */
    wr32((c->r[4] + 0x5cu), (uint32_t)(c->r[0]));  /* 009d9b3e MOV dword ptr [ESP + 0x5c],EAX */
    c->r[0] = 0xa452d0u;  /* 009d9b42 MOV EAX,0xa452d0 */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 009d9b47 MOV dword ptr [ESP + 0x10],EAX */
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 009d9b4b MOV ECX,dword ptr [ESP + 0x10] */
    wr8((c->r[4] + 0xcu), (uint8_t)((uint8_t)c->r[0]));  /* 009d9b4f MOV byte ptr [ESP + 0xc],AL */
    wr8((c->r[4] + 0xdu), (uint8_t)((uint8_t)(c->r[0] >> 8)));  /* 009d9b53 MOV byte ptr [ESP + 0xd],AH */
    c->r[1] = shr32_f(c, c->r[1], 0x18u);  /* 009d9b57 SHR ECX,0x18 */
    c->r[0] = shr32_f(c, c->r[0], 0x10u);  /* 009d9b5a SHR EAX,0x10 */
    wr8((c->r[4] + 0xfu), (uint8_t)((uint8_t)c->r[1]));  /* 009d9b5d MOV byte ptr [ESP + 0xf],CL */
    c->r[1] = rd32((c->r[4] + 0x5cu));  /* 009d9b61 MOV ECX,dword ptr [ESP + 0x5c] */
    wr8((c->r[4] + 0xeu), (uint8_t)((uint8_t)c->r[0]));  /* 009d9b65 MOV byte ptr [ESP + 0xe],AL */
    c->r[2] = rd32((c->r[4] + 0xcu));  /* 009d9b69 MOV EDX,dword ptr [ESP + 0xc] */
    wr32(0xad1908u, (uint32_t)(c->r[2]));  /* 009d9b6d MOV dword ptr [0xad1908],EDX */
    {   /* 009d9b73 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x9d9b78u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x9d9b73u; recomp_jump(c, 0x9d9b78u); return;
}
__attribute__((noinline)) void fn_009d9b78(X86 *RECOMP_CTX c) {
    c->r[4] = c->r[5];  /* 009d9b78 MOV ESP,EBP */
    {   /* 009d9b7a POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d9b7b RET */
}
__attribute__((noinline)) void fn_009d9b80(X86 *RECOMP_CTX c) {
    {   /* 009d9b80 PUSH 0xb492f0 */
        uint32_t v_ = 0xb492f0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d9b85 PUSH 0xa4eff8 */
        uint32_t v_ = 0xa4eff8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4d804u;  /* 009d9b8a MOV ECX,0xb4d804 */
    {   /* 009d9b8f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d9b94u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9d9b8fu; recomp_jump(c, 0x9d9b94u); return;
}
__attribute__((noinline)) void fn_009d9b94(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d9b94 RET */
}
__attribute__((noinline)) void fn_009d9ba0(X86 *RECOMP_CTX c) {
    {   /* 009d9ba0 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 009d9ba1 MOV EBP,ESP */
    {   /* 009d9ba3 AND ESP,0xfffffff0 */
        uint32_t r_ = (c->r[4] & 0xfffffff0u) & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 009d9ba6 SUB ESP,0x60 */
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
    c->r[0] = rd32(0xad3404u);  /* 009d9ba9 MOV EAX,dword ptr [0xad3404] */
    wr32((c->r[4] + 0x5cu), (uint32_t)(c->r[0]));  /* 009d9bae MOV dword ptr [ESP + 0x5c],EAX */
    c->r[0] = 0xa4f01cu;  /* 009d9bb2 MOV EAX,0xa4f01c */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 009d9bb7 MOV dword ptr [ESP + 0x10],EAX */
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 009d9bbb MOV ECX,dword ptr [ESP + 0x10] */
    wr8((c->r[4] + 0xcu), (uint8_t)((uint8_t)c->r[0]));  /* 009d9bbf MOV byte ptr [ESP + 0xc],AL */
    wr8((c->r[4] + 0xdu), (uint8_t)((uint8_t)(c->r[0] >> 8)));  /* 009d9bc3 MOV byte ptr [ESP + 0xd],AH */
    c->r[1] = shr32_f(c, c->r[1], 0x18u);  /* 009d9bc7 SHR ECX,0x18 */
    c->r[0] = shr32_f(c, c->r[0], 0x10u);  /* 009d9bca SHR EAX,0x10 */
    wr8((c->r[4] + 0xfu), (uint8_t)((uint8_t)c->r[1]));  /* 009d9bcd MOV byte ptr [ESP + 0xf],CL */
    c->r[1] = rd32((c->r[4] + 0x5cu));  /* 009d9bd1 MOV ECX,dword ptr [ESP + 0x5c] */
    wr8((c->r[4] + 0xeu), (uint8_t)((uint8_t)c->r[0]));  /* 009d9bd5 MOV byte ptr [ESP + 0xe],AL */
    c->r[2] = rd32((c->r[4] + 0xcu));  /* 009d9bd9 MOV EDX,dword ptr [ESP + 0xc] */
    wr32(0xad1914u, (uint32_t)(c->r[2]));  /* 009d9bdd MOV dword ptr [0xad1914],EDX */
    {   /* 009d9be3 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x9d9be8u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x9d9be3u; recomp_jump(c, 0x9d9be8u); return;
}
__attribute__((noinline)) void fn_009d9be8(X86 *RECOMP_CTX c) {
    c->r[4] = c->r[5];  /* 009d9be8 MOV ESP,EBP */
    {   /* 009d9bea POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d9beb RET */
}
__attribute__((noinline)) void fn_009d9bf0(X86 *RECOMP_CTX c) {
    {   /* 009d9bf0 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 009d9bf1 MOV EBP,ESP */
    {   /* 009d9bf3 AND ESP,0xfffffff0 */
        uint32_t r_ = (c->r[4] & 0xfffffff0u) & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 009d9bf6 SUB ESP,0x70 */
        uint32_t a_ = c->r[4], b_ = 0x70u;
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
    c->r[0] = rd32(0xad3404u);  /* 009d9bf9 MOV EAX,dword ptr [0xad3404] */
    wr32((c->r[4] + 0x6cu), (uint32_t)(c->r[0]));  /* 009d9bfe MOV dword ptr [ESP + 0x6c],EAX */
    c->r[0] = 0xa4f134u;  /* 009d9c02 MOV EAX,0xa4f134 */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 009d9c07 MOV dword ptr [ESP + 0x10],EAX */
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 009d9c0b MOV ECX,dword ptr [ESP + 0x10] */
    wr8((c->r[4] + 0xcu), (uint8_t)((uint8_t)c->r[0]));  /* 009d9c0f MOV byte ptr [ESP + 0xc],AL */
    wr8((c->r[4] + 0xdu), (uint8_t)((uint8_t)(c->r[0] >> 8)));  /* 009d9c13 MOV byte ptr [ESP + 0xd],AH */
    c->r[1] = shr32_f(c, c->r[1], 0x18u);  /* 009d9c17 SHR ECX,0x18 */
    c->r[0] = shr32_f(c, c->r[0], 0x10u);  /* 009d9c1a SHR EAX,0x10 */
    wr8((c->r[4] + 0xfu), (uint8_t)((uint8_t)c->r[1]));  /* 009d9c1d MOV byte ptr [ESP + 0xf],CL */
    c->r[1] = rd32((c->r[4] + 0x6cu));  /* 009d9c21 MOV ECX,dword ptr [ESP + 0x6c] */
    wr8((c->r[4] + 0xeu), (uint8_t)((uint8_t)c->r[0]));  /* 009d9c25 MOV byte ptr [ESP + 0xe],AL */
    c->r[2] = rd32((c->r[4] + 0xcu));  /* 009d9c29 MOV EDX,dword ptr [ESP + 0xc] */
    wr32(0xad1920u, (uint32_t)(c->r[2]));  /* 009d9c2d MOV dword ptr [0xad1920],EDX */
    {   /* 009d9c33 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x9d9c38u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x9d9c33u; recomp_jump(c, 0x9d9c38u); return;
}
__attribute__((noinline)) void fn_009d9c38(X86 *RECOMP_CTX c) {
    c->r[4] = c->r[5];  /* 009d9c38 MOV ESP,EBP */
    {   /* 009d9c3a POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d9c3b RET */
}
__attribute__((noinline)) void fn_009d9c40(X86 *RECOMP_CTX c) {
    {   /* 009d9c40 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 009d9c41 MOV EBP,ESP */
    {   /* 009d9c43 AND ESP,0xfffffff0 */
        uint32_t r_ = (c->r[4] & 0xfffffff0u) & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 009d9c46 SUB ESP,0x80 */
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
    c->r[0] = rd32(0xad3404u);  /* 009d9c4c MOV EAX,dword ptr [0xad3404] */
    wr32((c->r[4] + 0x7cu), (uint32_t)(c->r[0]));  /* 009d9c51 MOV dword ptr [ESP + 0x7c],EAX */
    c->r[0] = 0xa4f1b0u;  /* 009d9c55 MOV EAX,0xa4f1b0 */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 009d9c5a MOV dword ptr [ESP + 0x10],EAX */
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 009d9c5e MOV ECX,dword ptr [ESP + 0x10] */
    wr8((c->r[4] + 0xcu), (uint8_t)((uint8_t)c->r[0]));  /* 009d9c62 MOV byte ptr [ESP + 0xc],AL */
    wr8((c->r[4] + 0xdu), (uint8_t)((uint8_t)(c->r[0] >> 8)));  /* 009d9c66 MOV byte ptr [ESP + 0xd],AH */
    c->r[1] = shr32_f(c, c->r[1], 0x18u);  /* 009d9c6a SHR ECX,0x18 */
    c->r[0] = shr32_f(c, c->r[0], 0x10u);  /* 009d9c6d SHR EAX,0x10 */
    wr8((c->r[4] + 0xfu), (uint8_t)((uint8_t)c->r[1]));  /* 009d9c70 MOV byte ptr [ESP + 0xf],CL */
    c->r[1] = rd32((c->r[4] + 0x7cu));  /* 009d9c74 MOV ECX,dword ptr [ESP + 0x7c] */
    wr8((c->r[4] + 0xeu), (uint8_t)((uint8_t)c->r[0]));  /* 009d9c78 MOV byte ptr [ESP + 0xe],AL */
    c->r[2] = rd32((c->r[4] + 0xcu));  /* 009d9c7c MOV EDX,dword ptr [ESP + 0xc] */
    wr32(0xad192cu, (uint32_t)(c->r[2]));  /* 009d9c80 MOV dword ptr [0xad192c],EDX */
    {   /* 009d9c86 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x9d9c8bu);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x9d9c86u; recomp_jump(c, 0x9d9c8bu); return;
}
__attribute__((noinline)) void fn_009d9c8b(X86 *RECOMP_CTX c) {
    c->r[4] = c->r[5];  /* 009d9c8b MOV ESP,EBP */
    {   /* 009d9c8d POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d9c8e RET */
}
__attribute__((noinline)) void fn_009d9c90(X86 *RECOMP_CTX c) {
    {   /* 009d9c90 PUSH 0x50 */
        uint32_t v_ = 0x50u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d9c92 PUSH 0xff */
        uint32_t v_ = 0xffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d9c97 PUSH 0xc8 */
        uint32_t v_ = 0xc8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d9c9c PUSH 0xc8 */
        uint32_t v_ = 0xc8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d9ca1 CALL 0x756f70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d9ca6u);
        recomp_call(c, 0x756f70u);
    }
    c->eip = 0x9d9ca1u; recomp_jump(c, 0x9d9ca6u); return;
}
__attribute__((noinline)) void fn_009d9ca6(X86 *RECOMP_CTX c) {
    {   /* 009d9ca6 ADD ESP,0x10 */
        uint32_t a_ = c->r[4], b_ = 0x10u;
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
    wr32(0xb4d828u, (uint32_t)(c->r[0]));  /* 009d9ca9 MOV dword ptr [0xb4d828],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d9cae RET */
}
__attribute__((noinline)) void fn_009d9cb0(X86 *RECOMP_CTX c) {
    {   /* 009d9cb0 PUSH 0x96 */
        uint32_t v_ = 0x96u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d9cb5 PUSH 0xc8 */
        uint32_t v_ = 0xc8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d9cba PUSH 0xff */
        uint32_t v_ = 0xffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d9cbf PUSH 0xc8 */
        uint32_t v_ = 0xc8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d9cc4 CALL 0x756f70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d9cc9u);
        recomp_call(c, 0x756f70u);
    }
    c->eip = 0x9d9cc4u; recomp_jump(c, 0x9d9cc9u); return;
}
__attribute__((noinline)) void fn_009d9cc9(X86 *RECOMP_CTX c) {
    {   /* 009d9cc9 ADD ESP,0x10 */
        uint32_t a_ = c->r[4], b_ = 0x10u;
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
    wr32(0xb4d824u, (uint32_t)(c->r[0]));  /* 009d9ccc MOV dword ptr [0xb4d824],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d9cd1 RET */
}
__attribute__((noinline)) void fn_009d9ce0(X86 *RECOMP_CTX c) {
    {   /* 009d9ce0 PUSH 0x8c */
        uint32_t v_ = 0x8cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d9ce5 PUSH 0x8c */
        uint32_t v_ = 0x8cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d9cea PUSH 0xf0 */
        uint32_t v_ = 0xf0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d9cef PUSH 0x8c */
        uint32_t v_ = 0x8cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d9cf4 CALL 0x756f70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d9cf9u);
        recomp_call(c, 0x756f70u);
    }
    c->eip = 0x9d9cf4u; recomp_jump(c, 0x9d9cf9u); return;
}
__attribute__((noinline)) void fn_009d9cf9(X86 *RECOMP_CTX c) {
    {   /* 009d9cf9 ADD ESP,0x10 */
        uint32_t a_ = c->r[4], b_ = 0x10u;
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
    wr32(0xb4d834u, (uint32_t)(c->r[0]));  /* 009d9cfc MOV dword ptr [0xb4d834],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d9d01 RET */
}
__attribute__((noinline)) void fn_009d9d10(X86 *RECOMP_CTX c) {
    {   /* 009d9d10 PUSH 0x8c */
        uint32_t v_ = 0x8cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d9d15 PUSH 0x46 */
        uint32_t v_ = 0x46u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d9d17 PUSH 0xc8 */
        uint32_t v_ = 0xc8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d9d1c PUSH 0x46 */
        uint32_t v_ = 0x46u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d9d1e CALL 0x756f70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d9d23u);
        recomp_call(c, 0x756f70u);
    }
    c->eip = 0x9d9d1eu; recomp_jump(c, 0x9d9d23u); return;
}
__attribute__((noinline)) void fn_009d9d23(X86 *RECOMP_CTX c) {
    {   /* 009d9d23 ADD ESP,0x10 */
        uint32_t a_ = c->r[4], b_ = 0x10u;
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
    wr32(0xb4d830u, (uint32_t)(c->r[0]));  /* 009d9d26 MOV dword ptr [0xb4d830],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d9d2b RET */
}
__attribute__((noinline)) void fn_009d9d30(X86 *RECOMP_CTX c) {
    {   /* 009d9d30 PUSH 0xff */
        uint32_t v_ = 0xffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d9d35 PUSH 0xf0 */
        uint32_t v_ = 0xf0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d9d3a PUSH 0xf0 */
        uint32_t v_ = 0xf0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d9d3f PUSH 0xf0 */
        uint32_t v_ = 0xf0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d9d44 CALL 0x756f70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d9d49u);
        recomp_call(c, 0x756f70u);
    }
    c->eip = 0x9d9d44u; recomp_jump(c, 0x9d9d49u); return;
}
__attribute__((noinline)) void fn_009d9d49(X86 *RECOMP_CTX c) {
    {   /* 009d9d49 ADD ESP,0x10 */
        uint32_t a_ = c->r[4], b_ = 0x10u;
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
    wr32(0xb4d840u, (uint32_t)(c->r[0]));  /* 009d9d4c MOV dword ptr [0xb4d840],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d9d51 RET */
}
__attribute__((noinline)) void fn_009d9d60(X86 *RECOMP_CTX c) {
    {   /* 009d9d60 PUSH 0xff */
        uint32_t v_ = 0xffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d9d65 PUSH 0x78 */
        uint32_t v_ = 0x78u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d9d67 PUSH 0x78 */
        uint32_t v_ = 0x78u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d9d69 PUSH 0x78 */
        uint32_t v_ = 0x78u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d9d6b CALL 0x756f70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d9d70u);
        recomp_call(c, 0x756f70u);
    }
    c->eip = 0x9d9d6bu; recomp_jump(c, 0x9d9d70u); return;
}
__attribute__((noinline)) void fn_009d9d70(X86 *RECOMP_CTX c) {
    {   /* 009d9d70 ADD ESP,0x10 */
        uint32_t a_ = c->r[4], b_ = 0x10u;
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
    wr32(0xb4d83cu, (uint32_t)(c->r[0]));  /* 009d9d73 MOV dword ptr [0xb4d83c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d9d78 RET */
}
__attribute__((noinline)) void fn_009d9d80(X86 *RECOMP_CTX c) {
    {   /* 009d9d80 PUSH 0xc8 */
        uint32_t v_ = 0xc8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d9d85 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d9d87 PUSH 0xc8 */
        uint32_t v_ = 0xc8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d9d8c PUSH 0xf0 */
        uint32_t v_ = 0xf0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d9d91 CALL 0x756f70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d9d96u);
        recomp_call(c, 0x756f70u);
    }
    c->eip = 0x9d9d91u; recomp_jump(c, 0x9d9d96u); return;
}
__attribute__((noinline)) void fn_009d9d96(X86 *RECOMP_CTX c) {
    {   /* 009d9d96 ADD ESP,0x10 */
        uint32_t a_ = c->r[4], b_ = 0x10u;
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
    wr32(0xb4d84cu, (uint32_t)(c->r[0]));  /* 009d9d99 MOV dword ptr [0xb4d84c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d9d9e RET */
}
__attribute__((noinline)) void fn_009d9da0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb4d0fcu);  /* 009d9da0 MOV EAX,dword ptr [0xb4d0fc] */
    wr32(0xad194cu, (uint32_t)(c->r[0]));  /* 009d9da5 MOV dword ptr [0xad194c],EAX */
    wr32(0xb4d0fcu, (uint32_t)(0xad1948u));  /* 009d9daa MOV dword ptr [0xb4d0fc],0xad1948 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d9db4 RET */
}
__attribute__((noinline)) void fn_009d9dc0(X86 *RECOMP_CTX c) {
    {   /* 009d9dc0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d9dc2 PUSH 0x11 */
        uint32_t v_ = 0x11u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d9dc4 PUSH 0xa4f9a0 */
        uint32_t v_ = 0xa4f9a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d9dc9 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d9dcb PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d9dcd PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d9dcf PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d9dd1 PUSH 0xc4 */
        uint32_t v_ = 0xc4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d9dd6 PUSH 0xb4eb48 */
        uint32_t v_ = 0xb4eb48u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d9ddb PUSH 0xa3f338 */
        uint32_t v_ = 0xa3f338u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4d864u;  /* 009d9de0 MOV ECX,0xb4d864 */
    {   /* 009d9de5 CALL 0x7fefb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d9deau);
        recomp_call(c, 0x7fefb0u);
    }
    c->eip = 0x9d9de5u; recomp_jump(c, 0x9d9deau); return;
}
__attribute__((noinline)) void fn_009d9dea(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d9dea RET */
}
__attribute__((noinline)) void fn_009d9df0(X86 *RECOMP_CTX c) {
    {   /* 009d9df0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d9df2 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d9df4 PUSH 0xa4fc10 */
        uint32_t v_ = 0xa4fc10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d9df9 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d9dfb PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d9dfd PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d9dff PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d9e01 PUSH 0x68 */
        uint32_t v_ = 0x68u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d9e03 PUSH 0xb4eb48 */
        uint32_t v_ = 0xb4eb48u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d9e08 PUSH 0xa4fc60 */
        uint32_t v_ = 0xa4fc60u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4d888u;  /* 009d9e0d MOV ECX,0xb4d888 */
    {   /* 009d9e12 CALL 0x7fefb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d9e17u);
        recomp_call(c, 0x7fefb0u);
    }
    c->eip = 0x9d9e12u; recomp_jump(c, 0x9d9e17u); return;
}
__attribute__((noinline)) void fn_009d9e17(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d9e17 RET */
}
__attribute__((noinline)) void fn_009d9e20(X86 *RECOMP_CTX c) {
    {   /* 009d9e20 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d9e22 PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d9e24 PUSH 0xad1960 */
        uint32_t v_ = 0xad1960u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d9e29 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d9e2b PUSH 0xa4fcc4 */
        uint32_t v_ = 0xa4fcc4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d9e30 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d9e32 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d9e34 PUSH 0x28 */
        uint32_t v_ = 0x28u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d9e36 PUSH 0xb4eaac */
        uint32_t v_ = 0xb4eaacu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d9e3b PUSH 0xa4ac1c */
        uint32_t v_ = 0xa4ac1cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4d8acu;  /* 009d9e40 MOV ECX,0xb4d8ac */
    {   /* 009d9e45 CALL 0x7fefb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d9e4au);
        recomp_call(c, 0x7fefb0u);
    }
    c->eip = 0x9d9e45u; recomp_jump(c, 0x9d9e4au); return;
}
__attribute__((noinline)) void fn_009d9e4a(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d9e4a RET */
}
__attribute__((noinline)) void fn_009d9e50(X86 *RECOMP_CTX c) {
    {   /* 009d9e50 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d9e52 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d9e54 PUSH 0xa4fdb0 */
        uint32_t v_ = 0xa4fdb0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d9e59 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d9e5b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d9e5d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d9e5f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d9e61 PUSH 0x18 */
        uint32_t v_ = 0x18u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d9e63 PUSH 0xb4eaac */
        uint32_t v_ = 0xb4eaacu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d9e68 PUSH 0xa4fe10 */
        uint32_t v_ = 0xa4fe10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4d8d0u;  /* 009d9e6d MOV ECX,0xb4d8d0 */
    {   /* 009d9e72 CALL 0x7fefb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d9e77u);
        recomp_call(c, 0x7fefb0u);
    }
    c->eip = 0x9d9e72u; recomp_jump(c, 0x9d9e77u); return;
}
__attribute__((noinline)) void fn_009d9e77(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d9e77 RET */
}
__attribute__((noinline)) void fn_009d9e80(X86 *RECOMP_CTX c) {
    {   /* 009d9e80 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d9e85u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9d9e80u; recomp_jump(c, 0x9d9e85u); return;
}
__attribute__((noinline)) void fn_009d9e85(X86 *RECOMP_CTX c) {
    wr32(0xb4d918u, (uint32_t)(c->r[0]));  /* 009d9e85 MOV dword ptr [0xb4d918],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d9e8a RET */
}
__attribute__((noinline)) void fn_009d9e90(X86 *RECOMP_CTX c) {
    {   /* 009d9e90 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d9e95u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9d9e90u; recomp_jump(c, 0x9d9e95u); return;
}
__attribute__((noinline)) void fn_009d9e95(X86 *RECOMP_CTX c) {
    wr32(0xb4d8fcu, (uint32_t)(c->r[0]));  /* 009d9e95 MOV dword ptr [0xb4d8fc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d9e9a RET */
}
__attribute__((noinline)) void fn_009d9ea0(X86 *RECOMP_CTX c) {
    {   /* 009d9ea0 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d9ea5u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9d9ea0u; recomp_jump(c, 0x9d9ea5u); return;
}
__attribute__((noinline)) void fn_009d9ea5(X86 *RECOMP_CTX c) {
    wr32(0xb4d914u, (uint32_t)(c->r[0]));  /* 009d9ea5 MOV dword ptr [0xb4d914],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d9eaa RET */
}
__attribute__((noinline)) void fn_009d9eb0(X86 *RECOMP_CTX c) {
    {   /* 009d9eb0 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d9eb5u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9d9eb0u; recomp_jump(c, 0x9d9eb5u); return;
}
__attribute__((noinline)) void fn_009d9eb5(X86 *RECOMP_CTX c) {
    wr32(0xb4d944u, (uint32_t)(c->r[0]));  /* 009d9eb5 MOV dword ptr [0xb4d944],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d9eba RET */
}
__attribute__((noinline)) void fn_009d9ec0(X86 *RECOMP_CTX c) {
    {   /* 009d9ec0 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d9ec5u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9d9ec0u; recomp_jump(c, 0x9d9ec5u); return;
}
__attribute__((noinline)) void fn_009d9ec5(X86 *RECOMP_CTX c) {
    wr32(0xb4d920u, (uint32_t)(c->r[0]));  /* 009d9ec5 MOV dword ptr [0xb4d920],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d9eca RET */
}
__attribute__((noinline)) void fn_009d9ed0(X86 *RECOMP_CTX c) {
    {   /* 009d9ed0 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d9ed5u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9d9ed0u; recomp_jump(c, 0x9d9ed5u); return;
}
__attribute__((noinline)) void fn_009d9ed5(X86 *RECOMP_CTX c) {
    wr32(0xb4d8f8u, (uint32_t)(c->r[0]));  /* 009d9ed5 MOV dword ptr [0xb4d8f8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d9eda RET */
}
__attribute__((noinline)) void fn_009d9ee0(X86 *RECOMP_CTX c) {
    {   /* 009d9ee0 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d9ee5u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9d9ee0u; recomp_jump(c, 0x9d9ee5u); return;
}
__attribute__((noinline)) void fn_009d9ee5(X86 *RECOMP_CTX c) {
    wr32(0xb4d950u, (uint32_t)(c->r[0]));  /* 009d9ee5 MOV dword ptr [0xb4d950],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d9eea RET */
}
__attribute__((noinline)) void fn_009d9ef0(X86 *RECOMP_CTX c) {
    {   /* 009d9ef0 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d9ef5u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9d9ef0u; recomp_jump(c, 0x9d9ef5u); return;
}
__attribute__((noinline)) void fn_009d9ef5(X86 *RECOMP_CTX c) {
    wr32(0xb4d904u, (uint32_t)(c->r[0]));  /* 009d9ef5 MOV dword ptr [0xb4d904],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d9efa RET */
}
__attribute__((noinline)) void fn_009d9f00(X86 *RECOMP_CTX c) {
    {   /* 009d9f00 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d9f05u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9d9f00u; recomp_jump(c, 0x9d9f05u); return;
}
__attribute__((noinline)) void fn_009d9f05(X86 *RECOMP_CTX c) {
    wr32(0xb4d90cu, (uint32_t)(c->r[0]));  /* 009d9f05 MOV dword ptr [0xb4d90c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d9f0a RET */
}
__attribute__((noinline)) void fn_009d9f10(X86 *RECOMP_CTX c) {
    {   /* 009d9f10 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d9f15u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9d9f10u; recomp_jump(c, 0x9d9f15u); return;
}
__attribute__((noinline)) void fn_009d9f15(X86 *RECOMP_CTX c) {
    wr32(0xb4d954u, (uint32_t)(c->r[0]));  /* 009d9f15 MOV dword ptr [0xb4d954],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d9f1a RET */
}
__attribute__((noinline)) void fn_009d9f20(X86 *RECOMP_CTX c) {
    {   /* 009d9f20 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d9f25u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9d9f20u; recomp_jump(c, 0x9d9f25u); return;
}
__attribute__((noinline)) void fn_009d9f25(X86 *RECOMP_CTX c) {
    wr32(0xb4d934u, (uint32_t)(c->r[0]));  /* 009d9f25 MOV dword ptr [0xb4d934],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d9f2a RET */
}
__attribute__((noinline)) void fn_009d9f30(X86 *RECOMP_CTX c) {
    {   /* 009d9f30 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d9f35u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9d9f30u; recomp_jump(c, 0x9d9f35u); return;
}
__attribute__((noinline)) void fn_009d9f35(X86 *RECOMP_CTX c) {
    wr32(0xb4d908u, (uint32_t)(c->r[0]));  /* 009d9f35 MOV dword ptr [0xb4d908],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d9f3a RET */
}
__attribute__((noinline)) void fn_009d9f40(X86 *RECOMP_CTX c) {
    {   /* 009d9f40 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d9f45u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9d9f40u; recomp_jump(c, 0x9d9f45u); return;
}
__attribute__((noinline)) void fn_009d9f45(X86 *RECOMP_CTX c) {
    wr32(0xb4d94cu, (uint32_t)(c->r[0]));  /* 009d9f45 MOV dword ptr [0xb4d94c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d9f4a RET */
}
__attribute__((noinline)) void fn_009d9f50(X86 *RECOMP_CTX c) {
    {   /* 009d9f50 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d9f55u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9d9f50u; recomp_jump(c, 0x9d9f55u); return;
}
__attribute__((noinline)) void fn_009d9f55(X86 *RECOMP_CTX c) {
    wr32(0xb4d900u, (uint32_t)(c->r[0]));  /* 009d9f55 MOV dword ptr [0xb4d900],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d9f5a RET */
}
__attribute__((noinline)) void fn_009d9f60(X86 *RECOMP_CTX c) {
    {   /* 009d9f60 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d9f65u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9d9f60u; recomp_jump(c, 0x9d9f65u); return;
}
__attribute__((noinline)) void fn_009d9f65(X86 *RECOMP_CTX c) {
    wr32(0xb4d91cu, (uint32_t)(c->r[0]));  /* 009d9f65 MOV dword ptr [0xb4d91c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d9f6a RET */
}
__attribute__((noinline)) void fn_009d9f70(X86 *RECOMP_CTX c) {
    {   /* 009d9f70 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d9f75u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9d9f70u; recomp_jump(c, 0x9d9f75u); return;
}
__attribute__((noinline)) void fn_009d9f75(X86 *RECOMP_CTX c) {
    wr32(0xb4d92cu, (uint32_t)(c->r[0]));  /* 009d9f75 MOV dword ptr [0xb4d92c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d9f7a RET */
}
__attribute__((noinline)) void fn_009d9f80(X86 *RECOMP_CTX c) {
    {   /* 009d9f80 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d9f85u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9d9f80u; recomp_jump(c, 0x9d9f85u); return;
}
__attribute__((noinline)) void fn_009d9f85(X86 *RECOMP_CTX c) {
    wr32(0xb4d928u, (uint32_t)(c->r[0]));  /* 009d9f85 MOV dword ptr [0xb4d928],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d9f8a RET */
}
__attribute__((noinline)) void fn_009d9f90(X86 *RECOMP_CTX c) {
    {   /* 009d9f90 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d9f95u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9d9f90u; recomp_jump(c, 0x9d9f95u); return;
}
__attribute__((noinline)) void fn_009d9f95(X86 *RECOMP_CTX c) {
    wr32(0xb4d930u, (uint32_t)(c->r[0]));  /* 009d9f95 MOV dword ptr [0xb4d930],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d9f9a RET */
}
__attribute__((noinline)) void fn_009d9fa0(X86 *RECOMP_CTX c) {
    {   /* 009d9fa0 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d9fa5u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9d9fa0u; recomp_jump(c, 0x9d9fa5u); return;
}
__attribute__((noinline)) void fn_009d9fa5(X86 *RECOMP_CTX c) {
    wr32(0xb4d924u, (uint32_t)(c->r[0]));  /* 009d9fa5 MOV dword ptr [0xb4d924],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d9faa RET */
}
__attribute__((noinline)) void fn_009d9fb0(X86 *RECOMP_CTX c) {
    {   /* 009d9fb0 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d9fb5u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9d9fb0u; recomp_jump(c, 0x9d9fb5u); return;
}
__attribute__((noinline)) void fn_009d9fb5(X86 *RECOMP_CTX c) {
    wr32(0xb4d910u, (uint32_t)(c->r[0]));  /* 009d9fb5 MOV dword ptr [0xb4d910],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d9fba RET */
}
__attribute__((noinline)) void fn_009d9fc0(X86 *RECOMP_CTX c) {
    {   /* 009d9fc0 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9d9fc5u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9d9fc0u; recomp_jump(c, 0x9d9fc5u); return;
}
__attribute__((noinline)) void fn_009d9fc5(X86 *RECOMP_CTX c) {
    wr32(0xb4d938u, (uint32_t)(c->r[0]));  /* 009d9fc5 MOV dword ptr [0xb4d938],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009d9fca RET */
}
__attribute__((noinline)) void fn_009d9fd0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb4d948u;  /* 009d9fd0 MOV ECX,0xb4d948 */
    c->eip = 0x9d9fd5u; recomp_jump(c, 0x6f0c20u); return;  /* 009d9fd5 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009d9fe0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb4d8f4u;  /* 009d9fe0 MOV ECX,0xb4d8f4 */
    c->eip = 0x9d9fe5u; recomp_jump(c, 0x721d00u); return;  /* 009d9fe5 JMP 0x721d00 */
}
__attribute__((noinline)) void fn_009d9ff0(X86 *RECOMP_CTX c) {
    {   /* 009d9ff0 PUSH 0xb4bd74 */
        uint32_t v_ = 0xb4bd74u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009d9ff5 PUSH 0xa4fec4 */
        uint32_t v_ = 0xa4fec4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4d93cu;  /* 009d9ffa MOV ECX,0xb4d93c */
    {   /* 009d9fff CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9da004u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9d9fffu; recomp_jump(c, 0x9da004u); return;
}
__attribute__((noinline)) void fn_009da004(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009da004 RET */
}
__attribute__((noinline)) void fn_009da010(X86 *RECOMP_CTX c) {
    {   /* 009da010 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9da015u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9da010u; recomp_jump(c, 0x9da015u); return;
}
__attribute__((noinline)) void fn_009da015(X86 *RECOMP_CTX c) {
    wr32(0xb4d97cu, (uint32_t)(c->r[0]));  /* 009da015 MOV dword ptr [0xb4d97c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009da01a RET */
}
__attribute__((noinline)) void fn_009da020(X86 *RECOMP_CTX c) {
    {   /* 009da020 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9da025u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9da020u; recomp_jump(c, 0x9da025u); return;
}
__attribute__((noinline)) void fn_009da025(X86 *RECOMP_CTX c) {
    wr32(0xb4d960u, (uint32_t)(c->r[0]));  /* 009da025 MOV dword ptr [0xb4d960],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009da02a RET */
}
__attribute__((noinline)) void fn_009da030(X86 *RECOMP_CTX c) {
    {   /* 009da030 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9da035u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9da030u; recomp_jump(c, 0x9da035u); return;
}
__attribute__((noinline)) void fn_009da035(X86 *RECOMP_CTX c) {
    wr32(0xb4d978u, (uint32_t)(c->r[0]));  /* 009da035 MOV dword ptr [0xb4d978],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009da03a RET */
}
__attribute__((noinline)) void fn_009da040(X86 *RECOMP_CTX c) {
    {   /* 009da040 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9da045u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9da040u; recomp_jump(c, 0x9da045u); return;
}
__attribute__((noinline)) void fn_009da045(X86 *RECOMP_CTX c) {
    wr32(0xb4d9a8u, (uint32_t)(c->r[0]));  /* 009da045 MOV dword ptr [0xb4d9a8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009da04a RET */
}
__attribute__((noinline)) void fn_009da050(X86 *RECOMP_CTX c) {
    {   /* 009da050 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9da055u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9da050u; recomp_jump(c, 0x9da055u); return;
}
__attribute__((noinline)) void fn_009da055(X86 *RECOMP_CTX c) {
    wr32(0xb4d984u, (uint32_t)(c->r[0]));  /* 009da055 MOV dword ptr [0xb4d984],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009da05a RET */
}
__attribute__((noinline)) void fn_009da060(X86 *RECOMP_CTX c) {
    {   /* 009da060 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9da065u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9da060u; recomp_jump(c, 0x9da065u); return;
}
__attribute__((noinline)) void fn_009da065(X86 *RECOMP_CTX c) {
    wr32(0xb4d95cu, (uint32_t)(c->r[0]));  /* 009da065 MOV dword ptr [0xb4d95c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009da06a RET */
}
__attribute__((noinline)) void fn_009da070(X86 *RECOMP_CTX c) {
    {   /* 009da070 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9da075u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9da070u; recomp_jump(c, 0x9da075u); return;
}
__attribute__((noinline)) void fn_009da075(X86 *RECOMP_CTX c) {
    wr32(0xb4d9b4u, (uint32_t)(c->r[0]));  /* 009da075 MOV dword ptr [0xb4d9b4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009da07a RET */
}
__attribute__((noinline)) void fn_009da080(X86 *RECOMP_CTX c) {
    {   /* 009da080 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9da085u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9da080u; recomp_jump(c, 0x9da085u); return;
}
__attribute__((noinline)) void fn_009da085(X86 *RECOMP_CTX c) {
    wr32(0xb4d968u, (uint32_t)(c->r[0]));  /* 009da085 MOV dword ptr [0xb4d968],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009da08a RET */
}
__attribute__((noinline)) void fn_009da090(X86 *RECOMP_CTX c) {
    {   /* 009da090 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9da095u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9da090u; recomp_jump(c, 0x9da095u); return;
}
__attribute__((noinline)) void fn_009da095(X86 *RECOMP_CTX c) {
    wr32(0xb4d970u, (uint32_t)(c->r[0]));  /* 009da095 MOV dword ptr [0xb4d970],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009da09a RET */
}
__attribute__((noinline)) void fn_009da0a0(X86 *RECOMP_CTX c) {
    {   /* 009da0a0 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9da0a5u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9da0a0u; recomp_jump(c, 0x9da0a5u); return;
}
__attribute__((noinline)) void fn_009da0a5(X86 *RECOMP_CTX c) {
    wr32(0xb4d9b8u, (uint32_t)(c->r[0]));  /* 009da0a5 MOV dword ptr [0xb4d9b8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009da0aa RET */
}
__attribute__((noinline)) void fn_009da0b0(X86 *RECOMP_CTX c) {
    {   /* 009da0b0 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9da0b5u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9da0b0u; recomp_jump(c, 0x9da0b5u); return;
}
__attribute__((noinline)) void fn_009da0b5(X86 *RECOMP_CTX c) {
    wr32(0xb4d998u, (uint32_t)(c->r[0]));  /* 009da0b5 MOV dword ptr [0xb4d998],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009da0ba RET */
}
__attribute__((noinline)) void fn_009da0c0(X86 *RECOMP_CTX c) {
    {   /* 009da0c0 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9da0c5u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9da0c0u; recomp_jump(c, 0x9da0c5u); return;
}
__attribute__((noinline)) void fn_009da0c5(X86 *RECOMP_CTX c) {
    wr32(0xb4d96cu, (uint32_t)(c->r[0]));  /* 009da0c5 MOV dword ptr [0xb4d96c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009da0ca RET */
}
__attribute__((noinline)) void fn_009da0d0(X86 *RECOMP_CTX c) {
    {   /* 009da0d0 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9da0d5u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9da0d0u; recomp_jump(c, 0x9da0d5u); return;
}
__attribute__((noinline)) void fn_009da0d5(X86 *RECOMP_CTX c) {
    wr32(0xb4d9b0u, (uint32_t)(c->r[0]));  /* 009da0d5 MOV dword ptr [0xb4d9b0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009da0da RET */
}
__attribute__((noinline)) void fn_009da0e0(X86 *RECOMP_CTX c) {
    {   /* 009da0e0 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9da0e5u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9da0e0u; recomp_jump(c, 0x9da0e5u); return;
}
__attribute__((noinline)) void fn_009da0e5(X86 *RECOMP_CTX c) {
    wr32(0xb4d964u, (uint32_t)(c->r[0]));  /* 009da0e5 MOV dword ptr [0xb4d964],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009da0ea RET */
}
__attribute__((noinline)) void fn_009da0f0(X86 *RECOMP_CTX c) {
    {   /* 009da0f0 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9da0f5u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9da0f0u; recomp_jump(c, 0x9da0f5u); return;
}
__attribute__((noinline)) void fn_009da0f5(X86 *RECOMP_CTX c) {
    wr32(0xb4d980u, (uint32_t)(c->r[0]));  /* 009da0f5 MOV dword ptr [0xb4d980],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009da0fa RET */
}
__attribute__((noinline)) void fn_009da100(X86 *RECOMP_CTX c) {
    {   /* 009da100 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9da105u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9da100u; recomp_jump(c, 0x9da105u); return;
}
__attribute__((noinline)) void fn_009da105(X86 *RECOMP_CTX c) {
    wr32(0xb4d990u, (uint32_t)(c->r[0]));  /* 009da105 MOV dword ptr [0xb4d990],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009da10a RET */
}
__attribute__((noinline)) void fn_009da110(X86 *RECOMP_CTX c) {
    {   /* 009da110 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9da115u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9da110u; recomp_jump(c, 0x9da115u); return;
}
__attribute__((noinline)) void fn_009da115(X86 *RECOMP_CTX c) {
    wr32(0xb4d98cu, (uint32_t)(c->r[0]));  /* 009da115 MOV dword ptr [0xb4d98c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009da11a RET */
}
__attribute__((noinline)) void fn_009da120(X86 *RECOMP_CTX c) {
    {   /* 009da120 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9da125u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9da120u; recomp_jump(c, 0x9da125u); return;
}
__attribute__((noinline)) void fn_009da125(X86 *RECOMP_CTX c) {
    wr32(0xb4d994u, (uint32_t)(c->r[0]));  /* 009da125 MOV dword ptr [0xb4d994],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009da12a RET */
}
__attribute__((noinline)) void fn_009da130(X86 *RECOMP_CTX c) {
    {   /* 009da130 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9da135u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9da130u; recomp_jump(c, 0x9da135u); return;
}
__attribute__((noinline)) void fn_009da135(X86 *RECOMP_CTX c) {
    wr32(0xb4d988u, (uint32_t)(c->r[0]));  /* 009da135 MOV dword ptr [0xb4d988],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009da13a RET */
}
__attribute__((noinline)) void fn_009da140(X86 *RECOMP_CTX c) {
    {   /* 009da140 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9da145u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9da140u; recomp_jump(c, 0x9da145u); return;
}
__attribute__((noinline)) void fn_009da145(X86 *RECOMP_CTX c) {
    wr32(0xb4d974u, (uint32_t)(c->r[0]));  /* 009da145 MOV dword ptr [0xb4d974],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009da14a RET */
}
__attribute__((noinline)) void fn_009da150(X86 *RECOMP_CTX c) {
    {   /* 009da150 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9da155u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9da150u; recomp_jump(c, 0x9da155u); return;
}
__attribute__((noinline)) void fn_009da155(X86 *RECOMP_CTX c) {
    wr32(0xb4d99cu, (uint32_t)(c->r[0]));  /* 009da155 MOV dword ptr [0xb4d99c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009da15a RET */
}
__attribute__((noinline)) void fn_009da160(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb4d9acu;  /* 009da160 MOV ECX,0xb4d9ac */
    c->eip = 0x9da165u; recomp_jump(c, 0x6f0c20u); return;  /* 009da165 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009da170(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb4d958u;  /* 009da170 MOV ECX,0xb4d958 */
    c->eip = 0x9da175u; recomp_jump(c, 0x721d00u); return;  /* 009da175 JMP 0x721d00 */
}
__attribute__((noinline)) void fn_009da180(X86 *RECOMP_CTX c) {
    {   /* 009da180 PUSH 0xae7d38 */
        uint32_t v_ = 0xae7d38u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009da185 PUSH 0xa4ff64 */
        uint32_t v_ = 0xa4ff64u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4d9a0u;  /* 009da18a MOV ECX,0xb4d9a0 */
    {   /* 009da18f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9da194u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9da18fu; recomp_jump(c, 0x9da194u); return;
}
__attribute__((noinline)) void fn_009da194(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009da194 RET */
}
__attribute__((noinline)) void fn_009da1a0(X86 *RECOMP_CTX c) {
    {   /* 009da1a0 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9da1a5u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9da1a0u; recomp_jump(c, 0x9da1a5u); return;
}
__attribute__((noinline)) void fn_009da1a5(X86 *RECOMP_CTX c) {
    wr32(0xb4d9e0u, (uint32_t)(c->r[0]));  /* 009da1a5 MOV dword ptr [0xb4d9e0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009da1aa RET */
}
__attribute__((noinline)) void fn_009da1b0(X86 *RECOMP_CTX c) {
    {   /* 009da1b0 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9da1b5u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9da1b0u; recomp_jump(c, 0x9da1b5u); return;
}
__attribute__((noinline)) void fn_009da1b5(X86 *RECOMP_CTX c) {
    wr32(0xb4d9c4u, (uint32_t)(c->r[0]));  /* 009da1b5 MOV dword ptr [0xb4d9c4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009da1ba RET */
}
__attribute__((noinline)) void fn_009da1c0(X86 *RECOMP_CTX c) {
    {   /* 009da1c0 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9da1c5u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9da1c0u; recomp_jump(c, 0x9da1c5u); return;
}
__attribute__((noinline)) void fn_009da1c5(X86 *RECOMP_CTX c) {
    wr32(0xb4d9dcu, (uint32_t)(c->r[0]));  /* 009da1c5 MOV dword ptr [0xb4d9dc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009da1ca RET */
}
__attribute__((noinline)) void fn_009da1d0(X86 *RECOMP_CTX c) {
    {   /* 009da1d0 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9da1d5u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9da1d0u; recomp_jump(c, 0x9da1d5u); return;
}
__attribute__((noinline)) void fn_009da1d5(X86 *RECOMP_CTX c) {
    wr32(0xb4da0cu, (uint32_t)(c->r[0]));  /* 009da1d5 MOV dword ptr [0xb4da0c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009da1da RET */
}
__attribute__((noinline)) void fn_009da1e0(X86 *RECOMP_CTX c) {
    {   /* 009da1e0 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9da1e5u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9da1e0u; recomp_jump(c, 0x9da1e5u); return;
}
__attribute__((noinline)) void fn_009da1e5(X86 *RECOMP_CTX c) {
    wr32(0xb4d9e8u, (uint32_t)(c->r[0]));  /* 009da1e5 MOV dword ptr [0xb4d9e8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009da1ea RET */
}
__attribute__((noinline)) void fn_009da1f0(X86 *RECOMP_CTX c) {
    {   /* 009da1f0 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9da1f5u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9da1f0u; recomp_jump(c, 0x9da1f5u); return;
}
__attribute__((noinline)) void fn_009da1f5(X86 *RECOMP_CTX c) {
    wr32(0xb4d9c0u, (uint32_t)(c->r[0]));  /* 009da1f5 MOV dword ptr [0xb4d9c0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009da1fa RET */
}
__attribute__((noinline)) void fn_009da200(X86 *RECOMP_CTX c) {
    {   /* 009da200 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9da205u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9da200u; recomp_jump(c, 0x9da205u); return;
}
__attribute__((noinline)) void fn_009da205(X86 *RECOMP_CTX c) {
    wr32(0xb4da18u, (uint32_t)(c->r[0]));  /* 009da205 MOV dword ptr [0xb4da18],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009da20a RET */
}
__attribute__((noinline)) void fn_009da210(X86 *RECOMP_CTX c) {
    {   /* 009da210 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9da215u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9da210u; recomp_jump(c, 0x9da215u); return;
}
__attribute__((noinline)) void fn_009da215(X86 *RECOMP_CTX c) {
    wr32(0xb4d9ccu, (uint32_t)(c->r[0]));  /* 009da215 MOV dword ptr [0xb4d9cc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009da21a RET */
}
__attribute__((noinline)) void fn_009da220(X86 *RECOMP_CTX c) {
    {   /* 009da220 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9da225u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9da220u; recomp_jump(c, 0x9da225u); return;
}
__attribute__((noinline)) void fn_009da225(X86 *RECOMP_CTX c) {
    wr32(0xb4d9d4u, (uint32_t)(c->r[0]));  /* 009da225 MOV dword ptr [0xb4d9d4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009da22a RET */
}
__attribute__((noinline)) void fn_009da230(X86 *RECOMP_CTX c) {
    {   /* 009da230 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9da235u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9da230u; recomp_jump(c, 0x9da235u); return;
}
__attribute__((noinline)) void fn_009da235(X86 *RECOMP_CTX c) {
    wr32(0xb4da1cu, (uint32_t)(c->r[0]));  /* 009da235 MOV dword ptr [0xb4da1c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009da23a RET */
}
__attribute__((noinline)) void fn_009da240(X86 *RECOMP_CTX c) {
    {   /* 009da240 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9da245u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9da240u; recomp_jump(c, 0x9da245u); return;
}
__attribute__((noinline)) void fn_009da245(X86 *RECOMP_CTX c) {
    wr32(0xb4d9fcu, (uint32_t)(c->r[0]));  /* 009da245 MOV dword ptr [0xb4d9fc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009da24a RET */
}
__attribute__((noinline)) void fn_009da250(X86 *RECOMP_CTX c) {
    {   /* 009da250 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9da255u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9da250u; recomp_jump(c, 0x9da255u); return;
}
__attribute__((noinline)) void fn_009da255(X86 *RECOMP_CTX c) {
    wr32(0xb4d9d0u, (uint32_t)(c->r[0]));  /* 009da255 MOV dword ptr [0xb4d9d0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009da25a RET */
}
__attribute__((noinline)) void fn_009da260(X86 *RECOMP_CTX c) {
    {   /* 009da260 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9da265u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9da260u; recomp_jump(c, 0x9da265u); return;
}
__attribute__((noinline)) void fn_009da265(X86 *RECOMP_CTX c) {
    wr32(0xb4da14u, (uint32_t)(c->r[0]));  /* 009da265 MOV dword ptr [0xb4da14],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009da26a RET */
}
__attribute__((noinline)) void fn_009da270(X86 *RECOMP_CTX c) {
    {   /* 009da270 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9da275u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9da270u; recomp_jump(c, 0x9da275u); return;
}
__attribute__((noinline)) void fn_009da275(X86 *RECOMP_CTX c) {
    wr32(0xb4d9c8u, (uint32_t)(c->r[0]));  /* 009da275 MOV dword ptr [0xb4d9c8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009da27a RET */
}
__attribute__((noinline)) void fn_009da280(X86 *RECOMP_CTX c) {
    {   /* 009da280 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9da285u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9da280u; recomp_jump(c, 0x9da285u); return;
}
__attribute__((noinline)) void fn_009da285(X86 *RECOMP_CTX c) {
    wr32(0xb4d9e4u, (uint32_t)(c->r[0]));  /* 009da285 MOV dword ptr [0xb4d9e4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009da28a RET */
}
__attribute__((noinline)) void fn_009da290(X86 *RECOMP_CTX c) {
    {   /* 009da290 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9da295u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9da290u; recomp_jump(c, 0x9da295u); return;
}
__attribute__((noinline)) void fn_009da295(X86 *RECOMP_CTX c) {
    wr32(0xb4d9f4u, (uint32_t)(c->r[0]));  /* 009da295 MOV dword ptr [0xb4d9f4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009da29a RET */
}
__attribute__((noinline)) void fn_009da2a0(X86 *RECOMP_CTX c) {
    {   /* 009da2a0 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9da2a5u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9da2a0u; recomp_jump(c, 0x9da2a5u); return;
}
__attribute__((noinline)) void fn_009da2a5(X86 *RECOMP_CTX c) {
    wr32(0xb4d9f0u, (uint32_t)(c->r[0]));  /* 009da2a5 MOV dword ptr [0xb4d9f0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009da2aa RET */
}
__attribute__((noinline)) void fn_009da2b0(X86 *RECOMP_CTX c) {
    {   /* 009da2b0 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9da2b5u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9da2b0u; recomp_jump(c, 0x9da2b5u); return;
}
__attribute__((noinline)) void fn_009da2b5(X86 *RECOMP_CTX c) {
    wr32(0xb4d9f8u, (uint32_t)(c->r[0]));  /* 009da2b5 MOV dword ptr [0xb4d9f8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009da2ba RET */
}
__attribute__((noinline)) void fn_009da2c0(X86 *RECOMP_CTX c) {
    {   /* 009da2c0 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9da2c5u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9da2c0u; recomp_jump(c, 0x9da2c5u); return;
}
__attribute__((noinline)) void fn_009da2c5(X86 *RECOMP_CTX c) {
    wr32(0xb4d9ecu, (uint32_t)(c->r[0]));  /* 009da2c5 MOV dword ptr [0xb4d9ec],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009da2ca RET */
}
__attribute__((noinline)) void fn_009da2d0(X86 *RECOMP_CTX c) {
    {   /* 009da2d0 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9da2d5u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9da2d0u; recomp_jump(c, 0x9da2d5u); return;
}
__attribute__((noinline)) void fn_009da2d5(X86 *RECOMP_CTX c) {
    wr32(0xb4d9d8u, (uint32_t)(c->r[0]));  /* 009da2d5 MOV dword ptr [0xb4d9d8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009da2da RET */
}
__attribute__((noinline)) void fn_009da2e0(X86 *RECOMP_CTX c) {
    {   /* 009da2e0 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9da2e5u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9da2e0u; recomp_jump(c, 0x9da2e5u); return;
}
__attribute__((noinline)) void fn_009da2e5(X86 *RECOMP_CTX c) {
    wr32(0xb4da00u, (uint32_t)(c->r[0]));  /* 009da2e5 MOV dword ptr [0xb4da00],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009da2ea RET */
}
__attribute__((noinline)) void fn_009da2f0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb4da10u;  /* 009da2f0 MOV ECX,0xb4da10 */
    c->eip = 0x9da2f5u; recomp_jump(c, 0x6f0c20u); return;  /* 009da2f5 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009da300(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb4d9bcu;  /* 009da300 MOV ECX,0xb4d9bc */
    c->eip = 0x9da305u; recomp_jump(c, 0x721d00u); return;  /* 009da305 JMP 0x721d00 */
}
__attribute__((noinline)) void fn_009da310(X86 *RECOMP_CTX c) {
    {   /* 009da310 PUSH 0xb4d070 */
        uint32_t v_ = 0xb4d070u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009da315 PUSH 0xa5002c */
        uint32_t v_ = 0xa5002cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4da04u;  /* 009da31a MOV ECX,0xb4da04 */
    {   /* 009da31f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9da324u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9da31fu; recomp_jump(c, 0x9da324u); return;
}
__attribute__((noinline)) void fn_009da324(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009da324 RET */
}
__attribute__((noinline)) void fn_009da330(X86 *RECOMP_CTX c) {
    {   /* 009da330 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9da335u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9da330u; recomp_jump(c, 0x9da335u); return;
}
__attribute__((noinline)) void fn_009da335(X86 *RECOMP_CTX c) {
    wr32(0xb4da44u, (uint32_t)(c->r[0]));  /* 009da335 MOV dword ptr [0xb4da44],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009da33a RET */
}
__attribute__((noinline)) void fn_009da340(X86 *RECOMP_CTX c) {
    {   /* 009da340 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9da345u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9da340u; recomp_jump(c, 0x9da345u); return;
}
__attribute__((noinline)) void fn_009da345(X86 *RECOMP_CTX c) {
    wr32(0xb4da28u, (uint32_t)(c->r[0]));  /* 009da345 MOV dword ptr [0xb4da28],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009da34a RET */
}
__attribute__((noinline)) void fn_009da350(X86 *RECOMP_CTX c) {
    {   /* 009da350 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9da355u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9da350u; recomp_jump(c, 0x9da355u); return;
}
__attribute__((noinline)) void fn_009da355(X86 *RECOMP_CTX c) {
    wr32(0xb4da40u, (uint32_t)(c->r[0]));  /* 009da355 MOV dword ptr [0xb4da40],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009da35a RET */
}
__attribute__((noinline)) void fn_009da360(X86 *RECOMP_CTX c) {
    {   /* 009da360 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9da365u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9da360u; recomp_jump(c, 0x9da365u); return;
}
__attribute__((noinline)) void fn_009da365(X86 *RECOMP_CTX c) {
    wr32(0xb4da70u, (uint32_t)(c->r[0]));  /* 009da365 MOV dword ptr [0xb4da70],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009da36a RET */
}
__attribute__((noinline)) void fn_009da370(X86 *RECOMP_CTX c) {
    {   /* 009da370 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9da375u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9da370u; recomp_jump(c, 0x9da375u); return;
}
__attribute__((noinline)) void fn_009da375(X86 *RECOMP_CTX c) {
    wr32(0xb4da4cu, (uint32_t)(c->r[0]));  /* 009da375 MOV dword ptr [0xb4da4c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009da37a RET */
}
__attribute__((noinline)) void fn_009da380(X86 *RECOMP_CTX c) {
    {   /* 009da380 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9da385u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9da380u; recomp_jump(c, 0x9da385u); return;
}
__attribute__((noinline)) void fn_009da385(X86 *RECOMP_CTX c) {
    wr32(0xb4da24u, (uint32_t)(c->r[0]));  /* 009da385 MOV dword ptr [0xb4da24],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009da38a RET */
}
__attribute__((noinline)) void fn_009da390(X86 *RECOMP_CTX c) {
    {   /* 009da390 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9da395u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9da390u; recomp_jump(c, 0x9da395u); return;
}
__attribute__((noinline)) void fn_009da395(X86 *RECOMP_CTX c) {
    wr32(0xb4da7cu, (uint32_t)(c->r[0]));  /* 009da395 MOV dword ptr [0xb4da7c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009da39a RET */
}
__attribute__((noinline)) void fn_009da3a0(X86 *RECOMP_CTX c) {
    {   /* 009da3a0 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9da3a5u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9da3a0u; recomp_jump(c, 0x9da3a5u); return;
}
__attribute__((noinline)) void fn_009da3a5(X86 *RECOMP_CTX c) {
    wr32(0xb4da30u, (uint32_t)(c->r[0]));  /* 009da3a5 MOV dword ptr [0xb4da30],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009da3aa RET */
}
__attribute__((noinline)) void fn_009da3b0(X86 *RECOMP_CTX c) {
    {   /* 009da3b0 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9da3b5u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9da3b0u; recomp_jump(c, 0x9da3b5u); return;
}
__attribute__((noinline)) void fn_009da3b5(X86 *RECOMP_CTX c) {
    wr32(0xb4da38u, (uint32_t)(c->r[0]));  /* 009da3b5 MOV dword ptr [0xb4da38],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009da3ba RET */
}
__attribute__((noinline)) void fn_009da3c0(X86 *RECOMP_CTX c) {
    {   /* 009da3c0 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9da3c5u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9da3c0u; recomp_jump(c, 0x9da3c5u); return;
}
__attribute__((noinline)) void fn_009da3c5(X86 *RECOMP_CTX c) {
    wr32(0xb4da80u, (uint32_t)(c->r[0]));  /* 009da3c5 MOV dword ptr [0xb4da80],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009da3ca RET */
}
__attribute__((noinline)) void fn_009da3d0(X86 *RECOMP_CTX c) {
    {   /* 009da3d0 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9da3d5u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9da3d0u; recomp_jump(c, 0x9da3d5u); return;
}
__attribute__((noinline)) void fn_009da3d5(X86 *RECOMP_CTX c) {
    wr32(0xb4da60u, (uint32_t)(c->r[0]));  /* 009da3d5 MOV dword ptr [0xb4da60],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009da3da RET */
}
__attribute__((noinline)) void fn_009da3e0(X86 *RECOMP_CTX c) {
    {   /* 009da3e0 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9da3e5u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9da3e0u; recomp_jump(c, 0x9da3e5u); return;
}
__attribute__((noinline)) void fn_009da3e5(X86 *RECOMP_CTX c) {
    wr32(0xb4da34u, (uint32_t)(c->r[0]));  /* 009da3e5 MOV dword ptr [0xb4da34],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009da3ea RET */
}
__attribute__((noinline)) void fn_009da3f0(X86 *RECOMP_CTX c) {
    {   /* 009da3f0 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9da3f5u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9da3f0u; recomp_jump(c, 0x9da3f5u); return;
}
__attribute__((noinline)) void fn_009da3f5(X86 *RECOMP_CTX c) {
    wr32(0xb4da78u, (uint32_t)(c->r[0]));  /* 009da3f5 MOV dword ptr [0xb4da78],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009da3fa RET */
}
__attribute__((noinline)) void fn_009da400(X86 *RECOMP_CTX c) {
    {   /* 009da400 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9da405u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9da400u; recomp_jump(c, 0x9da405u); return;
}
__attribute__((noinline)) void fn_009da405(X86 *RECOMP_CTX c) {
    wr32(0xb4da2cu, (uint32_t)(c->r[0]));  /* 009da405 MOV dword ptr [0xb4da2c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009da40a RET */
}
__attribute__((noinline)) void fn_009da410(X86 *RECOMP_CTX c) {
    {   /* 009da410 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9da415u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9da410u; recomp_jump(c, 0x9da415u); return;
}
__attribute__((noinline)) void fn_009da415(X86 *RECOMP_CTX c) {
    wr32(0xb4da48u, (uint32_t)(c->r[0]));  /* 009da415 MOV dword ptr [0xb4da48],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009da41a RET */
}
__attribute__((noinline)) void fn_009da420(X86 *RECOMP_CTX c) {
    {   /* 009da420 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9da425u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9da420u; recomp_jump(c, 0x9da425u); return;
}
__attribute__((noinline)) void fn_009da425(X86 *RECOMP_CTX c) {
    wr32(0xb4da58u, (uint32_t)(c->r[0]));  /* 009da425 MOV dword ptr [0xb4da58],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009da42a RET */
}
__attribute__((noinline)) void fn_009da430(X86 *RECOMP_CTX c) {
    {   /* 009da430 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9da435u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9da430u; recomp_jump(c, 0x9da435u); return;
}
__attribute__((noinline)) void fn_009da435(X86 *RECOMP_CTX c) {
    wr32(0xb4da54u, (uint32_t)(c->r[0]));  /* 009da435 MOV dword ptr [0xb4da54],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009da43a RET */
}
__attribute__((noinline)) void fn_009da440(X86 *RECOMP_CTX c) {
    {   /* 009da440 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9da445u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9da440u; recomp_jump(c, 0x9da445u); return;
}
__attribute__((noinline)) void fn_009da445(X86 *RECOMP_CTX c) {
    wr32(0xb4da5cu, (uint32_t)(c->r[0]));  /* 009da445 MOV dword ptr [0xb4da5c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009da44a RET */
}
__attribute__((noinline)) void fn_009da450(X86 *RECOMP_CTX c) {
    {   /* 009da450 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9da455u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9da450u; recomp_jump(c, 0x9da455u); return;
}
__attribute__((noinline)) void fn_009da455(X86 *RECOMP_CTX c) {
    wr32(0xb4da50u, (uint32_t)(c->r[0]));  /* 009da455 MOV dword ptr [0xb4da50],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009da45a RET */
}
__attribute__((noinline)) void fn_009da460(X86 *RECOMP_CTX c) {
    {   /* 009da460 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9da465u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9da460u; recomp_jump(c, 0x9da465u); return;
}
__attribute__((noinline)) void fn_009da465(X86 *RECOMP_CTX c) {
    wr32(0xb4da3cu, (uint32_t)(c->r[0]));  /* 009da465 MOV dword ptr [0xb4da3c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009da46a RET */
}
__attribute__((noinline)) void fn_009da470(X86 *RECOMP_CTX c) {
    {   /* 009da470 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9da475u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9da470u; recomp_jump(c, 0x9da475u); return;
}
__attribute__((noinline)) void fn_009da475(X86 *RECOMP_CTX c) {
    wr32(0xb4da64u, (uint32_t)(c->r[0]));  /* 009da475 MOV dword ptr [0xb4da64],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009da47a RET */
}
__attribute__((noinline)) void fn_009da480(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb4da74u;  /* 009da480 MOV ECX,0xb4da74 */
    c->eip = 0x9da485u; recomp_jump(c, 0x6f0c20u); return;  /* 009da485 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009da490(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb4da20u;  /* 009da490 MOV ECX,0xb4da20 */
    c->eip = 0x9da495u; recomp_jump(c, 0x721d00u); return;  /* 009da495 JMP 0x721d00 */
}
__attribute__((noinline)) void fn_009da4a0(X86 *RECOMP_CTX c) {
    {   /* 009da4a0 PUSH 0xb4d070 */
        uint32_t v_ = 0xb4d070u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009da4a5 PUSH 0xa500fc */
        uint32_t v_ = 0xa500fcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4da68u;  /* 009da4aa MOV ECX,0xb4da68 */
    {   /* 009da4af CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9da4b4u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9da4afu; recomp_jump(c, 0x9da4b4u); return;
}
__attribute__((noinline)) void fn_009da4b4(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009da4b4 RET */
}
__attribute__((noinline)) void fn_009da4c0(X86 *RECOMP_CTX c) {
    {   /* 009da4c0 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9da4c5u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9da4c0u; recomp_jump(c, 0x9da4c5u); return;
}
__attribute__((noinline)) void fn_009da4c5(X86 *RECOMP_CTX c) {
    wr32(0xb4daa8u, (uint32_t)(c->r[0]));  /* 009da4c5 MOV dword ptr [0xb4daa8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009da4ca RET */
}
__attribute__((noinline)) void fn_009da4d0(X86 *RECOMP_CTX c) {
    {   /* 009da4d0 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9da4d5u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9da4d0u; recomp_jump(c, 0x9da4d5u); return;
}
__attribute__((noinline)) void fn_009da4d5(X86 *RECOMP_CTX c) {
    wr32(0xb4da8cu, (uint32_t)(c->r[0]));  /* 009da4d5 MOV dword ptr [0xb4da8c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009da4da RET */
}
__attribute__((noinline)) void fn_009da4e0(X86 *RECOMP_CTX c) {
    {   /* 009da4e0 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9da4e5u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9da4e0u; recomp_jump(c, 0x9da4e5u); return;
}
__attribute__((noinline)) void fn_009da4e5(X86 *RECOMP_CTX c) {
    wr32(0xb4daa4u, (uint32_t)(c->r[0]));  /* 009da4e5 MOV dword ptr [0xb4daa4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009da4ea RET */
}
__attribute__((noinline)) void fn_009da4f0(X86 *RECOMP_CTX c) {
    {   /* 009da4f0 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9da4f5u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9da4f0u; recomp_jump(c, 0x9da4f5u); return;
}
__attribute__((noinline)) void fn_009da4f5(X86 *RECOMP_CTX c) {
    wr32(0xb4daccu, (uint32_t)(c->r[0]));  /* 009da4f5 MOV dword ptr [0xb4dacc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009da4fa RET */
}
__attribute__((noinline)) void fn_009da500(X86 *RECOMP_CTX c) {
    {   /* 009da500 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9da505u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9da500u; recomp_jump(c, 0x9da505u); return;
}
__attribute__((noinline)) void fn_009da505(X86 *RECOMP_CTX c) {
    wr32(0xb4dab0u, (uint32_t)(c->r[0]));  /* 009da505 MOV dword ptr [0xb4dab0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009da50a RET */
}
__attribute__((noinline)) void fn_009da510(X86 *RECOMP_CTX c) {
    {   /* 009da510 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9da515u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9da510u; recomp_jump(c, 0x9da515u); return;
}
__attribute__((noinline)) void fn_009da515(X86 *RECOMP_CTX c) {
    wr32(0xb4da88u, (uint32_t)(c->r[0]));  /* 009da515 MOV dword ptr [0xb4da88],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009da51a RET */
}
__attribute__((noinline)) void fn_009da520(X86 *RECOMP_CTX c) {
    {   /* 009da520 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9da525u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9da520u; recomp_jump(c, 0x9da525u); return;
}
__attribute__((noinline)) void fn_009da525(X86 *RECOMP_CTX c) {
    wr32(0xb4dad8u, (uint32_t)(c->r[0]));  /* 009da525 MOV dword ptr [0xb4dad8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009da52a RET */
}
__attribute__((noinline)) void fn_009da530(X86 *RECOMP_CTX c) {
    {   /* 009da530 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9da535u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9da530u; recomp_jump(c, 0x9da535u); return;
}
__attribute__((noinline)) void fn_009da535(X86 *RECOMP_CTX c) {
    wr32(0xb4da94u, (uint32_t)(c->r[0]));  /* 009da535 MOV dword ptr [0xb4da94],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009da53a RET */
}
__attribute__((noinline)) void fn_009da540(X86 *RECOMP_CTX c) {
    {   /* 009da540 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9da545u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9da540u; recomp_jump(c, 0x9da545u); return;
}
__attribute__((noinline)) void fn_009da545(X86 *RECOMP_CTX c) {
    wr32(0xb4da9cu, (uint32_t)(c->r[0]));  /* 009da545 MOV dword ptr [0xb4da9c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009da54a RET */
}
__attribute__((noinline)) void fn_009da550(X86 *RECOMP_CTX c) {
    {   /* 009da550 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9da555u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9da550u; recomp_jump(c, 0x9da555u); return;
}
__attribute__((noinline)) void fn_009da555(X86 *RECOMP_CTX c) {
    wr32(0xb4dadcu, (uint32_t)(c->r[0]));  /* 009da555 MOV dword ptr [0xb4dadc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009da55a RET */
}
__attribute__((noinline)) void fn_009da560(X86 *RECOMP_CTX c) {
    {   /* 009da560 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9da565u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9da560u; recomp_jump(c, 0x9da565u); return;
}
__attribute__((noinline)) void fn_009da565(X86 *RECOMP_CTX c) {
    wr32(0xb4dac4u, (uint32_t)(c->r[0]));  /* 009da565 MOV dword ptr [0xb4dac4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009da56a RET */
}
__attribute__((noinline)) void fn_009da570(X86 *RECOMP_CTX c) {
    {   /* 009da570 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9da575u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9da570u; recomp_jump(c, 0x9da575u); return;
}
__attribute__((noinline)) void fn_009da575(X86 *RECOMP_CTX c) {
    wr32(0xb4da98u, (uint32_t)(c->r[0]));  /* 009da575 MOV dword ptr [0xb4da98],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009da57a RET */
}
__attribute__((noinline)) void fn_009da580(X86 *RECOMP_CTX c) {
    {   /* 009da580 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9da585u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9da580u; recomp_jump(c, 0x9da585u); return;
}
__attribute__((noinline)) void fn_009da585(X86 *RECOMP_CTX c) {
    wr32(0xb4dad4u, (uint32_t)(c->r[0]));  /* 009da585 MOV dword ptr [0xb4dad4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009da58a RET */
}
__attribute__((noinline)) void fn_009da590(X86 *RECOMP_CTX c) {
    {   /* 009da590 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9da595u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9da590u; recomp_jump(c, 0x9da595u); return;
}
__attribute__((noinline)) void fn_009da595(X86 *RECOMP_CTX c) {
    wr32(0xb4da90u, (uint32_t)(c->r[0]));  /* 009da595 MOV dword ptr [0xb4da90],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009da59a RET */
}
__attribute__((noinline)) void fn_009da5a0(X86 *RECOMP_CTX c) {
    {   /* 009da5a0 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9da5a5u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9da5a0u; recomp_jump(c, 0x9da5a5u); return;
}
__attribute__((noinline)) void fn_009da5a5(X86 *RECOMP_CTX c) {
    wr32(0xb4daacu, (uint32_t)(c->r[0]));  /* 009da5a5 MOV dword ptr [0xb4daac],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009da5aa RET */
}
__attribute__((noinline)) void fn_009da5b0(X86 *RECOMP_CTX c) {
    {   /* 009da5b0 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9da5b5u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9da5b0u; recomp_jump(c, 0x9da5b5u); return;
}
__attribute__((noinline)) void fn_009da5b5(X86 *RECOMP_CTX c) {
    wr32(0xb4dabcu, (uint32_t)(c->r[0]));  /* 009da5b5 MOV dword ptr [0xb4dabc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009da5ba RET */
}
__attribute__((noinline)) void fn_009da5c0(X86 *RECOMP_CTX c) {
    {   /* 009da5c0 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9da5c5u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9da5c0u; recomp_jump(c, 0x9da5c5u); return;
}
__attribute__((noinline)) void fn_009da5c5(X86 *RECOMP_CTX c) {
    wr32(0xb4dab8u, (uint32_t)(c->r[0]));  /* 009da5c5 MOV dword ptr [0xb4dab8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009da5ca RET */
}
__attribute__((noinline)) void fn_009da5d0(X86 *RECOMP_CTX c) {
    {   /* 009da5d0 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9da5d5u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9da5d0u; recomp_jump(c, 0x9da5d5u); return;
}
__attribute__((noinline)) void fn_009da5d5(X86 *RECOMP_CTX c) {
    wr32(0xb4dac0u, (uint32_t)(c->r[0]));  /* 009da5d5 MOV dword ptr [0xb4dac0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009da5da RET */
}
__attribute__((noinline)) void fn_009da5e0(X86 *RECOMP_CTX c) {
    {   /* 009da5e0 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9da5e5u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9da5e0u; recomp_jump(c, 0x9da5e5u); return;
}
__attribute__((noinline)) void fn_009da5e5(X86 *RECOMP_CTX c) {
    wr32(0xb4dab4u, (uint32_t)(c->r[0]));  /* 009da5e5 MOV dword ptr [0xb4dab4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009da5ea RET */
}
__attribute__((noinline)) void fn_009da5f0(X86 *RECOMP_CTX c) {
    {   /* 009da5f0 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9da5f5u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9da5f0u; recomp_jump(c, 0x9da5f5u); return;
}
__attribute__((noinline)) void fn_009da5f5(X86 *RECOMP_CTX c) {
    wr32(0xb4daa0u, (uint32_t)(c->r[0]));  /* 009da5f5 MOV dword ptr [0xb4daa0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009da5fa RET */
}
__attribute__((noinline)) void fn_009da600(X86 *RECOMP_CTX c) {
    {   /* 009da600 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9da605u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9da600u; recomp_jump(c, 0x9da605u); return;
}
__attribute__((noinline)) void fn_009da605(X86 *RECOMP_CTX c) {
    wr32(0xb4dac8u, (uint32_t)(c->r[0]));  /* 009da605 MOV dword ptr [0xb4dac8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009da60a RET */
}
__attribute__((noinline)) void fn_009da610(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb4dad0u;  /* 009da610 MOV ECX,0xb4dad0 */
    c->eip = 0x9da615u; recomp_jump(c, 0x6f0c20u); return;  /* 009da615 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009da620(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb4da84u;  /* 009da620 MOV ECX,0xb4da84 */
    c->eip = 0x9da625u; recomp_jump(c, 0x721d00u); return;  /* 009da625 JMP 0x721d00 */
}
__attribute__((noinline)) void fn_009da630(X86 *RECOMP_CTX c) {
    {   /* 009da630 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 009da631 MOV EBP,ESP */
    {   /* 009da633 AND ESP,0xfffffff0 */
        uint32_t r_ = (c->r[4] & 0xfffffff0u) & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 009da636 SUB ESP,0xc0 */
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
    c->r[0] = rd32(0xad3404u);  /* 009da63c MOV EAX,dword ptr [0xad3404] */
    wr32((c->r[4] + 0xbcu), (uint32_t)(c->r[0]));  /* 009da641 MOV dword ptr [ESP + 0xbc],EAX */
    c->r[0] = 0xa5011cu;  /* 009da648 MOV EAX,0xa5011c */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 009da64d MOV dword ptr [ESP + 0x10],EAX */
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 009da651 MOV ECX,dword ptr [ESP + 0x10] */
    wr8((c->r[4] + 0xcu), (uint8_t)((uint8_t)c->r[0]));  /* 009da655 MOV byte ptr [ESP + 0xc],AL */
    wr8((c->r[4] + 0xdu), (uint8_t)((uint8_t)(c->r[0] >> 8)));  /* 009da659 MOV byte ptr [ESP + 0xd],AH */
    c->r[1] = shr32_f(c, c->r[1], 0x18u);  /* 009da65d SHR ECX,0x18 */
    c->r[0] = shr32_f(c, c->r[0], 0x10u);  /* 009da660 SHR EAX,0x10 */
    wr8((c->r[4] + 0xfu), (uint8_t)((uint8_t)c->r[1]));  /* 009da663 MOV byte ptr [ESP + 0xf],CL */
    c->r[1] = rd32((c->r[4] + 0xbcu));  /* 009da667 MOV ECX,dword ptr [ESP + 0xbc] */
    wr8((c->r[4] + 0xeu), (uint8_t)((uint8_t)c->r[0]));  /* 009da66e MOV byte ptr [ESP + 0xe],AL */
    c->r[2] = rd32((c->r[4] + 0xcu));  /* 009da672 MOV EDX,dword ptr [ESP + 0xc] */
    wr32(0xad1a08u, (uint32_t)(c->r[2]));  /* 009da676 MOV dword ptr [0xad1a08],EDX */
    {   /* 009da67c CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x9da681u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x9da67cu; recomp_jump(c, 0x9da681u); return;
}
__attribute__((noinline)) void fn_009da681(X86 *RECOMP_CTX c) {
    c->r[4] = c->r[5];  /* 009da681 MOV ESP,EBP */
    {   /* 009da683 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009da684 RET */
}
__attribute__((noinline)) void fn_009da690(X86 *RECOMP_CTX c) {
    {   /* 009da690 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 009da691 MOV EBP,ESP */
    {   /* 009da693 AND ESP,0xfffffff0 */
        uint32_t r_ = (c->r[4] & 0xfffffff0u) & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 009da696 SUB ESP,0xf0 */
        uint32_t a_ = c->r[4], b_ = 0xf0u;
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
    {   /* 009da69c XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 009da69e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x14u);  /* 009da69f LEA ECX,dword ptr [ESP + 0x14] */
    {   /* 009da6a3 CALL 0x803180 */
        c->r[4] -= 4; wr32(c->r[4], 0x9da6a8u);
        recomp_call(c, 0x803180u);
    }
    c->eip = 0x9da6a3u; recomp_jump(c, 0x9da6a8u); return;
}
__attribute__((noinline)) void fn_009da6a8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa50164u;  /* 009da6a8 MOV EAX,0xa50164 */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 009da6ad MOV dword ptr [ESP + 0x10],EAX */
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 009da6b1 MOV ECX,dword ptr [ESP + 0x10] */
    wr8((c->r[4] + 0xcu), (uint8_t)((uint8_t)c->r[0]));  /* 009da6b5 MOV byte ptr [ESP + 0xc],AL */
    wr8((c->r[4] + 0xdu), (uint8_t)((uint8_t)(c->r[0] >> 8)));  /* 009da6b9 MOV byte ptr [ESP + 0xd],AH */
    c->r[0] = shr32_f(c, c->r[0], 0x10u);  /* 009da6bd SHR EAX,0x10 */
    c->r[1] = shr32_f(c, c->r[1], 0x18u);  /* 009da6c0 SHR ECX,0x18 */
    wr8((c->r[4] + 0xeu), (uint8_t)((uint8_t)c->r[0]));  /* 009da6c3 MOV byte ptr [ESP + 0xe],AL */
    wr8((c->r[4] + 0xfu), (uint8_t)((uint8_t)c->r[1]));  /* 009da6c7 MOV byte ptr [ESP + 0xf],CL */
    c->r[2] = rd32((c->r[4] + 0xcu));  /* 009da6cb MOV EDX,dword ptr [ESP + 0xc] */
    wr32(0xb4dae0u, (uint32_t)(0xa50188u));  /* 009da6cf MOV dword ptr [0xb4dae0],0xa50188 */
    wr32(0xb4dae4u, (uint32_t)(0x812bd0u));  /* 009da6d9 MOV dword ptr [0xb4dae4],0x812bd0 */
    wr32(0xb4dae8u, (uint32_t)(c->r[2]));  /* 009da6e3 MOV dword ptr [0xb4dae8],EDX */
    c->r[4] = c->r[5];  /* 009da6e9 MOV ESP,EBP */
    {   /* 009da6eb POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009da6ec RET */
}
__attribute__((noinline)) void fn_009da6f0(X86 *RECOMP_CTX c) {
    {   /* 009da6f0 PUSH 0xb492c8 */
        uint32_t v_ = 0xb492c8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009da6f5 PUSH 0xa501b4 */
        uint32_t v_ = 0xa501b4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4daf4u;  /* 009da6fa MOV ECX,0xb4daf4 */
    {   /* 009da6ff CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9da704u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9da6ffu; recomp_jump(c, 0x9da704u); return;
}
__attribute__((noinline)) void fn_009da704(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009da704 RET */
}
__attribute__((noinline)) void fn_009da710(X86 *RECOMP_CTX c) {
    {   /* 009da710 PUSH 0xb492c8 */
        uint32_t v_ = 0xb492c8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009da715 PUSH 0xa501dc */
        uint32_t v_ = 0xa501dcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4db00u;  /* 009da71a MOV ECX,0xb4db00 */
    {   /* 009da71f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9da724u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9da71fu; recomp_jump(c, 0x9da724u); return;
}
__attribute__((noinline)) void fn_009da724(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009da724 RET */
}
__attribute__((noinline)) void fn_009da730(X86 *RECOMP_CTX c) {
    {   /* 009da730 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009da732 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009da734 PUSH 0xa501f8 */
        uint32_t v_ = 0xa501f8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009da739 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009da73b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009da73d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009da73f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009da741 PUSH 0x30 */
        uint32_t v_ = 0x30u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009da743 PUSH 0xb4dcb8 */
        uint32_t v_ = 0xb4dcb8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009da748 PUSH 0xa50220 */
        uint32_t v_ = 0xa50220u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4db08u;  /* 009da74d MOV ECX,0xb4db08 */
    {   /* 009da752 CALL 0x7fefb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9da757u);
        recomp_call(c, 0x7fefb0u);
    }
    c->eip = 0x9da752u; recomp_jump(c, 0x9da757u); return;
}
__attribute__((noinline)) void fn_009da757(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009da757 RET */
}
__attribute__((noinline)) void fn_009da760(X86 *RECOMP_CTX c) {
    {   /* 009da760 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009da762 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009da764 PUSH 0xa50234 */
        uint32_t v_ = 0xa50234u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009da769 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009da76b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009da76d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009da76f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009da771 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009da773 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009da775 PUSH 0xa50248 */
        uint32_t v_ = 0xa50248u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4db2cu;  /* 009da77a MOV ECX,0xb4db2c */
    {   /* 009da77f CALL 0x7fefb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9da784u);
        recomp_call(c, 0x7fefb0u);
    }
    c->eip = 0x9da77fu; recomp_jump(c, 0x9da784u); return;
}
__attribute__((noinline)) void fn_009da784(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009da784 RET */
}
__attribute__((noinline)) void fn_009da790(X86 *RECOMP_CTX c) {
    {   /* 009da790 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009da792 PUSH 0x11 */
        uint32_t v_ = 0x11u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009da794 PUSH 0xa50270 */
        uint32_t v_ = 0xa50270u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009da799 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009da79b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009da79d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009da79f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009da7a1 PUSH 0x70 */
        uint32_t v_ = 0x70u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009da7a3 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009da7a5 PUSH 0xa504e0 */
        uint32_t v_ = 0xa504e0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4db50u;  /* 009da7aa MOV ECX,0xb4db50 */
    {   /* 009da7af CALL 0x7fefb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9da7b4u);
        recomp_call(c, 0x7fefb0u);
    }
    c->eip = 0x9da7afu; recomp_jump(c, 0x9da7b4u); return;
}
__attribute__((noinline)) void fn_009da7b4(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009da7b4 RET */
}
__attribute__((noinline)) void fn_009da7c0(X86 *RECOMP_CTX c) {
    {   /* 009da7c0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009da7c2 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009da7c4 PUSH 0xa504f8 */
        uint32_t v_ = 0xa504f8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009da7c9 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009da7cb PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009da7cd PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009da7cf PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009da7d1 PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009da7d3 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009da7d5 PUSH 0xa50560 */
        uint32_t v_ = 0xa50560u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4db74u;  /* 009da7da MOV ECX,0xb4db74 */
    {   /* 009da7df CALL 0x7fefb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9da7e4u);
        recomp_call(c, 0x7fefb0u);
    }
    c->eip = 0x9da7dfu; recomp_jump(c, 0x9da7e4u); return;
}
__attribute__((noinline)) void fn_009da7e4(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009da7e4 RET */
}
__attribute__((noinline)) void fn_009da7f0(X86 *RECOMP_CTX c) {
    {   /* 009da7f0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009da7f2 PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009da7f4 PUSH 0xa5050c */
        uint32_t v_ = 0xa5050cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009da7f9 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009da7fb PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009da7fd PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009da7ff PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009da801 PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009da803 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009da805 PUSH 0xa50570 */
        uint32_t v_ = 0xa50570u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4db98u;  /* 009da80a MOV ECX,0xb4db98 */
    {   /* 009da80f CALL 0x7fefb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9da814u);
        recomp_call(c, 0x7fefb0u);
    }
    c->eip = 0x9da80fu; recomp_jump(c, 0x9da814u); return;
}
__attribute__((noinline)) void fn_009da814(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009da814 RET */
}
__attribute__((noinline)) void fn_009da820(X86 *RECOMP_CTX c) {
    {   /* 009da820 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009da822 PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009da824 PUSH 0xad1a10 */
        uint32_t v_ = 0xad1a10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009da829 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009da82b PUSH 0xa505b4 */
        uint32_t v_ = 0xa505b4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009da830 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009da832 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009da834 PUSH 0xc */
        uint32_t v_ = 0xcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009da836 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009da838 PUSH 0xa50630 */
        uint32_t v_ = 0xa50630u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4dbbcu;  /* 009da83d MOV ECX,0xb4dbbc */
    {   /* 009da842 CALL 0x7fefb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9da847u);
        recomp_call(c, 0x7fefb0u);
    }
    c->eip = 0x9da842u; recomp_jump(c, 0x9da847u); return;
}
__attribute__((noinline)) void fn_009da847(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009da847 RET */
}
__attribute__((noinline)) void fn_009da850(X86 *RECOMP_CTX c) {
    {   /* 009da850 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009da852 PUSH 0x5 */
        uint32_t v_ = 0x5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009da854 PUSH 0xa50658 */
        uint32_t v_ = 0xa50658u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009da859 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009da85b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009da85d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009da85f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009da861 PUSH 0x40 */
        uint32_t v_ = 0x40u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009da863 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009da865 PUSH 0xa506e4 */
        uint32_t v_ = 0xa506e4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4dbe0u;  /* 009da86a MOV ECX,0xb4dbe0 */
    {   /* 009da86f CALL 0x7fefb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9da874u);
        recomp_call(c, 0x7fefb0u);
    }
    c->eip = 0x9da86fu; recomp_jump(c, 0x9da874u); return;
}
__attribute__((noinline)) void fn_009da874(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009da874 RET */
}
__attribute__((noinline)) void fn_009da880(X86 *RECOMP_CTX c) {
    {   /* 009da880 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009da882 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009da884 PUSH 0xa5078c */
        uint32_t v_ = 0xa5078cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009da889 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009da88b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009da88d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009da88f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009da891 PUSH 0xc */
        uint32_t v_ = 0xcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009da893 PUSH 0xb4eaac */
        uint32_t v_ = 0xb4eaacu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009da898 PUSH 0xa50a20 */
        uint32_t v_ = 0xa50a20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4dc04u;  /* 009da89d MOV ECX,0xb4dc04 */
    {   /* 009da8a2 CALL 0x7fefb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9da8a7u);
        recomp_call(c, 0x7fefb0u);
    }
    c->eip = 0x9da8a2u; recomp_jump(c, 0x9da8a7u); return;
}
__attribute__((noinline)) void fn_009da8a7(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009da8a7 RET */
}
__attribute__((noinline)) void fn_009da8b0(X86 *RECOMP_CTX c) {
    {   /* 009da8b0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009da8b2 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009da8b4 PUSH 0xa507a0 */
        uint32_t v_ = 0xa507a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009da8b9 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009da8bb PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009da8bd PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009da8bf PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009da8c1 PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009da8c3 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009da8c5 PUSH 0xa50a34 */
        uint32_t v_ = 0xa50a34u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4dc28u;  /* 009da8ca MOV ECX,0xb4dc28 */
    {   /* 009da8cf CALL 0x7fefb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9da8d4u);
        recomp_call(c, 0x7fefb0u);
    }
    c->eip = 0x9da8cfu; recomp_jump(c, 0x9da8d4u); return;
}
__attribute__((noinline)) void fn_009da8d4(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009da8d4 RET */
}
__attribute__((noinline)) void fn_009da8e0(X86 *RECOMP_CTX c) {
    {   /* 009da8e0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009da8e2 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009da8e4 PUSH 0xa50a48 */
        uint32_t v_ = 0xa50a48u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009da8e9 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009da8eb PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009da8ed PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009da8ef PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009da8f1 PUSH 0xc */
        uint32_t v_ = 0xcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009da8f3 PUSH 0xb4db2c */
        uint32_t v_ = 0xb4db2cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009da8f8 PUSH 0xa50ad4 */
        uint32_t v_ = 0xa50ad4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4dc4cu;  /* 009da8fd MOV ECX,0xb4dc4c */
    {   /* 009da902 CALL 0x7fefb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9da907u);
        recomp_call(c, 0x7fefb0u);
    }
    c->eip = 0x9da902u; recomp_jump(c, 0x9da907u); return;
}
__attribute__((noinline)) void fn_009da907(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009da907 RET */
}
__attribute__((noinline)) void fn_009da910(X86 *RECOMP_CTX c) {
    {   /* 009da910 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009da912 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009da914 PUSH 0xa50af0 */
        uint32_t v_ = 0xa50af0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009da919 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009da91b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009da91d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009da91f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009da921 PUSH 0x30 */
        uint32_t v_ = 0x30u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009da923 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009da925 PUSH 0xa50b70 */
        uint32_t v_ = 0xa50b70u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4dc70u;  /* 009da92a MOV ECX,0xb4dc70 */
    {   /* 009da92f CALL 0x7fefb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9da934u);
        recomp_call(c, 0x7fefb0u);
    }
    c->eip = 0x9da92fu; recomp_jump(c, 0x9da934u); return;
}
__attribute__((noinline)) void fn_009da934(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009da934 RET */
}
__attribute__((noinline)) void fn_009da940(X86 *RECOMP_CTX c) {
    {   /* 009da940 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009da942 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009da944 PUSH 0xa50b84 */
        uint32_t v_ = 0xa50b84u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009da949 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009da94b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009da94d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009da94f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009da951 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009da953 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009da955 PUSH 0xa50b98 */
        uint32_t v_ = 0xa50b98u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4dc94u;  /* 009da95a MOV ECX,0xb4dc94 */
    {   /* 009da95f CALL 0x7fefb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9da964u);
        recomp_call(c, 0x7fefb0u);
    }
    c->eip = 0x9da95fu; recomp_jump(c, 0x9da964u); return;
}
__attribute__((noinline)) void fn_009da964(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009da964 RET */
}
__attribute__((noinline)) void fn_009da970(X86 *RECOMP_CTX c) {
    {   /* 009da970 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009da972 PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009da974 PUSH 0xa50ba8 */
        uint32_t v_ = 0xa50ba8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009da979 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009da97b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009da97d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009da97f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009da981 PUSH 0x24 */
        uint32_t v_ = 0x24u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009da983 PUSH 0xb4dcdc */
        uint32_t v_ = 0xb4dcdcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009da988 PUSH 0xa50c10 */
        uint32_t v_ = 0xa50c10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4dcb8u;  /* 009da98d MOV ECX,0xb4dcb8 */
    {   /* 009da992 CALL 0x7fefb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9da997u);
        recomp_call(c, 0x7fefb0u);
    }
    c->eip = 0x9da992u; recomp_jump(c, 0x9da997u); return;
}
__attribute__((noinline)) void fn_009da997(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009da997 RET */
}
__attribute__((noinline)) void fn_009da9a0(X86 *RECOMP_CTX c) {
    {   /* 009da9a0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009da9a2 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009da9a4 PUSH 0xa50c20 */
        uint32_t v_ = 0xa50c20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009da9a9 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009da9ab PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009da9ad PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009da9af PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009da9b1 PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009da9b3 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009da9b5 PUSH 0xa50c84 */
        uint32_t v_ = 0xa50c84u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4dcdcu;  /* 009da9ba MOV ECX,0xb4dcdc */
    {   /* 009da9bf CALL 0x7fefb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9da9c4u);
        recomp_call(c, 0x7fefb0u);
    }
    c->eip = 0x9da9bfu; recomp_jump(c, 0x9da9c4u); return;
}
__attribute__((noinline)) void fn_009da9c4(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009da9c4 RET */
}
__attribute__((noinline)) void fn_009da9d0(X86 *RECOMP_CTX c) {
    {   /* 009da9d0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009da9d2 PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009da9d4 PUSH 0xad1a60 */
        uint32_t v_ = 0xad1a60u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009da9d9 PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009da9db PUSH 0xa50df0 */
        uint32_t v_ = 0xa50df0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009da9e0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009da9e2 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009da9e4 PUSH 0x14 */
        uint32_t v_ = 0x14u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009da9e6 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009da9e8 PUSH 0xa51050 */
        uint32_t v_ = 0xa51050u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4dd00u;  /* 009da9ed MOV ECX,0xb4dd00 */
    {   /* 009da9f2 CALL 0x7fefb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9da9f7u);
        recomp_call(c, 0x7fefb0u);
    }
    c->eip = 0x9da9f2u; recomp_jump(c, 0x9da9f7u); return;
}
__attribute__((noinline)) void fn_009da9f7(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009da9f7 RET */
}
__attribute__((noinline)) void fn_009daa00(X86 *RECOMP_CTX c) {
    {   /* 009daa00 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009daa02 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009daa04 PUSH 0xa51084 */
        uint32_t v_ = 0xa51084u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009daa09 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009daa0b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009daa0d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009daa0f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009daa11 PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009daa13 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009daa15 PUSH 0xa510dc */
        uint32_t v_ = 0xa510dcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4dd24u;  /* 009daa1a MOV ECX,0xb4dd24 */
    {   /* 009daa1f CALL 0x7fefb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9daa24u);
        recomp_call(c, 0x7fefb0u);
    }
    c->eip = 0x9daa1fu; recomp_jump(c, 0x9daa24u); return;
}
__attribute__((noinline)) void fn_009daa24(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009daa24 RET */
}
__attribute__((noinline)) void fn_009daa30(X86 *RECOMP_CTX c) {
    {   /* 009daa30 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009daa32 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009daa34 PUSH 0xa510ac */
        uint32_t v_ = 0xa510acu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009daa39 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009daa3b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009daa3d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009daa3f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009daa41 PUSH 0xc */
        uint32_t v_ = 0xcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009daa43 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009daa45 PUSH 0xa510e4 */
        uint32_t v_ = 0xa510e4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4dd48u;  /* 009daa4a MOV ECX,0xb4dd48 */
    {   /* 009daa4f CALL 0x7fefb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9daa54u);
        recomp_call(c, 0x7fefb0u);
    }
    c->eip = 0x9daa4fu; recomp_jump(c, 0x9daa54u); return;
}
__attribute__((noinline)) void fn_009daa54(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009daa54 RET */
}
__attribute__((noinline)) void fn_009daa60(X86 *RECOMP_CTX c) {
    {   /* 009daa60 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009daa62 PUSH 0x7 */
        uint32_t v_ = 0x7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009daa64 PUSH 0xa510f0 */
        uint32_t v_ = 0xa510f0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009daa69 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009daa6b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009daa6d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009daa6f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009daa71 PUSH 0x24 */
        uint32_t v_ = 0x24u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009daa73 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009daa75 PUSH 0xa511d0 */
        uint32_t v_ = 0xa511d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4dd6cu;  /* 009daa7a MOV ECX,0xb4dd6c */
    {   /* 009daa7f CALL 0x7fefb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9daa84u);
        recomp_call(c, 0x7fefb0u);
    }
    c->eip = 0x9daa7fu; recomp_jump(c, 0x9daa84u); return;
}
__attribute__((noinline)) void fn_009daa84(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009daa84 RET */
}
__attribute__((noinline)) void fn_009daa90(X86 *RECOMP_CTX c) {
    {   /* 009daa90 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009daa92 PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009daa94 PUSH 0xa511d8 */
        uint32_t v_ = 0xa511d8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009daa99 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009daa9b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009daa9d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009daa9f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009daaa1 PUSH 0x30 */
        uint32_t v_ = 0x30u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009daaa3 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009daaa5 PUSH 0xa513bc */
        uint32_t v_ = 0xa513bcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4dd90u;  /* 009daaaa MOV ECX,0xb4dd90 */
    {   /* 009daaaf CALL 0x7fefb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9daab4u);
        recomp_call(c, 0x7fefb0u);
    }
    c->eip = 0x9daaafu; recomp_jump(c, 0x9daab4u); return;
}
__attribute__((noinline)) void fn_009daab4(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009daab4 RET */
}
__attribute__((noinline)) void fn_009daac0(X86 *RECOMP_CTX c) {
    {   /* 009daac0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009daac2 PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009daac4 PUSH 0xa51214 */
        uint32_t v_ = 0xa51214u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009daac9 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009daacb PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009daacd PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009daacf PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009daad1 PUSH 0x30 */
        uint32_t v_ = 0x30u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009daad3 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009daad5 PUSH 0xa513d0 */
        uint32_t v_ = 0xa513d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4ddb4u;  /* 009daada MOV ECX,0xb4ddb4 */
    {   /* 009daadf CALL 0x7fefb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9daae4u);
        recomp_call(c, 0x7fefb0u);
    }
    c->eip = 0x9daadfu; recomp_jump(c, 0x9daae4u); return;
}
__attribute__((noinline)) void fn_009daae4(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009daae4 RET */
}
__attribute__((noinline)) void fn_009daaf0(X86 *RECOMP_CTX c) {
    {   /* 009daaf0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009daaf2 PUSH 0x9 */
        uint32_t v_ = 0x9u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009daaf4 PUSH 0xa51250 */
        uint32_t v_ = 0xa51250u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009daaf9 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009daafb PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009daafd PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009daaff PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dab01 PUSH 0x90 */
        uint32_t v_ = 0x90u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dab06 PUSH 0xb4dc04 */
        uint32_t v_ = 0xb4dc04u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dab0b PUSH 0xa4edbc */
        uint32_t v_ = 0xa4edbcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4ddd8u;  /* 009dab10 MOV ECX,0xb4ddd8 */
    {   /* 009dab15 CALL 0x7fefb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9dab1au);
        recomp_call(c, 0x7fefb0u);
    }
    c->eip = 0x9dab15u; recomp_jump(c, 0x9dab1au); return;
}
__attribute__((noinline)) void fn_009dab1a(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dab1a RET */
}
__attribute__((noinline)) void fn_009dab20(X86 *RECOMP_CTX c) {
    {   /* 009dab20 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dab22 PUSH 0x5 */
        uint32_t v_ = 0x5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dab24 PUSH 0xa513e8 */
        uint32_t v_ = 0xa513e8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dab29 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dab2b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dab2d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dab2f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dab31 PUSH 0xe0 */
        uint32_t v_ = 0xe0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dab36 PUSH 0xb4ddd8 */
        uint32_t v_ = 0xb4ddd8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dab3b PUSH 0xa50188 */
        uint32_t v_ = 0xa50188u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4ddfcu;  /* 009dab40 MOV ECX,0xb4ddfc */
    {   /* 009dab45 CALL 0x7fefb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9dab4au);
        recomp_call(c, 0x7fefb0u);
    }
    c->eip = 0x9dab45u; recomp_jump(c, 0x9dab4au); return;
}
__attribute__((noinline)) void fn_009dab4a(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dab4a RET */
}
__attribute__((noinline)) void fn_009dab50(X86 *RECOMP_CTX c) {
    {   /* 009dab50 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dab52 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dab54 PUSH 0xa51490 */
        uint32_t v_ = 0xa51490u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dab59 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dab5b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dab5d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dab5f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dab61 PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dab63 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dab65 PUSH 0xa514cc */
        uint32_t v_ = 0xa514ccu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4de20u;  /* 009dab6a MOV ECX,0xb4de20 */
    {   /* 009dab6f CALL 0x7fefb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9dab74u);
        recomp_call(c, 0x7fefb0u);
    }
    c->eip = 0x9dab6fu; recomp_jump(c, 0x9dab74u); return;
}
__attribute__((noinline)) void fn_009dab74(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dab74 RET */
}
__attribute__((noinline)) void fn_009dab80(X86 *RECOMP_CTX c) {
    {   /* 009dab80 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dab82 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dab84 PUSH 0xa514a4 */
        uint32_t v_ = 0xa514a4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dab89 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dab8b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dab8d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dab8f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dab91 PUSH 0x30 */
        uint32_t v_ = 0x30u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dab93 PUSH 0xb4eaac */
        uint32_t v_ = 0xb4eaacu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dab98 PUSH 0xa514d8 */
        uint32_t v_ = 0xa514d8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4de44u;  /* 009dab9d MOV ECX,0xb4de44 */
    {   /* 009daba2 CALL 0x7fefb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9daba7u);
        recomp_call(c, 0x7fefb0u);
    }
    c->eip = 0x9daba2u; recomp_jump(c, 0x9daba7u); return;
}
__attribute__((noinline)) void fn_009daba7(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009daba7 RET */
}
__attribute__((noinline)) void fn_009dabb0(X86 *RECOMP_CTX c) {
    {   /* 009dabb0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dabb2 PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dabb4 PUSH 0xa514f0 */
        uint32_t v_ = 0xa514f0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dabb9 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dabbb PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dabbd PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dabbf PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dabc1 PUSH 0x60 */
        uint32_t v_ = 0x60u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dabc3 PUSH 0xb4ebfc */
        uint32_t v_ = 0xb4ebfcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dabc8 PUSH 0xa4ec2c */
        uint32_t v_ = 0xa4ec2cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4de68u;  /* 009dabcd MOV ECX,0xb4de68 */
    {   /* 009dabd2 CALL 0x7fefb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9dabd7u);
        recomp_call(c, 0x7fefb0u);
    }
    c->eip = 0x9dabd2u; recomp_jump(c, 0x9dabd7u); return;
}
__attribute__((noinline)) void fn_009dabd7(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dabd7 RET */
}
__attribute__((noinline)) void fn_009dabe0(X86 *RECOMP_CTX c) {
    {   /* 009dabe0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dabe2 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dabe4 PUSH 0xa51600 */
        uint32_t v_ = 0xa51600u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dabe9 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dabeb PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dabed PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dabef PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dabf1 PUSH 0x50 */
        uint32_t v_ = 0x50u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dabf3 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dabf5 PUSH 0xa51658 */
        uint32_t v_ = 0xa51658u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4deb0u;  /* 009dabfa MOV ECX,0xb4deb0 */
    {   /* 009dabff CALL 0x7fefb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9dac04u);
        recomp_call(c, 0x7fefb0u);
    }
    c->eip = 0x9dabffu; recomp_jump(c, 0x9dac04u); return;
}
__attribute__((noinline)) void fn_009dac04(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dac04 RET */
}
__attribute__((noinline)) void fn_009dac10(X86 *RECOMP_CTX c) {
    {   /* 009dac10 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dac12 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dac14 PUSH 0xa51628 */
        uint32_t v_ = 0xa51628u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dac19 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dac1b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dac1d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dac1f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dac21 PUSH 0x14 */
        uint32_t v_ = 0x14u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dac23 PUSH 0xb4eaac */
        uint32_t v_ = 0xb4eaacu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dac28 PUSH 0xa51670 */
        uint32_t v_ = 0xa51670u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4de8cu;  /* 009dac2d MOV ECX,0xb4de8c */
    {   /* 009dac32 CALL 0x7fefb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9dac37u);
        recomp_call(c, 0x7fefb0u);
    }
    c->eip = 0x9dac32u; recomp_jump(c, 0x9dac37u); return;
}
__attribute__((noinline)) void fn_009dac37(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dac37 RET */
}
__attribute__((noinline)) void fn_009dac40(X86 *RECOMP_CTX c) {
    {   /* 009dac40 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dac42 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dac44 PUSH 0xa51698 */
        uint32_t v_ = 0xa51698u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dac49 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dac4b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dac4d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dac4f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dac51 PUSH 0x14 */
        uint32_t v_ = 0x14u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dac53 PUSH 0xb4eaac */
        uint32_t v_ = 0xb4eaacu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dac58 PUSH 0xa516b4 */
        uint32_t v_ = 0xa516b4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4ded4u;  /* 009dac5d MOV ECX,0xb4ded4 */
    {   /* 009dac62 CALL 0x7fefb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9dac67u);
        recomp_call(c, 0x7fefb0u);
    }
    c->eip = 0x9dac62u; recomp_jump(c, 0x9dac67u); return;
}
__attribute__((noinline)) void fn_009dac67(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dac67 RET */
}
__attribute__((noinline)) void fn_009dac70(X86 *RECOMP_CTX c) {
    {   /* 009dac70 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dac72 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dac74 PUSH 0xa516dc */
        uint32_t v_ = 0xa516dcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dac79 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dac7b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dac7d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dac7f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dac81 PUSH 0x50 */
        uint32_t v_ = 0x50u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dac83 PUSH 0xb4eaac */
        uint32_t v_ = 0xb4eaacu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dac88 PUSH 0xa516fc */
        uint32_t v_ = 0xa516fcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4def8u;  /* 009dac8d MOV ECX,0xb4def8 */
    {   /* 009dac92 CALL 0x7fefb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9dac97u);
        recomp_call(c, 0x7fefb0u);
    }
    c->eip = 0x9dac92u; recomp_jump(c, 0x9dac97u); return;
}
__attribute__((noinline)) void fn_009dac97(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dac97 RET */
}
__attribute__((noinline)) void fn_009daca0(X86 *RECOMP_CTX c) {
    {   /* 009daca0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009daca2 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009daca4 PUSH 0xa51720 */
        uint32_t v_ = 0xa51720u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009daca9 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dacab PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dacad PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dacaf PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dacb1 PUSH 0x50 */
        uint32_t v_ = 0x50u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dacb3 PUSH 0xb4ec20 */
        uint32_t v_ = 0xb4ec20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dacb8 PUSH 0xa51788 */
        uint32_t v_ = 0xa51788u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4df1cu;  /* 009dacbd MOV ECX,0xb4df1c */
    {   /* 009dacc2 CALL 0x7fefb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9dacc7u);
        recomp_call(c, 0x7fefb0u);
    }
    c->eip = 0x9dacc2u; recomp_jump(c, 0x9dacc7u); return;
}
__attribute__((noinline)) void fn_009dacc7(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dacc7 RET */
}
__attribute__((noinline)) void fn_009dacd0(X86 *RECOMP_CTX c) {
    {   /* 009dacd0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dacd2 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dacd4 PUSH 0xa517a4 */
        uint32_t v_ = 0xa517a4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dacd9 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dacdb PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dacdd PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dacdf PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dace1 PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dace3 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dace5 PUSH 0xa517f0 */
        uint32_t v_ = 0xa517f0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4df40u;  /* 009dacea MOV ECX,0xb4df40 */
    {   /* 009dacef CALL 0x7fefb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9dacf4u);
        recomp_call(c, 0x7fefb0u);
    }
    c->eip = 0x9dacefu; recomp_jump(c, 0x9dacf4u); return;
}
__attribute__((noinline)) void fn_009dacf4(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dacf4 RET */
}
__attribute__((noinline)) void fn_009dad00(X86 *RECOMP_CTX c) {
    {   /* 009dad00 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dad02 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dad04 PUSH 0xa517cc */
        uint32_t v_ = 0xa517ccu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dad09 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dad0b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dad0d PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dad0f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dad11 PUSH 0x28 */
        uint32_t v_ = 0x28u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dad13 PUSH 0xb4ec44 */
        uint32_t v_ = 0xb4ec44u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dad18 PUSH 0xa51800 */
        uint32_t v_ = 0xa51800u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4df64u;  /* 009dad1d MOV ECX,0xb4df64 */
    {   /* 009dad22 CALL 0x7fefb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9dad27u);
        recomp_call(c, 0x7fefb0u);
    }
    c->eip = 0x9dad22u; recomp_jump(c, 0x9dad27u); return;
}
__attribute__((noinline)) void fn_009dad27(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dad27 RET */
}
__attribute__((noinline)) void fn_009dad30(X86 *RECOMP_CTX c) {
    {   /* 009dad30 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dad32 PUSH 0x6 */
        uint32_t v_ = 0x6u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dad34 PUSH 0xa51828 */
        uint32_t v_ = 0xa51828u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dad39 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dad3b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dad3d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dad3f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dad41 PUSH 0x50 */
        uint32_t v_ = 0x50u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dad43 PUSH 0xb4ec20 */
        uint32_t v_ = 0xb4ec20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dad48 PUSH 0xa41ba4 */
        uint32_t v_ = 0xa41ba4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4df88u;  /* 009dad4d MOV ECX,0xb4df88 */
    {   /* 009dad52 CALL 0x7fefb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9dad57u);
        recomp_call(c, 0x7fefb0u);
    }
    c->eip = 0x9dad52u; recomp_jump(c, 0x9dad57u); return;
}
__attribute__((noinline)) void fn_009dad57(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dad57 RET */
}
__attribute__((noinline)) void fn_009dad60(X86 *RECOMP_CTX c) {
    {   /* 009dad60 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dad62 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dad64 PUSH 0xa51920 */
        uint32_t v_ = 0xa51920u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dad69 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dad6b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dad6d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dad6f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dad71 PUSH 0x40 */
        uint32_t v_ = 0x40u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dad73 PUSH 0xb4ec20 */
        uint32_t v_ = 0xb4ec20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dad78 PUSH 0xa4ecc4 */
        uint32_t v_ = 0xa4ecc4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4dfacu;  /* 009dad7d MOV ECX,0xb4dfac */
    {   /* 009dad82 CALL 0x7fefb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9dad87u);
        recomp_call(c, 0x7fefb0u);
    }
    c->eip = 0x9dad82u; recomp_jump(c, 0x9dad87u); return;
}
__attribute__((noinline)) void fn_009dad87(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dad87 RET */
}
__attribute__((noinline)) void fn_009dad90(X86 *RECOMP_CTX c) {
    {   /* 009dad90 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dad92 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dad94 PUSH 0xa51994 */
        uint32_t v_ = 0xa51994u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dad99 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dad9b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dad9d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dad9f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dada1 PUSH 0x9c */
        uint32_t v_ = 0x9cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dada6 PUSH 0xb4ec44 */
        uint32_t v_ = 0xb4ec44u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dadab PUSH 0xa519e4 */
        uint32_t v_ = 0xa519e4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4dfd0u;  /* 009dadb0 MOV ECX,0xb4dfd0 */
    {   /* 009dadb5 CALL 0x7fefb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9dadbau);
        recomp_call(c, 0x7fefb0u);
    }
    c->eip = 0x9dadb5u; recomp_jump(c, 0x9dadbau); return;
}
__attribute__((noinline)) void fn_009dadba(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dadba RET */
}
__attribute__((noinline)) void fn_009dadc0(X86 *RECOMP_CTX c) {
    {   /* 009dadc0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dadc2 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dadc4 PUSH 0xa51a04 */
        uint32_t v_ = 0xa51a04u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dadc9 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dadcb PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dadcd PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dadcf PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dadd1 PUSH 0x28 */
        uint32_t v_ = 0x28u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dadd3 PUSH 0xb4ec44 */
        uint32_t v_ = 0xb4ec44u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dadd8 PUSH 0xa51a2c */
        uint32_t v_ = 0xa51a2cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4dff4u;  /* 009daddd MOV ECX,0xb4dff4 */
    {   /* 009dade2 CALL 0x7fefb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9dade7u);
        recomp_call(c, 0x7fefb0u);
    }
    c->eip = 0x9dade2u; recomp_jump(c, 0x9dade7u); return;
}
__attribute__((noinline)) void fn_009dade7(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dade7 RET */
}
__attribute__((noinline)) void fn_009dadf0(X86 *RECOMP_CTX c) {
    {   /* 009dadf0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dadf2 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dadf4 PUSH 0xa51a58 */
        uint32_t v_ = 0xa51a58u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dadf9 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dadfb PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dadfd PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dadff PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dae01 PUSH 0x60 */
        uint32_t v_ = 0x60u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dae03 PUSH 0xb4ebfc */
        uint32_t v_ = 0xb4ebfcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dae08 PUSH 0xa4ecac */
        uint32_t v_ = 0xa4ecacu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4e018u;  /* 009dae0d MOV ECX,0xb4e018 */
    {   /* 009dae12 CALL 0x7fefb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9dae17u);
        recomp_call(c, 0x7fefb0u);
    }
    c->eip = 0x9dae12u; recomp_jump(c, 0x9dae17u); return;
}
__attribute__((noinline)) void fn_009dae17(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dae17 RET */
}
__attribute__((noinline)) void fn_009dae20(X86 *RECOMP_CTX c) {
    {   /* 009dae20 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dae22 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dae24 PUSH 0xa51ac0 */
        uint32_t v_ = 0xa51ac0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dae29 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dae2b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dae2d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dae2f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dae31 PUSH 0x1c */
        uint32_t v_ = 0x1cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dae33 PUSH 0xb4ec44 */
        uint32_t v_ = 0xb4ec44u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dae38 PUSH 0xa51ae0 */
        uint32_t v_ = 0xa51ae0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4e03cu;  /* 009dae3d MOV ECX,0xb4e03c */
    {   /* 009dae42 CALL 0x7fefb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9dae47u);
        recomp_call(c, 0x7fefb0u);
    }
    c->eip = 0x9dae42u; recomp_jump(c, 0x9dae47u); return;
}
__attribute__((noinline)) void fn_009dae47(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dae47 RET */
}
__attribute__((noinline)) void fn_009dae50(X86 *RECOMP_CTX c) {
    {   /* 009dae50 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dae52 PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dae54 PUSH 0xa51b04 */
        uint32_t v_ = 0xa51b04u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dae59 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dae5b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dae5d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dae5f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dae61 PUSH 0x40 */
        uint32_t v_ = 0x40u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dae63 PUSH 0xb4ebfc */
        uint32_t v_ = 0xb4ebfcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dae68 PUSH 0xa4ec60 */
        uint32_t v_ = 0xa4ec60u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4e060u;  /* 009dae6d MOV ECX,0xb4e060 */
    {   /* 009dae72 CALL 0x7fefb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9dae77u);
        recomp_call(c, 0x7fefb0u);
    }
    c->eip = 0x9dae72u; recomp_jump(c, 0x9dae77u); return;
}
__attribute__((noinline)) void fn_009dae77(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dae77 RET */
}
__attribute__((noinline)) void fn_009dae80(X86 *RECOMP_CTX c) {
    {   /* 009dae80 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dae82 PUSH 0x19 */
        uint32_t v_ = 0x19u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dae84 PUSH 0xad1b10 */
        uint32_t v_ = 0xad1b10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dae89 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dae8b PUSH 0xa51c80 */
        uint32_t v_ = 0xa51c80u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dae90 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dae92 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dae94 PUSH 0xa0 */
        uint32_t v_ = 0xa0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dae99 PUSH 0xb4eaac */
        uint32_t v_ = 0xb4eaacu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dae9e PUSH 0xa40698 */
        uint32_t v_ = 0xa40698u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4e084u;  /* 009daea3 MOV ECX,0xb4e084 */
    {   /* 009daea8 CALL 0x7fefb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9daeadu);
        recomp_call(c, 0x7fefb0u);
    }
    c->eip = 0x9daea8u; recomp_jump(c, 0x9daeadu); return;
}
__attribute__((noinline)) void fn_009daead(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009daead RET */
}
__attribute__((noinline)) void fn_009daeb0(X86 *RECOMP_CTX c) {
    {   /* 009daeb0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009daeb2 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009daeb4 PUSH 0xa52228 */
        uint32_t v_ = 0xa52228u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009daeb9 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009daebb PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009daebd PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009daebf PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009daec1 PUSH 0x20 */
        uint32_t v_ = 0x20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009daec3 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009daec5 PUSH 0xa513bc */
        uint32_t v_ = 0xa513bcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4e0a8u;  /* 009daeca MOV ECX,0xb4e0a8 */
    {   /* 009daecf CALL 0x7fefb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9daed4u);
        recomp_call(c, 0x7fefb0u);
    }
    c->eip = 0x9daecfu; recomp_jump(c, 0x9daed4u); return;
}
__attribute__((noinline)) void fn_009daed4(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009daed4 RET */
}
__attribute__((noinline)) void fn_009daee0(X86 *RECOMP_CTX c) {
    {   /* 009daee0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009daee2 PUSH 0x6 */
        uint32_t v_ = 0x6u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009daee4 PUSH 0xa52250 */
        uint32_t v_ = 0xa52250u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009daee9 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009daeeb PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009daeed PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009daeef PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009daef1 PUSH 0x60 */
        uint32_t v_ = 0x60u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009daef3 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009daef5 PUSH 0xa513d0 */
        uint32_t v_ = 0xa513d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4e0ccu;  /* 009daefa MOV ECX,0xb4e0cc */
    {   /* 009daeff CALL 0x7fefb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9daf04u);
        recomp_call(c, 0x7fefb0u);
    }
    c->eip = 0x9daeffu; recomp_jump(c, 0x9daf04u); return;
}
__attribute__((noinline)) void fn_009daf04(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009daf04 RET */
}
__attribute__((noinline)) void fn_009daf10(X86 *RECOMP_CTX c) {
    {   /* 009daf10 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009daf12 PUSH 0x6 */
        uint32_t v_ = 0x6u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009daf14 PUSH 0xa522c8 */
        uint32_t v_ = 0xa522c8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009daf19 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009daf1b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009daf1d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009daf1f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009daf21 PUSH 0xa0 */
        uint32_t v_ = 0xa0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009daf26 PUSH 0xb4dc04 */
        uint32_t v_ = 0xb4dc04u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009daf2b PUSH 0xa4ed34 */
        uint32_t v_ = 0xa4ed34u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4e0f0u;  /* 009daf30 MOV ECX,0xb4e0f0 */
    {   /* 009daf35 CALL 0x7fefb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9daf3au);
        recomp_call(c, 0x7fefb0u);
    }
    c->eip = 0x9daf35u; recomp_jump(c, 0x9daf3au); return;
}
__attribute__((noinline)) void fn_009daf3a(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009daf3a RET */
}
__attribute__((noinline)) void fn_009daf40(X86 *RECOMP_CTX c) {
    {   /* 009daf40 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009daf42 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009daf44 PUSH 0xa523f8 */
        uint32_t v_ = 0xa523f8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009daf49 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009daf4b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009daf4d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009daf4f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009daf51 PUSH 0x18 */
        uint32_t v_ = 0x18u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009daf53 PUSH 0xb4eb90 */
        uint32_t v_ = 0xb4eb90u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009daf58 PUSH 0xa52474 */
        uint32_t v_ = 0xa52474u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4e114u;  /* 009daf5d MOV ECX,0xb4e114 */
    {   /* 009daf62 CALL 0x7fefb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9daf67u);
        recomp_call(c, 0x7fefb0u);
    }
    c->eip = 0x9daf62u; recomp_jump(c, 0x9daf67u); return;
}
__attribute__((noinline)) void fn_009daf67(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009daf67 RET */
}
__attribute__((noinline)) void fn_009daf70(X86 *RECOMP_CTX c) {
    {   /* 009daf70 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009daf72 PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009daf74 PUSH 0xa52490 */
        uint32_t v_ = 0xa52490u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009daf79 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009daf7b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009daf7d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009daf7f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009daf81 PUSH 0x30 */
        uint32_t v_ = 0x30u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009daf83 PUSH 0xb4dc04 */
        uint32_t v_ = 0xb4dc04u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009daf88 PUSH 0xa4ed70 */
        uint32_t v_ = 0xa4ed70u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4e138u;  /* 009daf8d MOV ECX,0xb4e138 */
    {   /* 009daf92 CALL 0x7fefb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9daf97u);
        recomp_call(c, 0x7fefb0u);
    }
    c->eip = 0x9daf92u; recomp_jump(c, 0x9daf97u); return;
}
__attribute__((noinline)) void fn_009daf97(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009daf97 RET */
}
__attribute__((noinline)) void fn_009dafa0(X86 *RECOMP_CTX c) {
    {   /* 009dafa0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dafa2 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dafa4 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dafa6 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dafa8 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dafaa PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dafac PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dafae PUSH 0xf0 */
        uint32_t v_ = 0xf0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dafb3 PUSH 0xb4e1c8 */
        uint32_t v_ = 0xb4e1c8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dafb8 PUSH 0xa4bb34 */
        uint32_t v_ = 0xa4bb34u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4e15cu;  /* 009dafbd MOV ECX,0xb4e15c */
    {   /* 009dafc2 CALL 0x7fefb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9dafc7u);
        recomp_call(c, 0x7fefb0u);
    }
    c->eip = 0x9dafc2u; recomp_jump(c, 0x9dafc7u); return;
}
__attribute__((noinline)) void fn_009dafc7(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dafc7 RET */
}
__attribute__((noinline)) void fn_009dafd0(X86 *RECOMP_CTX c) {
    {   /* 009dafd0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dafd2 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dafd4 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dafd6 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dafd8 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dafda PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dafdc PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dafde PUSH 0x100 */
        uint32_t v_ = 0x100u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dafe3 PUSH 0xb4e570 */
        uint32_t v_ = 0xb4e570u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dafe8 PUSH 0xa4bda0 */
        uint32_t v_ = 0xa4bda0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4e180u;  /* 009dafed MOV ECX,0xb4e180 */
    {   /* 009daff2 CALL 0x7fefb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9daff7u);
        recomp_call(c, 0x7fefb0u);
    }
    c->eip = 0x9daff2u; recomp_jump(c, 0x9daff7u); return;
}
__attribute__((noinline)) void fn_009daff7(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009daff7 RET */
}
__attribute__((noinline)) void fn_009db000(X86 *RECOMP_CTX c) {
    {   /* 009db000 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db002 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db004 PUSH 0xa524f8 */
        uint32_t v_ = 0xa524f8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db009 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db00b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db00d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db00f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db011 PUSH 0x18 */
        uint32_t v_ = 0x18u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db013 PUSH 0xb4eb90 */
        uint32_t v_ = 0xb4eb90u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db018 PUSH 0xa52558 */
        uint32_t v_ = 0xa52558u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4e1a4u;  /* 009db01d MOV ECX,0xb4e1a4 */
    {   /* 009db022 CALL 0x7fefb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9db027u);
        recomp_call(c, 0x7fefb0u);
    }
    c->eip = 0x9db022u; recomp_jump(c, 0x9db027u); return;
}
__attribute__((noinline)) void fn_009db027(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009db027 RET */
}
__attribute__((noinline)) void fn_009db030(X86 *RECOMP_CTX c) {
    {   /* 009db030 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db032 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db034 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db036 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db038 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db03a PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db03c PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db03e PUSH 0xf0 */
        uint32_t v_ = 0xf0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db043 PUSH 0xb4ecb0 */
        uint32_t v_ = 0xb4ecb0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db048 PUSH 0xa4bb20 */
        uint32_t v_ = 0xa4bb20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4e1c8u;  /* 009db04d MOV ECX,0xb4e1c8 */
    {   /* 009db052 CALL 0x7fefb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9db057u);
        recomp_call(c, 0x7fefb0u);
    }
    c->eip = 0x9db052u; recomp_jump(c, 0x9db057u); return;
}
__attribute__((noinline)) void fn_009db057(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009db057 RET */
}
__attribute__((noinline)) void fn_009db060(X86 *RECOMP_CTX c) {
    {   /* 009db060 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db062 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db064 PUSH 0xa52578 */
        uint32_t v_ = 0xa52578u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db069 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db06b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db06d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db06f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db071 PUSH 0x20 */
        uint32_t v_ = 0x20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db073 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db075 PUSH 0xa526e4 */
        uint32_t v_ = 0xa526e4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4e1ecu;  /* 009db07a MOV ECX,0xb4e1ec */
    {   /* 009db07f CALL 0x7fefb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9db084u);
        recomp_call(c, 0x7fefb0u);
    }
    c->eip = 0x9db07fu; recomp_jump(c, 0x9db084u); return;
}
__attribute__((noinline)) void fn_009db084(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009db084 RET */
}
__attribute__((noinline)) void fn_009db090(X86 *RECOMP_CTX c) {
    {   /* 009db090 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db092 PUSH 0x7 */
        uint32_t v_ = 0x7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db094 PUSH 0xa525a0 */
        uint32_t v_ = 0xa525a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db099 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db09b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db09d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db09f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db0a1 PUSH 0x70 */
        uint32_t v_ = 0x70u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db0a3 PUSH 0xb4ecd4 */
        uint32_t v_ = 0xb4ecd4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db0a8 PUSH 0xa4b190 */
        uint32_t v_ = 0xa4b190u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4e210u;  /* 009db0ad MOV ECX,0xb4e210 */
    {   /* 009db0b2 CALL 0x7fefb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9db0b7u);
        recomp_call(c, 0x7fefb0u);
    }
    c->eip = 0x9db0b2u; recomp_jump(c, 0x9db0b7u); return;
}
__attribute__((noinline)) void fn_009db0b7(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009db0b7 RET */
}
__attribute__((noinline)) void fn_009db0c0(X86 *RECOMP_CTX c) {
    {   /* 009db0c0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db0c2 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db0c4 PUSH 0xa526ec */
        uint32_t v_ = 0xa526ecu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db0c9 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db0cb PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db0cd PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db0cf PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db0d1 PUSH 0x130 */
        uint32_t v_ = 0x130u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db0d6 PUSH 0xb4eb6c */
        uint32_t v_ = 0xb4eb6cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db0db PUSH 0xa4be30 */
        uint32_t v_ = 0xa4be30u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4e234u;  /* 009db0e0 MOV ECX,0xb4e234 */
    {   /* 009db0e5 CALL 0x7fefb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9db0eau);
        recomp_call(c, 0x7fefb0u);
    }
    c->eip = 0x9db0e5u; recomp_jump(c, 0x9db0eau); return;
}
__attribute__((noinline)) void fn_009db0ea(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009db0ea RET */
}
__attribute__((noinline)) void fn_009db0f0(X86 *RECOMP_CTX c) {
    {   /* 009db0f0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db0f2 PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db0f4 PUSH 0xa52718 */
        uint32_t v_ = 0xa52718u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db0f9 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db0fb PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db0fd PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db0ff PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db101 PUSH 0x50 */
        uint32_t v_ = 0x50u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db103 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db105 PUSH 0xa513bc */
        uint32_t v_ = 0xa513bcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4e258u;  /* 009db10a MOV ECX,0xb4e258 */
    {   /* 009db10f CALL 0x7fefb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9db114u);
        recomp_call(c, 0x7fefb0u);
    }
    c->eip = 0x9db10fu; recomp_jump(c, 0x9db114u); return;
}
__attribute__((noinline)) void fn_009db114(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009db114 RET */
}
__attribute__((noinline)) void fn_009db120(X86 *RECOMP_CTX c) {
    {   /* 009db120 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db122 PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db124 PUSH 0xa52754 */
        uint32_t v_ = 0xa52754u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db129 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db12b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db12d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db12f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db131 PUSH 0x30 */
        uint32_t v_ = 0x30u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db133 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db135 PUSH 0xa513d0 */
        uint32_t v_ = 0xa513d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4e27cu;  /* 009db13a MOV ECX,0xb4e27c */
    {   /* 009db13f CALL 0x7fefb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9db144u);
        recomp_call(c, 0x7fefb0u);
    }
    c->eip = 0x9db13fu; recomp_jump(c, 0x9db144u); return;
}
__attribute__((noinline)) void fn_009db144(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009db144 RET */
}
__attribute__((noinline)) void fn_009db150(X86 *RECOMP_CTX c) {
    {   /* 009db150 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db152 PUSH 0x7 */
        uint32_t v_ = 0x7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db154 PUSH 0xa52790 */
        uint32_t v_ = 0xa52790u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db159 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db15b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db15d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db15f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db161 PUSH 0xa0 */
        uint32_t v_ = 0xa0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db166 PUSH 0xb4dc04 */
        uint32_t v_ = 0xb4dc04u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db16b PUSH 0xa4ee00 */
        uint32_t v_ = 0xa4ee00u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4e2a0u;  /* 009db170 MOV ECX,0xb4e2a0 */
    {   /* 009db175 CALL 0x7fefb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9db17au);
        recomp_call(c, 0x7fefb0u);
    }
    c->eip = 0x9db175u; recomp_jump(c, 0x9db17au); return;
}
__attribute__((noinline)) void fn_009db17a(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009db17a RET */
}
__attribute__((noinline)) void fn_009db180(X86 *RECOMP_CTX c) {
    {   /* 009db180 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db182 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db184 PUSH 0xa52890 */
        uint32_t v_ = 0xa52890u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db189 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db18b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db18d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db18f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db191 PUSH 0xa0 */
        uint32_t v_ = 0xa0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db196 PUSH 0xb4e408 */
        uint32_t v_ = 0xb4e408u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db19b PUSH 0xa50140 */
        uint32_t v_ = 0xa50140u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4e2c4u;  /* 009db1a0 MOV ECX,0xb4e2c4 */
    {   /* 009db1a5 CALL 0x7fefb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9db1aau);
        recomp_call(c, 0x7fefb0u);
    }
    c->eip = 0x9db1a5u; recomp_jump(c, 0x9db1aau); return;
}
__attribute__((noinline)) void fn_009db1aa(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009db1aa RET */
}
__attribute__((noinline)) void fn_009db1b0(X86 *RECOMP_CTX c) {
    {   /* 009db1b0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db1b2 PUSH 0x5 */
        uint32_t v_ = 0x5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db1b4 PUSH 0xa52910 */
        uint32_t v_ = 0xa52910u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db1b9 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db1bb PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db1bd PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db1bf PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db1c1 PUSH 0x1c */
        uint32_t v_ = 0x1cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db1c3 PUSH 0xb4eb90 */
        uint32_t v_ = 0xb4eb90u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db1c8 PUSH 0xa529bc */
        uint32_t v_ = 0xa529bcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4e2e8u;  /* 009db1cd MOV ECX,0xb4e2e8 */
    {   /* 009db1d2 CALL 0x7fefb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9db1d7u);
        recomp_call(c, 0x7fefb0u);
    }
    c->eip = 0x9db1d2u; recomp_jump(c, 0x9db1d7u); return;
}
__attribute__((noinline)) void fn_009db1d7(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009db1d7 RET */
}
__attribute__((noinline)) void fn_009db1e0(X86 *RECOMP_CTX c) {
    {   /* 009db1e0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db1e2 PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db1e4 PUSH 0xa529d8 */
        uint32_t v_ = 0xa529d8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db1e9 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db1eb PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db1ed PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db1ef PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db1f1 PUSH 0x40 */
        uint32_t v_ = 0x40u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db1f3 PUSH 0xb4dc04 */
        uint32_t v_ = 0xb4dc04u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db1f8 PUSH 0xa52a24 */
        uint32_t v_ = 0xa52a24u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4e30cu;  /* 009db1fd MOV ECX,0xb4e30c */
    {   /* 009db202 CALL 0x7fefb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9db207u);
        recomp_call(c, 0x7fefb0u);
    }
    c->eip = 0x9db202u; recomp_jump(c, 0x9db207u); return;
}
__attribute__((noinline)) void fn_009db207(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009db207 RET */
}
__attribute__((noinline)) void fn_009db210(X86 *RECOMP_CTX c) {
    {   /* 009db210 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db212 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db214 PUSH 0xad1d10 */
        uint32_t v_ = 0xad1d10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db219 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db21b PUSH 0xa52a8c */
        uint32_t v_ = 0xa52a8cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db220 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db222 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db224 PUSH 0xa0 */
        uint32_t v_ = 0xa0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db229 PUSH 0xb4dc04 */
        uint32_t v_ = 0xb4dc04u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db22e PUSH 0xa52b54 */
        uint32_t v_ = 0xa52b54u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4e330u;  /* 009db233 MOV ECX,0xb4e330 */
    {   /* 009db238 CALL 0x7fefb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9db23du);
        recomp_call(c, 0x7fefb0u);
    }
    c->eip = 0x9db238u; recomp_jump(c, 0x9db23du); return;
}
__attribute__((noinline)) void fn_009db23d(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009db23d RET */
}
__attribute__((noinline)) void fn_009db240(X86 *RECOMP_CTX c) {
    {   /* 009db240 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db242 PUSH 0x6 */
        uint32_t v_ = 0x6u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db244 PUSH 0xa52b80 */
        uint32_t v_ = 0xa52b80u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db249 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db24b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db24d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db24f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db251 PUSH 0x40 */
        uint32_t v_ = 0x40u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db253 PUSH 0xb4eaac */
        uint32_t v_ = 0xb4eaacu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db258 PUSH 0xa4b664 */
        uint32_t v_ = 0xa4b664u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4e354u;  /* 009db25d MOV ECX,0xb4e354 */
    {   /* 009db262 CALL 0x7fefb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9db267u);
        recomp_call(c, 0x7fefb0u);
    }
    c->eip = 0x9db262u; recomp_jump(c, 0x9db267u); return;
}
__attribute__((noinline)) void fn_009db267(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009db267 RET */
}
__attribute__((noinline)) void fn_009db270(X86 *RECOMP_CTX c) {
    {   /* 009db270 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db272 PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db274 PUSH 0xa52c1c */
        uint32_t v_ = 0xa52c1cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db279 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db27b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db27d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db27f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db281 PUSH 0x18 */
        uint32_t v_ = 0x18u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db283 PUSH 0xb4dc04 */
        uint32_t v_ = 0xb4dc04u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db288 PUSH 0xa4ecd4 */
        uint32_t v_ = 0xa4ecd4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4e378u;  /* 009db28d MOV ECX,0xb4e378 */
    {   /* 009db292 CALL 0x7fefb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9db297u);
        recomp_call(c, 0x7fefb0u);
    }
    c->eip = 0x9db292u; recomp_jump(c, 0x9db297u); return;
}
__attribute__((noinline)) void fn_009db297(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009db297 RET */
}
__attribute__((noinline)) void fn_009db2a0(X86 *RECOMP_CTX c) {
    {   /* 009db2a0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db2a2 PUSH 0x5 */
        uint32_t v_ = 0x5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db2a4 PUSH 0xa52c68 */
        uint32_t v_ = 0xa52c68u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db2a9 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db2ab PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db2ad PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db2af PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db2b1 PUSH 0x40 */
        uint32_t v_ = 0x40u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db2b3 PUSH 0xb4ecf8 */
        uint32_t v_ = 0xb4ecf8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db2b8 PUSH 0xa52d24 */
        uint32_t v_ = 0xa52d24u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4e39cu;  /* 009db2bd MOV ECX,0xb4e39c */
    {   /* 009db2c2 CALL 0x7fefb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9db2c7u);
        recomp_call(c, 0x7fefb0u);
    }
    c->eip = 0x9db2c2u; recomp_jump(c, 0x9db2c7u); return;
}
__attribute__((noinline)) void fn_009db2c7(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009db2c7 RET */
}
__attribute__((noinline)) void fn_009db2d0(X86 *RECOMP_CTX c) {
    {   /* 009db2d0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db2d2 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db2d4 PUSH 0xa52d40 */
        uint32_t v_ = 0xa52d40u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db2d9 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db2db PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db2dd PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db2df PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db2e1 PUSH 0x40 */
        uint32_t v_ = 0x40u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db2e3 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db2e5 PUSH 0xa513bc */
        uint32_t v_ = 0xa513bcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4e3c0u;  /* 009db2ea MOV ECX,0xb4e3c0 */
    {   /* 009db2ef CALL 0x7fefb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9db2f4u);
        recomp_call(c, 0x7fefb0u);
    }
    c->eip = 0x9db2efu; recomp_jump(c, 0x9db2f4u); return;
}
__attribute__((noinline)) void fn_009db2f4(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009db2f4 RET */
}
__attribute__((noinline)) void fn_009db300(X86 *RECOMP_CTX c) {
    {   /* 009db300 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db302 PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db304 PUSH 0xa52d90 */
        uint32_t v_ = 0xa52d90u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db309 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db30b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db30d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db30f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db311 PUSH 0x30 */
        uint32_t v_ = 0x30u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db313 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db315 PUSH 0xa513d0 */
        uint32_t v_ = 0xa513d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4e3e4u;  /* 009db31a MOV ECX,0xb4e3e4 */
    {   /* 009db31f CALL 0x7fefb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9db324u);
        recomp_call(c, 0x7fefb0u);
    }
    c->eip = 0x9db31fu; recomp_jump(c, 0x9db324u); return;
}
__attribute__((noinline)) void fn_009db324(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009db324 RET */
}
__attribute__((noinline)) void fn_009db330(X86 *RECOMP_CTX c) {
    {   /* 009db330 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db332 PUSH 0x5 */
        uint32_t v_ = 0x5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db334 PUSH 0xa52dd0 */
        uint32_t v_ = 0xa52dd0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db339 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db33b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db33d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db33f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db341 PUSH 0x90 */
        uint32_t v_ = 0x90u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db346 PUSH 0xb4dc04 */
        uint32_t v_ = 0xb4dc04u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db34b PUSH 0xa40bd8 */
        uint32_t v_ = 0xa40bd8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4e408u;  /* 009db350 MOV ECX,0xb4e408 */
    {   /* 009db355 CALL 0x7fefb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9db35au);
        recomp_call(c, 0x7fefb0u);
    }
    c->eip = 0x9db355u; recomp_jump(c, 0x9db35au); return;
}
__attribute__((noinline)) void fn_009db35a(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009db35a RET */
}
__attribute__((noinline)) void fn_009db360(X86 *RECOMP_CTX c) {
    {   /* 009db360 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db362 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db364 PUSH 0xa52e74 */
        uint32_t v_ = 0xa52e74u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db369 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db36b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db36d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db36f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db371 PUSH 0x100 */
        uint32_t v_ = 0x100u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db376 PUSH 0xb4ecb0 */
        uint32_t v_ = 0xb4ecb0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db37b PUSH 0xa4bc94 */
        uint32_t v_ = 0xa4bc94u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4e42cu;  /* 009db380 MOV ECX,0xb4e42c */
    {   /* 009db385 CALL 0x7fefb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9db38au);
        recomp_call(c, 0x7fefb0u);
    }
    c->eip = 0x9db385u; recomp_jump(c, 0x9db38au); return;
}
__attribute__((noinline)) void fn_009db38a(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009db38a RET */
}
__attribute__((noinline)) void fn_009db390(X86 *RECOMP_CTX c) {
    {   /* 009db390 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db392 PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db394 PUSH 0xa52ec0 */
        uint32_t v_ = 0xa52ec0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db399 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db39b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db39d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db39f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db3a1 PUSH 0x30 */
        uint32_t v_ = 0x30u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db3a3 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db3a5 PUSH 0xa513bc */
        uint32_t v_ = 0xa513bcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4e450u;  /* 009db3aa MOV ECX,0xb4e450 */
    {   /* 009db3af CALL 0x7fefb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9db3b4u);
        recomp_call(c, 0x7fefb0u);
    }
    c->eip = 0x9db3afu; recomp_jump(c, 0x9db3b4u); return;
}
__attribute__((noinline)) void fn_009db3b4(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009db3b4 RET */
}
__attribute__((noinline)) void fn_009db3c0(X86 *RECOMP_CTX c) {
    {   /* 009db3c0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db3c2 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db3c4 PUSH 0xa52efc */
        uint32_t v_ = 0xa52efcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db3c9 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db3cb PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db3cd PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db3cf PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db3d1 PUSH 0x20 */
        uint32_t v_ = 0x20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db3d3 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db3d5 PUSH 0xa513d0 */
        uint32_t v_ = 0xa513d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4e474u;  /* 009db3da MOV ECX,0xb4e474 */
    {   /* 009db3df CALL 0x7fefb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9db3e4u);
        recomp_call(c, 0x7fefb0u);
    }
    c->eip = 0x9db3dfu; recomp_jump(c, 0x9db3e4u); return;
}
__attribute__((noinline)) void fn_009db3e4(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009db3e4 RET */
}
__attribute__((noinline)) void fn_009db3f0(X86 *RECOMP_CTX c) {
    {   /* 009db3f0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db3f2 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db3f4 PUSH 0xa52f24 */
        uint32_t v_ = 0xa52f24u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db3f9 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db3fb PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db3fd PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db3ff PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db401 PUSH 0x60 */
        uint32_t v_ = 0x60u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db403 PUSH 0xb4dc04 */
        uint32_t v_ = 0xb4dc04u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db408 PUSH 0xa4eeac */
        uint32_t v_ = 0xa4eeacu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4e498u;  /* 009db40d MOV ECX,0xb4e498 */
    {   /* 009db412 CALL 0x7fefb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9db417u);
        recomp_call(c, 0x7fefb0u);
    }
    c->eip = 0x9db412u; recomp_jump(c, 0x9db417u); return;
}
__attribute__((noinline)) void fn_009db417(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009db417 RET */
}
__attribute__((noinline)) void fn_009db420(X86 *RECOMP_CTX c) {
    {   /* 009db420 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db422 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db424 PUSH 0xa52f4c */
        uint32_t v_ = 0xa52f4cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db429 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db42b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db42d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db42f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db431 PUSH 0x4c */
        uint32_t v_ = 0x4cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db433 PUSH 0xb4dc04 */
        uint32_t v_ = 0xb4dc04u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db438 PUSH 0xa4ee6c */
        uint32_t v_ = 0xa4ee6cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4e4bcu;  /* 009db43d MOV ECX,0xb4e4bc */
    {   /* 009db442 CALL 0x7fefb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9db447u);
        recomp_call(c, 0x7fefb0u);
    }
    c->eip = 0x9db442u; recomp_jump(c, 0x9db447u); return;
}
__attribute__((noinline)) void fn_009db447(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009db447 RET */
}
__attribute__((noinline)) void fn_009db450(X86 *RECOMP_CTX c) {
    {   /* 009db450 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db452 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db454 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db456 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db458 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db45a PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db45c PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db45e PUSH 0x100 */
        uint32_t v_ = 0x100u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db463 PUSH 0xb4e42c */
        uint32_t v_ = 0xb4e42cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db468 PUSH 0xa4bc7c */
        uint32_t v_ = 0xa4bc7cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4e4e0u;  /* 009db46d MOV ECX,0xb4e4e0 */
    {   /* 009db472 CALL 0x7fefb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9db477u);
        recomp_call(c, 0x7fefb0u);
    }
    c->eip = 0x9db472u; recomp_jump(c, 0x9db477u); return;
}
__attribute__((noinline)) void fn_009db477(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009db477 RET */
}
__attribute__((noinline)) void fn_009db480(X86 *RECOMP_CTX c) {
    {   /* 009db480 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db482 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db484 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db486 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db488 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db48a PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db48c PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db48e PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db490 PUSH 0xb4ecd4 */
        uint32_t v_ = 0xb4ecd4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db495 PUSH 0xa4bb64 */
        uint32_t v_ = 0xa4bb64u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4e504u;  /* 009db49a MOV ECX,0xb4e504 */
    {   /* 009db49f CALL 0x7fefb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9db4a4u);
        recomp_call(c, 0x7fefb0u);
    }
    c->eip = 0x9db49fu; recomp_jump(c, 0x9db4a4u); return;
}
__attribute__((noinline)) void fn_009db4a4(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009db4a4 RET */
}
__attribute__((noinline)) void fn_009db4b0(X86 *RECOMP_CTX c) {
    {   /* 009db4b0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db4b2 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db4b4 PUSH 0xa52f68 */
        uint32_t v_ = 0xa52f68u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db4b9 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db4bb PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db4bd PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db4bf PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db4c1 PUSH 0x130 */
        uint32_t v_ = 0x130u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db4c6 PUSH 0xb4eb6c */
        uint32_t v_ = 0xb4eb6cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db4cb PUSH 0xa4ebf0 */
        uint32_t v_ = 0xa4ebf0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4e528u;  /* 009db4d0 MOV ECX,0xb4e528 */
    {   /* 009db4d5 CALL 0x7fefb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9db4dau);
        recomp_call(c, 0x7fefb0u);
    }
    c->eip = 0x9db4d5u; recomp_jump(c, 0x9db4dau); return;
}
__attribute__((noinline)) void fn_009db4da(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009db4da RET */
}
__attribute__((noinline)) void fn_009db4e0(X86 *RECOMP_CTX c) {
    {   /* 009db4e0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db4e2 PUSH 0x7 */
        uint32_t v_ = 0x7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db4e4 PUSH 0xa52f80 */
        uint32_t v_ = 0xa52f80u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db4e9 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db4eb PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db4ed PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db4ef PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db4f1 PUSH 0x20 */
        uint32_t v_ = 0x20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db4f3 PUSH 0xb4dc04 */
        uint32_t v_ = 0xb4dc04u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db4f8 PUSH 0xa4ecf0 */
        uint32_t v_ = 0xa4ecf0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4e54cu;  /* 009db4fd MOV ECX,0xb4e54c */
    {   /* 009db502 CALL 0x7fefb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9db507u);
        recomp_call(c, 0x7fefb0u);
    }
    c->eip = 0x9db502u; recomp_jump(c, 0x9db507u); return;
}
__attribute__((noinline)) void fn_009db507(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009db507 RET */
}
__attribute__((noinline)) void fn_009db510(X86 *RECOMP_CTX c) {
    {   /* 009db510 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db512 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db514 PUSH 0xa53068 */
        uint32_t v_ = 0xa53068u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db519 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db51b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db51d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db51f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db521 PUSH 0x100 */
        uint32_t v_ = 0x100u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db526 PUSH 0xb4ecb0 */
        uint32_t v_ = 0xb4ecb0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db52b PUSH 0xa4bdbc */
        uint32_t v_ = 0xa4bdbcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4e570u;  /* 009db530 MOV ECX,0xb4e570 */
    {   /* 009db535 CALL 0x7fefb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9db53au);
        recomp_call(c, 0x7fefb0u);
    }
    c->eip = 0x9db535u; recomp_jump(c, 0x9db53au); return;
}
__attribute__((noinline)) void fn_009db53a(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009db53a RET */
}
__attribute__((noinline)) void fn_009db540(X86 *RECOMP_CTX c) {
    {   /* 009db540 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db542 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db544 PUSH 0xa53090 */
        uint32_t v_ = 0xa53090u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db549 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db54b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db54d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db54f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db551 PUSH 0x30 */
        uint32_t v_ = 0x30u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db553 PUSH 0xb4dc04 */
        uint32_t v_ = 0xb4dc04u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db558 PUSH 0xa4eee8 */
        uint32_t v_ = 0xa4eee8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4e594u;  /* 009db55d MOV ECX,0xb4e594 */
    {   /* 009db562 CALL 0x7fefb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9db567u);
        recomp_call(c, 0x7fefb0u);
    }
    c->eip = 0x9db562u; recomp_jump(c, 0x9db567u); return;
}
__attribute__((noinline)) void fn_009db567(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009db567 RET */
}
__attribute__((noinline)) void fn_009db570(X86 *RECOMP_CTX c) {
    {   /* 009db570 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db572 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db574 PUSH 0xa530b8 */
        uint32_t v_ = 0xa530b8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db579 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db57b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db57d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db57f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db581 PUSH 0xa0 */
        uint32_t v_ = 0xa0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db586 PUSH 0xb4d888 */
        uint32_t v_ = 0xb4d888u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db58b PUSH 0xa45e60 */
        uint32_t v_ = 0xa45e60u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4e5b8u;  /* 009db590 MOV ECX,0xb4e5b8 */
    {   /* 009db595 CALL 0x7fefb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9db59au);
        recomp_call(c, 0x7fefb0u);
    }
    c->eip = 0x9db595u; recomp_jump(c, 0x9db59au); return;
}
__attribute__((noinline)) void fn_009db59a(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009db59a RET */
}
__attribute__((noinline)) void fn_009db5a0(X86 *RECOMP_CTX c) {
    {   /* 009db5a0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db5a2 PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db5a4 PUSH 0xa53100 */
        uint32_t v_ = 0xa53100u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db5a9 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db5ab PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db5ad PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db5af PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db5b1 PUSH 0x40 */
        uint32_t v_ = 0x40u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db5b3 PUSH 0xb4ed1c */
        uint32_t v_ = 0xb4ed1cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db5b8 PUSH 0xa4efe0 */
        uint32_t v_ = 0xa4efe0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4e5dcu;  /* 009db5bd MOV ECX,0xb4e5dc */
    {   /* 009db5c2 CALL 0x7fefb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9db5c7u);
        recomp_call(c, 0x7fefb0u);
    }
    c->eip = 0x9db5c2u; recomp_jump(c, 0x9db5c7u); return;
}
__attribute__((noinline)) void fn_009db5c7(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009db5c7 RET */
}
__attribute__((noinline)) void fn_009db5d0(X86 *RECOMP_CTX c) {
    {   /* 009db5d0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db5d2 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db5d4 PUSH 0xa53154 */
        uint32_t v_ = 0xa53154u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db5d9 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db5db PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db5dd PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db5df PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db5e1 PUSH 0x18 */
        uint32_t v_ = 0x18u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db5e3 PUSH 0xb4ea3c */
        uint32_t v_ = 0xb4ea3cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db5e8 PUSH 0xa4bfb4 */
        uint32_t v_ = 0xa4bfb4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4e600u;  /* 009db5ed MOV ECX,0xb4e600 */
    {   /* 009db5f2 CALL 0x7fefb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9db5f7u);
        recomp_call(c, 0x7fefb0u);
    }
    c->eip = 0x9db5f2u; recomp_jump(c, 0x9db5f7u); return;
}
__attribute__((noinline)) void fn_009db5f7(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009db5f7 RET */
}
__attribute__((noinline)) void fn_009db600(X86 *RECOMP_CTX c) {
    {   /* 009db600 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db602 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db604 PUSH 0xa53188 */
        uint32_t v_ = 0xa53188u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db609 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db60b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db60d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db60f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db611 PUSH 0x14 */
        uint32_t v_ = 0x14u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db613 PUSH 0xb4ed40 */
        uint32_t v_ = 0xb4ed40u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db618 PUSH 0xa4bf5c */
        uint32_t v_ = 0xa4bf5cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4e624u;  /* 009db61d MOV ECX,0xb4e624 */
    {   /* 009db622 CALL 0x7fefb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9db627u);
        recomp_call(c, 0x7fefb0u);
    }
    c->eip = 0x9db622u; recomp_jump(c, 0x9db627u); return;
}
__attribute__((noinline)) void fn_009db627(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009db627 RET */
}
__attribute__((noinline)) void fn_009db630(X86 *RECOMP_CTX c) {
    {   /* 009db630 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db632 PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db634 PUSH 0xa531b4 */
        uint32_t v_ = 0xa531b4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db639 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db63b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db63d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db63f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db641 PUSH 0x60 */
        uint32_t v_ = 0x60u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db643 PUSH 0xb4ebd8 */
        uint32_t v_ = 0xb4ebd8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db648 PUSH 0xa4b164 */
        uint32_t v_ = 0xa4b164u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4e648u;  /* 009db64d MOV ECX,0xb4e648 */
    {   /* 009db652 CALL 0x7fefb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9db657u);
        recomp_call(c, 0x7fefb0u);
    }
    c->eip = 0x9db652u; recomp_jump(c, 0x9db657u); return;
}
__attribute__((noinline)) void fn_009db657(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009db657 RET */
}
__attribute__((noinline)) void fn_009db660(X86 *RECOMP_CTX c) {
    {   /* 009db660 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db662 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db664 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db666 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db668 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db66a PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db66c PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db66e PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db670 PUSH 0xb4ed1c */
        uint32_t v_ = 0xb4ed1cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db675 PUSH 0xa4be94 */
        uint32_t v_ = 0xa4be94u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4e66cu;  /* 009db67a MOV ECX,0xb4e66c */
    {   /* 009db67f CALL 0x7fefb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9db684u);
        recomp_call(c, 0x7fefb0u);
    }
    c->eip = 0x9db67fu; recomp_jump(c, 0x9db684u); return;
}
__attribute__((noinline)) void fn_009db684(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009db684 RET */
}
__attribute__((noinline)) void fn_009db690(X86 *RECOMP_CTX c) {
    {   /* 009db690 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db692 PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db694 PUSH 0xa53200 */
        uint32_t v_ = 0xa53200u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db699 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db69b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db69d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db69f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db6a1 PUSH 0xc */
        uint32_t v_ = 0xcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db6a3 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db6a5 PUSH 0xa5329c */
        uint32_t v_ = 0xa5329cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4e690u;  /* 009db6aa MOV ECX,0xb4e690 */
    {   /* 009db6af CALL 0x7fefb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9db6b4u);
        recomp_call(c, 0x7fefb0u);
    }
    c->eip = 0x9db6afu; recomp_jump(c, 0x9db6b4u); return;
}
__attribute__((noinline)) void fn_009db6b4(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009db6b4 RET */
}
__attribute__((noinline)) void fn_009db6c0(X86 *RECOMP_CTX c) {
    {   /* 009db6c0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db6c2 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db6c4 PUSH 0xa53240 */
        uint32_t v_ = 0xa53240u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db6c9 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db6cb PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db6cd PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db6cf PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db6d1 PUSH 0x38 */
        uint32_t v_ = 0x38u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db6d3 PUSH 0xb4ea3c */
        uint32_t v_ = 0xb4ea3cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db6d8 PUSH 0xa532a8 */
        uint32_t v_ = 0xa532a8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4e6b4u;  /* 009db6dd MOV ECX,0xb4e6b4 */
    {   /* 009db6e2 CALL 0x7fefb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9db6e7u);
        recomp_call(c, 0x7fefb0u);
    }
    c->eip = 0x9db6e2u; recomp_jump(c, 0x9db6e7u); return;
}
__attribute__((noinline)) void fn_009db6e7(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009db6e7 RET */
}
__attribute__((noinline)) void fn_009db6f0(X86 *RECOMP_CTX c) {
    {   /* 009db6f0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db6f2 PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db6f4 PUSH 0xa532bc */
        uint32_t v_ = 0xa532bcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db6f9 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db6fb PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db6fd PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db6ff PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db701 PUSH 0x40 */
        uint32_t v_ = 0x40u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db703 PUSH 0xb4ea18 */
        uint32_t v_ = 0xb4ea18u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db708 PUSH 0xa4f04c */
        uint32_t v_ = 0xa4f04cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4e6d8u;  /* 009db70d MOV ECX,0xb4e6d8 */
    {   /* 009db712 CALL 0x7fefb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9db717u);
        recomp_call(c, 0x7fefb0u);
    }
    c->eip = 0x9db712u; recomp_jump(c, 0x9db717u); return;
}
__attribute__((noinline)) void fn_009db717(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009db717 RET */
}
__attribute__((noinline)) void fn_009db720(X86 *RECOMP_CTX c) {
    {   /* 009db720 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db722 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db724 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db726 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db728 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db72a PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db72c PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db72e PUSH 0x18 */
        uint32_t v_ = 0x18u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db730 PUSH 0xb4ec44 */
        uint32_t v_ = 0xb4ec44u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db735 PUSH 0xa4b674 */
        uint32_t v_ = 0xa4b674u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4e6fcu;  /* 009db73a MOV ECX,0xb4e6fc */
    {   /* 009db73f CALL 0x7fefb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9db744u);
        recomp_call(c, 0x7fefb0u);
    }
    c->eip = 0x9db73fu; recomp_jump(c, 0x9db744u); return;
}
__attribute__((noinline)) void fn_009db744(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009db744 RET */
}
__attribute__((noinline)) void fn_009db750(X86 *RECOMP_CTX c) {
    {   /* 009db750 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db752 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db754 PUSH 0xa53330 */
        uint32_t v_ = 0xa53330u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db759 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db75b PUSH 0xa53324 */
        uint32_t v_ = 0xa53324u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db760 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db762 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db764 PUSH 0x90 */
        uint32_t v_ = 0x90u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db769 PUSH 0xb4ed64 */
        uint32_t v_ = 0xb4ed64u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db76e PUSH 0xa4c298 */
        uint32_t v_ = 0xa4c298u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4e720u;  /* 009db773 MOV ECX,0xb4e720 */
    {   /* 009db778 CALL 0x7fefb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9db77du);
        recomp_call(c, 0x7fefb0u);
    }
    c->eip = 0x9db778u; recomp_jump(c, 0x9db77du); return;
}
__attribute__((noinline)) void fn_009db77d(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009db77d RET */
}
__attribute__((noinline)) void fn_009db780(X86 *RECOMP_CTX c) {
    {   /* 009db780 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db782 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db784 PUSH 0xa53380 */
        uint32_t v_ = 0xa53380u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db789 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db78b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db78d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db78f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db791 PUSH 0x20 */
        uint32_t v_ = 0x20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db793 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db795 PUSH 0xa533f0 */
        uint32_t v_ = 0xa533f0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4e744u;  /* 009db79a MOV ECX,0xb4e744 */
    {   /* 009db79f CALL 0x7fefb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9db7a4u);
        recomp_call(c, 0x7fefb0u);
    }
    c->eip = 0x9db79fu; recomp_jump(c, 0x9db7a4u); return;
}
__attribute__((noinline)) void fn_009db7a4(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009db7a4 RET */
}
__attribute__((noinline)) void fn_009db7b0(X86 *RECOMP_CTX c) {
    {   /* 009db7b0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db7b2 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db7b4 PUSH 0xa533a8 */
        uint32_t v_ = 0xa533a8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db7b9 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db7bb PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db7bd PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db7bf PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db7c1 PUSH 0x1c */
        uint32_t v_ = 0x1cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db7c3 PUSH 0xb4ebd8 */
        uint32_t v_ = 0xb4ebd8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db7c8 PUSH 0xa533f4 */
        uint32_t v_ = 0xa533f4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4e768u;  /* 009db7cd MOV ECX,0xb4e768 */
    {   /* 009db7d2 CALL 0x7fefb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9db7d7u);
        recomp_call(c, 0x7fefb0u);
    }
    c->eip = 0x9db7d2u; recomp_jump(c, 0x9db7d7u); return;
}
__attribute__((noinline)) void fn_009db7d7(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009db7d7 RET */
}
__attribute__((noinline)) void fn_009db7e0(X86 *RECOMP_CTX c) {
    {   /* 009db7e0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db7e2 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db7e4 PUSH 0xa53404 */
        uint32_t v_ = 0xa53404u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db7e9 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db7eb PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db7ed PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db7ef PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db7f1 PUSH 0x14 */
        uint32_t v_ = 0x14u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db7f3 PUSH 0xb4ed40 */
        uint32_t v_ = 0xb4ed40u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db7f8 PUSH 0xa4efb0 */
        uint32_t v_ = 0xa4efb0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4e78cu;  /* 009db7fd MOV ECX,0xb4e78c */
    {   /* 009db802 CALL 0x7fefb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9db807u);
        recomp_call(c, 0x7fefb0u);
    }
    c->eip = 0x9db802u; recomp_jump(c, 0x9db807u); return;
}
__attribute__((noinline)) void fn_009db807(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009db807 RET */
}
__attribute__((noinline)) void fn_009db810(X86 *RECOMP_CTX c) {
    {   /* 009db810 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db812 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db814 PUSH 0xa53420 */
        uint32_t v_ = 0xa53420u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db819 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db81b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db81d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db81f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db821 PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db823 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db825 PUSH 0xa53468 */
        uint32_t v_ = 0xa53468u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4e7b0u;  /* 009db82a MOV ECX,0xb4e7b0 */
    {   /* 009db82f CALL 0x7fefb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9db834u);
        recomp_call(c, 0x7fefb0u);
    }
    c->eip = 0x9db82fu; recomp_jump(c, 0x9db834u); return;
}
__attribute__((noinline)) void fn_009db834(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009db834 RET */
}
__attribute__((noinline)) void fn_009db840(X86 *RECOMP_CTX c) {
    {   /* 009db840 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db842 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db844 PUSH 0xa53448 */
        uint32_t v_ = 0xa53448u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db849 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db84b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db84d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db84f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db851 PUSH 0x1c */
        uint32_t v_ = 0x1cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db853 PUSH 0xb4ea3c */
        uint32_t v_ = 0xb4ea3cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db858 PUSH 0xa4b110 */
        uint32_t v_ = 0xa4b110u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4e7d4u;  /* 009db85d MOV ECX,0xb4e7d4 */
    {   /* 009db862 CALL 0x7fefb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9db867u);
        recomp_call(c, 0x7fefb0u);
    }
    c->eip = 0x9db862u; recomp_jump(c, 0x9db867u); return;
}
__attribute__((noinline)) void fn_009db867(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009db867 RET */
}
__attribute__((noinline)) void fn_009db870(X86 *RECOMP_CTX c) {
    {   /* 009db870 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db872 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db874 PUSH 0xa53474 */
        uint32_t v_ = 0xa53474u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db879 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db87b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db87d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db87f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db881 PUSH 0x9c */
        uint32_t v_ = 0x9cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db886 PUSH 0xb4ec44 */
        uint32_t v_ = 0xb4ec44u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db88b PUSH 0xa534c8 */
        uint32_t v_ = 0xa534c8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4e7f8u;  /* 009db890 MOV ECX,0xb4e7f8 */
    {   /* 009db895 CALL 0x7fefb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9db89au);
        recomp_call(c, 0x7fefb0u);
    }
    c->eip = 0x9db895u; recomp_jump(c, 0x9db89au); return;
}
__attribute__((noinline)) void fn_009db89a(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009db89a RET */
}
__attribute__((noinline)) void fn_009db8a0(X86 *RECOMP_CTX c) {
    {   /* 009db8a0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db8a2 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db8a4 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db8a6 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db8a8 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db8aa PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db8ac PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db8ae PUSH 0x40 */
        uint32_t v_ = 0x40u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db8b0 PUSH 0xb4d684 */
        uint32_t v_ = 0xb4d684u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db8b5 PUSH 0xa534d8 */
        uint32_t v_ = 0xa534d8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4e81cu;  /* 009db8ba MOV ECX,0xb4e81c */
    {   /* 009db8bf CALL 0x7fefb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9db8c4u);
        recomp_call(c, 0x7fefb0u);
    }
    c->eip = 0x9db8bfu; recomp_jump(c, 0x9db8c4u); return;
}
__attribute__((noinline)) void fn_009db8c4(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009db8c4 RET */
}
__attribute__((noinline)) void fn_009db8d0(X86 *RECOMP_CTX c) {
    {   /* 009db8d0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db8d2 PUSH 0x5 */
        uint32_t v_ = 0x5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db8d4 PUSH 0xa53520 */
        uint32_t v_ = 0xa53520u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db8d9 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db8db PUSH 0xa53510 */
        uint32_t v_ = 0xa53510u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db8e0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db8e2 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db8e4 PUSH 0x60 */
        uint32_t v_ = 0x60u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db8e6 PUSH 0xb4ed1c */
        uint32_t v_ = 0xb4ed1cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db8eb PUSH 0xa4c060 */
        uint32_t v_ = 0xa4c060u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4e840u;  /* 009db8f0 MOV ECX,0xb4e840 */
    {   /* 009db8f5 CALL 0x7fefb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9db8fau);
        recomp_call(c, 0x7fefb0u);
    }
    c->eip = 0x9db8f5u; recomp_jump(c, 0x9db8fau); return;
}
__attribute__((noinline)) void fn_009db8fa(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009db8fa RET */
}
__attribute__((noinline)) void fn_009db900(X86 *RECOMP_CTX c) {
    {   /* 009db900 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db902 PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db904 PUSH 0xa53678 */
        uint32_t v_ = 0xa53678u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db909 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db90b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db90d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db90f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db911 PUSH 0x30 */
        uint32_t v_ = 0x30u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db913 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db915 PUSH 0xa53740 */
        uint32_t v_ = 0xa53740u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4e864u;  /* 009db91a MOV ECX,0xb4e864 */
    {   /* 009db91f CALL 0x7fefb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9db924u);
        recomp_call(c, 0x7fefb0u);
    }
    c->eip = 0x9db91fu; recomp_jump(c, 0x9db924u); return;
}
__attribute__((noinline)) void fn_009db924(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009db924 RET */
}
__attribute__((noinline)) void fn_009db930(X86 *RECOMP_CTX c) {
    {   /* 009db930 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db932 PUSH 0x5 */
        uint32_t v_ = 0x5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db934 PUSH 0xa536b8 */
        uint32_t v_ = 0xa536b8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db939 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db93b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db93d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db93f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db941 PUSH 0x50 */
        uint32_t v_ = 0x50u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db943 PUSH 0xb4ed1c */
        uint32_t v_ = 0xb4ed1cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db948 PUSH 0xa4f17c */
        uint32_t v_ = 0xa4f17cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4e888u;  /* 009db94d MOV ECX,0xb4e888 */
    {   /* 009db952 CALL 0x7fefb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9db957u);
        recomp_call(c, 0x7fefb0u);
    }
    c->eip = 0x9db952u; recomp_jump(c, 0x9db957u); return;
}
__attribute__((noinline)) void fn_009db957(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009db957 RET */
}
__attribute__((noinline)) void fn_009db960(X86 *RECOMP_CTX c) {
    {   /* 009db960 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db962 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db964 PUSH 0xa5374c */
        uint32_t v_ = 0xa5374cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db969 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db96b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db96d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db96f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db971 PUSH 0x30 */
        uint32_t v_ = 0x30u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db973 PUSH 0xb4ed1c */
        uint32_t v_ = 0xb4ed1cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db978 PUSH 0xa53780 */
        uint32_t v_ = 0xa53780u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4e8acu;  /* 009db97d MOV ECX,0xb4e8ac */
    {   /* 009db982 CALL 0x7fefb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9db987u);
        recomp_call(c, 0x7fefb0u);
    }
    c->eip = 0x9db982u; recomp_jump(c, 0x9db987u); return;
}
__attribute__((noinline)) void fn_009db987(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009db987 RET */
}
__attribute__((noinline)) void fn_009db990(X86 *RECOMP_CTX c) {
    {   /* 009db990 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db992 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db994 PUSH 0xa53798 */
        uint32_t v_ = 0xa53798u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db999 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db99b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db99d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db99f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db9a1 PUSH 0x60 */
        uint32_t v_ = 0x60u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db9a3 PUSH 0xb4ed1c */
        uint32_t v_ = 0xb4ed1cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db9a8 PUSH 0xa4f1f4 */
        uint32_t v_ = 0xa4f1f4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4e8d0u;  /* 009db9ad MOV ECX,0xb4e8d0 */
    {   /* 009db9b2 CALL 0x7fefb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9db9b7u);
        recomp_call(c, 0x7fefb0u);
    }
    c->eip = 0x9db9b2u; recomp_jump(c, 0x9db9b7u); return;
}
__attribute__((noinline)) void fn_009db9b7(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009db9b7 RET */
}
__attribute__((noinline)) void fn_009db9c0(X86 *RECOMP_CTX c) {
    {   /* 009db9c0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db9c2 PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db9c4 PUSH 0xa537c0 */
        uint32_t v_ = 0xa537c0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db9c9 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db9cb PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db9cd PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db9cf PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db9d1 PUSH 0x1c */
        uint32_t v_ = 0x1cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db9d3 PUSH 0xb4ea3c */
        uint32_t v_ = 0xb4ea3cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db9d8 PUSH 0xa5381c */
        uint32_t v_ = 0xa5381cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4e8f4u;  /* 009db9dd MOV ECX,0xb4e8f4 */
    {   /* 009db9e2 CALL 0x7fefb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9db9e7u);
        recomp_call(c, 0x7fefb0u);
    }
    c->eip = 0x9db9e2u; recomp_jump(c, 0x9db9e7u); return;
}
__attribute__((noinline)) void fn_009db9e7(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009db9e7 RET */
}
__attribute__((noinline)) void fn_009db9f0(X86 *RECOMP_CTX c) {
    {   /* 009db9f0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db9f2 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db9f4 PUSH 0xa53834 */
        uint32_t v_ = 0xa53834u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db9f9 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db9fb PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db9fd PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009db9ff PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dba01 PUSH 0x20 */
        uint32_t v_ = 0x20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dba03 PUSH 0xb4e7d4 */
        uint32_t v_ = 0xb4e7d4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dba08 PUSH 0xa4b0dc */
        uint32_t v_ = 0xa4b0dcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4e918u;  /* 009dba0d MOV ECX,0xb4e918 */
    {   /* 009dba12 CALL 0x7fefb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9dba17u);
        recomp_call(c, 0x7fefb0u);
    }
    c->eip = 0x9dba12u; recomp_jump(c, 0x9dba17u); return;
}
__attribute__((noinline)) void fn_009dba17(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dba17 RET */
}
__attribute__((noinline)) void fn_009dba20(X86 *RECOMP_CTX c) {
    {   /* 009dba20 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dba22 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dba24 PUSH 0xa53878 */
        uint32_t v_ = 0xa53878u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dba29 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dba2b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dba2d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dba2f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dba31 PUSH 0x24 */
        uint32_t v_ = 0x24u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dba33 PUSH 0xb4ec44 */
        uint32_t v_ = 0xb4ec44u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dba38 PUSH 0xa538a0 */
        uint32_t v_ = 0xa538a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4e93cu;  /* 009dba3d MOV ECX,0xb4e93c */
    {   /* 009dba42 CALL 0x7fefb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9dba47u);
        recomp_call(c, 0x7fefb0u);
    }
    c->eip = 0x9dba42u; recomp_jump(c, 0x9dba47u); return;
}
__attribute__((noinline)) void fn_009dba47(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dba47 RET */
}
__attribute__((noinline)) void fn_009dba50(X86 *RECOMP_CTX c) {
    {   /* 009dba50 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dba52 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dba54 PUSH 0xa538b8 */
        uint32_t v_ = 0xa538b8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dba59 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dba5b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dba5d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dba5f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dba61 PUSH 0x30 */
        uint32_t v_ = 0x30u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dba63 PUSH 0xb4ed1c */
        uint32_t v_ = 0xb4ed1cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dba68 PUSH 0xa4c0c8 */
        uint32_t v_ = 0xa4c0c8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4e960u;  /* 009dba6d MOV ECX,0xb4e960 */
    {   /* 009dba72 CALL 0x7fefb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9dba77u);
        recomp_call(c, 0x7fefb0u);
    }
    c->eip = 0x9dba72u; recomp_jump(c, 0x9dba77u); return;
}
__attribute__((noinline)) void fn_009dba77(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dba77 RET */
}
__attribute__((noinline)) void fn_009dba80(X86 *RECOMP_CTX c) {
    {   /* 009dba80 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dba82 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dba84 PUSH 0xa538e0 */
        uint32_t v_ = 0xa538e0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dba89 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dba8b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dba8d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dba8f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dba91 PUSH 0x14 */
        uint32_t v_ = 0x14u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dba93 PUSH 0xb4ebd8 */
        uint32_t v_ = 0xb4ebd8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dba98 PUSH 0xa5391c */
        uint32_t v_ = 0xa5391cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4e984u;  /* 009dba9d MOV ECX,0xb4e984 */
    {   /* 009dbaa2 CALL 0x7fefb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9dbaa7u);
        recomp_call(c, 0x7fefb0u);
    }
    c->eip = 0x9dbaa2u; recomp_jump(c, 0x9dbaa7u); return;
}
__attribute__((noinline)) void fn_009dbaa7(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dbaa7 RET */
}
__attribute__((noinline)) void fn_009dbab0(X86 *RECOMP_CTX c) {
    {   /* 009dbab0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dbab2 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dbab4 PUSH 0xa53928 */
        uint32_t v_ = 0xa53928u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dbab9 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dbabb PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dbabd PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dbabf PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dbac1 PUSH 0x20 */
        uint32_t v_ = 0x20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dbac3 PUSH 0xb4ed1c */
        uint32_t v_ = 0xb4ed1cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dbac8 PUSH 0xa45fbc */
        uint32_t v_ = 0xa45fbcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4e9a8u;  /* 009dbacd MOV ECX,0xb4e9a8 */
    {   /* 009dbad2 CALL 0x7fefb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9dbad7u);
        recomp_call(c, 0x7fefb0u);
    }
    c->eip = 0x9dbad2u; recomp_jump(c, 0x9dbad7u); return;
}
__attribute__((noinline)) void fn_009dbad7(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dbad7 RET */
}
__attribute__((noinline)) void fn_009dbae0(X86 *RECOMP_CTX c) {
    {   /* 009dbae0 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 009dbae1 MOV EBP,ESP */
    {   /* 009dbae3 AND ESP,0xfffffff0 */
        uint32_t r_ = (c->r[4] & 0xfffffff0u) & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 009dbae6 SUB ESP,0x40 */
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
    c->r[0] = 0xa01f00u;  /* 009dbae9 MOV EAX,0xa01f00 */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 009dbaee MOV dword ptr [ESP + 0x10],EAX */
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 009dbaf2 MOV ECX,dword ptr [ESP + 0x10] */
    wr8((c->r[4] + 0xcu), (uint8_t)((uint8_t)c->r[0]));  /* 009dbaf6 MOV byte ptr [ESP + 0xc],AL */
    wr8((c->r[4] + 0xdu), (uint8_t)((uint8_t)(c->r[0] >> 8)));  /* 009dbafa MOV byte ptr [ESP + 0xd],AH */
    c->r[0] = shr32_f(c, c->r[0], 0x10u);  /* 009dbafe SHR EAX,0x10 */
    c->r[1] = shr32_f(c, c->r[1], 0x18u);  /* 009dbb01 SHR ECX,0x18 */
    wr8((c->r[4] + 0xeu), (uint8_t)((uint8_t)c->r[0]));  /* 009dbb04 MOV byte ptr [ESP + 0xe],AL */
    wr8((c->r[4] + 0xfu), (uint8_t)((uint8_t)c->r[1]));  /* 009dbb08 MOV byte ptr [ESP + 0xf],CL */
    c->r[2] = rd32((c->r[4] + 0xcu));  /* 009dbb0c MOV EDX,dword ptr [ESP + 0xc] */
    wr32(0xad1d70u, (uint32_t)(c->r[2]));  /* 009dbb10 MOV dword ptr [0xad1d70],EDX */
    c->r[4] = c->r[5];  /* 009dbb16 MOV ESP,EBP */
    {   /* 009dbb18 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dbb19 RET */
}
__attribute__((noinline)) void fn_009dbb20(X86 *RECOMP_CTX c) {
    {   /* 009dbb20 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 009dbb21 MOV EBP,ESP */
    {   /* 009dbb23 AND ESP,0xfffffff0 */
        uint32_t r_ = (c->r[4] & 0xfffffff0u) & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 009dbb26 SUB ESP,0x40 */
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
    c->r[0] = rd32(0xad3404u);  /* 009dbb29 MOV EAX,dword ptr [0xad3404] */
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[0]));  /* 009dbb2e MOV dword ptr [ESP + 0x3c],EAX */
    c->r[0] = 0xa53950u;  /* 009dbb32 MOV EAX,0xa53950 */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 009dbb37 MOV dword ptr [ESP + 0x10],EAX */
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 009dbb3b MOV ECX,dword ptr [ESP + 0x10] */
    wr8((c->r[4] + 0xcu), (uint8_t)((uint8_t)c->r[0]));  /* 009dbb3f MOV byte ptr [ESP + 0xc],AL */
    wr8((c->r[4] + 0xdu), (uint8_t)((uint8_t)(c->r[0] >> 8)));  /* 009dbb43 MOV byte ptr [ESP + 0xd],AH */
    c->r[1] = shr32_f(c, c->r[1], 0x18u);  /* 009dbb47 SHR ECX,0x18 */
    c->r[0] = shr32_f(c, c->r[0], 0x10u);  /* 009dbb4a SHR EAX,0x10 */
    wr8((c->r[4] + 0xfu), (uint8_t)((uint8_t)c->r[1]));  /* 009dbb4d MOV byte ptr [ESP + 0xf],CL */
    c->r[1] = rd32((c->r[4] + 0x3cu));  /* 009dbb51 MOV ECX,dword ptr [ESP + 0x3c] */
    wr8((c->r[4] + 0xeu), (uint8_t)((uint8_t)c->r[0]));  /* 009dbb55 MOV byte ptr [ESP + 0xe],AL */
    c->r[2] = rd32((c->r[4] + 0xcu));  /* 009dbb59 MOV EDX,dword ptr [ESP + 0xc] */
    wr32(0xad1d7cu, (uint32_t)(c->r[2]));  /* 009dbb5d MOV dword ptr [0xad1d7c],EDX */
    {   /* 009dbb63 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x9dbb68u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x9dbb63u; recomp_jump(c, 0x9dbb68u); return;
}
__attribute__((noinline)) void fn_009dbb68(X86 *RECOMP_CTX c) {
    c->r[4] = c->r[5];  /* 009dbb68 MOV ESP,EBP */
    {   /* 009dbb6a POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dbb6b RET */
}
__attribute__((noinline)) void fn_009dbb70(X86 *RECOMP_CTX c) {
    {   /* 009dbb70 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 009dbb71 MOV EBP,ESP */
    {   /* 009dbb73 AND ESP,0xfffffff0 */
        uint32_t r_ = (c->r[4] & 0xfffffff0u) & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 009dbb76 SUB ESP,0x40 */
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
    c->r[0] = rd32(0xad3404u);  /* 009dbb79 MOV EAX,dword ptr [0xad3404] */
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[0]));  /* 009dbb7e MOV dword ptr [ESP + 0x3c],EAX */
    c->r[0] = 0xa53960u;  /* 009dbb82 MOV EAX,0xa53960 */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 009dbb87 MOV dword ptr [ESP + 0x10],EAX */
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 009dbb8b MOV ECX,dword ptr [ESP + 0x10] */
    wr8((c->r[4] + 0xcu), (uint8_t)((uint8_t)c->r[0]));  /* 009dbb8f MOV byte ptr [ESP + 0xc],AL */
    wr8((c->r[4] + 0xdu), (uint8_t)((uint8_t)(c->r[0] >> 8)));  /* 009dbb93 MOV byte ptr [ESP + 0xd],AH */
    c->r[1] = shr32_f(c, c->r[1], 0x18u);  /* 009dbb97 SHR ECX,0x18 */
    c->r[0] = shr32_f(c, c->r[0], 0x10u);  /* 009dbb9a SHR EAX,0x10 */
    wr8((c->r[4] + 0xfu), (uint8_t)((uint8_t)c->r[1]));  /* 009dbb9d MOV byte ptr [ESP + 0xf],CL */
    c->r[1] = rd32((c->r[4] + 0x3cu));  /* 009dbba1 MOV ECX,dword ptr [ESP + 0x3c] */
    wr8((c->r[4] + 0xeu), (uint8_t)((uint8_t)c->r[0]));  /* 009dbba5 MOV byte ptr [ESP + 0xe],AL */
    c->r[2] = rd32((c->r[4] + 0xcu));  /* 009dbba9 MOV EDX,dword ptr [ESP + 0xc] */
    wr32(0xad1d88u, (uint32_t)(c->r[2]));  /* 009dbbad MOV dword ptr [0xad1d88],EDX */
    {   /* 009dbbb3 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x9dbbb8u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x9dbbb3u; recomp_jump(c, 0x9dbbb8u); return;
}
__attribute__((noinline)) void fn_009dbbb8(X86 *RECOMP_CTX c) {
    c->r[4] = c->r[5];  /* 009dbbb8 MOV ESP,EBP */
    {   /* 009dbbba POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dbbbb RET */
}
__attribute__((noinline)) void fn_009dbbc0(X86 *RECOMP_CTX c) {
    {   /* 009dbbc0 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 009dbbc1 MOV EBP,ESP */
    {   /* 009dbbc3 AND ESP,0xfffffff0 */
        uint32_t r_ = (c->r[4] & 0xfffffff0u) & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 009dbbc6 SUB ESP,0x70 */
        uint32_t a_ = c->r[4], b_ = 0x70u;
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
    c->r[0] = rd32(0xad3404u);  /* 009dbbc9 MOV EAX,dword ptr [0xad3404] */
    wr32((c->r[4] + 0x6cu), (uint32_t)(c->r[0]));  /* 009dbbce MOV dword ptr [ESP + 0x6c],EAX */
    c->r[0] = 0xa53970u;  /* 009dbbd2 MOV EAX,0xa53970 */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 009dbbd7 MOV dword ptr [ESP + 0x10],EAX */
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 009dbbdb MOV ECX,dword ptr [ESP + 0x10] */
    wr8((c->r[4] + 0xcu), (uint8_t)((uint8_t)c->r[0]));  /* 009dbbdf MOV byte ptr [ESP + 0xc],AL */
    wr8((c->r[4] + 0xdu), (uint8_t)((uint8_t)(c->r[0] >> 8)));  /* 009dbbe3 MOV byte ptr [ESP + 0xd],AH */
    c->r[1] = shr32_f(c, c->r[1], 0x18u);  /* 009dbbe7 SHR ECX,0x18 */
    c->r[0] = shr32_f(c, c->r[0], 0x10u);  /* 009dbbea SHR EAX,0x10 */
    wr8((c->r[4] + 0xfu), (uint8_t)((uint8_t)c->r[1]));  /* 009dbbed MOV byte ptr [ESP + 0xf],CL */
    c->r[1] = rd32((c->r[4] + 0x6cu));  /* 009dbbf1 MOV ECX,dword ptr [ESP + 0x6c] */
    wr8((c->r[4] + 0xeu), (uint8_t)((uint8_t)c->r[0]));  /* 009dbbf5 MOV byte ptr [ESP + 0xe],AL */
    c->r[2] = rd32((c->r[4] + 0xcu));  /* 009dbbf9 MOV EDX,dword ptr [ESP + 0xc] */
    wr32(0xad1d94u, (uint32_t)(c->r[2]));  /* 009dbbfd MOV dword ptr [0xad1d94],EDX */
    {   /* 009dbc03 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x9dbc08u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x9dbc03u; recomp_jump(c, 0x9dbc08u); return;
}
__attribute__((noinline)) void fn_009dbc08(X86 *RECOMP_CTX c) {
    c->r[4] = c->r[5];  /* 009dbc08 MOV ESP,EBP */
    {   /* 009dbc0a POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dbc0b RET */
}
__attribute__((noinline)) void fn_009dbc10(X86 *RECOMP_CTX c) {
    {   /* 009dbc10 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 009dbc11 MOV EBP,ESP */
    {   /* 009dbc13 AND ESP,0xfffffff0 */
        uint32_t r_ = (c->r[4] & 0xfffffff0u) & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 009dbc16 SUB ESP,0x70 */
        uint32_t a_ = c->r[4], b_ = 0x70u;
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
    c->r[0] = rd32(0xad3404u);  /* 009dbc19 MOV EAX,dword ptr [0xad3404] */
    wr32((c->r[4] + 0x6cu), (uint32_t)(c->r[0]));  /* 009dbc1e MOV dword ptr [ESP + 0x6c],EAX */
    c->r[0] = 0xa53980u;  /* 009dbc22 MOV EAX,0xa53980 */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 009dbc27 MOV dword ptr [ESP + 0x10],EAX */
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 009dbc2b MOV ECX,dword ptr [ESP + 0x10] */
    wr8((c->r[4] + 0xcu), (uint8_t)((uint8_t)c->r[0]));  /* 009dbc2f MOV byte ptr [ESP + 0xc],AL */
    wr8((c->r[4] + 0xdu), (uint8_t)((uint8_t)(c->r[0] >> 8)));  /* 009dbc33 MOV byte ptr [ESP + 0xd],AH */
    c->r[1] = shr32_f(c, c->r[1], 0x18u);  /* 009dbc37 SHR ECX,0x18 */
    c->r[0] = shr32_f(c, c->r[0], 0x10u);  /* 009dbc3a SHR EAX,0x10 */
    wr8((c->r[4] + 0xfu), (uint8_t)((uint8_t)c->r[1]));  /* 009dbc3d MOV byte ptr [ESP + 0xf],CL */
    c->r[1] = rd32((c->r[4] + 0x6cu));  /* 009dbc41 MOV ECX,dword ptr [ESP + 0x6c] */
    wr8((c->r[4] + 0xeu), (uint8_t)((uint8_t)c->r[0]));  /* 009dbc45 MOV byte ptr [ESP + 0xe],AL */
    c->r[2] = rd32((c->r[4] + 0xcu));  /* 009dbc49 MOV EDX,dword ptr [ESP + 0xc] */
    wr32(0xad1da0u, (uint32_t)(c->r[2]));  /* 009dbc4d MOV dword ptr [0xad1da0],EDX */
    {   /* 009dbc53 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x9dbc58u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x9dbc53u; recomp_jump(c, 0x9dbc58u); return;
}
__attribute__((noinline)) void fn_009dbc58(X86 *RECOMP_CTX c) {
    c->r[4] = c->r[5];  /* 009dbc58 MOV ESP,EBP */
    {   /* 009dbc5a POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dbc5b RET */
}
__attribute__((noinline)) void fn_009dbc60(X86 *RECOMP_CTX c) {
    {   /* 009dbc60 CALL 0x814000 */
        c->r[4] -= 4; wr32(c->r[4], 0x9dbc65u);
        recomp_call(c, 0x814000u);
    }
    c->eip = 0x9dbc60u; recomp_jump(c, 0x9dbc65u); return;
}
__attribute__((noinline)) void fn_009dbc65(X86 *RECOMP_CTX c) {
    wr32(0xb4e9ccu, (uint32_t)(0xa51800u));  /* 009dbc65 MOV dword ptr [0xb4e9cc],0xa51800 */
    wr32(0xb4e9d0u, (uint32_t)(0x813fe0u));  /* 009dbc6f MOV dword ptr [0xb4e9d0],0x813fe0 */
    wr32(0xb4e9d4u, (uint32_t)(c->r[0]));  /* 009dbc79 MOV dword ptr [0xb4e9d4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dbc7e RET */
}
__attribute__((noinline)) void fn_009dbc80(X86 *RECOMP_CTX c) {
    {   /* 009dbc80 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 009dbc81 MOV EBP,ESP */
    {   /* 009dbc83 AND ESP,0xfffffff0 */
        uint32_t r_ = (c->r[4] & 0xfffffff0u) & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 009dbc86 SUB ESP,0xc0 */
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
    c->r[0] = rd32(0xad3404u);  /* 009dbc8c MOV EAX,dword ptr [0xad3404] */
    wr32((c->r[4] + 0xbcu), (uint32_t)(c->r[0]));  /* 009dbc91 MOV dword ptr [ESP + 0xbc],EAX */
    c->r[0] = 0xa39efcu;  /* 009dbc98 MOV EAX,0xa39efc */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 009dbc9d MOV dword ptr [ESP + 0x10],EAX */
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 009dbca1 MOV ECX,dword ptr [ESP + 0x10] */
    wr8((c->r[4] + 0xcu), (uint8_t)((uint8_t)c->r[0]));  /* 009dbca5 MOV byte ptr [ESP + 0xc],AL */
    wr8((c->r[4] + 0xdu), (uint8_t)((uint8_t)(c->r[0] >> 8)));  /* 009dbca9 MOV byte ptr [ESP + 0xd],AH */
    c->r[1] = shr32_f(c, c->r[1], 0x18u);  /* 009dbcad SHR ECX,0x18 */
    c->r[0] = shr32_f(c, c->r[0], 0x10u);  /* 009dbcb0 SHR EAX,0x10 */
    wr8((c->r[4] + 0xfu), (uint8_t)((uint8_t)c->r[1]));  /* 009dbcb3 MOV byte ptr [ESP + 0xf],CL */
    c->r[1] = rd32((c->r[4] + 0xbcu));  /* 009dbcb7 MOV ECX,dword ptr [ESP + 0xbc] */
    wr8((c->r[4] + 0xeu), (uint8_t)((uint8_t)c->r[0]));  /* 009dbcbe MOV byte ptr [ESP + 0xe],AL */
    c->r[2] = rd32((c->r[4] + 0xcu));  /* 009dbcc2 MOV EDX,dword ptr [ESP + 0xc] */
    wr32(0xad1dacu, (uint32_t)(c->r[2]));  /* 009dbcc6 MOV dword ptr [0xad1dac],EDX */
    {   /* 009dbccc CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x9dbcd1u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x9dbcccu; recomp_jump(c, 0x9dbcd1u); return;
}
__attribute__((noinline)) void fn_009dbcd1(X86 *RECOMP_CTX c) {
    c->r[4] = c->r[5];  /* 009dbcd1 MOV ESP,EBP */
    {   /* 009dbcd3 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dbcd4 RET */
}
__attribute__((noinline)) void fn_009dbce0(X86 *RECOMP_CTX c) {
    {   /* 009dbce0 CALL 0x814700 */
        c->r[4] -= 4; wr32(c->r[4], 0x9dbce5u);
        recomp_call(c, 0x814700u);
    }
    c->eip = 0x9dbce0u; recomp_jump(c, 0x9dbce5u); return;
}
__attribute__((noinline)) void fn_009dbce5(X86 *RECOMP_CTX c) {
    wr32(0xb4e9d8u, (uint32_t)(0xa51a2cu));  /* 009dbce5 MOV dword ptr [0xb4e9d8],0xa51a2c */
    wr32(0xb4e9dcu, (uint32_t)(0x8146e0u));  /* 009dbcef MOV dword ptr [0xb4e9dc],0x8146e0 */
    wr32(0xb4e9e0u, (uint32_t)(c->r[0]));  /* 009dbcf9 MOV dword ptr [0xb4e9e0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dbcfe RET */
}
__attribute__((noinline)) void fn_009dbd00(X86 *RECOMP_CTX c) {
    {   /* 009dbd00 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 009dbd01 MOV EBP,ESP */
    {   /* 009dbd03 AND ESP,0xfffffff0 */
        uint32_t r_ = (c->r[4] & 0xfffffff0u) & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 009dbd06 SUB ESP,0x40 */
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
    c->r[0] = rd32(0xad3404u);  /* 009dbd09 MOV EAX,dword ptr [0xad3404] */
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[0]));  /* 009dbd0e MOV dword ptr [ESP + 0x3c],EAX */
    c->r[0] = 0xa53a50u;  /* 009dbd12 MOV EAX,0xa53a50 */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 009dbd17 MOV dword ptr [ESP + 0x10],EAX */
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 009dbd1b MOV ECX,dword ptr [ESP + 0x10] */
    wr8((c->r[4] + 0xcu), (uint8_t)((uint8_t)c->r[0]));  /* 009dbd1f MOV byte ptr [ESP + 0xc],AL */
    wr8((c->r[4] + 0xdu), (uint8_t)((uint8_t)(c->r[0] >> 8)));  /* 009dbd23 MOV byte ptr [ESP + 0xd],AH */
    c->r[1] = shr32_f(c, c->r[1], 0x18u);  /* 009dbd27 SHR ECX,0x18 */
    c->r[0] = shr32_f(c, c->r[0], 0x10u);  /* 009dbd2a SHR EAX,0x10 */
    wr8((c->r[4] + 0xfu), (uint8_t)((uint8_t)c->r[1]));  /* 009dbd2d MOV byte ptr [ESP + 0xf],CL */
    c->r[1] = rd32((c->r[4] + 0x3cu));  /* 009dbd31 MOV ECX,dword ptr [ESP + 0x3c] */
    wr8((c->r[4] + 0xeu), (uint8_t)((uint8_t)c->r[0]));  /* 009dbd35 MOV byte ptr [ESP + 0xe],AL */
    c->r[2] = rd32((c->r[4] + 0xcu));  /* 009dbd39 MOV EDX,dword ptr [ESP + 0xc] */
    wr32(0xad1db8u, (uint32_t)(c->r[2]));  /* 009dbd3d MOV dword ptr [0xad1db8],EDX */
    {   /* 009dbd43 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x9dbd48u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x9dbd43u; recomp_jump(c, 0x9dbd48u); return;
}
__attribute__((noinline)) void fn_009dbd48(X86 *RECOMP_CTX c) {
    c->r[4] = c->r[5];  /* 009dbd48 MOV ESP,EBP */
    {   /* 009dbd4a POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dbd4b RET */
}
__attribute__((noinline)) void fn_009dbd50(X86 *RECOMP_CTX c) {
    {   /* 009dbd50 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 009dbd51 MOV EBP,ESP */
    {   /* 009dbd53 AND ESP,0xfffffff0 */
        uint32_t r_ = (c->r[4] & 0xfffffff0u) & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 009dbd56 SUB ESP,0x40 */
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
    c->r[0] = rd32(0xad3404u);  /* 009dbd59 MOV EAX,dword ptr [0xad3404] */
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[0]));  /* 009dbd5e MOV dword ptr [ESP + 0x3c],EAX */
    c->r[0] = 0xa53a58u;  /* 009dbd62 MOV EAX,0xa53a58 */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 009dbd67 MOV dword ptr [ESP + 0x10],EAX */
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 009dbd6b MOV ECX,dword ptr [ESP + 0x10] */
    wr8((c->r[4] + 0xcu), (uint8_t)((uint8_t)c->r[0]));  /* 009dbd6f MOV byte ptr [ESP + 0xc],AL */
    wr8((c->r[4] + 0xdu), (uint8_t)((uint8_t)(c->r[0] >> 8)));  /* 009dbd73 MOV byte ptr [ESP + 0xd],AH */
    c->r[1] = shr32_f(c, c->r[1], 0x18u);  /* 009dbd77 SHR ECX,0x18 */
    c->r[0] = shr32_f(c, c->r[0], 0x10u);  /* 009dbd7a SHR EAX,0x10 */
    wr8((c->r[4] + 0xfu), (uint8_t)((uint8_t)c->r[1]));  /* 009dbd7d MOV byte ptr [ESP + 0xf],CL */
    c->r[1] = rd32((c->r[4] + 0x3cu));  /* 009dbd81 MOV ECX,dword ptr [ESP + 0x3c] */
    wr8((c->r[4] + 0xeu), (uint8_t)((uint8_t)c->r[0]));  /* 009dbd85 MOV byte ptr [ESP + 0xe],AL */
    c->r[2] = rd32((c->r[4] + 0xcu));  /* 009dbd89 MOV EDX,dword ptr [ESP + 0xc] */
    wr32(0xad1dc4u, (uint32_t)(c->r[2]));  /* 009dbd8d MOV dword ptr [0xad1dc4],EDX */
    {   /* 009dbd93 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x9dbd98u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x9dbd93u; recomp_jump(c, 0x9dbd98u); return;
}
__attribute__((noinline)) void fn_009dbd98(X86 *RECOMP_CTX c) {
    c->r[4] = c->r[5];  /* 009dbd98 MOV ESP,EBP */
    {   /* 009dbd9a POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dbd9b RET */
}
__attribute__((noinline)) void fn_009dbda0(X86 *RECOMP_CTX c) {
    {   /* 009dbda0 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 009dbda1 MOV EBP,ESP */
    {   /* 009dbda3 AND ESP,0xfffffff0 */
        uint32_t r_ = (c->r[4] & 0xfffffff0u) & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 009dbda6 SUB ESP,0x40 */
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
    c->r[0] = rd32(0xad3404u);  /* 009dbda9 MOV EAX,dword ptr [0xad3404] */
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[0]));  /* 009dbdae MOV dword ptr [ESP + 0x3c],EAX */
    c->r[0] = 0xa53a68u;  /* 009dbdb2 MOV EAX,0xa53a68 */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 009dbdb7 MOV dword ptr [ESP + 0x10],EAX */
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 009dbdbb MOV ECX,dword ptr [ESP + 0x10] */
    wr8((c->r[4] + 0xcu), (uint8_t)((uint8_t)c->r[0]));  /* 009dbdbf MOV byte ptr [ESP + 0xc],AL */
    wr8((c->r[4] + 0xdu), (uint8_t)((uint8_t)(c->r[0] >> 8)));  /* 009dbdc3 MOV byte ptr [ESP + 0xd],AH */
    c->r[1] = shr32_f(c, c->r[1], 0x18u);  /* 009dbdc7 SHR ECX,0x18 */
    c->r[0] = shr32_f(c, c->r[0], 0x10u);  /* 009dbdca SHR EAX,0x10 */
    wr8((c->r[4] + 0xfu), (uint8_t)((uint8_t)c->r[1]));  /* 009dbdcd MOV byte ptr [ESP + 0xf],CL */
    c->r[1] = rd32((c->r[4] + 0x3cu));  /* 009dbdd1 MOV ECX,dword ptr [ESP + 0x3c] */
    wr8((c->r[4] + 0xeu), (uint8_t)((uint8_t)c->r[0]));  /* 009dbdd5 MOV byte ptr [ESP + 0xe],AL */
    c->r[2] = rd32((c->r[4] + 0xcu));  /* 009dbdd9 MOV EDX,dword ptr [ESP + 0xc] */
    wr32(0xad1dd0u, (uint32_t)(c->r[2]));  /* 009dbddd MOV dword ptr [0xad1dd0],EDX */
    {   /* 009dbde3 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x9dbde8u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x9dbde3u; recomp_jump(c, 0x9dbde8u); return;
}
__attribute__((noinline)) void fn_009dbde8(X86 *RECOMP_CTX c) {
    c->r[4] = c->r[5];  /* 009dbde8 MOV ESP,EBP */
    {   /* 009dbdea POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dbdeb RET */
}
__attribute__((noinline)) void fn_009dbdf0(X86 *RECOMP_CTX c) {
    {   /* 009dbdf0 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 009dbdf1 MOV EBP,ESP */
    {   /* 009dbdf3 AND ESP,0xfffffff0 */
        uint32_t r_ = (c->r[4] & 0xfffffff0u) & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 009dbdf6 SUB ESP,0x40 */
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
    c->r[0] = rd32(0xad3404u);  /* 009dbdf9 MOV EAX,dword ptr [0xad3404] */
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[0]));  /* 009dbdfe MOV dword ptr [ESP + 0x3c],EAX */
    c->r[0] = 0xa53a78u;  /* 009dbe02 MOV EAX,0xa53a78 */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 009dbe07 MOV dword ptr [ESP + 0x10],EAX */
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 009dbe0b MOV ECX,dword ptr [ESP + 0x10] */
    wr8((c->r[4] + 0xcu), (uint8_t)((uint8_t)c->r[0]));  /* 009dbe0f MOV byte ptr [ESP + 0xc],AL */
    wr8((c->r[4] + 0xdu), (uint8_t)((uint8_t)(c->r[0] >> 8)));  /* 009dbe13 MOV byte ptr [ESP + 0xd],AH */
    c->r[1] = shr32_f(c, c->r[1], 0x18u);  /* 009dbe17 SHR ECX,0x18 */
    c->r[0] = shr32_f(c, c->r[0], 0x10u);  /* 009dbe1a SHR EAX,0x10 */
    wr8((c->r[4] + 0xfu), (uint8_t)((uint8_t)c->r[1]));  /* 009dbe1d MOV byte ptr [ESP + 0xf],CL */
    c->r[1] = rd32((c->r[4] + 0x3cu));  /* 009dbe21 MOV ECX,dword ptr [ESP + 0x3c] */
    wr8((c->r[4] + 0xeu), (uint8_t)((uint8_t)c->r[0]));  /* 009dbe25 MOV byte ptr [ESP + 0xe],AL */
    c->r[2] = rd32((c->r[4] + 0xcu));  /* 009dbe29 MOV EDX,dword ptr [ESP + 0xc] */
    wr32(0xad1ddcu, (uint32_t)(c->r[2]));  /* 009dbe2d MOV dword ptr [0xad1ddc],EDX */
    {   /* 009dbe33 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x9dbe38u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x9dbe33u; recomp_jump(c, 0x9dbe38u); return;
}
__attribute__((noinline)) void fn_009dbe38(X86 *RECOMP_CTX c) {
    c->r[4] = c->r[5];  /* 009dbe38 MOV ESP,EBP */
    {   /* 009dbe3a POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dbe3b RET */
}
__attribute__((noinline)) void fn_009dbe40(X86 *RECOMP_CTX c) {
    {   /* 009dbe40 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 009dbe41 MOV EBP,ESP */
    {   /* 009dbe43 AND ESP,0xfffffff0 */
        uint32_t r_ = (c->r[4] & 0xfffffff0u) & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 009dbe46 SUB ESP,0x60 */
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
    c->r[0] = rd32(0xad3404u);  /* 009dbe49 MOV EAX,dword ptr [0xad3404] */
    wr32((c->r[4] + 0x5cu), (uint32_t)(c->r[0]));  /* 009dbe4e MOV dword ptr [ESP + 0x5c],EAX */
    c->r[0] = 0xa53a88u;  /* 009dbe52 MOV EAX,0xa53a88 */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 009dbe57 MOV dword ptr [ESP + 0x10],EAX */
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 009dbe5b MOV ECX,dword ptr [ESP + 0x10] */
    wr8((c->r[4] + 0xcu), (uint8_t)((uint8_t)c->r[0]));  /* 009dbe5f MOV byte ptr [ESP + 0xc],AL */
    wr8((c->r[4] + 0xdu), (uint8_t)((uint8_t)(c->r[0] >> 8)));  /* 009dbe63 MOV byte ptr [ESP + 0xd],AH */
    c->r[1] = shr32_f(c, c->r[1], 0x18u);  /* 009dbe67 SHR ECX,0x18 */
    c->r[0] = shr32_f(c, c->r[0], 0x10u);  /* 009dbe6a SHR EAX,0x10 */
    wr8((c->r[4] + 0xfu), (uint8_t)((uint8_t)c->r[1]));  /* 009dbe6d MOV byte ptr [ESP + 0xf],CL */
    c->r[1] = rd32((c->r[4] + 0x5cu));  /* 009dbe71 MOV ECX,dword ptr [ESP + 0x5c] */
    wr8((c->r[4] + 0xeu), (uint8_t)((uint8_t)c->r[0]));  /* 009dbe75 MOV byte ptr [ESP + 0xe],AL */
    c->r[2] = rd32((c->r[4] + 0xcu));  /* 009dbe79 MOV EDX,dword ptr [ESP + 0xc] */
    wr32(0xad1de8u, (uint32_t)(c->r[2]));  /* 009dbe7d MOV dword ptr [0xad1de8],EDX */
    {   /* 009dbe83 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x9dbe88u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x9dbe83u; recomp_jump(c, 0x9dbe88u); return;
}
__attribute__((noinline)) void fn_009dbe88(X86 *RECOMP_CTX c) {
    c->r[4] = c->r[5];  /* 009dbe88 MOV ESP,EBP */
    {   /* 009dbe8a POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dbe8b RET */
}
__attribute__((noinline)) void fn_009dbe90(X86 *RECOMP_CTX c) {
    {   /* 009dbe90 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 009dbe91 MOV EBP,ESP */
    {   /* 009dbe93 AND ESP,0xfffffff0 */
        uint32_t r_ = (c->r[4] & 0xfffffff0u) & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 009dbe96 SUB ESP,0xc0 */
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
    c->r[0] = rd32(0xad3404u);  /* 009dbe9c MOV EAX,dword ptr [0xad3404] */
    wr32((c->r[4] + 0xbcu), (uint32_t)(c->r[0]));  /* 009dbea1 MOV dword ptr [ESP + 0xbc],EAX */
    c->r[0] = 0xa53ab0u;  /* 009dbea8 MOV EAX,0xa53ab0 */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 009dbead MOV dword ptr [ESP + 0x10],EAX */
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 009dbeb1 MOV ECX,dword ptr [ESP + 0x10] */
    wr8((c->r[4] + 0xcu), (uint8_t)((uint8_t)c->r[0]));  /* 009dbeb5 MOV byte ptr [ESP + 0xc],AL */
    wr8((c->r[4] + 0xdu), (uint8_t)((uint8_t)(c->r[0] >> 8)));  /* 009dbeb9 MOV byte ptr [ESP + 0xd],AH */
    c->r[1] = shr32_f(c, c->r[1], 0x18u);  /* 009dbebd SHR ECX,0x18 */
    c->r[0] = shr32_f(c, c->r[0], 0x10u);  /* 009dbec0 SHR EAX,0x10 */
    wr8((c->r[4] + 0xfu), (uint8_t)((uint8_t)c->r[1]));  /* 009dbec3 MOV byte ptr [ESP + 0xf],CL */
    c->r[1] = rd32((c->r[4] + 0xbcu));  /* 009dbec7 MOV ECX,dword ptr [ESP + 0xbc] */
    wr8((c->r[4] + 0xeu), (uint8_t)((uint8_t)c->r[0]));  /* 009dbece MOV byte ptr [ESP + 0xe],AL */
    c->r[2] = rd32((c->r[4] + 0xcu));  /* 009dbed2 MOV EDX,dword ptr [ESP + 0xc] */
    wr32(0xad1df4u, (uint32_t)(c->r[2]));  /* 009dbed6 MOV dword ptr [0xad1df4],EDX */
    {   /* 009dbedc CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x9dbee1u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x9dbedcu; recomp_jump(c, 0x9dbee1u); return;
}
__attribute__((noinline)) void fn_009dbee1(X86 *RECOMP_CTX c) {
    c->r[4] = c->r[5];  /* 009dbee1 MOV ESP,EBP */
    {   /* 009dbee3 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dbee4 RET */
}
__attribute__((noinline)) void fn_009dbef0(X86 *RECOMP_CTX c) {
    {   /* 009dbef0 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 009dbef1 MOV EBP,ESP */
    {   /* 009dbef3 AND ESP,0xfffffff0 */
        uint32_t r_ = (c->r[4] & 0xfffffff0u) & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 009dbef6 SUB ESP,0x60 */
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
    c->r[0] = rd32(0xad3404u);  /* 009dbef9 MOV EAX,dword ptr [0xad3404] */
    wr32((c->r[4] + 0x5cu), (uint32_t)(c->r[0]));  /* 009dbefe MOV dword ptr [ESP + 0x5c],EAX */
    c->r[0] = 0xa53ad8u;  /* 009dbf02 MOV EAX,0xa53ad8 */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 009dbf07 MOV dword ptr [ESP + 0x10],EAX */
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 009dbf0b MOV ECX,dword ptr [ESP + 0x10] */
    wr8((c->r[4] + 0xcu), (uint8_t)((uint8_t)c->r[0]));  /* 009dbf0f MOV byte ptr [ESP + 0xc],AL */
    wr8((c->r[4] + 0xdu), (uint8_t)((uint8_t)(c->r[0] >> 8)));  /* 009dbf13 MOV byte ptr [ESP + 0xd],AH */
    c->r[1] = shr32_f(c, c->r[1], 0x18u);  /* 009dbf17 SHR ECX,0x18 */
    c->r[0] = shr32_f(c, c->r[0], 0x10u);  /* 009dbf1a SHR EAX,0x10 */
    wr8((c->r[4] + 0xfu), (uint8_t)((uint8_t)c->r[1]));  /* 009dbf1d MOV byte ptr [ESP + 0xf],CL */
    c->r[1] = rd32((c->r[4] + 0x5cu));  /* 009dbf21 MOV ECX,dword ptr [ESP + 0x5c] */
    wr8((c->r[4] + 0xeu), (uint8_t)((uint8_t)c->r[0]));  /* 009dbf25 MOV byte ptr [ESP + 0xe],AL */
    c->r[2] = rd32((c->r[4] + 0xcu));  /* 009dbf29 MOV EDX,dword ptr [ESP + 0xc] */
    wr32(0xad1e00u, (uint32_t)(c->r[2]));  /* 009dbf2d MOV dword ptr [0xad1e00],EDX */
    {   /* 009dbf33 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x9dbf38u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x9dbf33u; recomp_jump(c, 0x9dbf38u); return;
}
__attribute__((noinline)) void fn_009dbf38(X86 *RECOMP_CTX c) {
    c->r[4] = c->r[5];  /* 009dbf38 MOV ESP,EBP */
    {   /* 009dbf3a POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dbf3b RET */
}
__attribute__((noinline)) void fn_009dbf40(X86 *RECOMP_CTX c) {
    {   /* 009dbf40 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 009dbf41 MOV EBP,ESP */
    {   /* 009dbf43 AND ESP,0xfffffff0 */
        uint32_t r_ = (c->r[4] & 0xfffffff0u) & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 009dbf46 SUB ESP,0x60 */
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
    c->r[0] = rd32(0xad3404u);  /* 009dbf49 MOV EAX,dword ptr [0xad3404] */
    wr32((c->r[4] + 0x5cu), (uint32_t)(c->r[0]));  /* 009dbf4e MOV dword ptr [ESP + 0x5c],EAX */
    c->r[0] = 0xa53b38u;  /* 009dbf52 MOV EAX,0xa53b38 */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 009dbf57 MOV dword ptr [ESP + 0x10],EAX */
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 009dbf5b MOV ECX,dword ptr [ESP + 0x10] */
    wr8((c->r[4] + 0xcu), (uint8_t)((uint8_t)c->r[0]));  /* 009dbf5f MOV byte ptr [ESP + 0xc],AL */
    wr8((c->r[4] + 0xdu), (uint8_t)((uint8_t)(c->r[0] >> 8)));  /* 009dbf63 MOV byte ptr [ESP + 0xd],AH */
    c->r[1] = shr32_f(c, c->r[1], 0x18u);  /* 009dbf67 SHR ECX,0x18 */
    c->r[0] = shr32_f(c, c->r[0], 0x10u);  /* 009dbf6a SHR EAX,0x10 */
    wr8((c->r[4] + 0xfu), (uint8_t)((uint8_t)c->r[1]));  /* 009dbf6d MOV byte ptr [ESP + 0xf],CL */
    c->r[1] = rd32((c->r[4] + 0x5cu));  /* 009dbf71 MOV ECX,dword ptr [ESP + 0x5c] */
    wr8((c->r[4] + 0xeu), (uint8_t)((uint8_t)c->r[0]));  /* 009dbf75 MOV byte ptr [ESP + 0xe],AL */
    c->r[2] = rd32((c->r[4] + 0xcu));  /* 009dbf79 MOV EDX,dword ptr [ESP + 0xc] */
    wr32(0xad1e0cu, (uint32_t)(c->r[2]));  /* 009dbf7d MOV dword ptr [0xad1e0c],EDX */
    {   /* 009dbf83 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x9dbf88u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x9dbf83u; recomp_jump(c, 0x9dbf88u); return;
}
__attribute__((noinline)) void fn_009dbf88(X86 *RECOMP_CTX c) {
    c->r[4] = c->r[5];  /* 009dbf88 MOV ESP,EBP */
    {   /* 009dbf8a POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dbf8b RET */
}
__attribute__((noinline)) void fn_009dbf90(X86 *RECOMP_CTX c) {
    {   /* 009dbf90 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 009dbf91 MOV EBP,ESP */
    {   /* 009dbf93 AND ESP,0xfffffff0 */
        uint32_t r_ = (c->r[4] & 0xfffffff0u) & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 009dbf96 SUB ESP,0x40 */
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
    c->r[0] = rd32(0xad3404u);  /* 009dbf99 MOV EAX,dword ptr [0xad3404] */
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[0]));  /* 009dbf9e MOV dword ptr [ESP + 0x3c],EAX */
    c->r[0] = 0xa53b70u;  /* 009dbfa2 MOV EAX,0xa53b70 */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 009dbfa7 MOV dword ptr [ESP + 0x10],EAX */
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 009dbfab MOV ECX,dword ptr [ESP + 0x10] */
    wr8((c->r[4] + 0xcu), (uint8_t)((uint8_t)c->r[0]));  /* 009dbfaf MOV byte ptr [ESP + 0xc],AL */
    wr8((c->r[4] + 0xdu), (uint8_t)((uint8_t)(c->r[0] >> 8)));  /* 009dbfb3 MOV byte ptr [ESP + 0xd],AH */
    c->r[1] = shr32_f(c, c->r[1], 0x18u);  /* 009dbfb7 SHR ECX,0x18 */
    c->r[0] = shr32_f(c, c->r[0], 0x10u);  /* 009dbfba SHR EAX,0x10 */
    wr8((c->r[4] + 0xfu), (uint8_t)((uint8_t)c->r[1]));  /* 009dbfbd MOV byte ptr [ESP + 0xf],CL */
    c->r[1] = rd32((c->r[4] + 0x3cu));  /* 009dbfc1 MOV ECX,dword ptr [ESP + 0x3c] */
    wr8((c->r[4] + 0xeu), (uint8_t)((uint8_t)c->r[0]));  /* 009dbfc5 MOV byte ptr [ESP + 0xe],AL */
    c->r[2] = rd32((c->r[4] + 0xcu));  /* 009dbfc9 MOV EDX,dword ptr [ESP + 0xc] */
    wr32(0xad1e18u, (uint32_t)(c->r[2]));  /* 009dbfcd MOV dword ptr [0xad1e18],EDX */
    {   /* 009dbfd3 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x9dbfd8u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x9dbfd3u; recomp_jump(c, 0x9dbfd8u); return;
}
__attribute__((noinline)) void fn_009dbfd8(X86 *RECOMP_CTX c) {
    c->r[4] = c->r[5];  /* 009dbfd8 MOV ESP,EBP */
    {   /* 009dbfda POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dbfdb RET */
}
__attribute__((noinline)) void fn_009dbfe0(X86 *RECOMP_CTX c) {
    {   /* 009dbfe0 CALL 0x816d60 */
        c->r[4] -= 4; wr32(c->r[4], 0x9dbfe5u);
        recomp_call(c, 0x816d60u);
    }
    c->eip = 0x9dbfe0u; recomp_jump(c, 0x9dbfe5u); return;
}
__attribute__((noinline)) void fn_009dbfe5(X86 *RECOMP_CTX c) {
    wr32(0xb4e9e4u, (uint32_t)(0xa4e988u));  /* 009dbfe5 MOV dword ptr [0xb4e9e4],0xa4e988 */
    wr32(0xb4e9e8u, (uint32_t)(0x816d40u));  /* 009dbfef MOV dword ptr [0xb4e9e8],0x816d40 */
    wr32(0xb4e9ecu, (uint32_t)(c->r[0]));  /* 009dbff9 MOV dword ptr [0xb4e9ec],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dbffe RET */
}
__attribute__((noinline)) void fn_009dc000(X86 *RECOMP_CTX c) {
    {   /* 009dc000 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 009dc001 MOV EBP,ESP */
    {   /* 009dc003 AND ESP,0xfffffff0 */
        uint32_t r_ = (c->r[4] & 0xfffffff0u) & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 009dc006 SUB ESP,0xc0 */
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
    c->r[0] = rd32(0xad3404u);  /* 009dc00c MOV EAX,dword ptr [0xad3404] */
    wr32((c->r[4] + 0xbcu), (uint32_t)(c->r[0]));  /* 009dc011 MOV dword ptr [ESP + 0xbc],EAX */
    c->r[0] = 0xa53c08u;  /* 009dc018 MOV EAX,0xa53c08 */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 009dc01d MOV dword ptr [ESP + 0x10],EAX */
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 009dc021 MOV ECX,dword ptr [ESP + 0x10] */
    wr8((c->r[4] + 0xcu), (uint8_t)((uint8_t)c->r[0]));  /* 009dc025 MOV byte ptr [ESP + 0xc],AL */
    wr8((c->r[4] + 0xdu), (uint8_t)((uint8_t)(c->r[0] >> 8)));  /* 009dc029 MOV byte ptr [ESP + 0xd],AH */
    c->r[1] = shr32_f(c, c->r[1], 0x18u);  /* 009dc02d SHR ECX,0x18 */
    c->r[0] = shr32_f(c, c->r[0], 0x10u);  /* 009dc030 SHR EAX,0x10 */
    wr8((c->r[4] + 0xfu), (uint8_t)((uint8_t)c->r[1]));  /* 009dc033 MOV byte ptr [ESP + 0xf],CL */
    c->r[1] = rd32((c->r[4] + 0xbcu));  /* 009dc037 MOV ECX,dword ptr [ESP + 0xbc] */
    wr8((c->r[4] + 0xeu), (uint8_t)((uint8_t)c->r[0]));  /* 009dc03e MOV byte ptr [ESP + 0xe],AL */
    c->r[2] = rd32((c->r[4] + 0xcu));  /* 009dc042 MOV EDX,dword ptr [ESP + 0xc] */
    wr32(0xad1e24u, (uint32_t)(c->r[2]));  /* 009dc046 MOV dword ptr [0xad1e24],EDX */
    {   /* 009dc04c CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x9dc051u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x9dc04cu; recomp_jump(c, 0x9dc051u); return;
}
__attribute__((noinline)) void fn_009dc051(X86 *RECOMP_CTX c) {
    c->r[4] = c->r[5];  /* 009dc051 MOV ESP,EBP */
    {   /* 009dc053 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dc054 RET */
}
__attribute__((noinline)) void fn_009dc060(X86 *RECOMP_CTX c) {
    {   /* 009dc060 CALL 0x817140 */
        c->r[4] -= 4; wr32(c->r[4], 0x9dc065u);
        recomp_call(c, 0x817140u);
    }
    c->eip = 0x9dc060u; recomp_jump(c, 0x9dc065u); return;
}
__attribute__((noinline)) void fn_009dc065(X86 *RECOMP_CTX c) {
    wr32(0xb4e9f0u, (uint32_t)(0xa534d8u));  /* 009dc065 MOV dword ptr [0xb4e9f0],0xa534d8 */
    wr32(0xb4e9f4u, (uint32_t)(0x817120u));  /* 009dc06f MOV dword ptr [0xb4e9f4],0x817120 */
    wr32(0xb4e9f8u, (uint32_t)(c->r[0]));  /* 009dc079 MOV dword ptr [0xb4e9f8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dc07e RET */
}
__attribute__((noinline)) void fn_009dc080(X86 *RECOMP_CTX c) {
    {   /* 009dc080 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 009dc081 MOV EBP,ESP */
    {   /* 009dc083 AND ESP,0xfffffff0 */
        uint32_t r_ = (c->r[4] & 0xfffffff0u) & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 009dc086 SUB ESP,0x50 */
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
    c->r[0] = rd32(0xad3404u);  /* 009dc089 MOV EAX,dword ptr [0xad3404] */
    wr32((c->r[4] + 0x4cu), (uint32_t)(c->r[0]));  /* 009dc08e MOV dword ptr [ESP + 0x4c],EAX */
    c->r[0] = 0xa53c58u;  /* 009dc092 MOV EAX,0xa53c58 */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 009dc097 MOV dword ptr [ESP + 0x10],EAX */
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 009dc09b MOV ECX,dword ptr [ESP + 0x10] */
    wr8((c->r[4] + 0xcu), (uint8_t)((uint8_t)c->r[0]));  /* 009dc09f MOV byte ptr [ESP + 0xc],AL */
    wr8((c->r[4] + 0xdu), (uint8_t)((uint8_t)(c->r[0] >> 8)));  /* 009dc0a3 MOV byte ptr [ESP + 0xd],AH */
    c->r[1] = shr32_f(c, c->r[1], 0x18u);  /* 009dc0a7 SHR ECX,0x18 */
    c->r[0] = shr32_f(c, c->r[0], 0x10u);  /* 009dc0aa SHR EAX,0x10 */
    wr8((c->r[4] + 0xfu), (uint8_t)((uint8_t)c->r[1]));  /* 009dc0ad MOV byte ptr [ESP + 0xf],CL */
    c->r[1] = rd32((c->r[4] + 0x4cu));  /* 009dc0b1 MOV ECX,dword ptr [ESP + 0x4c] */
    wr8((c->r[4] + 0xeu), (uint8_t)((uint8_t)c->r[0]));  /* 009dc0b5 MOV byte ptr [ESP + 0xe],AL */
    c->r[2] = rd32((c->r[4] + 0xcu));  /* 009dc0b9 MOV EDX,dword ptr [ESP + 0xc] */
    wr32(0xad1e30u, (uint32_t)(c->r[2]));  /* 009dc0bd MOV dword ptr [0xad1e30],EDX */
    {   /* 009dc0c3 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x9dc0c8u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x9dc0c3u; recomp_jump(c, 0x9dc0c8u); return;
}
__attribute__((noinline)) void fn_009dc0c8(X86 *RECOMP_CTX c) {
    c->r[4] = c->r[5];  /* 009dc0c8 MOV ESP,EBP */
    {   /* 009dc0ca POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dc0cb RET */
}
__attribute__((noinline)) void fn_009dc0d0(X86 *RECOMP_CTX c) {
    {   /* 009dc0d0 CALL 0x817570 */
        c->r[4] -= 4; wr32(c->r[4], 0x9dc0d5u);
        recomp_call(c, 0x817570u);
    }
    c->eip = 0x9dc0d0u; recomp_jump(c, 0x9dc0d5u); return;
}
__attribute__((noinline)) void fn_009dc0d5(X86 *RECOMP_CTX c) {
    wr32(0xb4e9fcu, (uint32_t)(0xa5381cu));  /* 009dc0d5 MOV dword ptr [0xb4e9fc],0xa5381c */
    wr32(0xb4ea00u, (uint32_t)(0x817550u));  /* 009dc0df MOV dword ptr [0xb4ea00],0x817550 */
    wr32(0xb4ea04u, (uint32_t)(c->r[0]));  /* 009dc0e9 MOV dword ptr [0xb4ea04],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dc0ee RET */
}
__attribute__((noinline)) void fn_009dc0f0(X86 *RECOMP_CTX c) {
    {   /* 009dc0f0 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 009dc0f1 MOV EBP,ESP */
    {   /* 009dc0f3 AND ESP,0xfffffff0 */
        uint32_t r_ = (c->r[4] & 0xfffffff0u) & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 009dc0f6 SUB ESP,0x50 */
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
    c->r[0] = rd32(0xad3404u);  /* 009dc0f9 MOV EAX,dword ptr [0xad3404] */
    wr32((c->r[4] + 0x4cu), (uint32_t)(c->r[0]));  /* 009dc0fe MOV dword ptr [ESP + 0x4c],EAX */
    c->r[0] = 0xa53cfcu;  /* 009dc102 MOV EAX,0xa53cfc */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 009dc107 MOV dword ptr [ESP + 0x10],EAX */
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 009dc10b MOV ECX,dword ptr [ESP + 0x10] */
    wr8((c->r[4] + 0xcu), (uint8_t)((uint8_t)c->r[0]));  /* 009dc10f MOV byte ptr [ESP + 0xc],AL */
    wr8((c->r[4] + 0xdu), (uint8_t)((uint8_t)(c->r[0] >> 8)));  /* 009dc113 MOV byte ptr [ESP + 0xd],AH */
    c->r[1] = shr32_f(c, c->r[1], 0x18u);  /* 009dc117 SHR ECX,0x18 */
    c->r[0] = shr32_f(c, c->r[0], 0x10u);  /* 009dc11a SHR EAX,0x10 */
    wr8((c->r[4] + 0xfu), (uint8_t)((uint8_t)c->r[1]));  /* 009dc11d MOV byte ptr [ESP + 0xf],CL */
    c->r[1] = rd32((c->r[4] + 0x4cu));  /* 009dc121 MOV ECX,dword ptr [ESP + 0x4c] */
    wr8((c->r[4] + 0xeu), (uint8_t)((uint8_t)c->r[0]));  /* 009dc125 MOV byte ptr [ESP + 0xe],AL */
    c->r[2] = rd32((c->r[4] + 0xcu));  /* 009dc129 MOV EDX,dword ptr [ESP + 0xc] */
    wr32(0xad1e3cu, (uint32_t)(c->r[2]));  /* 009dc12d MOV dword ptr [0xad1e3c],EDX */
    {   /* 009dc133 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x9dc138u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x9dc133u; recomp_jump(c, 0x9dc138u); return;
}
__attribute__((noinline)) void fn_009dc138(X86 *RECOMP_CTX c) {
    c->r[4] = c->r[5];  /* 009dc138 MOV ESP,EBP */
    {   /* 009dc13a POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dc13b RET */
}
__attribute__((noinline)) void fn_009dc140(X86 *RECOMP_CTX c) {
    {   /* 009dc140 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 009dc141 MOV EBP,ESP */
    {   /* 009dc143 AND ESP,0xfffffff0 */
        uint32_t r_ = (c->r[4] & 0xfffffff0u) & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 009dc146 SUB ESP,0x40 */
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
    c->r[0] = rd32(0xad3404u);  /* 009dc149 MOV EAX,dword ptr [0xad3404] */
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[0]));  /* 009dc14e MOV dword ptr [ESP + 0x3c],EAX */
    c->r[0] = 0xa53d0cu;  /* 009dc152 MOV EAX,0xa53d0c */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 009dc157 MOV dword ptr [ESP + 0x10],EAX */
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 009dc15b MOV ECX,dword ptr [ESP + 0x10] */
    wr8((c->r[4] + 0xcu), (uint8_t)((uint8_t)c->r[0]));  /* 009dc15f MOV byte ptr [ESP + 0xc],AL */
    wr8((c->r[4] + 0xdu), (uint8_t)((uint8_t)(c->r[0] >> 8)));  /* 009dc163 MOV byte ptr [ESP + 0xd],AH */
    c->r[1] = shr32_f(c, c->r[1], 0x18u);  /* 009dc167 SHR ECX,0x18 */
    c->r[0] = shr32_f(c, c->r[0], 0x10u);  /* 009dc16a SHR EAX,0x10 */
    wr8((c->r[4] + 0xfu), (uint8_t)((uint8_t)c->r[1]));  /* 009dc16d MOV byte ptr [ESP + 0xf],CL */
    c->r[1] = rd32((c->r[4] + 0x3cu));  /* 009dc171 MOV ECX,dword ptr [ESP + 0x3c] */
    wr8((c->r[4] + 0xeu), (uint8_t)((uint8_t)c->r[0]));  /* 009dc175 MOV byte ptr [ESP + 0xe],AL */
    c->r[2] = rd32((c->r[4] + 0xcu));  /* 009dc179 MOV EDX,dword ptr [ESP + 0xc] */
    wr32(0xad1e48u, (uint32_t)(c->r[2]));  /* 009dc17d MOV dword ptr [0xad1e48],EDX */
    {   /* 009dc183 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x9dc188u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x9dc183u; recomp_jump(c, 0x9dc188u); return;
}
__attribute__((noinline)) void fn_009dc188(X86 *RECOMP_CTX c) {
    c->r[4] = c->r[5];  /* 009dc188 MOV ESP,EBP */
    {   /* 009dc18a POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dc18b RET */
}
__attribute__((noinline)) void fn_009dc190(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb4d0fcu);  /* 009dc190 MOV EAX,dword ptr [0xb4d0fc] */
    wr32(0xad1e50u, (uint32_t)(c->r[0]));  /* 009dc195 MOV dword ptr [0xad1e50],EAX */
    wr32(0xb4d0fcu, (uint32_t)(0xad1e4cu));  /* 009dc19a MOV dword ptr [0xb4d0fc],0xad1e4c */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dc1a4 RET */
}
__attribute__((noinline)) void fn_009dc1b0(X86 *RECOMP_CTX c) {
    {   /* 009dc1b0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc1b2 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc1b4 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc1b6 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc1b8 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc1ba PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc1bc PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc1be PUSH 0xc */
        uint32_t v_ = 0xcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc1c0 PUSH 0xb4ebd8 */
        uint32_t v_ = 0xb4ebd8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc1c5 PUSH 0xa54540 */
        uint32_t v_ = 0xa54540u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4ea18u;  /* 009dc1ca MOV ECX,0xb4ea18 */
    {   /* 009dc1cf CALL 0x7fefb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9dc1d4u);
        recomp_call(c, 0x7fefb0u);
    }
    c->eip = 0x9dc1cfu; recomp_jump(c, 0x9dc1d4u); return;
}
__attribute__((noinline)) void fn_009dc1d4(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dc1d4 RET */
}
__attribute__((noinline)) void fn_009dc1e0(X86 *RECOMP_CTX c) {
    {   /* 009dc1e0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc1e2 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc1e4 PUSH 0xa54554 */
        uint32_t v_ = 0xa54554u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc1e9 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc1eb PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc1ed PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc1ef PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc1f1 PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc1f3 PUSH 0xb4ebd8 */
        uint32_t v_ = 0xb4ebd8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc1f8 PUSH 0xa54578 */
        uint32_t v_ = 0xa54578u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4ea3cu;  /* 009dc1fd MOV ECX,0xb4ea3c */
    {   /* 009dc202 CALL 0x7fefb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9dc207u);
        recomp_call(c, 0x7fefb0u);
    }
    c->eip = 0x9dc202u; recomp_jump(c, 0x9dc207u); return;
}
__attribute__((noinline)) void fn_009dc207(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dc207 RET */
}
__attribute__((noinline)) void fn_009dc210(X86 *RECOMP_CTX c) {
    {   /* 009dc210 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc212 PUSH 0xa */
        uint32_t v_ = 0xau;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc214 PUSH 0xa54810 */
        uint32_t v_ = 0xa54810u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc219 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc21b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc21d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc21f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc221 PUSH 0x40 */
        uint32_t v_ = 0x40u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc223 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc225 PUSH 0xa54978 */
        uint32_t v_ = 0xa54978u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4ea60u;  /* 009dc22a MOV ECX,0xb4ea60 */
    {   /* 009dc22f CALL 0x7fefb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9dc234u);
        recomp_call(c, 0x7fefb0u);
    }
    c->eip = 0x9dc22fu; recomp_jump(c, 0x9dc234u); return;
}
__attribute__((noinline)) void fn_009dc234(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dc234 RET */
}
__attribute__((noinline)) void fn_009dc240(X86 *RECOMP_CTX c) {
    {   /* 009dc240 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc242 PUSH 0x9 */
        uint32_t v_ = 0x9u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc244 PUSH 0xa54990 */
        uint32_t v_ = 0xa54990u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc249 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc24b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc24d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc24f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc251 PUSH 0x30 */
        uint32_t v_ = 0x30u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc253 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc255 PUSH 0xa54ad8 */
        uint32_t v_ = 0xa54ad8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4ea84u;  /* 009dc25a MOV ECX,0xb4ea84 */
    {   /* 009dc25f CALL 0x7fefb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9dc264u);
        recomp_call(c, 0x7fefb0u);
    }
    c->eip = 0x9dc25fu; recomp_jump(c, 0x9dc264u); return;
}
__attribute__((noinline)) void fn_009dc264(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dc264 RET */
}
__attribute__((noinline)) void fn_009dc270(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb4d0fcu);  /* 009dc270 MOV EAX,dword ptr [0xb4d0fc] */
    wr32(0xad1e7cu, (uint32_t)(c->r[0]));  /* 009dc275 MOV dword ptr [0xad1e7c],EAX */
    wr32(0xb4d0fcu, (uint32_t)(0xad1e78u));  /* 009dc27a MOV dword ptr [0xb4d0fc],0xad1e78 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dc284 RET */
}
__attribute__((noinline)) void fn_009dc290(X86 *RECOMP_CTX c) {
    {   /* 009dc290 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc292 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc294 PUSH 0xa54b38 */
        uint32_t v_ = 0xa54b38u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc299 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc29b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc29d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc29f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc2a1 PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc2a3 PUSH 0xb4edd0 */
        uint32_t v_ = 0xb4edd0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc2a8 PUSH 0xa54b80 */
        uint32_t v_ = 0xa54b80u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4eaacu;  /* 009dc2ad MOV ECX,0xb4eaac */
    {   /* 009dc2b2 CALL 0x7fefb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9dc2b7u);
        recomp_call(c, 0x7fefb0u);
    }
    c->eip = 0x9dc2b2u; recomp_jump(c, 0x9dc2b7u); return;
}
__attribute__((noinline)) void fn_009dc2b7(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dc2b7 RET */
}
__attribute__((noinline)) void fn_009dc2c0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb4d0fcu);  /* 009dc2c0 MOV EAX,dword ptr [0xb4d0fc] */
    wr32(0xad1e88u, (uint32_t)(c->r[0]));  /* 009dc2c5 MOV dword ptr [0xad1e88],EAX */
    wr32(0xb4d0fcu, (uint32_t)(0xad1e84u));  /* 009dc2ca MOV dword ptr [0xb4d0fc],0xad1e84 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dc2d4 RET */
}
__attribute__((noinline)) void fn_009dc2e0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb4d0fcu);  /* 009dc2e0 MOV EAX,dword ptr [0xb4d0fc] */
    wr32(0xad1e9cu, (uint32_t)(c->r[0]));  /* 009dc2e5 MOV dword ptr [0xad1e9c],EAX */
    wr32(0xb4d0fcu, (uint32_t)(0xad1e98u));  /* 009dc2ea MOV dword ptr [0xb4d0fc],0xad1e98 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dc2f4 RET */
}
__attribute__((noinline)) void fn_009dc300(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb4d0fcu);  /* 009dc300 MOV EAX,dword ptr [0xb4d0fc] */
    wr32(0xad1eccu, (uint32_t)(c->r[0]));  /* 009dc305 MOV dword ptr [0xad1ecc],EAX */
    wr32(0xb4d0fcu, (uint32_t)(0xad1ec8u));  /* 009dc30a MOV dword ptr [0xb4d0fc],0xad1ec8 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dc314 RET */
}
__attribute__((noinline)) void fn_009dc320(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb4d0fcu);  /* 009dc320 MOV EAX,dword ptr [0xb4d0fc] */
    wr32(0xad1ed8u, (uint32_t)(c->r[0]));  /* 009dc325 MOV dword ptr [0xad1ed8],EAX */
    wr32(0xb4d0fcu, (uint32_t)(0xad1ed4u));  /* 009dc32a MOV dword ptr [0xb4d0fc],0xad1ed4 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dc334 RET */
}
__attribute__((noinline)) void fn_009dc340(X86 *RECOMP_CTX c) {
    {   /* 009dc340 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc342 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc344 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc346 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc348 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc34a PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc34c PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc34e PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc350 PUSH 0xb4eaac */
        uint32_t v_ = 0xb4eaacu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc355 PUSH 0xa55054 */
        uint32_t v_ = 0xa55054u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4eb00u;  /* 009dc35a MOV ECX,0xb4eb00 */
    {   /* 009dc35f CALL 0x7fefb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9dc364u);
        recomp_call(c, 0x7fefb0u);
    }
    c->eip = 0x9dc35fu; recomp_jump(c, 0x9dc364u); return;
}
__attribute__((noinline)) void fn_009dc364(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dc364 RET */
}
__attribute__((noinline)) void fn_009dc370(X86 *RECOMP_CTX c) {
    {   /* 009dc370 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc372 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc374 PUSH 0xa550bc */
        uint32_t v_ = 0xa550bcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc379 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc37b PUSH 0xa550b0 */
        uint32_t v_ = 0xa550b0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc380 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc382 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc384 PUSH 0xc */
        uint32_t v_ = 0xcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc386 PUSH 0xb4eaac */
        uint32_t v_ = 0xb4eaacu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc38b PUSH 0xa551ac */
        uint32_t v_ = 0xa551acu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4eb24u;  /* 009dc390 MOV ECX,0xb4eb24 */
    {   /* 009dc395 CALL 0x7fefb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9dc39au);
        recomp_call(c, 0x7fefb0u);
    }
    c->eip = 0x9dc395u; recomp_jump(c, 0x9dc39au); return;
}
__attribute__((noinline)) void fn_009dc39a(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dc39a RET */
}
__attribute__((noinline)) void fn_009dc3a0(X86 *RECOMP_CTX c) {
    {   /* 009dc3a0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc3a2 PUSH 0x5 */
        uint32_t v_ = 0x5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc3a4 PUSH 0xa551e8 */
        uint32_t v_ = 0xa551e8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc3a9 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc3ab PUSH 0xa551d8 */
        uint32_t v_ = 0xa551d8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc3b0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc3b2 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc3b4 PUSH 0x50 */
        uint32_t v_ = 0x50u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc3b6 PUSH 0xb4eaac */
        uint32_t v_ = 0xb4eaacu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc3bb PUSH 0xa552c4 */
        uint32_t v_ = 0xa552c4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4eb48u;  /* 009dc3c0 MOV ECX,0xb4eb48 */
    {   /* 009dc3c5 CALL 0x7fefb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9dc3cau);
        recomp_call(c, 0x7fefb0u);
    }
    c->eip = 0x9dc3c5u; recomp_jump(c, 0x9dc3cau); return;
}
__attribute__((noinline)) void fn_009dc3ca(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dc3ca RET */
}
__attribute__((noinline)) void fn_009dc3d0(X86 *RECOMP_CTX c) {
    {   /* 009dc3d0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc3d2 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc3d4 PUSH 0xa552d4 */
        uint32_t v_ = 0xa552d4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc3d9 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc3db PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc3dd PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc3df PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc3e1 PUSH 0x120 */
        uint32_t v_ = 0x120u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc3e6 PUSH 0xb4d888 */
        uint32_t v_ = 0xb4d888u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc3eb PUSH 0xa552f4 */
        uint32_t v_ = 0xa552f4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4eb6cu;  /* 009dc3f0 MOV ECX,0xb4eb6c */
    {   /* 009dc3f5 CALL 0x7fefb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9dc3fau);
        recomp_call(c, 0x7fefb0u);
    }
    c->eip = 0x9dc3f5u; recomp_jump(c, 0x9dc3fau); return;
}
__attribute__((noinline)) void fn_009dc3fa(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dc3fa RET */
}
__attribute__((noinline)) void fn_009dc400(X86 *RECOMP_CTX c) {
    {   /* 009dc400 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc402 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc404 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc406 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc408 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc40a PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc40c PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc40e PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc410 PUSH 0xb4eaac */
        uint32_t v_ = 0xb4eaacu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc415 PUSH 0xa55304 */
        uint32_t v_ = 0xa55304u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4eb90u;  /* 009dc41a MOV ECX,0xb4eb90 */
    {   /* 009dc41f CALL 0x7fefb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9dc424u);
        recomp_call(c, 0x7fefb0u);
    }
    c->eip = 0x9dc41fu; recomp_jump(c, 0x9dc424u); return;
}
__attribute__((noinline)) void fn_009dc424(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dc424 RET */
}
__attribute__((noinline)) void fn_009dc430(X86 *RECOMP_CTX c) {
    {   /* 009dc430 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc432 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc434 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc436 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc438 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc43a PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc43c PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc43e PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc440 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc442 PUSH 0xa55318 */
        uint32_t v_ = 0xa55318u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4ebb4u;  /* 009dc447 MOV ECX,0xb4ebb4 */
    {   /* 009dc44c CALL 0x7fefb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9dc451u);
        recomp_call(c, 0x7fefb0u);
    }
    c->eip = 0x9dc44cu; recomp_jump(c, 0x9dc451u); return;
}
__attribute__((noinline)) void fn_009dc451(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dc451 RET */
}
__attribute__((noinline)) void fn_009dc460(X86 *RECOMP_CTX c) {
    {   /* 009dc460 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc462 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc464 PUSH 0xa55334 */
        uint32_t v_ = 0xa55334u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc469 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc46b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc46d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc46f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc471 PUSH 0xc */
        uint32_t v_ = 0xcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc473 PUSH 0xb4eaac */
        uint32_t v_ = 0xb4eaacu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc478 PUSH 0xa55348 */
        uint32_t v_ = 0xa55348u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4ebd8u;  /* 009dc47d MOV ECX,0xb4ebd8 */
    {   /* 009dc482 CALL 0x7fefb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9dc487u);
        recomp_call(c, 0x7fefb0u);
    }
    c->eip = 0x9dc482u; recomp_jump(c, 0x9dc487u); return;
}
__attribute__((noinline)) void fn_009dc487(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dc487 RET */
}
__attribute__((noinline)) void fn_009dc490(X86 *RECOMP_CTX c) {
    {   /* 009dc490 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc492 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc494 PUSH 0xa55350 */
        uint32_t v_ = 0xa55350u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc499 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc49b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc49d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc49f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc4a1 PUSH 0x20 */
        uint32_t v_ = 0x20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc4a3 PUSH 0xb4d8d0 */
        uint32_t v_ = 0xb4d8d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc4a8 PUSH 0xa55388 */
        uint32_t v_ = 0xa55388u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4ebfcu;  /* 009dc4ad MOV ECX,0xb4ebfc */
    {   /* 009dc4b2 CALL 0x7fefb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9dc4b7u);
        recomp_call(c, 0x7fefb0u);
    }
    c->eip = 0x9dc4b2u; recomp_jump(c, 0x9dc4b7u); return;
}
__attribute__((noinline)) void fn_009dc4b7(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dc4b7 RET */
}
__attribute__((noinline)) void fn_009dc4c0(X86 *RECOMP_CTX c) {
    {   /* 009dc4c0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc4c2 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc4c4 PUSH 0xa55398 */
        uint32_t v_ = 0xa55398u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc4c9 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc4cb PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc4cd PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc4cf PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc4d1 PUSH 0x1c */
        uint32_t v_ = 0x1cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc4d3 PUSH 0xb4d8d0 */
        uint32_t v_ = 0xb4d8d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc4d8 PUSH 0xa553b4 */
        uint32_t v_ = 0xa553b4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4ec20u;  /* 009dc4dd MOV ECX,0xb4ec20 */
    {   /* 009dc4e2 CALL 0x7fefb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9dc4e7u);
        recomp_call(c, 0x7fefb0u);
    }
    c->eip = 0x9dc4e2u; recomp_jump(c, 0x9dc4e7u); return;
}
__attribute__((noinline)) void fn_009dc4e7(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dc4e7 RET */
}
__attribute__((noinline)) void fn_009dc4f0(X86 *RECOMP_CTX c) {
    {   /* 009dc4f0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc4f2 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc4f4 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc4f6 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc4f8 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc4fa PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc4fc PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc4fe PUSH 0x18 */
        uint32_t v_ = 0x18u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc500 PUSH 0xb4eaac */
        uint32_t v_ = 0xb4eaacu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc505 PUSH 0xa553c4 */
        uint32_t v_ = 0xa553c4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4ec44u;  /* 009dc50a MOV ECX,0xb4ec44 */
    {   /* 009dc50f CALL 0x7fefb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9dc514u);
        recomp_call(c, 0x7fefb0u);
    }
    c->eip = 0x9dc50fu; recomp_jump(c, 0x9dc514u); return;
}
__attribute__((noinline)) void fn_009dc514(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dc514 RET */
}
__attribute__((noinline)) void fn_009dc520(X86 *RECOMP_CTX c) {
    {   /* 009dc520 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc522 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc524 PUSH 0xa553d8 */
        uint32_t v_ = 0xa553d8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc529 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc52b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc52d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc52f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc531 PUSH 0xc */
        uint32_t v_ = 0xcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc533 PUSH 0xb4eaac */
        uint32_t v_ = 0xb4eaacu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc538 PUSH 0xa553f8 */
        uint32_t v_ = 0xa553f8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4ec68u;  /* 009dc53d MOV ECX,0xb4ec68 */
    {   /* 009dc542 CALL 0x7fefb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9dc547u);
        recomp_call(c, 0x7fefb0u);
    }
    c->eip = 0x9dc542u; recomp_jump(c, 0x9dc547u); return;
}
__attribute__((noinline)) void fn_009dc547(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dc547 RET */
}
__attribute__((noinline)) void fn_009dc550(X86 *RECOMP_CTX c) {
    {   /* 009dc550 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc552 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc554 PUSH 0xa55410 */
        uint32_t v_ = 0xa55410u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc559 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc55b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc55d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc55f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc561 PUSH 0x20 */
        uint32_t v_ = 0x20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc563 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc565 PUSH 0xa55438 */
        uint32_t v_ = 0xa55438u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4ec8cu;  /* 009dc56a MOV ECX,0xb4ec8c */
    {   /* 009dc56f CALL 0x7fefb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9dc574u);
        recomp_call(c, 0x7fefb0u);
    }
    c->eip = 0x9dc56fu; recomp_jump(c, 0x9dc574u); return;
}
__attribute__((noinline)) void fn_009dc574(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dc574 RET */
}
__attribute__((noinline)) void fn_009dc580(X86 *RECOMP_CTX c) {
    {   /* 009dc580 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc582 PUSH 0x7 */
        uint32_t v_ = 0x7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc584 PUSH 0xa55440 */
        uint32_t v_ = 0xa55440u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc589 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc58b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc58d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc58f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc591 PUSH 0xf0 */
        uint32_t v_ = 0xf0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc596 PUSH 0xb4eb24 */
        uint32_t v_ = 0xb4eb24u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc59b PUSH 0xa55530 */
        uint32_t v_ = 0xa55530u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4ecb0u;  /* 009dc5a0 MOV ECX,0xb4ecb0 */
    {   /* 009dc5a5 CALL 0x7fefb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9dc5aau);
        recomp_call(c, 0x7fefb0u);
    }
    c->eip = 0x9dc5a5u; recomp_jump(c, 0x9dc5aau); return;
}
__attribute__((noinline)) void fn_009dc5aa(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dc5aa RET */
}
__attribute__((noinline)) void fn_009dc5b0(X86 *RECOMP_CTX c) {
    {   /* 009dc5b0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc5b2 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc5b4 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc5b6 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc5b8 PUSH 0xa55560 */
        uint32_t v_ = 0xa55560u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc5bd PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc5bf PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc5c1 PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc5c3 PUSH 0xb4eb00 */
        uint32_t v_ = 0xb4eb00u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc5c8 PUSH 0xa555cc */
        uint32_t v_ = 0xa555ccu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4ecd4u;  /* 009dc5cd MOV ECX,0xb4ecd4 */
    {   /* 009dc5d2 CALL 0x7fefb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9dc5d7u);
        recomp_call(c, 0x7fefb0u);
    }
    c->eip = 0x9dc5d2u; recomp_jump(c, 0x9dc5d7u); return;
}
__attribute__((noinline)) void fn_009dc5d7(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dc5d7 RET */
}
__attribute__((noinline)) void fn_009dc5e0(X86 *RECOMP_CTX c) {
    {   /* 009dc5e0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc5e2 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc5e4 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc5e6 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc5e8 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc5ea PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc5ec PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc5ee PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc5f0 PUSH 0xb4eaac */
        uint32_t v_ = 0xb4eaacu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc5f5 PUSH 0xa555e4 */
        uint32_t v_ = 0xa555e4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4ecf8u;  /* 009dc5fa MOV ECX,0xb4ecf8 */
    {   /* 009dc5ff CALL 0x7fefb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9dc604u);
        recomp_call(c, 0x7fefb0u);
    }
    c->eip = 0x9dc5ffu; recomp_jump(c, 0x9dc604u); return;
}
__attribute__((noinline)) void fn_009dc604(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dc604 RET */
}
__attribute__((noinline)) void fn_009dc610(X86 *RECOMP_CTX c) {
    {   /* 009dc610 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc612 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc614 PUSH 0xa555f8 */
        uint32_t v_ = 0xa555f8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc619 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc61b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc61d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc61f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc621 PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc623 PUSH 0xb4ed64 */
        uint32_t v_ = 0xb4ed64u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc628 PUSH 0xa5560c */
        uint32_t v_ = 0xa5560cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4ed1cu;  /* 009dc62d MOV ECX,0xb4ed1c */
    {   /* 009dc632 CALL 0x7fefb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9dc637u);
        recomp_call(c, 0x7fefb0u);
    }
    c->eip = 0x9dc632u; recomp_jump(c, 0x9dc637u); return;
}
__attribute__((noinline)) void fn_009dc637(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dc637 RET */
}
__attribute__((noinline)) void fn_009dc640(X86 *RECOMP_CTX c) {
    {   /* 009dc640 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc642 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc644 PUSH 0xa5561c */
        uint32_t v_ = 0xa5561cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc649 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc64b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc64d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc64f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc651 PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc653 PUSH 0xb4ebd8 */
        uint32_t v_ = 0xb4ebd8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc658 PUSH 0xa55640 */
        uint32_t v_ = 0xa55640u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4ed40u;  /* 009dc65d MOV ECX,0xb4ed40 */
    {   /* 009dc662 CALL 0x7fefb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9dc667u);
        recomp_call(c, 0x7fefb0u);
    }
    c->eip = 0x9dc662u; recomp_jump(c, 0x9dc667u); return;
}
__attribute__((noinline)) void fn_009dc667(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dc667 RET */
}
__attribute__((noinline)) void fn_009dc670(X86 *RECOMP_CTX c) {
    {   /* 009dc670 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc672 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc674 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc676 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc678 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc67a PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc67c PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc67e PUSH 0xc */
        uint32_t v_ = 0xcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc680 PUSH 0xb4ebd8 */
        uint32_t v_ = 0xb4ebd8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc685 PUSH 0xa55650 */
        uint32_t v_ = 0xa55650u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4ed64u;  /* 009dc68a MOV ECX,0xb4ed64 */
    {   /* 009dc68f CALL 0x7fefb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9dc694u);
        recomp_call(c, 0x7fefb0u);
    }
    c->eip = 0x9dc68fu; recomp_jump(c, 0x9dc694u); return;
}
__attribute__((noinline)) void fn_009dc694(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dc694 RET */
}
__attribute__((noinline)) void fn_009dc6a0(X86 *RECOMP_CTX c) {
    {   /* 009dc6a0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc6a2 PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc6a4 PUSH 0xa55664 */
        uint32_t v_ = 0xa55664u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc6a9 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc6ab PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc6ad PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc6af PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc6b1 PUSH 0x2c */
        uint32_t v_ = 0x2cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc6b3 PUSH 0xb4eaac */
        uint32_t v_ = 0xb4eaacu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc6b8 PUSH 0xa556d0 */
        uint32_t v_ = 0xa556d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4ed88u;  /* 009dc6bd MOV ECX,0xb4ed88 */
    {   /* 009dc6c2 CALL 0x7fefb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9dc6c7u);
        recomp_call(c, 0x7fefb0u);
    }
    c->eip = 0x9dc6c2u; recomp_jump(c, 0x9dc6c7u); return;
}
__attribute__((noinline)) void fn_009dc6c7(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dc6c7 RET */
}
__attribute__((noinline)) void fn_009dc6d0(X86 *RECOMP_CTX c) {
    {   /* 009dc6d0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc6d2 PUSH 0x7 */
        uint32_t v_ = 0x7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc6d4 PUSH 0xa55850 */
        uint32_t v_ = 0xa55850u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc6d9 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc6db PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc6dd PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc6df PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc6e1 PUSH 0x24 */
        uint32_t v_ = 0x24u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc6e3 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc6e5 PUSH 0xa511d0 */
        uint32_t v_ = 0xa511d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4edacu;  /* 009dc6ea MOV ECX,0xb4edac */
    {   /* 009dc6ef CALL 0x7fefb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9dc6f4u);
        recomp_call(c, 0x7fefb0u);
    }
    c->eip = 0x9dc6efu; recomp_jump(c, 0x9dc6f4u); return;
}
__attribute__((noinline)) void fn_009dc6f4(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dc6f4 RET */
}
__attribute__((noinline)) void fn_009dc700(X86 *RECOMP_CTX c) {
    {   /* 009dc700 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc702 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc704 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc706 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc708 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc70a PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc70c PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc70e PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc710 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc712 PUSH 0xa558dc */
        uint32_t v_ = 0xa558dcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4edd0u;  /* 009dc717 MOV ECX,0xb4edd0 */
    {   /* 009dc71c CALL 0x7fefb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9dc721u);
        recomp_call(c, 0x7fefb0u);
    }
    c->eip = 0x9dc71cu; recomp_jump(c, 0x9dc721u); return;
}
__attribute__((noinline)) void fn_009dc721(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dc721 RET */
}
__attribute__((noinline)) void fn_009dc730(X86 *RECOMP_CTX c) {
    {   /* 009dc730 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc732 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc734 PUSH 0xa559a8 */
        uint32_t v_ = 0xa559a8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc739 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc73b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc73d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc73f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc741 PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc743 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc745 PUSH 0xa55a68 */
        uint32_t v_ = 0xa55a68u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4efa0u;  /* 009dc74a MOV ECX,0xb4efa0 */
    {   /* 009dc74f CALL 0x7fefb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9dc754u);
        recomp_call(c, 0x7fefb0u);
    }
    c->eip = 0x9dc74fu; recomp_jump(c, 0x9dc754u); return;
}
__attribute__((noinline)) void fn_009dc754(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dc754 RET */
}
__attribute__((noinline)) void fn_009dc760(X86 *RECOMP_CTX c) {
    {   /* 009dc760 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc762 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc764 PUSH 0xa559d0 */
        uint32_t v_ = 0xa559d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc769 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc76b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc76d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc76f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc771 PUSH 0xc */
        uint32_t v_ = 0xcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc773 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc775 PUSH 0xa55a74 */
        uint32_t v_ = 0xa55a74u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4efc4u;  /* 009dc77a MOV ECX,0xb4efc4 */
    {   /* 009dc77f CALL 0x7fefb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9dc784u);
        recomp_call(c, 0x7fefb0u);
    }
    c->eip = 0x9dc77fu; recomp_jump(c, 0x9dc784u); return;
}
__attribute__((noinline)) void fn_009dc784(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dc784 RET */
}
__attribute__((noinline)) void fn_009dc790(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xad1ef0u);  /* 009dc790 MOV EAX,dword ptr [0xad1ef0] */
    wr32(0xad1f3cu, (uint32_t)(c->r[0]));  /* 009dc795 MOV dword ptr [0xad1f3c],EAX */
    {   /* 009dc79a XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[1] & 0xffffff00u) | ((0xbu) & 0xffu);  /* 009dc79c MOV CL,0xb */
    wr8(0xad1f40u, (uint8_t)(0x18u));  /* 009dc79e MOV byte ptr [0xad1f40],0x18 */
    wr8(0xad1f41u, (uint8_t)((uint8_t)c->r[0]));  /* 009dc7a5 MOV byte ptr [0xad1f41],AL */
    wr16(0xad1f42u, (uint16_t)((uint16_t)c->r[0]));  /* 009dc7aa MOV word ptr [0xad1f42],AX */
    wr16(0xad1f44u, (uint16_t)(0x8u));  /* 009dc7b0 MOV word ptr [0xad1f44],0x8 */
    wr16(0xad1f46u, (uint16_t)(0xcu));  /* 009dc7b9 MOV word ptr [0xad1f46],0xc */
    wr32(0xad1f48u, (uint32_t)(0xa55aa0u));  /* 009dc7c2 MOV dword ptr [0xad1f48],0xa55aa0 */
    wr32(0xad1f4cu, (uint32_t)(c->r[0]));  /* 009dc7cc MOV dword ptr [0xad1f4c],EAX */
    wr32(0xad1f50u, (uint32_t)(c->r[0]));  /* 009dc7d1 MOV dword ptr [0xad1f50],EAX */
    wr8(0xad1f54u, (uint8_t)((uint8_t)c->r[1]));  /* 009dc7d6 MOV byte ptr [0xad1f54],CL */
    wr8(0xad1f55u, (uint8_t)((uint8_t)c->r[0]));  /* 009dc7dc MOV byte ptr [0xad1f55],AL */
    wr16(0xad1f56u, (uint16_t)((uint16_t)c->r[0]));  /* 009dc7e1 MOV word ptr [0xad1f56],AX */
    wr16(0xad1f58u, (uint16_t)((uint16_t)c->r[0]));  /* 009dc7e7 MOV word ptr [0xad1f58],AX */
    wr16(0xad1f5au, (uint16_t)(0x10u));  /* 009dc7ed MOV word ptr [0xad1f5a],0x10 */
    wr32(0xad1f5cu, (uint32_t)(0xa55a90u));  /* 009dc7f6 MOV dword ptr [0xad1f5c],0xa55a90 */
    wr32(0xad1f60u, (uint32_t)(c->r[0]));  /* 009dc800 MOV dword ptr [0xad1f60],EAX */
    wr32(0xad1f64u, (uint32_t)(c->r[0]));  /* 009dc805 MOV dword ptr [0xad1f64],EAX */
    wr8(0xad1f68u, (uint8_t)((uint8_t)c->r[1]));  /* 009dc80a MOV byte ptr [0xad1f68],CL */
    wr8(0xad1f69u, (uint8_t)((uint8_t)c->r[0]));  /* 009dc810 MOV byte ptr [0xad1f69],AL */
    wr16(0xad1f6au, (uint16_t)((uint16_t)c->r[0]));  /* 009dc815 MOV word ptr [0xad1f6a],AX */
    wr16(0xad1f6cu, (uint16_t)((uint16_t)c->r[0]));  /* 009dc81b MOV word ptr [0xad1f6c],AX */
    wr16(0xad1f6eu, (uint16_t)(0x14u));  /* 009dc821 MOV word ptr [0xad1f6e],0x14 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dc82a RET */
}
__attribute__((noinline)) void fn_009dc830(X86 *RECOMP_CTX c) {
    {   /* 009dc830 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc832 PUSH 0x6 */
        uint32_t v_ = 0x6u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc834 PUSH 0xad1ef8 */
        uint32_t v_ = 0xad1ef8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc839 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc83b PUSH 0xa559fc */
        uint32_t v_ = 0xa559fcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc840 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc842 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc844 PUSH 0x18 */
        uint32_t v_ = 0x18u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc846 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc848 PUSH 0xa55ab0 */
        uint32_t v_ = 0xa55ab0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4efe8u;  /* 009dc84d MOV ECX,0xb4efe8 */
    {   /* 009dc852 CALL 0x7fefb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9dc857u);
        recomp_call(c, 0x7fefb0u);
    }
    c->eip = 0x9dc852u; recomp_jump(c, 0x9dc857u); return;
}
__attribute__((noinline)) void fn_009dc857(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dc857 RET */
}
__attribute__((noinline)) void fn_009dc860(X86 *RECOMP_CTX c) {
    {   /* 009dc860 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc862 PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc864 PUSH 0xa55b00 */
        uint32_t v_ = 0xa55b00u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc869 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc86b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc86d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc86f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc871 PUSH 0xb0 */
        uint32_t v_ = 0xb0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc876 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc878 PUSH 0xa55c1c */
        uint32_t v_ = 0xa55c1cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4f00cu;  /* 009dc87d MOV ECX,0xb4f00c */
    {   /* 009dc882 CALL 0x7fefb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9dc887u);
        recomp_call(c, 0x7fefb0u);
    }
    c->eip = 0x9dc882u; recomp_jump(c, 0x9dc887u); return;
}
__attribute__((noinline)) void fn_009dc887(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dc887 RET */
}
__attribute__((noinline)) void fn_009dc890(X86 *RECOMP_CTX c) {
    {   /* 009dc890 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc892 PUSH 0x5 */
        uint32_t v_ = 0x5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc894 PUSH 0xa55cd8 */
        uint32_t v_ = 0xa55cd8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc899 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc89b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc89d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc89f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc8a1 PUSH 0x50 */
        uint32_t v_ = 0x50u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc8a3 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc8a5 PUSH 0xa55d88 */
        uint32_t v_ = 0xa55d88u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4f030u;  /* 009dc8aa MOV ECX,0xb4f030 */
    {   /* 009dc8af CALL 0x7fefb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9dc8b4u);
        recomp_call(c, 0x7fefb0u);
    }
    c->eip = 0x9dc8afu; recomp_jump(c, 0x9dc8b4u); return;
}
__attribute__((noinline)) void fn_009dc8b4(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dc8b4 RET */
}
__attribute__((noinline)) void fn_009dc8c0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb4f3c0u;  /* 009dc8c0 MOV ECX,0xb4f3c0 */
    {   /* 009dc8c5 CALL 0x84f830 */
        c->r[4] -= 4; wr32(c->r[4], 0x9dc8cau);
        recomp_call(c, 0x84f830u);
    }
    c->eip = 0x9dc8c5u; recomp_jump(c, 0x9dc8cau); return;
}
__attribute__((noinline)) void fn_009dc8ca(X86 *RECOMP_CTX c) {
    {   /* 009dc8ca PUSH 0x9e94f0 */
        uint32_t v_ = 0x9e94f0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc8cf CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9dc8d4u);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9dc8cfu; recomp_jump(c, 0x9dc8d4u); return;
}
__attribute__((noinline)) void fn_009dc8d4(X86 *RECOMP_CTX c) {
    {   /* 009dc8d4 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dc8d5 RET */
}
__attribute__((noinline)) void fn_009dc8e0(X86 *RECOMP_CTX c) {
    {   /* 009dc8e0 PUSH 0x9e9500 */
        uint32_t v_ = 0x9e9500u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc8e5 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9dc8eau);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9dc8e5u; recomp_jump(c, 0x9dc8eau); return;
}
__attribute__((noinline)) void fn_009dc8ea(X86 *RECOMP_CTX c) {
    {   /* 009dc8ea POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dc8eb RET */
}
__attribute__((noinline)) void fn_009dc8f0(X86 *RECOMP_CTX c) {
    {   /* 009dc8f0 PUSH 0x9e9530 */
        uint32_t v_ = 0x9e9530u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc8f5 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9dc8fau);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9dc8f5u; recomp_jump(c, 0x9dc8fau); return;
}
__attribute__((noinline)) void fn_009dc8fa(X86 *RECOMP_CTX c) {
    {   /* 009dc8fa POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dc8fb RET */
}
__attribute__((noinline)) void fn_009dc900(X86 *RECOMP_CTX c) {
    {   /* 009dc900 PUSH 0x9e9560 */
        uint32_t v_ = 0x9e9560u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc905 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9dc90au);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9dc905u; recomp_jump(c, 0x9dc90au); return;
}
__attribute__((noinline)) void fn_009dc90a(X86 *RECOMP_CTX c) {
    {   /* 009dc90a POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dc90b RET */
}
__attribute__((noinline)) void fn_009dc910(X86 *RECOMP_CTX c) {
    {   /* 009dc910 PUSH 0x9e9590 */
        uint32_t v_ = 0x9e9590u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc915 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9dc91au);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9dc915u; recomp_jump(c, 0x9dc91au); return;
}
__attribute__((noinline)) void fn_009dc91a(X86 *RECOMP_CTX c) {
    {   /* 009dc91a POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dc91b RET */
}
__attribute__((noinline)) void fn_009dc920(X86 *RECOMP_CTX c) {
    {   /* 009dc920 PUSH 0x9e95c0 */
        uint32_t v_ = 0x9e95c0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc925 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9dc92au);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9dc925u; recomp_jump(c, 0x9dc92au); return;
}
__attribute__((noinline)) void fn_009dc92a(X86 *RECOMP_CTX c) {
    {   /* 009dc92a POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dc92b RET */
}
__attribute__((noinline)) void fn_009dc930(X86 *RECOMP_CTX c) {
    {   /* 009dc930 PUSH 0x9e95f0 */
        uint32_t v_ = 0x9e95f0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc935 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9dc93au);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9dc935u; recomp_jump(c, 0x9dc93au); return;
}
__attribute__((noinline)) void fn_009dc93a(X86 *RECOMP_CTX c) {
    {   /* 009dc93a POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dc93b RET */
}
__attribute__((noinline)) void fn_009dc940(X86 *RECOMP_CTX c) {
    {   /* 009dc940 PUSH 0x9e9620 */
        uint32_t v_ = 0x9e9620u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc945 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9dc94au);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9dc945u; recomp_jump(c, 0x9dc94au); return;
}
__attribute__((noinline)) void fn_009dc94a(X86 *RECOMP_CTX c) {
    {   /* 009dc94a POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dc94b RET */
}
__attribute__((noinline)) void fn_009dc950(X86 *RECOMP_CTX c) {
    {   /* 009dc950 PUSH 0x9e9650 */
        uint32_t v_ = 0x9e9650u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc955 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9dc95au);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9dc955u; recomp_jump(c, 0x9dc95au); return;
}
__attribute__((noinline)) void fn_009dc95a(X86 *RECOMP_CTX c) {
    {   /* 009dc95a POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dc95b RET */
}
__attribute__((noinline)) void fn_009dc960(X86 *RECOMP_CTX c) {
    {   /* 009dc960 PUSH 0x9e9680 */
        uint32_t v_ = 0x9e9680u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc965 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9dc96au);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9dc965u; recomp_jump(c, 0x9dc96au); return;
}
__attribute__((noinline)) void fn_009dc96a(X86 *RECOMP_CTX c) {
    {   /* 009dc96a POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dc96b RET */
}
__attribute__((noinline)) void fn_009dc970(X86 *RECOMP_CTX c) {
    {   /* 009dc970 PUSH 0x9e96b0 */
        uint32_t v_ = 0x9e96b0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc975 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9dc97au);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9dc975u; recomp_jump(c, 0x9dc97au); return;
}
__attribute__((noinline)) void fn_009dc97a(X86 *RECOMP_CTX c) {
    {   /* 009dc97a POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dc97b RET */
}
__attribute__((noinline)) void fn_009dc980(X86 *RECOMP_CTX c) {
    {   /* 009dc980 PUSH 0x9e96e0 */
        uint32_t v_ = 0x9e96e0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc985 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9dc98au);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9dc985u; recomp_jump(c, 0x9dc98au); return;
}
__attribute__((noinline)) void fn_009dc98a(X86 *RECOMP_CTX c) {
    {   /* 009dc98a POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dc98b RET */
}
__attribute__((noinline)) void fn_009dc990(X86 *RECOMP_CTX c) {
    {   /* 009dc990 PUSH 0x9e9710 */
        uint32_t v_ = 0x9e9710u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc995 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9dc99au);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9dc995u; recomp_jump(c, 0x9dc99au); return;
}
__attribute__((noinline)) void fn_009dc99a(X86 *RECOMP_CTX c) {
    {   /* 009dc99a POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dc99b RET */
}
__attribute__((noinline)) void fn_009dc9a0(X86 *RECOMP_CTX c) {
    {   /* 009dc9a0 PUSH 0x9e9740 */
        uint32_t v_ = 0x9e9740u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc9a5 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9dc9aau);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9dc9a5u; recomp_jump(c, 0x9dc9aau); return;
}
__attribute__((noinline)) void fn_009dc9aa(X86 *RECOMP_CTX c) {
    {   /* 009dc9aa POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dc9ab RET */
}
__attribute__((noinline)) void fn_009dc9b0(X86 *RECOMP_CTX c) {
    {   /* 009dc9b0 PUSH 0x9e9770 */
        uint32_t v_ = 0x9e9770u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc9b5 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9dc9bau);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9dc9b5u; recomp_jump(c, 0x9dc9bau); return;
}
__attribute__((noinline)) void fn_009dc9ba(X86 *RECOMP_CTX c) {
    {   /* 009dc9ba POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dc9bb RET */
}
__attribute__((noinline)) void fn_009dc9c0(X86 *RECOMP_CTX c) {
    {   /* 009dc9c0 PUSH 0x9e97a0 */
        uint32_t v_ = 0x9e97a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc9c5 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9dc9cau);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9dc9c5u; recomp_jump(c, 0x9dc9cau); return;
}
__attribute__((noinline)) void fn_009dc9ca(X86 *RECOMP_CTX c) {
    {   /* 009dc9ca POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dc9cb RET */
}
__attribute__((noinline)) void fn_009dc9d0(X86 *RECOMP_CTX c) {
    {   /* 009dc9d0 PUSH 0x9e97d0 */
        uint32_t v_ = 0x9e97d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc9d5 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9dc9dau);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9dc9d5u; recomp_jump(c, 0x9dc9dau); return;
}
__attribute__((noinline)) void fn_009dc9da(X86 *RECOMP_CTX c) {
    {   /* 009dc9da POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dc9db RET */
}
__attribute__((noinline)) void fn_009dc9e0(X86 *RECOMP_CTX c) {
    {   /* 009dc9e0 PUSH 0x9e9800 */
        uint32_t v_ = 0x9e9800u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dc9e5 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9dc9eau);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9dc9e5u; recomp_jump(c, 0x9dc9eau); return;
}
__attribute__((noinline)) void fn_009dc9ea(X86 *RECOMP_CTX c) {
    {   /* 009dc9ea POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dc9eb RET */
}
__attribute__((noinline)) void fn_009dc9f0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xad0e48u);  /* 009dc9f0 MOV EAX,dword ptr [0xad0e48] */
    c->r[1] = rd32(0xad0e4cu);  /* 009dc9f5 MOV ECX,dword ptr [0xad0e4c] */
    wr32(0xb4f3d0u, (uint32_t)(c->r[0]));  /* 009dc9fb MOV dword ptr [0xb4f3d0],EAX */
    wr32(0xb4f3d4u, (uint32_t)(c->r[1]));  /* 009dca00 MOV dword ptr [0xb4f3d4],ECX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dca06 RET */
}
__attribute__((noinline)) void fn_009dca10(X86 *RECOMP_CTX c) {
    {   /* 009dca10 PUSH 0x9e9830 */
        uint32_t v_ = 0x9e9830u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dca15 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9dca1au);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9dca15u; recomp_jump(c, 0x9dca1au); return;
}
__attribute__((noinline)) void fn_009dca1a(X86 *RECOMP_CTX c) {
    {   /* 009dca1a POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dca1b RET */
}
__attribute__((noinline)) void fn_009dca20(X86 *RECOMP_CTX c) {
    {   /* 009dca20 PUSH 0x9e9860 */
        uint32_t v_ = 0x9e9860u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dca25 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9dca2au);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9dca25u; recomp_jump(c, 0x9dca2au); return;
}
__attribute__((noinline)) void fn_009dca2a(X86 *RECOMP_CTX c) {
    {   /* 009dca2a POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dca2b RET */
}
__attribute__((noinline)) void fn_009dca30(X86 *RECOMP_CTX c) {
    {   /* 009dca30 PUSH 0x9e9890 */
        uint32_t v_ = 0x9e9890u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dca35 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9dca3au);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9dca35u; recomp_jump(c, 0x9dca3au); return;
}
__attribute__((noinline)) void fn_009dca3a(X86 *RECOMP_CTX c) {
    {   /* 009dca3a POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dca3b RET */
}
__attribute__((noinline)) void fn_009dca40(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xacf820u);  /* 009dca40 MOV EAX,dword ptr [0xacf820] */
    c->r[1] = rd32(0xacf824u);  /* 009dca45 MOV ECX,dword ptr [0xacf824] */
    c->r[2] = rd32(0xacf828u);  /* 009dca4b MOV EDX,dword ptr [0xacf828] */
    wr32(0xb4f3e4u, (uint32_t)(c->r[0]));  /* 009dca51 MOV dword ptr [0xb4f3e4],EAX */
    c->r[0] = rd32(0xacf82cu);  /* 009dca56 MOV EAX,dword ptr [0xacf82c] */
    wr32(0xb4f3e8u, (uint32_t)(c->r[1]));  /* 009dca5b MOV dword ptr [0xb4f3e8],ECX */
    wr32(0xb4f3ecu, (uint32_t)(c->r[2]));  /* 009dca61 MOV dword ptr [0xb4f3ec],EDX */
    wr32(0xb4f3f0u, (uint32_t)(c->r[0]));  /* 009dca67 MOV dword ptr [0xb4f3f0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dca6c RET */
}
__attribute__((noinline)) void fn_009dca70(X86 *RECOMP_CTX c) {
    {   /* 009dca70 PUSH 0xae6f24 */
        uint32_t v_ = 0xae6f24u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dca75 PUSH 0xa58324 */
        uint32_t v_ = 0xa58324u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4f4b4u;  /* 009dca7a MOV ECX,0xb4f4b4 */
    {   /* 009dca7f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9dca84u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9dca7fu; recomp_jump(c, 0x9dca84u); return;
}
__attribute__((noinline)) void fn_009dca84(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dca84 RET */
}
__attribute__((noinline)) void fn_009dca90(X86 *RECOMP_CTX c) {
    {   /* 009dca90 PUSH 0xb52288 */
        uint32_t v_ = 0xb52288u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dca95 PUSH 0xa584d8 */
        uint32_t v_ = 0xa584d8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4f4d8u;  /* 009dca9a MOV ECX,0xb4f4d8 */
    {   /* 009dca9f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9dcaa4u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9dca9fu; recomp_jump(c, 0x9dcaa4u); return;
}
__attribute__((noinline)) void fn_009dcaa4(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dcaa4 RET */
}
__attribute__((noinline)) void fn_009dcab0(X86 *RECOMP_CTX c) {
    {   /* 009dcab0 PUSH 0x25 */
        uint32_t v_ = 0x25u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4f4e8u;  /* 009dcab2 MOV ECX,0xb4f4e8 */
    {   /* 009dcab7 CALL 0x857950 */
        c->r[4] -= 4; wr32(c->r[4], 0x9dcabcu);
        recomp_call(c, 0x857950u);
    }
    c->eip = 0x9dcab7u; recomp_jump(c, 0x9dcabcu); return;
}
__attribute__((noinline)) void fn_009dcabc(X86 *RECOMP_CTX c) {
    {   /* 009dcabc PUSH 0x9e98c0 */
        uint32_t v_ = 0x9e98c0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dcac1 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9dcac6u);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9dcac1u; recomp_jump(c, 0x9dcac6u); return;
}
__attribute__((noinline)) void fn_009dcac6(X86 *RECOMP_CTX c) {
    {   /* 009dcac6 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dcac7 RET */
}
__attribute__((noinline)) void fn_009dcad0(X86 *RECOMP_CTX c) {
    {   /* 009dcad0 PUSH 0x25 */
        uint32_t v_ = 0x25u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4f4c8u;  /* 009dcad2 MOV ECX,0xb4f4c8 */
    {   /* 009dcad7 CALL 0x8579a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9dcadcu);
        recomp_call(c, 0x8579a0u);
    }
    c->eip = 0x9dcad7u; recomp_jump(c, 0x9dcadcu); return;
}
__attribute__((noinline)) void fn_009dcadc(X86 *RECOMP_CTX c) {
    {   /* 009dcadc PUSH 0x9e98d0 */
        uint32_t v_ = 0x9e98d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dcae1 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9dcae6u);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9dcae1u; recomp_jump(c, 0x9dcae6u); return;
}
__attribute__((noinline)) void fn_009dcae6(X86 *RECOMP_CTX c) {
    {   /* 009dcae6 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dcae7 RET */
}
__attribute__((noinline)) void fn_009dcaf0(X86 *RECOMP_CTX c) {
    {   /* 009dcaf0 PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dcaf2 PUSH 0xa584f4 */
        uint32_t v_ = 0xa584f4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4f4e0u;  /* 009dcaf7 MOV ECX,0xb4f4e0 */
    {   /* 009dcafc CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9dcb01u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9dcafcu; recomp_jump(c, 0x9dcb01u); return;
}
__attribute__((noinline)) void fn_009dcb01(X86 *RECOMP_CTX c) {
    {   /* 009dcb01 PUSH 0x9e98e0 */
        uint32_t v_ = 0x9e98e0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dcb06 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9dcb0bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9dcb06u; recomp_jump(c, 0x9dcb0bu); return;
}
__attribute__((noinline)) void fn_009dcb0b(X86 *RECOMP_CTX c) {
    {   /* 009dcb0b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dcb0c RET */
}
__attribute__((noinline)) void fn_009dcb10(X86 *RECOMP_CTX c) {
    {   /* 009dcb10 PUSH 0xb4930c */
        uint32_t v_ = 0xb4930cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dcb15 PUSH 0xa58644 */
        uint32_t v_ = 0xa58644u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4f538u;  /* 009dcb1a MOV ECX,0xb4f538 */
    {   /* 009dcb1f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9dcb24u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9dcb1fu; recomp_jump(c, 0x9dcb24u); return;
}
__attribute__((noinline)) void fn_009dcb24(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dcb24 RET */
}
__attribute__((noinline)) void fn_009dcb30(X86 *RECOMP_CTX c) {
    {   /* 009dcb30 PUSH 0x6d1500 */
        uint32_t v_ = 0x6d1500u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dcb35 PUSH 0x71af20 */
        uint32_t v_ = 0x71af20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dcb3a PUSH 0x11 */
        uint32_t v_ = 0x11u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dcb3c PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dcb3e PUSH 0xb4f540 */
        uint32_t v_ = 0xb4f540u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dcb43 CALL 0x962f5b */
        c->r[4] -= 4; wr32(c->r[4], 0x9dcb48u);
        recomp_call(c, 0x962f5bu);
    }
    c->eip = 0x9dcb43u; recomp_jump(c, 0x9dcb48u); return;
}
__attribute__((noinline)) void fn_009dcb48(X86 *RECOMP_CTX c) {
    {   /* 009dcb48 PUSH 0x9e98f0 */
        uint32_t v_ = 0x9e98f0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dcb4d CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9dcb52u);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9dcb4du; recomp_jump(c, 0x9dcb52u); return;
}
__attribute__((noinline)) void fn_009dcb52(X86 *RECOMP_CTX c) {
    {   /* 009dcb52 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dcb53 RET */
}
__attribute__((noinline)) void fn_009dcb60(X86 *RECOMP_CTX c) {
    {   /* 009dcb60 PUSH 0x9e9910 */
        uint32_t v_ = 0x9e9910u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dcb65 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9dcb6au);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9dcb65u; recomp_jump(c, 0x9dcb6au); return;
}
__attribute__((noinline)) void fn_009dcb6a(X86 *RECOMP_CTX c) {
    {   /* 009dcb6a POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dcb6b RET */
}
__attribute__((noinline)) void fn_009dcb70(X86 *RECOMP_CTX c) {
    {   /* 009dcb70 PUSH 0x9e9940 */
        uint32_t v_ = 0x9e9940u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dcb75 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9dcb7au);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9dcb75u; recomp_jump(c, 0x9dcb7au); return;
}
__attribute__((noinline)) void fn_009dcb7a(X86 *RECOMP_CTX c) {
    {   /* 009dcb7a POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dcb7b RET */
}
__attribute__((noinline)) void fn_009dcb80(X86 *RECOMP_CTX c) {
    {   /* 009dcb80 PUSH 0xb52288 */
        uint32_t v_ = 0xb52288u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dcb85 PUSH 0xa58be8 */
        uint32_t v_ = 0xa58be8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4f5c8u;  /* 009dcb8a MOV ECX,0xb4f5c8 */
    {   /* 009dcb8f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9dcb94u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9dcb8fu; recomp_jump(c, 0x9dcb94u); return;
}
__attribute__((noinline)) void fn_009dcb94(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dcb94 RET */
}
__attribute__((noinline)) void fn_009dcba0(X86 *RECOMP_CTX c) {
    {   /* 009dcba0 PUSH 0x25 */
        uint32_t v_ = 0x25u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4f5d0u;  /* 009dcba2 MOV ECX,0xb4f5d0 */
    {   /* 009dcba7 CALL 0x863000 */
        c->r[4] -= 4; wr32(c->r[4], 0x9dcbacu);
        recomp_call(c, 0x863000u);
    }
    c->eip = 0x9dcba7u; recomp_jump(c, 0x9dcbacu); return;
}
__attribute__((noinline)) void fn_009dcbac(X86 *RECOMP_CTX c) {
    {   /* 009dcbac PUSH 0x9e9970 */
        uint32_t v_ = 0x9e9970u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dcbb1 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9dcbb6u);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9dcbb1u; recomp_jump(c, 0x9dcbb6u); return;
}
__attribute__((noinline)) void fn_009dcbb6(X86 *RECOMP_CTX c) {
    {   /* 009dcbb6 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dcbb7 RET */
}
__attribute__((noinline)) void fn_009dcbc0(X86 *RECOMP_CTX c) {
    {   /* 009dcbc0 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dcbc2 PUSH 0x25 */
        uint32_t v_ = 0x25u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4f5b4u;  /* 009dcbc4 MOV ECX,0xb4f5b4 */
    {   /* 009dcbc9 CALL 0x863600 */
        c->r[4] -= 4; wr32(c->r[4], 0x9dcbceu);
        recomp_call(c, 0x863600u);
    }
    c->eip = 0x9dcbc9u; recomp_jump(c, 0x9dcbceu); return;
}
__attribute__((noinline)) void fn_009dcbce(X86 *RECOMP_CTX c) {
    {   /* 009dcbce PUSH 0x9e9980 */
        uint32_t v_ = 0x9e9980u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dcbd3 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9dcbd8u);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9dcbd3u; recomp_jump(c, 0x9dcbd8u); return;
}
__attribute__((noinline)) void fn_009dcbd8(X86 *RECOMP_CTX c) {
    {   /* 009dcbd8 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dcbd9 RET */
}
__attribute__((noinline)) void fn_009dcbe0(X86 *RECOMP_CTX c) {
    {   /* 009dcbe0 PUSH 0xb52914 */
        uint32_t v_ = 0xb52914u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dcbe5 PUSH 0xa58c80 */
        uint32_t v_ = 0xa58c80u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4f5e0u;  /* 009dcbea MOV ECX,0xb4f5e0 */
    {   /* 009dcbef CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9dcbf4u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9dcbefu; recomp_jump(c, 0x9dcbf4u); return;
}
__attribute__((noinline)) void fn_009dcbf4(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dcbf4 RET */
}
__attribute__((noinline)) void fn_009dcc00(X86 *RECOMP_CTX c) {
    {   /* 009dcc00 PUSH 0xb48418 */
        uint32_t v_ = 0xb48418u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dcc05 PUSH 0xa58d7c */
        uint32_t v_ = 0xa58d7cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4f604u;  /* 009dcc0a MOV ECX,0xb4f604 */
    {   /* 009dcc0f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9dcc14u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9dcc0fu; recomp_jump(c, 0x9dcc14u); return;
}
__attribute__((noinline)) void fn_009dcc14(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dcc14 RET */
}
__attribute__((noinline)) void fn_009dcc20(X86 *RECOMP_CTX c) {
    {   /* 009dcc20 PUSH 0xb4f680 */
        uint32_t v_ = 0xb4f680u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dcc25 CALL dword ptr [0x9eb064] */
        uint32_t t_ = rd32(0x9eb064u);
        c->r[4] -= 4; wr32(c->r[4], 0x9dcc2bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x9dcc25u; recomp_jump(c, 0x9dcc2bu); return;
}
__attribute__((noinline)) void fn_009dcc2b(X86 *RECOMP_CTX c) {
    {   /* 009dcc2b PUSH 0x9e9990 */
        uint32_t v_ = 0x9e9990u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dcc30 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9dcc35u);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9dcc30u; recomp_jump(c, 0x9dcc35u); return;
}
__attribute__((noinline)) void fn_009dcc35(X86 *RECOMP_CTX c) {
    {   /* 009dcc35 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dcc36 RET */
}
__attribute__((noinline)) void fn_009dcc40(X86 *RECOMP_CTX c) {
    {   /* 009dcc40 PUSH 0x9e99a0 */
        uint32_t v_ = 0x9e99a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dcc45 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9dcc4au);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9dcc45u; recomp_jump(c, 0x9dcc4au); return;
}
__attribute__((noinline)) void fn_009dcc4a(X86 *RECOMP_CTX c) {
    {   /* 009dcc4a POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dcc4b RET */
}
__attribute__((noinline)) void fn_009dcc50(X86 *RECOMP_CTX c) {
    c->r[0] = 0xb4f890u;  /* 009dcc50 MOV EAX,0xb4f890 */
    c->r[2] = 0x10u;  /* 009dcc55 MOV EDX,0x10 */
    {   /* 009dcc5a XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[4] = c->r[4];  /* 009dcc5c LEA ESP,dword ptr [ESP] */
    c->eip = 0x9dcc5cu; recomp_jump(c, 0x9dcc60u); return;
}
__attribute__((noinline)) void fn_009dcc60(X86 *RECOMP_CTX c) {
L_009dcc60: ;
    wr32((c->r[0] + 0xfffffff8u), (uint32_t)(c->r[1]));  /* 009dcc60 MOV dword ptr [EAX + -0x8],ECX */
    wr32((c->r[0] + 0xfffffffcu), (uint32_t)(c->r[1]));  /* 009dcc63 MOV dword ptr [EAX + -0x4],ECX */
    wr32(c->r[0], (uint32_t)(c->r[1]));  /* 009dcc66 MOV dword ptr [EAX],ECX */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[1]));  /* 009dcc68 MOV dword ptr [EAX + 0x4],ECX */
    {   /* 009dcc6b ADD EAX,0x10 */
        uint32_t a_ = c->r[0], b_ = 0x10u;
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
    {   /* 009dcc6e DEC EDX */
        uint32_t a_ = c->r[2], b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { recomp_jump(c, 0x009dcc60u); }  /* 009dcc6f JNE 0x9dcc60 */
    c->eip = 0x9dcc6fu; recomp_jump(c, 0x9dcc71u); return;
}
__attribute__((noinline)) void fn_009dcc71(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dcc71 RET */
}
__attribute__((noinline)) void fn_009dcc80(X86 *RECOMP_CTX c) {
    {   /* 009dcc80 PUSH 0xb4d544 */
        uint32_t v_ = 0xb4d544u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dcc85 PUSH 0xa59710 */
        uint32_t v_ = 0xa59710u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4f988u;  /* 009dcc8a MOV ECX,0xb4f988 */
    {   /* 009dcc8f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9dcc94u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9dcc8fu; recomp_jump(c, 0x9dcc94u); return;
}
__attribute__((noinline)) void fn_009dcc94(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dcc94 RET */
}
__attribute__((noinline)) void fn_009dcca0(X86 *RECOMP_CTX c) {
    {   /* 009dcca0 PUSH 0x6d1500 */
        uint32_t v_ = 0x6d1500u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dcca5 PUSH 0x71af20 */
        uint32_t v_ = 0x71af20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dccaa PUSH 0x80 */
        uint32_t v_ = 0x80u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dccaf PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dccb1 PUSH 0xb517b8 */
        uint32_t v_ = 0xb517b8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dccb6 CALL 0x962f5b */
        c->r[4] -= 4; wr32(c->r[4], 0x9dccbbu);
        recomp_call(c, 0x962f5bu);
    }
    c->eip = 0x9dccb6u; recomp_jump(c, 0x9dccbbu); return;
}
__attribute__((noinline)) void fn_009dccbb(X86 *RECOMP_CTX c) {
    {   /* 009dccbb PUSH 0x9e99d0 */
        uint32_t v_ = 0x9e99d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dccc0 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9dccc5u);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9dccc0u; recomp_jump(c, 0x9dccc5u); return;
}
__attribute__((noinline)) void fn_009dccc5(X86 *RECOMP_CTX c) {
    {   /* 009dccc5 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dccc6 RET */
}
__attribute__((noinline)) void fn_009dccd0(X86 *RECOMP_CTX c) {
    {   /* 009dccd0 PUSH 0x6d1500 */
        uint32_t v_ = 0x6d1500u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dccd5 PUSH 0x71af20 */
        uint32_t v_ = 0x71af20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dccda PUSH 0x80 */
        uint32_t v_ = 0x80u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dccdf PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dcce1 PUSH 0xb51530 */
        uint32_t v_ = 0xb51530u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dcce6 CALL 0x962f5b */
        c->r[4] -= 4; wr32(c->r[4], 0x9dccebu);
        recomp_call(c, 0x962f5bu);
    }
    c->eip = 0x9dcce6u; recomp_jump(c, 0x9dccebu); return;
}
__attribute__((noinline)) void fn_009dcceb(X86 *RECOMP_CTX c) {
    {   /* 009dcceb PUSH 0x9e99f0 */
        uint32_t v_ = 0x9e99f0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dccf0 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9dccf5u);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9dccf0u; recomp_jump(c, 0x9dccf5u); return;
}
__attribute__((noinline)) void fn_009dccf5(X86 *RECOMP_CTX c) {
    {   /* 009dccf5 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dccf6 RET */
}
__attribute__((noinline)) void fn_009dcd00(X86 *RECOMP_CTX c) {
    {   /* 009dcd00 PUSH 0x401540 */
        uint32_t v_ = 0x401540u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dcd05 PUSH 0x71af20 */
        uint32_t v_ = 0x71af20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dcd0a PUSH 0x1a2 */
        uint32_t v_ = 0x1a2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dcd0f PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dcd11 PUSH 0xb51a78 */
        uint32_t v_ = 0xb51a78u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dcd16 CALL 0x962f5b */
        c->r[4] -= 4; wr32(c->r[4], 0x9dcd1bu);
        recomp_call(c, 0x962f5bu);
    }
    c->eip = 0x9dcd16u; recomp_jump(c, 0x9dcd1bu); return;
}
__attribute__((noinline)) void fn_009dcd1b(X86 *RECOMP_CTX c) {
    {   /* 009dcd1b PUSH 0x9e9a10 */
        uint32_t v_ = 0x9e9a10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dcd20 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9dcd25u);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9dcd20u; recomp_jump(c, 0x9dcd25u); return;
}
__attribute__((noinline)) void fn_009dcd25(X86 *RECOMP_CTX c) {
    {   /* 009dcd25 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dcd26 RET */
}
__attribute__((noinline)) void fn_009dcd30(X86 *RECOMP_CTX c) {
    {   /* 009dcd30 PUSH 0x6d1500 */
        uint32_t v_ = 0x6d1500u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dcd35 PUSH 0x71af20 */
        uint32_t v_ = 0x71af20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dcd3a PUSH 0x1b */
        uint32_t v_ = 0x1bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dcd3c PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dcd3e PUSH 0xb51748 */
        uint32_t v_ = 0xb51748u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dcd43 CALL 0x962f5b */
        c->r[4] -= 4; wr32(c->r[4], 0x9dcd48u);
        recomp_call(c, 0x962f5bu);
    }
    c->eip = 0x9dcd43u; recomp_jump(c, 0x9dcd48u); return;
}
__attribute__((noinline)) void fn_009dcd48(X86 *RECOMP_CTX c) {
    {   /* 009dcd48 PUSH 0x9e9a30 */
        uint32_t v_ = 0x9e9a30u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dcd4d CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9dcd52u);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9dcd4du; recomp_jump(c, 0x9dcd52u); return;
}
__attribute__((noinline)) void fn_009dcd52(X86 *RECOMP_CTX c) {
    {   /* 009dcd52 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dcd53 RET */
}
__attribute__((noinline)) void fn_009dcd60(X86 *RECOMP_CTX c) {
    {   /* 009dcd60 PUSH 0x6d1500 */
        uint32_t v_ = 0x6d1500u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dcd65 PUSH 0x71af20 */
        uint32_t v_ = 0x71af20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dcd6a PUSH 0x11 */
        uint32_t v_ = 0x11u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dcd6c PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dcd6e PUSH 0xb514e8 */
        uint32_t v_ = 0xb514e8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dcd73 CALL 0x962f5b */
        c->r[4] -= 4; wr32(c->r[4], 0x9dcd78u);
        recomp_call(c, 0x962f5bu);
    }
    c->eip = 0x9dcd73u; recomp_jump(c, 0x9dcd78u); return;
}
__attribute__((noinline)) void fn_009dcd78(X86 *RECOMP_CTX c) {
    {   /* 009dcd78 PUSH 0x9e9a50 */
        uint32_t v_ = 0x9e9a50u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dcd7d CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9dcd82u);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9dcd7du; recomp_jump(c, 0x9dcd82u); return;
}
__attribute__((noinline)) void fn_009dcd82(X86 *RECOMP_CTX c) {
    {   /* 009dcd82 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dcd83 RET */
}
__attribute__((noinline)) void fn_009dcd90(X86 *RECOMP_CTX c) {
    {   /* 009dcd90 PUSH 0x9e9a70 */
        uint32_t v_ = 0x9e9a70u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dcd95 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9dcd9au);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9dcd95u; recomp_jump(c, 0x9dcd9au); return;
}
__attribute__((noinline)) void fn_009dcd9a(X86 *RECOMP_CTX c) {
    {   /* 009dcd9a POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dcd9b RET */
}
__attribute__((noinline)) void fn_009dcda0(X86 *RECOMP_CTX c) {
    {   /* 009dcda0 PUSH 0x9e9aa0 */
        uint32_t v_ = 0x9e9aa0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dcda5 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9dcdaau);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9dcda5u; recomp_jump(c, 0x9dcdaau); return;
}
__attribute__((noinline)) void fn_009dcdaa(X86 *RECOMP_CTX c) {
    {   /* 009dcdaa POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dcdab RET */
}
__attribute__((noinline)) void fn_009dcdb0(X86 *RECOMP_CTX c) {
    {   /* 009dcdb0 PUSH 0x9e9ad0 */
        uint32_t v_ = 0x9e9ad0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dcdb5 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9dcdbau);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9dcdb5u; recomp_jump(c, 0x9dcdbau); return;
}
__attribute__((noinline)) void fn_009dcdba(X86 *RECOMP_CTX c) {
    {   /* 009dcdba POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dcdbb RET */
}
__attribute__((noinline)) void fn_009dcdc0(X86 *RECOMP_CTX c) {
    {   /* 009dcdc0 PUSH 0xae6f24 */
        uint32_t v_ = 0xae6f24u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dcdc5 PUSH 0xa5a2f0 */
        uint32_t v_ = 0xa5a2f0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb5173cu;  /* 009dcdca MOV ECX,0xb5173c */
    {   /* 009dcdcf CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9dcdd4u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9dcdcfu; recomp_jump(c, 0x9dcdd4u); return;
}
__attribute__((noinline)) void fn_009dcdd4(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dcdd4 RET */
}
__attribute__((noinline)) void fn_009dcde0(X86 *RECOMP_CTX c) {
    {   /* 009dcde0 PUSH 0x6d1500 */
        uint32_t v_ = 0x6d1500u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dcde5 PUSH 0x71af20 */
        uint32_t v_ = 0x71af20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dcdea PUSH 0xa */
        uint32_t v_ = 0xau;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dcdec PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dcdee PUSH 0xb52104 */
        uint32_t v_ = 0xb52104u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dcdf3 CALL 0x962f5b */
        c->r[4] -= 4; wr32(c->r[4], 0x9dcdf8u);
        recomp_call(c, 0x962f5bu);
    }
    c->eip = 0x9dcdf3u; recomp_jump(c, 0x9dcdf8u); return;
}
__attribute__((noinline)) void fn_009dcdf8(X86 *RECOMP_CTX c) {
    {   /* 009dcdf8 PUSH 0x9e9b00 */
        uint32_t v_ = 0x9e9b00u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dcdfd CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9dce02u);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9dcdfdu; recomp_jump(c, 0x9dce02u); return;
}
__attribute__((noinline)) void fn_009dce02(X86 *RECOMP_CTX c) {
    {   /* 009dce02 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dce03 RET */
}
__attribute__((noinline)) void fn_009dce10(X86 *RECOMP_CTX c) {
    {   /* 009dce10 PUSH 0xb52288 */
        uint32_t v_ = 0xb52288u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dce15 PUSH 0xa5a674 */
        uint32_t v_ = 0xa5a674u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb52130u;  /* 009dce1a MOV ECX,0xb52130 */
    {   /* 009dce1f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9dce24u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9dce1fu; recomp_jump(c, 0x9dce24u); return;
}
__attribute__((noinline)) void fn_009dce24(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dce24 RET */
}
__attribute__((noinline)) void fn_009dce30(X86 *RECOMP_CTX c) {
    c->r[0] = 0xb52298u;  /* 009dce30 MOV EAX,0xb52298 */
    c->r[2] = 0x23u;  /* 009dce35 MOV EDX,0x23 */
    {   /* 009dce3a XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[4] = c->r[4];  /* 009dce3c LEA ESP,dword ptr [ESP] */
    c->eip = 0x9dce3cu; recomp_jump(c, 0x9dce40u); return;
}
__attribute__((noinline)) void fn_009dce40(X86 *RECOMP_CTX c) {
L_009dce40: ;
    wr32((c->r[0] + 0xfffffff8u), (uint32_t)(c->r[1]));  /* 009dce40 MOV dword ptr [EAX + -0x8],ECX */
    wr32((c->r[0] + 0xfffffffcu), (uint32_t)(c->r[1]));  /* 009dce43 MOV dword ptr [EAX + -0x4],ECX */
    wr32(c->r[0], (uint32_t)(c->r[1]));  /* 009dce46 MOV dword ptr [EAX],ECX */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[1]));  /* 009dce48 MOV dword ptr [EAX + 0x4],ECX */
    {   /* 009dce4b ADD EAX,0x10 */
        uint32_t a_ = c->r[0], b_ = 0x10u;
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
    {   /* 009dce4e DEC EDX */
        uint32_t a_ = c->r[2], b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { recomp_jump(c, 0x009dce40u); }  /* 009dce4f JNE 0x9dce40 */
    c->eip = 0x9dce4fu; recomp_jump(c, 0x9dce51u); return;
}
__attribute__((noinline)) void fn_009dce51(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dce51 RET */
}
__attribute__((noinline)) void fn_009dce60(X86 *RECOMP_CTX c) {
    {   /* 009dce60 PUSH 0x9e9b20 */
        uint32_t v_ = 0x9e9b20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dce65 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9dce6au);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9dce65u; recomp_jump(c, 0x9dce6au); return;
}
__attribute__((noinline)) void fn_009dce6a(X86 *RECOMP_CTX c) {
    {   /* 009dce6a POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dce6b RET */
}
__attribute__((noinline)) void fn_009dce70(X86 *RECOMP_CTX c) {
    {   /* 009dce70 PUSH 0xb52914 */
        uint32_t v_ = 0xb52914u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dce75 PUSH 0xa5a778 */
        uint32_t v_ = 0xa5a778u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb52288u;  /* 009dce7a MOV ECX,0xb52288 */
    {   /* 009dce7f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9dce84u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9dce7fu; recomp_jump(c, 0x9dce84u); return;
}
__attribute__((noinline)) void fn_009dce84(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dce84 RET */
}
__attribute__((noinline)) void fn_009dce90(X86 *RECOMP_CTX c) {
    {   /* 009dce90 PUSH 0xae6f24 */
        uint32_t v_ = 0xae6f24u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dce95 PUSH 0xa5a9cc */
        uint32_t v_ = 0xa5a9ccu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb52710u;  /* 009dce9a MOV ECX,0xb52710 */
    {   /* 009dce9f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9dcea4u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9dce9fu; recomp_jump(c, 0x9dcea4u); return;
}
__attribute__((noinline)) void fn_009dcea4(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dcea4 RET */
}
__attribute__((noinline)) void fn_009dceb0(X86 *RECOMP_CTX c) {
    {   /* 009dceb0 PUSH 0xae6f24 */
        uint32_t v_ = 0xae6f24u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dceb5 PUSH 0xa5ac00 */
        uint32_t v_ = 0xa5ac00u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb52890u;  /* 009dceba MOV ECX,0xb52890 */
    {   /* 009dcebf CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9dcec4u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9dcebfu; recomp_jump(c, 0x9dcec4u); return;
}
__attribute__((noinline)) void fn_009dcec4(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dcec4 RET */
}
__attribute__((noinline)) void fn_009dced0(X86 *RECOMP_CTX c) {
    {   /* 009dced0 PUSH 0xae6f24 */
        uint32_t v_ = 0xae6f24u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dced5 PUSH 0xa5ae18 */
        uint32_t v_ = 0xa5ae18u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb528fcu;  /* 009dceda MOV ECX,0xb528fc */
    {   /* 009dcedf CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9dcee4u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9dcedfu; recomp_jump(c, 0x9dcee4u); return;
}
__attribute__((noinline)) void fn_009dcee4(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dcee4 RET */
}
__attribute__((noinline)) void fn_009dcef0(X86 *RECOMP_CTX c) {
    {   /* 009dcef0 PUSH 0x9e9b50 */
        uint32_t v_ = 0x9e9b50u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dcef5 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9dcefau);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9dcef5u; recomp_jump(c, 0x9dcefau); return;
}
__attribute__((noinline)) void fn_009dcefa(X86 *RECOMP_CTX c) {
    {   /* 009dcefa POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dcefb RET */
}
__attribute__((noinline)) void fn_009dcf00(X86 *RECOMP_CTX c) {
    {   /* 009dcf00 PUSH 0x9e9b80 */
        uint32_t v_ = 0x9e9b80u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dcf05 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9dcf0au);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9dcf05u; recomp_jump(c, 0x9dcf0au); return;
}
__attribute__((noinline)) void fn_009dcf0a(X86 *RECOMP_CTX c) {
    {   /* 009dcf0a POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dcf0b RET */
}
__attribute__((noinline)) void fn_009dcf10(X86 *RECOMP_CTX c) {
    {   /* 009dcf10 PUSH 0xb4d1f8 */
        uint32_t v_ = 0xb4d1f8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dcf15 PUSH 0xa5af50 */
        uint32_t v_ = 0xa5af50u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb52914u;  /* 009dcf1a MOV ECX,0xb52914 */
    {   /* 009dcf1f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9dcf24u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9dcf1fu; recomp_jump(c, 0x9dcf24u); return;
}
__attribute__((noinline)) void fn_009dcf24(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dcf24 RET */
}
__attribute__((noinline)) void fn_009dcf30(X86 *RECOMP_CTX c) {
    {   /* 009dcf30 PUSH 0x9e9bb0 */
        uint32_t v_ = 0x9e9bb0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dcf35 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9dcf3au);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9dcf35u; recomp_jump(c, 0x9dcf3au); return;
}
__attribute__((noinline)) void fn_009dcf3a(X86 *RECOMP_CTX c) {
    {   /* 009dcf3a POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dcf3b RET */
}
__attribute__((noinline)) void fn_009dcf40(X86 *RECOMP_CTX c) {
    {   /* 009dcf40 PUSH 0xae6f24 */
        uint32_t v_ = 0xae6f24u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dcf45 PUSH 0xa5b0a4 */
        uint32_t v_ = 0xa5b0a4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb52928u;  /* 009dcf4a MOV ECX,0xb52928 */
    {   /* 009dcf4f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9dcf54u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9dcf4fu; recomp_jump(c, 0x9dcf54u); return;
}
__attribute__((noinline)) void fn_009dcf54(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dcf54 RET */
}
__attribute__((noinline)) void fn_009dcf60(X86 *RECOMP_CTX c) {
    {   /* 009dcf60 PUSH 0xb52914 */
        uint32_t v_ = 0xb52914u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dcf65 PUSH 0xa5b120 */
        uint32_t v_ = 0xa5b120u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb52964u;  /* 009dcf6a MOV ECX,0xb52964 */
    {   /* 009dcf6f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9dcf74u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9dcf6fu; recomp_jump(c, 0x9dcf74u); return;
}
__attribute__((noinline)) void fn_009dcf74(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dcf74 RET */
}
__attribute__((noinline)) void fn_009dcf80(X86 *RECOMP_CTX c) {
    {   /* 009dcf80 PUSH 0xae6f24 */
        uint32_t v_ = 0xae6f24u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dcf85 PUSH 0xa5b350 */
        uint32_t v_ = 0xa5b350u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb52a08u;  /* 009dcf8a MOV ECX,0xb52a08 */
    {   /* 009dcf8f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9dcf94u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9dcf8fu; recomp_jump(c, 0x9dcf94u); return;
}
__attribute__((noinline)) void fn_009dcf94(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dcf94 RET */
}
__attribute__((noinline)) void fn_009dcfa0(X86 *RECOMP_CTX c) {
    {   /* 009dcfa0 PUSH 0xae6f24 */
        uint32_t v_ = 0xae6f24u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dcfa5 PUSH 0xa5b720 */
        uint32_t v_ = 0xa5b720u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb52a44u;  /* 009dcfaa MOV ECX,0xb52a44 */
    {   /* 009dcfaf CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9dcfb4u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9dcfafu; recomp_jump(c, 0x9dcfb4u); return;
}
__attribute__((noinline)) void fn_009dcfb4(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dcfb4 RET */
}
__attribute__((noinline)) void fn_009dcfc0(X86 *RECOMP_CTX c) {
    {   /* 009dcfc0 PUSH 0x6d1500 */
        uint32_t v_ = 0x6d1500u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dcfc5 PUSH 0x71af20 */
        uint32_t v_ = 0x71af20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dcfca PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dcfcc PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dcfce PUSH 0xb52a4c */
        uint32_t v_ = 0xb52a4cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dcfd3 CALL 0x962f5b */
        c->r[4] -= 4; wr32(c->r[4], 0x9dcfd8u);
        recomp_call(c, 0x962f5bu);
    }
    c->eip = 0x9dcfd3u; recomp_jump(c, 0x9dcfd8u); return;
}
__attribute__((noinline)) void fn_009dcfd8(X86 *RECOMP_CTX c) {
    {   /* 009dcfd8 PUSH 0x9e9be0 */
        uint32_t v_ = 0x9e9be0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dcfdd CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9dcfe2u);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9dcfddu; recomp_jump(c, 0x9dcfe2u); return;
}
__attribute__((noinline)) void fn_009dcfe2(X86 *RECOMP_CTX c) {
    {   /* 009dcfe2 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dcfe3 RET */
}
__attribute__((noinline)) void fn_009dcff0(X86 *RECOMP_CTX c) {
    {   /* 009dcff0 PUSH 0x6d1500 */
        uint32_t v_ = 0x6d1500u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dcff5 PUSH 0x71af20 */
        uint32_t v_ = 0x71af20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dcffa PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dcffc PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dcffe PUSH 0xb52a34 */
        uint32_t v_ = 0xb52a34u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dd003 CALL 0x962f5b */
        c->r[4] -= 4; wr32(c->r[4], 0x9dd008u);
        recomp_call(c, 0x962f5bu);
    }
    c->eip = 0x9dd003u; recomp_jump(c, 0x9dd008u); return;
}
__attribute__((noinline)) void fn_009dd008(X86 *RECOMP_CTX c) {
    {   /* 009dd008 PUSH 0x9e9c00 */
        uint32_t v_ = 0x9e9c00u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dd00d CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9dd012u);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9dd00du; recomp_jump(c, 0x9dd012u); return;
}
__attribute__((noinline)) void fn_009dd012(X86 *RECOMP_CTX c) {
    {   /* 009dd012 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dd013 RET */
}
__attribute__((noinline)) void fn_009dd020(X86 *RECOMP_CTX c) {
    {   /* 009dd020 PUSH 0x401540 */
        uint32_t v_ = 0x401540u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dd025 PUSH 0x71af20 */
        uint32_t v_ = 0x71af20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dd02a PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dd02c PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dd02e PUSH 0xb52a54 */
        uint32_t v_ = 0xb52a54u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dd033 CALL 0x962f5b */
        c->r[4] -= 4; wr32(c->r[4], 0x9dd038u);
        recomp_call(c, 0x962f5bu);
    }
    c->eip = 0x9dd033u; recomp_jump(c, 0x9dd038u); return;
}
__attribute__((noinline)) void fn_009dd038(X86 *RECOMP_CTX c) {
    {   /* 009dd038 PUSH 0x9e9c20 */
        uint32_t v_ = 0x9e9c20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dd03d CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9dd042u);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9dd03du; recomp_jump(c, 0x9dd042u); return;
}
__attribute__((noinline)) void fn_009dd042(X86 *RECOMP_CTX c) {
    {   /* 009dd042 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dd043 RET */
}
__attribute__((noinline)) void fn_009dd050(X86 *RECOMP_CTX c) {
    {   /* 009dd050 PUSH 0xb52914 */
        uint32_t v_ = 0xb52914u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dd055 PUSH 0xa5b7e0 */
        uint32_t v_ = 0xa5b7e0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb52a70u;  /* 009dd05a MOV ECX,0xb52a70 */
    {   /* 009dd05f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9dd064u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9dd05fu; recomp_jump(c, 0x9dd064u); return;
}
__attribute__((noinline)) void fn_009dd064(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dd064 RET */
}
__attribute__((noinline)) void fn_009dd070(X86 *RECOMP_CTX c) {
    {   /* 009dd070 PUSH 0xae6f24 */
        uint32_t v_ = 0xae6f24u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dd075 PUSH 0xa5b948 */
        uint32_t v_ = 0xa5b948u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb52ae0u;  /* 009dd07a MOV ECX,0xb52ae0 */
    {   /* 009dd07f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9dd084u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9dd07fu; recomp_jump(c, 0x9dd084u); return;
}
__attribute__((noinline)) void fn_009dd084(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dd084 RET */
}
__attribute__((noinline)) void fn_009dd090(X86 *RECOMP_CTX c) {
    {   /* 009dd090 PUSH 0xb52c00 */
        uint32_t v_ = 0xb52c00u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dd095 PUSH 0xa5ba28 */
        uint32_t v_ = 0xa5ba28u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb52bf8u;  /* 009dd09a MOV ECX,0xb52bf8 */
    {   /* 009dd09f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9dd0a4u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9dd09fu; recomp_jump(c, 0x9dd0a4u); return;
}
__attribute__((noinline)) void fn_009dd0a4(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dd0a4 RET */
}
__attribute__((noinline)) void fn_009dd0b0(X86 *RECOMP_CTX c) {
    {   /* 009dd0b0 PUSH 0xb52130 */
        uint32_t v_ = 0xb52130u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dd0b5 PUSH 0xa5bb94 */
        uint32_t v_ = 0xa5bb94u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb52c08u;  /* 009dd0ba MOV ECX,0xb52c08 */
    {   /* 009dd0bf CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9dd0c4u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9dd0bfu; recomp_jump(c, 0x9dd0c4u); return;
}
__attribute__((noinline)) void fn_009dd0c4(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dd0c4 RET */
}
__attribute__((noinline)) void fn_009dd0d0(X86 *RECOMP_CTX c) {
    {   /* 009dd0d0 PUSH 0xb52288 */
        uint32_t v_ = 0xb52288u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dd0d5 PUSH 0xa5bbb8 */
        uint32_t v_ = 0xa5bbb8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb52c00u;  /* 009dd0da MOV ECX,0xb52c00 */
    {   /* 009dd0df CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9dd0e4u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9dd0dfu; recomp_jump(c, 0x9dd0e4u); return;
}
__attribute__((noinline)) void fn_009dd0e4(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dd0e4 RET */
}
__attribute__((noinline)) void fn_009dd0f0(X86 *RECOMP_CTX c) {
    {   /* 009dd0f0 PUSH 0xb52c08 */
        uint32_t v_ = 0xb52c08u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dd0f5 PUSH 0xa5bc8c */
        uint32_t v_ = 0xa5bc8cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb52c10u;  /* 009dd0fa MOV ECX,0xb52c10 */
    {   /* 009dd0ff CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9dd104u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9dd0ffu; recomp_jump(c, 0x9dd104u); return;
}
__attribute__((noinline)) void fn_009dd104(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dd104 RET */
}
__attribute__((noinline)) void fn_009dd110(X86 *RECOMP_CTX c) {
    {   /* 009dd110 PUSH 0x9e9c40 */
        uint32_t v_ = 0x9e9c40u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dd115 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9dd11au);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9dd115u; recomp_jump(c, 0x9dd11au); return;
}
__attribute__((noinline)) void fn_009dd11a(X86 *RECOMP_CTX c) {
    {   /* 009dd11a POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dd11b RET */
}
__attribute__((noinline)) void fn_009dd120(X86 *RECOMP_CTX c) {
    {   /* 009dd120 PUSH 0xae6f24 */
        uint32_t v_ = 0xae6f24u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dd125 PUSH 0xa5bdc4 */
        uint32_t v_ = 0xa5bdc4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb52c24u;  /* 009dd12a MOV ECX,0xb52c24 */
    {   /* 009dd12f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9dd134u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9dd12fu; recomp_jump(c, 0x9dd134u); return;
}
__attribute__((noinline)) void fn_009dd134(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dd134 RET */
}
__attribute__((noinline)) void fn_009dd140(X86 *RECOMP_CTX c) {
    {   /* 009dd140 PUSH 0xb52914 */
        uint32_t v_ = 0xb52914u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dd145 PUSH 0xa5be38 */
        uint32_t v_ = 0xa5be38u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb52c34u;  /* 009dd14a MOV ECX,0xb52c34 */
    {   /* 009dd14f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9dd154u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9dd14fu; recomp_jump(c, 0x9dd154u); return;
}
__attribute__((noinline)) void fn_009dd154(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dd154 RET */
}
__attribute__((noinline)) void fn_009dd160(X86 *RECOMP_CTX c) {
    {   /* 009dd160 PUSH 0x6d1500 */
        uint32_t v_ = 0x6d1500u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dd165 PUSH 0x71af20 */
        uint32_t v_ = 0x71af20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dd16a PUSH 0x27 */
        uint32_t v_ = 0x27u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dd16c PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dd16e PUSH 0xb53268 */
        uint32_t v_ = 0xb53268u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dd173 CALL 0x962f5b */
        c->r[4] -= 4; wr32(c->r[4], 0x9dd178u);
        recomp_call(c, 0x962f5bu);
    }
    c->eip = 0x9dd173u; recomp_jump(c, 0x9dd178u); return;
}
__attribute__((noinline)) void fn_009dd178(X86 *RECOMP_CTX c) {
    {   /* 009dd178 PUSH 0x9e9c70 */
        uint32_t v_ = 0x9e9c70u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dd17d CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9dd182u);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9dd17du; recomp_jump(c, 0x9dd182u); return;
}
__attribute__((noinline)) void fn_009dd182(X86 *RECOMP_CTX c) {
    {   /* 009dd182 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dd183 RET */
}
__attribute__((noinline)) void fn_009dd190(X86 *RECOMP_CTX c) {
    {   /* 009dd190 PUSH 0x6d1500 */
        uint32_t v_ = 0x6d1500u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dd195 PUSH 0x71af20 */
        uint32_t v_ = 0x71af20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dd19a PUSH 0x27 */
        uint32_t v_ = 0x27u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dd19c PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dd19e PUSH 0xb52eb8 */
        uint32_t v_ = 0xb52eb8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dd1a3 CALL 0x962f5b */
        c->r[4] -= 4; wr32(c->r[4], 0x9dd1a8u);
        recomp_call(c, 0x962f5bu);
    }
    c->eip = 0x9dd1a3u; recomp_jump(c, 0x9dd1a8u); return;
}
__attribute__((noinline)) void fn_009dd1a8(X86 *RECOMP_CTX c) {
    {   /* 009dd1a8 PUSH 0x9e9c90 */
        uint32_t v_ = 0x9e9c90u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dd1ad CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9dd1b2u);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9dd1adu; recomp_jump(c, 0x9dd1b2u); return;
}
__attribute__((noinline)) void fn_009dd1b2(X86 *RECOMP_CTX c) {
    {   /* 009dd1b2 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dd1b3 RET */
}
__attribute__((noinline)) void fn_009dd1c0(X86 *RECOMP_CTX c) {
    {   /* 009dd1c0 PUSH 0x6d1500 */
        uint32_t v_ = 0x6d1500u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dd1c5 PUSH 0x71af20 */
        uint32_t v_ = 0x71af20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dd1ca PUSH 0x20 */
        uint32_t v_ = 0x20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dd1cc PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dd1ce PUSH 0xb53670 */
        uint32_t v_ = 0xb53670u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dd1d3 CALL 0x962f5b */
        c->r[4] -= 4; wr32(c->r[4], 0x9dd1d8u);
        recomp_call(c, 0x962f5bu);
    }
    c->eip = 0x9dd1d3u; recomp_jump(c, 0x9dd1d8u); return;
}
__attribute__((noinline)) void fn_009dd1d8(X86 *RECOMP_CTX c) {
    {   /* 009dd1d8 PUSH 0x9e9cb0 */
        uint32_t v_ = 0x9e9cb0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dd1dd CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9dd1e2u);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9dd1ddu; recomp_jump(c, 0x9dd1e2u); return;
}
__attribute__((noinline)) void fn_009dd1e2(X86 *RECOMP_CTX c) {
    {   /* 009dd1e2 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dd1e3 RET */
}
__attribute__((noinline)) void fn_009dd1f0(X86 *RECOMP_CTX c) {
    {   /* 009dd1f0 PUSH 0x401540 */
        uint32_t v_ = 0x401540u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dd1f5 PUSH 0x71af20 */
        uint32_t v_ = 0x71af20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dd1fa PUSH 0x36 */
        uint32_t v_ = 0x36u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dd1fc PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dd1fe PUSH 0xb536f0 */
        uint32_t v_ = 0xb536f0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dd203 CALL 0x962f5b */
        c->r[4] -= 4; wr32(c->r[4], 0x9dd208u);
        recomp_call(c, 0x962f5bu);
    }
    c->eip = 0x9dd203u; recomp_jump(c, 0x9dd208u); return;
}
__attribute__((noinline)) void fn_009dd208(X86 *RECOMP_CTX c) {
    {   /* 009dd208 PUSH 0x9e9cd0 */
        uint32_t v_ = 0x9e9cd0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dd20d CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9dd212u);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9dd20du; recomp_jump(c, 0x9dd212u); return;
}
__attribute__((noinline)) void fn_009dd212(X86 *RECOMP_CTX c) {
    {   /* 009dd212 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dd213 RET */
}
__attribute__((noinline)) void fn_009dd220(X86 *RECOMP_CTX c) {
    {   /* 009dd220 PUSH 0x6d1500 */
        uint32_t v_ = 0x6d1500u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dd225 PUSH 0x71af20 */
        uint32_t v_ = 0x71af20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dd22a PUSH 0x21 */
        uint32_t v_ = 0x21u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dd22c PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dd22e PUSH 0xb533d8 */
        uint32_t v_ = 0xb533d8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dd233 CALL 0x962f5b */
        c->r[4] -= 4; wr32(c->r[4], 0x9dd238u);
        recomp_call(c, 0x962f5bu);
    }
    c->eip = 0x9dd233u; recomp_jump(c, 0x9dd238u); return;
}
__attribute__((noinline)) void fn_009dd238(X86 *RECOMP_CTX c) {
    {   /* 009dd238 PUSH 0x9e9cf0 */
        uint32_t v_ = 0x9e9cf0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dd23d CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9dd242u);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9dd23du; recomp_jump(c, 0x9dd242u); return;
}
__attribute__((noinline)) void fn_009dd242(X86 *RECOMP_CTX c) {
    {   /* 009dd242 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dd243 RET */
}
__attribute__((noinline)) void fn_009dd250(X86 *RECOMP_CTX c) {
    {   /* 009dd250 PUSH 0x6d1500 */
        uint32_t v_ = 0x6d1500u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dd255 PUSH 0x71af20 */
        uint32_t v_ = 0x71af20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dd25a PUSH 0x31 */
        uint32_t v_ = 0x31u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dd25c PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dd25e PUSH 0xb53310 */
        uint32_t v_ = 0xb53310u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dd263 CALL 0x962f5b */
        c->r[4] -= 4; wr32(c->r[4], 0x9dd268u);
        recomp_call(c, 0x962f5bu);
    }
    c->eip = 0x9dd263u; recomp_jump(c, 0x9dd268u); return;
}
__attribute__((noinline)) void fn_009dd268(X86 *RECOMP_CTX c) {
    {   /* 009dd268 PUSH 0x9e9d10 */
        uint32_t v_ = 0x9e9d10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dd26d CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9dd272u);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9dd26du; recomp_jump(c, 0x9dd272u); return;
}
__attribute__((noinline)) void fn_009dd272(X86 *RECOMP_CTX c) {
    {   /* 009dd272 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dd273 RET */
}
__attribute__((noinline)) void fn_009dd280(X86 *RECOMP_CTX c) {
    c->r[0] = 0xb53468u;  /* 009dd280 MOV EAX,0xb53468 */
    c->r[2] = 0x21u;  /* 009dd285 MOV EDX,0x21 */
    {   /* 009dd28a XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[4] = c->r[4];  /* 009dd28c LEA ESP,dword ptr [ESP] */
    c->eip = 0x9dd28cu; recomp_jump(c, 0x9dd290u); return;
}
__attribute__((noinline)) void fn_009dd290(X86 *RECOMP_CTX c) {
L_009dd290: ;
    wr32((c->r[0] + 0xfffffff8u), (uint32_t)(c->r[1]));  /* 009dd290 MOV dword ptr [EAX + -0x8],ECX */
    wr32((c->r[0] + 0xfffffffcu), (uint32_t)(c->r[1]));  /* 009dd293 MOV dword ptr [EAX + -0x4],ECX */
    wr32(c->r[0], (uint32_t)(c->r[1]));  /* 009dd296 MOV dword ptr [EAX],ECX */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[1]));  /* 009dd298 MOV dword ptr [EAX + 0x4],ECX */
    {   /* 009dd29b ADD EAX,0x10 */
        uint32_t a_ = c->r[0], b_ = 0x10u;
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
    {   /* 009dd29e DEC EDX */
        uint32_t a_ = c->r[2], b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { recomp_jump(c, 0x009dd290u); }  /* 009dd29f JNE 0x9dd290 */
    c->eip = 0x9dd29fu; recomp_jump(c, 0x9dd2a1u); return;
}
__attribute__((noinline)) void fn_009dd2a1(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dd2a1 RET */
}
__attribute__((noinline)) void fn_009dd2b0(X86 *RECOMP_CTX c) {
    c->r[0] = 0xb52f60u;  /* 009dd2b0 MOV EAX,0xb52f60 */
    c->r[2] = 0x31u;  /* 009dd2b5 MOV EDX,0x31 */
    {   /* 009dd2ba XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[4] = c->r[4];  /* 009dd2bc LEA ESP,dword ptr [ESP] */
    c->eip = 0x9dd2bcu; recomp_jump(c, 0x9dd2c0u); return;
}
__attribute__((noinline)) void fn_009dd2c0(X86 *RECOMP_CTX c) {
L_009dd2c0: ;
    wr32((c->r[0] + 0xfffffff8u), (uint32_t)(c->r[1]));  /* 009dd2c0 MOV dword ptr [EAX + -0x8],ECX */
    wr32((c->r[0] + 0xfffffffcu), (uint32_t)(c->r[1]));  /* 009dd2c3 MOV dword ptr [EAX + -0x4],ECX */
    wr32(c->r[0], (uint32_t)(c->r[1]));  /* 009dd2c6 MOV dword ptr [EAX],ECX */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[1]));  /* 009dd2c8 MOV dword ptr [EAX + 0x4],ECX */
    {   /* 009dd2cb ADD EAX,0x10 */
        uint32_t a_ = c->r[0], b_ = 0x10u;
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
    {   /* 009dd2ce DEC EDX */
        uint32_t a_ = c->r[2], b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { recomp_jump(c, 0x009dd2c0u); }  /* 009dd2cf JNE 0x9dd2c0 */
    c->eip = 0x9dd2cfu; recomp_jump(c, 0x9dd2d1u); return;
}
__attribute__((noinline)) void fn_009dd2d1(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dd2d1 RET */
}
__attribute__((noinline)) void fn_009dd2e0(X86 *RECOMP_CTX c) {
    {   /* 009dd2e0 PUSH 0xae6f24 */
        uint32_t v_ = 0xae6f24u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dd2e5 PUSH 0xa5c204 */
        uint32_t v_ = 0xa5c204u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb53304u;  /* 009dd2ea MOV ECX,0xb53304 */
    {   /* 009dd2ef CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9dd2f4u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9dd2efu; recomp_jump(c, 0x9dd2f4u); return;
}
__attribute__((noinline)) void fn_009dd2f4(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dd2f4 RET */
}
__attribute__((noinline)) void fn_009dd300(X86 *RECOMP_CTX c) {
    {   /* 009dd300 PUSH 0x9e9d30 */
        uint32_t v_ = 0x9e9d30u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dd305 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9dd30au);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9dd305u; recomp_jump(c, 0x9dd30au); return;
}
__attribute__((noinline)) void fn_009dd30a(X86 *RECOMP_CTX c) {
    {   /* 009dd30a POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dd30b RET */
}
__attribute__((noinline)) void fn_009dd310(X86 *RECOMP_CTX c) {
    {   /* 009dd310 PUSH 0x9e9d60 */
        uint32_t v_ = 0x9e9d60u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dd315 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9dd31au);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9dd315u; recomp_jump(c, 0x9dd31au); return;
}
__attribute__((noinline)) void fn_009dd31a(X86 *RECOMP_CTX c) {
    {   /* 009dd31a POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dd31b RET */
}
__attribute__((noinline)) void fn_009dd320(X86 *RECOMP_CTX c) {
    c->r[0] = 0xb53800u;  /* 009dd320 MOV EAX,0xb53800 */
    c->r[2] = 0x10u;  /* 009dd325 MOV EDX,0x10 */
    {   /* 009dd32a XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[4] = c->r[4];  /* 009dd32c LEA ESP,dword ptr [ESP] */
    c->eip = 0x9dd32cu; recomp_jump(c, 0x9dd330u); return;
}
__attribute__((noinline)) void fn_009dd330(X86 *RECOMP_CTX c) {
L_009dd330: ;
    wr32((c->r[0] + 0xfffffff8u), (uint32_t)(c->r[1]));  /* 009dd330 MOV dword ptr [EAX + -0x8],ECX */
    wr32((c->r[0] + 0xfffffffcu), (uint32_t)(c->r[1]));  /* 009dd333 MOV dword ptr [EAX + -0x4],ECX */
    wr32(c->r[0], (uint32_t)(c->r[1]));  /* 009dd336 MOV dword ptr [EAX],ECX */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[1]));  /* 009dd338 MOV dword ptr [EAX + 0x4],ECX */
    {   /* 009dd33b ADD EAX,0x10 */
        uint32_t a_ = c->r[0], b_ = 0x10u;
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
    {   /* 009dd33e DEC EDX */
        uint32_t a_ = c->r[2], b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { recomp_jump(c, 0x009dd330u); }  /* 009dd33f JNE 0x9dd330 */
    c->eip = 0x9dd33fu; recomp_jump(c, 0x9dd341u); return;
}
__attribute__((noinline)) void fn_009dd341(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dd341 RET */
}
__attribute__((noinline)) void fn_009dd350(X86 *RECOMP_CTX c) {
    {   /* 009dd350 PUSH 0x9e9d90 */
        uint32_t v_ = 0x9e9d90u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dd355 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9dd35au);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9dd355u; recomp_jump(c, 0x9dd35au); return;
}
__attribute__((noinline)) void fn_009dd35a(X86 *RECOMP_CTX c) {
    {   /* 009dd35a POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dd35b RET */
}
__attribute__((noinline)) void fn_009dd360(X86 *RECOMP_CTX c) {
    {   /* 009dd360 PUSH 0x9e9dc0 */
        uint32_t v_ = 0x9e9dc0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dd365 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9dd36au);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9dd365u; recomp_jump(c, 0x9dd36au); return;
}
__attribute__((noinline)) void fn_009dd36a(X86 *RECOMP_CTX c) {
    {   /* 009dd36a POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dd36b RET */
}
__attribute__((noinline)) void fn_009dd370(X86 *RECOMP_CTX c) {
    {   /* 009dd370 PUSH 0x9e9df0 */
        uint32_t v_ = 0x9e9df0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dd375 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9dd37au);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9dd375u; recomp_jump(c, 0x9dd37au); return;
}
__attribute__((noinline)) void fn_009dd37a(X86 *RECOMP_CTX c) {
    {   /* 009dd37a POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dd37b RET */
}
__attribute__((noinline)) void fn_009dd380(X86 *RECOMP_CTX c) {
    {   /* 009dd380 PUSH 0xae6f24 */
        uint32_t v_ = 0xae6f24u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dd385 PUSH 0xa5cc00 */
        uint32_t v_ = 0xa5cc00u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb53900u;  /* 009dd38a MOV ECX,0xb53900 */
    {   /* 009dd38f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9dd394u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9dd38fu; recomp_jump(c, 0x9dd394u); return;
}
__attribute__((noinline)) void fn_009dd394(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dd394 RET */
}
__attribute__((noinline)) void fn_009dd3a0(X86 *RECOMP_CTX c) {
    {   /* 009dd3a0 PUSH 0x401540 */
        uint32_t v_ = 0x401540u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dd3a5 PUSH 0x71af20 */
        uint32_t v_ = 0x71af20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dd3aa PUSH 0x3c */
        uint32_t v_ = 0x3cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dd3ac PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dd3ae PUSH 0xb53910 */
        uint32_t v_ = 0xb53910u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dd3b3 CALL 0x962f5b */
        c->r[4] -= 4; wr32(c->r[4], 0x9dd3b8u);
        recomp_call(c, 0x962f5bu);
    }
    c->eip = 0x9dd3b3u; recomp_jump(c, 0x9dd3b8u); return;
}
__attribute__((noinline)) void fn_009dd3b8(X86 *RECOMP_CTX c) {
    {   /* 009dd3b8 PUSH 0x9e9e20 */
        uint32_t v_ = 0x9e9e20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dd3bd CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9dd3c2u);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9dd3bdu; recomp_jump(c, 0x9dd3c2u); return;
}
__attribute__((noinline)) void fn_009dd3c2(X86 *RECOMP_CTX c) {
    {   /* 009dd3c2 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dd3c3 RET */
}
__attribute__((noinline)) void fn_009dd3d0(X86 *RECOMP_CTX c) {
    {   /* 009dd3d0 PUSH 0xb5173c */
        uint32_t v_ = 0xb5173cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dd3d5 PUSH 0xa5cd54 */
        uint32_t v_ = 0xa5cd54u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb53a00u;  /* 009dd3da MOV ECX,0xb53a00 */
    {   /* 009dd3df CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9dd3e4u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9dd3dfu; recomp_jump(c, 0x9dd3e4u); return;
}
__attribute__((noinline)) void fn_009dd3e4(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dd3e4 RET */
}
__attribute__((noinline)) void fn_009dd3f0(X86 *RECOMP_CTX c) {
    {   /* 009dd3f0 PUSH 0x401540 */
        uint32_t v_ = 0x401540u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dd3f5 PUSH 0x71af20 */
        uint32_t v_ = 0x71af20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dd3fa PUSH 0x14 */
        uint32_t v_ = 0x14u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dd3fc PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dd3fe PUSH 0xb53a10 */
        uint32_t v_ = 0xb53a10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dd403 CALL 0x962f5b */
        c->r[4] -= 4; wr32(c->r[4], 0x9dd408u);
        recomp_call(c, 0x962f5bu);
    }
    c->eip = 0x9dd403u; recomp_jump(c, 0x9dd408u); return;
}
__attribute__((noinline)) void fn_009dd408(X86 *RECOMP_CTX c) {
    {   /* 009dd408 PUSH 0x9e9e40 */
        uint32_t v_ = 0x9e9e40u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dd40d CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9dd412u);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9dd40du; recomp_jump(c, 0x9dd412u); return;
}
__attribute__((noinline)) void fn_009dd412(X86 *RECOMP_CTX c) {
    {   /* 009dd412 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dd413 RET */
}
__attribute__((noinline)) void fn_009dd420(X86 *RECOMP_CTX c) {
    {   /* 009dd420 PUSH 0xb5173c */
        uint32_t v_ = 0xb5173cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dd425 PUSH 0xa5ce4c */
        uint32_t v_ = 0xa5ce4cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb53a08u;  /* 009dd42a MOV ECX,0xb53a08 */
    {   /* 009dd42f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9dd434u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9dd42fu; recomp_jump(c, 0x9dd434u); return;
}
__attribute__((noinline)) void fn_009dd434(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dd434 RET */
}
__attribute__((noinline)) void fn_009dd440(X86 *RECOMP_CTX c) {
    {   /* 009dd440 PUSH 0xb5173c */
        uint32_t v_ = 0xb5173cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dd445 PUSH 0xa5cfdc */
        uint32_t v_ = 0xa5cfdcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb53a60u;  /* 009dd44a MOV ECX,0xb53a60 */
    {   /* 009dd44f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9dd454u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9dd44fu; recomp_jump(c, 0x9dd454u); return;
}
__attribute__((noinline)) void fn_009dd454(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dd454 RET */
}
__attribute__((noinline)) void fn_009dd460(X86 *RECOMP_CTX c) {
    {   /* 009dd460 PUSH 0xae6f24 */
        uint32_t v_ = 0xae6f24u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dd465 PUSH 0xa5d210 */
        uint32_t v_ = 0xa5d210u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb53a68u;  /* 009dd46a MOV ECX,0xb53a68 */
    {   /* 009dd46f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9dd474u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9dd46fu; recomp_jump(c, 0x9dd474u); return;
}
__attribute__((noinline)) void fn_009dd474(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dd474 RET */
}
__attribute__((noinline)) void fn_009dd480(X86 *RECOMP_CTX c) {
    {   /* 009dd480 PUSH 0xb5173c */
        uint32_t v_ = 0xb5173cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dd485 PUSH 0xa5d324 */
        uint32_t v_ = 0xa5d324u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb53ae0u;  /* 009dd48a MOV ECX,0xb53ae0 */
    {   /* 009dd48f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9dd494u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9dd48fu; recomp_jump(c, 0x9dd494u); return;
}
__attribute__((noinline)) void fn_009dd494(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dd494 RET */
}
__attribute__((noinline)) void fn_009dd4a0(X86 *RECOMP_CTX c) {
    {   /* 009dd4a0 PUSH 0x401540 */
        uint32_t v_ = 0x401540u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dd4a5 PUSH 0x71af20 */
        uint32_t v_ = 0x71af20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dd4aa PUSH 0x1c */
        uint32_t v_ = 0x1cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dd4ac PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dd4ae PUSH 0xb53a70 */
        uint32_t v_ = 0xb53a70u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dd4b3 CALL 0x962f5b */
        c->r[4] -= 4; wr32(c->r[4], 0x9dd4b8u);
        recomp_call(c, 0x962f5bu);
    }
    c->eip = 0x9dd4b3u; recomp_jump(c, 0x9dd4b8u); return;
}
__attribute__((noinline)) void fn_009dd4b8(X86 *RECOMP_CTX c) {
    {   /* 009dd4b8 PUSH 0x9e9e60 */
        uint32_t v_ = 0x9e9e60u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dd4bd CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9dd4c2u);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9dd4bdu; recomp_jump(c, 0x9dd4c2u); return;
}
__attribute__((noinline)) void fn_009dd4c2(X86 *RECOMP_CTX c) {
    {   /* 009dd4c2 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dd4c3 RET */
}
__attribute__((noinline)) void fn_009dd4d0(X86 *RECOMP_CTX c) {
    {   /* 009dd4d0 PUSH 0xae6f24 */
        uint32_t v_ = 0xae6f24u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dd4d5 PUSH 0xa5d4c4 */
        uint32_t v_ = 0xa5d4c4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb53ae8u;  /* 009dd4da MOV ECX,0xb53ae8 */
    {   /* 009dd4df CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9dd4e4u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9dd4dfu; recomp_jump(c, 0x9dd4e4u); return;
}
__attribute__((noinline)) void fn_009dd4e4(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dd4e4 RET */
}
__attribute__((noinline)) void fn_009dd4f0(X86 *RECOMP_CTX c) {
    {   /* 009dd4f0 PUSH 0xb53d00 */
        uint32_t v_ = 0xb53d00u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dd4f5 PUSH 0xa5d840 */
        uint32_t v_ = 0xa5d840u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb53b30u;  /* 009dd4fa MOV ECX,0xb53b30 */
    {   /* 009dd4ff CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9dd504u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9dd4ffu; recomp_jump(c, 0x9dd504u); return;
}
__attribute__((noinline)) void fn_009dd504(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dd504 RET */
}
__attribute__((noinline)) void fn_009dd510(X86 *RECOMP_CTX c) {
    {   /* 009dd510 PUSH 0xb53d00 */
        uint32_t v_ = 0xb53d00u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dd515 PUSH 0xa5e1d0 */
        uint32_t v_ = 0xa5e1d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb53b78u;  /* 009dd51a MOV ECX,0xb53b78 */
    {   /* 009dd51f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9dd524u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9dd51fu; recomp_jump(c, 0x9dd524u); return;
}
__attribute__((noinline)) void fn_009dd524(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dd524 RET */
}
__attribute__((noinline)) void fn_009dd530(X86 *RECOMP_CTX c) {
    {   /* 009dd530 PUSH 0xb48418 */
        uint32_t v_ = 0xb48418u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dd535 PUSH 0xa5e348 */
        uint32_t v_ = 0xa5e348u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb53b80u;  /* 009dd53a MOV ECX,0xb53b80 */
    {   /* 009dd53f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9dd544u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9dd53fu; recomp_jump(c, 0x9dd544u); return;
}
__attribute__((noinline)) void fn_009dd544(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dd544 RET */
}
__attribute__((noinline)) void fn_009dd550(X86 *RECOMP_CTX c) {
    {   /* 009dd550 PUSH 0xb52914 */
        uint32_t v_ = 0xb52914u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dd555 PUSH 0xa5f198 */
        uint32_t v_ = 0xa5f198u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb53b8cu;  /* 009dd55a MOV ECX,0xb53b8c */
    {   /* 009dd55f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9dd564u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9dd55fu; recomp_jump(c, 0x9dd564u); return;
}
__attribute__((noinline)) void fn_009dd564(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dd564 RET */
}
__attribute__((noinline)) void fn_009dd570(X86 *RECOMP_CTX c) {
    {   /* 009dd570 PUSH 0xb52130 */
        uint32_t v_ = 0xb52130u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dd575 PUSH 0xa5f298 */
        uint32_t v_ = 0xa5f298u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb53b94u;  /* 009dd57a MOV ECX,0xb53b94 */
    {   /* 009dd57f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9dd584u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9dd57fu; recomp_jump(c, 0x9dd584u); return;
}
__attribute__((noinline)) void fn_009dd584(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dd584 RET */
}
__attribute__((noinline)) void fn_009dd590(X86 *RECOMP_CTX c) {
    {   /* 009dd590 PUSH 0xb52288 */
        uint32_t v_ = 0xb52288u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dd595 PUSH 0xa5f320 */
        uint32_t v_ = 0xa5f320u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb53b9cu;  /* 009dd59a MOV ECX,0xb53b9c */
    {   /* 009dd59f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9dd5a4u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9dd59fu; recomp_jump(c, 0x9dd5a4u); return;
}
__attribute__((noinline)) void fn_009dd5a4(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dd5a4 RET */
}
__attribute__((noinline)) void fn_009dd5b0(X86 *RECOMP_CTX c) {
    {   /* 009dd5b0 PUSH 0xb52130 */
        uint32_t v_ = 0xb52130u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dd5b5 PUSH 0xa5f428 */
        uint32_t v_ = 0xa5f428u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb53ba4u;  /* 009dd5ba MOV ECX,0xb53ba4 */
    {   /* 009dd5bf CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9dd5c4u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9dd5bfu; recomp_jump(c, 0x9dd5c4u); return;
}
__attribute__((noinline)) void fn_009dd5c4(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dd5c4 RET */
}
__attribute__((noinline)) void fn_009dd5d0(X86 *RECOMP_CTX c) {
    {   /* 009dd5d0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dd5d2 PUSH 0xa5f450 */
        uint32_t v_ = 0xa5f450u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb53d00u;  /* 009dd5d7 MOV ECX,0xb53d00 */
    {   /* 009dd5dc CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9dd5e1u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9dd5dcu; recomp_jump(c, 0x9dd5e1u); return;
}
__attribute__((noinline)) void fn_009dd5e1(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dd5e1 RET */
}
__attribute__((noinline)) void fn_009dd5f0(X86 *RECOMP_CTX c) {
    {   /* 009dd5f0 PUSH 0xb48ec8 */
        uint32_t v_ = 0xb48ec8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dd5f5 PUSH 0xa5f52c */
        uint32_t v_ = 0xa5f52cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb53d20u;  /* 009dd5fa MOV ECX,0xb53d20 */
    {   /* 009dd5ff CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9dd604u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9dd5ffu; recomp_jump(c, 0x9dd604u); return;
}
__attribute__((noinline)) void fn_009dd604(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dd604 RET */
}
__attribute__((noinline)) void fn_009dd610(X86 *RECOMP_CTX c) {
    {   /* 009dd610 PUSH 0xb48dac */
        uint32_t v_ = 0xb48dacu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dd615 PUSH 0xa5f5e8 */
        uint32_t v_ = 0xa5f5e8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb53d28u;  /* 009dd61a MOV ECX,0xb53d28 */
    {   /* 009dd61f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9dd624u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9dd61fu; recomp_jump(c, 0x9dd624u); return;
}
__attribute__((noinline)) void fn_009dd624(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dd624 RET */
}
__attribute__((noinline)) void fn_009dd630(X86 *RECOMP_CTX c) {
    {   /* 009dd630 PUSH 0xb52c00 */
        uint32_t v_ = 0xb52c00u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dd635 PUSH 0xa5f5fc */
        uint32_t v_ = 0xa5f5fcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb53d30u;  /* 009dd63a MOV ECX,0xb53d30 */
    {   /* 009dd63f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9dd644u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9dd63fu; recomp_jump(c, 0x9dd644u); return;
}
__attribute__((noinline)) void fn_009dd644(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dd644 RET */
}
__attribute__((noinline)) void fn_009dd650(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb53d48u;  /* 009dd650 MOV ECX,0xb53d48 */
    {   /* 009dd655 CALL 0x937630 */
        c->r[4] -= 4; wr32(c->r[4], 0x9dd65au);
        recomp_call(c, 0x937630u);
    }
    c->eip = 0x9dd655u; recomp_jump(c, 0x9dd65au); return;
}
__attribute__((noinline)) void fn_009dd65a(X86 *RECOMP_CTX c) {
    {   /* 009dd65a PUSH 0x9e9ed0 */
        uint32_t v_ = 0x9e9ed0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dd65f CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9dd664u);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9dd65fu; recomp_jump(c, 0x9dd664u); return;
}
__attribute__((noinline)) void fn_009dd664(X86 *RECOMP_CTX c) {
    {   /* 009dd664 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dd665 RET */
}
__attribute__((noinline)) void fn_009dd670(X86 *RECOMP_CTX c) {
    {   /* 009dd670 PUSH 0x9e9f40 */
        uint32_t v_ = 0x9e9f40u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dd675 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9dd67au);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9dd675u; recomp_jump(c, 0x9dd67au); return;
}
__attribute__((noinline)) void fn_009dd67a(X86 *RECOMP_CTX c) {
    {   /* 009dd67a POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dd67b RET */
}
__attribute__((noinline)) void fn_009dd680(X86 *RECOMP_CTX c) {
    {   /* 009dd680 PUSH 0x9e9ee0 */
        uint32_t v_ = 0x9e9ee0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dd685 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9dd68au);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9dd685u; recomp_jump(c, 0x9dd68au); return;
}
__attribute__((noinline)) void fn_009dd68a(X86 *RECOMP_CTX c) {
    {   /* 009dd68a POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dd68b RET */
}
__attribute__((noinline)) void fn_009dd690(X86 *RECOMP_CTX c) {
    {   /* 009dd690 PUSH 0x9e9f10 */
        uint32_t v_ = 0x9e9f10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dd695 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9dd69au);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9dd695u; recomp_jump(c, 0x9dd69au); return;
}
__attribute__((noinline)) void fn_009dd69a(X86 *RECOMP_CTX c) {
    {   /* 009dd69a POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dd69b RET */
}
__attribute__((noinline)) void fn_009dd6a0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb53d84u;  /* 009dd6a0 MOV ECX,0xb53d84 */
    {   /* 009dd6a5 CALL 0x93ef20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9dd6aau);
        recomp_call(c, 0x93ef20u);
    }
    c->eip = 0x9dd6a5u; recomp_jump(c, 0x9dd6aau); return;
}
__attribute__((noinline)) void fn_009dd6aa(X86 *RECOMP_CTX c) {
    {   /* 009dd6aa PUSH 0x9e9f80 */
        uint32_t v_ = 0x9e9f80u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dd6af CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9dd6b4u);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9dd6afu; recomp_jump(c, 0x9dd6b4u); return;
}
__attribute__((noinline)) void fn_009dd6b4(X86 *RECOMP_CTX c) {
    {   /* 009dd6b4 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dd6b5 RET */
}
__attribute__((noinline)) void fn_009dd6c0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb53d70u;  /* 009dd6c0 MOV ECX,0xb53d70 */
    {   /* 009dd6c5 CALL 0x954580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9dd6cau);
        recomp_call(c, 0x954580u);
    }
    c->eip = 0x9dd6c5u; recomp_jump(c, 0x9dd6cau); return;
}
__attribute__((noinline)) void fn_009dd6ca(X86 *RECOMP_CTX c) {
    {   /* 009dd6ca PUSH 0x9e9f90 */
        uint32_t v_ = 0x9e9f90u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dd6cf CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9dd6d4u);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9dd6cfu; recomp_jump(c, 0x9dd6d4u); return;
}
__attribute__((noinline)) void fn_009dd6d4(X86 *RECOMP_CTX c) {
    {   /* 009dd6d4 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dd6d5 RET */
}
__attribute__((noinline)) void fn_009dd6e0(X86 *RECOMP_CTX c) {
    {   /* 009dd6e0 PUSH 0x9e9fb0 */
        uint32_t v_ = 0x9e9fb0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dd6e5 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9dd6eau);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9dd6e5u; recomp_jump(c, 0x9dd6eau); return;
}
__attribute__((noinline)) void fn_009dd6ea(X86 *RECOMP_CTX c) {
    {   /* 009dd6ea POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dd6eb RET */
}
__attribute__((noinline)) void fn_009dd6f0(X86 *RECOMP_CTX c) {
    {   /* 009dd6f0 PUSH 0x9e9ff0 */
        uint32_t v_ = 0x9e9ff0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dd6f5 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9dd6fau);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9dd6f5u; recomp_jump(c, 0x9dd6fau); return;
}
__attribute__((noinline)) void fn_009dd6fa(X86 *RECOMP_CTX c) {
    {   /* 009dd6fa POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dd6fb RET */
}
__attribute__((noinline)) void fn_009dd700(X86 *RECOMP_CTX c) {
    {   /* 009dd700 PUSH 0x9ea030 */
        uint32_t v_ = 0x9ea030u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dd705 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9dd70au);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9dd705u; recomp_jump(c, 0x9dd70au); return;
}
__attribute__((noinline)) void fn_009dd70a(X86 *RECOMP_CTX c) {
    {   /* 009dd70a POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dd70b RET */
}
__attribute__((noinline)) void fn_009dd710(X86 *RECOMP_CTX c) {
    {   /* 009dd710 PUSH 0x9ea070 */
        uint32_t v_ = 0x9ea070u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dd715 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9dd71au);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9dd715u; recomp_jump(c, 0x9dd71au); return;
}
__attribute__((noinline)) void fn_009dd71a(X86 *RECOMP_CTX c) {
    {   /* 009dd71a POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dd71b RET */
}
__attribute__((noinline)) void fn_009dd720(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb53dd8u;  /* 009dd720 MOV ECX,0xb53dd8 */
    {   /* 009dd725 CALL 0x93f080 */
        c->r[4] -= 4; wr32(c->r[4], 0x9dd72au);
        recomp_call(c, 0x93f080u);
    }
    c->eip = 0x9dd725u; recomp_jump(c, 0x9dd72au); return;
}
__attribute__((noinline)) void fn_009dd72a(X86 *RECOMP_CTX c) {
    {   /* 009dd72a PUSH 0x9e9fa0 */
        uint32_t v_ = 0x9e9fa0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dd72f CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9dd734u);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9dd72fu; recomp_jump(c, 0x9dd734u); return;
}
__attribute__((noinline)) void fn_009dd734(X86 *RECOMP_CTX c) {
    {   /* 009dd734 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dd735 RET */
}
__attribute__((noinline)) void fn_009dd740(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb53df4u;  /* 009dd740 MOV ECX,0xb53df4 */
    {   /* 009dd745 CALL 0x943620 */
        c->r[4] -= 4; wr32(c->r[4], 0x9dd74au);
        recomp_call(c, 0x943620u);
    }
    c->eip = 0x9dd745u; recomp_jump(c, 0x9dd74au); return;
}
__attribute__((noinline)) void fn_009dd74a(X86 *RECOMP_CTX c) {
    {   /* 009dd74a PUSH 0x9ea0b0 */
        uint32_t v_ = 0x9ea0b0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dd74f CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9dd754u);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9dd74fu; recomp_jump(c, 0x9dd754u); return;
}
__attribute__((noinline)) void fn_009dd754(X86 *RECOMP_CTX c) {
    {   /* 009dd754 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dd755 RET */
}
__attribute__((noinline)) void fn_009dd760(X86 *RECOMP_CTX c) {
    wr32(0xb53e00u, (uint32_t)(0x40c00000u));  /* 009dd760 MOV dword ptr [0xb53e00],0x40c00000 */
    wr32(0xb53e04u, (uint32_t)(0xc1200000u));  /* 009dd76a MOV dword ptr [0xb53e04],0xc1200000 */
    wr32(0xb53e08u, (uint32_t)(0x41800000u));  /* 009dd774 MOV dword ptr [0xb53e08],0x41800000 */
    wr32(0xb53e0cu, (uint32_t)(0xc1000000u));  /* 009dd77e MOV dword ptr [0xb53e0c],0xc1000000 */
    wr32(0xb53e10u, (uint32_t)(0x40000000u));  /* 009dd788 MOV dword ptr [0xb53e10],0x40000000 */
    wr32(0xb53e14u, (uint32_t)(0xc1900000u));  /* 009dd792 MOV dword ptr [0xb53e14],0xc1900000 */
    wr32(0xb53e18u, (uint32_t)(0xc1600000u));  /* 009dd79c MOV dword ptr [0xb53e18],0xc1600000 */
    wr32(0xb53e1cu, (uint32_t)(0x0u));  /* 009dd7a6 MOV dword ptr [0xb53e1c],0x0 */
    wr32(0xb53e20u, (uint32_t)(0xc0800000u));  /* 009dd7b0 MOV dword ptr [0xb53e20],0xc0800000 */
    wr32(0xb53e24u, (uint32_t)(0x41200000u));  /* 009dd7ba MOV dword ptr [0xb53e24],0x41200000 */
    wr32(0xb53e28u, (uint32_t)(0xc0c00000u));  /* 009dd7c4 MOV dword ptr [0xb53e28],0xc0c00000 */
    wr32(0xb53e2cu, (uint32_t)(0x41000000u));  /* 009dd7ce MOV dword ptr [0xb53e2c],0x41000000 */
    wr32(0xb53e30u, (uint32_t)(0x40800000u));  /* 009dd7d8 MOV dword ptr [0xb53e30],0x40800000 */
    wr32(0xb53e34u, (uint32_t)(0xc0000000u));  /* 009dd7e2 MOV dword ptr [0xb53e34],0xc0000000 */
    wr32(0xb53e38u, (uint32_t)(0x41600000u));  /* 009dd7ec MOV dword ptr [0xb53e38],0x41600000 */
    wr32(0xb53e3cu, (uint32_t)(0xc1400000u));  /* 009dd7f6 MOV dword ptr [0xb53e3c],0xc1400000 */
    wr32(0xb53e40u, (uint32_t)(0x41600000u));  /* 009dd800 MOV dword ptr [0xb53e40],0x41600000 */
    wr32(0xb53e44u, (uint32_t)(0xc1800000u));  /* 009dd80a MOV dword ptr [0xb53e44],0xc1800000 */
    wr32(0xb53e48u, (uint32_t)(0x40800000u));  /* 009dd814 MOV dword ptr [0xb53e48],0x40800000 */
    wr32(0xb53e4cu, (uint32_t)(0xc1900000u));  /* 009dd81e MOV dword ptr [0xb53e4c],0xc1900000 */
    wr32(0xb53e50u, (uint32_t)(0x41500000u));  /* 009dd828 MOV dword ptr [0xb53e50],0x41500000 */
    wr32(0xb53e54u, (uint32_t)(0x41100000u));  /* 009dd832 MOV dword ptr [0xb53e54],0x41100000 */
    wr32(0xb53e58u, (uint32_t)(0x41880000u));  /* 009dd83c MOV dword ptr [0xb53e58],0x41880000 */
    wr32(0xb53e5cu, (uint32_t)(0xc1100000u));  /* 009dd846 MOV dword ptr [0xb53e5c],0xc1100000 */
    wr32(0xb53e60u, (uint32_t)(0x40400000u));  /* 009dd850 MOV dword ptr [0xb53e60],0x40400000 */
    wr32(0xb53e64u, (uint32_t)(0xc0e00000u));  /* 009dd85a MOV dword ptr [0xb53e64],0xc0e00000 */
    wr32(0xb53e68u, (uint32_t)(0xc1700000u));  /* 009dd864 MOV dword ptr [0xb53e68],0xc1700000 */
    wr32(0xb53e6cu, (uint32_t)(0x40e00000u));  /* 009dd86e MOV dword ptr [0xb53e6c],0x40e00000 */
    wr32(0xb53e70u, (uint32_t)(0xc0a00000u));  /* 009dd878 MOV dword ptr [0xb53e70],0xc0a00000 */
    wr32(0xb53e74u, (uint32_t)(0x41700000u));  /* 009dd882 MOV dword ptr [0xb53e74],0x41700000 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dd88c RET */
}
__attribute__((noinline)) void fn_009dd890(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0xa60848u));  /* 009dd890 FLD double ptr [0xa60848] */
    fset(c, 0, fx87(c, ST(c, 0) + ST(c, 0)));  /* 009dd896 FADD ST0,ST0 */
    fpush(c, 0.69314718055994530942);  /* 009dd898 FLDLN2 */
    fxch(c, 1);  /* 009dd89a FXCH ST0,ST1 */
    {   /* 009dd89c FYL2X */
        fset(c, 1, fx87_exact(c, ST(c, 1) * log2(ST(c, 0))));
        fdrop(c);
    }
    {   /* 009dd89e FMUL double ptr [0xa60810] */
        double v_ = rdf64(0xa60810u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 009dd8a4 FSTP double ptr [0xb54118] */
        wrf64(0xb54118u, ST(c, 0));
        fdrop(c);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dd8aa RET */
}
__attribute__((noinline)) void fn_009dd8ab(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb54298u;  /* 009dd8ab MOV ECX,0xb54298 */
    {   /* 009dd8b0 CALL 0x95f4be */
        c->r[4] -= 4; wr32(c->r[4], 0x9dd8b5u);
        recomp_call(c, 0x95f4beu);
    }
    c->eip = 0x9dd8b0u; recomp_jump(c, 0x9dd8b5u); return;
}
__attribute__((noinline)) void fn_009dd8b5(X86 *RECOMP_CTX c) {
    {   /* 009dd8b5 PUSH 0x9ea0ea */
        uint32_t v_ = 0x9ea0eau;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dd8ba CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9dd8bfu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9dd8bau; recomp_jump(c, 0x9dd8bfu); return;
}
__attribute__((noinline)) void fn_009dd8bf(X86 *RECOMP_CTX c) {
    {   /* 009dd8bf POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dd8c0 RET */
}
__attribute__((noinline)) void fn_009dd8c1(X86 *RECOMP_CTX c) {
    {   /* 009dd8c1 PUSH 0x9ea0f4 */
        uint32_t v_ = 0x9ea0f4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dd8c6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9dd8cbu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9dd8c6u; recomp_jump(c, 0x9dd8cbu); return;
}
__attribute__((noinline)) void fn_009dd8cb(X86 *RECOMP_CTX c) {
    {   /* 009dd8cb POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dd8cc RET */
}
__attribute__((noinline)) void fn_009dd8cd(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb54364u;  /* 009dd8cd MOV ECX,0xb54364 */
    {   /* 009dd8d2 CALL 0x95f4be */
        c->r[4] -= 4; wr32(c->r[4], 0x9dd8d7u);
        recomp_call(c, 0x95f4beu);
    }
    c->eip = 0x9dd8d2u; recomp_jump(c, 0x9dd8d7u); return;
}
__attribute__((noinline)) void fn_009dd8d7(X86 *RECOMP_CTX c) {
    {   /* 009dd8d7 PUSH 0x9ea0fe */
        uint32_t v_ = 0x9ea0feu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dd8dc CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9dd8e1u);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9dd8dcu; recomp_jump(c, 0x9dd8e1u); return;
}
__attribute__((noinline)) void fn_009dd8e1(X86 *RECOMP_CTX c) {
    {   /* 009dd8e1 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dd8e2 RET */
}
__attribute__((noinline)) void fn_009dd8e3(X86 *RECOMP_CTX c) {
    {   /* 009dd8e3 CALL 0x966ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9dd8e8u);
        recomp_call(c, 0x966ea0u);
    }
    c->eip = 0x9dd8e3u; recomp_jump(c, 0x9dd8e8u); return;
}
__attribute__((noinline)) void fn_009dd8e8(X86 *RECOMP_CTX c) {
    {   /* 009dd8e8 ADD EAX,0x40 */
        uint32_t a_ = c->r[0], b_ = 0x40u;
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
    {   /* 009dd8eb PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb54308u;  /* 009dd8ec MOV ECX,0xb54308 */
    {   /* 009dd8f1 CALL 0x95e650 */
        c->r[4] -= 4; wr32(c->r[4], 0x9dd8f6u);
        recomp_call(c, 0x95e650u);
    }
    c->eip = 0x9dd8f1u; recomp_jump(c, 0x9dd8f6u); return;
}
__attribute__((noinline)) void fn_009dd8f6(X86 *RECOMP_CTX c) {
    {   /* 009dd8f6 PUSH 0x9ea124 */
        uint32_t v_ = 0x9ea124u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dd8fb CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9dd900u);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9dd8fbu; recomp_jump(c, 0x9dd900u); return;
}
__attribute__((noinline)) void fn_009dd900(X86 *RECOMP_CTX c) {
    {   /* 009dd900 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dd901 RET */
}
__attribute__((noinline)) void fn_009dd902(X86 *RECOMP_CTX c) {
    {   /* 009dd902 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dd904 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dd906 PUSH 0xb54308 */
        uint32_t v_ = 0xb54308u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb54368u;  /* 009dd90b MOV ECX,0xb54368 */
    {   /* 009dd910 CALL 0x95eb50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9dd915u);
        recomp_call(c, 0x95eb50u);
    }
    c->eip = 0x9dd910u; recomp_jump(c, 0x9dd915u); return;
}
__attribute__((noinline)) void fn_009dd915(X86 *RECOMP_CTX c) {
    {   /* 009dd915 PUSH 0x9ea108 */
        uint32_t v_ = 0x9ea108u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dd91a CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9dd91fu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9dd91au; recomp_jump(c, 0x9dd91fu); return;
}
__attribute__((noinline)) void fn_009dd91f(X86 *RECOMP_CTX c) {
    {   /* 009dd91f POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dd920 RET */
}
__attribute__((noinline)) void fn_009dd921(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb54365u;  /* 009dd921 MOV ECX,0xb54365 */
    c->eip = 0x9dd926u; recomp_jump(c, 0x95fb74u); return;  /* 009dd926 JMP 0x95fb74 */
}
__attribute__((noinline)) void fn_009dd92b(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb543e8u;  /* 009dd92b MOV ECX,0xb543e8 */
    {   /* 009dd930 CALL 0x95f4be */
        c->r[4] -= 4; wr32(c->r[4], 0x9dd935u);
        recomp_call(c, 0x95f4beu);
    }
    c->eip = 0x9dd930u; recomp_jump(c, 0x9dd935u); return;
}
__attribute__((noinline)) void fn_009dd935(X86 *RECOMP_CTX c) {
    {   /* 009dd935 PUSH 0x9ea12e */
        uint32_t v_ = 0x9ea12eu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dd93a CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9dd93fu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9dd93au; recomp_jump(c, 0x9dd93fu); return;
}
__attribute__((noinline)) void fn_009dd93f(X86 *RECOMP_CTX c) {
    {   /* 009dd93f POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dd940 RET */
}
__attribute__((noinline)) void fn_009dd941(X86 *RECOMP_CTX c) {
    {   /* 009dd941 PUSH 0x9ea138 */
        uint32_t v_ = 0x9ea138u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009dd946 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9dd94bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9dd946u; recomp_jump(c, 0x9dd94bu); return;
}
__attribute__((noinline)) void fn_009dd94b(X86 *RECOMP_CTX c) {
    {   /* 009dd94b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009dd94c RET */
}
bool unit_009d8f55(X86* c, uint32_t va) {
    switch (va) {
    case 0x9d8f55: fn_009d8f55(c); return true;
    case 0x9d8f60: fn_009d8f60(c); return true;
    case 0x9d8f65: fn_009d8f65(c); return true;
    case 0x9d8f70: fn_009d8f70(c); return true;
    case 0x9d8f75: fn_009d8f75(c); return true;
    case 0x9d8f80: fn_009d8f80(c); return true;
    case 0x9d8f85: fn_009d8f85(c); return true;
    case 0x9d8f90: fn_009d8f90(c); return true;
    case 0x9d8f95: fn_009d8f95(c); return true;
    case 0x9d8fa0: fn_009d8fa0(c); return true;
    case 0x9d8fa5: fn_009d8fa5(c); return true;
    case 0x9d8fb0: fn_009d8fb0(c); return true;
    case 0x9d8fb5: fn_009d8fb5(c); return true;
    case 0x9d8fc0: fn_009d8fc0(c); return true;
    case 0x9d8fc5: fn_009d8fc5(c); return true;
    case 0x9d8fd0: fn_009d8fd0(c); return true;
    case 0x9d8fd5: fn_009d8fd5(c); return true;
    case 0x9d8fe0: fn_009d8fe0(c); return true;
    case 0x9d8fe5: fn_009d8fe5(c); return true;
    case 0x9d8ff0: fn_009d8ff0(c); return true;
    case 0x9d8ff5: fn_009d8ff5(c); return true;
    case 0x9d9000: fn_009d9000(c); return true;
    case 0x9d9005: fn_009d9005(c); return true;
    case 0x9d9010: fn_009d9010(c); return true;
    case 0x9d9015: fn_009d9015(c); return true;
    case 0x9d9020: fn_009d9020(c); return true;
    case 0x9d9025: fn_009d9025(c); return true;
    case 0x9d9030: fn_009d9030(c); return true;
    case 0x9d9035: fn_009d9035(c); return true;
    case 0x9d9040: fn_009d9040(c); return true;
    case 0x9d9050: fn_009d9050(c); return true;
    case 0x9d9064: fn_009d9064(c); return true;
    case 0x9d9070: fn_009d9070(c); return true;
    case 0x9d9084: fn_009d9084(c); return true;
    case 0x9d9090: fn_009d9090(c); return true;
    case 0x9d90a4: fn_009d90a4(c); return true;
    case 0x9d90b0: fn_009d90b0(c); return true;
    case 0x9d90c4: fn_009d90c4(c); return true;
    case 0x9d90d0: fn_009d90d0(c); return true;
    case 0x9d90e4: fn_009d90e4(c); return true;
    case 0x9d90f0: fn_009d90f0(c); return true;
    case 0x9d9104: fn_009d9104(c); return true;
    case 0x9d9110: fn_009d9110(c); return true;
    case 0x9d9124: fn_009d9124(c); return true;
    case 0x9d9130: fn_009d9130(c); return true;
    case 0x9d9144: fn_009d9144(c); return true;
    case 0x9d9150: fn_009d9150(c); return true;
    case 0x9d9164: fn_009d9164(c); return true;
    case 0x9d9170: fn_009d9170(c); return true;
    case 0x9d9184: fn_009d9184(c); return true;
    case 0x9d9190: fn_009d9190(c); return true;
    case 0x9d91a4: fn_009d91a4(c); return true;
    case 0x9d91b0: fn_009d91b0(c); return true;
    case 0x9d91ba: fn_009d91ba(c); return true;
    case 0x9d91c0: fn_009d91c0(c); return true;
    case 0x9d91d4: fn_009d91d4(c); return true;
    case 0x9d91e0: fn_009d91e0(c); return true;
    case 0x9d91f4: fn_009d91f4(c); return true;
    case 0x9d9200: fn_009d9200(c); return true;
    case 0x9d9214: fn_009d9214(c); return true;
    case 0x9d9220: fn_009d9220(c); return true;
    case 0x9d9234: fn_009d9234(c); return true;
    case 0x9d9240: fn_009d9240(c); return true;
    case 0x9d9254: fn_009d9254(c); return true;
    case 0x9d9260: fn_009d9260(c); return true;
    case 0x9d9274: fn_009d9274(c); return true;
    case 0x9d9280: fn_009d9280(c); return true;
    case 0x9d9294: fn_009d9294(c); return true;
    case 0x9d92a0: fn_009d92a0(c); return true;
    case 0x9d92aa: fn_009d92aa(c); return true;
    case 0x9d92b0: fn_009d92b0(c); return true;
    case 0x9d92c4: fn_009d92c4(c); return true;
    case 0x9d92d0: fn_009d92d0(c); return true;
    case 0x9d92da: fn_009d92da(c); return true;
    case 0x9d92e0: fn_009d92e0(c); return true;
    case 0x9d92f4: fn_009d92f4(c); return true;
    case 0x9d9300: fn_009d9300(c); return true;
    case 0x9d9314: fn_009d9314(c); return true;
    case 0x9d9320: fn_009d9320(c); return true;
    case 0x9d9334: fn_009d9334(c); return true;
    case 0x9d9340: fn_009d9340(c); return true;
    case 0x9d9350: fn_009d9350(c); return true;
    case 0x9d9377: fn_009d9377(c); return true;
    case 0x9d9380: fn_009d9380(c); return true;
    case 0x9d93d1: fn_009d93d1(c); return true;
    case 0x9d93e0: fn_009d93e0(c); return true;
    case 0x9d9407: fn_009d9407(c); return true;
    case 0x9d9410: fn_009d9410(c); return true;
    case 0x9d9437: fn_009d9437(c); return true;
    case 0x9d9440: fn_009d9440(c); return true;
    case 0x9d9445: fn_009d9445(c); return true;
    case 0x9d9460: fn_009d9460(c); return true;
    case 0x9d9484: fn_009d9484(c); return true;
    case 0x9d9490: fn_009d9490(c); return true;
    case 0x9d94b7: fn_009d94b7(c); return true;
    case 0x9d94c0: fn_009d94c0(c); return true;
    case 0x9d94e4: fn_009d94e4(c); return true;
    case 0x9d94f0: fn_009d94f0(c); return true;
    case 0x9d951a: fn_009d951a(c); return true;
    case 0x9d9520: fn_009d9520(c); return true;
    case 0x9d9547: fn_009d9547(c); return true;
    case 0x9d9550: fn_009d9550(c); return true;
    case 0x9d9574: fn_009d9574(c); return true;
    case 0x9d9580: fn_009d9580(c); return true;
    case 0x9d95a4: fn_009d95a4(c); return true;
    case 0x9d95b0: fn_009d95b0(c); return true;
    case 0x9d95f8: fn_009d95f8(c); return true;
    case 0x9d9600: fn_009d9600(c); return true;
    case 0x9d9651: fn_009d9651(c); return true;
    case 0x9d9660: fn_009d9660(c); return true;
    case 0x9d96ab: fn_009d96ab(c); return true;
    case 0x9d96b0: fn_009d96b0(c); return true;
    case 0x9d96f8: fn_009d96f8(c); return true;
    case 0x9d9700: fn_009d9700(c); return true;
    case 0x9d974b: fn_009d974b(c); return true;
    case 0x9d9750: fn_009d9750(c); return true;
    case 0x9d9798: fn_009d9798(c); return true;
    case 0x9d97a0: fn_009d97a0(c); return true;
    case 0x9d97e8: fn_009d97e8(c); return true;
    case 0x9d97f0: fn_009d97f0(c); return true;
    case 0x9d9838: fn_009d9838(c); return true;
    case 0x9d9840: fn_009d9840(c); return true;
    case 0x9d9891: fn_009d9891(c); return true;
    case 0x9d98a0: fn_009d98a0(c); return true;
    case 0x9d98e8: fn_009d98e8(c); return true;
    case 0x9d98f0: fn_009d98f0(c); return true;
    case 0x9d9908: fn_009d9908(c); return true;
    case 0x9d9950: fn_009d9950(c); return true;
    case 0x9d99a1: fn_009d99a1(c); return true;
    case 0x9d99b0: fn_009d99b0(c); return true;
    case 0x9d99c4: fn_009d99c4(c); return true;
    case 0x9d99d0: fn_009d99d0(c); return true;
    case 0x9d9a18: fn_009d9a18(c); return true;
    case 0x9d9a20: fn_009d9a20(c); return true;
    case 0x9d9a6b: fn_009d9a6b(c); return true;
    case 0x9d9a70: fn_009d9a70(c); return true;
    case 0x9d9ab8: fn_009d9ab8(c); return true;
    case 0x9d9ac0: fn_009d9ac0(c); return true;
    case 0x9d9acb: fn_009d9acb(c); return true;
    case 0x9d9ad5: fn_009d9ad5(c); return true;
    case 0x9d9ae0: fn_009d9ae0(c); return true;
    case 0x9d9b28: fn_009d9b28(c); return true;
    case 0x9d9b30: fn_009d9b30(c); return true;
    case 0x9d9b78: fn_009d9b78(c); return true;
    case 0x9d9b80: fn_009d9b80(c); return true;
    case 0x9d9b94: fn_009d9b94(c); return true;
    case 0x9d9ba0: fn_009d9ba0(c); return true;
    case 0x9d9be8: fn_009d9be8(c); return true;
    case 0x9d9bf0: fn_009d9bf0(c); return true;
    case 0x9d9c38: fn_009d9c38(c); return true;
    case 0x9d9c40: fn_009d9c40(c); return true;
    case 0x9d9c8b: fn_009d9c8b(c); return true;
    case 0x9d9c90: fn_009d9c90(c); return true;
    case 0x9d9ca6: fn_009d9ca6(c); return true;
    case 0x9d9cb0: fn_009d9cb0(c); return true;
    case 0x9d9cc9: fn_009d9cc9(c); return true;
    case 0x9d9ce0: fn_009d9ce0(c); return true;
    case 0x9d9cf9: fn_009d9cf9(c); return true;
    case 0x9d9d10: fn_009d9d10(c); return true;
    case 0x9d9d23: fn_009d9d23(c); return true;
    case 0x9d9d30: fn_009d9d30(c); return true;
    case 0x9d9d49: fn_009d9d49(c); return true;
    case 0x9d9d60: fn_009d9d60(c); return true;
    case 0x9d9d70: fn_009d9d70(c); return true;
    case 0x9d9d80: fn_009d9d80(c); return true;
    case 0x9d9d96: fn_009d9d96(c); return true;
    case 0x9d9da0: fn_009d9da0(c); return true;
    case 0x9d9dc0: fn_009d9dc0(c); return true;
    case 0x9d9dea: fn_009d9dea(c); return true;
    case 0x9d9df0: fn_009d9df0(c); return true;
    case 0x9d9e17: fn_009d9e17(c); return true;
    case 0x9d9e20: fn_009d9e20(c); return true;
    case 0x9d9e4a: fn_009d9e4a(c); return true;
    case 0x9d9e50: fn_009d9e50(c); return true;
    case 0x9d9e77: fn_009d9e77(c); return true;
    case 0x9d9e80: fn_009d9e80(c); return true;
    case 0x9d9e85: fn_009d9e85(c); return true;
    case 0x9d9e90: fn_009d9e90(c); return true;
    case 0x9d9e95: fn_009d9e95(c); return true;
    case 0x9d9ea0: fn_009d9ea0(c); return true;
    case 0x9d9ea5: fn_009d9ea5(c); return true;
    case 0x9d9eb0: fn_009d9eb0(c); return true;
    case 0x9d9eb5: fn_009d9eb5(c); return true;
    case 0x9d9ec0: fn_009d9ec0(c); return true;
    case 0x9d9ec5: fn_009d9ec5(c); return true;
    case 0x9d9ed0: fn_009d9ed0(c); return true;
    case 0x9d9ed5: fn_009d9ed5(c); return true;
    case 0x9d9ee0: fn_009d9ee0(c); return true;
    case 0x9d9ee5: fn_009d9ee5(c); return true;
    case 0x9d9ef0: fn_009d9ef0(c); return true;
    case 0x9d9ef5: fn_009d9ef5(c); return true;
    case 0x9d9f00: fn_009d9f00(c); return true;
    case 0x9d9f05: fn_009d9f05(c); return true;
    case 0x9d9f10: fn_009d9f10(c); return true;
    case 0x9d9f15: fn_009d9f15(c); return true;
    case 0x9d9f20: fn_009d9f20(c); return true;
    case 0x9d9f25: fn_009d9f25(c); return true;
    case 0x9d9f30: fn_009d9f30(c); return true;
    case 0x9d9f35: fn_009d9f35(c); return true;
    case 0x9d9f40: fn_009d9f40(c); return true;
    case 0x9d9f45: fn_009d9f45(c); return true;
    case 0x9d9f50: fn_009d9f50(c); return true;
    case 0x9d9f55: fn_009d9f55(c); return true;
    case 0x9d9f60: fn_009d9f60(c); return true;
    case 0x9d9f65: fn_009d9f65(c); return true;
    case 0x9d9f70: fn_009d9f70(c); return true;
    case 0x9d9f75: fn_009d9f75(c); return true;
    case 0x9d9f80: fn_009d9f80(c); return true;
    case 0x9d9f85: fn_009d9f85(c); return true;
    case 0x9d9f90: fn_009d9f90(c); return true;
    case 0x9d9f95: fn_009d9f95(c); return true;
    case 0x9d9fa0: fn_009d9fa0(c); return true;
    case 0x9d9fa5: fn_009d9fa5(c); return true;
    case 0x9d9fb0: fn_009d9fb0(c); return true;
    case 0x9d9fb5: fn_009d9fb5(c); return true;
    case 0x9d9fc0: fn_009d9fc0(c); return true;
    case 0x9d9fc5: fn_009d9fc5(c); return true;
    case 0x9d9fd0: fn_009d9fd0(c); return true;
    case 0x9d9fe0: fn_009d9fe0(c); return true;
    case 0x9d9ff0: fn_009d9ff0(c); return true;
    case 0x9da004: fn_009da004(c); return true;
    case 0x9da010: fn_009da010(c); return true;
    case 0x9da015: fn_009da015(c); return true;
    case 0x9da020: fn_009da020(c); return true;
    case 0x9da025: fn_009da025(c); return true;
    case 0x9da030: fn_009da030(c); return true;
    case 0x9da035: fn_009da035(c); return true;
    case 0x9da040: fn_009da040(c); return true;
    case 0x9da045: fn_009da045(c); return true;
    case 0x9da050: fn_009da050(c); return true;
    case 0x9da055: fn_009da055(c); return true;
    case 0x9da060: fn_009da060(c); return true;
    case 0x9da065: fn_009da065(c); return true;
    case 0x9da070: fn_009da070(c); return true;
    case 0x9da075: fn_009da075(c); return true;
    case 0x9da080: fn_009da080(c); return true;
    case 0x9da085: fn_009da085(c); return true;
    case 0x9da090: fn_009da090(c); return true;
    case 0x9da095: fn_009da095(c); return true;
    case 0x9da0a0: fn_009da0a0(c); return true;
    case 0x9da0a5: fn_009da0a5(c); return true;
    case 0x9da0b0: fn_009da0b0(c); return true;
    case 0x9da0b5: fn_009da0b5(c); return true;
    case 0x9da0c0: fn_009da0c0(c); return true;
    case 0x9da0c5: fn_009da0c5(c); return true;
    case 0x9da0d0: fn_009da0d0(c); return true;
    case 0x9da0d5: fn_009da0d5(c); return true;
    case 0x9da0e0: fn_009da0e0(c); return true;
    case 0x9da0e5: fn_009da0e5(c); return true;
    case 0x9da0f0: fn_009da0f0(c); return true;
    case 0x9da0f5: fn_009da0f5(c); return true;
    case 0x9da100: fn_009da100(c); return true;
    case 0x9da105: fn_009da105(c); return true;
    case 0x9da110: fn_009da110(c); return true;
    case 0x9da115: fn_009da115(c); return true;
    case 0x9da120: fn_009da120(c); return true;
    case 0x9da125: fn_009da125(c); return true;
    case 0x9da130: fn_009da130(c); return true;
    case 0x9da135: fn_009da135(c); return true;
    case 0x9da140: fn_009da140(c); return true;
    case 0x9da145: fn_009da145(c); return true;
    case 0x9da150: fn_009da150(c); return true;
    case 0x9da155: fn_009da155(c); return true;
    case 0x9da160: fn_009da160(c); return true;
    case 0x9da170: fn_009da170(c); return true;
    case 0x9da180: fn_009da180(c); return true;
    case 0x9da194: fn_009da194(c); return true;
    case 0x9da1a0: fn_009da1a0(c); return true;
    case 0x9da1a5: fn_009da1a5(c); return true;
    case 0x9da1b0: fn_009da1b0(c); return true;
    case 0x9da1b5: fn_009da1b5(c); return true;
    case 0x9da1c0: fn_009da1c0(c); return true;
    case 0x9da1c5: fn_009da1c5(c); return true;
    case 0x9da1d0: fn_009da1d0(c); return true;
    case 0x9da1d5: fn_009da1d5(c); return true;
    case 0x9da1e0: fn_009da1e0(c); return true;
    case 0x9da1e5: fn_009da1e5(c); return true;
    case 0x9da1f0: fn_009da1f0(c); return true;
    case 0x9da1f5: fn_009da1f5(c); return true;
    case 0x9da200: fn_009da200(c); return true;
    case 0x9da205: fn_009da205(c); return true;
    case 0x9da210: fn_009da210(c); return true;
    case 0x9da215: fn_009da215(c); return true;
    case 0x9da220: fn_009da220(c); return true;
    case 0x9da225: fn_009da225(c); return true;
    case 0x9da230: fn_009da230(c); return true;
    case 0x9da235: fn_009da235(c); return true;
    case 0x9da240: fn_009da240(c); return true;
    case 0x9da245: fn_009da245(c); return true;
    case 0x9da250: fn_009da250(c); return true;
    case 0x9da255: fn_009da255(c); return true;
    case 0x9da260: fn_009da260(c); return true;
    case 0x9da265: fn_009da265(c); return true;
    case 0x9da270: fn_009da270(c); return true;
    case 0x9da275: fn_009da275(c); return true;
    case 0x9da280: fn_009da280(c); return true;
    case 0x9da285: fn_009da285(c); return true;
    case 0x9da290: fn_009da290(c); return true;
    case 0x9da295: fn_009da295(c); return true;
    case 0x9da2a0: fn_009da2a0(c); return true;
    case 0x9da2a5: fn_009da2a5(c); return true;
    case 0x9da2b0: fn_009da2b0(c); return true;
    case 0x9da2b5: fn_009da2b5(c); return true;
    case 0x9da2c0: fn_009da2c0(c); return true;
    case 0x9da2c5: fn_009da2c5(c); return true;
    case 0x9da2d0: fn_009da2d0(c); return true;
    case 0x9da2d5: fn_009da2d5(c); return true;
    case 0x9da2e0: fn_009da2e0(c); return true;
    case 0x9da2e5: fn_009da2e5(c); return true;
    case 0x9da2f0: fn_009da2f0(c); return true;
    case 0x9da300: fn_009da300(c); return true;
    case 0x9da310: fn_009da310(c); return true;
    case 0x9da324: fn_009da324(c); return true;
    case 0x9da330: fn_009da330(c); return true;
    case 0x9da335: fn_009da335(c); return true;
    case 0x9da340: fn_009da340(c); return true;
    case 0x9da345: fn_009da345(c); return true;
    case 0x9da350: fn_009da350(c); return true;
    case 0x9da355: fn_009da355(c); return true;
    case 0x9da360: fn_009da360(c); return true;
    case 0x9da365: fn_009da365(c); return true;
    case 0x9da370: fn_009da370(c); return true;
    case 0x9da375: fn_009da375(c); return true;
    case 0x9da380: fn_009da380(c); return true;
    case 0x9da385: fn_009da385(c); return true;
    case 0x9da390: fn_009da390(c); return true;
    case 0x9da395: fn_009da395(c); return true;
    case 0x9da3a0: fn_009da3a0(c); return true;
    case 0x9da3a5: fn_009da3a5(c); return true;
    case 0x9da3b0: fn_009da3b0(c); return true;
    case 0x9da3b5: fn_009da3b5(c); return true;
    case 0x9da3c0: fn_009da3c0(c); return true;
    case 0x9da3c5: fn_009da3c5(c); return true;
    case 0x9da3d0: fn_009da3d0(c); return true;
    case 0x9da3d5: fn_009da3d5(c); return true;
    case 0x9da3e0: fn_009da3e0(c); return true;
    case 0x9da3e5: fn_009da3e5(c); return true;
    case 0x9da3f0: fn_009da3f0(c); return true;
    case 0x9da3f5: fn_009da3f5(c); return true;
    case 0x9da400: fn_009da400(c); return true;
    case 0x9da405: fn_009da405(c); return true;
    case 0x9da410: fn_009da410(c); return true;
    case 0x9da415: fn_009da415(c); return true;
    case 0x9da420: fn_009da420(c); return true;
    case 0x9da425: fn_009da425(c); return true;
    case 0x9da430: fn_009da430(c); return true;
    case 0x9da435: fn_009da435(c); return true;
    case 0x9da440: fn_009da440(c); return true;
    case 0x9da445: fn_009da445(c); return true;
    case 0x9da450: fn_009da450(c); return true;
    case 0x9da455: fn_009da455(c); return true;
    case 0x9da460: fn_009da460(c); return true;
    case 0x9da465: fn_009da465(c); return true;
    case 0x9da470: fn_009da470(c); return true;
    case 0x9da475: fn_009da475(c); return true;
    case 0x9da480: fn_009da480(c); return true;
    case 0x9da490: fn_009da490(c); return true;
    case 0x9da4a0: fn_009da4a0(c); return true;
    case 0x9da4b4: fn_009da4b4(c); return true;
    case 0x9da4c0: fn_009da4c0(c); return true;
    case 0x9da4c5: fn_009da4c5(c); return true;
    case 0x9da4d0: fn_009da4d0(c); return true;
    case 0x9da4d5: fn_009da4d5(c); return true;
    case 0x9da4e0: fn_009da4e0(c); return true;
    case 0x9da4e5: fn_009da4e5(c); return true;
    case 0x9da4f0: fn_009da4f0(c); return true;
    case 0x9da4f5: fn_009da4f5(c); return true;
    case 0x9da500: fn_009da500(c); return true;
    case 0x9da505: fn_009da505(c); return true;
    case 0x9da510: fn_009da510(c); return true;
    case 0x9da515: fn_009da515(c); return true;
    case 0x9da520: fn_009da520(c); return true;
    case 0x9da525: fn_009da525(c); return true;
    case 0x9da530: fn_009da530(c); return true;
    case 0x9da535: fn_009da535(c); return true;
    case 0x9da540: fn_009da540(c); return true;
    case 0x9da545: fn_009da545(c); return true;
    case 0x9da550: fn_009da550(c); return true;
    case 0x9da555: fn_009da555(c); return true;
    case 0x9da560: fn_009da560(c); return true;
    case 0x9da565: fn_009da565(c); return true;
    case 0x9da570: fn_009da570(c); return true;
    case 0x9da575: fn_009da575(c); return true;
    case 0x9da580: fn_009da580(c); return true;
    case 0x9da585: fn_009da585(c); return true;
    case 0x9da590: fn_009da590(c); return true;
    case 0x9da595: fn_009da595(c); return true;
    case 0x9da5a0: fn_009da5a0(c); return true;
    case 0x9da5a5: fn_009da5a5(c); return true;
    case 0x9da5b0: fn_009da5b0(c); return true;
    case 0x9da5b5: fn_009da5b5(c); return true;
    case 0x9da5c0: fn_009da5c0(c); return true;
    case 0x9da5c5: fn_009da5c5(c); return true;
    case 0x9da5d0: fn_009da5d0(c); return true;
    case 0x9da5d5: fn_009da5d5(c); return true;
    case 0x9da5e0: fn_009da5e0(c); return true;
    case 0x9da5e5: fn_009da5e5(c); return true;
    case 0x9da5f0: fn_009da5f0(c); return true;
    case 0x9da5f5: fn_009da5f5(c); return true;
    case 0x9da600: fn_009da600(c); return true;
    case 0x9da605: fn_009da605(c); return true;
    case 0x9da610: fn_009da610(c); return true;
    case 0x9da620: fn_009da620(c); return true;
    case 0x9da630: fn_009da630(c); return true;
    case 0x9da681: fn_009da681(c); return true;
    case 0x9da690: fn_009da690(c); return true;
    case 0x9da6a8: fn_009da6a8(c); return true;
    case 0x9da6f0: fn_009da6f0(c); return true;
    case 0x9da704: fn_009da704(c); return true;
    case 0x9da710: fn_009da710(c); return true;
    case 0x9da724: fn_009da724(c); return true;
    case 0x9da730: fn_009da730(c); return true;
    case 0x9da757: fn_009da757(c); return true;
    case 0x9da760: fn_009da760(c); return true;
    case 0x9da784: fn_009da784(c); return true;
    case 0x9da790: fn_009da790(c); return true;
    case 0x9da7b4: fn_009da7b4(c); return true;
    case 0x9da7c0: fn_009da7c0(c); return true;
    case 0x9da7e4: fn_009da7e4(c); return true;
    case 0x9da7f0: fn_009da7f0(c); return true;
    case 0x9da814: fn_009da814(c); return true;
    case 0x9da820: fn_009da820(c); return true;
    case 0x9da847: fn_009da847(c); return true;
    case 0x9da850: fn_009da850(c); return true;
    case 0x9da874: fn_009da874(c); return true;
    case 0x9da880: fn_009da880(c); return true;
    case 0x9da8a7: fn_009da8a7(c); return true;
    case 0x9da8b0: fn_009da8b0(c); return true;
    case 0x9da8d4: fn_009da8d4(c); return true;
    case 0x9da8e0: fn_009da8e0(c); return true;
    case 0x9da907: fn_009da907(c); return true;
    case 0x9da910: fn_009da910(c); return true;
    case 0x9da934: fn_009da934(c); return true;
    case 0x9da940: fn_009da940(c); return true;
    case 0x9da964: fn_009da964(c); return true;
    case 0x9da970: fn_009da970(c); return true;
    case 0x9da997: fn_009da997(c); return true;
    case 0x9da9a0: fn_009da9a0(c); return true;
    case 0x9da9c4: fn_009da9c4(c); return true;
    case 0x9da9d0: fn_009da9d0(c); return true;
    case 0x9da9f7: fn_009da9f7(c); return true;
    case 0x9daa00: fn_009daa00(c); return true;
    case 0x9daa24: fn_009daa24(c); return true;
    case 0x9daa30: fn_009daa30(c); return true;
    case 0x9daa54: fn_009daa54(c); return true;
    case 0x9daa60: fn_009daa60(c); return true;
    case 0x9daa84: fn_009daa84(c); return true;
    case 0x9daa90: fn_009daa90(c); return true;
    case 0x9daab4: fn_009daab4(c); return true;
    case 0x9daac0: fn_009daac0(c); return true;
    case 0x9daae4: fn_009daae4(c); return true;
    case 0x9daaf0: fn_009daaf0(c); return true;
    case 0x9dab1a: fn_009dab1a(c); return true;
    case 0x9dab20: fn_009dab20(c); return true;
    case 0x9dab4a: fn_009dab4a(c); return true;
    case 0x9dab50: fn_009dab50(c); return true;
    case 0x9dab74: fn_009dab74(c); return true;
    case 0x9dab80: fn_009dab80(c); return true;
    case 0x9daba7: fn_009daba7(c); return true;
    case 0x9dabb0: fn_009dabb0(c); return true;
    case 0x9dabd7: fn_009dabd7(c); return true;
    case 0x9dabe0: fn_009dabe0(c); return true;
    case 0x9dac04: fn_009dac04(c); return true;
    case 0x9dac10: fn_009dac10(c); return true;
    case 0x9dac37: fn_009dac37(c); return true;
    case 0x9dac40: fn_009dac40(c); return true;
    case 0x9dac67: fn_009dac67(c); return true;
    case 0x9dac70: fn_009dac70(c); return true;
    case 0x9dac97: fn_009dac97(c); return true;
    case 0x9daca0: fn_009daca0(c); return true;
    case 0x9dacc7: fn_009dacc7(c); return true;
    case 0x9dacd0: fn_009dacd0(c); return true;
    case 0x9dacf4: fn_009dacf4(c); return true;
    case 0x9dad00: fn_009dad00(c); return true;
    case 0x9dad27: fn_009dad27(c); return true;
    case 0x9dad30: fn_009dad30(c); return true;
    case 0x9dad57: fn_009dad57(c); return true;
    case 0x9dad60: fn_009dad60(c); return true;
    case 0x9dad87: fn_009dad87(c); return true;
    case 0x9dad90: fn_009dad90(c); return true;
    case 0x9dadba: fn_009dadba(c); return true;
    case 0x9dadc0: fn_009dadc0(c); return true;
    case 0x9dade7: fn_009dade7(c); return true;
    case 0x9dadf0: fn_009dadf0(c); return true;
    case 0x9dae17: fn_009dae17(c); return true;
    case 0x9dae20: fn_009dae20(c); return true;
    case 0x9dae47: fn_009dae47(c); return true;
    case 0x9dae50: fn_009dae50(c); return true;
    case 0x9dae77: fn_009dae77(c); return true;
    case 0x9dae80: fn_009dae80(c); return true;
    case 0x9daead: fn_009daead(c); return true;
    case 0x9daeb0: fn_009daeb0(c); return true;
    case 0x9daed4: fn_009daed4(c); return true;
    case 0x9daee0: fn_009daee0(c); return true;
    case 0x9daf04: fn_009daf04(c); return true;
    case 0x9daf10: fn_009daf10(c); return true;
    case 0x9daf3a: fn_009daf3a(c); return true;
    case 0x9daf40: fn_009daf40(c); return true;
    case 0x9daf67: fn_009daf67(c); return true;
    case 0x9daf70: fn_009daf70(c); return true;
    case 0x9daf97: fn_009daf97(c); return true;
    case 0x9dafa0: fn_009dafa0(c); return true;
    case 0x9dafc7: fn_009dafc7(c); return true;
    case 0x9dafd0: fn_009dafd0(c); return true;
    case 0x9daff7: fn_009daff7(c); return true;
    case 0x9db000: fn_009db000(c); return true;
    case 0x9db027: fn_009db027(c); return true;
    case 0x9db030: fn_009db030(c); return true;
    case 0x9db057: fn_009db057(c); return true;
    case 0x9db060: fn_009db060(c); return true;
    case 0x9db084: fn_009db084(c); return true;
    case 0x9db090: fn_009db090(c); return true;
    case 0x9db0b7: fn_009db0b7(c); return true;
    case 0x9db0c0: fn_009db0c0(c); return true;
    case 0x9db0ea: fn_009db0ea(c); return true;
    case 0x9db0f0: fn_009db0f0(c); return true;
    case 0x9db114: fn_009db114(c); return true;
    case 0x9db120: fn_009db120(c); return true;
    case 0x9db144: fn_009db144(c); return true;
    case 0x9db150: fn_009db150(c); return true;
    case 0x9db17a: fn_009db17a(c); return true;
    case 0x9db180: fn_009db180(c); return true;
    case 0x9db1aa: fn_009db1aa(c); return true;
    case 0x9db1b0: fn_009db1b0(c); return true;
    case 0x9db1d7: fn_009db1d7(c); return true;
    case 0x9db1e0: fn_009db1e0(c); return true;
    case 0x9db207: fn_009db207(c); return true;
    case 0x9db210: fn_009db210(c); return true;
    case 0x9db23d: fn_009db23d(c); return true;
    case 0x9db240: fn_009db240(c); return true;
    case 0x9db267: fn_009db267(c); return true;
    case 0x9db270: fn_009db270(c); return true;
    case 0x9db297: fn_009db297(c); return true;
    case 0x9db2a0: fn_009db2a0(c); return true;
    case 0x9db2c7: fn_009db2c7(c); return true;
    case 0x9db2d0: fn_009db2d0(c); return true;
    case 0x9db2f4: fn_009db2f4(c); return true;
    case 0x9db300: fn_009db300(c); return true;
    case 0x9db324: fn_009db324(c); return true;
    case 0x9db330: fn_009db330(c); return true;
    case 0x9db35a: fn_009db35a(c); return true;
    case 0x9db360: fn_009db360(c); return true;
    case 0x9db38a: fn_009db38a(c); return true;
    case 0x9db390: fn_009db390(c); return true;
    case 0x9db3b4: fn_009db3b4(c); return true;
    case 0x9db3c0: fn_009db3c0(c); return true;
    case 0x9db3e4: fn_009db3e4(c); return true;
    case 0x9db3f0: fn_009db3f0(c); return true;
    case 0x9db417: fn_009db417(c); return true;
    case 0x9db420: fn_009db420(c); return true;
    case 0x9db447: fn_009db447(c); return true;
    case 0x9db450: fn_009db450(c); return true;
    case 0x9db477: fn_009db477(c); return true;
    case 0x9db480: fn_009db480(c); return true;
    case 0x9db4a4: fn_009db4a4(c); return true;
    case 0x9db4b0: fn_009db4b0(c); return true;
    case 0x9db4da: fn_009db4da(c); return true;
    case 0x9db4e0: fn_009db4e0(c); return true;
    case 0x9db507: fn_009db507(c); return true;
    case 0x9db510: fn_009db510(c); return true;
    case 0x9db53a: fn_009db53a(c); return true;
    case 0x9db540: fn_009db540(c); return true;
    case 0x9db567: fn_009db567(c); return true;
    case 0x9db570: fn_009db570(c); return true;
    case 0x9db59a: fn_009db59a(c); return true;
    case 0x9db5a0: fn_009db5a0(c); return true;
    case 0x9db5c7: fn_009db5c7(c); return true;
    case 0x9db5d0: fn_009db5d0(c); return true;
    case 0x9db5f7: fn_009db5f7(c); return true;
    case 0x9db600: fn_009db600(c); return true;
    case 0x9db627: fn_009db627(c); return true;
    case 0x9db630: fn_009db630(c); return true;
    case 0x9db657: fn_009db657(c); return true;
    case 0x9db660: fn_009db660(c); return true;
    case 0x9db684: fn_009db684(c); return true;
    case 0x9db690: fn_009db690(c); return true;
    case 0x9db6b4: fn_009db6b4(c); return true;
    case 0x9db6c0: fn_009db6c0(c); return true;
    case 0x9db6e7: fn_009db6e7(c); return true;
    case 0x9db6f0: fn_009db6f0(c); return true;
    case 0x9db717: fn_009db717(c); return true;
    case 0x9db720: fn_009db720(c); return true;
    case 0x9db744: fn_009db744(c); return true;
    case 0x9db750: fn_009db750(c); return true;
    case 0x9db77d: fn_009db77d(c); return true;
    case 0x9db780: fn_009db780(c); return true;
    case 0x9db7a4: fn_009db7a4(c); return true;
    case 0x9db7b0: fn_009db7b0(c); return true;
    case 0x9db7d7: fn_009db7d7(c); return true;
    case 0x9db7e0: fn_009db7e0(c); return true;
    case 0x9db807: fn_009db807(c); return true;
    case 0x9db810: fn_009db810(c); return true;
    case 0x9db834: fn_009db834(c); return true;
    case 0x9db840: fn_009db840(c); return true;
    case 0x9db867: fn_009db867(c); return true;
    case 0x9db870: fn_009db870(c); return true;
    case 0x9db89a: fn_009db89a(c); return true;
    case 0x9db8a0: fn_009db8a0(c); return true;
    case 0x9db8c4: fn_009db8c4(c); return true;
    case 0x9db8d0: fn_009db8d0(c); return true;
    case 0x9db8fa: fn_009db8fa(c); return true;
    case 0x9db900: fn_009db900(c); return true;
    case 0x9db924: fn_009db924(c); return true;
    case 0x9db930: fn_009db930(c); return true;
    case 0x9db957: fn_009db957(c); return true;
    case 0x9db960: fn_009db960(c); return true;
    case 0x9db987: fn_009db987(c); return true;
    case 0x9db990: fn_009db990(c); return true;
    case 0x9db9b7: fn_009db9b7(c); return true;
    case 0x9db9c0: fn_009db9c0(c); return true;
    case 0x9db9e7: fn_009db9e7(c); return true;
    case 0x9db9f0: fn_009db9f0(c); return true;
    case 0x9dba17: fn_009dba17(c); return true;
    case 0x9dba20: fn_009dba20(c); return true;
    case 0x9dba47: fn_009dba47(c); return true;
    case 0x9dba50: fn_009dba50(c); return true;
    case 0x9dba77: fn_009dba77(c); return true;
    case 0x9dba80: fn_009dba80(c); return true;
    case 0x9dbaa7: fn_009dbaa7(c); return true;
    case 0x9dbab0: fn_009dbab0(c); return true;
    case 0x9dbad7: fn_009dbad7(c); return true;
    case 0x9dbae0: fn_009dbae0(c); return true;
    case 0x9dbb20: fn_009dbb20(c); return true;
    case 0x9dbb68: fn_009dbb68(c); return true;
    case 0x9dbb70: fn_009dbb70(c); return true;
    case 0x9dbbb8: fn_009dbbb8(c); return true;
    case 0x9dbbc0: fn_009dbbc0(c); return true;
    case 0x9dbc08: fn_009dbc08(c); return true;
    case 0x9dbc10: fn_009dbc10(c); return true;
    case 0x9dbc58: fn_009dbc58(c); return true;
    case 0x9dbc60: fn_009dbc60(c); return true;
    case 0x9dbc65: fn_009dbc65(c); return true;
    case 0x9dbc80: fn_009dbc80(c); return true;
    case 0x9dbcd1: fn_009dbcd1(c); return true;
    case 0x9dbce0: fn_009dbce0(c); return true;
    case 0x9dbce5: fn_009dbce5(c); return true;
    case 0x9dbd00: fn_009dbd00(c); return true;
    case 0x9dbd48: fn_009dbd48(c); return true;
    case 0x9dbd50: fn_009dbd50(c); return true;
    case 0x9dbd98: fn_009dbd98(c); return true;
    case 0x9dbda0: fn_009dbda0(c); return true;
    case 0x9dbde8: fn_009dbde8(c); return true;
    case 0x9dbdf0: fn_009dbdf0(c); return true;
    case 0x9dbe38: fn_009dbe38(c); return true;
    case 0x9dbe40: fn_009dbe40(c); return true;
    case 0x9dbe88: fn_009dbe88(c); return true;
    case 0x9dbe90: fn_009dbe90(c); return true;
    case 0x9dbee1: fn_009dbee1(c); return true;
    case 0x9dbef0: fn_009dbef0(c); return true;
    case 0x9dbf38: fn_009dbf38(c); return true;
    case 0x9dbf40: fn_009dbf40(c); return true;
    case 0x9dbf88: fn_009dbf88(c); return true;
    case 0x9dbf90: fn_009dbf90(c); return true;
    case 0x9dbfd8: fn_009dbfd8(c); return true;
    case 0x9dbfe0: fn_009dbfe0(c); return true;
    case 0x9dbfe5: fn_009dbfe5(c); return true;
    case 0x9dc000: fn_009dc000(c); return true;
    case 0x9dc051: fn_009dc051(c); return true;
    case 0x9dc060: fn_009dc060(c); return true;
    case 0x9dc065: fn_009dc065(c); return true;
    case 0x9dc080: fn_009dc080(c); return true;
    case 0x9dc0c8: fn_009dc0c8(c); return true;
    case 0x9dc0d0: fn_009dc0d0(c); return true;
    case 0x9dc0d5: fn_009dc0d5(c); return true;
    case 0x9dc0f0: fn_009dc0f0(c); return true;
    case 0x9dc138: fn_009dc138(c); return true;
    case 0x9dc140: fn_009dc140(c); return true;
    case 0x9dc188: fn_009dc188(c); return true;
    case 0x9dc190: fn_009dc190(c); return true;
    case 0x9dc1b0: fn_009dc1b0(c); return true;
    case 0x9dc1d4: fn_009dc1d4(c); return true;
    case 0x9dc1e0: fn_009dc1e0(c); return true;
    case 0x9dc207: fn_009dc207(c); return true;
    case 0x9dc210: fn_009dc210(c); return true;
    case 0x9dc234: fn_009dc234(c); return true;
    case 0x9dc240: fn_009dc240(c); return true;
    case 0x9dc264: fn_009dc264(c); return true;
    case 0x9dc270: fn_009dc270(c); return true;
    case 0x9dc290: fn_009dc290(c); return true;
    case 0x9dc2b7: fn_009dc2b7(c); return true;
    case 0x9dc2c0: fn_009dc2c0(c); return true;
    case 0x9dc2e0: fn_009dc2e0(c); return true;
    case 0x9dc300: fn_009dc300(c); return true;
    case 0x9dc320: fn_009dc320(c); return true;
    case 0x9dc340: fn_009dc340(c); return true;
    case 0x9dc364: fn_009dc364(c); return true;
    case 0x9dc370: fn_009dc370(c); return true;
    case 0x9dc39a: fn_009dc39a(c); return true;
    case 0x9dc3a0: fn_009dc3a0(c); return true;
    case 0x9dc3ca: fn_009dc3ca(c); return true;
    case 0x9dc3d0: fn_009dc3d0(c); return true;
    case 0x9dc3fa: fn_009dc3fa(c); return true;
    case 0x9dc400: fn_009dc400(c); return true;
    case 0x9dc424: fn_009dc424(c); return true;
    case 0x9dc430: fn_009dc430(c); return true;
    case 0x9dc451: fn_009dc451(c); return true;
    case 0x9dc460: fn_009dc460(c); return true;
    case 0x9dc487: fn_009dc487(c); return true;
    case 0x9dc490: fn_009dc490(c); return true;
    case 0x9dc4b7: fn_009dc4b7(c); return true;
    case 0x9dc4c0: fn_009dc4c0(c); return true;
    case 0x9dc4e7: fn_009dc4e7(c); return true;
    case 0x9dc4f0: fn_009dc4f0(c); return true;
    case 0x9dc514: fn_009dc514(c); return true;
    case 0x9dc520: fn_009dc520(c); return true;
    case 0x9dc547: fn_009dc547(c); return true;
    case 0x9dc550: fn_009dc550(c); return true;
    case 0x9dc574: fn_009dc574(c); return true;
    case 0x9dc580: fn_009dc580(c); return true;
    case 0x9dc5aa: fn_009dc5aa(c); return true;
    case 0x9dc5b0: fn_009dc5b0(c); return true;
    case 0x9dc5d7: fn_009dc5d7(c); return true;
    case 0x9dc5e0: fn_009dc5e0(c); return true;
    case 0x9dc604: fn_009dc604(c); return true;
    case 0x9dc610: fn_009dc610(c); return true;
    case 0x9dc637: fn_009dc637(c); return true;
    case 0x9dc640: fn_009dc640(c); return true;
    case 0x9dc667: fn_009dc667(c); return true;
    case 0x9dc670: fn_009dc670(c); return true;
    case 0x9dc694: fn_009dc694(c); return true;
    case 0x9dc6a0: fn_009dc6a0(c); return true;
    case 0x9dc6c7: fn_009dc6c7(c); return true;
    case 0x9dc6d0: fn_009dc6d0(c); return true;
    case 0x9dc6f4: fn_009dc6f4(c); return true;
    case 0x9dc700: fn_009dc700(c); return true;
    case 0x9dc721: fn_009dc721(c); return true;
    case 0x9dc730: fn_009dc730(c); return true;
    case 0x9dc754: fn_009dc754(c); return true;
    case 0x9dc760: fn_009dc760(c); return true;
    case 0x9dc784: fn_009dc784(c); return true;
    case 0x9dc790: fn_009dc790(c); return true;
    case 0x9dc830: fn_009dc830(c); return true;
    case 0x9dc857: fn_009dc857(c); return true;
    case 0x9dc860: fn_009dc860(c); return true;
    case 0x9dc887: fn_009dc887(c); return true;
    case 0x9dc890: fn_009dc890(c); return true;
    case 0x9dc8b4: fn_009dc8b4(c); return true;
    case 0x9dc8c0: fn_009dc8c0(c); return true;
    case 0x9dc8ca: fn_009dc8ca(c); return true;
    case 0x9dc8d4: fn_009dc8d4(c); return true;
    case 0x9dc8e0: fn_009dc8e0(c); return true;
    case 0x9dc8ea: fn_009dc8ea(c); return true;
    case 0x9dc8f0: fn_009dc8f0(c); return true;
    case 0x9dc8fa: fn_009dc8fa(c); return true;
    case 0x9dc900: fn_009dc900(c); return true;
    case 0x9dc90a: fn_009dc90a(c); return true;
    case 0x9dc910: fn_009dc910(c); return true;
    case 0x9dc91a: fn_009dc91a(c); return true;
    case 0x9dc920: fn_009dc920(c); return true;
    case 0x9dc92a: fn_009dc92a(c); return true;
    case 0x9dc930: fn_009dc930(c); return true;
    case 0x9dc93a: fn_009dc93a(c); return true;
    case 0x9dc940: fn_009dc940(c); return true;
    case 0x9dc94a: fn_009dc94a(c); return true;
    case 0x9dc950: fn_009dc950(c); return true;
    case 0x9dc95a: fn_009dc95a(c); return true;
    case 0x9dc960: fn_009dc960(c); return true;
    case 0x9dc96a: fn_009dc96a(c); return true;
    case 0x9dc970: fn_009dc970(c); return true;
    case 0x9dc97a: fn_009dc97a(c); return true;
    case 0x9dc980: fn_009dc980(c); return true;
    case 0x9dc98a: fn_009dc98a(c); return true;
    case 0x9dc990: fn_009dc990(c); return true;
    case 0x9dc99a: fn_009dc99a(c); return true;
    case 0x9dc9a0: fn_009dc9a0(c); return true;
    case 0x9dc9aa: fn_009dc9aa(c); return true;
    case 0x9dc9b0: fn_009dc9b0(c); return true;
    case 0x9dc9ba: fn_009dc9ba(c); return true;
    case 0x9dc9c0: fn_009dc9c0(c); return true;
    case 0x9dc9ca: fn_009dc9ca(c); return true;
    case 0x9dc9d0: fn_009dc9d0(c); return true;
    case 0x9dc9da: fn_009dc9da(c); return true;
    case 0x9dc9e0: fn_009dc9e0(c); return true;
    case 0x9dc9ea: fn_009dc9ea(c); return true;
    case 0x9dc9f0: fn_009dc9f0(c); return true;
    case 0x9dca10: fn_009dca10(c); return true;
    case 0x9dca1a: fn_009dca1a(c); return true;
    case 0x9dca20: fn_009dca20(c); return true;
    case 0x9dca2a: fn_009dca2a(c); return true;
    case 0x9dca30: fn_009dca30(c); return true;
    case 0x9dca3a: fn_009dca3a(c); return true;
    case 0x9dca40: fn_009dca40(c); return true;
    case 0x9dca70: fn_009dca70(c); return true;
    case 0x9dca84: fn_009dca84(c); return true;
    case 0x9dca90: fn_009dca90(c); return true;
    case 0x9dcaa4: fn_009dcaa4(c); return true;
    case 0x9dcab0: fn_009dcab0(c); return true;
    case 0x9dcabc: fn_009dcabc(c); return true;
    case 0x9dcac6: fn_009dcac6(c); return true;
    case 0x9dcad0: fn_009dcad0(c); return true;
    case 0x9dcadc: fn_009dcadc(c); return true;
    case 0x9dcae6: fn_009dcae6(c); return true;
    case 0x9dcaf0: fn_009dcaf0(c); return true;
    case 0x9dcb01: fn_009dcb01(c); return true;
    case 0x9dcb0b: fn_009dcb0b(c); return true;
    case 0x9dcb10: fn_009dcb10(c); return true;
    case 0x9dcb24: fn_009dcb24(c); return true;
    case 0x9dcb30: fn_009dcb30(c); return true;
    case 0x9dcb48: fn_009dcb48(c); return true;
    case 0x9dcb52: fn_009dcb52(c); return true;
    case 0x9dcb60: fn_009dcb60(c); return true;
    case 0x9dcb6a: fn_009dcb6a(c); return true;
    case 0x9dcb70: fn_009dcb70(c); return true;
    case 0x9dcb7a: fn_009dcb7a(c); return true;
    case 0x9dcb80: fn_009dcb80(c); return true;
    case 0x9dcb94: fn_009dcb94(c); return true;
    case 0x9dcba0: fn_009dcba0(c); return true;
    case 0x9dcbac: fn_009dcbac(c); return true;
    case 0x9dcbb6: fn_009dcbb6(c); return true;
    case 0x9dcbc0: fn_009dcbc0(c); return true;
    case 0x9dcbce: fn_009dcbce(c); return true;
    case 0x9dcbd8: fn_009dcbd8(c); return true;
    case 0x9dcbe0: fn_009dcbe0(c); return true;
    case 0x9dcbf4: fn_009dcbf4(c); return true;
    case 0x9dcc00: fn_009dcc00(c); return true;
    case 0x9dcc14: fn_009dcc14(c); return true;
    case 0x9dcc20: fn_009dcc20(c); return true;
    case 0x9dcc2b: fn_009dcc2b(c); return true;
    case 0x9dcc35: fn_009dcc35(c); return true;
    case 0x9dcc40: fn_009dcc40(c); return true;
    case 0x9dcc4a: fn_009dcc4a(c); return true;
    case 0x9dcc50: fn_009dcc50(c); return true;
    case 0x9dcc60: fn_009dcc60(c); return true;
    case 0x9dcc71: fn_009dcc71(c); return true;
    case 0x9dcc80: fn_009dcc80(c); return true;
    case 0x9dcc94: fn_009dcc94(c); return true;
    case 0x9dcca0: fn_009dcca0(c); return true;
    case 0x9dccbb: fn_009dccbb(c); return true;
    case 0x9dccc5: fn_009dccc5(c); return true;
    case 0x9dccd0: fn_009dccd0(c); return true;
    case 0x9dcceb: fn_009dcceb(c); return true;
    case 0x9dccf5: fn_009dccf5(c); return true;
    case 0x9dcd00: fn_009dcd00(c); return true;
    case 0x9dcd1b: fn_009dcd1b(c); return true;
    case 0x9dcd25: fn_009dcd25(c); return true;
    case 0x9dcd30: fn_009dcd30(c); return true;
    case 0x9dcd48: fn_009dcd48(c); return true;
    case 0x9dcd52: fn_009dcd52(c); return true;
    case 0x9dcd60: fn_009dcd60(c); return true;
    case 0x9dcd78: fn_009dcd78(c); return true;
    case 0x9dcd82: fn_009dcd82(c); return true;
    case 0x9dcd90: fn_009dcd90(c); return true;
    case 0x9dcd9a: fn_009dcd9a(c); return true;
    case 0x9dcda0: fn_009dcda0(c); return true;
    case 0x9dcdaa: fn_009dcdaa(c); return true;
    case 0x9dcdb0: fn_009dcdb0(c); return true;
    case 0x9dcdba: fn_009dcdba(c); return true;
    case 0x9dcdc0: fn_009dcdc0(c); return true;
    case 0x9dcdd4: fn_009dcdd4(c); return true;
    case 0x9dcde0: fn_009dcde0(c); return true;
    case 0x9dcdf8: fn_009dcdf8(c); return true;
    case 0x9dce02: fn_009dce02(c); return true;
    case 0x9dce10: fn_009dce10(c); return true;
    case 0x9dce24: fn_009dce24(c); return true;
    case 0x9dce30: fn_009dce30(c); return true;
    case 0x9dce40: fn_009dce40(c); return true;
    case 0x9dce51: fn_009dce51(c); return true;
    case 0x9dce60: fn_009dce60(c); return true;
    case 0x9dce6a: fn_009dce6a(c); return true;
    case 0x9dce70: fn_009dce70(c); return true;
    case 0x9dce84: fn_009dce84(c); return true;
    case 0x9dce90: fn_009dce90(c); return true;
    case 0x9dcea4: fn_009dcea4(c); return true;
    case 0x9dceb0: fn_009dceb0(c); return true;
    case 0x9dcec4: fn_009dcec4(c); return true;
    case 0x9dced0: fn_009dced0(c); return true;
    case 0x9dcee4: fn_009dcee4(c); return true;
    case 0x9dcef0: fn_009dcef0(c); return true;
    case 0x9dcefa: fn_009dcefa(c); return true;
    case 0x9dcf00: fn_009dcf00(c); return true;
    case 0x9dcf0a: fn_009dcf0a(c); return true;
    case 0x9dcf10: fn_009dcf10(c); return true;
    case 0x9dcf24: fn_009dcf24(c); return true;
    case 0x9dcf30: fn_009dcf30(c); return true;
    case 0x9dcf3a: fn_009dcf3a(c); return true;
    case 0x9dcf40: fn_009dcf40(c); return true;
    case 0x9dcf54: fn_009dcf54(c); return true;
    case 0x9dcf60: fn_009dcf60(c); return true;
    case 0x9dcf74: fn_009dcf74(c); return true;
    case 0x9dcf80: fn_009dcf80(c); return true;
    case 0x9dcf94: fn_009dcf94(c); return true;
    case 0x9dcfa0: fn_009dcfa0(c); return true;
    case 0x9dcfb4: fn_009dcfb4(c); return true;
    case 0x9dcfc0: fn_009dcfc0(c); return true;
    case 0x9dcfd8: fn_009dcfd8(c); return true;
    case 0x9dcfe2: fn_009dcfe2(c); return true;
    case 0x9dcff0: fn_009dcff0(c); return true;
    case 0x9dd008: fn_009dd008(c); return true;
    case 0x9dd012: fn_009dd012(c); return true;
    case 0x9dd020: fn_009dd020(c); return true;
    case 0x9dd038: fn_009dd038(c); return true;
    case 0x9dd042: fn_009dd042(c); return true;
    case 0x9dd050: fn_009dd050(c); return true;
    case 0x9dd064: fn_009dd064(c); return true;
    case 0x9dd070: fn_009dd070(c); return true;
    case 0x9dd084: fn_009dd084(c); return true;
    case 0x9dd090: fn_009dd090(c); return true;
    case 0x9dd0a4: fn_009dd0a4(c); return true;
    case 0x9dd0b0: fn_009dd0b0(c); return true;
    case 0x9dd0c4: fn_009dd0c4(c); return true;
    case 0x9dd0d0: fn_009dd0d0(c); return true;
    case 0x9dd0e4: fn_009dd0e4(c); return true;
    case 0x9dd0f0: fn_009dd0f0(c); return true;
    case 0x9dd104: fn_009dd104(c); return true;
    case 0x9dd110: fn_009dd110(c); return true;
    case 0x9dd11a: fn_009dd11a(c); return true;
    case 0x9dd120: fn_009dd120(c); return true;
    case 0x9dd134: fn_009dd134(c); return true;
    case 0x9dd140: fn_009dd140(c); return true;
    case 0x9dd154: fn_009dd154(c); return true;
    case 0x9dd160: fn_009dd160(c); return true;
    case 0x9dd178: fn_009dd178(c); return true;
    case 0x9dd182: fn_009dd182(c); return true;
    case 0x9dd190: fn_009dd190(c); return true;
    case 0x9dd1a8: fn_009dd1a8(c); return true;
    case 0x9dd1b2: fn_009dd1b2(c); return true;
    case 0x9dd1c0: fn_009dd1c0(c); return true;
    case 0x9dd1d8: fn_009dd1d8(c); return true;
    case 0x9dd1e2: fn_009dd1e2(c); return true;
    case 0x9dd1f0: fn_009dd1f0(c); return true;
    case 0x9dd208: fn_009dd208(c); return true;
    case 0x9dd212: fn_009dd212(c); return true;
    case 0x9dd220: fn_009dd220(c); return true;
    case 0x9dd238: fn_009dd238(c); return true;
    case 0x9dd242: fn_009dd242(c); return true;
    case 0x9dd250: fn_009dd250(c); return true;
    case 0x9dd268: fn_009dd268(c); return true;
    case 0x9dd272: fn_009dd272(c); return true;
    case 0x9dd280: fn_009dd280(c); return true;
    case 0x9dd290: fn_009dd290(c); return true;
    case 0x9dd2a1: fn_009dd2a1(c); return true;
    case 0x9dd2b0: fn_009dd2b0(c); return true;
    case 0x9dd2c0: fn_009dd2c0(c); return true;
    case 0x9dd2d1: fn_009dd2d1(c); return true;
    case 0x9dd2e0: fn_009dd2e0(c); return true;
    case 0x9dd2f4: fn_009dd2f4(c); return true;
    case 0x9dd300: fn_009dd300(c); return true;
    case 0x9dd30a: fn_009dd30a(c); return true;
    case 0x9dd310: fn_009dd310(c); return true;
    case 0x9dd31a: fn_009dd31a(c); return true;
    case 0x9dd320: fn_009dd320(c); return true;
    case 0x9dd330: fn_009dd330(c); return true;
    case 0x9dd341: fn_009dd341(c); return true;
    case 0x9dd350: fn_009dd350(c); return true;
    case 0x9dd35a: fn_009dd35a(c); return true;
    case 0x9dd360: fn_009dd360(c); return true;
    case 0x9dd36a: fn_009dd36a(c); return true;
    case 0x9dd370: fn_009dd370(c); return true;
    case 0x9dd37a: fn_009dd37a(c); return true;
    case 0x9dd380: fn_009dd380(c); return true;
    case 0x9dd394: fn_009dd394(c); return true;
    case 0x9dd3a0: fn_009dd3a0(c); return true;
    case 0x9dd3b8: fn_009dd3b8(c); return true;
    case 0x9dd3c2: fn_009dd3c2(c); return true;
    case 0x9dd3d0: fn_009dd3d0(c); return true;
    case 0x9dd3e4: fn_009dd3e4(c); return true;
    case 0x9dd3f0: fn_009dd3f0(c); return true;
    case 0x9dd408: fn_009dd408(c); return true;
    case 0x9dd412: fn_009dd412(c); return true;
    case 0x9dd420: fn_009dd420(c); return true;
    case 0x9dd434: fn_009dd434(c); return true;
    case 0x9dd440: fn_009dd440(c); return true;
    case 0x9dd454: fn_009dd454(c); return true;
    case 0x9dd460: fn_009dd460(c); return true;
    case 0x9dd474: fn_009dd474(c); return true;
    case 0x9dd480: fn_009dd480(c); return true;
    case 0x9dd494: fn_009dd494(c); return true;
    case 0x9dd4a0: fn_009dd4a0(c); return true;
    case 0x9dd4b8: fn_009dd4b8(c); return true;
    case 0x9dd4c2: fn_009dd4c2(c); return true;
    case 0x9dd4d0: fn_009dd4d0(c); return true;
    case 0x9dd4e4: fn_009dd4e4(c); return true;
    case 0x9dd4f0: fn_009dd4f0(c); return true;
    case 0x9dd504: fn_009dd504(c); return true;
    case 0x9dd510: fn_009dd510(c); return true;
    case 0x9dd524: fn_009dd524(c); return true;
    case 0x9dd530: fn_009dd530(c); return true;
    case 0x9dd544: fn_009dd544(c); return true;
    case 0x9dd550: fn_009dd550(c); return true;
    case 0x9dd564: fn_009dd564(c); return true;
    case 0x9dd570: fn_009dd570(c); return true;
    case 0x9dd584: fn_009dd584(c); return true;
    case 0x9dd590: fn_009dd590(c); return true;
    case 0x9dd5a4: fn_009dd5a4(c); return true;
    case 0x9dd5b0: fn_009dd5b0(c); return true;
    case 0x9dd5c4: fn_009dd5c4(c); return true;
    case 0x9dd5d0: fn_009dd5d0(c); return true;
    case 0x9dd5e1: fn_009dd5e1(c); return true;
    case 0x9dd5f0: fn_009dd5f0(c); return true;
    case 0x9dd604: fn_009dd604(c); return true;
    case 0x9dd610: fn_009dd610(c); return true;
    case 0x9dd624: fn_009dd624(c); return true;
    case 0x9dd630: fn_009dd630(c); return true;
    case 0x9dd644: fn_009dd644(c); return true;
    case 0x9dd650: fn_009dd650(c); return true;
    case 0x9dd65a: fn_009dd65a(c); return true;
    case 0x9dd664: fn_009dd664(c); return true;
    case 0x9dd670: fn_009dd670(c); return true;
    case 0x9dd67a: fn_009dd67a(c); return true;
    case 0x9dd680: fn_009dd680(c); return true;
    case 0x9dd68a: fn_009dd68a(c); return true;
    case 0x9dd690: fn_009dd690(c); return true;
    case 0x9dd69a: fn_009dd69a(c); return true;
    case 0x9dd6a0: fn_009dd6a0(c); return true;
    case 0x9dd6aa: fn_009dd6aa(c); return true;
    case 0x9dd6b4: fn_009dd6b4(c); return true;
    case 0x9dd6c0: fn_009dd6c0(c); return true;
    case 0x9dd6ca: fn_009dd6ca(c); return true;
    case 0x9dd6d4: fn_009dd6d4(c); return true;
    case 0x9dd6e0: fn_009dd6e0(c); return true;
    case 0x9dd6ea: fn_009dd6ea(c); return true;
    case 0x9dd6f0: fn_009dd6f0(c); return true;
    case 0x9dd6fa: fn_009dd6fa(c); return true;
    case 0x9dd700: fn_009dd700(c); return true;
    case 0x9dd70a: fn_009dd70a(c); return true;
    case 0x9dd710: fn_009dd710(c); return true;
    case 0x9dd71a: fn_009dd71a(c); return true;
    case 0x9dd720: fn_009dd720(c); return true;
    case 0x9dd72a: fn_009dd72a(c); return true;
    case 0x9dd734: fn_009dd734(c); return true;
    case 0x9dd740: fn_009dd740(c); return true;
    case 0x9dd74a: fn_009dd74a(c); return true;
    case 0x9dd754: fn_009dd754(c); return true;
    case 0x9dd760: fn_009dd760(c); return true;
    case 0x9dd890: fn_009dd890(c); return true;
    case 0x9dd8ab: fn_009dd8ab(c); return true;
    case 0x9dd8b5: fn_009dd8b5(c); return true;
    case 0x9dd8bf: fn_009dd8bf(c); return true;
    case 0x9dd8c1: fn_009dd8c1(c); return true;
    case 0x9dd8cb: fn_009dd8cb(c); return true;
    case 0x9dd8cd: fn_009dd8cd(c); return true;
    case 0x9dd8d7: fn_009dd8d7(c); return true;
    case 0x9dd8e1: fn_009dd8e1(c); return true;
    case 0x9dd8e3: fn_009dd8e3(c); return true;
    case 0x9dd8e8: fn_009dd8e8(c); return true;
    case 0x9dd8f6: fn_009dd8f6(c); return true;
    case 0x9dd900: fn_009dd900(c); return true;
    case 0x9dd902: fn_009dd902(c); return true;
    case 0x9dd915: fn_009dd915(c); return true;
    case 0x9dd91f: fn_009dd91f(c); return true;
    case 0x9dd921: fn_009dd921(c); return true;
    case 0x9dd92b: fn_009dd92b(c); return true;
    case 0x9dd935: fn_009dd935(c); return true;
    case 0x9dd93f: fn_009dd93f(c); return true;
    case 0x9dd941: fn_009dd941(c); return true;
    case 0x9dd94b: fn_009dd94b(c); return true;
    default: return false;
    }
}
