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
__attribute__((noinline)) void fn_009a9260(X86 *RECOMP_CTX c) {
    {   /* 009a9260 PUSH 0xa */
        uint32_t v_ = 0xau;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9262 PUSH 0xa151a4 */
        uint32_t v_ = 0xa151a4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd370u;  /* 009a9267 MOV ECX,0xadd370 */
    {   /* 009a926c CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a9271u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x9a926cu; recomp_jump(c, 0x9a9271u); return;
}
__attribute__((noinline)) void fn_009a9271(X86 *RECOMP_CTX c) {
    {   /* 009a9271 PUSH 0x9e2850 */
        uint32_t v_ = 0x9e2850u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9276 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a927bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a9276u; recomp_jump(c, 0x9a927bu); return;
}
__attribute__((noinline)) void fn_009a927b(X86 *RECOMP_CTX c) {
    {   /* 009a927b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a927c RET */
}
__attribute__((noinline)) void fn_009a9280(X86 *RECOMP_CTX c) {
    {   /* 009a9280 PUSH 0x32 */
        uint32_t v_ = 0x32u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9282 PUSH 0xa151bc */
        uint32_t v_ = 0xa151bcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd81cu;  /* 009a9287 MOV ECX,0xadd81c */
    {   /* 009a928c CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a9291u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x9a928cu; recomp_jump(c, 0x9a9291u); return;
}
__attribute__((noinline)) void fn_009a9291(X86 *RECOMP_CTX c) {
    {   /* 009a9291 PUSH 0x9e2860 */
        uint32_t v_ = 0x9e2860u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9296 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a929bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a9296u; recomp_jump(c, 0x9a929bu); return;
}
__attribute__((noinline)) void fn_009a929b(X86 *RECOMP_CTX c) {
    {   /* 009a929b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a929c RET */
}
__attribute__((noinline)) void fn_009a92a0(X86 *RECOMP_CTX c) {
    {   /* 009a92a0 PUSH 0xf */
        uint32_t v_ = 0xfu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a92a2 PUSH 0xa151d4 */
        uint32_t v_ = 0xa151d4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd6a0u;  /* 009a92a7 MOV ECX,0xadd6a0 */
    {   /* 009a92ac CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a92b1u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x9a92acu; recomp_jump(c, 0x9a92b1u); return;
}
__attribute__((noinline)) void fn_009a92b1(X86 *RECOMP_CTX c) {
    {   /* 009a92b1 PUSH 0x9e2870 */
        uint32_t v_ = 0x9e2870u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a92b6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a92bbu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a92b6u; recomp_jump(c, 0x9a92bbu); return;
}
__attribute__((noinline)) void fn_009a92bb(X86 *RECOMP_CTX c) {
    {   /* 009a92bb POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a92bc RET */
}
__attribute__((noinline)) void fn_009a92c0(X86 *RECOMP_CTX c) {
    {   /* 009a92c0 PUSH 0x3e800000 */
        uint32_t v_ = 0x3e800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a92c5 PUSH 0xa151e8 */
        uint32_t v_ = 0xa151e8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd5f0u;  /* 009a92ca MOV ECX,0xadd5f0 */
    {   /* 009a92cf CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a92d4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a92cfu; recomp_jump(c, 0x9a92d4u); return;
}
__attribute__((noinline)) void fn_009a92d4(X86 *RECOMP_CTX c) {
    {   /* 009a92d4 PUSH 0x9e2880 */
        uint32_t v_ = 0x9e2880u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a92d9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a92deu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a92d9u; recomp_jump(c, 0x9a92deu); return;
}
__attribute__((noinline)) void fn_009a92de(X86 *RECOMP_CTX c) {
    {   /* 009a92de POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a92df RET */
}
__attribute__((noinline)) void fn_009a92e0(X86 *RECOMP_CTX c) {
    {   /* 009a92e0 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a92e5 PUSH 0xa151f8 */
        uint32_t v_ = 0xa151f8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd4a4u;  /* 009a92ea MOV ECX,0xadd4a4 */
    {   /* 009a92ef CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a92f4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a92efu; recomp_jump(c, 0x9a92f4u); return;
}
__attribute__((noinline)) void fn_009a92f4(X86 *RECOMP_CTX c) {
    {   /* 009a92f4 PUSH 0x9e2890 */
        uint32_t v_ = 0x9e2890u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a92f9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a92feu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a92f9u; recomp_jump(c, 0x9a92feu); return;
}
__attribute__((noinline)) void fn_009a92fe(X86 *RECOMP_CTX c) {
    {   /* 009a92fe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a92ff RET */
}
__attribute__((noinline)) void fn_009a9300(X86 *RECOMP_CTX c) {
    {   /* 009a9300 PUSH 0x3e19999a */
        uint32_t v_ = 0x3e19999au;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9305 PUSH 0xa1521c */
        uint32_t v_ = 0xa1521cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd2f4u;  /* 009a930a MOV ECX,0xadd2f4 */
    {   /* 009a930f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a9314u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a930fu; recomp_jump(c, 0x9a9314u); return;
}
__attribute__((noinline)) void fn_009a9314(X86 *RECOMP_CTX c) {
    {   /* 009a9314 PUSH 0x9e28a0 */
        uint32_t v_ = 0x9e28a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9319 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a931eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a9319u; recomp_jump(c, 0x9a931eu); return;
}
__attribute__((noinline)) void fn_009a931e(X86 *RECOMP_CTX c) {
    {   /* 009a931e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a931f RET */
}
__attribute__((noinline)) void fn_009a9320(X86 *RECOMP_CTX c) {
    {   /* 009a9320 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9325 PUSH 0xa15238 */
        uint32_t v_ = 0xa15238u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd730u;  /* 009a932a MOV ECX,0xadd730 */
    {   /* 009a932f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a9334u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a932fu; recomp_jump(c, 0x9a9334u); return;
}
__attribute__((noinline)) void fn_009a9334(X86 *RECOMP_CTX c) {
    {   /* 009a9334 PUSH 0x9e28b0 */
        uint32_t v_ = 0x9e28b0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9339 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a933eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a9339u; recomp_jump(c, 0x9a933eu); return;
}
__attribute__((noinline)) void fn_009a933e(X86 *RECOMP_CTX c) {
    {   /* 009a933e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a933f RET */
}
__attribute__((noinline)) void fn_009a9340(X86 *RECOMP_CTX c) {
    {   /* 009a9340 PUSH 0x3fe00000 */
        uint32_t v_ = 0x3fe00000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9345 PUSH 0xa15254 */
        uint32_t v_ = 0xa15254u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd270u;  /* 009a934a MOV ECX,0xadd270 */
    {   /* 009a934f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a9354u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a934fu; recomp_jump(c, 0x9a9354u); return;
}
__attribute__((noinline)) void fn_009a9354(X86 *RECOMP_CTX c) {
    {   /* 009a9354 PUSH 0x9e28c0 */
        uint32_t v_ = 0x9e28c0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9359 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a935eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a9359u; recomp_jump(c, 0x9a935eu); return;
}
__attribute__((noinline)) void fn_009a935e(X86 *RECOMP_CTX c) {
    {   /* 009a935e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a935f RET */
}
__attribute__((noinline)) void fn_009a9360(X86 *RECOMP_CTX c) {
    {   /* 009a9360 PUSH 0x3d4ccccd */
        uint32_t v_ = 0x3d4ccccdu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9365 PUSH 0xa15270 */
        uint32_t v_ = 0xa15270u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd578u;  /* 009a936a MOV ECX,0xadd578 */
    {   /* 009a936f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a9374u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a936fu; recomp_jump(c, 0x9a9374u); return;
}
__attribute__((noinline)) void fn_009a9374(X86 *RECOMP_CTX c) {
    {   /* 009a9374 PUSH 0x9e28d0 */
        uint32_t v_ = 0x9e28d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9379 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a937eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a9379u; recomp_jump(c, 0x9a937eu); return;
}
__attribute__((noinline)) void fn_009a937e(X86 *RECOMP_CTX c) {
    {   /* 009a937e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a937f RET */
}
__attribute__((noinline)) void fn_009a9380(X86 *RECOMP_CTX c) {
    {   /* 009a9380 PUSH 0x40a00000 */
        uint32_t v_ = 0x40a00000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9385 PUSH 0xa1528c */
        uint32_t v_ = 0xa1528cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd570u;  /* 009a938a MOV ECX,0xadd570 */
    {   /* 009a938f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a9394u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a938fu; recomp_jump(c, 0x9a9394u); return;
}
__attribute__((noinline)) void fn_009a9394(X86 *RECOMP_CTX c) {
    {   /* 009a9394 PUSH 0x9e28e0 */
        uint32_t v_ = 0x9e28e0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9399 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a939eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a9399u; recomp_jump(c, 0x9a939eu); return;
}
__attribute__((noinline)) void fn_009a939e(X86 *RECOMP_CTX c) {
    {   /* 009a939e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a939f RET */
}
__attribute__((noinline)) void fn_009a93a0(X86 *RECOMP_CTX c) {
    {   /* 009a93a0 PUSH 0x447a0000 */
        uint32_t v_ = 0x447a0000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a93a5 PUSH 0xa152a4 */
        uint32_t v_ = 0xa152a4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd38cu;  /* 009a93aa MOV ECX,0xadd38c */
    {   /* 009a93af CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a93b4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a93afu; recomp_jump(c, 0x9a93b4u); return;
}
__attribute__((noinline)) void fn_009a93b4(X86 *RECOMP_CTX c) {
    {   /* 009a93b4 PUSH 0x9e28f0 */
        uint32_t v_ = 0x9e28f0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a93b9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a93beu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a93b9u; recomp_jump(c, 0x9a93beu); return;
}
__attribute__((noinline)) void fn_009a93be(X86 *RECOMP_CTX c) {
    {   /* 009a93be POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a93bf RET */
}
__attribute__((noinline)) void fn_009a93c0(X86 *RECOMP_CTX c) {
    {   /* 009a93c0 PUSH 0x44fa0000 */
        uint32_t v_ = 0x44fa0000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a93c5 PUSH 0xa152bc */
        uint32_t v_ = 0xa152bcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd500u;  /* 009a93ca MOV ECX,0xadd500 */
    {   /* 009a93cf CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a93d4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a93cfu; recomp_jump(c, 0x9a93d4u); return;
}
__attribute__((noinline)) void fn_009a93d4(X86 *RECOMP_CTX c) {
    {   /* 009a93d4 PUSH 0x9e2900 */
        uint32_t v_ = 0x9e2900u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a93d9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a93deu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a93d9u; recomp_jump(c, 0x9a93deu); return;
}
__attribute__((noinline)) void fn_009a93de(X86 *RECOMP_CTX c) {
    {   /* 009a93de POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a93df RET */
}
__attribute__((noinline)) void fn_009a93e0(X86 *RECOMP_CTX c) {
    {   /* 009a93e0 PUSH 0x40200000 */
        uint32_t v_ = 0x40200000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a93e5 PUSH 0xa152d0 */
        uint32_t v_ = 0xa152d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd328u;  /* 009a93ea MOV ECX,0xadd328 */
    {   /* 009a93ef CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a93f4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a93efu; recomp_jump(c, 0x9a93f4u); return;
}
__attribute__((noinline)) void fn_009a93f4(X86 *RECOMP_CTX c) {
    {   /* 009a93f4 PUSH 0x9e2910 */
        uint32_t v_ = 0x9e2910u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a93f9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a93feu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a93f9u; recomp_jump(c, 0x9a93feu); return;
}
__attribute__((noinline)) void fn_009a93fe(X86 *RECOMP_CTX c) {
    {   /* 009a93fe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a93ff RET */
}
__attribute__((noinline)) void fn_009a9400(X86 *RECOMP_CTX c) {
    {   /* 009a9400 PUSH 0x41f00000 */
        uint32_t v_ = 0x41f00000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9405 PUSH 0xa152e8 */
        uint32_t v_ = 0xa152e8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd4acu;  /* 009a940a MOV ECX,0xadd4ac */
    {   /* 009a940f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a9414u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a940fu; recomp_jump(c, 0x9a9414u); return;
}
__attribute__((noinline)) void fn_009a9414(X86 *RECOMP_CTX c) {
    {   /* 009a9414 PUSH 0x9e2920 */
        uint32_t v_ = 0x9e2920u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9419 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a941eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a9419u; recomp_jump(c, 0x9a941eu); return;
}
__attribute__((noinline)) void fn_009a941e(X86 *RECOMP_CTX c) {
    {   /* 009a941e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a941f RET */
}
__attribute__((noinline)) void fn_009a9420(X86 *RECOMP_CTX c) {
    {   /* 009a9420 PUSH 0x42c80000 */
        uint32_t v_ = 0x42c80000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9425 PUSH 0xa152fc */
        uint32_t v_ = 0xa152fcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd794u;  /* 009a942a MOV ECX,0xadd794 */
    {   /* 009a942f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a9434u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a942fu; recomp_jump(c, 0x9a9434u); return;
}
__attribute__((noinline)) void fn_009a9434(X86 *RECOMP_CTX c) {
    {   /* 009a9434 PUSH 0x9e2930 */
        uint32_t v_ = 0x9e2930u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9439 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a943eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a9439u; recomp_jump(c, 0x9a943eu); return;
}
__attribute__((noinline)) void fn_009a943e(X86 *RECOMP_CTX c) {
    {   /* 009a943e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a943f RET */
}
__attribute__((noinline)) void fn_009a9440(X86 *RECOMP_CTX c) {
    {   /* 009a9440 PUSH 0x41700000 */
        uint32_t v_ = 0x41700000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9445 PUSH 0xa15314 */
        uint32_t v_ = 0xa15314u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd6d0u;  /* 009a944a MOV ECX,0xadd6d0 */
    {   /* 009a944f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a9454u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a944fu; recomp_jump(c, 0x9a9454u); return;
}
__attribute__((noinline)) void fn_009a9454(X86 *RECOMP_CTX c) {
    {   /* 009a9454 PUSH 0x9e2940 */
        uint32_t v_ = 0x9e2940u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9459 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a945eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a9459u; recomp_jump(c, 0x9a945eu); return;
}
__attribute__((noinline)) void fn_009a945e(X86 *RECOMP_CTX c) {
    {   /* 009a945e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a945f RET */
}
__attribute__((noinline)) void fn_009a9460(X86 *RECOMP_CTX c) {
    {   /* 009a9460 PUSH 0x40f00000 */
        uint32_t v_ = 0x40f00000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9465 PUSH 0xa15338 */
        uint32_t v_ = 0xa15338u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd278u;  /* 009a946a MOV ECX,0xadd278 */
    {   /* 009a946f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a9474u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a946fu; recomp_jump(c, 0x9a9474u); return;
}
__attribute__((noinline)) void fn_009a9474(X86 *RECOMP_CTX c) {
    {   /* 009a9474 PUSH 0x9e2950 */
        uint32_t v_ = 0x9e2950u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9479 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a947eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a9479u; recomp_jump(c, 0x9a947eu); return;
}
__attribute__((noinline)) void fn_009a947e(X86 *RECOMP_CTX c) {
    {   /* 009a947e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a947f RET */
}
__attribute__((noinline)) void fn_009a9480(X86 *RECOMP_CTX c) {
    {   /* 009a9480 PUSH 0x40a00000 */
        uint32_t v_ = 0x40a00000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9485 PUSH 0xa1535c */
        uint32_t v_ = 0xa1535cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd3dcu;  /* 009a948a MOV ECX,0xadd3dc */
    {   /* 009a948f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a9494u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a948fu; recomp_jump(c, 0x9a9494u); return;
}
__attribute__((noinline)) void fn_009a9494(X86 *RECOMP_CTX c) {
    {   /* 009a9494 PUSH 0x9e2960 */
        uint32_t v_ = 0x9e2960u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9499 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a949eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a9499u; recomp_jump(c, 0x9a949eu); return;
}
__attribute__((noinline)) void fn_009a949e(X86 *RECOMP_CTX c) {
    {   /* 009a949e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a949f RET */
}
__attribute__((noinline)) void fn_009a94a0(X86 *RECOMP_CTX c) {
    {   /* 009a94a0 PUSH 0xa15390 */
        uint32_t v_ = 0xa15390u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a94a5 PUSH 0xa1537c */
        uint32_t v_ = 0xa1537cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd2e4u;  /* 009a94aa MOV ECX,0xadd2e4 */
    {   /* 009a94af CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a94b4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9a94afu; recomp_jump(c, 0x9a94b4u); return;
}
__attribute__((noinline)) void fn_009a94b4(X86 *RECOMP_CTX c) {
    {   /* 009a94b4 PUSH 0x9e2970 */
        uint32_t v_ = 0x9e2970u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a94b9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a94beu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a94b9u; recomp_jump(c, 0x9a94beu); return;
}
__attribute__((noinline)) void fn_009a94be(X86 *RECOMP_CTX c) {
    {   /* 009a94be POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a94bf RET */
}
__attribute__((noinline)) void fn_009a94c0(X86 *RECOMP_CTX c) {
    {   /* 009a94c0 PUSH 0xa15390 */
        uint32_t v_ = 0xa15390u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a94c5 PUSH 0xa153a8 */
        uint32_t v_ = 0xa153a8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd200u;  /* 009a94ca MOV ECX,0xadd200 */
    {   /* 009a94cf CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a94d4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9a94cfu; recomp_jump(c, 0x9a94d4u); return;
}
__attribute__((noinline)) void fn_009a94d4(X86 *RECOMP_CTX c) {
    {   /* 009a94d4 PUSH 0x9e2980 */
        uint32_t v_ = 0x9e2980u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a94d9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a94deu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a94d9u; recomp_jump(c, 0x9a94deu); return;
}
__attribute__((noinline)) void fn_009a94de(X86 *RECOMP_CTX c) {
    {   /* 009a94de POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a94df RET */
}
__attribute__((noinline)) void fn_009a94e0(X86 *RECOMP_CTX c) {
    {   /* 009a94e0 PUSH 0xa15390 */
        uint32_t v_ = 0xa15390u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a94e5 PUSH 0xa153bc */
        uint32_t v_ = 0xa153bcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd78cu;  /* 009a94ea MOV ECX,0xadd78c */
    {   /* 009a94ef CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a94f4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9a94efu; recomp_jump(c, 0x9a94f4u); return;
}
__attribute__((noinline)) void fn_009a94f4(X86 *RECOMP_CTX c) {
    {   /* 009a94f4 PUSH 0x9e2990 */
        uint32_t v_ = 0x9e2990u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a94f9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a94feu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a94f9u; recomp_jump(c, 0x9a94feu); return;
}
__attribute__((noinline)) void fn_009a94fe(X86 *RECOMP_CTX c) {
    {   /* 009a94fe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a94ff RET */
}
__attribute__((noinline)) void fn_009a9500(X86 *RECOMP_CTX c) {
    {   /* 009a9500 PUSH 0xa15390 */
        uint32_t v_ = 0xa15390u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9505 PUSH 0xa153d0 */
        uint32_t v_ = 0xa153d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd4f0u;  /* 009a950a MOV ECX,0xadd4f0 */
    {   /* 009a950f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a9514u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9a950fu; recomp_jump(c, 0x9a9514u); return;
}
__attribute__((noinline)) void fn_009a9514(X86 *RECOMP_CTX c) {
    {   /* 009a9514 PUSH 0x9e29a0 */
        uint32_t v_ = 0x9e29a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9519 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a951eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a9519u; recomp_jump(c, 0x9a951eu); return;
}
__attribute__((noinline)) void fn_009a951e(X86 *RECOMP_CTX c) {
    {   /* 009a951e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a951f RET */
}
__attribute__((noinline)) void fn_009a9520(X86 *RECOMP_CTX c) {
    {   /* 009a9520 PUSH 0xa15390 */
        uint32_t v_ = 0xa15390u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9525 PUSH 0xa153e4 */
        uint32_t v_ = 0xa153e4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd638u;  /* 009a952a MOV ECX,0xadd638 */
    {   /* 009a952f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a9534u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9a952fu; recomp_jump(c, 0x9a9534u); return;
}
__attribute__((noinline)) void fn_009a9534(X86 *RECOMP_CTX c) {
    {   /* 009a9534 PUSH 0x9e29b0 */
        uint32_t v_ = 0x9e29b0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9539 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a953eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a9539u; recomp_jump(c, 0x9a953eu); return;
}
__attribute__((noinline)) void fn_009a953e(X86 *RECOMP_CTX c) {
    {   /* 009a953e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a953f RET */
}
__attribute__((noinline)) void fn_009a9540(X86 *RECOMP_CTX c) {
    {   /* 009a9540 PUSH 0xa15390 */
        uint32_t v_ = 0xa15390u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9545 PUSH 0xa153f8 */
        uint32_t v_ = 0xa153f8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd284u;  /* 009a954a MOV ECX,0xadd284 */
    {   /* 009a954f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a9554u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9a954fu; recomp_jump(c, 0x9a9554u); return;
}
__attribute__((noinline)) void fn_009a9554(X86 *RECOMP_CTX c) {
    {   /* 009a9554 PUSH 0x9e29c0 */
        uint32_t v_ = 0x9e29c0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9559 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a955eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a9559u; recomp_jump(c, 0x9a955eu); return;
}
__attribute__((noinline)) void fn_009a955e(X86 *RECOMP_CTX c) {
    {   /* 009a955e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a955f RET */
}
__attribute__((noinline)) void fn_009a9560(X86 *RECOMP_CTX c) {
    {   /* 009a9560 PUSH 0xa15390 */
        uint32_t v_ = 0xa15390u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9565 PUSH 0xa1540c */
        uint32_t v_ = 0xa1540cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd610u;  /* 009a956a MOV ECX,0xadd610 */
    {   /* 009a956f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a9574u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9a956fu; recomp_jump(c, 0x9a9574u); return;
}
__attribute__((noinline)) void fn_009a9574(X86 *RECOMP_CTX c) {
    {   /* 009a9574 PUSH 0x9e29d0 */
        uint32_t v_ = 0x9e29d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9579 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a957eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a9579u; recomp_jump(c, 0x9a957eu); return;
}
__attribute__((noinline)) void fn_009a957e(X86 *RECOMP_CTX c) {
    {   /* 009a957e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a957f RET */
}
__attribute__((noinline)) void fn_009a9580(X86 *RECOMP_CTX c) {
    {   /* 009a9580 PUSH 0xa15390 */
        uint32_t v_ = 0xa15390u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9585 PUSH 0xa15420 */
        uint32_t v_ = 0xa15420u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd738u;  /* 009a958a MOV ECX,0xadd738 */
    {   /* 009a958f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a9594u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9a958fu; recomp_jump(c, 0x9a9594u); return;
}
__attribute__((noinline)) void fn_009a9594(X86 *RECOMP_CTX c) {
    {   /* 009a9594 PUSH 0x9e29e0 */
        uint32_t v_ = 0x9e29e0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9599 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a959eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a9599u; recomp_jump(c, 0x9a959eu); return;
}
__attribute__((noinline)) void fn_009a959e(X86 *RECOMP_CTX c) {
    {   /* 009a959e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a959f RET */
}
__attribute__((noinline)) void fn_009a95a0(X86 *RECOMP_CTX c) {
    {   /* 009a95a0 PUSH 0xa15390 */
        uint32_t v_ = 0xa15390u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a95a5 PUSH 0xa15434 */
        uint32_t v_ = 0xa15434u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd378u;  /* 009a95aa MOV ECX,0xadd378 */
    {   /* 009a95af CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a95b4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9a95afu; recomp_jump(c, 0x9a95b4u); return;
}
__attribute__((noinline)) void fn_009a95b4(X86 *RECOMP_CTX c) {
    {   /* 009a95b4 PUSH 0x9e29f0 */
        uint32_t v_ = 0x9e29f0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a95b9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a95beu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a95b9u; recomp_jump(c, 0x9a95beu); return;
}
__attribute__((noinline)) void fn_009a95be(X86 *RECOMP_CTX c) {
    {   /* 009a95be POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a95bf RET */
}
__attribute__((noinline)) void fn_009a95c0(X86 *RECOMP_CTX c) {
    {   /* 009a95c0 PUSH 0xa15390 */
        uint32_t v_ = 0xa15390u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a95c5 PUSH 0xa15448 */
        uint32_t v_ = 0xa15448u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd80cu;  /* 009a95ca MOV ECX,0xadd80c */
    {   /* 009a95cf CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a95d4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9a95cfu; recomp_jump(c, 0x9a95d4u); return;
}
__attribute__((noinline)) void fn_009a95d4(X86 *RECOMP_CTX c) {
    {   /* 009a95d4 PUSH 0x9e2a00 */
        uint32_t v_ = 0x9e2a00u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a95d9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a95deu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a95d9u; recomp_jump(c, 0x9a95deu); return;
}
__attribute__((noinline)) void fn_009a95de(X86 *RECOMP_CTX c) {
    {   /* 009a95de POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a95df RET */
}
__attribute__((noinline)) void fn_009a95e0(X86 *RECOMP_CTX c) {
    {   /* 009a95e0 PUSH 0xa15390 */
        uint32_t v_ = 0xa15390u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a95e5 PUSH 0xa1545c */
        uint32_t v_ = 0xa1545cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd1e0u;  /* 009a95ea MOV ECX,0xadd1e0 */
    {   /* 009a95ef CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a95f4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9a95efu; recomp_jump(c, 0x9a95f4u); return;
}
__attribute__((noinline)) void fn_009a95f4(X86 *RECOMP_CTX c) {
    {   /* 009a95f4 PUSH 0x9e2a10 */
        uint32_t v_ = 0x9e2a10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a95f9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a95feu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a95f9u; recomp_jump(c, 0x9a95feu); return;
}
__attribute__((noinline)) void fn_009a95fe(X86 *RECOMP_CTX c) {
    {   /* 009a95fe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a95ff RET */
}
__attribute__((noinline)) void fn_009a9600(X86 *RECOMP_CTX c) {
    {   /* 009a9600 PUSH 0xa15390 */
        uint32_t v_ = 0xa15390u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9605 PUSH 0xa15470 */
        uint32_t v_ = 0xa15470u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd410u;  /* 009a960a MOV ECX,0xadd410 */
    {   /* 009a960f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a9614u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9a960fu; recomp_jump(c, 0x9a9614u); return;
}
__attribute__((noinline)) void fn_009a9614(X86 *RECOMP_CTX c) {
    {   /* 009a9614 PUSH 0x9e2a20 */
        uint32_t v_ = 0x9e2a20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9619 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a961eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a9619u; recomp_jump(c, 0x9a961eu); return;
}
__attribute__((noinline)) void fn_009a961e(X86 *RECOMP_CTX c) {
    {   /* 009a961e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a961f RET */
}
__attribute__((noinline)) void fn_009a9620(X86 *RECOMP_CTX c) {
    {   /* 009a9620 PUSH 0xa1549c */
        uint32_t v_ = 0xa1549cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9625 PUSH 0xa15484 */
        uint32_t v_ = 0xa15484u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd400u;  /* 009a962a MOV ECX,0xadd400 */
    {   /* 009a962f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a9634u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9a962fu; recomp_jump(c, 0x9a9634u); return;
}
__attribute__((noinline)) void fn_009a9634(X86 *RECOMP_CTX c) {
    {   /* 009a9634 PUSH 0x9e2a30 */
        uint32_t v_ = 0x9e2a30u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9639 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a963eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a9639u; recomp_jump(c, 0x9a963eu); return;
}
__attribute__((noinline)) void fn_009a963e(X86 *RECOMP_CTX c) {
    {   /* 009a963e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a963f RET */
}
__attribute__((noinline)) void fn_009a9640(X86 *RECOMP_CTX c) {
    {   /* 009a9640 PUSH 0xa154cc */
        uint32_t v_ = 0xa154ccu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9645 PUSH 0xa154b4 */
        uint32_t v_ = 0xa154b4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd6f4u;  /* 009a964a MOV ECX,0xadd6f4 */
    {   /* 009a964f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a9654u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9a964fu; recomp_jump(c, 0x9a9654u); return;
}
__attribute__((noinline)) void fn_009a9654(X86 *RECOMP_CTX c) {
    {   /* 009a9654 PUSH 0x9e2a40 */
        uint32_t v_ = 0x9e2a40u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9659 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a965eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a9659u; recomp_jump(c, 0x9a965eu); return;
}
__attribute__((noinline)) void fn_009a965e(X86 *RECOMP_CTX c) {
    {   /* 009a965e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a965f RET */
}
__attribute__((noinline)) void fn_009a9660(X86 *RECOMP_CTX c) {
    {   /* 009a9660 PUSH 0xa15500 */
        uint32_t v_ = 0xa15500u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9665 PUSH 0xa154e8 */
        uint32_t v_ = 0xa154e8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd3ccu;  /* 009a966a MOV ECX,0xadd3cc */
    {   /* 009a966f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a9674u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9a966fu; recomp_jump(c, 0x9a9674u); return;
}
__attribute__((noinline)) void fn_009a9674(X86 *RECOMP_CTX c) {
    {   /* 009a9674 PUSH 0x9e2a50 */
        uint32_t v_ = 0x9e2a50u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9679 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a967eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a9679u; recomp_jump(c, 0x9a967eu); return;
}
__attribute__((noinline)) void fn_009a967e(X86 *RECOMP_CTX c) {
    {   /* 009a967e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a967f RET */
}
__attribute__((noinline)) void fn_009a9680(X86 *RECOMP_CTX c) {
    {   /* 009a9680 PUSH 0xa08fec */
        uint32_t v_ = 0xa08fecu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9685 PUSH 0xa15520 */
        uint32_t v_ = 0xa15520u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd2a8u;  /* 009a968a MOV ECX,0xadd2a8 */
    {   /* 009a968f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a9694u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9a968fu; recomp_jump(c, 0x9a9694u); return;
}
__attribute__((noinline)) void fn_009a9694(X86 *RECOMP_CTX c) {
    {   /* 009a9694 PUSH 0x9e2a60 */
        uint32_t v_ = 0x9e2a60u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9699 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a969eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a9699u; recomp_jump(c, 0x9a969eu); return;
}
__attribute__((noinline)) void fn_009a969e(X86 *RECOMP_CTX c) {
    {   /* 009a969e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a969f RET */
}
__attribute__((noinline)) void fn_009a96a0(X86 *RECOMP_CTX c) {
    {   /* 009a96a0 PUSH 0xa1554c */
        uint32_t v_ = 0xa1554cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a96a5 PUSH 0xa15538 */
        uint32_t v_ = 0xa15538u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd824u;  /* 009a96aa MOV ECX,0xadd824 */
    {   /* 009a96af CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a96b4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9a96afu; recomp_jump(c, 0x9a96b4u); return;
}
__attribute__((noinline)) void fn_009a96b4(X86 *RECOMP_CTX c) {
    {   /* 009a96b4 PUSH 0x9e2a70 */
        uint32_t v_ = 0x9e2a70u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a96b9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a96beu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a96b9u; recomp_jump(c, 0x9a96beu); return;
}
__attribute__((noinline)) void fn_009a96be(X86 *RECOMP_CTX c) {
    {   /* 009a96be POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a96bf RET */
}
__attribute__((noinline)) void fn_009a96c0(X86 *RECOMP_CTX c) {
    {   /* 009a96c0 PUSH 0xa1557c */
        uint32_t v_ = 0xa1557cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a96c5 PUSH 0xa15568 */
        uint32_t v_ = 0xa15568u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd5a0u;  /* 009a96ca MOV ECX,0xadd5a0 */
    {   /* 009a96cf CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a96d4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9a96cfu; recomp_jump(c, 0x9a96d4u); return;
}
__attribute__((noinline)) void fn_009a96d4(X86 *RECOMP_CTX c) {
    {   /* 009a96d4 PUSH 0x9e2a80 */
        uint32_t v_ = 0x9e2a80u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a96d9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a96deu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a96d9u; recomp_jump(c, 0x9a96deu); return;
}
__attribute__((noinline)) void fn_009a96de(X86 *RECOMP_CTX c) {
    {   /* 009a96de POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a96df RET */
}
__attribute__((noinline)) void fn_009a96e0(X86 *RECOMP_CTX c) {
    {   /* 009a96e0 PUSH 0x420c0000 */
        uint32_t v_ = 0x420c0000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a96e5 PUSH 0xa155a0 */
        uint32_t v_ = 0xa155a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd6a8u;  /* 009a96ea MOV ECX,0xadd6a8 */
    {   /* 009a96ef CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a96f4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a96efu; recomp_jump(c, 0x9a96f4u); return;
}
__attribute__((noinline)) void fn_009a96f4(X86 *RECOMP_CTX c) {
    {   /* 009a96f4 PUSH 0x9e2a90 */
        uint32_t v_ = 0x9e2a90u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a96f9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a96feu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a96f9u; recomp_jump(c, 0x9a96feu); return;
}
__attribute__((noinline)) void fn_009a96fe(X86 *RECOMP_CTX c) {
    {   /* 009a96fe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a96ff RET */
}
__attribute__((noinline)) void fn_009a9700(X86 *RECOMP_CTX c) {
    {   /* 009a9700 PUSH 0x42aa0000 */
        uint32_t v_ = 0x42aa0000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9705 PUSH 0xa155b4 */
        uint32_t v_ = 0xa155b4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd2bcu;  /* 009a970a MOV ECX,0xadd2bc */
    {   /* 009a970f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a9714u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a970fu; recomp_jump(c, 0x9a9714u); return;
}
__attribute__((noinline)) void fn_009a9714(X86 *RECOMP_CTX c) {
    {   /* 009a9714 PUSH 0x9e2aa0 */
        uint32_t v_ = 0x9e2aa0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9719 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a971eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a9719u; recomp_jump(c, 0x9a971eu); return;
}
__attribute__((noinline)) void fn_009a971e(X86 *RECOMP_CTX c) {
    {   /* 009a971e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a971f RET */
}
__attribute__((noinline)) void fn_009a9720(X86 *RECOMP_CTX c) {
    {   /* 009a9720 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9722 PUSH 0xa155c8 */
        uint32_t v_ = 0xa155c8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd228u;  /* 009a9727 MOV ECX,0xadd228 */
    {   /* 009a972c CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a9731u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a972cu; recomp_jump(c, 0x9a9731u); return;
}
__attribute__((noinline)) void fn_009a9731(X86 *RECOMP_CTX c) {
    {   /* 009a9731 PUSH 0x9e2ab0 */
        uint32_t v_ = 0x9e2ab0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9736 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a973bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a9736u; recomp_jump(c, 0x9a973bu); return;
}
__attribute__((noinline)) void fn_009a973b(X86 *RECOMP_CTX c) {
    {   /* 009a973b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a973c RET */
}
__attribute__((noinline)) void fn_009a9740(X86 *RECOMP_CTX c) {
    {   /* 009a9740 PUSH 0x42480000 */
        uint32_t v_ = 0x42480000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9745 PUSH 0xa155e0 */
        uint32_t v_ = 0xa155e0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd834u;  /* 009a974a MOV ECX,0xadd834 */
    {   /* 009a974f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a9754u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a974fu; recomp_jump(c, 0x9a9754u); return;
}
__attribute__((noinline)) void fn_009a9754(X86 *RECOMP_CTX c) {
    {   /* 009a9754 PUSH 0x9e2ac0 */
        uint32_t v_ = 0x9e2ac0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9759 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a975eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a9759u; recomp_jump(c, 0x9a975eu); return;
}
__attribute__((noinline)) void fn_009a975e(X86 *RECOMP_CTX c) {
    {   /* 009a975e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a975f RET */
}
__attribute__((noinline)) void fn_009a9760(X86 *RECOMP_CTX c) {
    {   /* 009a9760 PUSH 0x5 */
        uint32_t v_ = 0x5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9762 PUSH 0xa155f8 */
        uint32_t v_ = 0xa155f8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd640u;  /* 009a9767 MOV ECX,0xadd640 */
    {   /* 009a976c CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a9771u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x9a976cu; recomp_jump(c, 0x9a9771u); return;
}
__attribute__((noinline)) void fn_009a9771(X86 *RECOMP_CTX c) {
    {   /* 009a9771 PUSH 0x9e2ad0 */
        uint32_t v_ = 0x9e2ad0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9776 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a977bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a9776u; recomp_jump(c, 0x9a977bu); return;
}
__attribute__((noinline)) void fn_009a977b(X86 *RECOMP_CTX c) {
    {   /* 009a977b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a977c RET */
}
__attribute__((noinline)) void fn_009a9780(X86 *RECOMP_CTX c) {
    {   /* 009a9780 PUSH 0xa15628 */
        uint32_t v_ = 0xa15628u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9785 PUSH 0xa15610 */
        uint32_t v_ = 0xa15610u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd76cu;  /* 009a978a MOV ECX,0xadd76c */
    {   /* 009a978f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a9794u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9a978fu; recomp_jump(c, 0x9a9794u); return;
}
__attribute__((noinline)) void fn_009a9794(X86 *RECOMP_CTX c) {
    {   /* 009a9794 PUSH 0x9e2ae0 */
        uint32_t v_ = 0x9e2ae0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9799 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a979eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a9799u; recomp_jump(c, 0x9a979eu); return;
}
__attribute__((noinline)) void fn_009a979e(X86 *RECOMP_CTX c) {
    {   /* 009a979e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a979f RET */
}
__attribute__((noinline)) void fn_009a97a0(X86 *RECOMP_CTX c) {
    {   /* 009a97a0 PUSH 0x64 */
        uint32_t v_ = 0x64u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a97a2 PUSH 0xa15644 */
        uint32_t v_ = 0xa15644u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd2fcu;  /* 009a97a7 MOV ECX,0xadd2fc */
    {   /* 009a97ac CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a97b1u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x9a97acu; recomp_jump(c, 0x9a97b1u); return;
}
__attribute__((noinline)) void fn_009a97b1(X86 *RECOMP_CTX c) {
    {   /* 009a97b1 PUSH 0x9e2af0 */
        uint32_t v_ = 0x9e2af0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a97b6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a97bbu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a97b6u; recomp_jump(c, 0x9a97bbu); return;
}
__attribute__((noinline)) void fn_009a97bb(X86 *RECOMP_CTX c) {
    {   /* 009a97bb POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a97bc RET */
}
__attribute__((noinline)) void fn_009a97c0(X86 *RECOMP_CTX c) {
    {   /* 009a97c0 PUSH 0x3f666666 */
        uint32_t v_ = 0x3f666666u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a97c5 PUSH 0xa15660 */
        uint32_t v_ = 0xa15660u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd740u;  /* 009a97ca MOV ECX,0xadd740 */
    {   /* 009a97cf CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a97d4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a97cfu; recomp_jump(c, 0x9a97d4u); return;
}
__attribute__((noinline)) void fn_009a97d4(X86 *RECOMP_CTX c) {
    {   /* 009a97d4 PUSH 0x9e2b00 */
        uint32_t v_ = 0x9e2b00u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a97d9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a97deu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a97d9u; recomp_jump(c, 0x9a97deu); return;
}
__attribute__((noinline)) void fn_009a97de(X86 *RECOMP_CTX c) {
    {   /* 009a97de POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a97df RET */
}
__attribute__((noinline)) void fn_009a97e0(X86 *RECOMP_CTX c) {
    {   /* 009a97e0 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a97e5 PUSH 0xa15688 */
        uint32_t v_ = 0xa15688u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd6b0u;  /* 009a97ea MOV ECX,0xadd6b0 */
    {   /* 009a97ef CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a97f4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a97efu; recomp_jump(c, 0x9a97f4u); return;
}
__attribute__((noinline)) void fn_009a97f4(X86 *RECOMP_CTX c) {
    {   /* 009a97f4 PUSH 0x9e2b10 */
        uint32_t v_ = 0x9e2b10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a97f9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a97feu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a97f9u; recomp_jump(c, 0x9a97feu); return;
}
__attribute__((noinline)) void fn_009a97fe(X86 *RECOMP_CTX c) {
    {   /* 009a97fe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a97ff RET */
}
__attribute__((noinline)) void fn_009a9800(X86 *RECOMP_CTX c) {
    {   /* 009a9800 PUSH 0x5 */
        uint32_t v_ = 0x5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9802 PUSH 0xa156ac */
        uint32_t v_ = 0xa156acu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd4e0u;  /* 009a9807 MOV ECX,0xadd4e0 */
    {   /* 009a980c CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a9811u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x9a980cu; recomp_jump(c, 0x9a9811u); return;
}
__attribute__((noinline)) void fn_009a9811(X86 *RECOMP_CTX c) {
    {   /* 009a9811 PUSH 0x9e2b20 */
        uint32_t v_ = 0x9e2b20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9816 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a981bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a9816u; recomp_jump(c, 0x9a981bu); return;
}
__attribute__((noinline)) void fn_009a981b(X86 *RECOMP_CTX c) {
    {   /* 009a981b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a981c RET */
}
__attribute__((noinline)) void fn_009a9820(X86 *RECOMP_CTX c) {
    {   /* 009a9820 PUSH 0x5 */
        uint32_t v_ = 0x5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9822 PUSH 0xa156c4 */
        uint32_t v_ = 0xa156c4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd6ecu;  /* 009a9827 MOV ECX,0xadd6ec */
    {   /* 009a982c CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a9831u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x9a982cu; recomp_jump(c, 0x9a9831u); return;
}
__attribute__((noinline)) void fn_009a9831(X86 *RECOMP_CTX c) {
    {   /* 009a9831 PUSH 0x9e2b30 */
        uint32_t v_ = 0x9e2b30u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9836 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a983bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a9836u; recomp_jump(c, 0x9a983bu); return;
}
__attribute__((noinline)) void fn_009a983b(X86 *RECOMP_CTX c) {
    {   /* 009a983b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a983c RET */
}
__attribute__((noinline)) void fn_009a9840(X86 *RECOMP_CTX c) {
    {   /* 009a9840 PUSH 0x5 */
        uint32_t v_ = 0x5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9842 PUSH 0xa156dc */
        uint32_t v_ = 0xa156dcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd198u;  /* 009a9847 MOV ECX,0xadd198 */
    {   /* 009a984c CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a9851u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x9a984cu; recomp_jump(c, 0x9a9851u); return;
}
__attribute__((noinline)) void fn_009a9851(X86 *RECOMP_CTX c) {
    {   /* 009a9851 PUSH 0x9e2b40 */
        uint32_t v_ = 0x9e2b40u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9856 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a985bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a9856u; recomp_jump(c, 0x9a985bu); return;
}
__attribute__((noinline)) void fn_009a985b(X86 *RECOMP_CTX c) {
    {   /* 009a985b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a985c RET */
}
__attribute__((noinline)) void fn_009a9860(X86 *RECOMP_CTX c) {
    {   /* 009a9860 PUSH 0x5 */
        uint32_t v_ = 0x5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9862 PUSH 0xa156f4 */
        uint32_t v_ = 0xa156f4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd82cu;  /* 009a9867 MOV ECX,0xadd82c */
    {   /* 009a986c CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a9871u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x9a986cu; recomp_jump(c, 0x9a9871u); return;
}
__attribute__((noinline)) void fn_009a9871(X86 *RECOMP_CTX c) {
    {   /* 009a9871 PUSH 0x9e2b50 */
        uint32_t v_ = 0x9e2b50u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9876 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a987bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a9876u; recomp_jump(c, 0x9a987bu); return;
}
__attribute__((noinline)) void fn_009a987b(X86 *RECOMP_CTX c) {
    {   /* 009a987b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a987c RET */
}
__attribute__((noinline)) void fn_009a9880(X86 *RECOMP_CTX c) {
    {   /* 009a9880 PUSH 0x5 */
        uint32_t v_ = 0x5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9882 PUSH 0xa15714 */
        uint32_t v_ = 0xa15714u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd244u;  /* 009a9887 MOV ECX,0xadd244 */
    {   /* 009a988c CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a9891u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x9a988cu; recomp_jump(c, 0x9a9891u); return;
}
__attribute__((noinline)) void fn_009a9891(X86 *RECOMP_CTX c) {
    {   /* 009a9891 PUSH 0x9e2b60 */
        uint32_t v_ = 0x9e2b60u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9896 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a989bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a9896u; recomp_jump(c, 0x9a989bu); return;
}
__attribute__((noinline)) void fn_009a989b(X86 *RECOMP_CTX c) {
    {   /* 009a989b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a989c RET */
}
__attribute__((noinline)) void fn_009a98a0(X86 *RECOMP_CTX c) {
    {   /* 009a98a0 PUSH 0x19 */
        uint32_t v_ = 0x19u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a98a2 PUSH 0xa15730 */
        uint32_t v_ = 0xa15730u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd7c4u;  /* 009a98a7 MOV ECX,0xadd7c4 */
    {   /* 009a98ac CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a98b1u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x9a98acu; recomp_jump(c, 0x9a98b1u); return;
}
__attribute__((noinline)) void fn_009a98b1(X86 *RECOMP_CTX c) {
    {   /* 009a98b1 PUSH 0x9e2b70 */
        uint32_t v_ = 0x9e2b70u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a98b6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a98bbu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a98b6u; recomp_jump(c, 0x9a98bbu); return;
}
__attribute__((noinline)) void fn_009a98bb(X86 *RECOMP_CTX c) {
    {   /* 009a98bb POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a98bc RET */
}
__attribute__((noinline)) void fn_009a98c0(X86 *RECOMP_CTX c) {
    {   /* 009a98c0 PUSH 0x3fc00000 */
        uint32_t v_ = 0x3fc00000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a98c5 PUSH 0xa15754 */
        uint32_t v_ = 0xa15754u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd648u;  /* 009a98ca MOV ECX,0xadd648 */
    {   /* 009a98cf CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a98d4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a98cfu; recomp_jump(c, 0x9a98d4u); return;
}
__attribute__((noinline)) void fn_009a98d4(X86 *RECOMP_CTX c) {
    {   /* 009a98d4 PUSH 0x9e2b80 */
        uint32_t v_ = 0x9e2b80u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a98d9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a98deu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a98d9u; recomp_jump(c, 0x9a98deu); return;
}
__attribute__((noinline)) void fn_009a98de(X86 *RECOMP_CTX c) {
    {   /* 009a98de POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a98df RET */
}
__attribute__((noinline)) void fn_009a98e0(X86 *RECOMP_CTX c) {
    {   /* 009a98e0 PUSH 0x5 */
        uint32_t v_ = 0x5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a98e2 PUSH 0xa15774 */
        uint32_t v_ = 0xa15774u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd750u;  /* 009a98e7 MOV ECX,0xadd750 */
    {   /* 009a98ec CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a98f1u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x9a98ecu; recomp_jump(c, 0x9a98f1u); return;
}
__attribute__((noinline)) void fn_009a98f1(X86 *RECOMP_CTX c) {
    {   /* 009a98f1 PUSH 0x9e2b90 */
        uint32_t v_ = 0x9e2b90u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a98f6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a98fbu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a98f6u; recomp_jump(c, 0x9a98fbu); return;
}
__attribute__((noinline)) void fn_009a98fb(X86 *RECOMP_CTX c) {
    {   /* 009a98fb POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a98fc RET */
}
__attribute__((noinline)) void fn_009a9900(X86 *RECOMP_CTX c) {
    {   /* 009a9900 PUSH 0x40000000 */
        uint32_t v_ = 0x40000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9905 PUSH 0xa15790 */
        uint32_t v_ = 0xa15790u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd258u;  /* 009a990a MOV ECX,0xadd258 */
    {   /* 009a990f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a9914u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a990fu; recomp_jump(c, 0x9a9914u); return;
}
__attribute__((noinline)) void fn_009a9914(X86 *RECOMP_CTX c) {
    {   /* 009a9914 PUSH 0x9e2ba0 */
        uint32_t v_ = 0x9e2ba0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9919 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a991eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a9919u; recomp_jump(c, 0x9a991eu); return;
}
__attribute__((noinline)) void fn_009a991e(X86 *RECOMP_CTX c) {
    {   /* 009a991e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a991f RET */
}
__attribute__((noinline)) void fn_009a9920(X86 *RECOMP_CTX c) {
    {   /* 009a9920 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9922 PUSH 0xa157b0 */
        uint32_t v_ = 0xa157b0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd448u;  /* 009a9927 MOV ECX,0xadd448 */
    {   /* 009a992c CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a9931u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x9a992cu; recomp_jump(c, 0x9a9931u); return;
}
__attribute__((noinline)) void fn_009a9931(X86 *RECOMP_CTX c) {
    {   /* 009a9931 PUSH 0x9e2bb0 */
        uint32_t v_ = 0x9e2bb0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9936 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a993bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a9936u; recomp_jump(c, 0x9a993bu); return;
}
__attribute__((noinline)) void fn_009a993b(X86 *RECOMP_CTX c) {
    {   /* 009a993b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a993c RET */
}
__attribute__((noinline)) void fn_009a9940(X86 *RECOMP_CTX c) {
    {   /* 009a9940 PUSH 0x3e800000 */
        uint32_t v_ = 0x3e800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9945 PUSH 0xa157d0 */
        uint32_t v_ = 0xa157d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd260u;  /* 009a994a MOV ECX,0xadd260 */
    {   /* 009a994f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a9954u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a994fu; recomp_jump(c, 0x9a9954u); return;
}
__attribute__((noinline)) void fn_009a9954(X86 *RECOMP_CTX c) {
    {   /* 009a9954 PUSH 0x9e2bc0 */
        uint32_t v_ = 0x9e2bc0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9959 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a995eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a9959u; recomp_jump(c, 0x9a995eu); return;
}
__attribute__((noinline)) void fn_009a995e(X86 *RECOMP_CTX c) {
    {   /* 009a995e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a995f RET */
}
__attribute__((noinline)) void fn_009a9960(X86 *RECOMP_CTX c) {
    {   /* 009a9960 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9965 PUSH 0xa157e8 */
        uint32_t v_ = 0xa157e8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd39cu;  /* 009a996a MOV ECX,0xadd39c */
    {   /* 009a996f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a9974u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a996fu; recomp_jump(c, 0x9a9974u); return;
}
__attribute__((noinline)) void fn_009a9974(X86 *RECOMP_CTX c) {
    {   /* 009a9974 PUSH 0x9e2bd0 */
        uint32_t v_ = 0x9e2bd0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9979 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a997eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a9979u; recomp_jump(c, 0x9a997eu); return;
}
__attribute__((noinline)) void fn_009a997e(X86 *RECOMP_CTX c) {
    {   /* 009a997e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a997f RET */
}
__attribute__((noinline)) void fn_009a9980(X86 *RECOMP_CTX c) {
    {   /* 009a9980 PUSH 0x40400000 */
        uint32_t v_ = 0x40400000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9985 PUSH 0xa15804 */
        uint32_t v_ = 0xa15804u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd7dcu;  /* 009a998a MOV ECX,0xadd7dc */
    {   /* 009a998f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a9994u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a998fu; recomp_jump(c, 0x9a9994u); return;
}
__attribute__((noinline)) void fn_009a9994(X86 *RECOMP_CTX c) {
    {   /* 009a9994 PUSH 0x9e2be0 */
        uint32_t v_ = 0x9e2be0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9999 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a999eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a9999u; recomp_jump(c, 0x9a999eu); return;
}
__attribute__((noinline)) void fn_009a999e(X86 *RECOMP_CTX c) {
    {   /* 009a999e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a999f RET */
}
__attribute__((noinline)) void fn_009a99a0(X86 *RECOMP_CTX c) {
    {   /* 009a99a0 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a99a5 PUSH 0xa15820 */
        uint32_t v_ = 0xa15820u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd450u;  /* 009a99aa MOV ECX,0xadd450 */
    {   /* 009a99af CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a99b4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a99afu; recomp_jump(c, 0x9a99b4u); return;
}
__attribute__((noinline)) void fn_009a99b4(X86 *RECOMP_CTX c) {
    {   /* 009a99b4 PUSH 0x9e2bf0 */
        uint32_t v_ = 0x9e2bf0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a99b9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a99beu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a99b9u; recomp_jump(c, 0x9a99beu); return;
}
__attribute__((noinline)) void fn_009a99be(X86 *RECOMP_CTX c) {
    {   /* 009a99be POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a99bf RET */
}
__attribute__((noinline)) void fn_009a99c0(X86 *RECOMP_CTX c) {
    {   /* 009a99c0 PUSH 0x40400000 */
        uint32_t v_ = 0x40400000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a99c5 PUSH 0xa15838 */
        uint32_t v_ = 0xa15838u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd804u;  /* 009a99ca MOV ECX,0xadd804 */
    {   /* 009a99cf CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a99d4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a99cfu; recomp_jump(c, 0x9a99d4u); return;
}
__attribute__((noinline)) void fn_009a99d4(X86 *RECOMP_CTX c) {
    {   /* 009a99d4 PUSH 0x9e2c00 */
        uint32_t v_ = 0x9e2c00u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a99d9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a99deu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a99d9u; recomp_jump(c, 0x9a99deu); return;
}
__attribute__((noinline)) void fn_009a99de(X86 *RECOMP_CTX c) {
    {   /* 009a99de POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a99df RET */
}
__attribute__((noinline)) void fn_009a99e0(X86 *RECOMP_CTX c) {
    {   /* 009a99e0 PUSH 0x40c00000 */
        uint32_t v_ = 0x40c00000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a99e5 PUSH 0xa15854 */
        uint32_t v_ = 0xa15854u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd5d0u;  /* 009a99ea MOV ECX,0xadd5d0 */
    {   /* 009a99ef CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a99f4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a99efu; recomp_jump(c, 0x9a99f4u); return;
}
__attribute__((noinline)) void fn_009a99f4(X86 *RECOMP_CTX c) {
    {   /* 009a99f4 PUSH 0x9e2c10 */
        uint32_t v_ = 0x9e2c10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a99f9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a99feu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a99f9u; recomp_jump(c, 0x9a99feu); return;
}
__attribute__((noinline)) void fn_009a99fe(X86 *RECOMP_CTX c) {
    {   /* 009a99fe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a99ff RET */
}
__attribute__((noinline)) void fn_009a9a00(X86 *RECOMP_CTX c) {
    {   /* 009a9a00 PUSH 0x40c00000 */
        uint32_t v_ = 0x40c00000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9a05 PUSH 0xa15868 */
        uint32_t v_ = 0xa15868u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd340u;  /* 009a9a0a MOV ECX,0xadd340 */
    {   /* 009a9a0f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a9a14u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a9a0fu; recomp_jump(c, 0x9a9a14u); return;
}
__attribute__((noinline)) void fn_009a9a14(X86 *RECOMP_CTX c) {
    {   /* 009a9a14 PUSH 0x9e2c20 */
        uint32_t v_ = 0x9e2c20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9a19 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a9a1eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a9a19u; recomp_jump(c, 0x9a9a1eu); return;
}
__attribute__((noinline)) void fn_009a9a1e(X86 *RECOMP_CTX c) {
    {   /* 009a9a1e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a9a1f RET */
}
__attribute__((noinline)) void fn_009a9a20(X86 *RECOMP_CTX c) {
    {   /* 009a9a20 PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9a22 PUSH 0xa15884 */
        uint32_t v_ = 0xa15884u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd168u;  /* 009a9a27 MOV ECX,0xadd168 */
    {   /* 009a9a2c CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a9a31u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x9a9a2cu; recomp_jump(c, 0x9a9a31u); return;
}
__attribute__((noinline)) void fn_009a9a31(X86 *RECOMP_CTX c) {
    {   /* 009a9a31 PUSH 0x9e2c30 */
        uint32_t v_ = 0x9e2c30u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9a36 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a9a3bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a9a36u; recomp_jump(c, 0x9a9a3bu); return;
}
__attribute__((noinline)) void fn_009a9a3b(X86 *RECOMP_CTX c) {
    {   /* 009a9a3b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a9a3c RET */
}
__attribute__((noinline)) void fn_009a9a40(X86 *RECOMP_CTX c) {
    {   /* 009a9a40 PUSH 0x43af0000 */
        uint32_t v_ = 0x43af0000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9a45 PUSH 0xa158a0 */
        uint32_t v_ = 0xa158a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd7ccu;  /* 009a9a4a MOV ECX,0xadd7cc */
    {   /* 009a9a4f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a9a54u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a9a4fu; recomp_jump(c, 0x9a9a54u); return;
}
__attribute__((noinline)) void fn_009a9a54(X86 *RECOMP_CTX c) {
    {   /* 009a9a54 PUSH 0x9e2c40 */
        uint32_t v_ = 0x9e2c40u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9a59 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a9a5eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a9a59u; recomp_jump(c, 0x9a9a5eu); return;
}
__attribute__((noinline)) void fn_009a9a5e(X86 *RECOMP_CTX c) {
    {   /* 009a9a5e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a9a5f RET */
}
__attribute__((noinline)) void fn_009a9a60(X86 *RECOMP_CTX c) {
    {   /* 009a9a60 PUSH 0x3e800000 */
        uint32_t v_ = 0x3e800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9a65 PUSH 0xa158c4 */
        uint32_t v_ = 0xa158c4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd1d0u;  /* 009a9a6a MOV ECX,0xadd1d0 */
    {   /* 009a9a6f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a9a74u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a9a6fu; recomp_jump(c, 0x9a9a74u); return;
}
__attribute__((noinline)) void fn_009a9a74(X86 *RECOMP_CTX c) {
    {   /* 009a9a74 PUSH 0x9e2c50 */
        uint32_t v_ = 0x9e2c50u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9a79 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a9a7eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a9a79u; recomp_jump(c, 0x9a9a7eu); return;
}
__attribute__((noinline)) void fn_009a9a7e(X86 *RECOMP_CTX c) {
    {   /* 009a9a7e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a9a7f RET */
}
__attribute__((noinline)) void fn_009a9a80(X86 *RECOMP_CTX c) {
    {   /* 009a9a80 PUSH 0x42400000 */
        uint32_t v_ = 0x42400000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9a85 PUSH 0xa158ec */
        uint32_t v_ = 0xa158ecu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd720u;  /* 009a9a8a MOV ECX,0xadd720 */
    {   /* 009a9a8f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a9a94u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a9a8fu; recomp_jump(c, 0x9a9a94u); return;
}
__attribute__((noinline)) void fn_009a9a94(X86 *RECOMP_CTX c) {
    {   /* 009a9a94 PUSH 0x9e2c60 */
        uint32_t v_ = 0x9e2c60u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9a99 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a9a9eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a9a99u; recomp_jump(c, 0x9a9a9eu); return;
}
__attribute__((noinline)) void fn_009a9a9e(X86 *RECOMP_CTX c) {
    {   /* 009a9a9e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a9a9f RET */
}
__attribute__((noinline)) void fn_009a9aa0(X86 *RECOMP_CTX c) {
    {   /* 009a9aa0 PUSH 0x1e */
        uint32_t v_ = 0x1eu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9aa2 PUSH 0xa15914 */
        uint32_t v_ = 0xa15914u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd188u;  /* 009a9aa7 MOV ECX,0xadd188 */
    {   /* 009a9aac CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a9ab1u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x9a9aacu; recomp_jump(c, 0x9a9ab1u); return;
}
__attribute__((noinline)) void fn_009a9ab1(X86 *RECOMP_CTX c) {
    {   /* 009a9ab1 PUSH 0x9e2c70 */
        uint32_t v_ = 0x9e2c70u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9ab6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a9abbu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a9ab6u; recomp_jump(c, 0x9a9abbu); return;
}
__attribute__((noinline)) void fn_009a9abb(X86 *RECOMP_CTX c) {
    {   /* 009a9abb POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a9abc RET */
}
__attribute__((noinline)) void fn_009a9ac0(X86 *RECOMP_CTX c) {
    {   /* 009a9ac0 PUSH 0x1e */
        uint32_t v_ = 0x1eu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9ac2 PUSH 0xa15938 */
        uint32_t v_ = 0xa15938u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd764u;  /* 009a9ac7 MOV ECX,0xadd764 */
    {   /* 009a9acc CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a9ad1u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x9a9accu; recomp_jump(c, 0x9a9ad1u); return;
}
__attribute__((noinline)) void fn_009a9ad1(X86 *RECOMP_CTX c) {
    {   /* 009a9ad1 PUSH 0x9e2c80 */
        uint32_t v_ = 0x9e2c80u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9ad6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a9adbu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a9ad6u; recomp_jump(c, 0x9a9adbu); return;
}
__attribute__((noinline)) void fn_009a9adb(X86 *RECOMP_CTX c) {
    {   /* 009a9adb POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a9adc RET */
}
__attribute__((noinline)) void fn_009a9ae0(X86 *RECOMP_CTX c) {
    {   /* 009a9ae0 PUSH 0x1e */
        uint32_t v_ = 0x1eu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9ae2 PUSH 0xa1595c */
        uint32_t v_ = 0xa1595cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd660u;  /* 009a9ae7 MOV ECX,0xadd660 */
    {   /* 009a9aec CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a9af1u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x9a9aecu; recomp_jump(c, 0x9a9af1u); return;
}
__attribute__((noinline)) void fn_009a9af1(X86 *RECOMP_CTX c) {
    {   /* 009a9af1 PUSH 0x9e2c90 */
        uint32_t v_ = 0x9e2c90u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9af6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a9afbu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a9af6u; recomp_jump(c, 0x9a9afbu); return;
}
__attribute__((noinline)) void fn_009a9afb(X86 *RECOMP_CTX c) {
    {   /* 009a9afb POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a9afc RET */
}
__attribute__((noinline)) void fn_009a9b00(X86 *RECOMP_CTX c) {
    {   /* 009a9b00 PUSH 0x40400000 */
        uint32_t v_ = 0x40400000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9b05 PUSH 0xa15980 */
        uint32_t v_ = 0xa15980u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd268u;  /* 009a9b0a MOV ECX,0xadd268 */
    {   /* 009a9b0f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a9b14u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a9b0fu; recomp_jump(c, 0x9a9b14u); return;
}
__attribute__((noinline)) void fn_009a9b14(X86 *RECOMP_CTX c) {
    {   /* 009a9b14 PUSH 0x9e2ca0 */
        uint32_t v_ = 0x9e2ca0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9b19 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a9b1eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a9b19u; recomp_jump(c, 0x9a9b1eu); return;
}
__attribute__((noinline)) void fn_009a9b1e(X86 *RECOMP_CTX c) {
    {   /* 009a9b1e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a9b1f RET */
}
__attribute__((noinline)) void fn_009a9b20(X86 *RECOMP_CTX c) {
    {   /* 009a9b20 PUSH -0x32 */
        uint32_t v_ = 0xffffffceu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9b22 PUSH 0xa15990 */
        uint32_t v_ = 0xa15990u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd348u;  /* 009a9b27 MOV ECX,0xadd348 */
    {   /* 009a9b2c CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a9b31u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x9a9b2cu; recomp_jump(c, 0x9a9b31u); return;
}
__attribute__((noinline)) void fn_009a9b31(X86 *RECOMP_CTX c) {
    {   /* 009a9b31 PUSH 0x9e2cb0 */
        uint32_t v_ = 0x9e2cb0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9b36 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a9b3bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a9b36u; recomp_jump(c, 0x9a9b3bu); return;
}
__attribute__((noinline)) void fn_009a9b3b(X86 *RECOMP_CTX c) {
    {   /* 009a9b3b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a9b3c RET */
}
__attribute__((noinline)) void fn_009a9b40(X86 *RECOMP_CTX c) {
    {   /* 009a9b40 PUSH 0xa159bc */
        uint32_t v_ = 0xa159bcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9b45 PUSH 0xa159a8 */
        uint32_t v_ = 0xa159a8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd48cu;  /* 009a9b4a MOV ECX,0xadd48c */
    {   /* 009a9b4f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a9b54u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9a9b4fu; recomp_jump(c, 0x9a9b54u); return;
}
__attribute__((noinline)) void fn_009a9b54(X86 *RECOMP_CTX c) {
    {   /* 009a9b54 PUSH 0x9e2cc0 */
        uint32_t v_ = 0x9e2cc0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9b59 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a9b5eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a9b59u; recomp_jump(c, 0x9a9b5eu); return;
}
__attribute__((noinline)) void fn_009a9b5e(X86 *RECOMP_CTX c) {
    {   /* 009a9b5e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a9b5f RET */
}
__attribute__((noinline)) void fn_009a9b60(X86 *RECOMP_CTX c) {
    {   /* 009a9b60 PUSH 0xa159f4 */
        uint32_t v_ = 0xa159f4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9b65 PUSH 0xa159dc */
        uint32_t v_ = 0xa159dcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd420u;  /* 009a9b6a MOV ECX,0xadd420 */
    {   /* 009a9b6f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a9b74u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9a9b6fu; recomp_jump(c, 0x9a9b74u); return;
}
__attribute__((noinline)) void fn_009a9b74(X86 *RECOMP_CTX c) {
    {   /* 009a9b74 PUSH 0x9e2cd0 */
        uint32_t v_ = 0x9e2cd0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9b79 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a9b7eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a9b79u; recomp_jump(c, 0x9a9b7eu); return;
}
__attribute__((noinline)) void fn_009a9b7e(X86 *RECOMP_CTX c) {
    {   /* 009a9b7e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a9b7f RET */
}
__attribute__((noinline)) void fn_009a9b80(X86 *RECOMP_CTX c) {
    {   /* 009a9b80 PUSH 0x3dcccccd */
        uint32_t v_ = 0x3dcccccdu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9b85 PUSH 0xa15a20 */
        uint32_t v_ = 0xa15a20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd178u;  /* 009a9b8a MOV ECX,0xadd178 */
    {   /* 009a9b8f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a9b94u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a9b8fu; recomp_jump(c, 0x9a9b94u); return;
}
__attribute__((noinline)) void fn_009a9b94(X86 *RECOMP_CTX c) {
    {   /* 009a9b94 PUSH 0x9e2ce0 */
        uint32_t v_ = 0x9e2ce0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9b99 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a9b9eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a9b99u; recomp_jump(c, 0x9a9b9eu); return;
}
__attribute__((noinline)) void fn_009a9b9e(X86 *RECOMP_CTX c) {
    {   /* 009a9b9e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a9b9f RET */
}
__attribute__((noinline)) void fn_009a9ba0(X86 *RECOMP_CTX c) {
    {   /* 009a9ba0 PUSH 0x42c80000 */
        uint32_t v_ = 0x42c80000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9ba5 PUSH 0xa15a38 */
        uint32_t v_ = 0xa15a38u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd650u;  /* 009a9baa MOV ECX,0xadd650 */
    {   /* 009a9baf CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a9bb4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a9bafu; recomp_jump(c, 0x9a9bb4u); return;
}
__attribute__((noinline)) void fn_009a9bb4(X86 *RECOMP_CTX c) {
    {   /* 009a9bb4 PUSH 0x9e2cf0 */
        uint32_t v_ = 0x9e2cf0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9bb9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a9bbeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a9bb9u; recomp_jump(c, 0x9a9bbeu); return;
}
__attribute__((noinline)) void fn_009a9bbe(X86 *RECOMP_CTX c) {
    {   /* 009a9bbe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a9bbf RET */
}
__attribute__((noinline)) void fn_009a9bc0(X86 *RECOMP_CTX c) {
    {   /* 009a9bc0 PUSH 0x3f000000 */
        uint32_t v_ = 0x3f000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9bc5 PUSH 0xa15a54 */
        uint32_t v_ = 0xa15a54u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd170u;  /* 009a9bca MOV ECX,0xadd170 */
    {   /* 009a9bcf CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a9bd4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a9bcfu; recomp_jump(c, 0x9a9bd4u); return;
}
__attribute__((noinline)) void fn_009a9bd4(X86 *RECOMP_CTX c) {
    {   /* 009a9bd4 PUSH 0x9e2d00 */
        uint32_t v_ = 0x9e2d00u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9bd9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a9bdeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a9bd9u; recomp_jump(c, 0x9a9bdeu); return;
}
__attribute__((noinline)) void fn_009a9bde(X86 *RECOMP_CTX c) {
    {   /* 009a9bde POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a9bdf RET */
}
__attribute__((noinline)) void fn_009a9be0(X86 *RECOMP_CTX c) {
    {   /* 009a9be0 PUSH 0x43c80000 */
        uint32_t v_ = 0x43c80000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9be5 PUSH 0xa15a68 */
        uint32_t v_ = 0xa15a68u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd294u;  /* 009a9bea MOV ECX,0xadd294 */
    {   /* 009a9bef CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a9bf4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a9befu; recomp_jump(c, 0x9a9bf4u); return;
}
__attribute__((noinline)) void fn_009a9bf4(X86 *RECOMP_CTX c) {
    {   /* 009a9bf4 PUSH 0x9e2d10 */
        uint32_t v_ = 0x9e2d10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9bf9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a9bfeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a9bf9u; recomp_jump(c, 0x9a9bfeu); return;
}
__attribute__((noinline)) void fn_009a9bfe(X86 *RECOMP_CTX c) {
    {   /* 009a9bfe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a9bff RET */
}
__attribute__((noinline)) void fn_009a9c00(X86 *RECOMP_CTX c) {
    {   /* 009a9c00 PUSH 0x42900000 */
        uint32_t v_ = 0x42900000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9c05 PUSH 0xa15a7c */
        uint32_t v_ = 0xa15a7cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd6b8u;  /* 009a9c0a MOV ECX,0xadd6b8 */
    {   /* 009a9c0f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a9c14u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a9c0fu; recomp_jump(c, 0x9a9c14u); return;
}
__attribute__((noinline)) void fn_009a9c14(X86 *RECOMP_CTX c) {
    {   /* 009a9c14 PUSH 0x9e2d20 */
        uint32_t v_ = 0x9e2d20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9c19 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a9c1eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a9c19u; recomp_jump(c, 0x9a9c1eu); return;
}
__attribute__((noinline)) void fn_009a9c1e(X86 *RECOMP_CTX c) {
    {   /* 009a9c1e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a9c1f RET */
}
__attribute__((noinline)) void fn_009a9c20(X86 *RECOMP_CTX c) {
    {   /* 009a9c20 PUSH 0x42400000 */
        uint32_t v_ = 0x42400000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9c25 PUSH 0xa15a98 */
        uint32_t v_ = 0xa15a98u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd460u;  /* 009a9c2a MOV ECX,0xadd460 */
    {   /* 009a9c2f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a9c34u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a9c2fu; recomp_jump(c, 0x9a9c34u); return;
}
__attribute__((noinline)) void fn_009a9c34(X86 *RECOMP_CTX c) {
    {   /* 009a9c34 PUSH 0x9e2d30 */
        uint32_t v_ = 0x9e2d30u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9c39 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a9c3eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a9c39u; recomp_jump(c, 0x9a9c3eu); return;
}
__attribute__((noinline)) void fn_009a9c3e(X86 *RECOMP_CTX c) {
    {   /* 009a9c3e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a9c3f RET */
}
__attribute__((noinline)) void fn_009a9c40(X86 *RECOMP_CTX c) {
    {   /* 009a9c40 PUSH 0x40800000 */
        uint32_t v_ = 0x40800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9c45 PUSH 0xa15ab4 */
        uint32_t v_ = 0xa15ab4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd494u;  /* 009a9c4a MOV ECX,0xadd494 */
    {   /* 009a9c4f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a9c54u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a9c4fu; recomp_jump(c, 0x9a9c54u); return;
}
__attribute__((noinline)) void fn_009a9c54(X86 *RECOMP_CTX c) {
    {   /* 009a9c54 PUSH 0x9e2d40 */
        uint32_t v_ = 0x9e2d40u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9c59 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a9c5eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a9c59u; recomp_jump(c, 0x9a9c5eu); return;
}
__attribute__((noinline)) void fn_009a9c5e(X86 *RECOMP_CTX c) {
    {   /* 009a9c5e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a9c5f RET */
}
__attribute__((noinline)) void fn_009a9c60(X86 *RECOMP_CTX c) {
    {   /* 009a9c60 PUSH 0x40c00000 */
        uint32_t v_ = 0x40c00000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9c65 PUSH 0xa15ad4 */
        uint32_t v_ = 0xa15ad4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd688u;  /* 009a9c6a MOV ECX,0xadd688 */
    {   /* 009a9c6f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a9c74u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a9c6fu; recomp_jump(c, 0x9a9c74u); return;
}
__attribute__((noinline)) void fn_009a9c74(X86 *RECOMP_CTX c) {
    {   /* 009a9c74 PUSH 0x9e2d50 */
        uint32_t v_ = 0x9e2d50u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9c79 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a9c7eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a9c79u; recomp_jump(c, 0x9a9c7eu); return;
}
__attribute__((noinline)) void fn_009a9c7e(X86 *RECOMP_CTX c) {
    {   /* 009a9c7e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a9c7f RET */
}
__attribute__((noinline)) void fn_009a9c80(X86 *RECOMP_CTX c) {
    {   /* 009a9c80 PUSH 0x40c00000 */
        uint32_t v_ = 0x40c00000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9c85 PUSH 0xa15af8 */
        uint32_t v_ = 0xa15af8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd428u;  /* 009a9c8a MOV ECX,0xadd428 */
    {   /* 009a9c8f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a9c94u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a9c8fu; recomp_jump(c, 0x9a9c94u); return;
}
__attribute__((noinline)) void fn_009a9c94(X86 *RECOMP_CTX c) {
    {   /* 009a9c94 PUSH 0x9e2d60 */
        uint32_t v_ = 0x9e2d60u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9c99 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a9c9eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a9c99u; recomp_jump(c, 0x9a9c9eu); return;
}
__attribute__((noinline)) void fn_009a9c9e(X86 *RECOMP_CTX c) {
    {   /* 009a9c9e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a9c9f RET */
}
__attribute__((noinline)) void fn_009a9ca0(X86 *RECOMP_CTX c) {
    {   /* 009a9ca0 PUSH 0x41000000 */
        uint32_t v_ = 0x41000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9ca5 PUSH 0xa15b1c */
        uint32_t v_ = 0xa15b1cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd350u;  /* 009a9caa MOV ECX,0xadd350 */
    {   /* 009a9caf CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a9cb4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a9cafu; recomp_jump(c, 0x9a9cb4u); return;
}
__attribute__((noinline)) void fn_009a9cb4(X86 *RECOMP_CTX c) {
    {   /* 009a9cb4 PUSH 0x9e2d70 */
        uint32_t v_ = 0x9e2d70u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9cb9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a9cbeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a9cb9u; recomp_jump(c, 0x9a9cbeu); return;
}
__attribute__((noinline)) void fn_009a9cbe(X86 *RECOMP_CTX c) {
    {   /* 009a9cbe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a9cbf RET */
}
__attribute__((noinline)) void fn_009a9cc0(X86 *RECOMP_CTX c) {
    {   /* 009a9cc0 PUSH 0x40c00000 */
        uint32_t v_ = 0x40c00000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9cc5 PUSH 0xa15b44 */
        uint32_t v_ = 0xa15b44u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd6fcu;  /* 009a9cca MOV ECX,0xadd6fc */
    {   /* 009a9ccf CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a9cd4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a9ccfu; recomp_jump(c, 0x9a9cd4u); return;
}
__attribute__((noinline)) void fn_009a9cd4(X86 *RECOMP_CTX c) {
    {   /* 009a9cd4 PUSH 0x9e2d80 */
        uint32_t v_ = 0x9e2d80u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9cd9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a9cdeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a9cd9u; recomp_jump(c, 0x9a9cdeu); return;
}
__attribute__((noinline)) void fn_009a9cde(X86 *RECOMP_CTX c) {
    {   /* 009a9cde POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a9cdf RET */
}
__attribute__((noinline)) void fn_009a9ce0(X86 *RECOMP_CTX c) {
    {   /* 009a9ce0 PUSH 0x41000000 */
        uint32_t v_ = 0x41000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9ce5 PUSH 0xa15b68 */
        uint32_t v_ = 0xa15b68u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd630u;  /* 009a9cea MOV ECX,0xadd630 */
    {   /* 009a9cef CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a9cf4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a9cefu; recomp_jump(c, 0x9a9cf4u); return;
}
__attribute__((noinline)) void fn_009a9cf4(X86 *RECOMP_CTX c) {
    {   /* 009a9cf4 PUSH 0x9e2d90 */
        uint32_t v_ = 0x9e2d90u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9cf9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a9cfeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a9cf9u; recomp_jump(c, 0x9a9cfeu); return;
}
__attribute__((noinline)) void fn_009a9cfe(X86 *RECOMP_CTX c) {
    {   /* 009a9cfe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a9cff RET */
}
__attribute__((noinline)) void fn_009a9d00(X86 *RECOMP_CTX c) {
    {   /* 009a9d00 PUSH 0x40c00000 */
        uint32_t v_ = 0x40c00000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9d05 PUSH 0xa15b90 */
        uint32_t v_ = 0xa15b90u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd310u;  /* 009a9d0a MOV ECX,0xadd310 */
    {   /* 009a9d0f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a9d14u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a9d0fu; recomp_jump(c, 0x9a9d14u); return;
}
__attribute__((noinline)) void fn_009a9d14(X86 *RECOMP_CTX c) {
    {   /* 009a9d14 PUSH 0x9e2da0 */
        uint32_t v_ = 0x9e2da0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9d19 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a9d1eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a9d19u; recomp_jump(c, 0x9a9d1eu); return;
}
__attribute__((noinline)) void fn_009a9d1e(X86 *RECOMP_CTX c) {
    {   /* 009a9d1e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a9d1f RET */
}
__attribute__((noinline)) void fn_009a9d20(X86 *RECOMP_CTX c) {
    {   /* 009a9d20 PUSH 0x41000000 */
        uint32_t v_ = 0x41000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9d25 PUSH 0xa15bb0 */
        uint32_t v_ = 0xa15bb0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd440u;  /* 009a9d2a MOV ECX,0xadd440 */
    {   /* 009a9d2f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a9d34u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a9d2fu; recomp_jump(c, 0x9a9d34u); return;
}
__attribute__((noinline)) void fn_009a9d34(X86 *RECOMP_CTX c) {
    {   /* 009a9d34 PUSH 0x9e2db0 */
        uint32_t v_ = 0x9e2db0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9d39 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a9d3eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a9d39u; recomp_jump(c, 0x9a9d3eu); return;
}
__attribute__((noinline)) void fn_009a9d3e(X86 *RECOMP_CTX c) {
    {   /* 009a9d3e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a9d3f RET */
}
__attribute__((noinline)) void fn_009a9d40(X86 *RECOMP_CTX c) {
    {   /* 009a9d40 PUSH 0x40c00000 */
        uint32_t v_ = 0x40c00000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9d45 PUSH 0xa15bd4 */
        uint32_t v_ = 0xa15bd4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd1c8u;  /* 009a9d4a MOV ECX,0xadd1c8 */
    {   /* 009a9d4f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a9d54u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a9d4fu; recomp_jump(c, 0x9a9d54u); return;
}
__attribute__((noinline)) void fn_009a9d54(X86 *RECOMP_CTX c) {
    {   /* 009a9d54 PUSH 0x9e2dc0 */
        uint32_t v_ = 0x9e2dc0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9d59 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a9d5eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a9d59u; recomp_jump(c, 0x9a9d5eu); return;
}
__attribute__((noinline)) void fn_009a9d5e(X86 *RECOMP_CTX c) {
    {   /* 009a9d5e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a9d5f RET */
}
__attribute__((noinline)) void fn_009a9d60(X86 *RECOMP_CTX c) {
    {   /* 009a9d60 PUSH 0x41000000 */
        uint32_t v_ = 0x41000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9d65 PUSH 0xa15bf4 */
        uint32_t v_ = 0xa15bf4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd358u;  /* 009a9d6a MOV ECX,0xadd358 */
    {   /* 009a9d6f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a9d74u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a9d6fu; recomp_jump(c, 0x9a9d74u); return;
}
__attribute__((noinline)) void fn_009a9d74(X86 *RECOMP_CTX c) {
    {   /* 009a9d74 PUSH 0x9e2dd0 */
        uint32_t v_ = 0x9e2dd0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9d79 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a9d7eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a9d79u; recomp_jump(c, 0x9a9d7eu); return;
}
__attribute__((noinline)) void fn_009a9d7e(X86 *RECOMP_CTX c) {
    {   /* 009a9d7e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a9d7f RET */
}
__attribute__((noinline)) void fn_009a9d80(X86 *RECOMP_CTX c) {
    {   /* 009a9d80 PUSH -0x14 */
        uint32_t v_ = 0xffffffecu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9d82 PUSH 0xa15c30 */
        uint32_t v_ = 0xa15c30u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade0e0u;  /* 009a9d87 MOV ECX,0xade0e0 */
    {   /* 009a9d8c CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a9d91u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x9a9d8cu; recomp_jump(c, 0x9a9d91u); return;
}
__attribute__((noinline)) void fn_009a9d91(X86 *RECOMP_CTX c) {
    {   /* 009a9d91 PUSH 0x9e2de0 */
        uint32_t v_ = 0x9e2de0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9d96 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a9d9bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a9d96u; recomp_jump(c, 0x9a9d9bu); return;
}
__attribute__((noinline)) void fn_009a9d9b(X86 *RECOMP_CTX c) {
    {   /* 009a9d9b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a9d9c RET */
}
__attribute__((noinline)) void fn_009a9da0(X86 *RECOMP_CTX c) {
    {   /* 009a9da0 PUSH 0x3ecccccd */
        uint32_t v_ = 0x3ecccccdu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9da5 PUSH 0xa15c44 */
        uint32_t v_ = 0xa15c44u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade0d8u;  /* 009a9daa MOV ECX,0xade0d8 */
    {   /* 009a9daf CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a9db4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a9dafu; recomp_jump(c, 0x9a9db4u); return;
}
__attribute__((noinline)) void fn_009a9db4(X86 *RECOMP_CTX c) {
    {   /* 009a9db4 PUSH 0x9e2df0 */
        uint32_t v_ = 0x9e2df0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9db9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a9dbeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a9db9u; recomp_jump(c, 0x9a9dbeu); return;
}
__attribute__((noinline)) void fn_009a9dbe(X86 *RECOMP_CTX c) {
    {   /* 009a9dbe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a9dbf RET */
}
__attribute__((noinline)) void fn_009a9dc0(X86 *RECOMP_CTX c) {
    {   /* 009a9dc0 PUSH 0x3f19999a */
        uint32_t v_ = 0x3f19999au;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9dc5 PUSH 0xa15c58 */
        uint32_t v_ = 0xa15c58u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xaddda0u;  /* 009a9dca MOV ECX,0xaddda0 */
    {   /* 009a9dcf CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a9dd4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a9dcfu; recomp_jump(c, 0x9a9dd4u); return;
}
__attribute__((noinline)) void fn_009a9dd4(X86 *RECOMP_CTX c) {
    {   /* 009a9dd4 PUSH 0x9e2e00 */
        uint32_t v_ = 0x9e2e00u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9dd9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a9ddeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a9dd9u; recomp_jump(c, 0x9a9ddeu); return;
}
__attribute__((noinline)) void fn_009a9dde(X86 *RECOMP_CTX c) {
    {   /* 009a9dde POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a9ddf RET */
}
__attribute__((noinline)) void fn_009a9de0(X86 *RECOMP_CTX c) {
    {   /* 009a9de0 PUSH 0x32 */
        uint32_t v_ = 0x32u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9de2 PUSH 0xa15c70 */
        uint32_t v_ = 0xa15c70u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xaddd60u;  /* 009a9de7 MOV ECX,0xaddd60 */
    {   /* 009a9dec CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a9df1u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x9a9decu; recomp_jump(c, 0x9a9df1u); return;
}
__attribute__((noinline)) void fn_009a9df1(X86 *RECOMP_CTX c) {
    {   /* 009a9df1 PUSH 0x9e2e10 */
        uint32_t v_ = 0x9e2e10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9df6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a9dfbu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a9df6u; recomp_jump(c, 0x9a9dfbu); return;
}
__attribute__((noinline)) void fn_009a9dfb(X86 *RECOMP_CTX c) {
    {   /* 009a9dfb POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a9dfc RET */
}
__attribute__((noinline)) void fn_009a9e00(X86 *RECOMP_CTX c) {
    {   /* 009a9e00 PUSH 0x3f000000 */
        uint32_t v_ = 0x3f000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9e05 PUSH 0xa15c80 */
        uint32_t v_ = 0xa15c80u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadde00u;  /* 009a9e0a MOV ECX,0xadde00 */
    {   /* 009a9e0f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a9e14u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a9e0fu; recomp_jump(c, 0x9a9e14u); return;
}
__attribute__((noinline)) void fn_009a9e14(X86 *RECOMP_CTX c) {
    {   /* 009a9e14 PUSH 0x9e2e20 */
        uint32_t v_ = 0x9e2e20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9e19 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a9e1eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a9e19u; recomp_jump(c, 0x9a9e1eu); return;
}
__attribute__((noinline)) void fn_009a9e1e(X86 *RECOMP_CTX c) {
    {   /* 009a9e1e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a9e1f RET */
}
__attribute__((noinline)) void fn_009a9e20(X86 *RECOMP_CTX c) {
    {   /* 009a9e20 PUSH 0x41200000 */
        uint32_t v_ = 0x41200000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9e25 PUSH 0xa15ca4 */
        uint32_t v_ = 0xa15ca4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd9f8u;  /* 009a9e2a MOV ECX,0xadd9f8 */
    {   /* 009a9e2f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a9e34u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a9e2fu; recomp_jump(c, 0x9a9e34u); return;
}
__attribute__((noinline)) void fn_009a9e34(X86 *RECOMP_CTX c) {
    {   /* 009a9e34 PUSH 0x9e2e30 */
        uint32_t v_ = 0x9e2e30u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9e39 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a9e3eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a9e39u; recomp_jump(c, 0x9a9e3eu); return;
}
__attribute__((noinline)) void fn_009a9e3e(X86 *RECOMP_CTX c) {
    {   /* 009a9e3e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a9e3f RET */
}
__attribute__((noinline)) void fn_009a9e40(X86 *RECOMP_CTX c) {
    {   /* 009a9e40 PUSH 0x3f000000 */
        uint32_t v_ = 0x3f000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9e45 PUSH 0xa15cc8 */
        uint32_t v_ = 0xa15cc8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xaddf10u;  /* 009a9e4a MOV ECX,0xaddf10 */
    {   /* 009a9e4f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a9e54u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a9e4fu; recomp_jump(c, 0x9a9e54u); return;
}
__attribute__((noinline)) void fn_009a9e54(X86 *RECOMP_CTX c) {
    {   /* 009a9e54 PUSH 0x9e2e40 */
        uint32_t v_ = 0x9e2e40u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9e59 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a9e5eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a9e59u; recomp_jump(c, 0x9a9e5eu); return;
}
__attribute__((noinline)) void fn_009a9e5e(X86 *RECOMP_CTX c) {
    {   /* 009a9e5e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a9e5f RET */
}
__attribute__((noinline)) void fn_009a9e60(X86 *RECOMP_CTX c) {
    {   /* 009a9e60 PUSH 0x41200000 */
        uint32_t v_ = 0x41200000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9e65 PUSH 0xa15cec */
        uint32_t v_ = 0xa15cecu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xaddc70u;  /* 009a9e6a MOV ECX,0xaddc70 */
    {   /* 009a9e6f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a9e74u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a9e6fu; recomp_jump(c, 0x9a9e74u); return;
}
__attribute__((noinline)) void fn_009a9e74(X86 *RECOMP_CTX c) {
    {   /* 009a9e74 PUSH 0x9e2e50 */
        uint32_t v_ = 0x9e2e50u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9e79 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a9e7eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a9e79u; recomp_jump(c, 0x9a9e7eu); return;
}
__attribute__((noinline)) void fn_009a9e7e(X86 *RECOMP_CTX c) {
    {   /* 009a9e7e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a9e7f RET */
}
__attribute__((noinline)) void fn_009a9e80(X86 *RECOMP_CTX c) {
    {   /* 009a9e80 PUSH 0x42340000 */
        uint32_t v_ = 0x42340000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9e85 PUSH 0xa15d10 */
        uint32_t v_ = 0xa15d10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xaddf80u;  /* 009a9e8a MOV ECX,0xaddf80 */
    {   /* 009a9e8f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a9e94u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a9e8fu; recomp_jump(c, 0x9a9e94u); return;
}
__attribute__((noinline)) void fn_009a9e94(X86 *RECOMP_CTX c) {
    {   /* 009a9e94 PUSH 0x9e2e60 */
        uint32_t v_ = 0x9e2e60u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9e99 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a9e9eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a9e99u; recomp_jump(c, 0x9a9e9eu); return;
}
__attribute__((noinline)) void fn_009a9e9e(X86 *RECOMP_CTX c) {
    {   /* 009a9e9e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a9e9f RET */
}
__attribute__((noinline)) void fn_009a9ea0(X86 *RECOMP_CTX c) {
    {   /* 009a9ea0 PUSH 0x3ecccccd */
        uint32_t v_ = 0x3ecccccdu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9ea5 PUSH 0xa15d2c */
        uint32_t v_ = 0xa15d2cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xaddc38u;  /* 009a9eaa MOV ECX,0xaddc38 */
    {   /* 009a9eaf CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a9eb4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a9eafu; recomp_jump(c, 0x9a9eb4u); return;
}
__attribute__((noinline)) void fn_009a9eb4(X86 *RECOMP_CTX c) {
    {   /* 009a9eb4 PUSH 0x9e2e70 */
        uint32_t v_ = 0x9e2e70u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9eb9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a9ebeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a9eb9u; recomp_jump(c, 0x9a9ebeu); return;
}
__attribute__((noinline)) void fn_009a9ebe(X86 *RECOMP_CTX c) {
    {   /* 009a9ebe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a9ebf RET */
}
__attribute__((noinline)) void fn_009a9ec0(X86 *RECOMP_CTX c) {
    {   /* 009a9ec0 PUSH 0x3e99999a */
        uint32_t v_ = 0x3e99999au;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9ec5 PUSH 0xa15d40 */
        uint32_t v_ = 0xa15d40u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xaddc18u;  /* 009a9eca MOV ECX,0xaddc18 */
    {   /* 009a9ecf CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a9ed4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a9ecfu; recomp_jump(c, 0x9a9ed4u); return;
}
__attribute__((noinline)) void fn_009a9ed4(X86 *RECOMP_CTX c) {
    {   /* 009a9ed4 PUSH 0x9e2e80 */
        uint32_t v_ = 0x9e2e80u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9ed9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a9edeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a9ed9u; recomp_jump(c, 0x9a9edeu); return;
}
__attribute__((noinline)) void fn_009a9ede(X86 *RECOMP_CTX c) {
    {   /* 009a9ede POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a9edf RET */
}
__attribute__((noinline)) void fn_009a9ee0(X86 *RECOMP_CTX c) {
    {   /* 009a9ee0 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9ee5 PUSH 0xa15d58 */
        uint32_t v_ = 0xa15d58u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade000u;  /* 009a9eea MOV ECX,0xade000 */
    {   /* 009a9eef CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a9ef4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a9eefu; recomp_jump(c, 0x9a9ef4u); return;
}
__attribute__((noinline)) void fn_009a9ef4(X86 *RECOMP_CTX c) {
    {   /* 009a9ef4 PUSH 0x9e2e90 */
        uint32_t v_ = 0x9e2e90u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9ef9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a9efeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a9ef9u; recomp_jump(c, 0x9a9efeu); return;
}
__attribute__((noinline)) void fn_009a9efe(X86 *RECOMP_CTX c) {
    {   /* 009a9efe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a9eff RET */
}
__attribute__((noinline)) void fn_009a9f00(X86 *RECOMP_CTX c) {
    {   /* 009a9f00 PUSH 0x40400000 */
        uint32_t v_ = 0x40400000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9f05 PUSH 0xa15d70 */
        uint32_t v_ = 0xa15d70u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xaddca8u;  /* 009a9f0a MOV ECX,0xaddca8 */
    {   /* 009a9f0f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a9f14u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a9f0fu; recomp_jump(c, 0x9a9f14u); return;
}
__attribute__((noinline)) void fn_009a9f14(X86 *RECOMP_CTX c) {
    {   /* 009a9f14 PUSH 0x9e2ea0 */
        uint32_t v_ = 0x9e2ea0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9f19 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a9f1eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a9f19u; recomp_jump(c, 0x9a9f1eu); return;
}
__attribute__((noinline)) void fn_009a9f1e(X86 *RECOMP_CTX c) {
    {   /* 009a9f1e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a9f1f RET */
}
__attribute__((noinline)) void fn_009a9f20(X86 *RECOMP_CTX c) {
    {   /* 009a9f20 PUSH 0x42b40000 */
        uint32_t v_ = 0x42b40000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9f25 PUSH 0xa15d80 */
        uint32_t v_ = 0xa15d80u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xaddf40u;  /* 009a9f2a MOV ECX,0xaddf40 */
    {   /* 009a9f2f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a9f34u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a9f2fu; recomp_jump(c, 0x9a9f34u); return;
}
__attribute__((noinline)) void fn_009a9f34(X86 *RECOMP_CTX c) {
    {   /* 009a9f34 PUSH 0x9e2eb0 */
        uint32_t v_ = 0x9e2eb0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9f39 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a9f3eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a9f39u; recomp_jump(c, 0x9a9f3eu); return;
}
__attribute__((noinline)) void fn_009a9f3e(X86 *RECOMP_CTX c) {
    {   /* 009a9f3e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a9f3f RET */
}
__attribute__((noinline)) void fn_009a9f40(X86 *RECOMP_CTX c) {
    {   /* 009a9f40 PUSH 0x43020000 */
        uint32_t v_ = 0x43020000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9f45 PUSH 0xa15d94 */
        uint32_t v_ = 0xa15d94u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xaddf28u;  /* 009a9f4a MOV ECX,0xaddf28 */
    {   /* 009a9f4f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a9f54u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a9f4fu; recomp_jump(c, 0x9a9f54u); return;
}
__attribute__((noinline)) void fn_009a9f54(X86 *RECOMP_CTX c) {
    {   /* 009a9f54 PUSH 0x9e2ec0 */
        uint32_t v_ = 0x9e2ec0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9f59 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a9f5eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a9f59u; recomp_jump(c, 0x9a9f5eu); return;
}
__attribute__((noinline)) void fn_009a9f5e(X86 *RECOMP_CTX c) {
    {   /* 009a9f5e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a9f5f RET */
}
__attribute__((noinline)) void fn_009a9f60(X86 *RECOMP_CTX c) {
    {   /* 009a9f60 PUSH 0x40a00000 */
        uint32_t v_ = 0x40a00000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9f65 PUSH 0xa15da8 */
        uint32_t v_ = 0xa15da8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade0c8u;  /* 009a9f6a MOV ECX,0xade0c8 */
    {   /* 009a9f6f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a9f74u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a9f6fu; recomp_jump(c, 0x9a9f74u); return;
}
__attribute__((noinline)) void fn_009a9f74(X86 *RECOMP_CTX c) {
    {   /* 009a9f74 PUSH 0x9e2ed0 */
        uint32_t v_ = 0x9e2ed0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9f79 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a9f7eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a9f79u; recomp_jump(c, 0x9a9f7eu); return;
}
__attribute__((noinline)) void fn_009a9f7e(X86 *RECOMP_CTX c) {
    {   /* 009a9f7e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a9f7f RET */
}
__attribute__((noinline)) void fn_009a9f80(X86 *RECOMP_CTX c) {
    {   /* 009a9f80 PUSH 0x43960000 */
        uint32_t v_ = 0x43960000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9f85 PUSH 0xa15dc0 */
        uint32_t v_ = 0xa15dc0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xaddfc0u;  /* 009a9f8a MOV ECX,0xaddfc0 */
    {   /* 009a9f8f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a9f94u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a9f8fu; recomp_jump(c, 0x9a9f94u); return;
}
__attribute__((noinline)) void fn_009a9f94(X86 *RECOMP_CTX c) {
    {   /* 009a9f94 PUSH 0x9e2ee0 */
        uint32_t v_ = 0x9e2ee0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9f99 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a9f9eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a9f99u; recomp_jump(c, 0x9a9f9eu); return;
}
__attribute__((noinline)) void fn_009a9f9e(X86 *RECOMP_CTX c) {
    {   /* 009a9f9e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a9f9f RET */
}
__attribute__((noinline)) void fn_009a9fa0(X86 *RECOMP_CTX c) {
    {   /* 009a9fa0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9fa2 PUSH 0xa15dd8 */
        uint32_t v_ = 0xa15dd8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadde90u;  /* 009a9fa7 MOV ECX,0xadde90 */
    {   /* 009a9fac CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a9fb1u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a9facu; recomp_jump(c, 0x9a9fb1u); return;
}
__attribute__((noinline)) void fn_009a9fb1(X86 *RECOMP_CTX c) {
    {   /* 009a9fb1 PUSH 0x9e2ef0 */
        uint32_t v_ = 0x9e2ef0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9fb6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a9fbbu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a9fb6u; recomp_jump(c, 0x9a9fbbu); return;
}
__attribute__((noinline)) void fn_009a9fbb(X86 *RECOMP_CTX c) {
    {   /* 009a9fbb POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a9fbc RET */
}
__attribute__((noinline)) void fn_009a9fc0(X86 *RECOMP_CTX c) {
    {   /* 009a9fc0 PUSH 0x42c80000 */
        uint32_t v_ = 0x42c80000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9fc5 PUSH 0xa15de8 */
        uint32_t v_ = 0xa15de8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xaddb38u;  /* 009a9fca MOV ECX,0xaddb38 */
    {   /* 009a9fcf CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a9fd4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a9fcfu; recomp_jump(c, 0x9a9fd4u); return;
}
__attribute__((noinline)) void fn_009a9fd4(X86 *RECOMP_CTX c) {
    {   /* 009a9fd4 PUSH 0x9e2f00 */
        uint32_t v_ = 0x9e2f00u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9fd9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a9fdeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a9fd9u; recomp_jump(c, 0x9a9fdeu); return;
}
__attribute__((noinline)) void fn_009a9fde(X86 *RECOMP_CTX c) {
    {   /* 009a9fde POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a9fdf RET */
}
__attribute__((noinline)) void fn_009a9fe0(X86 *RECOMP_CTX c) {
    {   /* 009a9fe0 PUSH 0x3f99999a */
        uint32_t v_ = 0x3f99999au;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9fe5 PUSH 0xa15df8 */
        uint32_t v_ = 0xa15df8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xaddf88u;  /* 009a9fea MOV ECX,0xaddf88 */
    {   /* 009a9fef CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9a9ff4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9a9fefu; recomp_jump(c, 0x9a9ff4u); return;
}
__attribute__((noinline)) void fn_009a9ff4(X86 *RECOMP_CTX c) {
    {   /* 009a9ff4 PUSH 0x9e2f10 */
        uint32_t v_ = 0x9e2f10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009a9ff9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9a9ffeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9a9ff9u; recomp_jump(c, 0x9a9ffeu); return;
}
__attribute__((noinline)) void fn_009a9ffe(X86 *RECOMP_CTX c) {
    {   /* 009a9ffe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009a9fff RET */
}
__attribute__((noinline)) void fn_009aa000(X86 *RECOMP_CTX c) {
    {   /* 009aa000 PUSH 0x3f400000 */
        uint32_t v_ = 0x3f400000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aa005 PUSH 0xa15e0c */
        uint32_t v_ = 0xa15e0cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xaddbf8u;  /* 009aa00a MOV ECX,0xaddbf8 */
    {   /* 009aa00f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aa014u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9aa00fu; recomp_jump(c, 0x9aa014u); return;
}
__attribute__((noinline)) void fn_009aa014(X86 *RECOMP_CTX c) {
    {   /* 009aa014 PUSH 0x9e2f20 */
        uint32_t v_ = 0x9e2f20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aa019 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aa01eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aa019u; recomp_jump(c, 0x9aa01eu); return;
}
__attribute__((noinline)) void fn_009aa01e(X86 *RECOMP_CTX c) {
    {   /* 009aa01e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aa01f RET */
}
__attribute__((noinline)) void fn_009aa020(X86 *RECOMP_CTX c) {
    {   /* 009aa020 PUSH 0x3f000000 */
        uint32_t v_ = 0x3f000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aa025 PUSH 0xa15e1c */
        uint32_t v_ = 0xa15e1cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd940u;  /* 009aa02a MOV ECX,0xadd940 */
    {   /* 009aa02f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aa034u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9aa02fu; recomp_jump(c, 0x9aa034u); return;
}
__attribute__((noinline)) void fn_009aa034(X86 *RECOMP_CTX c) {
    {   /* 009aa034 PUSH 0x9e2f30 */
        uint32_t v_ = 0x9e2f30u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aa039 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aa03eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aa039u; recomp_jump(c, 0x9aa03eu); return;
}
__attribute__((noinline)) void fn_009aa03e(X86 *RECOMP_CTX c) {
    {   /* 009aa03e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aa03f RET */
}
__attribute__((noinline)) void fn_009aa040(X86 *RECOMP_CTX c) {
    {   /* 009aa040 PUSH 0x3ca3d70a */
        uint32_t v_ = 0x3ca3d70au;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aa045 PUSH 0xa15e30 */
        uint32_t v_ = 0xa15e30u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xaddcc0u;  /* 009aa04a MOV ECX,0xaddcc0 */
    {   /* 009aa04f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aa054u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9aa04fu; recomp_jump(c, 0x9aa054u); return;
}
__attribute__((noinline)) void fn_009aa054(X86 *RECOMP_CTX c) {
    {   /* 009aa054 PUSH 0x9e2f40 */
        uint32_t v_ = 0x9e2f40u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aa059 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aa05eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aa059u; recomp_jump(c, 0x9aa05eu); return;
}
__attribute__((noinline)) void fn_009aa05e(X86 *RECOMP_CTX c) {
    {   /* 009aa05e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aa05f RET */
}
__attribute__((noinline)) void fn_009aa060(X86 *RECOMP_CTX c) {
    {   /* 009aa060 PUSH 0x3f000000 */
        uint32_t v_ = 0x3f000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aa065 PUSH 0xa15e4c */
        uint32_t v_ = 0xa15e4cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade088u;  /* 009aa06a MOV ECX,0xade088 */
    {   /* 009aa06f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aa074u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9aa06fu; recomp_jump(c, 0x9aa074u); return;
}
__attribute__((noinline)) void fn_009aa074(X86 *RECOMP_CTX c) {
    {   /* 009aa074 PUSH 0x9e2f50 */
        uint32_t v_ = 0x9e2f50u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aa079 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aa07eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aa079u; recomp_jump(c, 0x9aa07eu); return;
}
__attribute__((noinline)) void fn_009aa07e(X86 *RECOMP_CTX c) {
    {   /* 009aa07e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aa07f RET */
}
__attribute__((noinline)) void fn_009aa080(X86 *RECOMP_CTX c) {
    {   /* 009aa080 PUSH 0x3dcccccd */
        uint32_t v_ = 0x3dcccccdu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aa085 PUSH 0xa15e60 */
        uint32_t v_ = 0xa15e60u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xaddb88u;  /* 009aa08a MOV ECX,0xaddb88 */
    {   /* 009aa08f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aa094u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9aa08fu; recomp_jump(c, 0x9aa094u); return;
}
__attribute__((noinline)) void fn_009aa094(X86 *RECOMP_CTX c) {
    {   /* 009aa094 PUSH 0x9e2f60 */
        uint32_t v_ = 0x9e2f60u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aa099 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aa09eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aa099u; recomp_jump(c, 0x9aa09eu); return;
}
__attribute__((noinline)) void fn_009aa09e(X86 *RECOMP_CTX c) {
    {   /* 009aa09e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aa09f RET */
}
__attribute__((noinline)) void fn_009aa0a0(X86 *RECOMP_CTX c) {
    {   /* 009aa0a0 PUSH 0x40a00000 */
        uint32_t v_ = 0x40a00000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aa0a5 PUSH 0xa15e7c */
        uint32_t v_ = 0xa15e7cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadde48u;  /* 009aa0aa MOV ECX,0xadde48 */
    {   /* 009aa0af CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aa0b4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9aa0afu; recomp_jump(c, 0x9aa0b4u); return;
}
__attribute__((noinline)) void fn_009aa0b4(X86 *RECOMP_CTX c) {
    {   /* 009aa0b4 PUSH 0x9e2f70 */
        uint32_t v_ = 0x9e2f70u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aa0b9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aa0beu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aa0b9u; recomp_jump(c, 0x9aa0beu); return;
}
__attribute__((noinline)) void fn_009aa0be(X86 *RECOMP_CTX c) {
    {   /* 009aa0be POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aa0bf RET */
}
__attribute__((noinline)) void fn_009aa0c0(X86 *RECOMP_CTX c) {
    {   /* 009aa0c0 PUSH 0x43960000 */
        uint32_t v_ = 0x43960000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aa0c5 PUSH 0xa15e90 */
        uint32_t v_ = 0xa15e90u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xaddc28u;  /* 009aa0ca MOV ECX,0xaddc28 */
    {   /* 009aa0cf CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aa0d4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9aa0cfu; recomp_jump(c, 0x9aa0d4u); return;
}
__attribute__((noinline)) void fn_009aa0d4(X86 *RECOMP_CTX c) {
    {   /* 009aa0d4 PUSH 0x9e2f80 */
        uint32_t v_ = 0x9e2f80u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aa0d9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aa0deu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aa0d9u; recomp_jump(c, 0x9aa0deu); return;
}
__attribute__((noinline)) void fn_009aa0de(X86 *RECOMP_CTX c) {
    {   /* 009aa0de POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aa0df RET */
}
__attribute__((noinline)) void fn_009aa0e0(X86 *RECOMP_CTX c) {
    {   /* 009aa0e0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aa0e2 PUSH 0xa15ea4 */
        uint32_t v_ = 0xa15ea4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd8b8u;  /* 009aa0e7 MOV ECX,0xadd8b8 */
    {   /* 009aa0ec CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aa0f1u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9aa0ecu; recomp_jump(c, 0x9aa0f1u); return;
}
__attribute__((noinline)) void fn_009aa0f1(X86 *RECOMP_CTX c) {
    {   /* 009aa0f1 PUSH 0x9e2f90 */
        uint32_t v_ = 0x9e2f90u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aa0f6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aa0fbu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aa0f6u; recomp_jump(c, 0x9aa0fbu); return;
}
__attribute__((noinline)) void fn_009aa0fb(X86 *RECOMP_CTX c) {
    {   /* 009aa0fb POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aa0fc RET */
}
__attribute__((noinline)) void fn_009aa100(X86 *RECOMP_CTX c) {
    {   /* 009aa100 PUSH 0x41a00000 */
        uint32_t v_ = 0x41a00000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aa105 PUSH 0xa15eb8 */
        uint32_t v_ = 0xa15eb8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade098u;  /* 009aa10a MOV ECX,0xade098 */
    {   /* 009aa10f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aa114u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9aa10fu; recomp_jump(c, 0x9aa114u); return;
}
__attribute__((noinline)) void fn_009aa114(X86 *RECOMP_CTX c) {
    {   /* 009aa114 PUSH 0x9e2fa0 */
        uint32_t v_ = 0x9e2fa0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aa119 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aa11eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aa119u; recomp_jump(c, 0x9aa11eu); return;
}
__attribute__((noinline)) void fn_009aa11e(X86 *RECOMP_CTX c) {
    {   /* 009aa11e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aa11f RET */
}
__attribute__((noinline)) void fn_009aa120(X86 *RECOMP_CTX c) {
    {   /* 009aa120 PUSH 0x44160000 */
        uint32_t v_ = 0x44160000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aa125 PUSH 0xa15ecc */
        uint32_t v_ = 0xa15eccu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd8c0u;  /* 009aa12a MOV ECX,0xadd8c0 */
    {   /* 009aa12f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aa134u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9aa12fu; recomp_jump(c, 0x9aa134u); return;
}
__attribute__((noinline)) void fn_009aa134(X86 *RECOMP_CTX c) {
    {   /* 009aa134 PUSH 0x9e2fb0 */
        uint32_t v_ = 0x9e2fb0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aa139 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aa13eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aa139u; recomp_jump(c, 0x9aa13eu); return;
}
__attribute__((noinline)) void fn_009aa13e(X86 *RECOMP_CTX c) {
    {   /* 009aa13e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aa13f RET */
}
__attribute__((noinline)) void fn_009aa140(X86 *RECOMP_CTX c) {
    {   /* 009aa140 PUSH 0x3e4ccccd */
        uint32_t v_ = 0x3e4ccccdu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aa145 PUSH 0xa15ee4 */
        uint32_t v_ = 0xa15ee4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xaddd40u;  /* 009aa14a MOV ECX,0xaddd40 */
    {   /* 009aa14f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aa154u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9aa14fu; recomp_jump(c, 0x9aa154u); return;
}
__attribute__((noinline)) void fn_009aa154(X86 *RECOMP_CTX c) {
    {   /* 009aa154 PUSH 0x9e2fc0 */
        uint32_t v_ = 0x9e2fc0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aa159 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aa15eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aa159u; recomp_jump(c, 0x9aa15eu); return;
}
__attribute__((noinline)) void fn_009aa15e(X86 *RECOMP_CTX c) {
    {   /* 009aa15e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aa15f RET */
}
__attribute__((noinline)) void fn_009aa160(X86 *RECOMP_CTX c) {
    {   /* 009aa160 PUSH 0x3fa00000 */
        uint32_t v_ = 0x3fa00000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aa165 PUSH 0xa15ef8 */
        uint32_t v_ = 0xa15ef8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd8b0u;  /* 009aa16a MOV ECX,0xadd8b0 */
    {   /* 009aa16f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aa174u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9aa16fu; recomp_jump(c, 0x9aa174u); return;
}
__attribute__((noinline)) void fn_009aa174(X86 *RECOMP_CTX c) {
    {   /* 009aa174 PUSH 0x9e2fd0 */
        uint32_t v_ = 0x9e2fd0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aa179 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aa17eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aa179u; recomp_jump(c, 0x9aa17eu); return;
}
__attribute__((noinline)) void fn_009aa17e(X86 *RECOMP_CTX c) {
    {   /* 009aa17e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aa17f RET */
}
__attribute__((noinline)) void fn_009aa180(X86 *RECOMP_CTX c) {
    {   /* 009aa180 PUSH 0xbc23d70a */
        uint32_t v_ = 0xbc23d70au;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aa185 PUSH 0xa15f0c */
        uint32_t v_ = 0xa15f0cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadddd0u;  /* 009aa18a MOV ECX,0xadddd0 */
    {   /* 009aa18f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aa194u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9aa18fu; recomp_jump(c, 0x9aa194u); return;
}
__attribute__((noinline)) void fn_009aa194(X86 *RECOMP_CTX c) {
    {   /* 009aa194 PUSH 0x9e2fe0 */
        uint32_t v_ = 0x9e2fe0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aa199 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aa19eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aa199u; recomp_jump(c, 0x9aa19eu); return;
}
__attribute__((noinline)) void fn_009aa19e(X86 *RECOMP_CTX c) {
    {   /* 009aa19e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aa19f RET */
}
__attribute__((noinline)) void fn_009aa1a0(X86 *RECOMP_CTX c) {
    {   /* 009aa1a0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aa1a2 PUSH 0xa15f20 */
        uint32_t v_ = 0xa15f20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadded8u;  /* 009aa1a7 MOV ECX,0xadded8 */
    {   /* 009aa1ac CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aa1b1u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9aa1acu; recomp_jump(c, 0x9aa1b1u); return;
}
__attribute__((noinline)) void fn_009aa1b1(X86 *RECOMP_CTX c) {
    {   /* 009aa1b1 PUSH 0x9e2ff0 */
        uint32_t v_ = 0x9e2ff0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aa1b6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aa1bbu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aa1b6u; recomp_jump(c, 0x9aa1bbu); return;
}
__attribute__((noinline)) void fn_009aa1bb(X86 *RECOMP_CTX c) {
    {   /* 009aa1bb POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aa1bc RET */
}
__attribute__((noinline)) void fn_009aa1c0(X86 *RECOMP_CTX c) {
    {   /* 009aa1c0 PUSH 0x42800000 */
        uint32_t v_ = 0x42800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aa1c5 PUSH 0xa15f34 */
        uint32_t v_ = 0xa15f34u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd9f0u;  /* 009aa1ca MOV ECX,0xadd9f0 */
    {   /* 009aa1cf CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aa1d4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9aa1cfu; recomp_jump(c, 0x9aa1d4u); return;
}
__attribute__((noinline)) void fn_009aa1d4(X86 *RECOMP_CTX c) {
    {   /* 009aa1d4 PUSH 0x9e3000 */
        uint32_t v_ = 0x9e3000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aa1d9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aa1deu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aa1d9u; recomp_jump(c, 0x9aa1deu); return;
}
__attribute__((noinline)) void fn_009aa1de(X86 *RECOMP_CTX c) {
    {   /* 009aa1de POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aa1df RET */
}
__attribute__((noinline)) void fn_009aa1e0(X86 *RECOMP_CTX c) {
    {   /* 009aa1e0 PUSH 0x44160000 */
        uint32_t v_ = 0x44160000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aa1e5 PUSH 0xa15f44 */
        uint32_t v_ = 0xa15f44u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade0b0u;  /* 009aa1ea MOV ECX,0xade0b0 */
    {   /* 009aa1ef CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aa1f4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9aa1efu; recomp_jump(c, 0x9aa1f4u); return;
}
__attribute__((noinline)) void fn_009aa1f4(X86 *RECOMP_CTX c) {
    {   /* 009aa1f4 PUSH 0x9e3010 */
        uint32_t v_ = 0x9e3010u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aa1f9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aa1feu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aa1f9u; recomp_jump(c, 0x9aa1feu); return;
}
__attribute__((noinline)) void fn_009aa1fe(X86 *RECOMP_CTX c) {
    {   /* 009aa1fe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aa1ff RET */
}
__attribute__((noinline)) void fn_009aa200(X86 *RECOMP_CTX c) {
    {   /* 009aa200 PUSH 0x3f000000 */
        uint32_t v_ = 0x3f000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aa205 PUSH 0xa15f54 */
        uint32_t v_ = 0xa15f54u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade0e8u;  /* 009aa20a MOV ECX,0xade0e8 */
    {   /* 009aa20f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aa214u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9aa20fu; recomp_jump(c, 0x9aa214u); return;
}
__attribute__((noinline)) void fn_009aa214(X86 *RECOMP_CTX c) {
    {   /* 009aa214 PUSH 0x9e3020 */
        uint32_t v_ = 0x9e3020u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aa219 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aa21eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aa219u; recomp_jump(c, 0x9aa21eu); return;
}
__attribute__((noinline)) void fn_009aa21e(X86 *RECOMP_CTX c) {
    {   /* 009aa21e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aa21f RET */
}
__attribute__((noinline)) void fn_009aa220(X86 *RECOMP_CTX c) {
    {   /* 009aa220 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aa222 PUSH 0xa15f64 */
        uint32_t v_ = 0xa15f64u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd9d0u;  /* 009aa227 MOV ECX,0xadd9d0 */
    {   /* 009aa22c CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aa231u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9aa22cu; recomp_jump(c, 0x9aa231u); return;
}
__attribute__((noinline)) void fn_009aa231(X86 *RECOMP_CTX c) {
    {   /* 009aa231 PUSH 0x9e3030 */
        uint32_t v_ = 0x9e3030u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aa236 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aa23bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aa236u; recomp_jump(c, 0x9aa23bu); return;
}
__attribute__((noinline)) void fn_009aa23b(X86 *RECOMP_CTX c) {
    {   /* 009aa23b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aa23c RET */
}
__attribute__((noinline)) void fn_009aa240(X86 *RECOMP_CTX c) {
    {   /* 009aa240 PUSH 0x3e99999a */
        uint32_t v_ = 0x3e99999au;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aa245 PUSH 0xa15f74 */
        uint32_t v_ = 0xa15f74u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade170u;  /* 009aa24a MOV ECX,0xade170 */
    {   /* 009aa24f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aa254u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9aa24fu; recomp_jump(c, 0x9aa254u); return;
}
__attribute__((noinline)) void fn_009aa254(X86 *RECOMP_CTX c) {
    {   /* 009aa254 PUSH 0x9e3040 */
        uint32_t v_ = 0x9e3040u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aa259 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aa25eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aa259u; recomp_jump(c, 0x9aa25eu); return;
}
__attribute__((noinline)) void fn_009aa25e(X86 *RECOMP_CTX c) {
    {   /* 009aa25e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aa25f RET */
}
__attribute__((noinline)) void fn_009aa260(X86 *RECOMP_CTX c) {
    {   /* 009aa260 PUSH 0x23 */
        uint32_t v_ = 0x23u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aa262 PUSH 0xa15f84 */
        uint32_t v_ = 0xa15f84u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xaddd08u;  /* 009aa267 MOV ECX,0xaddd08 */
    {   /* 009aa26c CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aa271u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x9aa26cu; recomp_jump(c, 0x9aa271u); return;
}
__attribute__((noinline)) void fn_009aa271(X86 *RECOMP_CTX c) {
    {   /* 009aa271 PUSH 0x9e3050 */
        uint32_t v_ = 0x9e3050u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aa276 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aa27bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aa276u; recomp_jump(c, 0x9aa27bu); return;
}
__attribute__((noinline)) void fn_009aa27b(X86 *RECOMP_CTX c) {
    {   /* 009aa27b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aa27c RET */
}
__attribute__((noinline)) void fn_009aa280(X86 *RECOMP_CTX c) {
    {   /* 009aa280 PUSH 0x23 */
        uint32_t v_ = 0x23u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aa282 PUSH 0xa15f9c */
        uint32_t v_ = 0xa15f9cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd8d0u;  /* 009aa287 MOV ECX,0xadd8d0 */
    {   /* 009aa28c CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aa291u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x9aa28cu; recomp_jump(c, 0x9aa291u); return;
}
__attribute__((noinline)) void fn_009aa291(X86 *RECOMP_CTX c) {
    {   /* 009aa291 PUSH 0x9e3060 */
        uint32_t v_ = 0x9e3060u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aa296 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aa29bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aa296u; recomp_jump(c, 0x9aa29bu); return;
}
__attribute__((noinline)) void fn_009aa29b(X86 *RECOMP_CTX c) {
    {   /* 009aa29b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aa29c RET */
}
__attribute__((noinline)) void fn_009aa2a0(X86 *RECOMP_CTX c) {
    {   /* 009aa2a0 PUSH 0x41700000 */
        uint32_t v_ = 0x41700000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aa2a5 PUSH 0xa15fb4 */
        uint32_t v_ = 0xa15fb4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadda28u;  /* 009aa2aa MOV ECX,0xadda28 */
    {   /* 009aa2af CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aa2b4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9aa2afu; recomp_jump(c, 0x9aa2b4u); return;
}
__attribute__((noinline)) void fn_009aa2b4(X86 *RECOMP_CTX c) {
    {   /* 009aa2b4 PUSH 0x9e3070 */
        uint32_t v_ = 0x9e3070u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aa2b9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aa2beu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aa2b9u; recomp_jump(c, 0x9aa2beu); return;
}
__attribute__((noinline)) void fn_009aa2be(X86 *RECOMP_CTX c) {
    {   /* 009aa2be POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aa2bf RET */
}
__attribute__((noinline)) void fn_009aa2c0(X86 *RECOMP_CTX c) {
    {   /* 009aa2c0 PUSH 0x3f000000 */
        uint32_t v_ = 0x3f000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aa2c5 PUSH 0xa15fd4 */
        uint32_t v_ = 0xa15fd4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade1d8u;  /* 009aa2ca MOV ECX,0xade1d8 */
    {   /* 009aa2cf CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aa2d4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9aa2cfu; recomp_jump(c, 0x9aa2d4u); return;
}
__attribute__((noinline)) void fn_009aa2d4(X86 *RECOMP_CTX c) {
    {   /* 009aa2d4 PUSH 0x9e3080 */
        uint32_t v_ = 0x9e3080u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aa2d9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aa2deu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aa2d9u; recomp_jump(c, 0x9aa2deu); return;
}
__attribute__((noinline)) void fn_009aa2de(X86 *RECOMP_CTX c) {
    {   /* 009aa2de POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aa2df RET */
}
__attribute__((noinline)) void fn_009aa2e0(X86 *RECOMP_CTX c) {
    {   /* 009aa2e0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aa2e2 PUSH 0xa15ff4 */
        uint32_t v_ = 0xa15ff4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade180u;  /* 009aa2e7 MOV ECX,0xade180 */
    {   /* 009aa2ec CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aa2f1u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9aa2ecu; recomp_jump(c, 0x9aa2f1u); return;
}
__attribute__((noinline)) void fn_009aa2f1(X86 *RECOMP_CTX c) {
    {   /* 009aa2f1 PUSH 0x9e3090 */
        uint32_t v_ = 0x9e3090u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aa2f6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aa2fbu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aa2f6u; recomp_jump(c, 0x9aa2fbu); return;
}
__attribute__((noinline)) void fn_009aa2fb(X86 *RECOMP_CTX c) {
    {   /* 009aa2fb POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aa2fc RET */
}
__attribute__((noinline)) void fn_009aa300(X86 *RECOMP_CTX c) {
    {   /* 009aa300 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aa302 PUSH 0xa16014 */
        uint32_t v_ = 0xa16014u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd9b8u;  /* 009aa307 MOV ECX,0xadd9b8 */
    {   /* 009aa30c CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aa311u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9aa30cu; recomp_jump(c, 0x9aa311u); return;
}
__attribute__((noinline)) void fn_009aa311(X86 *RECOMP_CTX c) {
    {   /* 009aa311 PUSH 0x9e30a0 */
        uint32_t v_ = 0x9e30a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aa316 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aa31bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aa316u; recomp_jump(c, 0x9aa31bu); return;
}
__attribute__((noinline)) void fn_009aa31b(X86 *RECOMP_CTX c) {
    {   /* 009aa31b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aa31c RET */
}
__attribute__((noinline)) void fn_009aa320(X86 *RECOMP_CTX c) {
    {   /* 009aa320 PUSH 0x3fc00000 */
        uint32_t v_ = 0x3fc00000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aa325 PUSH 0xa16034 */
        uint32_t v_ = 0xa16034u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xaddd38u;  /* 009aa32a MOV ECX,0xaddd38 */
    {   /* 009aa32f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aa334u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9aa32fu; recomp_jump(c, 0x9aa334u); return;
}
__attribute__((noinline)) void fn_009aa334(X86 *RECOMP_CTX c) {
    {   /* 009aa334 PUSH 0x9e30b0 */
        uint32_t v_ = 0x9e30b0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aa339 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aa33eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aa339u; recomp_jump(c, 0x9aa33eu); return;
}
__attribute__((noinline)) void fn_009aa33e(X86 *RECOMP_CTX c) {
    {   /* 009aa33e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aa33f RET */
}
__attribute__((noinline)) void fn_009aa340(X86 *RECOMP_CTX c) {
    {   /* 009aa340 PUSH 0x3fc00000 */
        uint32_t v_ = 0x3fc00000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aa345 PUSH 0xa16054 */
        uint32_t v_ = 0xa16054u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadddc8u;  /* 009aa34a MOV ECX,0xadddc8 */
    {   /* 009aa34f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aa354u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9aa34fu; recomp_jump(c, 0x9aa354u); return;
}
__attribute__((noinline)) void fn_009aa354(X86 *RECOMP_CTX c) {
    {   /* 009aa354 PUSH 0x9e30c0 */
        uint32_t v_ = 0x9e30c0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aa359 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aa35eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aa359u; recomp_jump(c, 0x9aa35eu); return;
}
__attribute__((noinline)) void fn_009aa35e(X86 *RECOMP_CTX c) {
    {   /* 009aa35e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aa35f RET */
}
__attribute__((noinline)) void fn_009aa360(X86 *RECOMP_CTX c) {
    {   /* 009aa360 PUSH 0x3f000000 */
        uint32_t v_ = 0x3f000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aa365 PUSH 0xa16074 */
        uint32_t v_ = 0xa16074u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade058u;  /* 009aa36a MOV ECX,0xade058 */
    {   /* 009aa36f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aa374u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9aa36fu; recomp_jump(c, 0x9aa374u); return;
}
__attribute__((noinline)) void fn_009aa374(X86 *RECOMP_CTX c) {
    {   /* 009aa374 PUSH 0x9e30d0 */
        uint32_t v_ = 0x9e30d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aa379 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aa37eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aa379u; recomp_jump(c, 0x9aa37eu); return;
}
__attribute__((noinline)) void fn_009aa37e(X86 *RECOMP_CTX c) {
    {   /* 009aa37e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aa37f RET */
}
__attribute__((noinline)) void fn_009aa380(X86 *RECOMP_CTX c) {
    {   /* 009aa380 PUSH 0x3f000000 */
        uint32_t v_ = 0x3f000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aa385 PUSH 0xa16098 */
        uint32_t v_ = 0xa16098u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xaddc98u;  /* 009aa38a MOV ECX,0xaddc98 */
    {   /* 009aa38f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aa394u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9aa38fu; recomp_jump(c, 0x9aa394u); return;
}
__attribute__((noinline)) void fn_009aa394(X86 *RECOMP_CTX c) {
    {   /* 009aa394 PUSH 0x9e30e0 */
        uint32_t v_ = 0x9e30e0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aa399 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aa39eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aa399u; recomp_jump(c, 0x9aa39eu); return;
}
__attribute__((noinline)) void fn_009aa39e(X86 *RECOMP_CTX c) {
    {   /* 009aa39e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aa39f RET */
}
__attribute__((noinline)) void fn_009aa3a0(X86 *RECOMP_CTX c) {
    {   /* 009aa3a0 PUSH 0x3f000000 */
        uint32_t v_ = 0x3f000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aa3a5 PUSH 0xa160bc */
        uint32_t v_ = 0xa160bcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xaddaf8u;  /* 009aa3aa MOV ECX,0xaddaf8 */
    {   /* 009aa3af CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aa3b4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9aa3afu; recomp_jump(c, 0x9aa3b4u); return;
}
__attribute__((noinline)) void fn_009aa3b4(X86 *RECOMP_CTX c) {
    {   /* 009aa3b4 PUSH 0x9e30f0 */
        uint32_t v_ = 0x9e30f0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aa3b9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aa3beu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aa3b9u; recomp_jump(c, 0x9aa3beu); return;
}
__attribute__((noinline)) void fn_009aa3be(X86 *RECOMP_CTX c) {
    {   /* 009aa3be POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aa3bf RET */
}
__attribute__((noinline)) void fn_009aa3c0(X86 *RECOMP_CTX c) {
    {   /* 009aa3c0 PUSH 0x2d */
        uint32_t v_ = 0x2du;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aa3c2 PUSH 0xa160d8 */
        uint32_t v_ = 0xa160d8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd9c8u;  /* 009aa3c7 MOV ECX,0xadd9c8 */
    {   /* 009aa3cc CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aa3d1u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x9aa3ccu; recomp_jump(c, 0x9aa3d1u); return;
}
__attribute__((noinline)) void fn_009aa3d1(X86 *RECOMP_CTX c) {
    {   /* 009aa3d1 PUSH 0x9e3100 */
        uint32_t v_ = 0x9e3100u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aa3d6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aa3dbu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aa3d6u; recomp_jump(c, 0x9aa3dbu); return;
}
__attribute__((noinline)) void fn_009aa3db(X86 *RECOMP_CTX c) {
    {   /* 009aa3db POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aa3dc RET */
}
__attribute__((noinline)) void fn_009aa3e0(X86 *RECOMP_CTX c) {
    {   /* 009aa3e0 PUSH 0x50 */
        uint32_t v_ = 0x50u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aa3e2 PUSH 0xa160f4 */
        uint32_t v_ = 0xa160f4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xaddc30u;  /* 009aa3e7 MOV ECX,0xaddc30 */
    {   /* 009aa3ec CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aa3f1u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x9aa3ecu; recomp_jump(c, 0x9aa3f1u); return;
}
__attribute__((noinline)) void fn_009aa3f1(X86 *RECOMP_CTX c) {
    {   /* 009aa3f1 PUSH 0x9e3110 */
        uint32_t v_ = 0x9e3110u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aa3f6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aa3fbu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aa3f6u; recomp_jump(c, 0x9aa3fbu); return;
}
__attribute__((noinline)) void fn_009aa3fb(X86 *RECOMP_CTX c) {
    {   /* 009aa3fb POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aa3fc RET */
}
__attribute__((noinline)) void fn_009aa400(X86 *RECOMP_CTX c) {
    {   /* 009aa400 PUSH 0x461c4000 */
        uint32_t v_ = 0x461c4000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aa405 PUSH 0xa16118 */
        uint32_t v_ = 0xa16118u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xaddbe8u;  /* 009aa40a MOV ECX,0xaddbe8 */
    {   /* 009aa40f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aa414u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9aa40fu; recomp_jump(c, 0x9aa414u); return;
}
__attribute__((noinline)) void fn_009aa414(X86 *RECOMP_CTX c) {
    {   /* 009aa414 PUSH 0x9e3120 */
        uint32_t v_ = 0x9e3120u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aa419 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aa41eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aa419u; recomp_jump(c, 0x9aa41eu); return;
}
__attribute__((noinline)) void fn_009aa41e(X86 *RECOMP_CTX c) {
    {   /* 009aa41e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aa41f RET */
}
__attribute__((noinline)) void fn_009aa420(X86 *RECOMP_CTX c) {
    {   /* 009aa420 PUSH 0x3fa00000 */
        uint32_t v_ = 0x3fa00000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aa425 PUSH 0xa16130 */
        uint32_t v_ = 0xa16130u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xaddc60u;  /* 009aa42a MOV ECX,0xaddc60 */
    {   /* 009aa42f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aa434u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9aa42fu; recomp_jump(c, 0x9aa434u); return;
}
__attribute__((noinline)) void fn_009aa434(X86 *RECOMP_CTX c) {
    {   /* 009aa434 PUSH 0x9e3130 */
        uint32_t v_ = 0x9e3130u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aa439 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aa43eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aa439u; recomp_jump(c, 0x9aa43eu); return;
}
__attribute__((noinline)) void fn_009aa43e(X86 *RECOMP_CTX c) {
    {   /* 009aa43e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aa43f RET */
}
__attribute__((noinline)) void fn_009aa440(X86 *RECOMP_CTX c) {
    {   /* 009aa440 PUSH 0x3f000000 */
        uint32_t v_ = 0x3f000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aa445 PUSH 0xa16140 */
        uint32_t v_ = 0xa16140u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xaddeb0u;  /* 009aa44a MOV ECX,0xaddeb0 */
    {   /* 009aa44f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aa454u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9aa44fu; recomp_jump(c, 0x9aa454u); return;
}
__attribute__((noinline)) void fn_009aa454(X86 *RECOMP_CTX c) {
    {   /* 009aa454 PUSH 0x9e3140 */
        uint32_t v_ = 0x9e3140u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aa459 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aa45eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aa459u; recomp_jump(c, 0x9aa45eu); return;
}
__attribute__((noinline)) void fn_009aa45e(X86 *RECOMP_CTX c) {
    {   /* 009aa45e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aa45f RET */
}
__attribute__((noinline)) void fn_009aa460(X86 *RECOMP_CTX c) {
    {   /* 009aa460 PUSH 0x41200000 */
        uint32_t v_ = 0x41200000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aa465 PUSH 0xa16150 */
        uint32_t v_ = 0xa16150u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadde40u;  /* 009aa46a MOV ECX,0xadde40 */
    {   /* 009aa46f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aa474u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9aa46fu; recomp_jump(c, 0x9aa474u); return;
}
__attribute__((noinline)) void fn_009aa474(X86 *RECOMP_CTX c) {
    {   /* 009aa474 PUSH 0x9e3150 */
        uint32_t v_ = 0x9e3150u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aa479 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aa47eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aa479u; recomp_jump(c, 0x9aa47eu); return;
}
__attribute__((noinline)) void fn_009aa47e(X86 *RECOMP_CTX c) {
    {   /* 009aa47e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aa47f RET */
}
__attribute__((noinline)) void fn_009aa480(X86 *RECOMP_CTX c) {
    {   /* 009aa480 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aa482 PUSH 0xa16164 */
        uint32_t v_ = 0xa16164u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xaddfb0u;  /* 009aa487 MOV ECX,0xaddfb0 */
    {   /* 009aa48c CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aa491u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9aa48cu; recomp_jump(c, 0x9aa491u); return;
}
__attribute__((noinline)) void fn_009aa491(X86 *RECOMP_CTX c) {
    {   /* 009aa491 PUSH 0x9e3160 */
        uint32_t v_ = 0x9e3160u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aa496 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aa49bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aa496u; recomp_jump(c, 0x9aa49bu); return;
}
__attribute__((noinline)) void fn_009aa49b(X86 *RECOMP_CTX c) {
    {   /* 009aa49b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aa49c RET */
}
__attribute__((noinline)) void fn_009aa4a0(X86 *RECOMP_CTX c) {
    {   /* 009aa4a0 PUSH 0x41000000 */
        uint32_t v_ = 0x41000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aa4a5 PUSH 0xa16178 */
        uint32_t v_ = 0xa16178u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd930u;  /* 009aa4aa MOV ECX,0xadd930 */
    {   /* 009aa4af CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aa4b4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9aa4afu; recomp_jump(c, 0x9aa4b4u); return;
}
__attribute__((noinline)) void fn_009aa4b4(X86 *RECOMP_CTX c) {
    {   /* 009aa4b4 PUSH 0x9e3170 */
        uint32_t v_ = 0x9e3170u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aa4b9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aa4beu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aa4b9u; recomp_jump(c, 0x9aa4beu); return;
}
__attribute__((noinline)) void fn_009aa4be(X86 *RECOMP_CTX c) {
    {   /* 009aa4be POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aa4bf RET */
}
__attribute__((noinline)) void fn_009aa4c0(X86 *RECOMP_CTX c) {
    {   /* 009aa4c0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aa4c2 PUSH 0xa16188 */
        uint32_t v_ = 0xa16188u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade0b8u;  /* 009aa4c7 MOV ECX,0xade0b8 */
    {   /* 009aa4cc CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aa4d1u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9aa4ccu; recomp_jump(c, 0x9aa4d1u); return;
}
__attribute__((noinline)) void fn_009aa4d1(X86 *RECOMP_CTX c) {
    {   /* 009aa4d1 PUSH 0x9e3180 */
        uint32_t v_ = 0x9e3180u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aa4d6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aa4dbu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aa4d6u; recomp_jump(c, 0x9aa4dbu); return;
}
__attribute__((noinline)) void fn_009aa4db(X86 *RECOMP_CTX c) {
    {   /* 009aa4db POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aa4dc RET */
}
__attribute__((noinline)) void fn_009aa4e0(X86 *RECOMP_CTX c) {
    {   /* 009aa4e0 PUSH 0x40800000 */
        uint32_t v_ = 0x40800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aa4e5 PUSH 0xa16198 */
        uint32_t v_ = 0xa16198u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd9c0u;  /* 009aa4ea MOV ECX,0xadd9c0 */
    {   /* 009aa4ef CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aa4f4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9aa4efu; recomp_jump(c, 0x9aa4f4u); return;
}
__attribute__((noinline)) void fn_009aa4f4(X86 *RECOMP_CTX c) {
    {   /* 009aa4f4 PUSH 0x9e3190 */
        uint32_t v_ = 0x9e3190u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aa4f9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aa4feu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aa4f9u; recomp_jump(c, 0x9aa4feu); return;
}
__attribute__((noinline)) void fn_009aa4fe(X86 *RECOMP_CTX c) {
    {   /* 009aa4fe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aa4ff RET */
}
__attribute__((noinline)) void fn_009aa500(X86 *RECOMP_CTX c) {
    {   /* 009aa500 PUSH 0x40800000 */
        uint32_t v_ = 0x40800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aa505 PUSH 0xa161ac */
        uint32_t v_ = 0xa161acu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xaddfc8u;  /* 009aa50a MOV ECX,0xaddfc8 */
    {   /* 009aa50f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aa514u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9aa50fu; recomp_jump(c, 0x9aa514u); return;
}
__attribute__((noinline)) void fn_009aa514(X86 *RECOMP_CTX c) {
    {   /* 009aa514 PUSH 0x9e31a0 */
        uint32_t v_ = 0x9e31a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aa519 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aa51eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aa519u; recomp_jump(c, 0x9aa51eu); return;
}
__attribute__((noinline)) void fn_009aa51e(X86 *RECOMP_CTX c) {
    {   /* 009aa51e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aa51f RET */
}
__attribute__((noinline)) void fn_009aa520(X86 *RECOMP_CTX c) {
    {   /* 009aa520 PUSH 0x40a00000 */
        uint32_t v_ = 0x40a00000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aa525 PUSH 0xa161c0 */
        uint32_t v_ = 0xa161c0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xaddb30u;  /* 009aa52a MOV ECX,0xaddb30 */
    {   /* 009aa52f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aa534u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9aa52fu; recomp_jump(c, 0x9aa534u); return;
}
__attribute__((noinline)) void fn_009aa534(X86 *RECOMP_CTX c) {
    {   /* 009aa534 PUSH 0x9e31b0 */
        uint32_t v_ = 0x9e31b0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aa539 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aa53eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aa539u; recomp_jump(c, 0x9aa53eu); return;
}
__attribute__((noinline)) void fn_009aa53e(X86 *RECOMP_CTX c) {
    {   /* 009aa53e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aa53f RET */
}
__attribute__((noinline)) void fn_009aa540(X86 *RECOMP_CTX c) {
    {   /* 009aa540 PUSH 0x41200000 */
        uint32_t v_ = 0x41200000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aa545 PUSH 0xa161e0 */
        uint32_t v_ = 0xa161e0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xaddca0u;  /* 009aa54a MOV ECX,0xaddca0 */
    {   /* 009aa54f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aa554u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9aa54fu; recomp_jump(c, 0x9aa554u); return;
}
__attribute__((noinline)) void fn_009aa554(X86 *RECOMP_CTX c) {
    {   /* 009aa554 PUSH 0x9e31c0 */
        uint32_t v_ = 0x9e31c0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aa559 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aa55eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aa559u; recomp_jump(c, 0x9aa55eu); return;
}
__attribute__((noinline)) void fn_009aa55e(X86 *RECOMP_CTX c) {
    {   /* 009aa55e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aa55f RET */
}
__attribute__((noinline)) void fn_009aa560(X86 *RECOMP_CTX c) {
    {   /* 009aa560 PUSH 0x3f000000 */
        uint32_t v_ = 0x3f000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aa565 PUSH 0xa161f8 */
        uint32_t v_ = 0xa161f8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xaddef8u;  /* 009aa56a MOV ECX,0xaddef8 */
    {   /* 009aa56f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aa574u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9aa56fu; recomp_jump(c, 0x9aa574u); return;
}
__attribute__((noinline)) void fn_009aa574(X86 *RECOMP_CTX c) {
    {   /* 009aa574 PUSH 0x9e31d0 */
        uint32_t v_ = 0x9e31d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aa579 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aa57eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aa579u; recomp_jump(c, 0x9aa57eu); return;
}
__attribute__((noinline)) void fn_009aa57e(X86 *RECOMP_CTX c) {
    {   /* 009aa57e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aa57f RET */
}
__attribute__((noinline)) void fn_009aa580(X86 *RECOMP_CTX c) {
    {   /* 009aa580 PUSH 0x3e4ccccd */
        uint32_t v_ = 0x3e4ccccdu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aa585 PUSH 0xa16210 */
        uint32_t v_ = 0xa16210u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xaddec8u;  /* 009aa58a MOV ECX,0xaddec8 */
    {   /* 009aa58f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aa594u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9aa58fu; recomp_jump(c, 0x9aa594u); return;
}
__attribute__((noinline)) void fn_009aa594(X86 *RECOMP_CTX c) {
    {   /* 009aa594 PUSH 0x9e31e0 */
        uint32_t v_ = 0x9e31e0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aa599 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aa59eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aa599u; recomp_jump(c, 0x9aa59eu); return;
}
__attribute__((noinline)) void fn_009aa59e(X86 *RECOMP_CTX c) {
    {   /* 009aa59e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aa59f RET */
}
__attribute__((noinline)) void fn_009aa5a0(X86 *RECOMP_CTX c) {
    {   /* 009aa5a0 PUSH 0x3fc00000 */
        uint32_t v_ = 0x3fc00000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aa5a5 PUSH 0xa16228 */
        uint32_t v_ = 0xa16228u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadda38u;  /* 009aa5aa MOV ECX,0xadda38 */
    {   /* 009aa5af CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aa5b4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9aa5afu; recomp_jump(c, 0x9aa5b4u); return;
}
__attribute__((noinline)) void fn_009aa5b4(X86 *RECOMP_CTX c) {
    {   /* 009aa5b4 PUSH 0x9e31f0 */
        uint32_t v_ = 0x9e31f0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aa5b9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aa5beu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aa5b9u; recomp_jump(c, 0x9aa5beu); return;
}
__attribute__((noinline)) void fn_009aa5be(X86 *RECOMP_CTX c) {
    {   /* 009aa5be POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aa5bf RET */
}
__attribute__((noinline)) void fn_009aa5c0(X86 *RECOMP_CTX c) {
    {   /* 009aa5c0 PUSH 0x3f000000 */
        uint32_t v_ = 0x3f000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aa5c5 PUSH 0xa16238 */
        uint32_t v_ = 0xa16238u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade160u;  /* 009aa5ca MOV ECX,0xade160 */
    {   /* 009aa5cf CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aa5d4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9aa5cfu; recomp_jump(c, 0x9aa5d4u); return;
}
__attribute__((noinline)) void fn_009aa5d4(X86 *RECOMP_CTX c) {
    {   /* 009aa5d4 PUSH 0x9e3200 */
        uint32_t v_ = 0x9e3200u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aa5d9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aa5deu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aa5d9u; recomp_jump(c, 0x9aa5deu); return;
}
__attribute__((noinline)) void fn_009aa5de(X86 *RECOMP_CTX c) {
    {   /* 009aa5de POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aa5df RET */
}
__attribute__((noinline)) void fn_009aa5e0(X86 *RECOMP_CTX c) {
    {   /* 009aa5e0 PUSH 0x43960000 */
        uint32_t v_ = 0x43960000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aa5e5 PUSH 0xa16250 */
        uint32_t v_ = 0xa16250u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd990u;  /* 009aa5ea MOV ECX,0xadd990 */
    {   /* 009aa5ef CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aa5f4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9aa5efu; recomp_jump(c, 0x9aa5f4u); return;
}
__attribute__((noinline)) void fn_009aa5f4(X86 *RECOMP_CTX c) {
    {   /* 009aa5f4 PUSH 0x9e3210 */
        uint32_t v_ = 0x9e3210u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aa5f9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aa5feu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aa5f9u; recomp_jump(c, 0x9aa5feu); return;
}
__attribute__((noinline)) void fn_009aa5fe(X86 *RECOMP_CTX c) {
    {   /* 009aa5fe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aa5ff RET */
}
__attribute__((noinline)) void fn_009aa600(X86 *RECOMP_CTX c) {
    {   /* 009aa600 PUSH 0xc1200000 */
        uint32_t v_ = 0xc1200000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aa605 PUSH 0xa16260 */
        uint32_t v_ = 0xa16260u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadde20u;  /* 009aa60a MOV ECX,0xadde20 */
    {   /* 009aa60f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aa614u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9aa60fu; recomp_jump(c, 0x9aa614u); return;
}
__attribute__((noinline)) void fn_009aa614(X86 *RECOMP_CTX c) {
    {   /* 009aa614 PUSH 0x9e3220 */
        uint32_t v_ = 0x9e3220u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aa619 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aa61eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aa619u; recomp_jump(c, 0x9aa61eu); return;
}
__attribute__((noinline)) void fn_009aa61e(X86 *RECOMP_CTX c) {
    {   /* 009aa61e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aa61f RET */
}
__attribute__((noinline)) void fn_009aa620(X86 *RECOMP_CTX c) {
    {   /* 009aa620 PUSH 0x411e6666 */
        uint32_t v_ = 0x411e6666u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aa625 PUSH 0xa16270 */
        uint32_t v_ = 0xa16270u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xaddab0u;  /* 009aa62a MOV ECX,0xaddab0 */
    {   /* 009aa62f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aa634u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9aa62fu; recomp_jump(c, 0x9aa634u); return;
}
__attribute__((noinline)) void fn_009aa634(X86 *RECOMP_CTX c) {
    {   /* 009aa634 PUSH 0x9e3230 */
        uint32_t v_ = 0x9e3230u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aa639 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aa63eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aa639u; recomp_jump(c, 0x9aa63eu); return;
}
__attribute__((noinline)) void fn_009aa63e(X86 *RECOMP_CTX c) {
    {   /* 009aa63e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aa63f RET */
}
__attribute__((noinline)) void fn_009aa640(X86 *RECOMP_CTX c) {
    {   /* 009aa640 PUSH 0x40a00000 */
        uint32_t v_ = 0x40a00000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aa645 PUSH 0xa16280 */
        uint32_t v_ = 0xa16280u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xaddcb0u;  /* 009aa64a MOV ECX,0xaddcb0 */
    {   /* 009aa64f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aa654u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9aa64fu; recomp_jump(c, 0x9aa654u); return;
}
__attribute__((noinline)) void fn_009aa654(X86 *RECOMP_CTX c) {
    {   /* 009aa654 PUSH 0x9e3240 */
        uint32_t v_ = 0x9e3240u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aa659 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aa65eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aa659u; recomp_jump(c, 0x9aa65eu); return;
}
__attribute__((noinline)) void fn_009aa65e(X86 *RECOMP_CTX c) {
    {   /* 009aa65e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aa65f RET */
}
__attribute__((noinline)) void fn_009aa660(X86 *RECOMP_CTX c) {
    {   /* 009aa660 PUSH 0x3f0ccccd */
        uint32_t v_ = 0x3f0ccccdu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aa665 PUSH 0xa16290 */
        uint32_t v_ = 0xa16290u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xaddc80u;  /* 009aa66a MOV ECX,0xaddc80 */
    {   /* 009aa66f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aa674u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9aa66fu; recomp_jump(c, 0x9aa674u); return;
}
__attribute__((noinline)) void fn_009aa674(X86 *RECOMP_CTX c) {
    {   /* 009aa674 PUSH 0x9e3250 */
        uint32_t v_ = 0x9e3250u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aa679 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aa67eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aa679u; recomp_jump(c, 0x9aa67eu); return;
}
__attribute__((noinline)) void fn_009aa67e(X86 *RECOMP_CTX c) {
    {   /* 009aa67e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aa67f RET */
}
__attribute__((noinline)) void fn_009aa680(X86 *RECOMP_CTX c) {
    {   /* 009aa680 PUSH 0x42200000 */
        uint32_t v_ = 0x42200000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aa685 PUSH 0xa162a4 */
        uint32_t v_ = 0xa162a4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xaddf68u;  /* 009aa68a MOV ECX,0xaddf68 */
    {   /* 009aa68f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aa694u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9aa68fu; recomp_jump(c, 0x9aa694u); return;
}
__attribute__((noinline)) void fn_009aa694(X86 *RECOMP_CTX c) {
    {   /* 009aa694 PUSH 0x9e3260 */
        uint32_t v_ = 0x9e3260u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aa699 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aa69eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aa699u; recomp_jump(c, 0x9aa69eu); return;
}
__attribute__((noinline)) void fn_009aa69e(X86 *RECOMP_CTX c) {
    {   /* 009aa69e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aa69f RET */
}
__attribute__((noinline)) void fn_009aa6a0(X86 *RECOMP_CTX c) {
    {   /* 009aa6a0 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aa6a5 PUSH 0xa162b8 */
        uint32_t v_ = 0xa162b8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd910u;  /* 009aa6aa MOV ECX,0xadd910 */
    {   /* 009aa6af CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aa6b4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9aa6afu; recomp_jump(c, 0x9aa6b4u); return;
}
__attribute__((noinline)) void fn_009aa6b4(X86 *RECOMP_CTX c) {
    {   /* 009aa6b4 PUSH 0x9e3270 */
        uint32_t v_ = 0x9e3270u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aa6b9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aa6beu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aa6b9u; recomp_jump(c, 0x9aa6beu); return;
}
__attribute__((noinline)) void fn_009aa6be(X86 *RECOMP_CTX c) {
    {   /* 009aa6be POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aa6bf RET */
}
__attribute__((noinline)) void fn_009aa6c0(X86 *RECOMP_CTX c) {
    {   /* 009aa6c0 PUSH 0x3c23d70a */
        uint32_t v_ = 0x3c23d70au;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aa6c5 PUSH 0xa162cc */
        uint32_t v_ = 0xa162ccu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade178u;  /* 009aa6ca MOV ECX,0xade178 */
    {   /* 009aa6cf CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aa6d4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9aa6cfu; recomp_jump(c, 0x9aa6d4u); return;
}
__attribute__((noinline)) void fn_009aa6d4(X86 *RECOMP_CTX c) {
    {   /* 009aa6d4 PUSH 0x9e3280 */
        uint32_t v_ = 0x9e3280u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aa6d9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aa6deu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aa6d9u; recomp_jump(c, 0x9aa6deu); return;
}
__attribute__((noinline)) void fn_009aa6de(X86 *RECOMP_CTX c) {
    {   /* 009aa6de POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aa6df RET */
}
__attribute__((noinline)) void fn_009aa6e0(X86 *RECOMP_CTX c) {
    {   /* 009aa6e0 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aa6e2 PUSH 0xa162e4 */
        uint32_t v_ = 0xa162e4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xaddd98u;  /* 009aa6e7 MOV ECX,0xaddd98 */
    {   /* 009aa6ec CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aa6f1u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x9aa6ecu; recomp_jump(c, 0x9aa6f1u); return;
}
__attribute__((noinline)) void fn_009aa6f1(X86 *RECOMP_CTX c) {
    {   /* 009aa6f1 PUSH 0x9e3290 */
        uint32_t v_ = 0x9e3290u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aa6f6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aa6fbu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aa6f6u; recomp_jump(c, 0x9aa6fbu); return;
}
__attribute__((noinline)) void fn_009aa6fb(X86 *RECOMP_CTX c) {
    {   /* 009aa6fb POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aa6fc RET */
}
__attribute__((noinline)) void fn_009aa700(X86 *RECOMP_CTX c) {
    {   /* 009aa700 PUSH 0xc8 */
        uint32_t v_ = 0xc8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aa705 PUSH 0xa16300 */
        uint32_t v_ = 0xa16300u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd8f8u;  /* 009aa70a MOV ECX,0xadd8f8 */
    {   /* 009aa70f CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aa714u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x9aa70fu; recomp_jump(c, 0x9aa714u); return;
}
__attribute__((noinline)) void fn_009aa714(X86 *RECOMP_CTX c) {
    {   /* 009aa714 PUSH 0x9e32a0 */
        uint32_t v_ = 0x9e32a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aa719 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aa71eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aa719u; recomp_jump(c, 0x9aa71eu); return;
}
__attribute__((noinline)) void fn_009aa71e(X86 *RECOMP_CTX c) {
    {   /* 009aa71e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aa71f RET */
}
__attribute__((noinline)) void fn_009aa720(X86 *RECOMP_CTX c) {
    {   /* 009aa720 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aa725 PUSH 0xa1631c */
        uint32_t v_ = 0xa1631cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade220u;  /* 009aa72a MOV ECX,0xade220 */
    {   /* 009aa72f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aa734u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9aa72fu; recomp_jump(c, 0x9aa734u); return;
}
__attribute__((noinline)) void fn_009aa734(X86 *RECOMP_CTX c) {
    {   /* 009aa734 PUSH 0x9e32b0 */
        uint32_t v_ = 0x9e32b0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aa739 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aa73eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aa739u; recomp_jump(c, 0x9aa73eu); return;
}
__attribute__((noinline)) void fn_009aa73e(X86 *RECOMP_CTX c) {
    {   /* 009aa73e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aa73f RET */
}
__attribute__((noinline)) void fn_009aa740(X86 *RECOMP_CTX c) {
    {   /* 009aa740 PUSH 0x3f400000 */
        uint32_t v_ = 0x3f400000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aa745 PUSH 0xa1633c */
        uint32_t v_ = 0xa1633cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xaddc50u;  /* 009aa74a MOV ECX,0xaddc50 */
    {   /* 009aa74f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aa754u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9aa74fu; recomp_jump(c, 0x9aa754u); return;
}
__attribute__((noinline)) void fn_009aa754(X86 *RECOMP_CTX c) {
    {   /* 009aa754 PUSH 0x9e32c0 */
        uint32_t v_ = 0x9e32c0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aa759 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aa75eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aa759u; recomp_jump(c, 0x9aa75eu); return;
}
__attribute__((noinline)) void fn_009aa75e(X86 *RECOMP_CTX c) {
    {   /* 009aa75e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aa75f RET */
}
__attribute__((noinline)) void fn_009aa760(X86 *RECOMP_CTX c) {
    {   /* 009aa760 PUSH 0x3f000000 */
        uint32_t v_ = 0x3f000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aa765 PUSH 0xa16360 */
        uint32_t v_ = 0xa16360u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xaddc40u;  /* 009aa76a MOV ECX,0xaddc40 */
    {   /* 009aa76f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aa774u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9aa76fu; recomp_jump(c, 0x9aa774u); return;
}
__attribute__((noinline)) void fn_009aa774(X86 *RECOMP_CTX c) {
    {   /* 009aa774 PUSH 0x9e32d0 */
        uint32_t v_ = 0x9e32d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aa779 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aa77eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aa779u; recomp_jump(c, 0x9aa77eu); return;
}
__attribute__((noinline)) void fn_009aa77e(X86 *RECOMP_CTX c) {
    {   /* 009aa77e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aa77f RET */
}
__attribute__((noinline)) void fn_009aa780(X86 *RECOMP_CTX c) {
    {   /* 009aa780 PUSH 0x3e800000 */
        uint32_t v_ = 0x3e800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aa785 PUSH 0xa16384 */
        uint32_t v_ = 0xa16384u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade010u;  /* 009aa78a MOV ECX,0xade010 */
    {   /* 009aa78f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aa794u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9aa78fu; recomp_jump(c, 0x9aa794u); return;
}
__attribute__((noinline)) void fn_009aa794(X86 *RECOMP_CTX c) {
    {   /* 009aa794 PUSH 0x9e32e0 */
        uint32_t v_ = 0x9e32e0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aa799 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aa79eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aa799u; recomp_jump(c, 0x9aa79eu); return;
}
__attribute__((noinline)) void fn_009aa79e(X86 *RECOMP_CTX c) {
    {   /* 009aa79e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aa79f RET */
}
__attribute__((noinline)) void fn_009aa7a0(X86 *RECOMP_CTX c) {
    {   /* 009aa7a0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aa7a2 PUSH 0xa163a4 */
        uint32_t v_ = 0xa163a4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd848u;  /* 009aa7a7 MOV ECX,0xadd848 */
    {   /* 009aa7ac CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aa7b1u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9aa7acu; recomp_jump(c, 0x9aa7b1u); return;
}
__attribute__((noinline)) void fn_009aa7b1(X86 *RECOMP_CTX c) {
    {   /* 009aa7b1 PUSH 0x9e32f0 */
        uint32_t v_ = 0x9e32f0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aa7b6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aa7bbu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aa7b6u; recomp_jump(c, 0x9aa7bbu); return;
}
__attribute__((noinline)) void fn_009aa7bb(X86 *RECOMP_CTX c) {
    {   /* 009aa7bb POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aa7bc RET */
}
__attribute__((noinline)) void fn_009aa7c0(X86 *RECOMP_CTX c) {
    {   /* 009aa7c0 PUSH 0xa */
        uint32_t v_ = 0xau;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aa7c2 PUSH 0xa163c4 */
        uint32_t v_ = 0xa163c4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadde38u;  /* 009aa7c7 MOV ECX,0xadde38 */
    {   /* 009aa7cc CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aa7d1u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x9aa7ccu; recomp_jump(c, 0x9aa7d1u); return;
}
__attribute__((noinline)) void fn_009aa7d1(X86 *RECOMP_CTX c) {
    {   /* 009aa7d1 PUSH 0x9e3300 */
        uint32_t v_ = 0x9e3300u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aa7d6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aa7dbu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aa7d6u; recomp_jump(c, 0x9aa7dbu); return;
}
__attribute__((noinline)) void fn_009aa7db(X86 *RECOMP_CTX c) {
    {   /* 009aa7db POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aa7dc RET */
}
__attribute__((noinline)) void fn_009aa7e0(X86 *RECOMP_CTX c) {
    {   /* 009aa7e0 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aa7e2 PUSH 0xa163d8 */
        uint32_t v_ = 0xa163d8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade240u;  /* 009aa7e7 MOV ECX,0xade240 */
    {   /* 009aa7ec CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aa7f1u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x9aa7ecu; recomp_jump(c, 0x9aa7f1u); return;
}
__attribute__((noinline)) void fn_009aa7f1(X86 *RECOMP_CTX c) {
    {   /* 009aa7f1 PUSH 0x9e3310 */
        uint32_t v_ = 0x9e3310u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aa7f6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aa7fbu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aa7f6u; recomp_jump(c, 0x9aa7fbu); return;
}
__attribute__((noinline)) void fn_009aa7fb(X86 *RECOMP_CTX c) {
    {   /* 009aa7fb POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aa7fc RET */
}
__attribute__((noinline)) void fn_009aa800(X86 *RECOMP_CTX c) {
    {   /* 009aa800 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aa802 PUSH 0xa163e8 */
        uint32_t v_ = 0xa163e8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadda48u;  /* 009aa807 MOV ECX,0xadda48 */
    {   /* 009aa80c CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aa811u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x9aa80cu; recomp_jump(c, 0x9aa811u); return;
}
__attribute__((noinline)) void fn_009aa811(X86 *RECOMP_CTX c) {
    {   /* 009aa811 PUSH 0x9e3320 */
        uint32_t v_ = 0x9e3320u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aa816 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aa81bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aa816u; recomp_jump(c, 0x9aa81bu); return;
}
__attribute__((noinline)) void fn_009aa81b(X86 *RECOMP_CTX c) {
    {   /* 009aa81b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aa81c RET */
}
__attribute__((noinline)) void fn_009aa820(X86 *RECOMP_CTX c) {
    {   /* 009aa820 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aa822 PUSH 0xa163f8 */
        uint32_t v_ = 0xa163f8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade008u;  /* 009aa827 MOV ECX,0xade008 */
    {   /* 009aa82c CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aa831u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x9aa82cu; recomp_jump(c, 0x9aa831u); return;
}
__attribute__((noinline)) void fn_009aa831(X86 *RECOMP_CTX c) {
    {   /* 009aa831 PUSH 0x9e3330 */
        uint32_t v_ = 0x9e3330u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aa836 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aa83bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aa836u; recomp_jump(c, 0x9aa83bu); return;
}
__attribute__((noinline)) void fn_009aa83b(X86 *RECOMP_CTX c) {
    {   /* 009aa83b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aa83c RET */
}
__attribute__((noinline)) void fn_009aa840(X86 *RECOMP_CTX c) {
    {   /* 009aa840 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aa842 PUSH 0xa16408 */
        uint32_t v_ = 0xa16408u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade018u;  /* 009aa847 MOV ECX,0xade018 */
    {   /* 009aa84c CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aa851u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x9aa84cu; recomp_jump(c, 0x9aa851u); return;
}
__attribute__((noinline)) void fn_009aa851(X86 *RECOMP_CTX c) {
    {   /* 009aa851 PUSH 0x9e3340 */
        uint32_t v_ = 0x9e3340u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aa856 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aa85bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aa856u; recomp_jump(c, 0x9aa85bu); return;
}
__attribute__((noinline)) void fn_009aa85b(X86 *RECOMP_CTX c) {
    {   /* 009aa85b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aa85c RET */
}
__attribute__((noinline)) void fn_009aa860(X86 *RECOMP_CTX c) {
    {   /* 009aa860 PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aa862 PUSH 0xa16418 */
        uint32_t v_ = 0xa16418u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xaddcd0u;  /* 009aa867 MOV ECX,0xaddcd0 */
    {   /* 009aa86c CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aa871u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x9aa86cu; recomp_jump(c, 0x9aa871u); return;
}
__attribute__((noinline)) void fn_009aa871(X86 *RECOMP_CTX c) {
    {   /* 009aa871 PUSH 0x9e3350 */
        uint32_t v_ = 0x9e3350u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aa876 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aa87bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aa876u; recomp_jump(c, 0x9aa87bu); return;
}
__attribute__((noinline)) void fn_009aa87b(X86 *RECOMP_CTX c) {
    {   /* 009aa87b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aa87c RET */
}
__attribute__((noinline)) void fn_009aa880(X86 *RECOMP_CTX c) {
    {   /* 009aa880 PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aa882 PUSH 0xa16428 */
        uint32_t v_ = 0xa16428u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade0a0u;  /* 009aa887 MOV ECX,0xade0a0 */
    {   /* 009aa88c CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aa891u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x9aa88cu; recomp_jump(c, 0x9aa891u); return;
}
__attribute__((noinline)) void fn_009aa891(X86 *RECOMP_CTX c) {
    {   /* 009aa891 PUSH 0x9e3360 */
        uint32_t v_ = 0x9e3360u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aa896 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aa89bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aa896u; recomp_jump(c, 0x9aa89bu); return;
}
__attribute__((noinline)) void fn_009aa89b(X86 *RECOMP_CTX c) {
    {   /* 009aa89b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aa89c RET */
}
__attribute__((noinline)) void fn_009aa8a0(X86 *RECOMP_CTX c) {
    {   /* 009aa8a0 PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aa8a2 PUSH 0xa16438 */
        uint32_t v_ = 0xa16438u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xaddd68u;  /* 009aa8a7 MOV ECX,0xaddd68 */
    {   /* 009aa8ac CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aa8b1u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x9aa8acu; recomp_jump(c, 0x9aa8b1u); return;
}
__attribute__((noinline)) void fn_009aa8b1(X86 *RECOMP_CTX c) {
    {   /* 009aa8b1 PUSH 0x9e3370 */
        uint32_t v_ = 0x9e3370u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aa8b6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aa8bbu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aa8b6u; recomp_jump(c, 0x9aa8bbu); return;
}
__attribute__((noinline)) void fn_009aa8bb(X86 *RECOMP_CTX c) {
    {   /* 009aa8bb POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aa8bc RET */
}
__attribute__((noinline)) void fn_009aa8c0(X86 *RECOMP_CTX c) {
    {   /* 009aa8c0 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aa8c2 PUSH 0xa16448 */
        uint32_t v_ = 0xa16448u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xaddd28u;  /* 009aa8c7 MOV ECX,0xaddd28 */
    {   /* 009aa8cc CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aa8d1u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x9aa8ccu; recomp_jump(c, 0x9aa8d1u); return;
}
__attribute__((noinline)) void fn_009aa8d1(X86 *RECOMP_CTX c) {
    {   /* 009aa8d1 PUSH 0x9e3380 */
        uint32_t v_ = 0x9e3380u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aa8d6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aa8dbu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aa8d6u; recomp_jump(c, 0x9aa8dbu); return;
}
__attribute__((noinline)) void fn_009aa8db(X86 *RECOMP_CTX c) {
    {   /* 009aa8db POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aa8dc RET */
}
__attribute__((noinline)) void fn_009aa8e0(X86 *RECOMP_CTX c) {
    {   /* 009aa8e0 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aa8e2 PUSH 0xa16458 */
        uint32_t v_ = 0xa16458u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xaddf18u;  /* 009aa8e7 MOV ECX,0xaddf18 */
    {   /* 009aa8ec CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aa8f1u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x9aa8ecu; recomp_jump(c, 0x9aa8f1u); return;
}
__attribute__((noinline)) void fn_009aa8f1(X86 *RECOMP_CTX c) {
    {   /* 009aa8f1 PUSH 0x9e3390 */
        uint32_t v_ = 0x9e3390u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aa8f6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aa8fbu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aa8f6u; recomp_jump(c, 0x9aa8fbu); return;
}
__attribute__((noinline)) void fn_009aa8fb(X86 *RECOMP_CTX c) {
    {   /* 009aa8fb POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aa8fc RET */
}
__attribute__((noinline)) void fn_009aa900(X86 *RECOMP_CTX c) {
    {   /* 009aa900 PUSH 0x5 */
        uint32_t v_ = 0x5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aa902 PUSH 0xa16468 */
        uint32_t v_ = 0xa16468u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade238u;  /* 009aa907 MOV ECX,0xade238 */
    {   /* 009aa90c CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aa911u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x9aa90cu; recomp_jump(c, 0x9aa911u); return;
}
__attribute__((noinline)) void fn_009aa911(X86 *RECOMP_CTX c) {
    {   /* 009aa911 PUSH 0x9e33a0 */
        uint32_t v_ = 0x9e33a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aa916 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aa91bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aa916u; recomp_jump(c, 0x9aa91bu); return;
}
__attribute__((noinline)) void fn_009aa91b(X86 *RECOMP_CTX c) {
    {   /* 009aa91b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aa91c RET */
}
__attribute__((noinline)) void fn_009aa920(X86 *RECOMP_CTX c) {
    {   /* 009aa920 PUSH 0x3f400000 */
        uint32_t v_ = 0x3f400000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aa925 PUSH 0xa16478 */
        uint32_t v_ = 0xa16478u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade070u;  /* 009aa92a MOV ECX,0xade070 */
    {   /* 009aa92f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aa934u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9aa92fu; recomp_jump(c, 0x9aa934u); return;
}
__attribute__((noinline)) void fn_009aa934(X86 *RECOMP_CTX c) {
    {   /* 009aa934 PUSH 0x9e33b0 */
        uint32_t v_ = 0x9e33b0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aa939 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aa93eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aa939u; recomp_jump(c, 0x9aa93eu); return;
}
__attribute__((noinline)) void fn_009aa93e(X86 *RECOMP_CTX c) {
    {   /* 009aa93e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aa93f RET */
}
__attribute__((noinline)) void fn_009aa940(X86 *RECOMP_CTX c) {
    {   /* 009aa940 PUSH 0x3f400000 */
        uint32_t v_ = 0x3f400000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aa945 PUSH 0xa1648c */
        uint32_t v_ = 0xa1648cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd978u;  /* 009aa94a MOV ECX,0xadd978 */
    {   /* 009aa94f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aa954u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9aa94fu; recomp_jump(c, 0x9aa954u); return;
}
__attribute__((noinline)) void fn_009aa954(X86 *RECOMP_CTX c) {
    {   /* 009aa954 PUSH 0x9e33c0 */
        uint32_t v_ = 0x9e33c0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aa959 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aa95eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aa959u; recomp_jump(c, 0x9aa95eu); return;
}
__attribute__((noinline)) void fn_009aa95e(X86 *RECOMP_CTX c) {
    {   /* 009aa95e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aa95f RET */
}
__attribute__((noinline)) void fn_009aa960(X86 *RECOMP_CTX c) {
    {   /* 009aa960 PUSH 0x3fa00000 */
        uint32_t v_ = 0x3fa00000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aa965 PUSH 0xa164a0 */
        uint32_t v_ = 0xa164a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd890u;  /* 009aa96a MOV ECX,0xadd890 */
    {   /* 009aa96f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aa974u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9aa96fu; recomp_jump(c, 0x9aa974u); return;
}
__attribute__((noinline)) void fn_009aa974(X86 *RECOMP_CTX c) {
    {   /* 009aa974 PUSH 0x9e33d0 */
        uint32_t v_ = 0x9e33d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aa979 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aa97eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aa979u; recomp_jump(c, 0x9aa97eu); return;
}
__attribute__((noinline)) void fn_009aa97e(X86 *RECOMP_CTX c) {
    {   /* 009aa97e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aa97f RET */
}
__attribute__((noinline)) void fn_009aa980(X86 *RECOMP_CTX c) {
    {   /* 009aa980 PUSH 0x28 */
        uint32_t v_ = 0x28u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aa982 PUSH 0xa164b4 */
        uint32_t v_ = 0xa164b4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadda58u;  /* 009aa987 MOV ECX,0xadda58 */
    {   /* 009aa98c CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aa991u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x9aa98cu; recomp_jump(c, 0x9aa991u); return;
}
__attribute__((noinline)) void fn_009aa991(X86 *RECOMP_CTX c) {
    {   /* 009aa991 PUSH 0x9e33e0 */
        uint32_t v_ = 0x9e33e0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aa996 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aa99bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aa996u; recomp_jump(c, 0x9aa99bu); return;
}
__attribute__((noinline)) void fn_009aa99b(X86 *RECOMP_CTX c) {
    {   /* 009aa99b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aa99c RET */
}
__attribute__((noinline)) void fn_009aa9a0(X86 *RECOMP_CTX c) {
    {   /* 009aa9a0 PUSH 0x3e8 */
        uint32_t v_ = 0x3e8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aa9a5 PUSH 0xa164c8 */
        uint32_t v_ = 0xa164c8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xaddaa0u;  /* 009aa9aa MOV ECX,0xaddaa0 */
    {   /* 009aa9af CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aa9b4u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x9aa9afu; recomp_jump(c, 0x9aa9b4u); return;
}
__attribute__((noinline)) void fn_009aa9b4(X86 *RECOMP_CTX c) {
    {   /* 009aa9b4 PUSH 0x9e33f0 */
        uint32_t v_ = 0x9e33f0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aa9b9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aa9beu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aa9b9u; recomp_jump(c, 0x9aa9beu); return;
}
__attribute__((noinline)) void fn_009aa9be(X86 *RECOMP_CTX c) {
    {   /* 009aa9be POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aa9bf RET */
}
__attribute__((noinline)) void fn_009aa9c0(X86 *RECOMP_CTX c) {
    {   /* 009aa9c0 PUSH 0x3f000000 */
        uint32_t v_ = 0x3f000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aa9c5 PUSH 0xa164dc */
        uint32_t v_ = 0xa164dcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xaddd20u;  /* 009aa9ca MOV ECX,0xaddd20 */
    {   /* 009aa9cf CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aa9d4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9aa9cfu; recomp_jump(c, 0x9aa9d4u); return;
}
__attribute__((noinline)) void fn_009aa9d4(X86 *RECOMP_CTX c) {
    {   /* 009aa9d4 PUSH 0x9e3400 */
        uint32_t v_ = 0x9e3400u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aa9d9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aa9deu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aa9d9u; recomp_jump(c, 0x9aa9deu); return;
}
__attribute__((noinline)) void fn_009aa9de(X86 *RECOMP_CTX c) {
    {   /* 009aa9de POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aa9df RET */
}
__attribute__((noinline)) void fn_009aa9e0(X86 *RECOMP_CTX c) {
    {   /* 009aa9e0 PUSH 0x19 */
        uint32_t v_ = 0x19u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aa9e2 PUSH 0xa164ec */
        uint32_t v_ = 0xa164ecu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd8a0u;  /* 009aa9e7 MOV ECX,0xadd8a0 */
    {   /* 009aa9ec CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aa9f1u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x9aa9ecu; recomp_jump(c, 0x9aa9f1u); return;
}
__attribute__((noinline)) void fn_009aa9f1(X86 *RECOMP_CTX c) {
    {   /* 009aa9f1 PUSH 0x9e3410 */
        uint32_t v_ = 0x9e3410u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aa9f6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aa9fbu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aa9f6u; recomp_jump(c, 0x9aa9fbu); return;
}
__attribute__((noinline)) void fn_009aa9fb(X86 *RECOMP_CTX c) {
    {   /* 009aa9fb POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aa9fc RET */
}
__attribute__((noinline)) void fn_009aaa00(X86 *RECOMP_CTX c) {
    {   /* 009aaa00 PUSH 0x5 */
        uint32_t v_ = 0x5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aaa02 PUSH 0xa16504 */
        uint32_t v_ = 0xa16504u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd8a8u;  /* 009aaa07 MOV ECX,0xadd8a8 */
    {   /* 009aaa0c CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aaa11u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x9aaa0cu; recomp_jump(c, 0x9aaa11u); return;
}
__attribute__((noinline)) void fn_009aaa11(X86 *RECOMP_CTX c) {
    {   /* 009aaa11 PUSH 0x9e3420 */
        uint32_t v_ = 0x9e3420u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aaa16 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aaa1bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aaa16u; recomp_jump(c, 0x9aaa1bu); return;
}
__attribute__((noinline)) void fn_009aaa1b(X86 *RECOMP_CTX c) {
    {   /* 009aaa1b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aaa1c RET */
}
__attribute__((noinline)) void fn_009aaa20(X86 *RECOMP_CTX c) {
    {   /* 009aaa20 PUSH 0x19 */
        uint32_t v_ = 0x19u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aaa22 PUSH 0xa16518 */
        uint32_t v_ = 0xa16518u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade1f8u;  /* 009aaa27 MOV ECX,0xade1f8 */
    {   /* 009aaa2c CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aaa31u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x9aaa2cu; recomp_jump(c, 0x9aaa31u); return;
}
__attribute__((noinline)) void fn_009aaa31(X86 *RECOMP_CTX c) {
    {   /* 009aaa31 PUSH 0x9e3430 */
        uint32_t v_ = 0x9e3430u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aaa36 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aaa3bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aaa36u; recomp_jump(c, 0x9aaa3bu); return;
}
__attribute__((noinline)) void fn_009aaa3b(X86 *RECOMP_CTX c) {
    {   /* 009aaa3b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aaa3c RET */
}
__attribute__((noinline)) void fn_009aaa40(X86 *RECOMP_CTX c) {
    {   /* 009aaa40 PUSH 0xa */
        uint32_t v_ = 0xau;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aaa42 PUSH 0xa16530 */
        uint32_t v_ = 0xa16530u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade1e0u;  /* 009aaa47 MOV ECX,0xade1e0 */
    {   /* 009aaa4c CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aaa51u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x9aaa4cu; recomp_jump(c, 0x9aaa51u); return;
}
__attribute__((noinline)) void fn_009aaa51(X86 *RECOMP_CTX c) {
    {   /* 009aaa51 PUSH 0x9e3440 */
        uint32_t v_ = 0x9e3440u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aaa56 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aaa5bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aaa56u; recomp_jump(c, 0x9aaa5bu); return;
}
__attribute__((noinline)) void fn_009aaa5b(X86 *RECOMP_CTX c) {
    {   /* 009aaa5b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aaa5c RET */
}
__attribute__((noinline)) void fn_009aaa60(X86 *RECOMP_CTX c) {
    {   /* 009aaa60 PUSH 0xc1200000 */
        uint32_t v_ = 0xc1200000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aaa65 PUSH 0xa16544 */
        uint32_t v_ = 0xa16544u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xaddd88u;  /* 009aaa6a MOV ECX,0xaddd88 */
    {   /* 009aaa6f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aaa74u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9aaa6fu; recomp_jump(c, 0x9aaa74u); return;
}
__attribute__((noinline)) void fn_009aaa74(X86 *RECOMP_CTX c) {
    {   /* 009aaa74 PUSH 0x9e3450 */
        uint32_t v_ = 0x9e3450u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aaa79 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aaa7eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aaa79u; recomp_jump(c, 0x9aaa7eu); return;
}
__attribute__((noinline)) void fn_009aaa7e(X86 *RECOMP_CTX c) {
    {   /* 009aaa7e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aaa7f RET */
}
__attribute__((noinline)) void fn_009aaa80(X86 *RECOMP_CTX c) {
    {   /* 009aaa80 PUSH 0xc2480000 */
        uint32_t v_ = 0xc2480000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aaa85 PUSH 0xa16558 */
        uint32_t v_ = 0xa16558u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xaddec0u;  /* 009aaa8a MOV ECX,0xaddec0 */
    {   /* 009aaa8f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aaa94u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9aaa8fu; recomp_jump(c, 0x9aaa94u); return;
}
__attribute__((noinline)) void fn_009aaa94(X86 *RECOMP_CTX c) {
    {   /* 009aaa94 PUSH 0x9e3460 */
        uint32_t v_ = 0x9e3460u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aaa99 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aaa9eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aaa99u; recomp_jump(c, 0x9aaa9eu); return;
}
__attribute__((noinline)) void fn_009aaa9e(X86 *RECOMP_CTX c) {
    {   /* 009aaa9e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aaa9f RET */
}
__attribute__((noinline)) void fn_009aaaa0(X86 *RECOMP_CTX c) {
    {   /* 009aaaa0 PUSH 0xbf000000 */
        uint32_t v_ = 0xbf000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aaaa5 PUSH 0xa1656c */
        uint32_t v_ = 0xa1656cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd9d8u;  /* 009aaaaa MOV ECX,0xadd9d8 */
    {   /* 009aaaaf CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aaab4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9aaaafu; recomp_jump(c, 0x9aaab4u); return;
}
__attribute__((noinline)) void fn_009aaab4(X86 *RECOMP_CTX c) {
    {   /* 009aaab4 PUSH 0x9e3470 */
        uint32_t v_ = 0x9e3470u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aaab9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aaabeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aaab9u; recomp_jump(c, 0x9aaabeu); return;
}
__attribute__((noinline)) void fn_009aaabe(X86 *RECOMP_CTX c) {
    {   /* 009aaabe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aaabf RET */
}
__attribute__((noinline)) void fn_009aaac0(X86 *RECOMP_CTX c) {
    {   /* 009aaac0 PUSH 0xc1c80000 */
        uint32_t v_ = 0xc1c80000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aaac5 PUSH 0xa1657c */
        uint32_t v_ = 0xa1657cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade208u;  /* 009aaaca MOV ECX,0xade208 */
    {   /* 009aaacf CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aaad4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9aaacfu; recomp_jump(c, 0x9aaad4u); return;
}
__attribute__((noinline)) void fn_009aaad4(X86 *RECOMP_CTX c) {
    {   /* 009aaad4 PUSH 0x9e3480 */
        uint32_t v_ = 0x9e3480u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aaad9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aaadeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aaad9u; recomp_jump(c, 0x9aaadeu); return;
}
__attribute__((noinline)) void fn_009aaade(X86 *RECOMP_CTX c) {
    {   /* 009aaade POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aaadf RET */
}
__attribute__((noinline)) void fn_009aaae0(X86 *RECOMP_CTX c) {
    {   /* 009aaae0 PUSH 0xc1a00000 */
        uint32_t v_ = 0xc1a00000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aaae5 PUSH 0xa16594 */
        uint32_t v_ = 0xa16594u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xaddbc0u;  /* 009aaaea MOV ECX,0xaddbc0 */
    {   /* 009aaaef CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aaaf4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9aaaefu; recomp_jump(c, 0x9aaaf4u); return;
}
__attribute__((noinline)) void fn_009aaaf4(X86 *RECOMP_CTX c) {
    {   /* 009aaaf4 PUSH 0x9e3490 */
        uint32_t v_ = 0x9e3490u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aaaf9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aaafeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aaaf9u; recomp_jump(c, 0x9aaafeu); return;
}
__attribute__((noinline)) void fn_009aaafe(X86 *RECOMP_CTX c) {
    {   /* 009aaafe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aaaff RET */
}
__attribute__((noinline)) void fn_009aab00(X86 *RECOMP_CTX c) {
    {   /* 009aab00 PUSH 0x40000000 */
        uint32_t v_ = 0x40000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aab05 PUSH 0xa165a8 */
        uint32_t v_ = 0xa165a8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xaddda8u;  /* 009aab0a MOV ECX,0xaddda8 */
    {   /* 009aab0f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aab14u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9aab0fu; recomp_jump(c, 0x9aab14u); return;
}
__attribute__((noinline)) void fn_009aab14(X86 *RECOMP_CTX c) {
    {   /* 009aab14 PUSH 0x9e34a0 */
        uint32_t v_ = 0x9e34a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aab19 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aab1eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aab19u; recomp_jump(c, 0x9aab1eu); return;
}
__attribute__((noinline)) void fn_009aab1e(X86 *RECOMP_CTX c) {
    {   /* 009aab1e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aab1f RET */
}
__attribute__((noinline)) void fn_009aab20(X86 *RECOMP_CTX c) {
    {   /* 009aab20 PUSH 0x64 */
        uint32_t v_ = 0x64u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aab22 PUSH 0xa165bc */
        uint32_t v_ = 0xa165bcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadde98u;  /* 009aab27 MOV ECX,0xadde98 */
    {   /* 009aab2c CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aab31u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x9aab2cu; recomp_jump(c, 0x9aab31u); return;
}
__attribute__((noinline)) void fn_009aab31(X86 *RECOMP_CTX c) {
    {   /* 009aab31 PUSH 0x9e34b0 */
        uint32_t v_ = 0x9e34b0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aab36 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aab3bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aab36u; recomp_jump(c, 0x9aab3bu); return;
}
__attribute__((noinline)) void fn_009aab3b(X86 *RECOMP_CTX c) {
    {   /* 009aab3b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aab3c RET */
}
__attribute__((noinline)) void fn_009aab40(X86 *RECOMP_CTX c) {
    {   /* 009aab40 PUSH 0x43800000 */
        uint32_t v_ = 0x43800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aab45 PUSH 0xa165d4 */
        uint32_t v_ = 0xa165d4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade0a8u;  /* 009aab4a MOV ECX,0xade0a8 */
    {   /* 009aab4f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aab54u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9aab4fu; recomp_jump(c, 0x9aab54u); return;
}
__attribute__((noinline)) void fn_009aab54(X86 *RECOMP_CTX c) {
    {   /* 009aab54 PUSH 0x9e34c0 */
        uint32_t v_ = 0x9e34c0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aab59 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aab5eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aab59u; recomp_jump(c, 0x9aab5eu); return;
}
__attribute__((noinline)) void fn_009aab5e(X86 *RECOMP_CTX c) {
    {   /* 009aab5e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aab5f RET */
}
__attribute__((noinline)) void fn_009aab60(X86 *RECOMP_CTX c) {
    {   /* 009aab60 PUSH 0x3f000000 */
        uint32_t v_ = 0x3f000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aab65 PUSH 0xa165e4 */
        uint32_t v_ = 0xa165e4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadde10u;  /* 009aab6a MOV ECX,0xadde10 */
    {   /* 009aab6f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aab74u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9aab6fu; recomp_jump(c, 0x9aab74u); return;
}
__attribute__((noinline)) void fn_009aab74(X86 *RECOMP_CTX c) {
    {   /* 009aab74 PUSH 0x9e34d0 */
        uint32_t v_ = 0x9e34d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aab79 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aab7eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aab79u; recomp_jump(c, 0x9aab7eu); return;
}
__attribute__((noinline)) void fn_009aab7e(X86 *RECOMP_CTX c) {
    {   /* 009aab7e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aab7f RET */
}
__attribute__((noinline)) void fn_009aab80(X86 *RECOMP_CTX c) {
    {   /* 009aab80 PUSH 0x3dcccccd */
        uint32_t v_ = 0x3dcccccdu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aab85 PUSH 0xa165fc */
        uint32_t v_ = 0xa165fcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xaddb58u;  /* 009aab8a MOV ECX,0xaddb58 */
    {   /* 009aab8f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aab94u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9aab8fu; recomp_jump(c, 0x9aab94u); return;
}
__attribute__((noinline)) void fn_009aab94(X86 *RECOMP_CTX c) {
    {   /* 009aab94 PUSH 0x9e34e0 */
        uint32_t v_ = 0x9e34e0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aab99 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aab9eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aab99u; recomp_jump(c, 0x9aab9eu); return;
}
__attribute__((noinline)) void fn_009aab9e(X86 *RECOMP_CTX c) {
    {   /* 009aab9e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aab9f RET */
}
__attribute__((noinline)) void fn_009aaba0(X86 *RECOMP_CTX c) {
    {   /* 009aaba0 PUSH 0x3f000000 */
        uint32_t v_ = 0x3f000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aaba5 PUSH 0xa16614 */
        uint32_t v_ = 0xa16614u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd858u;  /* 009aabaa MOV ECX,0xadd858 */
    {   /* 009aabaf CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aabb4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9aabafu; recomp_jump(c, 0x9aabb4u); return;
}
__attribute__((noinline)) void fn_009aabb4(X86 *RECOMP_CTX c) {
    {   /* 009aabb4 PUSH 0x9e34f0 */
        uint32_t v_ = 0x9e34f0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aabb9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aabbeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aabb9u; recomp_jump(c, 0x9aabbeu); return;
}
__attribute__((noinline)) void fn_009aabbe(X86 *RECOMP_CTX c) {
    {   /* 009aabbe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aabbf RET */
}
__attribute__((noinline)) void fn_009aabc0(X86 *RECOMP_CTX c) {
    {   /* 009aabc0 PUSH 0x3e4ccccd */
        uint32_t v_ = 0x3e4ccccdu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aabc5 PUSH 0xa16628 */
        uint32_t v_ = 0xa16628u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xaddc58u;  /* 009aabca MOV ECX,0xaddc58 */
    {   /* 009aabcf CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aabd4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9aabcfu; recomp_jump(c, 0x9aabd4u); return;
}
__attribute__((noinline)) void fn_009aabd4(X86 *RECOMP_CTX c) {
    {   /* 009aabd4 PUSH 0x9e3500 */
        uint32_t v_ = 0x9e3500u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aabd9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aabdeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aabd9u; recomp_jump(c, 0x9aabdeu); return;
}
__attribute__((noinline)) void fn_009aabde(X86 *RECOMP_CTX c) {
    {   /* 009aabde POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aabdf RET */
}
__attribute__((noinline)) void fn_009aabe0(X86 *RECOMP_CTX c) {
    {   /* 009aabe0 PUSH 0x40000000 */
        uint32_t v_ = 0x40000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aabe5 PUSH 0xa1663c */
        uint32_t v_ = 0xa1663cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade020u;  /* 009aabea MOV ECX,0xade020 */
    {   /* 009aabef CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aabf4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9aabefu; recomp_jump(c, 0x9aabf4u); return;
}
__attribute__((noinline)) void fn_009aabf4(X86 *RECOMP_CTX c) {
    {   /* 009aabf4 PUSH 0x9e3510 */
        uint32_t v_ = 0x9e3510u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aabf9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aabfeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aabf9u; recomp_jump(c, 0x9aabfeu); return;
}
__attribute__((noinline)) void fn_009aabfe(X86 *RECOMP_CTX c) {
    {   /* 009aabfe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aabff RET */
}
__attribute__((noinline)) void fn_009aac00(X86 *RECOMP_CTX c) {
    {   /* 009aac00 PUSH 0x5 */
        uint32_t v_ = 0x5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aac02 PUSH 0xa16650 */
        uint32_t v_ = 0xa16650u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd908u;  /* 009aac07 MOV ECX,0xadd908 */
    {   /* 009aac0c CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aac11u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x9aac0cu; recomp_jump(c, 0x9aac11u); return;
}
__attribute__((noinline)) void fn_009aac11(X86 *RECOMP_CTX c) {
    {   /* 009aac11 PUSH 0x9e3520 */
        uint32_t v_ = 0x9e3520u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aac16 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aac1bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aac16u; recomp_jump(c, 0x9aac1bu); return;
}
__attribute__((noinline)) void fn_009aac1b(X86 *RECOMP_CTX c) {
    {   /* 009aac1b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aac1c RET */
}
__attribute__((noinline)) void fn_009aac20(X86 *RECOMP_CTX c) {
    {   /* 009aac20 PUSH 0x3f19999a */
        uint32_t v_ = 0x3f19999au;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aac25 PUSH 0xa16660 */
        uint32_t v_ = 0xa16660u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xaddb60u;  /* 009aac2a MOV ECX,0xaddb60 */
    {   /* 009aac2f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aac34u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9aac2fu; recomp_jump(c, 0x9aac34u); return;
}
__attribute__((noinline)) void fn_009aac34(X86 *RECOMP_CTX c) {
    {   /* 009aac34 PUSH 0x9e3530 */
        uint32_t v_ = 0x9e3530u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aac39 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aac3eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aac39u; recomp_jump(c, 0x9aac3eu); return;
}
__attribute__((noinline)) void fn_009aac3e(X86 *RECOMP_CTX c) {
    {   /* 009aac3e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aac3f RET */
}
__attribute__((noinline)) void fn_009aac40(X86 *RECOMP_CTX c) {
    {   /* 009aac40 PUSH 0x3f99999a */
        uint32_t v_ = 0x3f99999au;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aac45 PUSH 0xa16678 */
        uint32_t v_ = 0xa16678u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade1c0u;  /* 009aac4a MOV ECX,0xade1c0 */
    {   /* 009aac4f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aac54u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9aac4fu; recomp_jump(c, 0x9aac54u); return;
}
__attribute__((noinline)) void fn_009aac54(X86 *RECOMP_CTX c) {
    {   /* 009aac54 PUSH 0x9e3540 */
        uint32_t v_ = 0x9e3540u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aac59 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aac5eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aac59u; recomp_jump(c, 0x9aac5eu); return;
}
__attribute__((noinline)) void fn_009aac5e(X86 *RECOMP_CTX c) {
    {   /* 009aac5e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aac5f RET */
}
__attribute__((noinline)) void fn_009aac60(X86 *RECOMP_CTX c) {
    {   /* 009aac60 PUSH 0x42200000 */
        uint32_t v_ = 0x42200000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aac65 PUSH 0xa16690 */
        uint32_t v_ = 0xa16690u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadde70u;  /* 009aac6a MOV ECX,0xadde70 */
    {   /* 009aac6f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aac74u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9aac6fu; recomp_jump(c, 0x9aac74u); return;
}
__attribute__((noinline)) void fn_009aac74(X86 *RECOMP_CTX c) {
    {   /* 009aac74 PUSH 0x9e3550 */
        uint32_t v_ = 0x9e3550u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aac79 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aac7eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aac79u; recomp_jump(c, 0x9aac7eu); return;
}
__attribute__((noinline)) void fn_009aac7e(X86 *RECOMP_CTX c) {
    {   /* 009aac7e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aac7f RET */
}
__attribute__((noinline)) void fn_009aac80(X86 *RECOMP_CTX c) {
    {   /* 009aac80 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aac85 PUSH 0xa166ac */
        uint32_t v_ = 0xa166acu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade118u;  /* 009aac8a MOV ECX,0xade118 */
    {   /* 009aac8f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aac94u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9aac8fu; recomp_jump(c, 0x9aac94u); return;
}
__attribute__((noinline)) void fn_009aac94(X86 *RECOMP_CTX c) {
    {   /* 009aac94 PUSH 0x9e3560 */
        uint32_t v_ = 0x9e3560u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aac99 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aac9eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aac99u; recomp_jump(c, 0x9aac9eu); return;
}
__attribute__((noinline)) void fn_009aac9e(X86 *RECOMP_CTX c) {
    {   /* 009aac9e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aac9f RET */
}
__attribute__((noinline)) void fn_009aaca0(X86 *RECOMP_CTX c) {
    {   /* 009aaca0 PUSH 0xc0a00000 */
        uint32_t v_ = 0xc0a00000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aaca5 PUSH 0xa166c0 */
        uint32_t v_ = 0xa166c0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xaddc48u;  /* 009aacaa MOV ECX,0xaddc48 */
    {   /* 009aacaf CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aacb4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9aacafu; recomp_jump(c, 0x9aacb4u); return;
}
__attribute__((noinline)) void fn_009aacb4(X86 *RECOMP_CTX c) {
    {   /* 009aacb4 PUSH 0x9e3570 */
        uint32_t v_ = 0x9e3570u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aacb9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aacbeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aacb9u; recomp_jump(c, 0x9aacbeu); return;
}
__attribute__((noinline)) void fn_009aacbe(X86 *RECOMP_CTX c) {
    {   /* 009aacbe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aacbf RET */
}
__attribute__((noinline)) void fn_009aacc0(X86 *RECOMP_CTX c) {
    {   /* 009aacc0 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aacc5 PUSH 0xa166d0 */
        uint32_t v_ = 0xa166d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade030u;  /* 009aacca MOV ECX,0xade030 */
    {   /* 009aaccf CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aacd4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9aaccfu; recomp_jump(c, 0x9aacd4u); return;
}
__attribute__((noinline)) void fn_009aacd4(X86 *RECOMP_CTX c) {
    {   /* 009aacd4 PUSH 0x9e3580 */
        uint32_t v_ = 0x9e3580u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aacd9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aacdeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aacd9u; recomp_jump(c, 0x9aacdeu); return;
}
__attribute__((noinline)) void fn_009aacde(X86 *RECOMP_CTX c) {
    {   /* 009aacde POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aacdf RET */
}
__attribute__((noinline)) void fn_009aace0(X86 *RECOMP_CTX c) {
    {   /* 009aace0 PUSH 0xc0000000 */
        uint32_t v_ = 0xc0000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aace5 PUSH 0xa166e0 */
        uint32_t v_ = 0xa166e0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xaddde0u;  /* 009aacea MOV ECX,0xaddde0 */
    {   /* 009aacef CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aacf4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9aacefu; recomp_jump(c, 0x9aacf4u); return;
}
__attribute__((noinline)) void fn_009aacf4(X86 *RECOMP_CTX c) {
    {   /* 009aacf4 PUSH 0x9e3590 */
        uint32_t v_ = 0x9e3590u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aacf9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aacfeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aacf9u; recomp_jump(c, 0x9aacfeu); return;
}
__attribute__((noinline)) void fn_009aacfe(X86 *RECOMP_CTX c) {
    {   /* 009aacfe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aacff RET */
}
__attribute__((noinline)) void fn_009aad00(X86 *RECOMP_CTX c) {
    {   /* 009aad00 PUSH 0x40000000 */
        uint32_t v_ = 0x40000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aad05 PUSH 0xa166f0 */
        uint32_t v_ = 0xa166f0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade108u;  /* 009aad0a MOV ECX,0xade108 */
    {   /* 009aad0f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aad14u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9aad0fu; recomp_jump(c, 0x9aad14u); return;
}
__attribute__((noinline)) void fn_009aad14(X86 *RECOMP_CTX c) {
    {   /* 009aad14 PUSH 0x9e35a0 */
        uint32_t v_ = 0x9e35a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aad19 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aad1eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aad19u; recomp_jump(c, 0x9aad1eu); return;
}
__attribute__((noinline)) void fn_009aad1e(X86 *RECOMP_CTX c) {
    {   /* 009aad1e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aad1f RET */
}
__attribute__((noinline)) void fn_009aad20(X86 *RECOMP_CTX c) {
    {   /* 009aad20 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aad25 PUSH 0xa16700 */
        uint32_t v_ = 0xa16700u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xaddfa8u;  /* 009aad2a MOV ECX,0xaddfa8 */
    {   /* 009aad2f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aad34u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9aad2fu; recomp_jump(c, 0x9aad34u); return;
}
__attribute__((noinline)) void fn_009aad34(X86 *RECOMP_CTX c) {
    {   /* 009aad34 PUSH 0x9e35b0 */
        uint32_t v_ = 0x9e35b0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aad39 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aad3eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aad39u; recomp_jump(c, 0x9aad3eu); return;
}
__attribute__((noinline)) void fn_009aad3e(X86 *RECOMP_CTX c) {
    {   /* 009aad3e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aad3f RET */
}
__attribute__((noinline)) void fn_009aad40(X86 *RECOMP_CTX c) {
    {   /* 009aad40 PUSH 0xbf800000 */
        uint32_t v_ = 0xbf800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aad45 PUSH 0xa16710 */
        uint32_t v_ = 0xa16710u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadddb8u;  /* 009aad4a MOV ECX,0xadddb8 */
    {   /* 009aad4f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aad54u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9aad4fu; recomp_jump(c, 0x9aad54u); return;
}
__attribute__((noinline)) void fn_009aad54(X86 *RECOMP_CTX c) {
    {   /* 009aad54 PUSH 0x9e35c0 */
        uint32_t v_ = 0x9e35c0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aad59 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aad5eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aad59u; recomp_jump(c, 0x9aad5eu); return;
}
__attribute__((noinline)) void fn_009aad5e(X86 *RECOMP_CTX c) {
    {   /* 009aad5e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aad5f RET */
}
__attribute__((noinline)) void fn_009aad60(X86 *RECOMP_CTX c) {
    {   /* 009aad60 PUSH 0xc0000000 */
        uint32_t v_ = 0xc0000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aad65 PUSH 0xa16724 */
        uint32_t v_ = 0xa16724u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xaddb00u;  /* 009aad6a MOV ECX,0xaddb00 */
    {   /* 009aad6f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aad74u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9aad6fu; recomp_jump(c, 0x9aad74u); return;
}
__attribute__((noinline)) void fn_009aad74(X86 *RECOMP_CTX c) {
    {   /* 009aad74 PUSH 0x9e35d0 */
        uint32_t v_ = 0x9e35d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aad79 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aad7eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aad79u; recomp_jump(c, 0x9aad7eu); return;
}
__attribute__((noinline)) void fn_009aad7e(X86 *RECOMP_CTX c) {
    {   /* 009aad7e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aad7f RET */
}
__attribute__((noinline)) void fn_009aad80(X86 *RECOMP_CTX c) {
    {   /* 009aad80 PUSH 0xbf800000 */
        uint32_t v_ = 0xbf800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aad85 PUSH 0xa16738 */
        uint32_t v_ = 0xa16738u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade230u;  /* 009aad8a MOV ECX,0xade230 */
    {   /* 009aad8f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aad94u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9aad8fu; recomp_jump(c, 0x9aad94u); return;
}
__attribute__((noinline)) void fn_009aad94(X86 *RECOMP_CTX c) {
    {   /* 009aad94 PUSH 0x9e35e0 */
        uint32_t v_ = 0x9e35e0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aad99 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aad9eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aad99u; recomp_jump(c, 0x9aad9eu); return;
}
__attribute__((noinline)) void fn_009aad9e(X86 *RECOMP_CTX c) {
    {   /* 009aad9e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aad9f RET */
}
__attribute__((noinline)) void fn_009aada0(X86 *RECOMP_CTX c) {
    {   /* 009aada0 PUSH 0x40a00000 */
        uint32_t v_ = 0x40a00000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aada5 PUSH 0xa16748 */
        uint32_t v_ = 0xa16748u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xaddba8u;  /* 009aadaa MOV ECX,0xaddba8 */
    {   /* 009aadaf CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aadb4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9aadafu; recomp_jump(c, 0x9aadb4u); return;
}
__attribute__((noinline)) void fn_009aadb4(X86 *RECOMP_CTX c) {
    {   /* 009aadb4 PUSH 0x9e35f0 */
        uint32_t v_ = 0x9e35f0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aadb9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aadbeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aadb9u; recomp_jump(c, 0x9aadbeu); return;
}
__attribute__((noinline)) void fn_009aadbe(X86 *RECOMP_CTX c) {
    {   /* 009aadbe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aadbf RET */
}
__attribute__((noinline)) void fn_009aadc0(X86 *RECOMP_CTX c) {
    {   /* 009aadc0 PUSH 0xbf800000 */
        uint32_t v_ = 0xbf800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aadc5 PUSH 0xa16758 */
        uint32_t v_ = 0xa16758u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xaddb40u;  /* 009aadca MOV ECX,0xaddb40 */
    {   /* 009aadcf CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aadd4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9aadcfu; recomp_jump(c, 0x9aadd4u); return;
}
__attribute__((noinline)) void fn_009aadd4(X86 *RECOMP_CTX c) {
    {   /* 009aadd4 PUSH 0x9e3600 */
        uint32_t v_ = 0x9e3600u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aadd9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aaddeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aadd9u; recomp_jump(c, 0x9aaddeu); return;
}
__attribute__((noinline)) void fn_009aadde(X86 *RECOMP_CTX c) {
    {   /* 009aadde POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aaddf RET */
}
__attribute__((noinline)) void fn_009aade0(X86 *RECOMP_CTX c) {
    {   /* 009aade0 PUSH 0x40000000 */
        uint32_t v_ = 0x40000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aade5 PUSH 0xa16768 */
        uint32_t v_ = 0xa16768u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xaddf30u;  /* 009aadea MOV ECX,0xaddf30 */
    {   /* 009aadef CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aadf4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9aadefu; recomp_jump(c, 0x9aadf4u); return;
}
__attribute__((noinline)) void fn_009aadf4(X86 *RECOMP_CTX c) {
    {   /* 009aadf4 PUSH 0x9e3610 */
        uint32_t v_ = 0x9e3610u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aadf9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aadfeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aadf9u; recomp_jump(c, 0x9aadfeu); return;
}
__attribute__((noinline)) void fn_009aadfe(X86 *RECOMP_CTX c) {
    {   /* 009aadfe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aadff RET */
}
__attribute__((noinline)) void fn_009aae00(X86 *RECOMP_CTX c) {
    {   /* 009aae00 PUSH 0xc0000000 */
        uint32_t v_ = 0xc0000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aae05 PUSH 0xa16778 */
        uint32_t v_ = 0xa16778u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade218u;  /* 009aae0a MOV ECX,0xade218 */
    {   /* 009aae0f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aae14u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9aae0fu; recomp_jump(c, 0x9aae14u); return;
}
__attribute__((noinline)) void fn_009aae14(X86 *RECOMP_CTX c) {
    {   /* 009aae14 PUSH 0x9e3620 */
        uint32_t v_ = 0x9e3620u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aae19 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aae1eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aae19u; recomp_jump(c, 0x9aae1eu); return;
}
__attribute__((noinline)) void fn_009aae1e(X86 *RECOMP_CTX c) {
    {   /* 009aae1e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aae1f RET */
}
__attribute__((noinline)) void fn_009aae20(X86 *RECOMP_CTX c) {
    {   /* 009aae20 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aae25 PUSH 0xa16788 */
        uint32_t v_ = 0xa16788u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade0f8u;  /* 009aae2a MOV ECX,0xade0f8 */
    {   /* 009aae2f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aae34u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9aae2fu; recomp_jump(c, 0x9aae34u); return;
}
__attribute__((noinline)) void fn_009aae34(X86 *RECOMP_CTX c) {
    {   /* 009aae34 PUSH 0x9e3630 */
        uint32_t v_ = 0x9e3630u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aae39 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aae3eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aae39u; recomp_jump(c, 0x9aae3eu); return;
}
__attribute__((noinline)) void fn_009aae3e(X86 *RECOMP_CTX c) {
    {   /* 009aae3e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aae3f RET */
}
__attribute__((noinline)) void fn_009aae40(X86 *RECOMP_CTX c) {
    {   /* 009aae40 PUSH 0xc0000000 */
        uint32_t v_ = 0xc0000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aae45 PUSH 0xa16798 */
        uint32_t v_ = 0xa16798u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xaddc10u;  /* 009aae4a MOV ECX,0xaddc10 */
    {   /* 009aae4f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aae54u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9aae4fu; recomp_jump(c, 0x9aae54u); return;
}
__attribute__((noinline)) void fn_009aae54(X86 *RECOMP_CTX c) {
    {   /* 009aae54 PUSH 0x9e3640 */
        uint32_t v_ = 0x9e3640u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aae59 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aae5eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aae59u; recomp_jump(c, 0x9aae5eu); return;
}
__attribute__((noinline)) void fn_009aae5e(X86 *RECOMP_CTX c) {
    {   /* 009aae5e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aae5f RET */
}
__attribute__((noinline)) void fn_009aae60(X86 *RECOMP_CTX c) {
    {   /* 009aae60 PUSH 0x40000000 */
        uint32_t v_ = 0x40000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aae65 PUSH 0xa167a8 */
        uint32_t v_ = 0xa167a8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade128u;  /* 009aae6a MOV ECX,0xade128 */
    {   /* 009aae6f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aae74u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9aae6fu; recomp_jump(c, 0x9aae74u); return;
}
__attribute__((noinline)) void fn_009aae74(X86 *RECOMP_CTX c) {
    {   /* 009aae74 PUSH 0x9e3650 */
        uint32_t v_ = 0x9e3650u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aae79 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aae7eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aae79u; recomp_jump(c, 0x9aae7eu); return;
}
__attribute__((noinline)) void fn_009aae7e(X86 *RECOMP_CTX c) {
    {   /* 009aae7e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aae7f RET */
}
__attribute__((noinline)) void fn_009aae80(X86 *RECOMP_CTX c) {
    {   /* 009aae80 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aae85 PUSH 0xa167b8 */
        uint32_t v_ = 0xa167b8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xaddf20u;  /* 009aae8a MOV ECX,0xaddf20 */
    {   /* 009aae8f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aae94u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9aae8fu; recomp_jump(c, 0x9aae94u); return;
}
__attribute__((noinline)) void fn_009aae94(X86 *RECOMP_CTX c) {
    {   /* 009aae94 PUSH 0x9e3660 */
        uint32_t v_ = 0x9e3660u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aae99 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aae9eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aae99u; recomp_jump(c, 0x9aae9eu); return;
}
__attribute__((noinline)) void fn_009aae9e(X86 *RECOMP_CTX c) {
    {   /* 009aae9e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aae9f RET */
}
__attribute__((noinline)) void fn_009aaea0(X86 *RECOMP_CTX c) {
    {   /* 009aaea0 PUSH 0xc1200000 */
        uint32_t v_ = 0xc1200000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aaea5 PUSH 0xa167c8 */
        uint32_t v_ = 0xa167c8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xaddf00u;  /* 009aaeaa MOV ECX,0xaddf00 */
    {   /* 009aaeaf CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aaeb4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9aaeafu; recomp_jump(c, 0x9aaeb4u); return;
}
__attribute__((noinline)) void fn_009aaeb4(X86 *RECOMP_CTX c) {
    {   /* 009aaeb4 PUSH 0x9e3670 */
        uint32_t v_ = 0x9e3670u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aaeb9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aaebeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aaeb9u; recomp_jump(c, 0x9aaebeu); return;
}
__attribute__((noinline)) void fn_009aaebe(X86 *RECOMP_CTX c) {
    {   /* 009aaebe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aaebf RET */
}
__attribute__((noinline)) void fn_009aaec0(X86 *RECOMP_CTX c) {
    {   /* 009aaec0 PUSH 0x40000000 */
        uint32_t v_ = 0x40000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aaec5 PUSH 0xa167d8 */
        uint32_t v_ = 0xa167d8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadddc0u;  /* 009aaeca MOV ECX,0xadddc0 */
    {   /* 009aaecf CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aaed4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9aaecfu; recomp_jump(c, 0x9aaed4u); return;
}
__attribute__((noinline)) void fn_009aaed4(X86 *RECOMP_CTX c) {
    {   /* 009aaed4 PUSH 0x9e3680 */
        uint32_t v_ = 0x9e3680u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aaed9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aaedeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aaed9u; recomp_jump(c, 0x9aaedeu); return;
}
__attribute__((noinline)) void fn_009aaede(X86 *RECOMP_CTX c) {
    {   /* 009aaede POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aaedf RET */
}
__attribute__((noinline)) void fn_009aaee0(X86 *RECOMP_CTX c) {
    {   /* 009aaee0 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aaee5 PUSH 0xa167e8 */
        uint32_t v_ = 0xa167e8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xaddcf8u;  /* 009aaeea MOV ECX,0xaddcf8 */
    {   /* 009aaeef CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aaef4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9aaeefu; recomp_jump(c, 0x9aaef4u); return;
}
__attribute__((noinline)) void fn_009aaef4(X86 *RECOMP_CTX c) {
    {   /* 009aaef4 PUSH 0x9e3690 */
        uint32_t v_ = 0x9e3690u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aaef9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aaefeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aaef9u; recomp_jump(c, 0x9aaefeu); return;
}
__attribute__((noinline)) void fn_009aaefe(X86 *RECOMP_CTX c) {
    {   /* 009aaefe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aaeff RET */
}
__attribute__((noinline)) void fn_009aaf00(X86 *RECOMP_CTX c) {
    {   /* 009aaf00 PUSH 0xbf800000 */
        uint32_t v_ = 0xbf800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aaf05 PUSH 0xa167f8 */
        uint32_t v_ = 0xa167f8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xaddad8u;  /* 009aaf0a MOV ECX,0xaddad8 */
    {   /* 009aaf0f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aaf14u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9aaf0fu; recomp_jump(c, 0x9aaf14u); return;
}
__attribute__((noinline)) void fn_009aaf14(X86 *RECOMP_CTX c) {
    {   /* 009aaf14 PUSH 0x9e36a0 */
        uint32_t v_ = 0x9e36a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aaf19 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aaf1eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aaf19u; recomp_jump(c, 0x9aaf1eu); return;
}
__attribute__((noinline)) void fn_009aaf1e(X86 *RECOMP_CTX c) {
    {   /* 009aaf1e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aaf1f RET */
}
__attribute__((noinline)) void fn_009aaf20(X86 *RECOMP_CTX c) {
    {   /* 009aaf20 PUSH 0x40000000 */
        uint32_t v_ = 0x40000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aaf25 PUSH 0xa16808 */
        uint32_t v_ = 0xa16808u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd8c8u;  /* 009aaf2a MOV ECX,0xadd8c8 */
    {   /* 009aaf2f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aaf34u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9aaf2fu; recomp_jump(c, 0x9aaf34u); return;
}
__attribute__((noinline)) void fn_009aaf34(X86 *RECOMP_CTX c) {
    {   /* 009aaf34 PUSH 0x9e36b0 */
        uint32_t v_ = 0x9e36b0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aaf39 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aaf3eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aaf39u; recomp_jump(c, 0x9aaf3eu); return;
}
__attribute__((noinline)) void fn_009aaf3e(X86 *RECOMP_CTX c) {
    {   /* 009aaf3e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aaf3f RET */
}
__attribute__((noinline)) void fn_009aaf40(X86 *RECOMP_CTX c) {
    {   /* 009aaf40 PUSH 0xbf800000 */
        uint32_t v_ = 0xbf800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aaf45 PUSH 0xa16818 */
        uint32_t v_ = 0xa16818u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xaddad0u;  /* 009aaf4a MOV ECX,0xaddad0 */
    {   /* 009aaf4f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aaf54u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9aaf4fu; recomp_jump(c, 0x9aaf54u); return;
}
__attribute__((noinline)) void fn_009aaf54(X86 *RECOMP_CTX c) {
    {   /* 009aaf54 PUSH 0x9e36c0 */
        uint32_t v_ = 0x9e36c0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aaf59 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aaf5eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aaf59u; recomp_jump(c, 0x9aaf5eu); return;
}
__attribute__((noinline)) void fn_009aaf5e(X86 *RECOMP_CTX c) {
    {   /* 009aaf5e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aaf5f RET */
}
__attribute__((noinline)) void fn_009aaf60(X86 *RECOMP_CTX c) {
    {   /* 009aaf60 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aaf65 PUSH 0xa16828 */
        uint32_t v_ = 0xa16828u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xaddd90u;  /* 009aaf6a MOV ECX,0xaddd90 */
    {   /* 009aaf6f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aaf74u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9aaf6fu; recomp_jump(c, 0x9aaf74u); return;
}
__attribute__((noinline)) void fn_009aaf74(X86 *RECOMP_CTX c) {
    {   /* 009aaf74 PUSH 0x9e36d0 */
        uint32_t v_ = 0x9e36d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aaf79 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aaf7eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aaf79u; recomp_jump(c, 0x9aaf7eu); return;
}
__attribute__((noinline)) void fn_009aaf7e(X86 *RECOMP_CTX c) {
    {   /* 009aaf7e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aaf7f RET */
}
__attribute__((noinline)) void fn_009aaf80(X86 *RECOMP_CTX c) {
    {   /* 009aaf80 PUSH 0xc0000000 */
        uint32_t v_ = 0xc0000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aaf85 PUSH 0xa16838 */
        uint32_t v_ = 0xa16838u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xaddbf0u;  /* 009aaf8a MOV ECX,0xaddbf0 */
    {   /* 009aaf8f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aaf94u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9aaf8fu; recomp_jump(c, 0x9aaf94u); return;
}
__attribute__((noinline)) void fn_009aaf94(X86 *RECOMP_CTX c) {
    {   /* 009aaf94 PUSH 0x9e36e0 */
        uint32_t v_ = 0x9e36e0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aaf99 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aaf9eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aaf99u; recomp_jump(c, 0x9aaf9eu); return;
}
__attribute__((noinline)) void fn_009aaf9e(X86 *RECOMP_CTX c) {
    {   /* 009aaf9e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aaf9f RET */
}
__attribute__((noinline)) void fn_009aafa0(X86 *RECOMP_CTX c) {
    {   /* 009aafa0 PUSH 0x41200000 */
        uint32_t v_ = 0x41200000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aafa5 PUSH 0xa16848 */
        uint32_t v_ = 0xa16848u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xaddae8u;  /* 009aafaa MOV ECX,0xaddae8 */
    {   /* 009aafaf CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aafb4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9aafafu; recomp_jump(c, 0x9aafb4u); return;
}
__attribute__((noinline)) void fn_009aafb4(X86 *RECOMP_CTX c) {
    {   /* 009aafb4 PUSH 0x9e36f0 */
        uint32_t v_ = 0x9e36f0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aafb9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aafbeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aafb9u; recomp_jump(c, 0x9aafbeu); return;
}
__attribute__((noinline)) void fn_009aafbe(X86 *RECOMP_CTX c) {
    {   /* 009aafbe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aafbf RET */
}
__attribute__((noinline)) void fn_009aafc0(X86 *RECOMP_CTX c) {
    {   /* 009aafc0 PUSH 0xc0000000 */
        uint32_t v_ = 0xc0000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aafc5 PUSH 0xa16858 */
        uint32_t v_ = 0xa16858u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd860u;  /* 009aafca MOV ECX,0xadd860 */
    {   /* 009aafcf CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aafd4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9aafcfu; recomp_jump(c, 0x9aafd4u); return;
}
__attribute__((noinline)) void fn_009aafd4(X86 *RECOMP_CTX c) {
    {   /* 009aafd4 PUSH 0x9e3700 */
        uint32_t v_ = 0x9e3700u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aafd9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aafdeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aafd9u; recomp_jump(c, 0x9aafdeu); return;
}
__attribute__((noinline)) void fn_009aafde(X86 *RECOMP_CTX c) {
    {   /* 009aafde POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aafdf RET */
}
__attribute__((noinline)) void fn_009aafe0(X86 *RECOMP_CTX c) {
    {   /* 009aafe0 PUSH 0xbf800000 */
        uint32_t v_ = 0xbf800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aafe5 PUSH 0xa16868 */
        uint32_t v_ = 0xa16868u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadda88u;  /* 009aafea MOV ECX,0xadda88 */
    {   /* 009aafef CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aaff4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9aafefu; recomp_jump(c, 0x9aaff4u); return;
}
__attribute__((noinline)) void fn_009aaff4(X86 *RECOMP_CTX c) {
    {   /* 009aaff4 PUSH 0x9e3710 */
        uint32_t v_ = 0x9e3710u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aaff9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aaffeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aaff9u; recomp_jump(c, 0x9aaffeu); return;
}
__attribute__((noinline)) void fn_009aaffe(X86 *RECOMP_CTX c) {
    {   /* 009aaffe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aafff RET */
}
__attribute__((noinline)) void fn_009ab000(X86 *RECOMP_CTX c) {
    {   /* 009ab000 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ab005 PUSH 0xa16878 */
        uint32_t v_ = 0xa16878u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd8d8u;  /* 009ab00a MOV ECX,0xadd8d8 */
    {   /* 009ab00f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ab014u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9ab00fu; recomp_jump(c, 0x9ab014u); return;
}
__attribute__((noinline)) void fn_009ab014(X86 *RECOMP_CTX c) {
    {   /* 009ab014 PUSH 0x9e3720 */
        uint32_t v_ = 0x9e3720u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ab019 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ab01eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ab019u; recomp_jump(c, 0x9ab01eu); return;
}
__attribute__((noinline)) void fn_009ab01e(X86 *RECOMP_CTX c) {
    {   /* 009ab01e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ab01f RET */
}
__attribute__((noinline)) void fn_009ab020(X86 *RECOMP_CTX c) {
    {   /* 009ab020 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ab025 PUSH 0xa16888 */
        uint32_t v_ = 0xa16888u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd898u;  /* 009ab02a MOV ECX,0xadd898 */
    {   /* 009ab02f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ab034u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9ab02fu; recomp_jump(c, 0x9ab034u); return;
}
__attribute__((noinline)) void fn_009ab034(X86 *RECOMP_CTX c) {
    {   /* 009ab034 PUSH 0x9e3730 */
        uint32_t v_ = 0x9e3730u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ab039 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ab03eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ab039u; recomp_jump(c, 0x9ab03eu); return;
}
__attribute__((noinline)) void fn_009ab03e(X86 *RECOMP_CTX c) {
    {   /* 009ab03e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ab03f RET */
}
__attribute__((noinline)) void fn_009ab040(X86 *RECOMP_CTX c) {
    {   /* 009ab040 PUSH 0x40000000 */
        uint32_t v_ = 0x40000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ab045 PUSH 0xa16898 */
        uint32_t v_ = 0xa16898u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xaddb48u;  /* 009ab04a MOV ECX,0xaddb48 */
    {   /* 009ab04f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ab054u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9ab04fu; recomp_jump(c, 0x9ab054u); return;
}
__attribute__((noinline)) void fn_009ab054(X86 *RECOMP_CTX c) {
    {   /* 009ab054 PUSH 0x9e3740 */
        uint32_t v_ = 0x9e3740u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ab059 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ab05eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ab059u; recomp_jump(c, 0x9ab05eu); return;
}
__attribute__((noinline)) void fn_009ab05e(X86 *RECOMP_CTX c) {
    {   /* 009ab05e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ab05f RET */
}
__attribute__((noinline)) void fn_009ab060(X86 *RECOMP_CTX c) {
    {   /* 009ab060 PUSH 0xbf800000 */
        uint32_t v_ = 0xbf800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ab065 PUSH 0xa168a8 */
        uint32_t v_ = 0xa168a8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade198u;  /* 009ab06a MOV ECX,0xade198 */
    {   /* 009ab06f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ab074u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9ab06fu; recomp_jump(c, 0x9ab074u); return;
}
__attribute__((noinline)) void fn_009ab074(X86 *RECOMP_CTX c) {
    {   /* 009ab074 PUSH 0x9e3750 */
        uint32_t v_ = 0x9e3750u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ab079 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ab07eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ab079u; recomp_jump(c, 0x9ab07eu); return;
}
__attribute__((noinline)) void fn_009ab07e(X86 *RECOMP_CTX c) {
    {   /* 009ab07e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ab07f RET */
}
__attribute__((noinline)) void fn_009ab080(X86 *RECOMP_CTX c) {
    {   /* 009ab080 PUSH 0xc0000000 */
        uint32_t v_ = 0xc0000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ab085 PUSH 0xa168b8 */
        uint32_t v_ = 0xa168b8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade080u;  /* 009ab08a MOV ECX,0xade080 */
    {   /* 009ab08f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ab094u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9ab08fu; recomp_jump(c, 0x9ab094u); return;
}
__attribute__((noinline)) void fn_009ab094(X86 *RECOMP_CTX c) {
    {   /* 009ab094 PUSH 0x9e3760 */
        uint32_t v_ = 0x9e3760u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ab099 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ab09eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ab099u; recomp_jump(c, 0x9ab09eu); return;
}
__attribute__((noinline)) void fn_009ab09e(X86 *RECOMP_CTX c) {
    {   /* 009ab09e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ab09f RET */
}
__attribute__((noinline)) void fn_009ab0a0(X86 *RECOMP_CTX c) {
    {   /* 009ab0a0 PUSH 0x5 */
        uint32_t v_ = 0x5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ab0a2 PUSH 0xa168c8 */
        uint32_t v_ = 0xa168c8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadda70u;  /* 009ab0a7 MOV ECX,0xadda70 */
    {   /* 009ab0ac CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ab0b1u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x9ab0acu; recomp_jump(c, 0x9ab0b1u); return;
}
__attribute__((noinline)) void fn_009ab0b1(X86 *RECOMP_CTX c) {
    {   /* 009ab0b1 PUSH 0x9e3770 */
        uint32_t v_ = 0x9e3770u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ab0b6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ab0bbu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ab0b6u; recomp_jump(c, 0x9ab0bbu); return;
}
__attribute__((noinline)) void fn_009ab0bb(X86 *RECOMP_CTX c) {
    {   /* 009ab0bb POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ab0bc RET */
}
__attribute__((noinline)) void fn_009ab0c0(X86 *RECOMP_CTX c) {
    {   /* 009ab0c0 PUSH 0x14 */
        uint32_t v_ = 0x14u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ab0c2 PUSH 0xa168dc */
        uint32_t v_ = 0xa168dcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xaddc78u;  /* 009ab0c7 MOV ECX,0xaddc78 */
    {   /* 009ab0cc CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ab0d1u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x9ab0ccu; recomp_jump(c, 0x9ab0d1u); return;
}
__attribute__((noinline)) void fn_009ab0d1(X86 *RECOMP_CTX c) {
    {   /* 009ab0d1 PUSH 0x9e3780 */
        uint32_t v_ = 0x9e3780u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ab0d6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ab0dbu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ab0d6u; recomp_jump(c, 0x9ab0dbu); return;
}
__attribute__((noinline)) void fn_009ab0db(X86 *RECOMP_CTX c) {
    {   /* 009ab0db POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ab0dc RET */
}
__attribute__((noinline)) void fn_009ab0e0(X86 *RECOMP_CTX c) {
    {   /* 009ab0e0 PUSH 0x28 */
        uint32_t v_ = 0x28u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ab0e2 PUSH 0xa168f0 */
        uint32_t v_ = 0xa168f0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade260u;  /* 009ab0e7 MOV ECX,0xade260 */
    {   /* 009ab0ec CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ab0f1u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x9ab0ecu; recomp_jump(c, 0x9ab0f1u); return;
}
__attribute__((noinline)) void fn_009ab0f1(X86 *RECOMP_CTX c) {
    {   /* 009ab0f1 PUSH 0x9e3790 */
        uint32_t v_ = 0x9e3790u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ab0f6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ab0fbu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ab0f6u; recomp_jump(c, 0x9ab0fbu); return;
}
__attribute__((noinline)) void fn_009ab0fb(X86 *RECOMP_CTX c) {
    {   /* 009ab0fb POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ab0fc RET */
}
__attribute__((noinline)) void fn_009ab100(X86 *RECOMP_CTX c) {
    {   /* 009ab100 PUSH 0xa */
        uint32_t v_ = 0xau;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ab102 PUSH 0xa16904 */
        uint32_t v_ = 0xa16904u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd9b0u;  /* 009ab107 MOV ECX,0xadd9b0 */
    {   /* 009ab10c CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ab111u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x9ab10cu; recomp_jump(c, 0x9ab111u); return;
}
__attribute__((noinline)) void fn_009ab111(X86 *RECOMP_CTX c) {
    {   /* 009ab111 PUSH 0x9e37a0 */
        uint32_t v_ = 0x9e37a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ab116 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ab11bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ab116u; recomp_jump(c, 0x9ab11bu); return;
}
__attribute__((noinline)) void fn_009ab11b(X86 *RECOMP_CTX c) {
    {   /* 009ab11b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ab11c RET */
}
__attribute__((noinline)) void fn_009ab120(X86 *RECOMP_CTX c) {
    {   /* 009ab120 PUSH 0x5a */
        uint32_t v_ = 0x5au;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ab122 PUSH 0xa16918 */
        uint32_t v_ = 0xa16918u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xaddaa8u;  /* 009ab127 MOV ECX,0xaddaa8 */
    {   /* 009ab12c CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ab131u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x9ab12cu; recomp_jump(c, 0x9ab131u); return;
}
__attribute__((noinline)) void fn_009ab131(X86 *RECOMP_CTX c) {
    {   /* 009ab131 PUSH 0x9e37b0 */
        uint32_t v_ = 0x9e37b0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ab136 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ab13bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ab136u; recomp_jump(c, 0x9ab13bu); return;
}
__attribute__((noinline)) void fn_009ab13b(X86 *RECOMP_CTX c) {
    {   /* 009ab13b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ab13c RET */
}
__attribute__((noinline)) void fn_009ab140(X86 *RECOMP_CTX c) {
    {   /* 009ab140 PUSH 0xa */
        uint32_t v_ = 0xau;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ab142 PUSH 0xa1692c */
        uint32_t v_ = 0xa1692cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xaddce0u;  /* 009ab147 MOV ECX,0xaddce0 */
    {   /* 009ab14c CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ab151u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x9ab14cu; recomp_jump(c, 0x9ab151u); return;
}
__attribute__((noinline)) void fn_009ab151(X86 *RECOMP_CTX c) {
    {   /* 009ab151 PUSH 0x9e37c0 */
        uint32_t v_ = 0x9e37c0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ab156 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ab15bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ab156u; recomp_jump(c, 0x9ab15bu); return;
}
__attribute__((noinline)) void fn_009ab15b(X86 *RECOMP_CTX c) {
    {   /* 009ab15b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ab15c RET */
}
__attribute__((noinline)) void fn_009ab160(X86 *RECOMP_CTX c) {
    {   /* 009ab160 PUSH 0xa */
        uint32_t v_ = 0xau;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ab162 PUSH 0xa16944 */
        uint32_t v_ = 0xa16944u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade120u;  /* 009ab167 MOV ECX,0xade120 */
    {   /* 009ab16c CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ab171u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x9ab16cu; recomp_jump(c, 0x9ab171u); return;
}
__attribute__((noinline)) void fn_009ab171(X86 *RECOMP_CTX c) {
    {   /* 009ab171 PUSH 0x9e37d0 */
        uint32_t v_ = 0x9e37d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ab176 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ab17bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ab176u; recomp_jump(c, 0x9ab17bu); return;
}
__attribute__((noinline)) void fn_009ab17b(X86 *RECOMP_CTX c) {
    {   /* 009ab17b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ab17c RET */
}
__attribute__((noinline)) void fn_009ab180(X86 *RECOMP_CTX c) {
    {   /* 009ab180 PUSH 0x32 */
        uint32_t v_ = 0x32u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ab182 PUSH 0xa1695c */
        uint32_t v_ = 0xa1695cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xaddef0u;  /* 009ab187 MOV ECX,0xaddef0 */
    {   /* 009ab18c CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ab191u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x9ab18cu; recomp_jump(c, 0x9ab191u); return;
}
__attribute__((noinline)) void fn_009ab191(X86 *RECOMP_CTX c) {
    {   /* 009ab191 PUSH 0x9e37e0 */
        uint32_t v_ = 0x9e37e0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ab196 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ab19bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ab196u; recomp_jump(c, 0x9ab19bu); return;
}
__attribute__((noinline)) void fn_009ab19b(X86 *RECOMP_CTX c) {
    {   /* 009ab19b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ab19c RET */
}
__attribute__((noinline)) void fn_009ab1a0(X86 *RECOMP_CTX c) {
    {   /* 009ab1a0 PUSH 0x19 */
        uint32_t v_ = 0x19u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ab1a2 PUSH 0xa16970 */
        uint32_t v_ = 0xa16970u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd968u;  /* 009ab1a7 MOV ECX,0xadd968 */
    {   /* 009ab1ac CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ab1b1u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x9ab1acu; recomp_jump(c, 0x9ab1b1u); return;
}
__attribute__((noinline)) void fn_009ab1b1(X86 *RECOMP_CTX c) {
    {   /* 009ab1b1 PUSH 0x9e37f0 */
        uint32_t v_ = 0x9e37f0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ab1b6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ab1bbu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ab1b6u; recomp_jump(c, 0x9ab1bbu); return;
}
__attribute__((noinline)) void fn_009ab1bb(X86 *RECOMP_CTX c) {
    {   /* 009ab1bb POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ab1bc RET */
}
__attribute__((noinline)) void fn_009ab1c0(X86 *RECOMP_CTX c) {
    {   /* 009ab1c0 PUSH 0xf */
        uint32_t v_ = 0xfu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ab1c2 PUSH 0xa16984 */
        uint32_t v_ = 0xa16984u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadde08u;  /* 009ab1c7 MOV ECX,0xadde08 */
    {   /* 009ab1cc CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ab1d1u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x9ab1ccu; recomp_jump(c, 0x9ab1d1u); return;
}
__attribute__((noinline)) void fn_009ab1d1(X86 *RECOMP_CTX c) {
    {   /* 009ab1d1 PUSH 0x9e3800 */
        uint32_t v_ = 0x9e3800u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ab1d6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ab1dbu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ab1d6u; recomp_jump(c, 0x9ab1dbu); return;
}
__attribute__((noinline)) void fn_009ab1db(X86 *RECOMP_CTX c) {
    {   /* 009ab1db POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ab1dc RET */
}
__attribute__((noinline)) void fn_009ab1e0(X86 *RECOMP_CTX c) {
    {   /* 009ab1e0 PUSH -0x2 */
        uint32_t v_ = 0xfffffffeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ab1e2 PUSH 0xa16998 */
        uint32_t v_ = 0xa16998u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade210u;  /* 009ab1e7 MOV ECX,0xade210 */
    {   /* 009ab1ec CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ab1f1u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x9ab1ecu; recomp_jump(c, 0x9ab1f1u); return;
}
__attribute__((noinline)) void fn_009ab1f1(X86 *RECOMP_CTX c) {
    {   /* 009ab1f1 PUSH 0x9e3810 */
        uint32_t v_ = 0x9e3810u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ab1f6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ab1fbu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ab1f6u; recomp_jump(c, 0x9ab1fbu); return;
}
__attribute__((noinline)) void fn_009ab1fb(X86 *RECOMP_CTX c) {
    {   /* 009ab1fb POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ab1fc RET */
}
__attribute__((noinline)) void fn_009ab200(X86 *RECOMP_CTX c) {
    {   /* 009ab200 PUSH 0x3e99999a */
        uint32_t v_ = 0x3e99999au;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ab205 PUSH 0xa169b8 */
        uint32_t v_ = 0xa169b8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadda80u;  /* 009ab20a MOV ECX,0xadda80 */
    {   /* 009ab20f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ab214u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9ab20fu; recomp_jump(c, 0x9ab214u); return;
}
__attribute__((noinline)) void fn_009ab214(X86 *RECOMP_CTX c) {
    {   /* 009ab214 PUSH 0x9e3820 */
        uint32_t v_ = 0x9e3820u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ab219 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ab21eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ab219u; recomp_jump(c, 0x9ab21eu); return;
}
__attribute__((noinline)) void fn_009ab21e(X86 *RECOMP_CTX c) {
    {   /* 009ab21e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ab21f RET */
}
__attribute__((noinline)) void fn_009ab220(X86 *RECOMP_CTX c) {
    {   /* 009ab220 PUSH 0x1e */
        uint32_t v_ = 0x1eu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ab222 PUSH 0xa169d0 */
        uint32_t v_ = 0xa169d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xaddc00u;  /* 009ab227 MOV ECX,0xaddc00 */
    {   /* 009ab22c CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ab231u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x9ab22cu; recomp_jump(c, 0x9ab231u); return;
}
__attribute__((noinline)) void fn_009ab231(X86 *RECOMP_CTX c) {
    {   /* 009ab231 PUSH 0x9e3830 */
        uint32_t v_ = 0x9e3830u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ab236 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ab23bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ab236u; recomp_jump(c, 0x9ab23bu); return;
}
__attribute__((noinline)) void fn_009ab23b(X86 *RECOMP_CTX c) {
    {   /* 009ab23b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ab23c RET */
}
__attribute__((noinline)) void fn_009ab240(X86 *RECOMP_CTX c) {
    {   /* 009ab240 PUSH 0x42c80000 */
        uint32_t v_ = 0x42c80000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ab245 PUSH 0xa169e8 */
        uint32_t v_ = 0xa169e8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xaddb18u;  /* 009ab24a MOV ECX,0xaddb18 */
    {   /* 009ab24f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ab254u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9ab24fu; recomp_jump(c, 0x9ab254u); return;
}
__attribute__((noinline)) void fn_009ab254(X86 *RECOMP_CTX c) {
    {   /* 009ab254 PUSH 0x9e3840 */
        uint32_t v_ = 0x9e3840u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ab259 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ab25eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ab259u; recomp_jump(c, 0x9ab25eu); return;
}
__attribute__((noinline)) void fn_009ab25e(X86 *RECOMP_CTX c) {
    {   /* 009ab25e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ab25f RET */
}
__attribute__((noinline)) void fn_009ab260(X86 *RECOMP_CTX c) {
    {   /* 009ab260 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ab265 PUSH 0xa169fc */
        uint32_t v_ = 0xa169fcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xaddf78u;  /* 009ab26a MOV ECX,0xaddf78 */
    {   /* 009ab26f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ab274u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9ab26fu; recomp_jump(c, 0x9ab274u); return;
}
__attribute__((noinline)) void fn_009ab274(X86 *RECOMP_CTX c) {
    {   /* 009ab274 PUSH 0x9e3850 */
        uint32_t v_ = 0x9e3850u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ab279 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ab27eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ab279u; recomp_jump(c, 0x9ab27eu); return;
}
__attribute__((noinline)) void fn_009ab27e(X86 *RECOMP_CTX c) {
    {   /* 009ab27e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ab27f RET */
}
__attribute__((noinline)) void fn_009ab280(X86 *RECOMP_CTX c) {
    {   /* 009ab280 PUSH 0x41200000 */
        uint32_t v_ = 0x41200000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ab285 PUSH 0xa16a10 */
        uint32_t v_ = 0xa16a10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd9a8u;  /* 009ab28a MOV ECX,0xadd9a8 */
    {   /* 009ab28f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ab294u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9ab28fu; recomp_jump(c, 0x9ab294u); return;
}
__attribute__((noinline)) void fn_009ab294(X86 *RECOMP_CTX c) {
    {   /* 009ab294 PUSH 0x9e3860 */
        uint32_t v_ = 0x9e3860u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ab299 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ab29eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ab299u; recomp_jump(c, 0x9ab29eu); return;
}
__attribute__((noinline)) void fn_009ab29e(X86 *RECOMP_CTX c) {
    {   /* 009ab29e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ab29f RET */
}
__attribute__((noinline)) void fn_009ab2a0(X86 *RECOMP_CTX c) {
    {   /* 009ab2a0 PUSH 0x3e99999a */
        uint32_t v_ = 0x3e99999au;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ab2a5 PUSH 0xa16a1c */
        uint32_t v_ = 0xa16a1cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd920u;  /* 009ab2aa MOV ECX,0xadd920 */
    {   /* 009ab2af CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ab2b4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9ab2afu; recomp_jump(c, 0x9ab2b4u); return;
}
__attribute__((noinline)) void fn_009ab2b4(X86 *RECOMP_CTX c) {
    {   /* 009ab2b4 PUSH 0x9e3870 */
        uint32_t v_ = 0x9e3870u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ab2b9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ab2beu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ab2b9u; recomp_jump(c, 0x9ab2beu); return;
}
__attribute__((noinline)) void fn_009ab2be(X86 *RECOMP_CTX c) {
    {   /* 009ab2be POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ab2bf RET */
}
__attribute__((noinline)) void fn_009ab2c0(X86 *RECOMP_CTX c) {
    {   /* 009ab2c0 PUSH 0x41200000 */
        uint32_t v_ = 0x41200000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ab2c5 PUSH 0xa16a28 */
        uint32_t v_ = 0xa16a28u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade268u;  /* 009ab2ca MOV ECX,0xade268 */
    {   /* 009ab2cf CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ab2d4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9ab2cfu; recomp_jump(c, 0x9ab2d4u); return;
}
__attribute__((noinline)) void fn_009ab2d4(X86 *RECOMP_CTX c) {
    {   /* 009ab2d4 PUSH 0x9e3880 */
        uint32_t v_ = 0x9e3880u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ab2d9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ab2deu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ab2d9u; recomp_jump(c, 0x9ab2deu); return;
}
__attribute__((noinline)) void fn_009ab2de(X86 *RECOMP_CTX c) {
    {   /* 009ab2de POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ab2df RET */
}
__attribute__((noinline)) void fn_009ab2e0(X86 *RECOMP_CTX c) {
    {   /* 009ab2e0 PUSH 0x3e99999a */
        uint32_t v_ = 0x3e99999au;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ab2e5 PUSH 0xa16a34 */
        uint32_t v_ = 0xa16a34u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade1b0u;  /* 009ab2ea MOV ECX,0xade1b0 */
    {   /* 009ab2ef CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ab2f4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9ab2efu; recomp_jump(c, 0x9ab2f4u); return;
}
__attribute__((noinline)) void fn_009ab2f4(X86 *RECOMP_CTX c) {
    {   /* 009ab2f4 PUSH 0x9e3890 */
        uint32_t v_ = 0x9e3890u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ab2f9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ab2feu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ab2f9u; recomp_jump(c, 0x9ab2feu); return;
}
__attribute__((noinline)) void fn_009ab2fe(X86 *RECOMP_CTX c) {
    {   /* 009ab2fe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ab2ff RET */
}
__attribute__((noinline)) void fn_009ab300(X86 *RECOMP_CTX c) {
    {   /* 009ab300 PUSH 0x41200000 */
        uint32_t v_ = 0x41200000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ab305 PUSH 0xa16a40 */
        uint32_t v_ = 0xa16a40u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xaddf50u;  /* 009ab30a MOV ECX,0xaddf50 */
    {   /* 009ab30f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ab314u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9ab30fu; recomp_jump(c, 0x9ab314u); return;
}
__attribute__((noinline)) void fn_009ab314(X86 *RECOMP_CTX c) {
    {   /* 009ab314 PUSH 0x9e38a0 */
        uint32_t v_ = 0x9e38a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ab319 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ab31eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ab319u; recomp_jump(c, 0x9ab31eu); return;
}
__attribute__((noinline)) void fn_009ab31e(X86 *RECOMP_CTX c) {
    {   /* 009ab31e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ab31f RET */
}
__attribute__((noinline)) void fn_009ab320(X86 *RECOMP_CTX c) {
    {   /* 009ab320 PUSH 0x40a00000 */
        uint32_t v_ = 0x40a00000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ab325 PUSH 0xa16a54 */
        uint32_t v_ = 0xa16a54u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade228u;  /* 009ab32a MOV ECX,0xade228 */
    {   /* 009ab32f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ab334u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9ab32fu; recomp_jump(c, 0x9ab334u); return;
}
__attribute__((noinline)) void fn_009ab334(X86 *RECOMP_CTX c) {
    {   /* 009ab334 PUSH 0x9e38b0 */
        uint32_t v_ = 0x9e38b0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ab339 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ab33eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ab339u; recomp_jump(c, 0x9ab33eu); return;
}
__attribute__((noinline)) void fn_009ab33e(X86 *RECOMP_CTX c) {
    {   /* 009ab33e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ab33f RET */
}
__attribute__((noinline)) void fn_009ab340(X86 *RECOMP_CTX c) {
    {   /* 009ab340 PUSH 0x42480000 */
        uint32_t v_ = 0x42480000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ab345 PUSH 0xa16a70 */
        uint32_t v_ = 0xa16a70u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xaddb20u;  /* 009ab34a MOV ECX,0xaddb20 */
    {   /* 009ab34f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ab354u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9ab34fu; recomp_jump(c, 0x9ab354u); return;
}
__attribute__((noinline)) void fn_009ab354(X86 *RECOMP_CTX c) {
    {   /* 009ab354 PUSH 0x9e38c0 */
        uint32_t v_ = 0x9e38c0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ab359 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ab35eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ab359u; recomp_jump(c, 0x9ab35eu); return;
}
__attribute__((noinline)) void fn_009ab35e(X86 *RECOMP_CTX c) {
    {   /* 009ab35e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ab35f RET */
}
__attribute__((noinline)) void fn_009ab360(X86 *RECOMP_CTX c) {
    {   /* 009ab360 PUSH 0x41680000 */
        uint32_t v_ = 0x41680000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ab365 PUSH 0xa16a8c */
        uint32_t v_ = 0xa16a8cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xaddee0u;  /* 009ab36a MOV ECX,0xaddee0 */
    {   /* 009ab36f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ab374u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9ab36fu; recomp_jump(c, 0x9ab374u); return;
}
__attribute__((noinline)) void fn_009ab374(X86 *RECOMP_CTX c) {
    {   /* 009ab374 PUSH 0x9e38d0 */
        uint32_t v_ = 0x9e38d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ab379 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ab37eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ab379u; recomp_jump(c, 0x9ab37eu); return;
}
__attribute__((noinline)) void fn_009ab37e(X86 *RECOMP_CTX c) {
    {   /* 009ab37e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ab37f RET */
}
__attribute__((noinline)) void fn_009ab380(X86 *RECOMP_CTX c) {
    {   /* 009ab380 PUSH 0x3ecccccd */
        uint32_t v_ = 0x3ecccccdu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ab385 PUSH 0xa16aa8 */
        uint32_t v_ = 0xa16aa8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd870u;  /* 009ab38a MOV ECX,0xadd870 */
    {   /* 009ab38f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ab394u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9ab38fu; recomp_jump(c, 0x9ab394u); return;
}
__attribute__((noinline)) void fn_009ab394(X86 *RECOMP_CTX c) {
    {   /* 009ab394 PUSH 0x9e38e0 */
        uint32_t v_ = 0x9e38e0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ab399 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ab39eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ab399u; recomp_jump(c, 0x9ab39eu); return;
}
__attribute__((noinline)) void fn_009ab39e(X86 *RECOMP_CTX c) {
    {   /* 009ab39e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ab39f RET */
}
__attribute__((noinline)) void fn_009ab3a0(X86 *RECOMP_CTX c) {
    {   /* 009ab3a0 PUSH 0x40a00000 */
        uint32_t v_ = 0x40a00000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ab3a5 PUSH 0xa16acc */
        uint32_t v_ = 0xa16accu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd840u;  /* 009ab3aa MOV ECX,0xadd840 */
    {   /* 009ab3af CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ab3b4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9ab3afu; recomp_jump(c, 0x9ab3b4u); return;
}
__attribute__((noinline)) void fn_009ab3b4(X86 *RECOMP_CTX c) {
    {   /* 009ab3b4 PUSH 0x9e38f0 */
        uint32_t v_ = 0x9e38f0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ab3b9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ab3beu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ab3b9u; recomp_jump(c, 0x9ab3beu); return;
}
__attribute__((noinline)) void fn_009ab3be(X86 *RECOMP_CTX c) {
    {   /* 009ab3be POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ab3bf RET */
}
__attribute__((noinline)) void fn_009ab3c0(X86 *RECOMP_CTX c) {
    {   /* 009ab3c0 PUSH 0x3d4ccccd */
        uint32_t v_ = 0x3d4ccccdu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ab3c5 PUSH 0xa16af0 */
        uint32_t v_ = 0xa16af0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd9e0u;  /* 009ab3ca MOV ECX,0xadd9e0 */
    {   /* 009ab3cf CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ab3d4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9ab3cfu; recomp_jump(c, 0x9ab3d4u); return;
}
__attribute__((noinline)) void fn_009ab3d4(X86 *RECOMP_CTX c) {
    {   /* 009ab3d4 PUSH 0x9e3900 */
        uint32_t v_ = 0x9e3900u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ab3d9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ab3deu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ab3d9u; recomp_jump(c, 0x9ab3deu); return;
}
__attribute__((noinline)) void fn_009ab3de(X86 *RECOMP_CTX c) {
    {   /* 009ab3de POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ab3df RET */
}
__attribute__((noinline)) void fn_009ab3e0(X86 *RECOMP_CTX c) {
    {   /* 009ab3e0 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ab3e5 PUSH 0xa16b14 */
        uint32_t v_ = 0xa16b14u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade068u;  /* 009ab3ea MOV ECX,0xade068 */
    {   /* 009ab3ef CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ab3f4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9ab3efu; recomp_jump(c, 0x9ab3f4u); return;
}
__attribute__((noinline)) void fn_009ab3f4(X86 *RECOMP_CTX c) {
    {   /* 009ab3f4 PUSH 0x9e3910 */
        uint32_t v_ = 0x9e3910u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ab3f9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ab3feu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ab3f9u; recomp_jump(c, 0x9ab3feu); return;
}
__attribute__((noinline)) void fn_009ab3fe(X86 *RECOMP_CTX c) {
    {   /* 009ab3fe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ab3ff RET */
}
__attribute__((noinline)) void fn_009ab400(X86 *RECOMP_CTX c) {
    {   /* 009ab400 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ab402 PUSH 0xa16b38 */
        uint32_t v_ = 0xa16b38u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade200u;  /* 009ab407 MOV ECX,0xade200 */
    {   /* 009ab40c CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ab411u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9ab40cu; recomp_jump(c, 0x9ab411u); return;
}
__attribute__((noinline)) void fn_009ab411(X86 *RECOMP_CTX c) {
    {   /* 009ab411 PUSH 0x9e3920 */
        uint32_t v_ = 0x9e3920u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ab416 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ab41bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ab416u; recomp_jump(c, 0x9ab41bu); return;
}
__attribute__((noinline)) void fn_009ab41b(X86 *RECOMP_CTX c) {
    {   /* 009ab41b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ab41c RET */
}
__attribute__((noinline)) void fn_009ab420(X86 *RECOMP_CTX c) {
    {   /* 009ab420 PUSH 0x42c80000 */
        uint32_t v_ = 0x42c80000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ab425 PUSH 0xa16b58 */
        uint32_t v_ = 0xa16b58u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd850u;  /* 009ab42a MOV ECX,0xadd850 */
    {   /* 009ab42f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ab434u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9ab42fu; recomp_jump(c, 0x9ab434u); return;
}
__attribute__((noinline)) void fn_009ab434(X86 *RECOMP_CTX c) {
    {   /* 009ab434 PUSH 0x9e3930 */
        uint32_t v_ = 0x9e3930u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ab439 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ab43eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ab439u; recomp_jump(c, 0x9ab43eu); return;
}
__attribute__((noinline)) void fn_009ab43e(X86 *RECOMP_CTX c) {
    {   /* 009ab43e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ab43f RET */
}
__attribute__((noinline)) void fn_009ab440(X86 *RECOMP_CTX c) {
    {   /* 009ab440 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ab442 PUSH 0xa16b78 */
        uint32_t v_ = 0xa16b78u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadda00u;  /* 009ab447 MOV ECX,0xadda00 */
    {   /* 009ab44c CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ab451u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9ab44cu; recomp_jump(c, 0x9ab451u); return;
}
__attribute__((noinline)) void fn_009ab451(X86 *RECOMP_CTX c) {
    {   /* 009ab451 PUSH 0x9e3940 */
        uint32_t v_ = 0x9e3940u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ab456 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ab45bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ab456u; recomp_jump(c, 0x9ab45bu); return;
}
__attribute__((noinline)) void fn_009ab45b(X86 *RECOMP_CTX c) {
    {   /* 009ab45b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ab45c RET */
}
__attribute__((noinline)) void fn_009ab460(X86 *RECOMP_CTX c) {
    {   /* 009ab460 PUSH 0x42c80000 */
        uint32_t v_ = 0x42c80000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ab465 PUSH 0xa16b98 */
        uint32_t v_ = 0xa16b98u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xaddb50u;  /* 009ab46a MOV ECX,0xaddb50 */
    {   /* 009ab46f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ab474u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9ab46fu; recomp_jump(c, 0x9ab474u); return;
}
__attribute__((noinline)) void fn_009ab474(X86 *RECOMP_CTX c) {
    {   /* 009ab474 PUSH 0x9e3950 */
        uint32_t v_ = 0x9e3950u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ab479 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ab47eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ab479u; recomp_jump(c, 0x9ab47eu); return;
}
__attribute__((noinline)) void fn_009ab47e(X86 *RECOMP_CTX c) {
    {   /* 009ab47e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ab47f RET */
}
__attribute__((noinline)) void fn_009ab480(X86 *RECOMP_CTX c) {
    {   /* 009ab480 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ab482 PUSH 0xa16bb8 */
        uint32_t v_ = 0xa16bb8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade1a8u;  /* 009ab487 MOV ECX,0xade1a8 */
    {   /* 009ab48c CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ab491u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9ab48cu; recomp_jump(c, 0x9ab491u); return;
}
__attribute__((noinline)) void fn_009ab491(X86 *RECOMP_CTX c) {
    {   /* 009ab491 PUSH 0x9e3960 */
        uint32_t v_ = 0x9e3960u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ab496 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ab49bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ab496u; recomp_jump(c, 0x9ab49bu); return;
}
__attribute__((noinline)) void fn_009ab49b(X86 *RECOMP_CTX c) {
    {   /* 009ab49b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ab49c RET */
}
__attribute__((noinline)) void fn_009ab4a0(X86 *RECOMP_CTX c) {
    {   /* 009ab4a0 PUSH 0x42c80000 */
        uint32_t v_ = 0x42c80000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ab4a5 PUSH 0xa16bd0 */
        uint32_t v_ = 0xa16bd0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadda20u;  /* 009ab4aa MOV ECX,0xadda20 */
    {   /* 009ab4af CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ab4b4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9ab4afu; recomp_jump(c, 0x9ab4b4u); return;
}
__attribute__((noinline)) void fn_009ab4b4(X86 *RECOMP_CTX c) {
    {   /* 009ab4b4 PUSH 0x9e3970 */
        uint32_t v_ = 0x9e3970u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ab4b9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ab4beu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ab4b9u; recomp_jump(c, 0x9ab4beu); return;
}
__attribute__((noinline)) void fn_009ab4be(X86 *RECOMP_CTX c) {
    {   /* 009ab4be POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ab4bf RET */
}
__attribute__((noinline)) void fn_009ab4c0(X86 *RECOMP_CTX c) {
    {   /* 009ab4c0 PUSH 0x5 */
        uint32_t v_ = 0x5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ab4c2 PUSH 0xa16be8 */
        uint32_t v_ = 0xa16be8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xaddf58u;  /* 009ab4c7 MOV ECX,0xaddf58 */
    {   /* 009ab4cc CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ab4d1u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x9ab4ccu; recomp_jump(c, 0x9ab4d1u); return;
}
__attribute__((noinline)) void fn_009ab4d1(X86 *RECOMP_CTX c) {
    {   /* 009ab4d1 PUSH 0x9e3980 */
        uint32_t v_ = 0x9e3980u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ab4d6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ab4dbu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ab4d6u; recomp_jump(c, 0x9ab4dbu); return;
}
__attribute__((noinline)) void fn_009ab4db(X86 *RECOMP_CTX c) {
    {   /* 009ab4db POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ab4dc RET */
}
__attribute__((noinline)) void fn_009ab4e0(X86 *RECOMP_CTX c) {
    {   /* 009ab4e0 PUSH 0x3c */
        uint32_t v_ = 0x3cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ab4e2 PUSH 0xa16c00 */
        uint32_t v_ = 0xa16c00u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd880u;  /* 009ab4e7 MOV ECX,0xadd880 */
    {   /* 009ab4ec CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ab4f1u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x9ab4ecu; recomp_jump(c, 0x9ab4f1u); return;
}
__attribute__((noinline)) void fn_009ab4f1(X86 *RECOMP_CTX c) {
    {   /* 009ab4f1 PUSH 0x9e3990 */
        uint32_t v_ = 0x9e3990u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ab4f6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ab4fbu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ab4f6u; recomp_jump(c, 0x9ab4fbu); return;
}
__attribute__((noinline)) void fn_009ab4fb(X86 *RECOMP_CTX c) {
    {   /* 009ab4fb POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ab4fc RET */
}
__attribute__((noinline)) void fn_009ab500(X86 *RECOMP_CTX c) {
    {   /* 009ab500 PUSH 0x5a */
        uint32_t v_ = 0x5au;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ab502 PUSH 0xa16c18 */
        uint32_t v_ = 0xa16c18u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xaddb98u;  /* 009ab507 MOV ECX,0xaddb98 */
    {   /* 009ab50c CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ab511u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x9ab50cu; recomp_jump(c, 0x9ab511u); return;
}
__attribute__((noinline)) void fn_009ab511(X86 *RECOMP_CTX c) {
    {   /* 009ab511 PUSH 0x9e39a0 */
        uint32_t v_ = 0x9e39a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ab516 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ab51bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ab516u; recomp_jump(c, 0x9ab51bu); return;
}
__attribute__((noinline)) void fn_009ab51b(X86 *RECOMP_CTX c) {
    {   /* 009ab51b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ab51c RET */
}
__attribute__((noinline)) void fn_009ab520(X86 *RECOMP_CTX c) {
    {   /* 009ab520 PUSH 0x5 */
        uint32_t v_ = 0x5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ab522 PUSH 0xa16c30 */
        uint32_t v_ = 0xa16c30u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xaddba0u;  /* 009ab527 MOV ECX,0xaddba0 */
    {   /* 009ab52c CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ab531u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x9ab52cu; recomp_jump(c, 0x9ab531u); return;
}
__attribute__((noinline)) void fn_009ab531(X86 *RECOMP_CTX c) {
    {   /* 009ab531 PUSH 0x9e39b0 */
        uint32_t v_ = 0x9e39b0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ab536 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ab53bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ab536u; recomp_jump(c, 0x9ab53bu); return;
}
__attribute__((noinline)) void fn_009ab53b(X86 *RECOMP_CTX c) {
    {   /* 009ab53b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ab53c RET */
}
__attribute__((noinline)) void fn_009ab540(X86 *RECOMP_CTX c) {
    {   /* 009ab540 PUSH 0x4b */
        uint32_t v_ = 0x4bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ab542 PUSH 0xa16c48 */
        uint32_t v_ = 0xa16c48u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xaddd00u;  /* 009ab547 MOV ECX,0xaddd00 */
    {   /* 009ab54c CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ab551u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x9ab54cu; recomp_jump(c, 0x9ab551u); return;
}
__attribute__((noinline)) void fn_009ab551(X86 *RECOMP_CTX c) {
    {   /* 009ab551 PUSH 0x9e39c0 */
        uint32_t v_ = 0x9e39c0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ab556 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ab55bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ab556u; recomp_jump(c, 0x9ab55bu); return;
}
__attribute__((noinline)) void fn_009ab55b(X86 *RECOMP_CTX c) {
    {   /* 009ab55b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ab55c RET */
}
__attribute__((noinline)) void fn_009ab560(X86 *RECOMP_CTX c) {
    {   /* 009ab560 PUSH 0x42c80000 */
        uint32_t v_ = 0x42c80000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ab565 PUSH 0xa16c60 */
        uint32_t v_ = 0xa16c60u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd998u;  /* 009ab56a MOV ECX,0xadd998 */
    {   /* 009ab56f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ab574u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9ab56fu; recomp_jump(c, 0x9ab574u); return;
}
__attribute__((noinline)) void fn_009ab574(X86 *RECOMP_CTX c) {
    {   /* 009ab574 PUSH 0x9e39d0 */
        uint32_t v_ = 0x9e39d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ab579 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ab57eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ab579u; recomp_jump(c, 0x9ab57eu); return;
}
__attribute__((noinline)) void fn_009ab57e(X86 *RECOMP_CTX c) {
    {   /* 009ab57e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ab57f RET */
}
__attribute__((noinline)) void fn_009ab580(X86 *RECOMP_CTX c) {
    {   /* 009ab580 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ab582 PUSH 0xa16c74 */
        uint32_t v_ = 0xa16c74u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xaddb08u;  /* 009ab587 MOV ECX,0xaddb08 */
    {   /* 009ab58c CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ab591u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9ab58cu; recomp_jump(c, 0x9ab591u); return;
}
__attribute__((noinline)) void fn_009ab591(X86 *RECOMP_CTX c) {
    {   /* 009ab591 PUSH 0x9e39e0 */
        uint32_t v_ = 0x9e39e0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ab596 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ab59bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ab596u; recomp_jump(c, 0x9ab59bu); return;
}
__attribute__((noinline)) void fn_009ab59b(X86 *RECOMP_CTX c) {
    {   /* 009ab59b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ab59c RET */
}
__attribute__((noinline)) void fn_009ab5a0(X86 *RECOMP_CTX c) {
    {   /* 009ab5a0 PUSH 0x41c80000 */
        uint32_t v_ = 0x41c80000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ab5a5 PUSH 0xa16c88 */
        uint32_t v_ = 0xa16c88u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd8e8u;  /* 009ab5aa MOV ECX,0xadd8e8 */
    {   /* 009ab5af CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ab5b4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9ab5afu; recomp_jump(c, 0x9ab5b4u); return;
}
__attribute__((noinline)) void fn_009ab5b4(X86 *RECOMP_CTX c) {
    {   /* 009ab5b4 PUSH 0x9e39f0 */
        uint32_t v_ = 0x9e39f0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ab5b9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ab5beu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ab5b9u; recomp_jump(c, 0x9ab5beu); return;
}
__attribute__((noinline)) void fn_009ab5be(X86 *RECOMP_CTX c) {
    {   /* 009ab5be POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ab5bf RET */
}
__attribute__((noinline)) void fn_009ab5c0(X86 *RECOMP_CTX c) {
    {   /* 009ab5c0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ab5c2 PUSH 0xa16ca4 */
        uint32_t v_ = 0xa16ca4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade250u;  /* 009ab5c7 MOV ECX,0xade250 */
    {   /* 009ab5cc CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ab5d1u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9ab5ccu; recomp_jump(c, 0x9ab5d1u); return;
}
__attribute__((noinline)) void fn_009ab5d1(X86 *RECOMP_CTX c) {
    {   /* 009ab5d1 PUSH 0x9e3a00 */
        uint32_t v_ = 0x9e3a00u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ab5d6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ab5dbu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ab5d6u; recomp_jump(c, 0x9ab5dbu); return;
}
__attribute__((noinline)) void fn_009ab5db(X86 *RECOMP_CTX c) {
    {   /* 009ab5db POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ab5dc RET */
}
__attribute__((noinline)) void fn_009ab5e0(X86 *RECOMP_CTX c) {
    {   /* 009ab5e0 PUSH 0x40400000 */
        uint32_t v_ = 0x40400000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ab5e5 PUSH 0xa16cb8 */
        uint32_t v_ = 0xa16cb8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd8e0u;  /* 009ab5ea MOV ECX,0xadd8e0 */
    {   /* 009ab5ef CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ab5f4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9ab5efu; recomp_jump(c, 0x9ab5f4u); return;
}
__attribute__((noinline)) void fn_009ab5f4(X86 *RECOMP_CTX c) {
    {   /* 009ab5f4 PUSH 0x9e3a10 */
        uint32_t v_ = 0x9e3a10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ab5f9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ab5feu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ab5f9u; recomp_jump(c, 0x9ab5feu); return;
}
__attribute__((noinline)) void fn_009ab5fe(X86 *RECOMP_CTX c) {
    {   /* 009ab5fe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ab5ff RET */
}
__attribute__((noinline)) void fn_009ab600(X86 *RECOMP_CTX c) {
    {   /* 009ab600 PUSH 0x3dcccccd */
        uint32_t v_ = 0x3dcccccdu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ab605 PUSH 0xa16ccc */
        uint32_t v_ = 0xa16cccu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade1a0u;  /* 009ab60a MOV ECX,0xade1a0 */
    {   /* 009ab60f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ab614u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9ab60fu; recomp_jump(c, 0x9ab614u); return;
}
__attribute__((noinline)) void fn_009ab614(X86 *RECOMP_CTX c) {
    {   /* 009ab614 PUSH 0x9e3a20 */
        uint32_t v_ = 0x9e3a20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ab619 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ab61eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ab619u; recomp_jump(c, 0x9ab61eu); return;
}
__attribute__((noinline)) void fn_009ab61e(X86 *RECOMP_CTX c) {
    {   /* 009ab61e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ab61f RET */
}
__attribute__((noinline)) void fn_009ab620(X86 *RECOMP_CTX c) {
    {   /* 009ab620 PUSH 0x3f666666 */
        uint32_t v_ = 0x3f666666u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ab625 PUSH 0xa16ce0 */
        uint32_t v_ = 0xa16ce0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xaddc08u;  /* 009ab62a MOV ECX,0xaddc08 */
    {   /* 009ab62f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ab634u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9ab62fu; recomp_jump(c, 0x9ab634u); return;
}
__attribute__((noinline)) void fn_009ab634(X86 *RECOMP_CTX c) {
    {   /* 009ab634 PUSH 0x9e3a30 */
        uint32_t v_ = 0x9e3a30u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ab639 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ab63eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ab639u; recomp_jump(c, 0x9ab63eu); return;
}
__attribute__((noinline)) void fn_009ab63e(X86 *RECOMP_CTX c) {
    {   /* 009ab63e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ab63f RET */
}
__attribute__((noinline)) void fn_009ab640(X86 *RECOMP_CTX c) {
    {   /* 009ab640 PUSH 0x41f00000 */
        uint32_t v_ = 0x41f00000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ab645 PUSH 0xa16cf0 */
        uint32_t v_ = 0xa16cf0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xaddeb8u;  /* 009ab64a MOV ECX,0xaddeb8 */
    {   /* 009ab64f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ab654u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9ab64fu; recomp_jump(c, 0x9ab654u); return;
}
__attribute__((noinline)) void fn_009ab654(X86 *RECOMP_CTX c) {
    {   /* 009ab654 PUSH 0x9e3a40 */
        uint32_t v_ = 0x9e3a40u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ab659 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ab65eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ab659u; recomp_jump(c, 0x9ab65eu); return;
}
__attribute__((noinline)) void fn_009ab65e(X86 *RECOMP_CTX c) {
    {   /* 009ab65e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ab65f RET */
}
__attribute__((noinline)) void fn_009ab660(X86 *RECOMP_CTX c) {
    {   /* 009ab660 PUSH 0xbe4ccccd */
        uint32_t v_ = 0xbe4ccccdu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ab665 PUSH 0xa16d08 */
        uint32_t v_ = 0xa16d08u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xaddbd0u;  /* 009ab66a MOV ECX,0xaddbd0 */
    {   /* 009ab66f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ab674u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9ab66fu; recomp_jump(c, 0x9ab674u); return;
}
__attribute__((noinline)) void fn_009ab674(X86 *RECOMP_CTX c) {
    {   /* 009ab674 PUSH 0x9e3a50 */
        uint32_t v_ = 0x9e3a50u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ab679 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ab67eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ab679u; recomp_jump(c, 0x9ab67eu); return;
}
__attribute__((noinline)) void fn_009ab67e(X86 *RECOMP_CTX c) {
    {   /* 009ab67e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ab67f RET */
}
__attribute__((noinline)) void fn_009ab680(X86 *RECOMP_CTX c) {
    {   /* 009ab680 PUSH 0x3f000000 */
        uint32_t v_ = 0x3f000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ab685 PUSH 0xa16d20 */
        uint32_t v_ = 0xa16d20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xaddc20u;  /* 009ab68a MOV ECX,0xaddc20 */
    {   /* 009ab68f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ab694u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9ab68fu; recomp_jump(c, 0x9ab694u); return;
}
__attribute__((noinline)) void fn_009ab694(X86 *RECOMP_CTX c) {
    {   /* 009ab694 PUSH 0x9e3a60 */
        uint32_t v_ = 0x9e3a60u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ab699 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ab69eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ab699u; recomp_jump(c, 0x9ab69eu); return;
}
__attribute__((noinline)) void fn_009ab69e(X86 *RECOMP_CTX c) {
    {   /* 009ab69e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ab69f RET */
}
__attribute__((noinline)) void fn_009ab6a0(X86 *RECOMP_CTX c) {
    {   /* 009ab6a0 PUSH 0x40000000 */
        uint32_t v_ = 0x40000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ab6a5 PUSH 0xa16d3c */
        uint32_t v_ = 0xa16d3cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade248u;  /* 009ab6aa MOV ECX,0xade248 */
    {   /* 009ab6af CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ab6b4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9ab6afu; recomp_jump(c, 0x9ab6b4u); return;
}
__attribute__((noinline)) void fn_009ab6b4(X86 *RECOMP_CTX c) {
    {   /* 009ab6b4 PUSH 0x9e3a70 */
        uint32_t v_ = 0x9e3a70u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ab6b9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ab6beu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ab6b9u; recomp_jump(c, 0x9ab6beu); return;
}
__attribute__((noinline)) void fn_009ab6be(X86 *RECOMP_CTX c) {
    {   /* 009ab6be POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ab6bf RET */
}
__attribute__((noinline)) void fn_009ab6c0(X86 *RECOMP_CTX c) {
    {   /* 009ab6c0 PUSH 0x3e800000 */
        uint32_t v_ = 0x3e800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ab6c5 PUSH 0xa16d50 */
        uint32_t v_ = 0xa16d50u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadda08u;  /* 009ab6ca MOV ECX,0xadda08 */
    {   /* 009ab6cf CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ab6d4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9ab6cfu; recomp_jump(c, 0x9ab6d4u); return;
}
__attribute__((noinline)) void fn_009ab6d4(X86 *RECOMP_CTX c) {
    {   /* 009ab6d4 PUSH 0x9e3a80 */
        uint32_t v_ = 0x9e3a80u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ab6d9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ab6deu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ab6d9u; recomp_jump(c, 0x9ab6deu); return;
}
__attribute__((noinline)) void fn_009ab6de(X86 *RECOMP_CTX c) {
    {   /* 009ab6de POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ab6df RET */
}
__attribute__((noinline)) void fn_009ab6e0(X86 *RECOMP_CTX c) {
    {   /* 009ab6e0 PUSH 0x40200000 */
        uint32_t v_ = 0x40200000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ab6e5 PUSH 0xa16d68 */
        uint32_t v_ = 0xa16d68u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xaddf38u;  /* 009ab6ea MOV ECX,0xaddf38 */
    {   /* 009ab6ef CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ab6f4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9ab6efu; recomp_jump(c, 0x9ab6f4u); return;
}
__attribute__((noinline)) void fn_009ab6f4(X86 *RECOMP_CTX c) {
    {   /* 009ab6f4 PUSH 0x9e3a90 */
        uint32_t v_ = 0x9e3a90u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ab6f9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ab6feu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ab6f9u; recomp_jump(c, 0x9ab6feu); return;
}
__attribute__((noinline)) void fn_009ab6fe(X86 *RECOMP_CTX c) {
    {   /* 009ab6fe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ab6ff RET */
}
__attribute__((noinline)) void fn_009ab700(X86 *RECOMP_CTX c) {
    {   /* 009ab700 PUSH 0x3ba3d70a */
        uint32_t v_ = 0x3ba3d70au;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ab705 PUSH 0xa16d7c */
        uint32_t v_ = 0xa16d7cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xaddc90u;  /* 009ab70a MOV ECX,0xaddc90 */
    {   /* 009ab70f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ab714u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9ab70fu; recomp_jump(c, 0x9ab714u); return;
}
__attribute__((noinline)) void fn_009ab714(X86 *RECOMP_CTX c) {
    {   /* 009ab714 PUSH 0x9e3aa0 */
        uint32_t v_ = 0x9e3aa0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ab719 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ab71eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ab719u; recomp_jump(c, 0x9ab71eu); return;
}
__attribute__((noinline)) void fn_009ab71e(X86 *RECOMP_CTX c) {
    {   /* 009ab71e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ab71f RET */
}
__attribute__((noinline)) void fn_009ab720(X86 *RECOMP_CTX c) {
    {   /* 009ab720 PUSH 0x3b449ba6 */
        uint32_t v_ = 0x3b449ba6u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ab725 PUSH 0xa16d90 */
        uint32_t v_ = 0xa16d90u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade150u;  /* 009ab72a MOV ECX,0xade150 */
    {   /* 009ab72f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ab734u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9ab72fu; recomp_jump(c, 0x9ab734u); return;
}
__attribute__((noinline)) void fn_009ab734(X86 *RECOMP_CTX c) {
    {   /* 009ab734 PUSH 0x9e3ab0 */
        uint32_t v_ = 0x9e3ab0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ab739 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ab73eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ab739u; recomp_jump(c, 0x9ab73eu); return;
}
__attribute__((noinline)) void fn_009ab73e(X86 *RECOMP_CTX c) {
    {   /* 009ab73e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ab73f RET */
}
__attribute__((noinline)) void fn_009ab740(X86 *RECOMP_CTX c) {
    {   /* 009ab740 PUSH 0x3b656042 */
        uint32_t v_ = 0x3b656042u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ab745 PUSH 0xa16da4 */
        uint32_t v_ = 0xa16da4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd9e8u;  /* 009ab74a MOV ECX,0xadd9e8 */
    {   /* 009ab74f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ab754u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9ab74fu; recomp_jump(c, 0x9ab754u); return;
}
__attribute__((noinline)) void fn_009ab754(X86 *RECOMP_CTX c) {
    {   /* 009ab754 PUSH 0x9e3ac0 */
        uint32_t v_ = 0x9e3ac0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ab759 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ab75eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ab759u; recomp_jump(c, 0x9ab75eu); return;
}
__attribute__((noinline)) void fn_009ab75e(X86 *RECOMP_CTX c) {
    {   /* 009ab75e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ab75f RET */
}
__attribute__((noinline)) void fn_009ab760(X86 *RECOMP_CTX c) {
    {   /* 009ab760 PUSH 0x3b23d70a */
        uint32_t v_ = 0x3b23d70au;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ab765 PUSH 0xa16db8 */
        uint32_t v_ = 0xa16db8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade130u;  /* 009ab76a MOV ECX,0xade130 */
    {   /* 009ab76f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ab774u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9ab76fu; recomp_jump(c, 0x9ab774u); return;
}
__attribute__((noinline)) void fn_009ab774(X86 *RECOMP_CTX c) {
    {   /* 009ab774 PUSH 0x9e3ad0 */
        uint32_t v_ = 0x9e3ad0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ab779 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ab77eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ab779u; recomp_jump(c, 0x9ab77eu); return;
}
__attribute__((noinline)) void fn_009ab77e(X86 *RECOMP_CTX c) {
    {   /* 009ab77e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ab77f RET */
}
__attribute__((noinline)) void fn_009ab780(X86 *RECOMP_CTX c) {
    {   /* 009ab780 PUSH 0xbc23d70a */
        uint32_t v_ = 0xbc23d70au;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ab785 PUSH 0xa16dcc */
        uint32_t v_ = 0xa16dccu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xaddae0u;  /* 009ab78a MOV ECX,0xaddae0 */
    {   /* 009ab78f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ab794u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9ab78fu; recomp_jump(c, 0x9ab794u); return;
}
__attribute__((noinline)) void fn_009ab794(X86 *RECOMP_CTX c) {
    {   /* 009ab794 PUSH 0x9e3ae0 */
        uint32_t v_ = 0x9e3ae0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ab799 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ab79eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ab799u; recomp_jump(c, 0x9ab79eu); return;
}
__attribute__((noinline)) void fn_009ab79e(X86 *RECOMP_CTX c) {
    {   /* 009ab79e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ab79f RET */
}
__attribute__((noinline)) void fn_009ab7a0(X86 *RECOMP_CTX c) {
    {   /* 009ab7a0 PUSH 0xbc23d70a */
        uint32_t v_ = 0xbc23d70au;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ab7a5 PUSH 0xa16de0 */
        uint32_t v_ = 0xa16de0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadda78u;  /* 009ab7aa MOV ECX,0xadda78 */
    {   /* 009ab7af CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ab7b4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9ab7afu; recomp_jump(c, 0x9ab7b4u); return;
}
__attribute__((noinline)) void fn_009ab7b4(X86 *RECOMP_CTX c) {
    {   /* 009ab7b4 PUSH 0x9e3af0 */
        uint32_t v_ = 0x9e3af0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ab7b9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ab7beu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ab7b9u; recomp_jump(c, 0x9ab7beu); return;
}
__attribute__((noinline)) void fn_009ab7be(X86 *RECOMP_CTX c) {
    {   /* 009ab7be POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ab7bf RET */
}
__attribute__((noinline)) void fn_009ab7c0(X86 *RECOMP_CTX c) {
    {   /* 009ab7c0 PUSH 0x3b656042 */
        uint32_t v_ = 0x3b656042u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ab7c5 PUSH 0xa16df4 */
        uint32_t v_ = 0xa16df4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xaddb10u;  /* 009ab7ca MOV ECX,0xaddb10 */
    {   /* 009ab7cf CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ab7d4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9ab7cfu; recomp_jump(c, 0x9ab7d4u); return;
}
__attribute__((noinline)) void fn_009ab7d4(X86 *RECOMP_CTX c) {
    {   /* 009ab7d4 PUSH 0x9e3b00 */
        uint32_t v_ = 0x9e3b00u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ab7d9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ab7deu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ab7d9u; recomp_jump(c, 0x9ab7deu); return;
}
__attribute__((noinline)) void fn_009ab7de(X86 *RECOMP_CTX c) {
    {   /* 009ab7de POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ab7df RET */
}
__attribute__((noinline)) void fn_009ab7e0(X86 *RECOMP_CTX c) {
    {   /* 009ab7e0 PUSH 0x3b23d70a */
        uint32_t v_ = 0x3b23d70au;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ab7e5 PUSH 0xa16e08 */
        uint32_t v_ = 0xa16e08u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xaddbe0u;  /* 009ab7ea MOV ECX,0xaddbe0 */
    {   /* 009ab7ef CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ab7f4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9ab7efu; recomp_jump(c, 0x9ab7f4u); return;
}
__attribute__((noinline)) void fn_009ab7f4(X86 *RECOMP_CTX c) {
    {   /* 009ab7f4 PUSH 0x9e3b10 */
        uint32_t v_ = 0x9e3b10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ab7f9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ab7feu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ab7f9u; recomp_jump(c, 0x9ab7feu); return;
}
__attribute__((noinline)) void fn_009ab7fe(X86 *RECOMP_CTX c) {
    {   /* 009ab7fe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ab7ff RET */
}
__attribute__((noinline)) void fn_009ab800(X86 *RECOMP_CTX c) {
    {   /* 009ab800 PUSH 0xbca3d70a */
        uint32_t v_ = 0xbca3d70au;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ab805 PUSH 0xa16e1c */
        uint32_t v_ = 0xa16e1cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xaddb68u;  /* 009ab80a MOV ECX,0xaddb68 */
    {   /* 009ab80f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ab814u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9ab80fu; recomp_jump(c, 0x9ab814u); return;
}
__attribute__((noinline)) void fn_009ab814(X86 *RECOMP_CTX c) {
    {   /* 009ab814 PUSH 0x9e3b20 */
        uint32_t v_ = 0x9e3b20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ab819 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ab81eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ab819u; recomp_jump(c, 0x9ab81eu); return;
}
__attribute__((noinline)) void fn_009ab81e(X86 *RECOMP_CTX c) {
    {   /* 009ab81e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ab81f RET */
}
__attribute__((noinline)) void fn_009ab820(X86 *RECOMP_CTX c) {
    {   /* 009ab820 PUSH 0x3ba3d70a */
        uint32_t v_ = 0x3ba3d70au;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ab825 PUSH 0xa16e30 */
        uint32_t v_ = 0xa16e30u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xaddf60u;  /* 009ab82a MOV ECX,0xaddf60 */
    {   /* 009ab82f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ab834u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9ab82fu; recomp_jump(c, 0x9ab834u); return;
}
__attribute__((noinline)) void fn_009ab834(X86 *RECOMP_CTX c) {
    {   /* 009ab834 PUSH 0x9e3b30 */
        uint32_t v_ = 0x9e3b30u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ab839 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ab83eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ab839u; recomp_jump(c, 0x9ab83eu); return;
}
__attribute__((noinline)) void fn_009ab83e(X86 *RECOMP_CTX c) {
    {   /* 009ab83e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ab83f RET */
}
__attribute__((noinline)) void fn_009ab840(X86 *RECOMP_CTX c) {
    {   /* 009ab840 PUSH 0x3b449ba6 */
        uint32_t v_ = 0x3b449ba6u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ab845 PUSH 0xa16e44 */
        uint32_t v_ = 0xa16e44u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xaddfe8u;  /* 009ab84a MOV ECX,0xaddfe8 */
    {   /* 009ab84f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ab854u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9ab84fu; recomp_jump(c, 0x9ab854u); return;
}
__attribute__((noinline)) void fn_009ab854(X86 *RECOMP_CTX c) {
    {   /* 009ab854 PUSH 0x9e3b40 */
        uint32_t v_ = 0x9e3b40u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ab859 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ab85eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ab859u; recomp_jump(c, 0x9ab85eu); return;
}
__attribute__((noinline)) void fn_009ab85e(X86 *RECOMP_CTX c) {
    {   /* 009ab85e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ab85f RET */
}
__attribute__((noinline)) void fn_009ab860(X86 *RECOMP_CTX c) {
    {   /* 009ab860 PUSH 0xbc23d70a */
        uint32_t v_ = 0xbc23d70au;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ab865 PUSH 0xa16e58 */
        uint32_t v_ = 0xa16e58u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd918u;  /* 009ab86a MOV ECX,0xadd918 */
    {   /* 009ab86f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ab874u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9ab86fu; recomp_jump(c, 0x9ab874u); return;
}
__attribute__((noinline)) void fn_009ab874(X86 *RECOMP_CTX c) {
    {   /* 009ab874 PUSH 0x9e3b50 */
        uint32_t v_ = 0x9e3b50u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ab879 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ab87eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ab879u; recomp_jump(c, 0x9ab87eu); return;
}
__attribute__((noinline)) void fn_009ab87e(X86 *RECOMP_CTX c) {
    {   /* 009ab87e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ab87f RET */
}
__attribute__((noinline)) void fn_009ab880(X86 *RECOMP_CTX c) {
    {   /* 009ab880 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ab885 PUSH 0xa16e6c */
        uint32_t v_ = 0xa16e6cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xaddf70u;  /* 009ab88a MOV ECX,0xaddf70 */
    {   /* 009ab88f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ab894u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9ab88fu; recomp_jump(c, 0x9ab894u); return;
}
__attribute__((noinline)) void fn_009ab894(X86 *RECOMP_CTX c) {
    {   /* 009ab894 PUSH 0x9e3b60 */
        uint32_t v_ = 0x9e3b60u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ab899 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ab89eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ab899u; recomp_jump(c, 0x9ab89eu); return;
}
__attribute__((noinline)) void fn_009ab89e(X86 *RECOMP_CTX c) {
    {   /* 009ab89e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ab89f RET */
}
__attribute__((noinline)) void fn_009ab8a0(X86 *RECOMP_CTX c) {
    {   /* 009ab8a0 PUSH 0x40400000 */
        uint32_t v_ = 0x40400000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ab8a5 PUSH 0xa16e84 */
        uint32_t v_ = 0xa16e84u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd878u;  /* 009ab8aa MOV ECX,0xadd878 */
    {   /* 009ab8af CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ab8b4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9ab8afu; recomp_jump(c, 0x9ab8b4u); return;
}
__attribute__((noinline)) void fn_009ab8b4(X86 *RECOMP_CTX c) {
    {   /* 009ab8b4 PUSH 0x9e3b70 */
        uint32_t v_ = 0x9e3b70u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ab8b9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ab8beu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ab8b9u; recomp_jump(c, 0x9ab8beu); return;
}
__attribute__((noinline)) void fn_009ab8be(X86 *RECOMP_CTX c) {
    {   /* 009ab8be POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ab8bf RET */
}
__attribute__((noinline)) void fn_009ab8c0(X86 *RECOMP_CTX c) {
    {   /* 009ab8c0 PUSH 0x40a00000 */
        uint32_t v_ = 0x40a00000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ab8c5 PUSH 0xa16e9c */
        uint32_t v_ = 0xa16e9cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade168u;  /* 009ab8ca MOV ECX,0xade168 */
    {   /* 009ab8cf CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ab8d4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9ab8cfu; recomp_jump(c, 0x9ab8d4u); return;
}
__attribute__((noinline)) void fn_009ab8d4(X86 *RECOMP_CTX c) {
    {   /* 009ab8d4 PUSH 0x9e3b80 */
        uint32_t v_ = 0x9e3b80u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ab8d9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ab8deu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ab8d9u; recomp_jump(c, 0x9ab8deu); return;
}
__attribute__((noinline)) void fn_009ab8de(X86 *RECOMP_CTX c) {
    {   /* 009ab8de POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ab8df RET */
}
__attribute__((noinline)) void fn_009ab8e0(X86 *RECOMP_CTX c) {
    {   /* 009ab8e0 PUSH 0x3ecccccd */
        uint32_t v_ = 0x3ecccccdu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ab8e5 PUSH 0xa16eb4 */
        uint32_t v_ = 0xa16eb4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadda50u;  /* 009ab8ea MOV ECX,0xadda50 */
    {   /* 009ab8ef CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ab8f4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9ab8efu; recomp_jump(c, 0x9ab8f4u); return;
}
__attribute__((noinline)) void fn_009ab8f4(X86 *RECOMP_CTX c) {
    {   /* 009ab8f4 PUSH 0x9e3b90 */
        uint32_t v_ = 0x9e3b90u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ab8f9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ab8feu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ab8f9u; recomp_jump(c, 0x9ab8feu); return;
}
__attribute__((noinline)) void fn_009ab8fe(X86 *RECOMP_CTX c) {
    {   /* 009ab8fe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ab8ff RET */
}
__attribute__((noinline)) void fn_009ab900(X86 *RECOMP_CTX c) {
    {   /* 009ab900 PUSH 0x3ecccccd */
        uint32_t v_ = 0x3ecccccdu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ab905 PUSH 0xa16ecc */
        uint32_t v_ = 0xa16eccu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xaddc88u;  /* 009ab90a MOV ECX,0xaddc88 */
    {   /* 009ab90f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ab914u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9ab90fu; recomp_jump(c, 0x9ab914u); return;
}
__attribute__((noinline)) void fn_009ab914(X86 *RECOMP_CTX c) {
    {   /* 009ab914 PUSH 0x9e3ba0 */
        uint32_t v_ = 0x9e3ba0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ab919 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ab91eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ab919u; recomp_jump(c, 0x9ab91eu); return;
}
__attribute__((noinline)) void fn_009ab91e(X86 *RECOMP_CTX c) {
    {   /* 009ab91e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ab91f RET */
}
__attribute__((noinline)) void fn_009ab920(X86 *RECOMP_CTX c) {
    {   /* 009ab920 PUSH 0x1e */
        uint32_t v_ = 0x1eu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ab922 PUSH 0xa16eec */
        uint32_t v_ = 0xa16eecu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd9a0u;  /* 009ab927 MOV ECX,0xadd9a0 */
    {   /* 009ab92c CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ab931u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x9ab92cu; recomp_jump(c, 0x9ab931u); return;
}
__attribute__((noinline)) void fn_009ab931(X86 *RECOMP_CTX c) {
    {   /* 009ab931 PUSH 0x9e3bb0 */
        uint32_t v_ = 0x9e3bb0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ab936 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ab93bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ab936u; recomp_jump(c, 0x9ab93bu); return;
}
__attribute__((noinline)) void fn_009ab93b(X86 *RECOMP_CTX c) {
    {   /* 009ab93b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ab93c RET */
}
__attribute__((noinline)) void fn_009ab940(X86 *RECOMP_CTX c) {
    {   /* 009ab940 PUSH 0xbf400000 */
        uint32_t v_ = 0xbf400000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ab945 PUSH 0xa16f04 */
        uint32_t v_ = 0xa16f04u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xaddd48u;  /* 009ab94a MOV ECX,0xaddd48 */
    {   /* 009ab94f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ab954u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9ab94fu; recomp_jump(c, 0x9ab954u); return;
}
__attribute__((noinline)) void fn_009ab954(X86 *RECOMP_CTX c) {
    {   /* 009ab954 PUSH 0x9e3bc0 */
        uint32_t v_ = 0x9e3bc0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ab959 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ab95eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ab959u; recomp_jump(c, 0x9ab95eu); return;
}
__attribute__((noinline)) void fn_009ab95e(X86 *RECOMP_CTX c) {
    {   /* 009ab95e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ab95f RET */
}
__attribute__((noinline)) void fn_009ab960(X86 *RECOMP_CTX c) {
    {   /* 009ab960 PUSH 0x3f400000 */
        uint32_t v_ = 0x3f400000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ab965 PUSH 0xa16f14 */
        uint32_t v_ = 0xa16f14u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xaddf08u;  /* 009ab96a MOV ECX,0xaddf08 */
    {   /* 009ab96f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ab974u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9ab96fu; recomp_jump(c, 0x9ab974u); return;
}
__attribute__((noinline)) void fn_009ab974(X86 *RECOMP_CTX c) {
    {   /* 009ab974 PUSH 0x9e3bd0 */
        uint32_t v_ = 0x9e3bd0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ab979 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ab97eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ab979u; recomp_jump(c, 0x9ab97eu); return;
}
__attribute__((noinline)) void fn_009ab97e(X86 *RECOMP_CTX c) {
    {   /* 009ab97e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ab97f RET */
}
__attribute__((noinline)) void fn_009ab980(X86 *RECOMP_CTX c) {
    {   /* 009ab980 PUSH 0x3e800000 */
        uint32_t v_ = 0x3e800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ab985 PUSH 0xa16f24 */
        uint32_t v_ = 0xa16f24u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade060u;  /* 009ab98a MOV ECX,0xade060 */
    {   /* 009ab98f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ab994u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9ab98fu; recomp_jump(c, 0x9ab994u); return;
}
__attribute__((noinline)) void fn_009ab994(X86 *RECOMP_CTX c) {
    {   /* 009ab994 PUSH 0x9e3be0 */
        uint32_t v_ = 0x9e3be0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ab999 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ab99eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ab999u; recomp_jump(c, 0x9ab99eu); return;
}
__attribute__((noinline)) void fn_009ab99e(X86 *RECOMP_CTX c) {
    {   /* 009ab99e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ab99f RET */
}
__attribute__((noinline)) void fn_009ab9a0(X86 *RECOMP_CTX c) {
    {   /* 009ab9a0 PUSH 0xbe4ccccd */
        uint32_t v_ = 0xbe4ccccdu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ab9a5 PUSH 0xa16f34 */
        uint32_t v_ = 0xa16f34u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd970u;  /* 009ab9aa MOV ECX,0xadd970 */
    {   /* 009ab9af CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ab9b4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9ab9afu; recomp_jump(c, 0x9ab9b4u); return;
}
__attribute__((noinline)) void fn_009ab9b4(X86 *RECOMP_CTX c) {
    {   /* 009ab9b4 PUSH 0x9e3bf0 */
        uint32_t v_ = 0x9e3bf0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ab9b9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ab9beu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ab9b9u; recomp_jump(c, 0x9ab9beu); return;
}
__attribute__((noinline)) void fn_009ab9be(X86 *RECOMP_CTX c) {
    {   /* 009ab9be POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ab9bf RET */
}
__attribute__((noinline)) void fn_009ab9c0(X86 *RECOMP_CTX c) {
    {   /* 009ab9c0 PUSH 0x3e800000 */
        uint32_t v_ = 0x3e800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ab9c5 PUSH 0xa16f44 */
        uint32_t v_ = 0xa16f44u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xaddce8u;  /* 009ab9ca MOV ECX,0xaddce8 */
    {   /* 009ab9cf CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ab9d4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9ab9cfu; recomp_jump(c, 0x9ab9d4u); return;
}
__attribute__((noinline)) void fn_009ab9d4(X86 *RECOMP_CTX c) {
    {   /* 009ab9d4 PUSH 0x9e3c00 */
        uint32_t v_ = 0x9e3c00u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ab9d9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ab9deu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ab9d9u; recomp_jump(c, 0x9ab9deu); return;
}
__attribute__((noinline)) void fn_009ab9de(X86 *RECOMP_CTX c) {
    {   /* 009ab9de POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ab9df RET */
}
__attribute__((noinline)) void fn_009ab9e0(X86 *RECOMP_CTX c) {
    {   /* 009ab9e0 PUSH 0xbf800000 */
        uint32_t v_ = 0xbf800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ab9e5 PUSH 0xa16f54 */
        uint32_t v_ = 0xa16f54u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xaddd18u;  /* 009ab9ea MOV ECX,0xaddd18 */
    {   /* 009ab9ef CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ab9f4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9ab9efu; recomp_jump(c, 0x9ab9f4u); return;
}
__attribute__((noinline)) void fn_009ab9f4(X86 *RECOMP_CTX c) {
    {   /* 009ab9f4 PUSH 0x9e3c10 */
        uint32_t v_ = 0x9e3c10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ab9f9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ab9feu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ab9f9u; recomp_jump(c, 0x9ab9feu); return;
}
__attribute__((noinline)) void fn_009ab9fe(X86 *RECOMP_CTX c) {
    {   /* 009ab9fe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ab9ff RET */
}
__attribute__((noinline)) void fn_009aba00(X86 *RECOMP_CTX c) {
    {   /* 009aba00 PUSH 0x3f400000 */
        uint32_t v_ = 0x3f400000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aba05 PUSH 0xa16f64 */
        uint32_t v_ = 0xa16f64u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadda30u;  /* 009aba0a MOV ECX,0xadda30 */
    {   /* 009aba0f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aba14u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9aba0fu; recomp_jump(c, 0x9aba14u); return;
}
__attribute__((noinline)) void fn_009aba14(X86 *RECOMP_CTX c) {
    {   /* 009aba14 PUSH 0x9e3c20 */
        uint32_t v_ = 0x9e3c20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aba19 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aba1eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aba19u; recomp_jump(c, 0x9aba1eu); return;
}
__attribute__((noinline)) void fn_009aba1e(X86 *RECOMP_CTX c) {
    {   /* 009aba1e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aba1f RET */
}
__attribute__((noinline)) void fn_009aba20(X86 *RECOMP_CTX c) {
    {   /* 009aba20 PUSH 0x3f400000 */
        uint32_t v_ = 0x3f400000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aba25 PUSH 0xa16f78 */
        uint32_t v_ = 0xa16f78u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd938u;  /* 009aba2a MOV ECX,0xadd938 */
    {   /* 009aba2f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aba34u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9aba2fu; recomp_jump(c, 0x9aba34u); return;
}
__attribute__((noinline)) void fn_009aba34(X86 *RECOMP_CTX c) {
    {   /* 009aba34 PUSH 0x9e3c30 */
        uint32_t v_ = 0x9e3c30u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aba39 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aba3eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aba39u; recomp_jump(c, 0x9aba3eu); return;
}
__attribute__((noinline)) void fn_009aba3e(X86 *RECOMP_CTX c) {
    {   /* 009aba3e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aba3f RET */
}
__attribute__((noinline)) void fn_009aba40(X86 *RECOMP_CTX c) {
    {   /* 009aba40 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aba42 PUSH 0xa16f88 */
        uint32_t v_ = 0xa16f88u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade1b8u;  /* 009aba47 MOV ECX,0xade1b8 */
    {   /* 009aba4c CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aba51u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9aba4cu; recomp_jump(c, 0x9aba51u); return;
}
__attribute__((noinline)) void fn_009aba51(X86 *RECOMP_CTX c) {
    {   /* 009aba51 PUSH 0x9e3c40 */
        uint32_t v_ = 0x9e3c40u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aba56 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aba5bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aba56u; recomp_jump(c, 0x9aba5bu); return;
}
__attribute__((noinline)) void fn_009aba5b(X86 *RECOMP_CTX c) {
    {   /* 009aba5b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aba5c RET */
}
__attribute__((noinline)) void fn_009aba60(X86 *RECOMP_CTX c) {
    {   /* 009aba60 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aba65 PUSH 0xa16f98 */
        uint32_t v_ = 0xa16f98u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade0d0u;  /* 009aba6a MOV ECX,0xade0d0 */
    {   /* 009aba6f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aba74u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9aba6fu; recomp_jump(c, 0x9aba74u); return;
}
__attribute__((noinline)) void fn_009aba74(X86 *RECOMP_CTX c) {
    {   /* 009aba74 PUSH 0x9e3c50 */
        uint32_t v_ = 0x9e3c50u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aba79 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aba7eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aba79u; recomp_jump(c, 0x9aba7eu); return;
}
__attribute__((noinline)) void fn_009aba7e(X86 *RECOMP_CTX c) {
    {   /* 009aba7e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aba7f RET */
}
__attribute__((noinline)) void fn_009aba80(X86 *RECOMP_CTX c) {
    {   /* 009aba80 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aba85 PUSH 0xa16fa8 */
        uint32_t v_ = 0xa16fa8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade1c8u;  /* 009aba8a MOV ECX,0xade1c8 */
    {   /* 009aba8f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aba94u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9aba8fu; recomp_jump(c, 0x9aba94u); return;
}
__attribute__((noinline)) void fn_009aba94(X86 *RECOMP_CTX c) {
    {   /* 009aba94 PUSH 0x9e3c60 */
        uint32_t v_ = 0x9e3c60u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aba99 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aba9eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aba99u; recomp_jump(c, 0x9aba9eu); return;
}
__attribute__((noinline)) void fn_009aba9e(X86 *RECOMP_CTX c) {
    {   /* 009aba9e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aba9f RET */
}
__attribute__((noinline)) void fn_009abaa0(X86 *RECOMP_CTX c) {
    {   /* 009abaa0 PUSH 0xbe99999a */
        uint32_t v_ = 0xbe99999au;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009abaa5 PUSH 0xa16fbc */
        uint32_t v_ = 0xa16fbcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd948u;  /* 009abaaa MOV ECX,0xadd948 */
    {   /* 009abaaf CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9abab4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9abaafu; recomp_jump(c, 0x9abab4u); return;
}
__attribute__((noinline)) void fn_009abab4(X86 *RECOMP_CTX c) {
    {   /* 009abab4 PUSH 0x9e3c70 */
        uint32_t v_ = 0x9e3c70u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009abab9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ababeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9abab9u; recomp_jump(c, 0x9ababeu); return;
}
__attribute__((noinline)) void fn_009ababe(X86 *RECOMP_CTX c) {
    {   /* 009ababe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ababf RET */
}
__attribute__((noinline)) void fn_009abac0(X86 *RECOMP_CTX c) {
    {   /* 009abac0 PUSH 0x40000000 */
        uint32_t v_ = 0x40000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009abac5 PUSH 0xa16fd4 */
        uint32_t v_ = 0xa16fd4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadde68u;  /* 009abaca MOV ECX,0xadde68 */
    {   /* 009abacf CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9abad4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9abacfu; recomp_jump(c, 0x9abad4u); return;
}
__attribute__((noinline)) void fn_009abad4(X86 *RECOMP_CTX c) {
    {   /* 009abad4 PUSH 0x9e3c80 */
        uint32_t v_ = 0x9e3c80u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009abad9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9abadeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9abad9u; recomp_jump(c, 0x9abadeu); return;
}
__attribute__((noinline)) void fn_009abade(X86 *RECOMP_CTX c) {
    {   /* 009abade POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009abadf RET */
}
__attribute__((noinline)) void fn_009abae0(X86 *RECOMP_CTX c) {
    {   /* 009abae0 PUSH 0x43c00000 */
        uint32_t v_ = 0x43c00000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009abae5 PUSH 0xa16fe8 */
        uint32_t v_ = 0xa16fe8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xaddb28u;  /* 009abaea MOV ECX,0xaddb28 */
    {   /* 009abaef CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9abaf4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9abaefu; recomp_jump(c, 0x9abaf4u); return;
}
__attribute__((noinline)) void fn_009abaf4(X86 *RECOMP_CTX c) {
    {   /* 009abaf4 PUSH 0x9e3c90 */
        uint32_t v_ = 0x9e3c90u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009abaf9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9abafeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9abaf9u; recomp_jump(c, 0x9abafeu); return;
}
__attribute__((noinline)) void fn_009abafe(X86 *RECOMP_CTX c) {
    {   /* 009abafe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009abaff RET */
}
__attribute__((noinline)) void fn_009abb00(X86 *RECOMP_CTX c) {
    {   /* 009abb00 PUSH 0x42400000 */
        uint32_t v_ = 0x42400000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009abb05 PUSH 0xa17000 */
        uint32_t v_ = 0xa17000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xaddc68u;  /* 009abb0a MOV ECX,0xaddc68 */
    {   /* 009abb0f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9abb14u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9abb0fu; recomp_jump(c, 0x9abb14u); return;
}
__attribute__((noinline)) void fn_009abb14(X86 *RECOMP_CTX c) {
    {   /* 009abb14 PUSH 0x9e3ca0 */
        uint32_t v_ = 0x9e3ca0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009abb19 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9abb1eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9abb19u; recomp_jump(c, 0x9abb1eu); return;
}
__attribute__((noinline)) void fn_009abb1e(X86 *RECOMP_CTX c) {
    {   /* 009abb1e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009abb1f RET */
}
__attribute__((noinline)) void fn_009abb20(X86 *RECOMP_CTX c) {
    {   /* 009abb20 PUSH 0x40000000 */
        uint32_t v_ = 0x40000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009abb25 PUSH 0xa1701c */
        uint32_t v_ = 0xa1701cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xaddf48u;  /* 009abb2a MOV ECX,0xaddf48 */
    {   /* 009abb2f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9abb34u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9abb2fu; recomp_jump(c, 0x9abb34u); return;
}
__attribute__((noinline)) void fn_009abb34(X86 *RECOMP_CTX c) {
    {   /* 009abb34 PUSH 0x9e3cb0 */
        uint32_t v_ = 0x9e3cb0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009abb39 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9abb3eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9abb39u; recomp_jump(c, 0x9abb3eu); return;
}
__attribute__((noinline)) void fn_009abb3e(X86 *RECOMP_CTX c) {
    {   /* 009abb3e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009abb3f RET */
}
__attribute__((noinline)) void fn_009abb40(X86 *RECOMP_CTX c) {
    {   /* 009abb40 PUSH 0x40800000 */
        uint32_t v_ = 0x40800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009abb45 PUSH 0xa17038 */
        uint32_t v_ = 0xa17038u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xaddab8u;  /* 009abb4a MOV ECX,0xaddab8 */
    {   /* 009abb4f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9abb54u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9abb4fu; recomp_jump(c, 0x9abb54u); return;
}
__attribute__((noinline)) void fn_009abb54(X86 *RECOMP_CTX c) {
    {   /* 009abb54 PUSH 0x9e3cc0 */
        uint32_t v_ = 0x9e3cc0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009abb59 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9abb5eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9abb59u; recomp_jump(c, 0x9abb5eu); return;
}
__attribute__((noinline)) void fn_009abb5e(X86 *RECOMP_CTX c) {
    {   /* 009abb5e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009abb5f RET */
}
__attribute__((noinline)) void fn_009abb60(X86 *RECOMP_CTX c) {
    {   /* 009abb60 PUSH 0x3f400000 */
        uint32_t v_ = 0x3f400000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009abb65 PUSH 0xa17054 */
        uint32_t v_ = 0xa17054u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xaddf90u;  /* 009abb6a MOV ECX,0xaddf90 */
    {   /* 009abb6f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9abb74u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9abb6fu; recomp_jump(c, 0x9abb74u); return;
}
__attribute__((noinline)) void fn_009abb74(X86 *RECOMP_CTX c) {
    {   /* 009abb74 PUSH 0x9e3cd0 */
        uint32_t v_ = 0x9e3cd0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009abb79 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9abb7eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9abb79u; recomp_jump(c, 0x9abb7eu); return;
}
__attribute__((noinline)) void fn_009abb7e(X86 *RECOMP_CTX c) {
    {   /* 009abb7e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009abb7f RET */
}
__attribute__((noinline)) void fn_009abb80(X86 *RECOMP_CTX c) {
    {   /* 009abb80 PUSH 0x42480000 */
        uint32_t v_ = 0x42480000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009abb85 PUSH 0xa17070 */
        uint32_t v_ = 0xa17070u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadde28u;  /* 009abb8a MOV ECX,0xadde28 */
    {   /* 009abb8f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9abb94u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9abb8fu; recomp_jump(c, 0x9abb94u); return;
}
__attribute__((noinline)) void fn_009abb94(X86 *RECOMP_CTX c) {
    {   /* 009abb94 PUSH 0x9e3ce0 */
        uint32_t v_ = 0x9e3ce0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009abb99 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9abb9eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9abb99u; recomp_jump(c, 0x9abb9eu); return;
}
__attribute__((noinline)) void fn_009abb9e(X86 *RECOMP_CTX c) {
    {   /* 009abb9e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009abb9f RET */
}
__attribute__((noinline)) void fn_009abba0(X86 *RECOMP_CTX c) {
    {   /* 009abba0 PUSH 0x41c80000 */
        uint32_t v_ = 0x41c80000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009abba5 PUSH 0xa17084 */
        uint32_t v_ = 0xa17084u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadda10u;  /* 009abbaa MOV ECX,0xadda10 */
    {   /* 009abbaf CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9abbb4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9abbafu; recomp_jump(c, 0x9abbb4u); return;
}
__attribute__((noinline)) void fn_009abbb4(X86 *RECOMP_CTX c) {
    {   /* 009abbb4 PUSH 0x9e3cf0 */
        uint32_t v_ = 0x9e3cf0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009abbb9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9abbbeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9abbb9u; recomp_jump(c, 0x9abbbeu); return;
}
__attribute__((noinline)) void fn_009abbbe(X86 *RECOMP_CTX c) {
    {   /* 009abbbe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009abbbf RET */
}
__attribute__((noinline)) void fn_009abbc0(X86 *RECOMP_CTX c) {
    {   /* 009abbc0 PUSH 0x40a00000 */
        uint32_t v_ = 0x40a00000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009abbc5 PUSH 0xa17098 */
        uint32_t v_ = 0xa17098u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xaddfb8u;  /* 009abbca MOV ECX,0xaddfb8 */
    {   /* 009abbcf CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9abbd4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9abbcfu; recomp_jump(c, 0x9abbd4u); return;
}
__attribute__((noinline)) void fn_009abbd4(X86 *RECOMP_CTX c) {
    {   /* 009abbd4 PUSH 0x9e3d00 */
        uint32_t v_ = 0x9e3d00u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009abbd9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9abbdeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9abbd9u; recomp_jump(c, 0x9abbdeu); return;
}
__attribute__((noinline)) void fn_009abbde(X86 *RECOMP_CTX c) {
    {   /* 009abbde POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009abbdf RET */
}
__attribute__((noinline)) void fn_009abbe0(X86 *RECOMP_CTX c) {
    {   /* 009abbe0 PUSH 0x3e800000 */
        uint32_t v_ = 0x3e800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009abbe5 PUSH 0xa170ac */
        uint32_t v_ = 0xa170acu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade140u;  /* 009abbea MOV ECX,0xade140 */
    {   /* 009abbef CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9abbf4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9abbefu; recomp_jump(c, 0x9abbf4u); return;
}
__attribute__((noinline)) void fn_009abbf4(X86 *RECOMP_CTX c) {
    {   /* 009abbf4 PUSH 0x9e3d10 */
        uint32_t v_ = 0x9e3d10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009abbf9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9abbfeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9abbf9u; recomp_jump(c, 0x9abbfeu); return;
}
__attribute__((noinline)) void fn_009abbfe(X86 *RECOMP_CTX c) {
    {   /* 009abbfe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009abbff RET */
}
__attribute__((noinline)) void fn_009abc00(X86 *RECOMP_CTX c) {
    {   /* 009abc00 PUSH 0x3d4ccccd */
        uint32_t v_ = 0x3d4ccccdu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009abc05 PUSH 0xa170c0 */
        uint32_t v_ = 0xa170c0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd8f0u;  /* 009abc0a MOV ECX,0xadd8f0 */
    {   /* 009abc0f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9abc14u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9abc0fu; recomp_jump(c, 0x9abc14u); return;
}
__attribute__((noinline)) void fn_009abc14(X86 *RECOMP_CTX c) {
    {   /* 009abc14 PUSH 0x9e3d20 */
        uint32_t v_ = 0x9e3d20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009abc19 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9abc1eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9abc19u; recomp_jump(c, 0x9abc1eu); return;
}
__attribute__((noinline)) void fn_009abc1e(X86 *RECOMP_CTX c) {
    {   /* 009abc1e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009abc1f RET */
}
__attribute__((noinline)) void fn_009abc20(X86 *RECOMP_CTX c) {
    {   /* 009abc20 PUSH 0x3f000000 */
        uint32_t v_ = 0x3f000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009abc25 PUSH 0xa170dc */
        uint32_t v_ = 0xa170dcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade1e8u;  /* 009abc2a MOV ECX,0xade1e8 */
    {   /* 009abc2f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9abc34u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9abc2fu; recomp_jump(c, 0x9abc34u); return;
}
__attribute__((noinline)) void fn_009abc34(X86 *RECOMP_CTX c) {
    {   /* 009abc34 PUSH 0x9e3d30 */
        uint32_t v_ = 0x9e3d30u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009abc39 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9abc3eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9abc39u; recomp_jump(c, 0x9abc3eu); return;
}
__attribute__((noinline)) void fn_009abc3e(X86 *RECOMP_CTX c) {
    {   /* 009abc3e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009abc3f RET */
}
__attribute__((noinline)) void fn_009abc40(X86 *RECOMP_CTX c) {
    {   /* 009abc40 PUSH 0xa17104 */
        uint32_t v_ = 0xa17104u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009abc45 PUSH 0xa170f0 */
        uint32_t v_ = 0xa170f0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadda60u;  /* 009abc4a MOV ECX,0xadda60 */
    {   /* 009abc4f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9abc54u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9abc4fu; recomp_jump(c, 0x9abc54u); return;
}
__attribute__((noinline)) void fn_009abc54(X86 *RECOMP_CTX c) {
    {   /* 009abc54 PUSH 0x9e3d40 */
        uint32_t v_ = 0x9e3d40u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009abc59 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9abc5eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9abc59u; recomp_jump(c, 0x9abc5eu); return;
}
__attribute__((noinline)) void fn_009abc5e(X86 *RECOMP_CTX c) {
    {   /* 009abc5e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009abc5f RET */
}
__attribute__((noinline)) void fn_009abc60(X86 *RECOMP_CTX c) {
    {   /* 009abc60 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009abc65 PUSH 0xa1711c */
        uint32_t v_ = 0xa1711cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade1d0u;  /* 009abc6a MOV ECX,0xade1d0 */
    {   /* 009abc6f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9abc74u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9abc6fu; recomp_jump(c, 0x9abc74u); return;
}
__attribute__((noinline)) void fn_009abc74(X86 *RECOMP_CTX c) {
    {   /* 009abc74 PUSH 0x9e3d50 */
        uint32_t v_ = 0x9e3d50u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009abc79 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9abc7eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9abc79u; recomp_jump(c, 0x9abc7eu); return;
}
__attribute__((noinline)) void fn_009abc7e(X86 *RECOMP_CTX c) {
    {   /* 009abc7e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009abc7f RET */
}
__attribute__((noinline)) void fn_009abc80(X86 *RECOMP_CTX c) {
    {   /* 009abc80 PUSH 0x3f400000 */
        uint32_t v_ = 0x3f400000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009abc85 PUSH 0xa1712c */
        uint32_t v_ = 0xa1712cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd958u;  /* 009abc8a MOV ECX,0xadd958 */
    {   /* 009abc8f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9abc94u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9abc8fu; recomp_jump(c, 0x9abc94u); return;
}
__attribute__((noinline)) void fn_009abc94(X86 *RECOMP_CTX c) {
    {   /* 009abc94 PUSH 0x9e3d60 */
        uint32_t v_ = 0x9e3d60u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009abc99 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9abc9eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9abc99u; recomp_jump(c, 0x9abc9eu); return;
}
__attribute__((noinline)) void fn_009abc9e(X86 *RECOMP_CTX c) {
    {   /* 009abc9e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009abc9f RET */
}
__attribute__((noinline)) void fn_009abca0(X86 *RECOMP_CTX c) {
    {   /* 009abca0 PUSH 0x3ecccccd */
        uint32_t v_ = 0x3ecccccdu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009abca5 PUSH 0xa1713c */
        uint32_t v_ = 0xa1713cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xaddcf0u;  /* 009abcaa MOV ECX,0xaddcf0 */
    {   /* 009abcaf CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9abcb4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9abcafu; recomp_jump(c, 0x9abcb4u); return;
}
__attribute__((noinline)) void fn_009abcb4(X86 *RECOMP_CTX c) {
    {   /* 009abcb4 PUSH 0x9e3d70 */
        uint32_t v_ = 0x9e3d70u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009abcb9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9abcbeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9abcb9u; recomp_jump(c, 0x9abcbeu); return;
}
__attribute__((noinline)) void fn_009abcbe(X86 *RECOMP_CTX c) {
    {   /* 009abcbe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009abcbf RET */
}
__attribute__((noinline)) void fn_009abcc0(X86 *RECOMP_CTX c) {
    {   /* 009abcc0 PUSH 0x40000000 */
        uint32_t v_ = 0x40000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009abcc5 PUSH 0xa1714c */
        uint32_t v_ = 0xa1714cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xaddea0u;  /* 009abcca MOV ECX,0xaddea0 */
    {   /* 009abccf CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9abcd4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9abccfu; recomp_jump(c, 0x9abcd4u); return;
}
__attribute__((noinline)) void fn_009abcd4(X86 *RECOMP_CTX c) {
    {   /* 009abcd4 PUSH 0x9e3d80 */
        uint32_t v_ = 0x9e3d80u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009abcd9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9abcdeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9abcd9u; recomp_jump(c, 0x9abcdeu); return;
}
__attribute__((noinline)) void fn_009abcde(X86 *RECOMP_CTX c) {
    {   /* 009abcde POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009abcdf RET */
}
__attribute__((noinline)) void fn_009abce0(X86 *RECOMP_CTX c) {
    {   /* 009abce0 PUSH 0x44fa0000 */
        uint32_t v_ = 0x44fa0000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009abce5 PUSH 0xa17158 */
        uint32_t v_ = 0xa17158u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xaddac8u;  /* 009abcea MOV ECX,0xaddac8 */
    {   /* 009abcef CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9abcf4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9abcefu; recomp_jump(c, 0x9abcf4u); return;
}
__attribute__((noinline)) void fn_009abcf4(X86 *RECOMP_CTX c) {
    {   /* 009abcf4 PUSH 0x9e3d90 */
        uint32_t v_ = 0x9e3d90u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009abcf9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9abcfeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9abcf9u; recomp_jump(c, 0x9abcfeu); return;
}
__attribute__((noinline)) void fn_009abcfe(X86 *RECOMP_CTX c) {
    {   /* 009abcfe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009abcff RET */
}
__attribute__((noinline)) void fn_009abd00(X86 *RECOMP_CTX c) {
    {   /* 009abd00 PUSH 0x453b8000 */
        uint32_t v_ = 0x453b8000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009abd05 PUSH 0xa17178 */
        uint32_t v_ = 0xa17178u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadddf0u;  /* 009abd0a MOV ECX,0xadddf0 */
    {   /* 009abd0f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9abd14u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9abd0fu; recomp_jump(c, 0x9abd14u); return;
}
__attribute__((noinline)) void fn_009abd14(X86 *RECOMP_CTX c) {
    {   /* 009abd14 PUSH 0x9e3da0 */
        uint32_t v_ = 0x9e3da0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009abd19 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9abd1eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9abd19u; recomp_jump(c, 0x9abd1eu); return;
}
__attribute__((noinline)) void fn_009abd1e(X86 *RECOMP_CTX c) {
    {   /* 009abd1e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009abd1f RET */
}
__attribute__((noinline)) void fn_009abd20(X86 *RECOMP_CTX c) {
    {   /* 009abd20 PUSH 0xbf800000 */
        uint32_t v_ = 0xbf800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009abd25 PUSH 0xa17198 */
        uint32_t v_ = 0xa17198u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xaddd78u;  /* 009abd2a MOV ECX,0xaddd78 */
    {   /* 009abd2f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9abd34u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9abd2fu; recomp_jump(c, 0x9abd34u); return;
}
__attribute__((noinline)) void fn_009abd34(X86 *RECOMP_CTX c) {
    {   /* 009abd34 PUSH 0x9e3db0 */
        uint32_t v_ = 0x9e3db0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009abd39 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9abd3eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9abd39u; recomp_jump(c, 0x9abd3eu); return;
}
__attribute__((noinline)) void fn_009abd3e(X86 *RECOMP_CTX c) {
    {   /* 009abd3e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009abd3f RET */
}
__attribute__((noinline)) void fn_009abd40(X86 *RECOMP_CTX c) {
    {   /* 009abd40 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009abd45 PUSH 0xa171ac */
        uint32_t v_ = 0xa171acu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xaddb78u;  /* 009abd4a MOV ECX,0xaddb78 */
    {   /* 009abd4f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9abd54u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9abd4fu; recomp_jump(c, 0x9abd54u); return;
}
__attribute__((noinline)) void fn_009abd54(X86 *RECOMP_CTX c) {
    {   /* 009abd54 PUSH 0x9e3dc0 */
        uint32_t v_ = 0x9e3dc0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009abd59 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9abd5eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9abd59u; recomp_jump(c, 0x9abd5eu); return;
}
__attribute__((noinline)) void fn_009abd5e(X86 *RECOMP_CTX c) {
    {   /* 009abd5e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009abd5f RET */
}
__attribute__((noinline)) void fn_009abd60(X86 *RECOMP_CTX c) {
    {   /* 009abd60 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009abd62 PUSH 0xa171c0 */
        uint32_t v_ = 0xa171c0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd868u;  /* 009abd67 MOV ECX,0xadd868 */
    {   /* 009abd6c CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9abd71u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9abd6cu; recomp_jump(c, 0x9abd71u); return;
}
__attribute__((noinline)) void fn_009abd71(X86 *RECOMP_CTX c) {
    {   /* 009abd71 PUSH 0x9e3dd0 */
        uint32_t v_ = 0x9e3dd0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009abd76 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9abd7bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9abd76u; recomp_jump(c, 0x9abd7bu); return;
}
__attribute__((noinline)) void fn_009abd7b(X86 *RECOMP_CTX c) {
    {   /* 009abd7b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009abd7c RET */
}
__attribute__((noinline)) void fn_009abd80(X86 *RECOMP_CTX c) {
    {   /* 009abd80 PUSH 0x41200000 */
        uint32_t v_ = 0x41200000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009abd85 PUSH 0xa171d8 */
        uint32_t v_ = 0xa171d8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadde88u;  /* 009abd8a MOV ECX,0xadde88 */
    {   /* 009abd8f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9abd94u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9abd8fu; recomp_jump(c, 0x9abd94u); return;
}
__attribute__((noinline)) void fn_009abd94(X86 *RECOMP_CTX c) {
    {   /* 009abd94 PUSH 0x9e3de0 */
        uint32_t v_ = 0x9e3de0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009abd99 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9abd9eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9abd99u; recomp_jump(c, 0x9abd9eu); return;
}
__attribute__((noinline)) void fn_009abd9e(X86 *RECOMP_CTX c) {
    {   /* 009abd9e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009abd9f RET */
}
__attribute__((noinline)) void fn_009abda0(X86 *RECOMP_CTX c) {
    {   /* 009abda0 PUSH 0x40a00000 */
        uint32_t v_ = 0x40a00000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009abda5 PUSH 0xa171f4 */
        uint32_t v_ = 0xa171f4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xaddfe0u;  /* 009abdaa MOV ECX,0xaddfe0 */
    {   /* 009abdaf CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9abdb4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9abdafu; recomp_jump(c, 0x9abdb4u); return;
}
__attribute__((noinline)) void fn_009abdb4(X86 *RECOMP_CTX c) {
    {   /* 009abdb4 PUSH 0x9e3df0 */
        uint32_t v_ = 0x9e3df0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009abdb9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9abdbeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9abdb9u; recomp_jump(c, 0x9abdbeu); return;
}
__attribute__((noinline)) void fn_009abdbe(X86 *RECOMP_CTX c) {
    {   /* 009abdbe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009abdbf RET */
}
__attribute__((noinline)) void fn_009abdc0(X86 *RECOMP_CTX c) {
    {   /* 009abdc0 PUSH 0x3d4ccccd */
        uint32_t v_ = 0x3d4ccccdu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009abdc5 PUSH 0xa1720c */
        uint32_t v_ = 0xa1720cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadde50u;  /* 009abdca MOV ECX,0xadde50 */
    {   /* 009abdcf CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9abdd4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9abdcfu; recomp_jump(c, 0x9abdd4u); return;
}
__attribute__((noinline)) void fn_009abdd4(X86 *RECOMP_CTX c) {
    {   /* 009abdd4 PUSH 0x9e3e00 */
        uint32_t v_ = 0x9e3e00u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009abdd9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9abddeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9abdd9u; recomp_jump(c, 0x9abddeu); return;
}
__attribute__((noinline)) void fn_009abdde(X86 *RECOMP_CTX c) {
    {   /* 009abdde POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009abddf RET */
}
__attribute__((noinline)) void fn_009abde0(X86 *RECOMP_CTX c) {
    {   /* 009abde0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009abde2 PUSH 0xa17224 */
        uint32_t v_ = 0xa17224u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd888u;  /* 009abde7 MOV ECX,0xadd888 */
    {   /* 009abdec CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9abdf1u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9abdecu; recomp_jump(c, 0x9abdf1u); return;
}
__attribute__((noinline)) void fn_009abdf1(X86 *RECOMP_CTX c) {
    {   /* 009abdf1 PUSH 0x9e3e10 */
        uint32_t v_ = 0x9e3e10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009abdf6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9abdfbu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9abdf6u; recomp_jump(c, 0x9abdfbu); return;
}
__attribute__((noinline)) void fn_009abdfb(X86 *RECOMP_CTX c) {
    {   /* 009abdfb POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009abdfc RET */
}
__attribute__((noinline)) void fn_009abe00(X86 *RECOMP_CTX c) {
    {   /* 009abe00 PUSH 0x40000000 */
        uint32_t v_ = 0x40000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009abe05 PUSH 0xa17234 */
        uint32_t v_ = 0xa17234u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xaddfa0u;  /* 009abe0a MOV ECX,0xaddfa0 */
    {   /* 009abe0f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9abe14u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9abe0fu; recomp_jump(c, 0x9abe14u); return;
}
__attribute__((noinline)) void fn_009abe14(X86 *RECOMP_CTX c) {
    {   /* 009abe14 PUSH 0x9e3e20 */
        uint32_t v_ = 0x9e3e20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009abe19 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9abe1eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9abe19u; recomp_jump(c, 0x9abe1eu); return;
}
__attribute__((noinline)) void fn_009abe1e(X86 *RECOMP_CTX c) {
    {   /* 009abe1e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009abe1f RET */
}
__attribute__((noinline)) void fn_009abe20(X86 *RECOMP_CTX c) {
    {   /* 009abe20 PUSH 0x3e800000 */
        uint32_t v_ = 0x3e800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009abe25 PUSH 0xa17248 */
        uint32_t v_ = 0xa17248u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade100u;  /* 009abe2a MOV ECX,0xade100 */
    {   /* 009abe2f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9abe34u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9abe2fu; recomp_jump(c, 0x9abe34u); return;
}
__attribute__((noinline)) void fn_009abe34(X86 *RECOMP_CTX c) {
    {   /* 009abe34 PUSH 0x9e3e30 */
        uint32_t v_ = 0x9e3e30u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009abe39 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9abe3eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9abe39u; recomp_jump(c, 0x9abe3eu); return;
}
__attribute__((noinline)) void fn_009abe3e(X86 *RECOMP_CTX c) {
    {   /* 009abe3e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009abe3f RET */
}
__attribute__((noinline)) void fn_009abe40(X86 *RECOMP_CTX c) {
    {   /* 009abe40 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009abe42 PUSH 0xa1725c */
        uint32_t v_ = 0xa1725cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade040u;  /* 009abe47 MOV ECX,0xade040 */
    {   /* 009abe4c CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9abe51u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9abe4cu; recomp_jump(c, 0x9abe51u); return;
}
__attribute__((noinline)) void fn_009abe51(X86 *RECOMP_CTX c) {
    {   /* 009abe51 PUSH 0x9e3e40 */
        uint32_t v_ = 0x9e3e40u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009abe56 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9abe5bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9abe56u; recomp_jump(c, 0x9abe5bu); return;
}
__attribute__((noinline)) void fn_009abe5b(X86 *RECOMP_CTX c) {
    {   /* 009abe5b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009abe5c RET */
}
__attribute__((noinline)) void fn_009abe60(X86 *RECOMP_CTX c) {
    {   /* 009abe60 PUSH 0x3e8 */
        uint32_t v_ = 0x3e8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009abe65 PUSH 0xa17270 */
        uint32_t v_ = 0xa17270u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade028u;  /* 009abe6a MOV ECX,0xade028 */
    {   /* 009abe6f CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x9abe74u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x9abe6fu; recomp_jump(c, 0x9abe74u); return;
}
__attribute__((noinline)) void fn_009abe74(X86 *RECOMP_CTX c) {
    {   /* 009abe74 PUSH 0x9e3e50 */
        uint32_t v_ = 0x9e3e50u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009abe79 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9abe7eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9abe79u; recomp_jump(c, 0x9abe7eu); return;
}
__attribute__((noinline)) void fn_009abe7e(X86 *RECOMP_CTX c) {
    {   /* 009abe7e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009abe7f RET */
}
__attribute__((noinline)) void fn_009abe80(X86 *RECOMP_CTX c) {
    {   /* 009abe80 PUSH 0x4e20 */
        uint32_t v_ = 0x4e20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009abe85 PUSH 0xa1728c */
        uint32_t v_ = 0xa1728cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade110u;  /* 009abe8a MOV ECX,0xade110 */
    {   /* 009abe8f CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x9abe94u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x9abe8fu; recomp_jump(c, 0x9abe94u); return;
}
__attribute__((noinline)) void fn_009abe94(X86 *RECOMP_CTX c) {
    {   /* 009abe94 PUSH 0x9e3e60 */
        uint32_t v_ = 0x9e3e60u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009abe99 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9abe9eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9abe99u; recomp_jump(c, 0x9abe9eu); return;
}
__attribute__((noinline)) void fn_009abe9e(X86 *RECOMP_CTX c) {
    {   /* 009abe9e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009abe9f RET */
}
__attribute__((noinline)) void fn_009abea0(X86 *RECOMP_CTX c) {
    {   /* 009abea0 PUSH 0x3e800000 */
        uint32_t v_ = 0x3e800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009abea5 PUSH 0xa172a8 */
        uint32_t v_ = 0xa172a8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadde58u;  /* 009abeaa MOV ECX,0xadde58 */
    {   /* 009abeaf CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9abeb4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9abeafu; recomp_jump(c, 0x9abeb4u); return;
}
__attribute__((noinline)) void fn_009abeb4(X86 *RECOMP_CTX c) {
    {   /* 009abeb4 PUSH 0x9e3e70 */
        uint32_t v_ = 0x9e3e70u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009abeb9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9abebeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9abeb9u; recomp_jump(c, 0x9abebeu); return;
}
__attribute__((noinline)) void fn_009abebe(X86 *RECOMP_CTX c) {
    {   /* 009abebe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009abebf RET */
}
__attribute__((noinline)) void fn_009abec0(X86 *RECOMP_CTX c) {
    {   /* 009abec0 PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009abec2 PUSH 0xa172c4 */
        uint32_t v_ = 0xa172c4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xaddd30u;  /* 009abec7 MOV ECX,0xaddd30 */
    {   /* 009abecc CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x9abed1u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x9abeccu; recomp_jump(c, 0x9abed1u); return;
}
__attribute__((noinline)) void fn_009abed1(X86 *RECOMP_CTX c) {
    {   /* 009abed1 PUSH 0x9e3e80 */
        uint32_t v_ = 0x9e3e80u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009abed6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9abedbu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9abed6u; recomp_jump(c, 0x9abedbu); return;
}
__attribute__((noinline)) void fn_009abedb(X86 *RECOMP_CTX c) {
    {   /* 009abedb POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009abedc RET */
}
__attribute__((noinline)) void fn_009abee0(X86 *RECOMP_CTX c) {
    {   /* 009abee0 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009abee2 PUSH 0xa172dc */
        uint32_t v_ = 0xa172dcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadded0u;  /* 009abee7 MOV ECX,0xadded0 */
    {   /* 009abeec CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x9abef1u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x9abeecu; recomp_jump(c, 0x9abef1u); return;
}
__attribute__((noinline)) void fn_009abef1(X86 *RECOMP_CTX c) {
    {   /* 009abef1 PUSH 0x9e3e90 */
        uint32_t v_ = 0x9e3e90u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009abef6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9abefbu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9abef6u; recomp_jump(c, 0x9abefbu); return;
}
__attribute__((noinline)) void fn_009abefb(X86 *RECOMP_CTX c) {
    {   /* 009abefb POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009abefc RET */
}
__attribute__((noinline)) void fn_009abf00(X86 *RECOMP_CTX c) {
    {   /* 009abf00 PUSH 0x3f000000 */
        uint32_t v_ = 0x3f000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009abf05 PUSH 0xa172f8 */
        uint32_t v_ = 0xa172f8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade0c0u;  /* 009abf0a MOV ECX,0xade0c0 */
    {   /* 009abf0f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9abf14u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9abf0fu; recomp_jump(c, 0x9abf14u); return;
}
__attribute__((noinline)) void fn_009abf14(X86 *RECOMP_CTX c) {
    {   /* 009abf14 PUSH 0x9e3ea0 */
        uint32_t v_ = 0x9e3ea0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009abf19 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9abf1eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9abf19u; recomp_jump(c, 0x9abf1eu); return;
}
__attribute__((noinline)) void fn_009abf1e(X86 *RECOMP_CTX c) {
    {   /* 009abf1e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009abf1f RET */
}
__attribute__((noinline)) void fn_009abf20(X86 *RECOMP_CTX c) {
    {   /* 009abf20 PUSH 0x3fc00000 */
        uint32_t v_ = 0x3fc00000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009abf25 PUSH 0xa17310 */
        uint32_t v_ = 0xa17310u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xaddbb0u;  /* 009abf2a MOV ECX,0xaddbb0 */
    {   /* 009abf2f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9abf34u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9abf2fu; recomp_jump(c, 0x9abf34u); return;
}
__attribute__((noinline)) void fn_009abf34(X86 *RECOMP_CTX c) {
    {   /* 009abf34 PUSH 0x9e3eb0 */
        uint32_t v_ = 0x9e3eb0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009abf39 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9abf3eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9abf39u; recomp_jump(c, 0x9abf3eu); return;
}
__attribute__((noinline)) void fn_009abf3e(X86 *RECOMP_CTX c) {
    {   /* 009abf3e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009abf3f RET */
}
__attribute__((noinline)) void fn_009abf40(X86 *RECOMP_CTX c) {
    {   /* 009abf40 PUSH 0x3f000000 */
        uint32_t v_ = 0x3f000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009abf45 PUSH 0xa1731c */
        uint32_t v_ = 0xa1731cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xaddaf0u;  /* 009abf4a MOV ECX,0xaddaf0 */
    {   /* 009abf4f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9abf54u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9abf4fu; recomp_jump(c, 0x9abf54u); return;
}
__attribute__((noinline)) void fn_009abf54(X86 *RECOMP_CTX c) {
    {   /* 009abf54 PUSH 0x9e3ec0 */
        uint32_t v_ = 0x9e3ec0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009abf59 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9abf5eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9abf59u; recomp_jump(c, 0x9abf5eu); return;
}
__attribute__((noinline)) void fn_009abf5e(X86 *RECOMP_CTX c) {
    {   /* 009abf5e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009abf5f RET */
}
__attribute__((noinline)) void fn_009abf60(X86 *RECOMP_CTX c) {
    {   /* 009abf60 PUSH 0x3f400000 */
        uint32_t v_ = 0x3f400000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009abf65 PUSH 0xa1732c */
        uint32_t v_ = 0xa1732cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xaddd50u;  /* 009abf6a MOV ECX,0xaddd50 */
    {   /* 009abf6f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9abf74u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9abf6fu; recomp_jump(c, 0x9abf74u); return;
}
__attribute__((noinline)) void fn_009abf74(X86 *RECOMP_CTX c) {
    {   /* 009abf74 PUSH 0x9e3ed0 */
        uint32_t v_ = 0x9e3ed0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009abf79 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9abf7eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9abf79u; recomp_jump(c, 0x9abf7eu); return;
}
__attribute__((noinline)) void fn_009abf7e(X86 *RECOMP_CTX c) {
    {   /* 009abf7e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009abf7f RET */
}
__attribute__((noinline)) void fn_009abf80(X86 *RECOMP_CTX c) {
    {   /* 009abf80 PUSH 0x3e99999a */
        uint32_t v_ = 0x3e99999au;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009abf85 PUSH 0xa17340 */
        uint32_t v_ = 0xa17340u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadddb0u;  /* 009abf8a MOV ECX,0xadddb0 */
    {   /* 009abf8f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9abf94u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9abf8fu; recomp_jump(c, 0x9abf94u); return;
}
__attribute__((noinline)) void fn_009abf94(X86 *RECOMP_CTX c) {
    {   /* 009abf94 PUSH 0x9e3ee0 */
        uint32_t v_ = 0x9e3ee0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009abf99 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9abf9eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9abf99u; recomp_jump(c, 0x9abf9eu); return;
}
__attribute__((noinline)) void fn_009abf9e(X86 *RECOMP_CTX c) {
    {   /* 009abf9e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009abf9f RET */
}
__attribute__((noinline)) void fn_009abfa0(X86 *RECOMP_CTX c) {
    {   /* 009abfa0 PUSH 0x3f400000 */
        uint32_t v_ = 0x3f400000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009abfa5 PUSH 0xa17354 */
        uint32_t v_ = 0xa17354u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade158u;  /* 009abfaa MOV ECX,0xade158 */
    {   /* 009abfaf CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9abfb4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9abfafu; recomp_jump(c, 0x9abfb4u); return;
}
__attribute__((noinline)) void fn_009abfb4(X86 *RECOMP_CTX c) {
    {   /* 009abfb4 PUSH 0x9e3ef0 */
        uint32_t v_ = 0x9e3ef0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009abfb9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9abfbeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9abfb9u; recomp_jump(c, 0x9abfbeu); return;
}
__attribute__((noinline)) void fn_009abfbe(X86 *RECOMP_CTX c) {
    {   /* 009abfbe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009abfbf RET */
}
__attribute__((noinline)) void fn_009abfc0(X86 *RECOMP_CTX c) {
    {   /* 009abfc0 PUSH 0x3e99999a */
        uint32_t v_ = 0x3e99999au;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009abfc5 PUSH 0xa1736c */
        uint32_t v_ = 0xa1736cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd928u;  /* 009abfca MOV ECX,0xadd928 */
    {   /* 009abfcf CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9abfd4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9abfcfu; recomp_jump(c, 0x9abfd4u); return;
}
__attribute__((noinline)) void fn_009abfd4(X86 *RECOMP_CTX c) {
    {   /* 009abfd4 PUSH 0x9e3f00 */
        uint32_t v_ = 0x9e3f00u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009abfd9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9abfdeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9abfd9u; recomp_jump(c, 0x9abfdeu); return;
}
__attribute__((noinline)) void fn_009abfde(X86 *RECOMP_CTX c) {
    {   /* 009abfde POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009abfdf RET */
}
__attribute__((noinline)) void fn_009abfe0(X86 *RECOMP_CTX c) {
    {   /* 009abfe0 PUSH 0x3f000000 */
        uint32_t v_ = 0x3f000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009abfe5 PUSH 0xa17380 */
        uint32_t v_ = 0xa17380u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadda98u;  /* 009abfea MOV ECX,0xadda98 */
    {   /* 009abfef CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9abff4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9abfefu; recomp_jump(c, 0x9abff4u); return;
}
__attribute__((noinline)) void fn_009abff4(X86 *RECOMP_CTX c) {
    {   /* 009abff4 PUSH 0x9e3f10 */
        uint32_t v_ = 0x9e3f10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009abff9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9abffeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9abff9u; recomp_jump(c, 0x9abffeu); return;
}
__attribute__((noinline)) void fn_009abffe(X86 *RECOMP_CTX c) {
    {   /* 009abffe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009abfff RET */
}
__attribute__((noinline)) void fn_009ac000(X86 *RECOMP_CTX c) {
    {   /* 009ac000 PUSH 0x3e99999a */
        uint32_t v_ = 0x3e99999au;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ac005 PUSH 0xa17398 */
        uint32_t v_ = 0xa17398u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade078u;  /* 009ac00a MOV ECX,0xade078 */
    {   /* 009ac00f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ac014u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9ac00fu; recomp_jump(c, 0x9ac014u); return;
}
__attribute__((noinline)) void fn_009ac014(X86 *RECOMP_CTX c) {
    {   /* 009ac014 PUSH 0x9e3f20 */
        uint32_t v_ = 0x9e3f20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ac019 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ac01eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ac019u; recomp_jump(c, 0x9ac01eu); return;
}
__attribute__((noinline)) void fn_009ac01e(X86 *RECOMP_CTX c) {
    {   /* 009ac01e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ac01f RET */
}
__attribute__((noinline)) void fn_009ac020(X86 *RECOMP_CTX c) {
    {   /* 009ac020 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ac025 PUSH 0xa173b0 */
        uint32_t v_ = 0xa173b0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xaddfd0u;  /* 009ac02a MOV ECX,0xaddfd0 */
    {   /* 009ac02f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ac034u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9ac02fu; recomp_jump(c, 0x9ac034u); return;
}
__attribute__((noinline)) void fn_009ac034(X86 *RECOMP_CTX c) {
    {   /* 009ac034 PUSH 0x9e3f30 */
        uint32_t v_ = 0x9e3f30u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ac039 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ac03eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ac039u; recomp_jump(c, 0x9ac03eu); return;
}
__attribute__((noinline)) void fn_009ac03e(X86 *RECOMP_CTX c) {
    {   /* 009ac03e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ac03f RET */
}
__attribute__((noinline)) void fn_009ac040(X86 *RECOMP_CTX c) {
    {   /* 009ac040 PUSH 0x3e99999a */
        uint32_t v_ = 0x3e99999au;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ac045 PUSH 0xa173cc */
        uint32_t v_ = 0xa173ccu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xaddbb8u;  /* 009ac04a MOV ECX,0xaddbb8 */
    {   /* 009ac04f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ac054u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9ac04fu; recomp_jump(c, 0x9ac054u); return;
}
__attribute__((noinline)) void fn_009ac054(X86 *RECOMP_CTX c) {
    {   /* 009ac054 PUSH 0x9e3f40 */
        uint32_t v_ = 0x9e3f40u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ac059 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ac05eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ac059u; recomp_jump(c, 0x9ac05eu); return;
}
__attribute__((noinline)) void fn_009ac05e(X86 *RECOMP_CTX c) {
    {   /* 009ac05e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ac05f RET */
}
__attribute__((noinline)) void fn_009ac060(X86 *RECOMP_CTX c) {
    {   /* 009ac060 PUSH 0x3f000000 */
        uint32_t v_ = 0x3f000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ac065 PUSH 0xa173dc */
        uint32_t v_ = 0xa173dcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadddd8u;  /* 009ac06a MOV ECX,0xadddd8 */
    {   /* 009ac06f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ac074u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9ac06fu; recomp_jump(c, 0x9ac074u); return;
}
__attribute__((noinline)) void fn_009ac074(X86 *RECOMP_CTX c) {
    {   /* 009ac074 PUSH 0x9e3f50 */
        uint32_t v_ = 0x9e3f50u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ac079 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ac07eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ac079u; recomp_jump(c, 0x9ac07eu); return;
}
__attribute__((noinline)) void fn_009ac07e(X86 *RECOMP_CTX c) {
    {   /* 009ac07e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ac07f RET */
}
__attribute__((noinline)) void fn_009ac080(X86 *RECOMP_CTX c) {
    {   /* 009ac080 PUSH 0x237a8 */
        uint32_t v_ = 0x237a8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ac085 PUSH 0xa173f0 */
        uint32_t v_ = 0xa173f0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xaddea8u;  /* 009ac08a MOV ECX,0xaddea8 */
    {   /* 009ac08f CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ac094u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x9ac08fu; recomp_jump(c, 0x9ac094u); return;
}
__attribute__((noinline)) void fn_009ac094(X86 *RECOMP_CTX c) {
    {   /* 009ac094 PUSH 0x9e3f60 */
        uint32_t v_ = 0x9e3f60u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ac099 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ac09eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ac099u; recomp_jump(c, 0x9ac09eu); return;
}
__attribute__((noinline)) void fn_009ac09e(X86 *RECOMP_CTX c) {
    {   /* 009ac09e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ac09f RET */
}
__attribute__((noinline)) void fn_009ac0a0(X86 *RECOMP_CTX c) {
    {   /* 009ac0a0 PUSH 0x23792 */
        uint32_t v_ = 0x23792u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ac0a5 PUSH 0xa17400 */
        uint32_t v_ = 0xa17400u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade1f0u;  /* 009ac0aa MOV ECX,0xade1f0 */
    {   /* 009ac0af CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ac0b4u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x9ac0afu; recomp_jump(c, 0x9ac0b4u); return;
}
__attribute__((noinline)) void fn_009ac0b4(X86 *RECOMP_CTX c) {
    {   /* 009ac0b4 PUSH 0x9e3f70 */
        uint32_t v_ = 0x9e3f70u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ac0b9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ac0beu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ac0b9u; recomp_jump(c, 0x9ac0beu); return;
}
__attribute__((noinline)) void fn_009ac0be(X86 *RECOMP_CTX c) {
    {   /* 009ac0be POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ac0bf RET */
}
__attribute__((noinline)) void fn_009ac0c0(X86 *RECOMP_CTX c) {
    {   /* 009ac0c0 PUSH 0x23793 */
        uint32_t v_ = 0x23793u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ac0c5 PUSH 0xa1740c */
        uint32_t v_ = 0xa1740cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadde78u;  /* 009ac0ca MOV ECX,0xadde78 */
    {   /* 009ac0cf CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ac0d4u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x9ac0cfu; recomp_jump(c, 0x9ac0d4u); return;
}
__attribute__((noinline)) void fn_009ac0d4(X86 *RECOMP_CTX c) {
    {   /* 009ac0d4 PUSH 0x9e3f80 */
        uint32_t v_ = 0x9e3f80u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ac0d9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ac0deu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ac0d9u; recomp_jump(c, 0x9ac0deu); return;
}
__attribute__((noinline)) void fn_009ac0de(X86 *RECOMP_CTX c) {
    {   /* 009ac0de POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ac0df RET */
}
__attribute__((noinline)) void fn_009ac0e0(X86 *RECOMP_CTX c) {
    {   /* 009ac0e0 PUSH 0x832 */
        uint32_t v_ = 0x832u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ac0e5 PUSH 0xa1741c */
        uint32_t v_ = 0xa1741cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd960u;  /* 009ac0ea MOV ECX,0xadd960 */
    {   /* 009ac0ef CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ac0f4u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x9ac0efu; recomp_jump(c, 0x9ac0f4u); return;
}
__attribute__((noinline)) void fn_009ac0f4(X86 *RECOMP_CTX c) {
    {   /* 009ac0f4 PUSH 0x9e3f90 */
        uint32_t v_ = 0x9e3f90u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ac0f9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ac0feu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ac0f9u; recomp_jump(c, 0x9ac0feu); return;
}
__attribute__((noinline)) void fn_009ac0fe(X86 *RECOMP_CTX c) {
    {   /* 009ac0fe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ac0ff RET */
}
__attribute__((noinline)) void fn_009ac100(X86 *RECOMP_CTX c) {
    {   /* 009ac100 PUSH 0x836 */
        uint32_t v_ = 0x836u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ac105 PUSH 0xa1742c */
        uint32_t v_ = 0xa1742cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xaddbc8u;  /* 009ac10a MOV ECX,0xaddbc8 */
    {   /* 009ac10f CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ac114u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x9ac10fu; recomp_jump(c, 0x9ac114u); return;
}
__attribute__((noinline)) void fn_009ac114(X86 *RECOMP_CTX c) {
    {   /* 009ac114 PUSH 0x9e3fa0 */
        uint32_t v_ = 0x9e3fa0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ac119 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ac11eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ac119u; recomp_jump(c, 0x9ac11eu); return;
}
__attribute__((noinline)) void fn_009ac11e(X86 *RECOMP_CTX c) {
    {   /* 009ac11e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ac11f RET */
}
__attribute__((noinline)) void fn_009ac120(X86 *RECOMP_CTX c) {
    {   /* 009ac120 PUSH 0x910 */
        uint32_t v_ = 0x910u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ac125 PUSH 0xa1743c */
        uint32_t v_ = 0xa1743cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xaddff8u;  /* 009ac12a MOV ECX,0xaddff8 */
    {   /* 009ac12f CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ac134u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x9ac12fu; recomp_jump(c, 0x9ac134u); return;
}
__attribute__((noinline)) void fn_009ac134(X86 *RECOMP_CTX c) {
    {   /* 009ac134 PUSH 0x9e3fb0 */
        uint32_t v_ = 0x9e3fb0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ac139 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ac13eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ac139u; recomp_jump(c, 0x9ac13eu); return;
}
__attribute__((noinline)) void fn_009ac13e(X86 *RECOMP_CTX c) {
    {   /* 009ac13e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ac13f RET */
}
__attribute__((noinline)) void fn_009ac140(X86 *RECOMP_CTX c) {
    {   /* 009ac140 PUSH 0x105d6 */
        uint32_t v_ = 0x105d6u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ac145 PUSH 0xa1744c */
        uint32_t v_ = 0xa1744cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xaddcc8u;  /* 009ac14a MOV ECX,0xaddcc8 */
    {   /* 009ac14f CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ac154u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x9ac14fu; recomp_jump(c, 0x9ac154u); return;
}
__attribute__((noinline)) void fn_009ac154(X86 *RECOMP_CTX c) {
    {   /* 009ac154 PUSH 0x9e3fc0 */
        uint32_t v_ = 0x9e3fc0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ac159 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ac15eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ac159u; recomp_jump(c, 0x9ac15eu); return;
}
__attribute__((noinline)) void fn_009ac15e(X86 *RECOMP_CTX c) {
    {   /* 009ac15e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ac15f RET */
}
__attribute__((noinline)) void fn_009ac160(X86 *RECOMP_CTX c) {
    {   /* 009ac160 PUSH 0x1c824 */
        uint32_t v_ = 0x1c824u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ac165 PUSH 0xa17458 */
        uint32_t v_ = 0xa17458u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd988u;  /* 009ac16a MOV ECX,0xadd988 */
    {   /* 009ac16f CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ac174u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x9ac16fu; recomp_jump(c, 0x9ac174u); return;
}
__attribute__((noinline)) void fn_009ac174(X86 *RECOMP_CTX c) {
    {   /* 009ac174 PUSH 0x9e3fd0 */
        uint32_t v_ = 0x9e3fd0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ac179 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ac17eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ac179u; recomp_jump(c, 0x9ac17eu); return;
}
__attribute__((noinline)) void fn_009ac17e(X86 *RECOMP_CTX c) {
    {   /* 009ac17e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ac17f RET */
}
__attribute__((noinline)) void fn_009ac180(X86 *RECOMP_CTX c) {
    {   /* 009ac180 PUSH 0x22843 */
        uint32_t v_ = 0x22843u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ac185 PUSH 0xa17464 */
        uint32_t v_ = 0xa17464u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xaddd80u;  /* 009ac18a MOV ECX,0xaddd80 */
    {   /* 009ac18f CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ac194u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x9ac18fu; recomp_jump(c, 0x9ac194u); return;
}
__attribute__((noinline)) void fn_009ac194(X86 *RECOMP_CTX c) {
    {   /* 009ac194 PUSH 0x9e3fe0 */
        uint32_t v_ = 0x9e3fe0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ac199 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ac19eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ac199u; recomp_jump(c, 0x9ac19eu); return;
}
__attribute__((noinline)) void fn_009ac19e(X86 *RECOMP_CTX c) {
    {   /* 009ac19e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ac19f RET */
}
__attribute__((noinline)) void fn_009ac1a0(X86 *RECOMP_CTX c) {
    {   /* 009ac1a0 PUSH 0x23785 */
        uint32_t v_ = 0x23785u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ac1a5 PUSH 0xa17478 */
        uint32_t v_ = 0xa17478u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadda68u;  /* 009ac1aa MOV ECX,0xadda68 */
    {   /* 009ac1af CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ac1b4u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x9ac1afu; recomp_jump(c, 0x9ac1b4u); return;
}
__attribute__((noinline)) void fn_009ac1b4(X86 *RECOMP_CTX c) {
    {   /* 009ac1b4 PUSH 0x9e3ff0 */
        uint32_t v_ = 0x9e3ff0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ac1b9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ac1beu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ac1b9u; recomp_jump(c, 0x9ac1beu); return;
}
__attribute__((noinline)) void fn_009ac1be(X86 *RECOMP_CTX c) {
    {   /* 009ac1be POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ac1bf RET */
}
__attribute__((noinline)) void fn_009ac1c0(X86 *RECOMP_CTX c) {
    {   /* 009ac1c0 PUSH 0x23787 */
        uint32_t v_ = 0x23787u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ac1c5 PUSH 0xa17488 */
        uint32_t v_ = 0xa17488u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd950u;  /* 009ac1ca MOV ECX,0xadd950 */
    {   /* 009ac1cf CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ac1d4u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x9ac1cfu; recomp_jump(c, 0x9ac1d4u); return;
}
__attribute__((noinline)) void fn_009ac1d4(X86 *RECOMP_CTX c) {
    {   /* 009ac1d4 PUSH 0x9e4000 */
        uint32_t v_ = 0x9e4000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ac1d9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ac1deu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ac1d9u; recomp_jump(c, 0x9ac1deu); return;
}
__attribute__((noinline)) void fn_009ac1de(X86 *RECOMP_CTX c) {
    {   /* 009ac1de POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ac1df RET */
}
__attribute__((noinline)) void fn_009ac1e0(X86 *RECOMP_CTX c) {
    {   /* 009ac1e0 PUSH 0x23788 */
        uint32_t v_ = 0x23788u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ac1e5 PUSH 0xa17498 */
        uint32_t v_ = 0xa17498u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xaddde8u;  /* 009ac1ea MOV ECX,0xaddde8 */
    {   /* 009ac1ef CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ac1f4u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x9ac1efu; recomp_jump(c, 0x9ac1f4u); return;
}
__attribute__((noinline)) void fn_009ac1f4(X86 *RECOMP_CTX c) {
    {   /* 009ac1f4 PUSH 0x9e4010 */
        uint32_t v_ = 0x9e4010u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ac1f9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ac1feu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ac1f9u; recomp_jump(c, 0x9ac1feu); return;
}
__attribute__((noinline)) void fn_009ac1fe(X86 *RECOMP_CTX c) {
    {   /* 009ac1fe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ac1ff RET */
}
__attribute__((noinline)) void fn_009ac200(X86 *RECOMP_CTX c) {
    {   /* 009ac200 PUSH 0x23789 */
        uint32_t v_ = 0x23789u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ac205 PUSH 0xa174a8 */
        uint32_t v_ = 0xa174a8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xaddac0u;  /* 009ac20a MOV ECX,0xaddac0 */
    {   /* 009ac20f CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ac214u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x9ac20fu; recomp_jump(c, 0x9ac214u); return;
}
__attribute__((noinline)) void fn_009ac214(X86 *RECOMP_CTX c) {
    {   /* 009ac214 PUSH 0x9e4020 */
        uint32_t v_ = 0x9e4020u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ac219 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ac21eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ac219u; recomp_jump(c, 0x9ac21eu); return;
}
__attribute__((noinline)) void fn_009ac21e(X86 *RECOMP_CTX c) {
    {   /* 009ac21e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ac21f RET */
}
__attribute__((noinline)) void fn_009ac220(X86 *RECOMP_CTX c) {
    {   /* 009ac220 PUSH 0x2378a */
        uint32_t v_ = 0x2378au;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ac225 PUSH 0xa174b8 */
        uint32_t v_ = 0xa174b8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd980u;  /* 009ac22a MOV ECX,0xadd980 */
    {   /* 009ac22f CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ac234u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x9ac22fu; recomp_jump(c, 0x9ac234u); return;
}
__attribute__((noinline)) void fn_009ac234(X86 *RECOMP_CTX c) {
    {   /* 009ac234 PUSH 0x9e4030 */
        uint32_t v_ = 0x9e4030u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ac239 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ac23eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ac239u; recomp_jump(c, 0x9ac23eu); return;
}
__attribute__((noinline)) void fn_009ac23e(X86 *RECOMP_CTX c) {
    {   /* 009ac23e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ac23f RET */
}
__attribute__((noinline)) void fn_009ac240(X86 *RECOMP_CTX c) {
    {   /* 009ac240 PUSH 0x2378b */
        uint32_t v_ = 0x2378bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ac245 PUSH 0xa174c4 */
        uint32_t v_ = 0xa174c4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade0f0u;  /* 009ac24a MOV ECX,0xade0f0 */
    {   /* 009ac24f CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ac254u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x9ac24fu; recomp_jump(c, 0x9ac254u); return;
}
__attribute__((noinline)) void fn_009ac254(X86 *RECOMP_CTX c) {
    {   /* 009ac254 PUSH 0x9e4040 */
        uint32_t v_ = 0x9e4040u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ac259 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ac25eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ac259u; recomp_jump(c, 0x9ac25eu); return;
}
__attribute__((noinline)) void fn_009ac25e(X86 *RECOMP_CTX c) {
    {   /* 009ac25e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ac25f RET */
}
__attribute__((noinline)) void fn_009ac260(X86 *RECOMP_CTX c) {
    {   /* 009ac260 PUSH 0x2378c */
        uint32_t v_ = 0x2378cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ac265 PUSH 0xa174d4 */
        uint32_t v_ = 0xa174d4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xaddb90u;  /* 009ac26a MOV ECX,0xaddb90 */
    {   /* 009ac26f CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ac274u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x9ac26fu; recomp_jump(c, 0x9ac274u); return;
}
__attribute__((noinline)) void fn_009ac274(X86 *RECOMP_CTX c) {
    {   /* 009ac274 PUSH 0x9e4050 */
        uint32_t v_ = 0x9e4050u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ac279 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ac27eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ac279u; recomp_jump(c, 0x9ac27eu); return;
}
__attribute__((noinline)) void fn_009ac27e(X86 *RECOMP_CTX c) {
    {   /* 009ac27e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ac27f RET */
}
__attribute__((noinline)) void fn_009ac280(X86 *RECOMP_CTX c) {
    {   /* 009ac280 PUSH 0x2378f */
        uint32_t v_ = 0x2378fu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ac285 PUSH 0xa174e0 */
        uint32_t v_ = 0xa174e0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadda18u;  /* 009ac28a MOV ECX,0xadda18 */
    {   /* 009ac28f CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ac294u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x9ac28fu; recomp_jump(c, 0x9ac294u); return;
}
__attribute__((noinline)) void fn_009ac294(X86 *RECOMP_CTX c) {
    {   /* 009ac294 PUSH 0x9e4060 */
        uint32_t v_ = 0x9e4060u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ac299 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ac29eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ac299u; recomp_jump(c, 0x9ac29eu); return;
}
__attribute__((noinline)) void fn_009ac29e(X86 *RECOMP_CTX c) {
    {   /* 009ac29e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ac29f RET */
}
__attribute__((noinline)) void fn_009ac2a0(X86 *RECOMP_CTX c) {
    {   /* 009ac2a0 PUSH 0x237a9 */
        uint32_t v_ = 0x237a9u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ac2a5 PUSH 0xa174ec */
        uint32_t v_ = 0xa174ecu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadddf8u;  /* 009ac2aa MOV ECX,0xadddf8 */
    {   /* 009ac2af CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ac2b4u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x9ac2afu; recomp_jump(c, 0x9ac2b4u); return;
}
__attribute__((noinline)) void fn_009ac2b4(X86 *RECOMP_CTX c) {
    {   /* 009ac2b4 PUSH 0x9e4070 */
        uint32_t v_ = 0x9e4070u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ac2b9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ac2beu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ac2b9u; recomp_jump(c, 0x9ac2beu); return;
}
__attribute__((noinline)) void fn_009ac2be(X86 *RECOMP_CTX c) {
    {   /* 009ac2be POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ac2bf RET */
}
__attribute__((noinline)) void fn_009ac2c0(X86 *RECOMP_CTX c) {
    {   /* 009ac2c0 PUSH 0x237ac */
        uint32_t v_ = 0x237acu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ac2c5 PUSH 0xa174f8 */
        uint32_t v_ = 0xa174f8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade090u;  /* 009ac2ca MOV ECX,0xade090 */
    {   /* 009ac2cf CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ac2d4u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x9ac2cfu; recomp_jump(c, 0x9ac2d4u); return;
}
__attribute__((noinline)) void fn_009ac2d4(X86 *RECOMP_CTX c) {
    {   /* 009ac2d4 PUSH 0x9e4080 */
        uint32_t v_ = 0x9e4080u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ac2d9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ac2deu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ac2d9u; recomp_jump(c, 0x9ac2deu); return;
}
__attribute__((noinline)) void fn_009ac2de(X86 *RECOMP_CTX c) {
    {   /* 009ac2de POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ac2df RET */
}
__attribute__((noinline)) void fn_009ac2e0(X86 *RECOMP_CTX c) {
    {   /* 009ac2e0 PUSH 0x23997 */
        uint32_t v_ = 0x23997u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ac2e5 PUSH 0xa17508 */
        uint32_t v_ = 0xa17508u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadde80u;  /* 009ac2ea MOV ECX,0xadde80 */
    {   /* 009ac2ef CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ac2f4u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x9ac2efu; recomp_jump(c, 0x9ac2f4u); return;
}
__attribute__((noinline)) void fn_009ac2f4(X86 *RECOMP_CTX c) {
    {   /* 009ac2f4 PUSH 0x9e4090 */
        uint32_t v_ = 0x9e4090u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ac2f9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ac2feu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ac2f9u; recomp_jump(c, 0x9ac2feu); return;
}
__attribute__((noinline)) void fn_009ac2fe(X86 *RECOMP_CTX c) {
    {   /* 009ac2fe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ac2ff RET */
}
__attribute__((noinline)) void fn_009ac300(X86 *RECOMP_CTX c) {
    {   /* 009ac300 PUSH 0x23998 */
        uint32_t v_ = 0x23998u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ac305 PUSH 0xa1751c */
        uint32_t v_ = 0xa1751cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xaddf98u;  /* 009ac30a MOV ECX,0xaddf98 */
    {   /* 009ac30f CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ac314u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x9ac30fu; recomp_jump(c, 0x9ac314u); return;
}
__attribute__((noinline)) void fn_009ac314(X86 *RECOMP_CTX c) {
    {   /* 009ac314 PUSH 0x9e40a0 */
        uint32_t v_ = 0x9e40a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ac319 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ac31eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ac319u; recomp_jump(c, 0x9ac31eu); return;
}
__attribute__((noinline)) void fn_009ac31e(X86 *RECOMP_CTX c) {
    {   /* 009ac31e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ac31f RET */
}
__attribute__((noinline)) void fn_009ac320(X86 *RECOMP_CTX c) {
    {   /* 009ac320 PUSH 0x23c07 */
        uint32_t v_ = 0x23c07u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ac325 PUSH 0xa17530 */
        uint32_t v_ = 0xa17530u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade138u;  /* 009ac32a MOV ECX,0xade138 */
    {   /* 009ac32f CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ac334u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x9ac32fu; recomp_jump(c, 0x9ac334u); return;
}
__attribute__((noinline)) void fn_009ac334(X86 *RECOMP_CTX c) {
    {   /* 009ac334 PUSH 0x9e40b0 */
        uint32_t v_ = 0x9e40b0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ac339 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ac33eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ac339u; recomp_jump(c, 0x9ac33eu); return;
}
__attribute__((noinline)) void fn_009ac33e(X86 *RECOMP_CTX c) {
    {   /* 009ac33e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ac33f RET */
}
__attribute__((noinline)) void fn_009ac340(X86 *RECOMP_CTX c) {
    {   /* 009ac340 PUSH 0x23c08 */
        uint32_t v_ = 0x23c08u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ac345 PUSH 0xa17544 */
        uint32_t v_ = 0xa17544u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadde30u;  /* 009ac34a MOV ECX,0xadde30 */
    {   /* 009ac34f CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ac354u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x9ac34fu; recomp_jump(c, 0x9ac354u); return;
}
__attribute__((noinline)) void fn_009ac354(X86 *RECOMP_CTX c) {
    {   /* 009ac354 PUSH 0x9e40c0 */
        uint32_t v_ = 0x9e40c0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ac359 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ac35eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ac359u; recomp_jump(c, 0x9ac35eu); return;
}
__attribute__((noinline)) void fn_009ac35e(X86 *RECOMP_CTX c) {
    {   /* 009ac35e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ac35f RET */
}
__attribute__((noinline)) void fn_009ac360(X86 *RECOMP_CTX c) {
    {   /* 009ac360 PUSH 0x230e6 */
        uint32_t v_ = 0x230e6u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ac365 PUSH 0xa17558 */
        uint32_t v_ = 0xa17558u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade188u;  /* 009ac36a MOV ECX,0xade188 */
    {   /* 009ac36f CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ac374u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x9ac36fu; recomp_jump(c, 0x9ac374u); return;
}
__attribute__((noinline)) void fn_009ac374(X86 *RECOMP_CTX c) {
    {   /* 009ac374 PUSH 0x9e40d0 */
        uint32_t v_ = 0x9e40d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ac379 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ac37eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ac379u; recomp_jump(c, 0x9ac37eu); return;
}
__attribute__((noinline)) void fn_009ac37e(X86 *RECOMP_CTX c) {
    {   /* 009ac37e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ac37f RET */
}
__attribute__((noinline)) void fn_009ac380(X86 *RECOMP_CTX c) {
    {   /* 009ac380 PUSH 0x41200000 */
        uint32_t v_ = 0x41200000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ac385 PUSH 0xa17570 */
        uint32_t v_ = 0xa17570u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xaddbd8u;  /* 009ac38a MOV ECX,0xaddbd8 */
    {   /* 009ac38f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ac394u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9ac38fu; recomp_jump(c, 0x9ac394u); return;
}
__attribute__((noinline)) void fn_009ac394(X86 *RECOMP_CTX c) {
    {   /* 009ac394 PUSH 0x9e40e0 */
        uint32_t v_ = 0x9e40e0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ac399 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ac39eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ac399u; recomp_jump(c, 0x9ac39eu); return;
}
__attribute__((noinline)) void fn_009ac39e(X86 *RECOMP_CTX c) {
    {   /* 009ac39e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ac39f RET */
}
__attribute__((noinline)) void fn_009ac3a0(X86 *RECOMP_CTX c) {
    {   /* 009ac3a0 PUSH 0x3e99999a */
        uint32_t v_ = 0x3e99999au;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ac3a5 PUSH 0xa17584 */
        uint32_t v_ = 0xa17584u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadda40u;  /* 009ac3aa MOV ECX,0xadda40 */
    {   /* 009ac3af CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ac3b4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9ac3afu; recomp_jump(c, 0x9ac3b4u); return;
}
__attribute__((noinline)) void fn_009ac3b4(X86 *RECOMP_CTX c) {
    {   /* 009ac3b4 PUSH 0x9e40f0 */
        uint32_t v_ = 0x9e40f0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ac3b9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ac3beu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ac3b9u; recomp_jump(c, 0x9ac3beu); return;
}
__attribute__((noinline)) void fn_009ac3be(X86 *RECOMP_CTX c) {
    {   /* 009ac3be POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ac3bf RET */
}
__attribute__((noinline)) void fn_009ac3c0(X86 *RECOMP_CTX c) {
    {   /* 009ac3c0 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ac3c2 PUSH 0xa175a4 */
        uint32_t v_ = 0xa175a4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xaddee8u;  /* 009ac3c7 MOV ECX,0xaddee8 */
    {   /* 009ac3cc CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ac3d1u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x9ac3ccu; recomp_jump(c, 0x9ac3d1u); return;
}
__attribute__((noinline)) void fn_009ac3d1(X86 *RECOMP_CTX c) {
    {   /* 009ac3d1 PUSH 0x9e4100 */
        uint32_t v_ = 0x9e4100u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ac3d6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ac3dbu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ac3d6u; recomp_jump(c, 0x9ac3dbu); return;
}
__attribute__((noinline)) void fn_009ac3db(X86 *RECOMP_CTX c) {
    {   /* 009ac3db POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ac3dc RET */
}
__attribute__((noinline)) void fn_009ac3e0(X86 *RECOMP_CTX c) {
    {   /* 009ac3e0 PUSH 0x42b40000 */
        uint32_t v_ = 0x42b40000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ac3e5 PUSH 0xa175cc */
        uint32_t v_ = 0xa175ccu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xaddfd8u;  /* 009ac3ea MOV ECX,0xaddfd8 */
    {   /* 009ac3ef CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ac3f4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9ac3efu; recomp_jump(c, 0x9ac3f4u); return;
}
__attribute__((noinline)) void fn_009ac3f4(X86 *RECOMP_CTX c) {
    {   /* 009ac3f4 PUSH 0x9e4110 */
        uint32_t v_ = 0x9e4110u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ac3f9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ac3feu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ac3f9u; recomp_jump(c, 0x9ac3feu); return;
}
__attribute__((noinline)) void fn_009ac3fe(X86 *RECOMP_CTX c) {
    {   /* 009ac3fe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ac3ff RET */
}
__attribute__((noinline)) void fn_009ac400(X86 *RECOMP_CTX c) {
    {   /* 009ac400 PUSH 0x42c80000 */
        uint32_t v_ = 0x42c80000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ac405 PUSH 0xa175dc */
        uint32_t v_ = 0xa175dcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xaddb80u;  /* 009ac40a MOV ECX,0xaddb80 */
    {   /* 009ac40f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ac414u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9ac40fu; recomp_jump(c, 0x9ac414u); return;
}
__attribute__((noinline)) void fn_009ac414(X86 *RECOMP_CTX c) {
    {   /* 009ac414 PUSH 0x9e4120 */
        uint32_t v_ = 0x9e4120u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ac419 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ac41eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ac419u; recomp_jump(c, 0x9ac41eu); return;
}
__attribute__((noinline)) void fn_009ac41e(X86 *RECOMP_CTX c) {
    {   /* 009ac41e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ac41f RET */
}
__attribute__((noinline)) void fn_009ac420(X86 *RECOMP_CTX c) {
    {   /* 009ac420 PUSH 0x96 */
        uint32_t v_ = 0x96u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ac425 PUSH 0xa175f0 */
        uint32_t v_ = 0xa175f0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade038u;  /* 009ac42a MOV ECX,0xade038 */
    {   /* 009ac42f CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ac434u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x9ac42fu; recomp_jump(c, 0x9ac434u); return;
}
__attribute__((noinline)) void fn_009ac434(X86 *RECOMP_CTX c) {
    {   /* 009ac434 PUSH 0x9e4130 */
        uint32_t v_ = 0x9e4130u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ac439 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ac43eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ac439u; recomp_jump(c, 0x9ac43eu); return;
}
__attribute__((noinline)) void fn_009ac43e(X86 *RECOMP_CTX c) {
    {   /* 009ac43e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ac43f RET */
}
__attribute__((noinline)) void fn_009ac440(X86 *RECOMP_CTX c) {
    {   /* 009ac440 PUSH 0x43160000 */
        uint32_t v_ = 0x43160000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ac445 PUSH 0xa17604 */
        uint32_t v_ = 0xa17604u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade148u;  /* 009ac44a MOV ECX,0xade148 */
    {   /* 009ac44f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ac454u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9ac44fu; recomp_jump(c, 0x9ac454u); return;
}
__attribute__((noinline)) void fn_009ac454(X86 *RECOMP_CTX c) {
    {   /* 009ac454 PUSH 0x9e4140 */
        uint32_t v_ = 0x9e4140u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ac459 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ac45eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ac459u; recomp_jump(c, 0x9ac45eu); return;
}
__attribute__((noinline)) void fn_009ac45e(X86 *RECOMP_CTX c) {
    {   /* 009ac45e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ac45f RET */
}
__attribute__((noinline)) void fn_009ac460(X86 *RECOMP_CTX c) {
    {   /* 009ac460 PUSH 0x41200000 */
        uint32_t v_ = 0x41200000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ac465 PUSH 0xa1761c */
        uint32_t v_ = 0xa1761cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xaddd70u;  /* 009ac46a MOV ECX,0xaddd70 */
    {   /* 009ac46f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ac474u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9ac46fu; recomp_jump(c, 0x9ac474u); return;
}
__attribute__((noinline)) void fn_009ac474(X86 *RECOMP_CTX c) {
    {   /* 009ac474 PUSH 0x9e4150 */
        uint32_t v_ = 0x9e4150u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ac479 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ac47eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ac479u; recomp_jump(c, 0x9ac47eu); return;
}
__attribute__((noinline)) void fn_009ac47e(X86 *RECOMP_CTX c) {
    {   /* 009ac47e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ac47f RET */
}
__attribute__((noinline)) void fn_009ac480(X86 *RECOMP_CTX c) {
    {   /* 009ac480 PUSH 0xf */
        uint32_t v_ = 0xfu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ac482 PUSH 0xa17634 */
        uint32_t v_ = 0xa17634u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadde60u;  /* 009ac487 MOV ECX,0xadde60 */
    {   /* 009ac48c CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ac491u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x9ac48cu; recomp_jump(c, 0x9ac491u); return;
}
__attribute__((noinline)) void fn_009ac491(X86 *RECOMP_CTX c) {
    {   /* 009ac491 PUSH 0x9e4160 */
        uint32_t v_ = 0x9e4160u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ac496 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ac49bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ac496u; recomp_jump(c, 0x9ac49bu); return;
}
__attribute__((noinline)) void fn_009ac49b(X86 *RECOMP_CTX c) {
    {   /* 009ac49b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ac49c RET */
}
__attribute__((noinline)) void fn_009ac4a0(X86 *RECOMP_CTX c) {
    {   /* 009ac4a0 PUSH 0x14 */
        uint32_t v_ = 0x14u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ac4a2 PUSH 0xa1764c */
        uint32_t v_ = 0xa1764cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xaddd58u;  /* 009ac4a7 MOV ECX,0xaddd58 */
    {   /* 009ac4ac CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ac4b1u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x9ac4acu; recomp_jump(c, 0x9ac4b1u); return;
}
__attribute__((noinline)) void fn_009ac4b1(X86 *RECOMP_CTX c) {
    {   /* 009ac4b1 PUSH 0x9e4170 */
        uint32_t v_ = 0x9e4170u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ac4b6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ac4bbu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ac4b6u; recomp_jump(c, 0x9ac4bbu); return;
}
__attribute__((noinline)) void fn_009ac4bb(X86 *RECOMP_CTX c) {
    {   /* 009ac4bb POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ac4bc RET */
}
__attribute__((noinline)) void fn_009ac4c0(X86 *RECOMP_CTX c) {
    {   /* 009ac4c0 PUSH 0x40200000 */
        uint32_t v_ = 0x40200000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ac4c5 PUSH 0xa17670 */
        uint32_t v_ = 0xa17670u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade258u;  /* 009ac4ca MOV ECX,0xade258 */
    {   /* 009ac4cf CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ac4d4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9ac4cfu; recomp_jump(c, 0x9ac4d4u); return;
}
__attribute__((noinline)) void fn_009ac4d4(X86 *RECOMP_CTX c) {
    {   /* 009ac4d4 PUSH 0x9e4180 */
        uint32_t v_ = 0x9e4180u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ac4d9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ac4deu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ac4d9u; recomp_jump(c, 0x9ac4deu); return;
}
__attribute__((noinline)) void fn_009ac4de(X86 *RECOMP_CTX c) {
    {   /* 009ac4de POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ac4df RET */
}
__attribute__((noinline)) void fn_009ac4e0(X86 *RECOMP_CTX c) {
    {   /* 009ac4e0 PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ac4e2 PUSH 0xa17690 */
        uint32_t v_ = 0xa17690u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xaddd10u;  /* 009ac4e7 MOV ECX,0xaddd10 */
    {   /* 009ac4ec CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ac4f1u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x9ac4ecu; recomp_jump(c, 0x9ac4f1u); return;
}
__attribute__((noinline)) void fn_009ac4f1(X86 *RECOMP_CTX c) {
    {   /* 009ac4f1 PUSH 0x9e4190 */
        uint32_t v_ = 0x9e4190u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ac4f6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ac4fbu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ac4f6u; recomp_jump(c, 0x9ac4fbu); return;
}
__attribute__((noinline)) void fn_009ac4fb(X86 *RECOMP_CTX c) {
    {   /* 009ac4fb POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ac4fc RET */
}
__attribute__((noinline)) void fn_009ac500(X86 *RECOMP_CTX c) {
    {   /* 009ac500 PUSH 0x14 */
        uint32_t v_ = 0x14u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ac502 PUSH 0xa176b0 */
        uint32_t v_ = 0xa176b0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xaddcd8u;  /* 009ac507 MOV ECX,0xaddcd8 */
    {   /* 009ac50c CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ac511u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x9ac50cu; recomp_jump(c, 0x9ac511u); return;
}
__attribute__((noinline)) void fn_009ac511(X86 *RECOMP_CTX c) {
    {   /* 009ac511 PUSH 0x9e41a0 */
        uint32_t v_ = 0x9e41a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ac516 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ac51bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ac516u; recomp_jump(c, 0x9ac51bu); return;
}
__attribute__((noinline)) void fn_009ac51b(X86 *RECOMP_CTX c) {
    {   /* 009ac51b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ac51c RET */
}
__attribute__((noinline)) void fn_009ac520(X86 *RECOMP_CTX c) {
    {   /* 009ac520 PUSH 0x3fe66666 */
        uint32_t v_ = 0x3fe66666u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ac525 PUSH 0xa176d8 */
        uint32_t v_ = 0xa176d8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadda90u;  /* 009ac52a MOV ECX,0xadda90 */
    {   /* 009ac52f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ac534u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9ac52fu; recomp_jump(c, 0x9ac534u); return;
}
__attribute__((noinline)) void fn_009ac534(X86 *RECOMP_CTX c) {
    {   /* 009ac534 PUSH 0x9e41b0 */
        uint32_t v_ = 0x9e41b0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ac539 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ac53eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ac539u; recomp_jump(c, 0x9ac53eu); return;
}
__attribute__((noinline)) void fn_009ac53e(X86 *RECOMP_CTX c) {
    {   /* 009ac53e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ac53f RET */
}
__attribute__((noinline)) void fn_009ac540(X86 *RECOMP_CTX c) {
    {   /* 009ac540 PUSH 0x447a0000 */
        uint32_t v_ = 0x447a0000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ac545 PUSH 0xa176ec */
        uint32_t v_ = 0xa176ecu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade190u;  /* 009ac54a MOV ECX,0xade190 */
    {   /* 009ac54f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ac554u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9ac54fu; recomp_jump(c, 0x9ac554u); return;
}
__attribute__((noinline)) void fn_009ac554(X86 *RECOMP_CTX c) {
    {   /* 009ac554 PUSH 0x9e41c0 */
        uint32_t v_ = 0x9e41c0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ac559 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ac55eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ac559u; recomp_jump(c, 0x9ac55eu); return;
}
__attribute__((noinline)) void fn_009ac55e(X86 *RECOMP_CTX c) {
    {   /* 009ac55e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ac55f RET */
}
__attribute__((noinline)) void fn_009ac560(X86 *RECOMP_CTX c) {
    {   /* 009ac560 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ac562 PUSH 0xa17704 */
        uint32_t v_ = 0xa17704u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade050u;  /* 009ac567 MOV ECX,0xade050 */
    {   /* 009ac56c CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ac571u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x9ac56cu; recomp_jump(c, 0x9ac571u); return;
}
__attribute__((noinline)) void fn_009ac571(X86 *RECOMP_CTX c) {
    {   /* 009ac571 PUSH 0x9e41d0 */
        uint32_t v_ = 0x9e41d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ac576 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ac57bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ac576u; recomp_jump(c, 0x9ac57bu); return;
}
__attribute__((noinline)) void fn_009ac57b(X86 *RECOMP_CTX c) {
    {   /* 009ac57b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ac57c RET */
}
__attribute__((noinline)) void fn_009ac580(X86 *RECOMP_CTX c) {
    {   /* 009ac580 PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ac582 PUSH 0xa1771c */
        uint32_t v_ = 0xa1771cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadde18u;  /* 009ac587 MOV ECX,0xadde18 */
    {   /* 009ac58c CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ac591u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x9ac58cu; recomp_jump(c, 0x9ac591u); return;
}
__attribute__((noinline)) void fn_009ac591(X86 *RECOMP_CTX c) {
    {   /* 009ac591 PUSH 0x9e41e0 */
        uint32_t v_ = 0x9e41e0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ac596 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ac59bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ac596u; recomp_jump(c, 0x9ac59bu); return;
}
__attribute__((noinline)) void fn_009ac59b(X86 *RECOMP_CTX c) {
    {   /* 009ac59b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ac59c RET */
}
__attribute__((noinline)) void fn_009ac5a0(X86 *RECOMP_CTX c) {
    {   /* 009ac5a0 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ac5a5 PUSH 0xa17734 */
        uint32_t v_ = 0xa17734u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xaddff0u;  /* 009ac5aa MOV ECX,0xaddff0 */
    {   /* 009ac5af CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ac5b4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9ac5afu; recomp_jump(c, 0x9ac5b4u); return;
}
__attribute__((noinline)) void fn_009ac5b4(X86 *RECOMP_CTX c) {
    {   /* 009ac5b4 PUSH 0x9e41f0 */
        uint32_t v_ = 0x9e41f0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ac5b9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ac5beu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ac5b9u; recomp_jump(c, 0x9ac5beu); return;
}
__attribute__((noinline)) void fn_009ac5be(X86 *RECOMP_CTX c) {
    {   /* 009ac5be POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ac5bf RET */
}
__attribute__((noinline)) void fn_009ac5c0(X86 *RECOMP_CTX c) {
    {   /* 009ac5c0 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ac5c5 PUSH 0xa17744 */
        uint32_t v_ = 0xa17744u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadd900u;  /* 009ac5ca MOV ECX,0xadd900 */
    {   /* 009ac5cf CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ac5d4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9ac5cfu; recomp_jump(c, 0x9ac5d4u); return;
}
__attribute__((noinline)) void fn_009ac5d4(X86 *RECOMP_CTX c) {
    {   /* 009ac5d4 PUSH 0x9e4200 */
        uint32_t v_ = 0x9e4200u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ac5d9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ac5deu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ac5d9u; recomp_jump(c, 0x9ac5deu); return;
}
__attribute__((noinline)) void fn_009ac5de(X86 *RECOMP_CTX c) {
    {   /* 009ac5de POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ac5df RET */
}
__attribute__((noinline)) void fn_009ac5e0(X86 *RECOMP_CTX c) {
    {   /* 009ac5e0 PUSH 0x459c4000 */
        uint32_t v_ = 0x459c4000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ac5e5 PUSH 0xa17754 */
        uint32_t v_ = 0xa17754u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade048u;  /* 009ac5ea MOV ECX,0xade048 */
    {   /* 009ac5ef CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ac5f4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9ac5efu; recomp_jump(c, 0x9ac5f4u); return;
}
__attribute__((noinline)) void fn_009ac5f4(X86 *RECOMP_CTX c) {
    {   /* 009ac5f4 PUSH 0x9e4210 */
        uint32_t v_ = 0x9e4210u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ac5f9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ac5feu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ac5f9u; recomp_jump(c, 0x9ac5feu); return;
}
__attribute__((noinline)) void fn_009ac5fe(X86 *RECOMP_CTX c) {
    {   /* 009ac5fe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ac5ff RET */
}
__attribute__((noinline)) void fn_009ac600(X86 *RECOMP_CTX c) {
    {   /* 009ac600 PUSH 0x3dcccccd */
        uint32_t v_ = 0x3dcccccdu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ac605 PUSH 0xa17770 */
        uint32_t v_ = 0xa17770u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xaddb70u;  /* 009ac60a MOV ECX,0xaddb70 */
    {   /* 009ac60f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ac614u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9ac60fu; recomp_jump(c, 0x9ac614u); return;
}
__attribute__((noinline)) void fn_009ac614(X86 *RECOMP_CTX c) {
    {   /* 009ac614 PUSH 0x9e4220 */
        uint32_t v_ = 0x9e4220u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ac619 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ac61eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ac619u; recomp_jump(c, 0x9ac61eu); return;
}
__attribute__((noinline)) void fn_009ac61e(X86 *RECOMP_CTX c) {
    {   /* 009ac61e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ac61f RET */
}
__attribute__((noinline)) void fn_009ac620(X86 *RECOMP_CTX c) {
    {   /* 009ac620 PUSH 0x40a00000 */
        uint32_t v_ = 0x40a00000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ac625 PUSH 0xa1778c */
        uint32_t v_ = 0xa1778cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xaddcb8u;  /* 009ac62a MOV ECX,0xaddcb8 */
    {   /* 009ac62f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ac634u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9ac62fu; recomp_jump(c, 0x9ac634u); return;
}
__attribute__((noinline)) void fn_009ac634(X86 *RECOMP_CTX c) {
    {   /* 009ac634 PUSH 0x9e4230 */
        uint32_t v_ = 0x9e4230u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ac639 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ac63eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ac639u; recomp_jump(c, 0x9ac63eu); return;
}
__attribute__((noinline)) void fn_009ac63e(X86 *RECOMP_CTX c) {
    {   /* 009ac63e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ac63f RET */
}
__attribute__((noinline)) void fn_009ac640(X86 *RECOMP_CTX c) {
    {   /* 009ac640 PUSH 0x41b00000 */
        uint32_t v_ = 0x41b00000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ac645 PUSH 0xa177a8 */
        uint32_t v_ = 0xa177a8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade338u;  /* 009ac64a MOV ECX,0xade338 */
    {   /* 009ac64f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ac654u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9ac64fu; recomp_jump(c, 0x9ac654u); return;
}
__attribute__((noinline)) void fn_009ac654(X86 *RECOMP_CTX c) {
    {   /* 009ac654 PUSH 0x9e4240 */
        uint32_t v_ = 0x9e4240u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ac659 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ac65eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ac659u; recomp_jump(c, 0x9ac65eu); return;
}
__attribute__((noinline)) void fn_009ac65e(X86 *RECOMP_CTX c) {
    {   /* 009ac65e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ac65f RET */
}
__attribute__((noinline)) void fn_009ac660(X86 *RECOMP_CTX c) {
    {   /* 009ac660 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ac662 PUSH 0xa177bc */
        uint32_t v_ = 0xa177bcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade6a8u;  /* 009ac667 MOV ECX,0xade6a8 */
    {   /* 009ac66c CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ac671u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9ac66cu; recomp_jump(c, 0x9ac671u); return;
}
__attribute__((noinline)) void fn_009ac671(X86 *RECOMP_CTX c) {
    {   /* 009ac671 PUSH 0x9e4250 */
        uint32_t v_ = 0x9e4250u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ac676 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ac67bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ac676u; recomp_jump(c, 0x9ac67bu); return;
}
__attribute__((noinline)) void fn_009ac67b(X86 *RECOMP_CTX c) {
    {   /* 009ac67b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ac67c RET */
}
__attribute__((noinline)) void fn_009ac680(X86 *RECOMP_CTX c) {
    {   /* 009ac680 PUSH 0x3e800000 */
        uint32_t v_ = 0x3e800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ac685 PUSH 0xa177d4 */
        uint32_t v_ = 0xa177d4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade518u;  /* 009ac68a MOV ECX,0xade518 */
    {   /* 009ac68f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ac694u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9ac68fu; recomp_jump(c, 0x9ac694u); return;
}
__attribute__((noinline)) void fn_009ac694(X86 *RECOMP_CTX c) {
    {   /* 009ac694 PUSH 0x9e4260 */
        uint32_t v_ = 0x9e4260u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ac699 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ac69eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ac699u; recomp_jump(c, 0x9ac69eu); return;
}
__attribute__((noinline)) void fn_009ac69e(X86 *RECOMP_CTX c) {
    {   /* 009ac69e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ac69f RET */
}
__attribute__((noinline)) void fn_009ac6a0(X86 *RECOMP_CTX c) {
    {   /* 009ac6a0 PUSH 0x3e19999a */
        uint32_t v_ = 0x3e19999au;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ac6a5 PUSH 0xa177ec */
        uint32_t v_ = 0xa177ecu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade3b8u;  /* 009ac6aa MOV ECX,0xade3b8 */
    {   /* 009ac6af CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ac6b4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9ac6afu; recomp_jump(c, 0x9ac6b4u); return;
}
__attribute__((noinline)) void fn_009ac6b4(X86 *RECOMP_CTX c) {
    {   /* 009ac6b4 PUSH 0x9e4270 */
        uint32_t v_ = 0x9e4270u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ac6b9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ac6beu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ac6b9u; recomp_jump(c, 0x9ac6beu); return;
}
__attribute__((noinline)) void fn_009ac6be(X86 *RECOMP_CTX c) {
    {   /* 009ac6be POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ac6bf RET */
}
__attribute__((noinline)) void fn_009ac6c0(X86 *RECOMP_CTX c) {
    {   /* 009ac6c0 PUSH 0x3dcccccd */
        uint32_t v_ = 0x3dcccccdu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ac6c5 PUSH 0xa17804 */
        uint32_t v_ = 0xa17804u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade560u;  /* 009ac6ca MOV ECX,0xade560 */
    {   /* 009ac6cf CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ac6d4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9ac6cfu; recomp_jump(c, 0x9ac6d4u); return;
}
__attribute__((noinline)) void fn_009ac6d4(X86 *RECOMP_CTX c) {
    {   /* 009ac6d4 PUSH 0x9e4280 */
        uint32_t v_ = 0x9e4280u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ac6d9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ac6deu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ac6d9u; recomp_jump(c, 0x9ac6deu); return;
}
__attribute__((noinline)) void fn_009ac6de(X86 *RECOMP_CTX c) {
    {   /* 009ac6de POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ac6df RET */
}
__attribute__((noinline)) void fn_009ac6e0(X86 *RECOMP_CTX c) {
    {   /* 009ac6e0 PUSH 0x3fc00000 */
        uint32_t v_ = 0x3fc00000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ac6e5 PUSH 0xa17820 */
        uint32_t v_ = 0xa17820u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade500u;  /* 009ac6ea MOV ECX,0xade500 */
    {   /* 009ac6ef CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ac6f4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9ac6efu; recomp_jump(c, 0x9ac6f4u); return;
}
__attribute__((noinline)) void fn_009ac6f4(X86 *RECOMP_CTX c) {
    {   /* 009ac6f4 PUSH 0x9e4290 */
        uint32_t v_ = 0x9e4290u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ac6f9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ac6feu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ac6f9u; recomp_jump(c, 0x9ac6feu); return;
}
__attribute__((noinline)) void fn_009ac6fe(X86 *RECOMP_CTX c) {
    {   /* 009ac6fe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ac6ff RET */
}
__attribute__((noinline)) void fn_009ac700(X86 *RECOMP_CTX c) {
    {   /* 009ac700 PUSH 0x3dcccccd */
        uint32_t v_ = 0x3dcccccdu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ac705 PUSH 0xa1783c */
        uint32_t v_ = 0xa1783cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade5e0u;  /* 009ac70a MOV ECX,0xade5e0 */
    {   /* 009ac70f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ac714u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9ac70fu; recomp_jump(c, 0x9ac714u); return;
}
__attribute__((noinline)) void fn_009ac714(X86 *RECOMP_CTX c) {
    {   /* 009ac714 PUSH 0x9e42a0 */
        uint32_t v_ = 0x9e42a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ac719 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ac71eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ac719u; recomp_jump(c, 0x9ac71eu); return;
}
__attribute__((noinline)) void fn_009ac71e(X86 *RECOMP_CTX c) {
    {   /* 009ac71e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ac71f RET */
}
__attribute__((noinline)) void fn_009ac720(X86 *RECOMP_CTX c) {
    {   /* 009ac720 PUSH 0x3f99999a */
        uint32_t v_ = 0x3f99999au;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ac725 PUSH 0xa17858 */
        uint32_t v_ = 0xa17858u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade3a8u;  /* 009ac72a MOV ECX,0xade3a8 */
    {   /* 009ac72f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ac734u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9ac72fu; recomp_jump(c, 0x9ac734u); return;
}
__attribute__((noinline)) void fn_009ac734(X86 *RECOMP_CTX c) {
    {   /* 009ac734 PUSH 0x9e42b0 */
        uint32_t v_ = 0x9e42b0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ac739 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ac73eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ac739u; recomp_jump(c, 0x9ac73eu); return;
}
__attribute__((noinline)) void fn_009ac73e(X86 *RECOMP_CTX c) {
    {   /* 009ac73e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ac73f RET */
}
__attribute__((noinline)) void fn_009ac740(X86 *RECOMP_CTX c) {
    {   /* 009ac740 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ac742 PUSH 0xa17874 */
        uint32_t v_ = 0xa17874u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade5c0u;  /* 009ac747 MOV ECX,0xade5c0 */
    {   /* 009ac74c CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ac751u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9ac74cu; recomp_jump(c, 0x9ac751u); return;
}
__attribute__((noinline)) void fn_009ac751(X86 *RECOMP_CTX c) {
    {   /* 009ac751 PUSH 0x9e42c0 */
        uint32_t v_ = 0x9e42c0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ac756 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ac75bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ac756u; recomp_jump(c, 0x9ac75bu); return;
}
__attribute__((noinline)) void fn_009ac75b(X86 *RECOMP_CTX c) {
    {   /* 009ac75b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ac75c RET */
}
__attribute__((noinline)) void fn_009ac760(X86 *RECOMP_CTX c) {
    {   /* 009ac760 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ac765 PUSH 0xa17890 */
        uint32_t v_ = 0xa17890u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade668u;  /* 009ac76a MOV ECX,0xade668 */
    {   /* 009ac76f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ac774u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9ac76fu; recomp_jump(c, 0x9ac774u); return;
}
__attribute__((noinline)) void fn_009ac774(X86 *RECOMP_CTX c) {
    {   /* 009ac774 PUSH 0x9e42d0 */
        uint32_t v_ = 0x9e42d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ac779 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ac77eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ac779u; recomp_jump(c, 0x9ac77eu); return;
}
__attribute__((noinline)) void fn_009ac77e(X86 *RECOMP_CTX c) {
    {   /* 009ac77e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ac77f RET */
}
__attribute__((noinline)) void fn_009ac780(X86 *RECOMP_CTX c) {
    {   /* 009ac780 PUSH 0x41c80000 */
        uint32_t v_ = 0x41c80000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ac785 PUSH 0xa178ac */
        uint32_t v_ = 0xa178acu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade540u;  /* 009ac78a MOV ECX,0xade540 */
    {   /* 009ac78f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ac794u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9ac78fu; recomp_jump(c, 0x9ac794u); return;
}
__attribute__((noinline)) void fn_009ac794(X86 *RECOMP_CTX c) {
    {   /* 009ac794 PUSH 0x9e42e0 */
        uint32_t v_ = 0x9e42e0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ac799 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ac79eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ac799u; recomp_jump(c, 0x9ac79eu); return;
}
__attribute__((noinline)) void fn_009ac79e(X86 *RECOMP_CTX c) {
    {   /* 009ac79e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ac79f RET */
}
__attribute__((noinline)) void fn_009ac7a0(X86 *RECOMP_CTX c) {
    {   /* 009ac7a0 PUSH 0x42480000 */
        uint32_t v_ = 0x42480000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ac7a5 PUSH 0xa178cc */
        uint32_t v_ = 0xa178ccu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade700u;  /* 009ac7aa MOV ECX,0xade700 */
    {   /* 009ac7af CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ac7b4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9ac7afu; recomp_jump(c, 0x9ac7b4u); return;
}
__attribute__((noinline)) void fn_009ac7b4(X86 *RECOMP_CTX c) {
    {   /* 009ac7b4 PUSH 0x9e42f0 */
        uint32_t v_ = 0x9e42f0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ac7b9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ac7beu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ac7b9u; recomp_jump(c, 0x9ac7beu); return;
}
__attribute__((noinline)) void fn_009ac7be(X86 *RECOMP_CTX c) {
    {   /* 009ac7be POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ac7bf RET */
}
__attribute__((noinline)) void fn_009ac7c0(X86 *RECOMP_CTX c) {
    {   /* 009ac7c0 PUSH 0x42960000 */
        uint32_t v_ = 0x42960000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ac7c5 PUSH 0xa178ec */
        uint32_t v_ = 0xa178ecu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade728u;  /* 009ac7ca MOV ECX,0xade728 */
    {   /* 009ac7cf CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ac7d4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9ac7cfu; recomp_jump(c, 0x9ac7d4u); return;
}
__attribute__((noinline)) void fn_009ac7d4(X86 *RECOMP_CTX c) {
    {   /* 009ac7d4 PUSH 0x9e4300 */
        uint32_t v_ = 0x9e4300u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ac7d9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ac7deu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ac7d9u; recomp_jump(c, 0x9ac7deu); return;
}
__attribute__((noinline)) void fn_009ac7de(X86 *RECOMP_CTX c) {
    {   /* 009ac7de POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ac7df RET */
}
__attribute__((noinline)) void fn_009ac7e0(X86 *RECOMP_CTX c) {
    {   /* 009ac7e0 PUSH 0x42c80000 */
        uint32_t v_ = 0x42c80000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ac7e5 PUSH 0xa17908 */
        uint32_t v_ = 0xa17908u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade620u;  /* 009ac7ea MOV ECX,0xade620 */
    {   /* 009ac7ef CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ac7f4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9ac7efu; recomp_jump(c, 0x9ac7f4u); return;
}
__attribute__((noinline)) void fn_009ac7f4(X86 *RECOMP_CTX c) {
    {   /* 009ac7f4 PUSH 0x9e4310 */
        uint32_t v_ = 0x9e4310u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ac7f9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ac7feu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ac7f9u; recomp_jump(c, 0x9ac7feu); return;
}
__attribute__((noinline)) void fn_009ac7fe(X86 *RECOMP_CTX c) {
    {   /* 009ac7fe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ac7ff RET */
}
__attribute__((noinline)) void fn_009ac800(X86 *RECOMP_CTX c) {
    {   /* 009ac800 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ac802 PUSH 0xa17924 */
        uint32_t v_ = 0xa17924u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade610u;  /* 009ac807 MOV ECX,0xade610 */
    {   /* 009ac80c CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ac811u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9ac80cu; recomp_jump(c, 0x9ac811u); return;
}
__attribute__((noinline)) void fn_009ac811(X86 *RECOMP_CTX c) {
    {   /* 009ac811 PUSH 0x9e4320 */
        uint32_t v_ = 0x9e4320u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ac816 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ac81bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ac816u; recomp_jump(c, 0x9ac81bu); return;
}
__attribute__((noinline)) void fn_009ac81b(X86 *RECOMP_CTX c) {
    {   /* 009ac81b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ac81c RET */
}
__attribute__((noinline)) void fn_009ac820(X86 *RECOMP_CTX c) {
    {   /* 009ac820 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ac825 PUSH 0xa17940 */
        uint32_t v_ = 0xa17940u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade670u;  /* 009ac82a MOV ECX,0xade670 */
    {   /* 009ac82f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ac834u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9ac82fu; recomp_jump(c, 0x9ac834u); return;
}
__attribute__((noinline)) void fn_009ac834(X86 *RECOMP_CTX c) {
    {   /* 009ac834 PUSH 0x9e4330 */
        uint32_t v_ = 0x9e4330u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ac839 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ac83eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ac839u; recomp_jump(c, 0x9ac83eu); return;
}
__attribute__((noinline)) void fn_009ac83e(X86 *RECOMP_CTX c) {
    {   /* 009ac83e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ac83f RET */
}
__attribute__((noinline)) void fn_009ac840(X86 *RECOMP_CTX c) {
    {   /* 009ac840 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ac842 PUSH 0xa1795c */
        uint32_t v_ = 0xa1795cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade2a0u;  /* 009ac847 MOV ECX,0xade2a0 */
    {   /* 009ac84c CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ac851u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9ac84cu; recomp_jump(c, 0x9ac851u); return;
}
__attribute__((noinline)) void fn_009ac851(X86 *RECOMP_CTX c) {
    {   /* 009ac851 PUSH 0x9e4340 */
        uint32_t v_ = 0x9e4340u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ac856 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ac85bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ac856u; recomp_jump(c, 0x9ac85bu); return;
}
__attribute__((noinline)) void fn_009ac85b(X86 *RECOMP_CTX c) {
    {   /* 009ac85b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ac85c RET */
}
__attribute__((noinline)) void fn_009ac860(X86 *RECOMP_CTX c) {
    {   /* 009ac860 PUSH 0x3e800000 */
        uint32_t v_ = 0x3e800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ac865 PUSH 0xa17978 */
        uint32_t v_ = 0xa17978u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade698u;  /* 009ac86a MOV ECX,0xade698 */
    {   /* 009ac86f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ac874u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9ac86fu; recomp_jump(c, 0x9ac874u); return;
}
__attribute__((noinline)) void fn_009ac874(X86 *RECOMP_CTX c) {
    {   /* 009ac874 PUSH 0x9e4350 */
        uint32_t v_ = 0x9e4350u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ac879 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ac87eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ac879u; recomp_jump(c, 0x9ac87eu); return;
}
__attribute__((noinline)) void fn_009ac87e(X86 *RECOMP_CTX c) {
    {   /* 009ac87e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ac87f RET */
}
__attribute__((noinline)) void fn_009ac880(X86 *RECOMP_CTX c) {
    {   /* 009ac880 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ac882 PUSH 0xa17994 */
        uint32_t v_ = 0xa17994u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade6b8u;  /* 009ac887 MOV ECX,0xade6b8 */
    {   /* 009ac88c CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ac891u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9ac88cu; recomp_jump(c, 0x9ac891u); return;
}
__attribute__((noinline)) void fn_009ac891(X86 *RECOMP_CTX c) {
    {   /* 009ac891 PUSH 0x9e4360 */
        uint32_t v_ = 0x9e4360u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ac896 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ac89bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ac896u; recomp_jump(c, 0x9ac89bu); return;
}
__attribute__((noinline)) void fn_009ac89b(X86 *RECOMP_CTX c) {
    {   /* 009ac89b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ac89c RET */
}
__attribute__((noinline)) void fn_009ac8a0(X86 *RECOMP_CTX c) {
    {   /* 009ac8a0 PUSH 0xbb23d70a */
        uint32_t v_ = 0xbb23d70au;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ac8a5 PUSH 0xa179b0 */
        uint32_t v_ = 0xa179b0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade628u;  /* 009ac8aa MOV ECX,0xade628 */
    {   /* 009ac8af CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ac8b4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9ac8afu; recomp_jump(c, 0x9ac8b4u); return;
}
__attribute__((noinline)) void fn_009ac8b4(X86 *RECOMP_CTX c) {
    {   /* 009ac8b4 PUSH 0x9e4370 */
        uint32_t v_ = 0x9e4370u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ac8b9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ac8beu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ac8b9u; recomp_jump(c, 0x9ac8beu); return;
}
__attribute__((noinline)) void fn_009ac8be(X86 *RECOMP_CTX c) {
    {   /* 009ac8be POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ac8bf RET */
}
__attribute__((noinline)) void fn_009ac8c0(X86 *RECOMP_CTX c) {
    {   /* 009ac8c0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ac8c2 PUSH 0xa179cc */
        uint32_t v_ = 0xa179ccu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade448u;  /* 009ac8c7 MOV ECX,0xade448 */
    {   /* 009ac8cc CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ac8d1u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9ac8ccu; recomp_jump(c, 0x9ac8d1u); return;
}
__attribute__((noinline)) void fn_009ac8d1(X86 *RECOMP_CTX c) {
    {   /* 009ac8d1 PUSH 0x9e4380 */
        uint32_t v_ = 0x9e4380u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ac8d6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ac8dbu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ac8d6u; recomp_jump(c, 0x9ac8dbu); return;
}
__attribute__((noinline)) void fn_009ac8db(X86 *RECOMP_CTX c) {
    {   /* 009ac8db POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ac8dc RET */
}
__attribute__((noinline)) void fn_009ac8e0(X86 *RECOMP_CTX c) {
    {   /* 009ac8e0 PUSH 0x3ba3d70a */
        uint32_t v_ = 0x3ba3d70au;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ac8e5 PUSH 0xa179ec */
        uint32_t v_ = 0xa179ecu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade530u;  /* 009ac8ea MOV ECX,0xade530 */
    {   /* 009ac8ef CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ac8f4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9ac8efu; recomp_jump(c, 0x9ac8f4u); return;
}
__attribute__((noinline)) void fn_009ac8f4(X86 *RECOMP_CTX c) {
    {   /* 009ac8f4 PUSH 0x9e4390 */
        uint32_t v_ = 0x9e4390u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ac8f9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ac8feu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ac8f9u; recomp_jump(c, 0x9ac8feu); return;
}
__attribute__((noinline)) void fn_009ac8fe(X86 *RECOMP_CTX c) {
    {   /* 009ac8fe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ac8ff RET */
}
__attribute__((noinline)) void fn_009ac900(X86 *RECOMP_CTX c) {
    {   /* 009ac900 PUSH 0x43800000 */
        uint32_t v_ = 0x43800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ac905 PUSH 0xa17a0c */
        uint32_t v_ = 0xa17a0cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade5b8u;  /* 009ac90a MOV ECX,0xade5b8 */
    {   /* 009ac90f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ac914u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9ac90fu; recomp_jump(c, 0x9ac914u); return;
}
__attribute__((noinline)) void fn_009ac914(X86 *RECOMP_CTX c) {
    {   /* 009ac914 PUSH 0x9e43a0 */
        uint32_t v_ = 0x9e43a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ac919 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ac91eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ac919u; recomp_jump(c, 0x9ac91eu); return;
}
__attribute__((noinline)) void fn_009ac91e(X86 *RECOMP_CTX c) {
    {   /* 009ac91e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ac91f RET */
}
__attribute__((noinline)) void fn_009ac920(X86 *RECOMP_CTX c) {
    {   /* 009ac920 PUSH 0x40400000 */
        uint32_t v_ = 0x40400000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ac925 PUSH 0xa17a28 */
        uint32_t v_ = 0xa17a28u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade5d0u;  /* 009ac92a MOV ECX,0xade5d0 */
    {   /* 009ac92f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ac934u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9ac92fu; recomp_jump(c, 0x9ac934u); return;
}
__attribute__((noinline)) void fn_009ac934(X86 *RECOMP_CTX c) {
    {   /* 009ac934 PUSH 0x9e43b0 */
        uint32_t v_ = 0x9e43b0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ac939 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ac93eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ac939u; recomp_jump(c, 0x9ac93eu); return;
}
__attribute__((noinline)) void fn_009ac93e(X86 *RECOMP_CTX c) {
    {   /* 009ac93e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ac93f RET */
}
__attribute__((noinline)) void fn_009ac940(X86 *RECOMP_CTX c) {
    {   /* 009ac940 PUSH 0x43960000 */
        uint32_t v_ = 0x43960000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ac945 PUSH 0xa17a48 */
        uint32_t v_ = 0xa17a48u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade418u;  /* 009ac94a MOV ECX,0xade418 */
    {   /* 009ac94f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ac954u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9ac94fu; recomp_jump(c, 0x9ac954u); return;
}
__attribute__((noinline)) void fn_009ac954(X86 *RECOMP_CTX c) {
    {   /* 009ac954 PUSH 0x9e43c0 */
        uint32_t v_ = 0x9e43c0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ac959 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ac95eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ac959u; recomp_jump(c, 0x9ac95eu); return;
}
__attribute__((noinline)) void fn_009ac95e(X86 *RECOMP_CTX c) {
    {   /* 009ac95e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ac95f RET */
}
__attribute__((noinline)) void fn_009ac960(X86 *RECOMP_CTX c) {
    {   /* 009ac960 PUSH 0x3fc00000 */
        uint32_t v_ = 0x3fc00000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ac965 PUSH 0xa17a60 */
        uint32_t v_ = 0xa17a60u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade558u;  /* 009ac96a MOV ECX,0xade558 */
    {   /* 009ac96f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ac974u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9ac96fu; recomp_jump(c, 0x9ac974u); return;
}
__attribute__((noinline)) void fn_009ac974(X86 *RECOMP_CTX c) {
    {   /* 009ac974 PUSH 0x9e43d0 */
        uint32_t v_ = 0x9e43d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ac979 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ac97eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ac979u; recomp_jump(c, 0x9ac97eu); return;
}
__attribute__((noinline)) void fn_009ac97e(X86 *RECOMP_CTX c) {
    {   /* 009ac97e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ac97f RET */
}
__attribute__((noinline)) void fn_009ac980(X86 *RECOMP_CTX c) {
    {   /* 009ac980 PUSH 0x461c4000 */
        uint32_t v_ = 0x461c4000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ac985 PUSH 0xa17a74 */
        uint32_t v_ = 0xa17a74u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade478u;  /* 009ac98a MOV ECX,0xade478 */
    {   /* 009ac98f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ac994u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9ac98fu; recomp_jump(c, 0x9ac994u); return;
}
__attribute__((noinline)) void fn_009ac994(X86 *RECOMP_CTX c) {
    {   /* 009ac994 PUSH 0x9e43e0 */
        uint32_t v_ = 0x9e43e0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ac999 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ac99eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ac999u; recomp_jump(c, 0x9ac99eu); return;
}
__attribute__((noinline)) void fn_009ac99e(X86 *RECOMP_CTX c) {
    {   /* 009ac99e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ac99f RET */
}
__attribute__((noinline)) void fn_009ac9a0(X86 *RECOMP_CTX c) {
    {   /* 009ac9a0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ac9a2 PUSH 0xa17a90 */
        uint32_t v_ = 0xa17a90u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade3f8u;  /* 009ac9a7 MOV ECX,0xade3f8 */
    {   /* 009ac9ac CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ac9b1u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9ac9acu; recomp_jump(c, 0x9ac9b1u); return;
}
__attribute__((noinline)) void fn_009ac9b1(X86 *RECOMP_CTX c) {
    {   /* 009ac9b1 PUSH 0x9e43f0 */
        uint32_t v_ = 0x9e43f0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ac9b6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ac9bbu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ac9b6u; recomp_jump(c, 0x9ac9bbu); return;
}
__attribute__((noinline)) void fn_009ac9bb(X86 *RECOMP_CTX c) {
    {   /* 009ac9bb POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ac9bc RET */
}
__attribute__((noinline)) void fn_009ac9c0(X86 *RECOMP_CTX c) {
    {   /* 009ac9c0 PUSH 0x42c80000 */
        uint32_t v_ = 0x42c80000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ac9c5 PUSH 0xa17aa8 */
        uint32_t v_ = 0xa17aa8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade2e0u;  /* 009ac9ca MOV ECX,0xade2e0 */
    {   /* 009ac9cf CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ac9d4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9ac9cfu; recomp_jump(c, 0x9ac9d4u); return;
}
__attribute__((noinline)) void fn_009ac9d4(X86 *RECOMP_CTX c) {
    {   /* 009ac9d4 PUSH 0x9e4400 */
        uint32_t v_ = 0x9e4400u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ac9d9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ac9deu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ac9d9u; recomp_jump(c, 0x9ac9deu); return;
}
__attribute__((noinline)) void fn_009ac9de(X86 *RECOMP_CTX c) {
    {   /* 009ac9de POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ac9df RET */
}
__attribute__((noinline)) void fn_009ac9e0(X86 *RECOMP_CTX c) {
    {   /* 009ac9e0 PUSH 0x42c80000 */
        uint32_t v_ = 0x42c80000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ac9e5 PUSH 0xa17ac0 */
        uint32_t v_ = 0xa17ac0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade550u;  /* 009ac9ea MOV ECX,0xade550 */
    {   /* 009ac9ef CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ac9f4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9ac9efu; recomp_jump(c, 0x9ac9f4u); return;
}
__attribute__((noinline)) void fn_009ac9f4(X86 *RECOMP_CTX c) {
    {   /* 009ac9f4 PUSH 0x9e4410 */
        uint32_t v_ = 0x9e4410u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ac9f9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ac9feu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ac9f9u; recomp_jump(c, 0x9ac9feu); return;
}
__attribute__((noinline)) void fn_009ac9fe(X86 *RECOMP_CTX c) {
    {   /* 009ac9fe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ac9ff RET */
}
__attribute__((noinline)) void fn_009aca00(X86 *RECOMP_CTX c) {
    {   /* 009aca00 PUSH 0x3ecccccd */
        uint32_t v_ = 0x3ecccccdu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aca05 PUSH 0xa17adc */
        uint32_t v_ = 0xa17adcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade590u;  /* 009aca0a MOV ECX,0xade590 */
    {   /* 009aca0f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aca14u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9aca0fu; recomp_jump(c, 0x9aca14u); return;
}
__attribute__((noinline)) void fn_009aca14(X86 *RECOMP_CTX c) {
    {   /* 009aca14 PUSH 0x9e4420 */
        uint32_t v_ = 0x9e4420u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aca19 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aca1eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aca19u; recomp_jump(c, 0x9aca1eu); return;
}
__attribute__((noinline)) void fn_009aca1e(X86 *RECOMP_CTX c) {
    {   /* 009aca1e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aca1f RET */
}
__attribute__((noinline)) void fn_009aca20(X86 *RECOMP_CTX c) {
    {   /* 009aca20 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aca22 PUSH 0xa17af8 */
        uint32_t v_ = 0xa17af8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade3d0u;  /* 009aca27 MOV ECX,0xade3d0 */
    {   /* 009aca2c CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aca31u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9aca2cu; recomp_jump(c, 0x9aca31u); return;
}
__attribute__((noinline)) void fn_009aca31(X86 *RECOMP_CTX c) {
    {   /* 009aca31 PUSH 0x9e4430 */
        uint32_t v_ = 0x9e4430u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aca36 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aca3bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aca36u; recomp_jump(c, 0x9aca3bu); return;
}
__attribute__((noinline)) void fn_009aca3b(X86 *RECOMP_CTX c) {
    {   /* 009aca3b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aca3c RET */
}
__attribute__((noinline)) void fn_009aca40(X86 *RECOMP_CTX c) {
    {   /* 009aca40 PUSH 0x44160000 */
        uint32_t v_ = 0x44160000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aca45 PUSH 0xa17b14 */
        uint32_t v_ = 0xa17b14u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade358u;  /* 009aca4a MOV ECX,0xade358 */
    {   /* 009aca4f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aca54u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9aca4fu; recomp_jump(c, 0x9aca54u); return;
}
__attribute__((noinline)) void fn_009aca54(X86 *RECOMP_CTX c) {
    {   /* 009aca54 PUSH 0x9e4440 */
        uint32_t v_ = 0x9e4440u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aca59 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aca5eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aca59u; recomp_jump(c, 0x9aca5eu); return;
}
__attribute__((noinline)) void fn_009aca5e(X86 *RECOMP_CTX c) {
    {   /* 009aca5e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aca5f RET */
}
__attribute__((noinline)) void fn_009aca60(X86 *RECOMP_CTX c) {
    {   /* 009aca60 PUSH 0x3fa00000 */
        uint32_t v_ = 0x3fa00000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aca65 PUSH 0xa17b34 */
        uint32_t v_ = 0xa17b34u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade538u;  /* 009aca6a MOV ECX,0xade538 */
    {   /* 009aca6f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aca74u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9aca6fu; recomp_jump(c, 0x9aca74u); return;
}
__attribute__((noinline)) void fn_009aca74(X86 *RECOMP_CTX c) {
    {   /* 009aca74 PUSH 0x9e4450 */
        uint32_t v_ = 0x9e4450u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aca79 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aca7eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aca79u; recomp_jump(c, 0x9aca7eu); return;
}
__attribute__((noinline)) void fn_009aca7e(X86 *RECOMP_CTX c) {
    {   /* 009aca7e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aca7f RET */
}
__attribute__((noinline)) void fn_009aca80(X86 *RECOMP_CTX c) {
    {   /* 009aca80 PUSH 0x40d00000 */
        uint32_t v_ = 0x40d00000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aca85 PUSH 0xa17b54 */
        uint32_t v_ = 0xa17b54u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade320u;  /* 009aca8a MOV ECX,0xade320 */
    {   /* 009aca8f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aca94u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9aca8fu; recomp_jump(c, 0x9aca94u); return;
}
__attribute__((noinline)) void fn_009aca94(X86 *RECOMP_CTX c) {
    {   /* 009aca94 PUSH 0x9e4460 */
        uint32_t v_ = 0x9e4460u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aca99 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aca9eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aca99u; recomp_jump(c, 0x9aca9eu); return;
}
__attribute__((noinline)) void fn_009aca9e(X86 *RECOMP_CTX c) {
    {   /* 009aca9e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aca9f RET */
}
__attribute__((noinline)) void fn_009acaa0(X86 *RECOMP_CTX c) {
    {   /* 009acaa0 PUSH 0x3fe00000 */
        uint32_t v_ = 0x3fe00000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009acaa5 PUSH 0xa17b70 */
        uint32_t v_ = 0xa17b70u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade678u;  /* 009acaaa MOV ECX,0xade678 */
    {   /* 009acaaf CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9acab4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9acaafu; recomp_jump(c, 0x9acab4u); return;
}
__attribute__((noinline)) void fn_009acab4(X86 *RECOMP_CTX c) {
    {   /* 009acab4 PUSH 0x9e4470 */
        uint32_t v_ = 0x9e4470u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009acab9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9acabeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9acab9u; recomp_jump(c, 0x9acabeu); return;
}
__attribute__((noinline)) void fn_009acabe(X86 *RECOMP_CTX c) {
    {   /* 009acabe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009acabf RET */
}
__attribute__((noinline)) void fn_009acac0(X86 *RECOMP_CTX c) {
    {   /* 009acac0 PUSH 0x42c80000 */
        uint32_t v_ = 0x42c80000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009acac5 PUSH 0xa17b80 */
        uint32_t v_ = 0xa17b80u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade5f0u;  /* 009acaca MOV ECX,0xade5f0 */
    {   /* 009acacf CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9acad4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9acacfu; recomp_jump(c, 0x9acad4u); return;
}
__attribute__((noinline)) void fn_009acad4(X86 *RECOMP_CTX c) {
    {   /* 009acad4 PUSH 0x9e4480 */
        uint32_t v_ = 0x9e4480u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009acad9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9acadeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9acad9u; recomp_jump(c, 0x9acadeu); return;
}
__attribute__((noinline)) void fn_009acade(X86 *RECOMP_CTX c) {
    {   /* 009acade POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009acadf RET */
}
__attribute__((noinline)) void fn_009acae0(X86 *RECOMP_CTX c) {
    {   /* 009acae0 PUSH 0x40200000 */
        uint32_t v_ = 0x40200000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009acae5 PUSH 0xa17b94 */
        uint32_t v_ = 0xa17b94u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade2b0u;  /* 009acaea MOV ECX,0xade2b0 */
    {   /* 009acaef CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9acaf4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9acaefu; recomp_jump(c, 0x9acaf4u); return;
}
__attribute__((noinline)) void fn_009acaf4(X86 *RECOMP_CTX c) {
    {   /* 009acaf4 PUSH 0x9e4490 */
        uint32_t v_ = 0x9e4490u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009acaf9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9acafeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9acaf9u; recomp_jump(c, 0x9acafeu); return;
}
__attribute__((noinline)) void fn_009acafe(X86 *RECOMP_CTX c) {
    {   /* 009acafe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009acaff RET */
}
__attribute__((noinline)) void fn_009acb00(X86 *RECOMP_CTX c) {
    {   /* 009acb00 PUSH 0x447a0000 */
        uint32_t v_ = 0x447a0000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009acb05 PUSH 0xa17ba8 */
        uint32_t v_ = 0xa17ba8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade6c0u;  /* 009acb0a MOV ECX,0xade6c0 */
    {   /* 009acb0f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9acb14u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9acb0fu; recomp_jump(c, 0x9acb14u); return;
}
__attribute__((noinline)) void fn_009acb14(X86 *RECOMP_CTX c) {
    {   /* 009acb14 PUSH 0x9e44a0 */
        uint32_t v_ = 0x9e44a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009acb19 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9acb1eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9acb19u; recomp_jump(c, 0x9acb1eu); return;
}
__attribute__((noinline)) void fn_009acb1e(X86 *RECOMP_CTX c) {
    {   /* 009acb1e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009acb1f RET */
}
__attribute__((noinline)) void fn_009acb20(X86 *RECOMP_CTX c) {
    {   /* 009acb20 PUSH 0x443b8000 */
        uint32_t v_ = 0x443b8000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009acb25 PUSH 0xa17bc4 */
        uint32_t v_ = 0xa17bc4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade548u;  /* 009acb2a MOV ECX,0xade548 */
    {   /* 009acb2f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9acb34u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9acb2fu; recomp_jump(c, 0x9acb34u); return;
}
__attribute__((noinline)) void fn_009acb34(X86 *RECOMP_CTX c) {
    {   /* 009acb34 PUSH 0x9e44b0 */
        uint32_t v_ = 0x9e44b0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009acb39 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9acb3eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9acb39u; recomp_jump(c, 0x9acb3eu); return;
}
__attribute__((noinline)) void fn_009acb3e(X86 *RECOMP_CTX c) {
    {   /* 009acb3e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009acb3f RET */
}
__attribute__((noinline)) void fn_009acb40(X86 *RECOMP_CTX c) {
    {   /* 009acb40 PUSH 0x3f000000 */
        uint32_t v_ = 0x3f000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009acb45 PUSH 0xa17bdc */
        uint32_t v_ = 0xa17bdcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade2c0u;  /* 009acb4a MOV ECX,0xade2c0 */
    {   /* 009acb4f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9acb54u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9acb4fu; recomp_jump(c, 0x9acb54u); return;
}
__attribute__((noinline)) void fn_009acb54(X86 *RECOMP_CTX c) {
    {   /* 009acb54 PUSH 0x9e44c0 */
        uint32_t v_ = 0x9e44c0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009acb59 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9acb5eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9acb59u; recomp_jump(c, 0x9acb5eu); return;
}
__attribute__((noinline)) void fn_009acb5e(X86 *RECOMP_CTX c) {
    {   /* 009acb5e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009acb5f RET */
}
__attribute__((noinline)) void fn_009acb60(X86 *RECOMP_CTX c) {
    {   /* 009acb60 PUSH 0x3f400000 */
        uint32_t v_ = 0x3f400000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009acb65 PUSH 0xa17bf4 */
        uint32_t v_ = 0xa17bf4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade458u;  /* 009acb6a MOV ECX,0xade458 */
    {   /* 009acb6f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9acb74u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9acb6fu; recomp_jump(c, 0x9acb74u); return;
}
__attribute__((noinline)) void fn_009acb74(X86 *RECOMP_CTX c) {
    {   /* 009acb74 PUSH 0x9e44d0 */
        uint32_t v_ = 0x9e44d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009acb79 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9acb7eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9acb79u; recomp_jump(c, 0x9acb7eu); return;
}
__attribute__((noinline)) void fn_009acb7e(X86 *RECOMP_CTX c) {
    {   /* 009acb7e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009acb7f RET */
}
__attribute__((noinline)) void fn_009acb80(X86 *RECOMP_CTX c) {
    {   /* 009acb80 PUSH 0x40000000 */
        uint32_t v_ = 0x40000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009acb85 PUSH 0xa17c0c */
        uint32_t v_ = 0xa17c0cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade6f0u;  /* 009acb8a MOV ECX,0xade6f0 */
    {   /* 009acb8f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9acb94u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9acb8fu; recomp_jump(c, 0x9acb94u); return;
}
__attribute__((noinline)) void fn_009acb94(X86 *RECOMP_CTX c) {
    {   /* 009acb94 PUSH 0x9e44e0 */
        uint32_t v_ = 0x9e44e0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009acb99 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9acb9eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9acb99u; recomp_jump(c, 0x9acb9eu); return;
}
__attribute__((noinline)) void fn_009acb9e(X86 *RECOMP_CTX c) {
    {   /* 009acb9e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009acb9f RET */
}
__attribute__((noinline)) void fn_009acba0(X86 *RECOMP_CTX c) {
    {   /* 009acba0 PUSH 0x3e4ccccd */
        uint32_t v_ = 0x3e4ccccdu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009acba5 PUSH 0xa17c24 */
        uint32_t v_ = 0xa17c24u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade5f8u;  /* 009acbaa MOV ECX,0xade5f8 */
    {   /* 009acbaf CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9acbb4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9acbafu; recomp_jump(c, 0x9acbb4u); return;
}
__attribute__((noinline)) void fn_009acbb4(X86 *RECOMP_CTX c) {
    {   /* 009acbb4 PUSH 0x9e44f0 */
        uint32_t v_ = 0x9e44f0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009acbb9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9acbbeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9acbb9u; recomp_jump(c, 0x9acbbeu); return;
}
__attribute__((noinline)) void fn_009acbbe(X86 *RECOMP_CTX c) {
    {   /* 009acbbe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009acbbf RET */
}
__attribute__((noinline)) void fn_009acbc0(X86 *RECOMP_CTX c) {
    {   /* 009acbc0 PUSH 0x3e800000 */
        uint32_t v_ = 0x3e800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009acbc5 PUSH 0xa17c3c */
        uint32_t v_ = 0xa17c3cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade328u;  /* 009acbca MOV ECX,0xade328 */
    {   /* 009acbcf CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9acbd4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9acbcfu; recomp_jump(c, 0x9acbd4u); return;
}
__attribute__((noinline)) void fn_009acbd4(X86 *RECOMP_CTX c) {
    {   /* 009acbd4 PUSH 0x9e4500 */
        uint32_t v_ = 0x9e4500u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009acbd9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9acbdeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9acbd9u; recomp_jump(c, 0x9acbdeu); return;
}
__attribute__((noinline)) void fn_009acbde(X86 *RECOMP_CTX c) {
    {   /* 009acbde POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009acbdf RET */
}
__attribute__((noinline)) void fn_009acbe0(X86 *RECOMP_CTX c) {
    {   /* 009acbe0 PUSH 0x40a00000 */
        uint32_t v_ = 0x40a00000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009acbe5 PUSH 0xa17c58 */
        uint32_t v_ = 0xa17c58u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade480u;  /* 009acbea MOV ECX,0xade480 */
    {   /* 009acbef CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9acbf4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9acbefu; recomp_jump(c, 0x9acbf4u); return;
}
__attribute__((noinline)) void fn_009acbf4(X86 *RECOMP_CTX c) {
    {   /* 009acbf4 PUSH 0x9e4510 */
        uint32_t v_ = 0x9e4510u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009acbf9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9acbfeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9acbf9u; recomp_jump(c, 0x9acbfeu); return;
}
__attribute__((noinline)) void fn_009acbfe(X86 *RECOMP_CTX c) {
    {   /* 009acbfe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009acbff RET */
}
__attribute__((noinline)) void fn_009acc00(X86 *RECOMP_CTX c) {
    {   /* 009acc00 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009acc05 PUSH 0xa17c70 */
        uint32_t v_ = 0xa17c70u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade300u;  /* 009acc0a MOV ECX,0xade300 */
    {   /* 009acc0f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9acc14u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9acc0fu; recomp_jump(c, 0x9acc14u); return;
}
__attribute__((noinline)) void fn_009acc14(X86 *RECOMP_CTX c) {
    {   /* 009acc14 PUSH 0x9e4520 */
        uint32_t v_ = 0x9e4520u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009acc19 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9acc1eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9acc19u; recomp_jump(c, 0x9acc1eu); return;
}
__attribute__((noinline)) void fn_009acc1e(X86 *RECOMP_CTX c) {
    {   /* 009acc1e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009acc1f RET */
}
__attribute__((noinline)) void fn_009acc20(X86 *RECOMP_CTX c) {
    {   /* 009acc20 PUSH 0x3f400000 */
        uint32_t v_ = 0x3f400000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009acc25 PUSH 0xa17c84 */
        uint32_t v_ = 0xa17c84u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade658u;  /* 009acc2a MOV ECX,0xade658 */
    {   /* 009acc2f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9acc34u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9acc2fu; recomp_jump(c, 0x9acc34u); return;
}
__attribute__((noinline)) void fn_009acc34(X86 *RECOMP_CTX c) {
    {   /* 009acc34 PUSH 0x9e4530 */
        uint32_t v_ = 0x9e4530u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009acc39 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9acc3eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9acc39u; recomp_jump(c, 0x9acc3eu); return;
}
__attribute__((noinline)) void fn_009acc3e(X86 *RECOMP_CTX c) {
    {   /* 009acc3e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009acc3f RET */
}
__attribute__((noinline)) void fn_009acc40(X86 *RECOMP_CTX c) {
    {   /* 009acc40 PUSH 0x3ca3d70a */
        uint32_t v_ = 0x3ca3d70au;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009acc45 PUSH 0xa17c98 */
        uint32_t v_ = 0xa17c98u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade398u;  /* 009acc4a MOV ECX,0xade398 */
    {   /* 009acc4f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9acc54u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9acc4fu; recomp_jump(c, 0x9acc54u); return;
}
__attribute__((noinline)) void fn_009acc54(X86 *RECOMP_CTX c) {
    {   /* 009acc54 PUSH 0x9e4540 */
        uint32_t v_ = 0x9e4540u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009acc59 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9acc5eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9acc59u; recomp_jump(c, 0x9acc5eu); return;
}
__attribute__((noinline)) void fn_009acc5e(X86 *RECOMP_CTX c) {
    {   /* 009acc5e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009acc5f RET */
}
__attribute__((noinline)) void fn_009acc60(X86 *RECOMP_CTX c) {
    {   /* 009acc60 PUSH 0x41700000 */
        uint32_t v_ = 0x41700000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009acc65 PUSH 0xa17cac */
        uint32_t v_ = 0xa17cacu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade3c8u;  /* 009acc6a MOV ECX,0xade3c8 */
    {   /* 009acc6f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9acc74u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9acc6fu; recomp_jump(c, 0x9acc74u); return;
}
__attribute__((noinline)) void fn_009acc74(X86 *RECOMP_CTX c) {
    {   /* 009acc74 PUSH 0x9e4550 */
        uint32_t v_ = 0x9e4550u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009acc79 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9acc7eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9acc79u; recomp_jump(c, 0x9acc7eu); return;
}
__attribute__((noinline)) void fn_009acc7e(X86 *RECOMP_CTX c) {
    {   /* 009acc7e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009acc7f RET */
}
__attribute__((noinline)) void fn_009acc80(X86 *RECOMP_CTX c) {
    {   /* 009acc80 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009acc82 PUSH 0xa17cc0 */
        uint32_t v_ = 0xa17cc0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade298u;  /* 009acc87 MOV ECX,0xade298 */
    {   /* 009acc8c CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9acc91u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9acc8cu; recomp_jump(c, 0x9acc91u); return;
}
__attribute__((noinline)) void fn_009acc91(X86 *RECOMP_CTX c) {
    {   /* 009acc91 PUSH 0x9e4560 */
        uint32_t v_ = 0x9e4560u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009acc96 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9acc9bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9acc96u; recomp_jump(c, 0x9acc9bu); return;
}
__attribute__((noinline)) void fn_009acc9b(X86 *RECOMP_CTX c) {
    {   /* 009acc9b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009acc9c RET */
}
__attribute__((noinline)) void fn_009acca0(X86 *RECOMP_CTX c) {
    {   /* 009acca0 PUSH 0x3d4ccccd */
        uint32_t v_ = 0x3d4ccccdu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009acca5 PUSH 0xa17cd4 */
        uint32_t v_ = 0xa17cd4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade378u;  /* 009accaa MOV ECX,0xade378 */
    {   /* 009accaf CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9accb4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9accafu; recomp_jump(c, 0x9accb4u); return;
}
__attribute__((noinline)) void fn_009accb4(X86 *RECOMP_CTX c) {
    {   /* 009accb4 PUSH 0x9e4570 */
        uint32_t v_ = 0x9e4570u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009accb9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9accbeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9accb9u; recomp_jump(c, 0x9accbeu); return;
}
__attribute__((noinline)) void fn_009accbe(X86 *RECOMP_CTX c) {
    {   /* 009accbe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009accbf RET */
}
__attribute__((noinline)) void fn_009accc0(X86 *RECOMP_CTX c) {
    {   /* 009accc0 PUSH 0x3e99999a */
        uint32_t v_ = 0x3e99999au;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009accc5 PUSH 0xa17cec */
        uint32_t v_ = 0xa17cecu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade4e0u;  /* 009accca MOV ECX,0xade4e0 */
    {   /* 009acccf CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9accd4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9acccfu; recomp_jump(c, 0x9accd4u); return;
}
__attribute__((noinline)) void fn_009accd4(X86 *RECOMP_CTX c) {
    {   /* 009accd4 PUSH 0x9e4580 */
        uint32_t v_ = 0x9e4580u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009accd9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9accdeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9accd9u; recomp_jump(c, 0x9accdeu); return;
}
__attribute__((noinline)) void fn_009accde(X86 *RECOMP_CTX c) {
    {   /* 009accde POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009accdf RET */
}
__attribute__((noinline)) void fn_009acce0(X86 *RECOMP_CTX c) {
    {   /* 009acce0 PUSH 0x40a00000 */
        uint32_t v_ = 0x40a00000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009acce5 PUSH 0xa17d04 */
        uint32_t v_ = 0xa17d04u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade488u;  /* 009accea MOV ECX,0xade488 */
    {   /* 009accef CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9accf4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9accefu; recomp_jump(c, 0x9accf4u); return;
}
__attribute__((noinline)) void fn_009accf4(X86 *RECOMP_CTX c) {
    {   /* 009accf4 PUSH 0x9e4590 */
        uint32_t v_ = 0x9e4590u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009accf9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9accfeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9accf9u; recomp_jump(c, 0x9accfeu); return;
}
__attribute__((noinline)) void fn_009accfe(X86 *RECOMP_CTX c) {
    {   /* 009accfe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009accff RET */
}
__attribute__((noinline)) void fn_009acd00(X86 *RECOMP_CTX c) {
    {   /* 009acd00 PUSH 0x41200000 */
        uint32_t v_ = 0x41200000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009acd05 PUSH 0xa17d20 */
        uint32_t v_ = 0xa17d20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade348u;  /* 009acd0a MOV ECX,0xade348 */
    {   /* 009acd0f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9acd14u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9acd0fu; recomp_jump(c, 0x9acd14u); return;
}
__attribute__((noinline)) void fn_009acd14(X86 *RECOMP_CTX c) {
    {   /* 009acd14 PUSH 0x9e45a0 */
        uint32_t v_ = 0x9e45a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009acd19 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9acd1eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9acd19u; recomp_jump(c, 0x9acd1eu); return;
}
__attribute__((noinline)) void fn_009acd1e(X86 *RECOMP_CTX c) {
    {   /* 009acd1e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009acd1f RET */
}
__attribute__((noinline)) void fn_009acd20(X86 *RECOMP_CTX c) {
    {   /* 009acd20 PUSH 0x40800000 */
        uint32_t v_ = 0x40800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009acd25 PUSH 0xa17d3c */
        uint32_t v_ = 0xa17d3cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade580u;  /* 009acd2a MOV ECX,0xade580 */
    {   /* 009acd2f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9acd34u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9acd2fu; recomp_jump(c, 0x9acd34u); return;
}
__attribute__((noinline)) void fn_009acd34(X86 *RECOMP_CTX c) {
    {   /* 009acd34 PUSH 0x9e45b0 */
        uint32_t v_ = 0x9e45b0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009acd39 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9acd3eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9acd39u; recomp_jump(c, 0x9acd3eu); return;
}
__attribute__((noinline)) void fn_009acd3e(X86 *RECOMP_CTX c) {
    {   /* 009acd3e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009acd3f RET */
}
__attribute__((noinline)) void fn_009acd40(X86 *RECOMP_CTX c) {
    {   /* 009acd40 PUSH 0x41200000 */
        uint32_t v_ = 0x41200000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009acd45 PUSH 0xa17d58 */
        uint32_t v_ = 0xa17d58u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade748u;  /* 009acd4a MOV ECX,0xade748 */
    {   /* 009acd4f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9acd54u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9acd4fu; recomp_jump(c, 0x9acd54u); return;
}
__attribute__((noinline)) void fn_009acd54(X86 *RECOMP_CTX c) {
    {   /* 009acd54 PUSH 0x9e45c0 */
        uint32_t v_ = 0x9e45c0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009acd59 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9acd5eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9acd59u; recomp_jump(c, 0x9acd5eu); return;
}
__attribute__((noinline)) void fn_009acd5e(X86 *RECOMP_CTX c) {
    {   /* 009acd5e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009acd5f RET */
}
__attribute__((noinline)) void fn_009acd60(X86 *RECOMP_CTX c) {
    {   /* 009acd60 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009acd65 PUSH 0xa17d70 */
        uint32_t v_ = 0xa17d70u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade5a0u;  /* 009acd6a MOV ECX,0xade5a0 */
    {   /* 009acd6f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9acd74u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9acd6fu; recomp_jump(c, 0x9acd74u); return;
}
__attribute__((noinline)) void fn_009acd74(X86 *RECOMP_CTX c) {
    {   /* 009acd74 PUSH 0x9e45d0 */
        uint32_t v_ = 0x9e45d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009acd79 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9acd7eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9acd79u; recomp_jump(c, 0x9acd7eu); return;
}
__attribute__((noinline)) void fn_009acd7e(X86 *RECOMP_CTX c) {
    {   /* 009acd7e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009acd7f RET */
}
__attribute__((noinline)) void fn_009acd80(X86 *RECOMP_CTX c) {
    {   /* 009acd80 PUSH 0x3e4ccccd */
        uint32_t v_ = 0x3e4ccccdu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009acd85 PUSH 0xa17d80 */
        uint32_t v_ = 0xa17d80u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade278u;  /* 009acd8a MOV ECX,0xade278 */
    {   /* 009acd8f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9acd94u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9acd8fu; recomp_jump(c, 0x9acd94u); return;
}
__attribute__((noinline)) void fn_009acd94(X86 *RECOMP_CTX c) {
    {   /* 009acd94 PUSH 0x9e45e0 */
        uint32_t v_ = 0x9e45e0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009acd99 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9acd9eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9acd99u; recomp_jump(c, 0x9acd9eu); return;
}
__attribute__((noinline)) void fn_009acd9e(X86 *RECOMP_CTX c) {
    {   /* 009acd9e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009acd9f RET */
}
__attribute__((noinline)) void fn_009acda0(X86 *RECOMP_CTX c) {
    {   /* 009acda0 PUSH 0x40a00000 */
        uint32_t v_ = 0x40a00000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009acda5 PUSH 0xa17d90 */
        uint32_t v_ = 0xa17d90u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade330u;  /* 009acdaa MOV ECX,0xade330 */
    {   /* 009acdaf CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9acdb4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9acdafu; recomp_jump(c, 0x9acdb4u); return;
}
__attribute__((noinline)) void fn_009acdb4(X86 *RECOMP_CTX c) {
    {   /* 009acdb4 PUSH 0x9e45f0 */
        uint32_t v_ = 0x9e45f0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009acdb9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9acdbeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9acdb9u; recomp_jump(c, 0x9acdbeu); return;
}
__attribute__((noinline)) void fn_009acdbe(X86 *RECOMP_CTX c) {
    {   /* 009acdbe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009acdbf RET */
}
__attribute__((noinline)) void fn_009acdc0(X86 *RECOMP_CTX c) {
    {   /* 009acdc0 PUSH 0x40000000 */
        uint32_t v_ = 0x40000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009acdc5 PUSH 0xa17da8 */
        uint32_t v_ = 0xa17da8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade640u;  /* 009acdca MOV ECX,0xade640 */
    {   /* 009acdcf CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9acdd4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9acdcfu; recomp_jump(c, 0x9acdd4u); return;
}
__attribute__((noinline)) void fn_009acdd4(X86 *RECOMP_CTX c) {
    {   /* 009acdd4 PUSH 0x9e4600 */
        uint32_t v_ = 0x9e4600u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009acdd9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9acddeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9acdd9u; recomp_jump(c, 0x9acddeu); return;
}
__attribute__((noinline)) void fn_009acdde(X86 *RECOMP_CTX c) {
    {   /* 009acdde POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009acddf RET */
}
__attribute__((noinline)) void fn_009acde0(X86 *RECOMP_CTX c) {
    {   /* 009acde0 PUSH 0x3e4ccccd */
        uint32_t v_ = 0x3e4ccccdu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009acde5 PUSH 0xa17dc4 */
        uint32_t v_ = 0xa17dc4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade3e0u;  /* 009acdea MOV ECX,0xade3e0 */
    {   /* 009acdef CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9acdf4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9acdefu; recomp_jump(c, 0x9acdf4u); return;
}
__attribute__((noinline)) void fn_009acdf4(X86 *RECOMP_CTX c) {
    {   /* 009acdf4 PUSH 0x9e4610 */
        uint32_t v_ = 0x9e4610u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009acdf9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9acdfeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9acdf9u; recomp_jump(c, 0x9acdfeu); return;
}
__attribute__((noinline)) void fn_009acdfe(X86 *RECOMP_CTX c) {
    {   /* 009acdfe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009acdff RET */
}
__attribute__((noinline)) void fn_009ace00(X86 *RECOMP_CTX c) {
    {   /* 009ace00 PUSH 0x3e4ccccd */
        uint32_t v_ = 0x3e4ccccdu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ace05 PUSH 0xa17de0 */
        uint32_t v_ = 0xa17de0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade650u;  /* 009ace0a MOV ECX,0xade650 */
    {   /* 009ace0f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ace14u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9ace0fu; recomp_jump(c, 0x9ace14u); return;
}
__attribute__((noinline)) void fn_009ace14(X86 *RECOMP_CTX c) {
    {   /* 009ace14 PUSH 0x9e4620 */
        uint32_t v_ = 0x9e4620u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ace19 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ace1eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ace19u; recomp_jump(c, 0x9ace1eu); return;
}
__attribute__((noinline)) void fn_009ace1e(X86 *RECOMP_CTX c) {
    {   /* 009ace1e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ace1f RET */
}
__attribute__((noinline)) void fn_009ace20(X86 *RECOMP_CTX c) {
    {   /* 009ace20 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ace22 PUSH 0xa17e00 */
        uint32_t v_ = 0xa17e00u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade4f8u;  /* 009ace27 MOV ECX,0xade4f8 */
    {   /* 009ace2c CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ace31u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9ace2cu; recomp_jump(c, 0x9ace31u); return;
}
__attribute__((noinline)) void fn_009ace31(X86 *RECOMP_CTX c) {
    {   /* 009ace31 PUSH 0x9e4630 */
        uint32_t v_ = 0x9e4630u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ace36 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ace3bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ace36u; recomp_jump(c, 0x9ace3bu); return;
}
__attribute__((noinline)) void fn_009ace3b(X86 *RECOMP_CTX c) {
    {   /* 009ace3b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ace3c RET */
}
__attribute__((noinline)) void fn_009ace40(X86 *RECOMP_CTX c) {
    {   /* 009ace40 PUSH 0x40400000 */
        uint32_t v_ = 0x40400000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ace45 PUSH 0xa17e1c */
        uint32_t v_ = 0xa17e1cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade5b0u;  /* 009ace4a MOV ECX,0xade5b0 */
    {   /* 009ace4f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ace54u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9ace4fu; recomp_jump(c, 0x9ace54u); return;
}
__attribute__((noinline)) void fn_009ace54(X86 *RECOMP_CTX c) {
    {   /* 009ace54 PUSH 0x9e4640 */
        uint32_t v_ = 0x9e4640u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ace59 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ace5eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ace59u; recomp_jump(c, 0x9ace5eu); return;
}
__attribute__((noinline)) void fn_009ace5e(X86 *RECOMP_CTX c) {
    {   /* 009ace5e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ace5f RET */
}
__attribute__((noinline)) void fn_009ace60(X86 *RECOMP_CTX c) {
    {   /* 009ace60 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ace65 PUSH 0xa17e3c */
        uint32_t v_ = 0xa17e3cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade2e8u;  /* 009ace6a MOV ECX,0xade2e8 */
    {   /* 009ace6f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ace74u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9ace6fu; recomp_jump(c, 0x9ace74u); return;
}
__attribute__((noinline)) void fn_009ace74(X86 *RECOMP_CTX c) {
    {   /* 009ace74 PUSH 0x9e4650 */
        uint32_t v_ = 0x9e4650u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ace79 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ace7eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ace79u; recomp_jump(c, 0x9ace7eu); return;
}
__attribute__((noinline)) void fn_009ace7e(X86 *RECOMP_CTX c) {
    {   /* 009ace7e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ace7f RET */
}
__attribute__((noinline)) void fn_009ace80(X86 *RECOMP_CTX c) {
    {   /* 009ace80 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ace85 PUSH 0xa17e5c */
        uint32_t v_ = 0xa17e5cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade340u;  /* 009ace8a MOV ECX,0xade340 */
    {   /* 009ace8f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ace94u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9ace8fu; recomp_jump(c, 0x9ace94u); return;
}
__attribute__((noinline)) void fn_009ace94(X86 *RECOMP_CTX c) {
    {   /* 009ace94 PUSH 0x9e4660 */
        uint32_t v_ = 0x9e4660u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ace99 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ace9eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ace99u; recomp_jump(c, 0x9ace9eu); return;
}
__attribute__((noinline)) void fn_009ace9e(X86 *RECOMP_CTX c) {
    {   /* 009ace9e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ace9f RET */
}
__attribute__((noinline)) void fn_009acea0(X86 *RECOMP_CTX c) {
    {   /* 009acea0 PUSH 0x5368d4a5 */
        uint32_t v_ = 0x5368d4a5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009acea5 PUSH 0xa17e80 */
        uint32_t v_ = 0xa17e80u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade318u;  /* 009aceaa MOV ECX,0xade318 */
    {   /* 009aceaf CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aceb4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9aceafu; recomp_jump(c, 0x9aceb4u); return;
}
__attribute__((noinline)) void fn_009aceb4(X86 *RECOMP_CTX c) {
    {   /* 009aceb4 PUSH 0x9e4670 */
        uint32_t v_ = 0x9e4670u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aceb9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9acebeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aceb9u; recomp_jump(c, 0x9acebeu); return;
}
__attribute__((noinline)) void fn_009acebe(X86 *RECOMP_CTX c) {
    {   /* 009acebe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009acebf RET */
}
__attribute__((noinline)) void fn_009acec0(X86 *RECOMP_CTX c) {
    {   /* 009acec0 PUSH 0x40000000 */
        uint32_t v_ = 0x40000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009acec5 PUSH 0xa17e9c */
        uint32_t v_ = 0xa17e9cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade570u;  /* 009aceca MOV ECX,0xade570 */
    {   /* 009acecf CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aced4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9acecfu; recomp_jump(c, 0x9aced4u); return;
}
__attribute__((noinline)) void fn_009aced4(X86 *RECOMP_CTX c) {
    {   /* 009aced4 PUSH 0x9e4680 */
        uint32_t v_ = 0x9e4680u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aced9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9acedeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aced9u; recomp_jump(c, 0x9acedeu); return;
}
__attribute__((noinline)) void fn_009acede(X86 *RECOMP_CTX c) {
    {   /* 009acede POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009acedf RET */
}
__attribute__((noinline)) void fn_009acee0(X86 *RECOMP_CTX c) {
    {   /* 009acee0 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009acee5 PUSH 0xa17ebc */
        uint32_t v_ = 0xa17ebcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade4c8u;  /* 009aceea MOV ECX,0xade4c8 */
    {   /* 009aceef CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9acef4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9aceefu; recomp_jump(c, 0x9acef4u); return;
}
__attribute__((noinline)) void fn_009acef4(X86 *RECOMP_CTX c) {
    {   /* 009acef4 PUSH 0x9e4690 */
        uint32_t v_ = 0x9e4690u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009acef9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9acefeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9acef9u; recomp_jump(c, 0x9acefeu); return;
}
__attribute__((noinline)) void fn_009acefe(X86 *RECOMP_CTX c) {
    {   /* 009acefe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aceff RET */
}
__attribute__((noinline)) void fn_009acf00(X86 *RECOMP_CTX c) {
    {   /* 009acf00 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009acf05 PUSH 0xa17ed4 */
        uint32_t v_ = 0xa17ed4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade4a8u;  /* 009acf0a MOV ECX,0xade4a8 */
    {   /* 009acf0f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9acf14u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9acf0fu; recomp_jump(c, 0x9acf14u); return;
}
__attribute__((noinline)) void fn_009acf14(X86 *RECOMP_CTX c) {
    {   /* 009acf14 PUSH 0x9e46a0 */
        uint32_t v_ = 0x9e46a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009acf19 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9acf1eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9acf19u; recomp_jump(c, 0x9acf1eu); return;
}
__attribute__((noinline)) void fn_009acf1e(X86 *RECOMP_CTX c) {
    {   /* 009acf1e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009acf1f RET */
}
__attribute__((noinline)) void fn_009acf20(X86 *RECOMP_CTX c) {
    {   /* 009acf20 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009acf25 PUSH 0xa17eec */
        uint32_t v_ = 0xa17eecu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade438u;  /* 009acf2a MOV ECX,0xade438 */
    {   /* 009acf2f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9acf34u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9acf2fu; recomp_jump(c, 0x9acf34u); return;
}
__attribute__((noinline)) void fn_009acf34(X86 *RECOMP_CTX c) {
    {   /* 009acf34 PUSH 0x9e46b0 */
        uint32_t v_ = 0x9e46b0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009acf39 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9acf3eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9acf39u; recomp_jump(c, 0x9acf3eu); return;
}
__attribute__((noinline)) void fn_009acf3e(X86 *RECOMP_CTX c) {
    {   /* 009acf3e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009acf3f RET */
}
__attribute__((noinline)) void fn_009acf40(X86 *RECOMP_CTX c) {
    {   /* 009acf40 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009acf45 PUSH 0xa17f00 */
        uint32_t v_ = 0xa17f00u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade598u;  /* 009acf4a MOV ECX,0xade598 */
    {   /* 009acf4f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9acf54u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9acf4fu; recomp_jump(c, 0x9acf54u); return;
}
__attribute__((noinline)) void fn_009acf54(X86 *RECOMP_CTX c) {
    {   /* 009acf54 PUSH 0x9e46c0 */
        uint32_t v_ = 0x9e46c0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009acf59 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9acf5eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9acf59u; recomp_jump(c, 0x9acf5eu); return;
}
__attribute__((noinline)) void fn_009acf5e(X86 *RECOMP_CTX c) {
    {   /* 009acf5e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009acf5f RET */
}
__attribute__((noinline)) void fn_009acf60(X86 *RECOMP_CTX c) {
    {   /* 009acf60 PUSH 0x3dcccccd */
        uint32_t v_ = 0x3dcccccdu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009acf65 PUSH 0xa17f10 */
        uint32_t v_ = 0xa17f10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade638u;  /* 009acf6a MOV ECX,0xade638 */
    {   /* 009acf6f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9acf74u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9acf6fu; recomp_jump(c, 0x9acf74u); return;
}
__attribute__((noinline)) void fn_009acf74(X86 *RECOMP_CTX c) {
    {   /* 009acf74 PUSH 0x9e46d0 */
        uint32_t v_ = 0x9e46d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009acf79 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9acf7eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9acf79u; recomp_jump(c, 0x9acf7eu); return;
}
__attribute__((noinline)) void fn_009acf7e(X86 *RECOMP_CTX c) {
    {   /* 009acf7e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009acf7f RET */
}
__attribute__((noinline)) void fn_009acf80(X86 *RECOMP_CTX c) {
    {   /* 009acf80 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009acf82 PUSH 0xa17f30 */
        uint32_t v_ = 0xa17f30u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade6c8u;  /* 009acf87 MOV ECX,0xade6c8 */
    {   /* 009acf8c CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x9acf91u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x9acf8cu; recomp_jump(c, 0x9acf91u); return;
}
__attribute__((noinline)) void fn_009acf91(X86 *RECOMP_CTX c) {
    {   /* 009acf91 PUSH 0x9e46e0 */
        uint32_t v_ = 0x9e46e0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009acf96 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9acf9bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9acf96u; recomp_jump(c, 0x9acf9bu); return;
}
__attribute__((noinline)) void fn_009acf9b(X86 *RECOMP_CTX c) {
    {   /* 009acf9b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009acf9c RET */
}
__attribute__((noinline)) void fn_009acfa0(X86 *RECOMP_CTX c) {
    {   /* 009acfa0 PUSH 0x41b00000 */
        uint32_t v_ = 0x41b00000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009acfa5 PUSH 0xa17f44 */
        uint32_t v_ = 0xa17f44u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade4d8u;  /* 009acfaa MOV ECX,0xade4d8 */
    {   /* 009acfaf CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9acfb4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9acfafu; recomp_jump(c, 0x9acfb4u); return;
}
__attribute__((noinline)) void fn_009acfb4(X86 *RECOMP_CTX c) {
    {   /* 009acfb4 PUSH 0x9e46f0 */
        uint32_t v_ = 0x9e46f0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009acfb9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9acfbeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9acfb9u; recomp_jump(c, 0x9acfbeu); return;
}
__attribute__((noinline)) void fn_009acfbe(X86 *RECOMP_CTX c) {
    {   /* 009acfbe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009acfbf RET */
}
__attribute__((noinline)) void fn_009acfc0(X86 *RECOMP_CTX c) {
    {   /* 009acfc0 PUSH 0x41200000 */
        uint32_t v_ = 0x41200000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009acfc5 PUSH 0xa17f60 */
        uint32_t v_ = 0xa17f60u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade2f0u;  /* 009acfca MOV ECX,0xade2f0 */
    {   /* 009acfcf CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9acfd4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9acfcfu; recomp_jump(c, 0x9acfd4u); return;
}
__attribute__((noinline)) void fn_009acfd4(X86 *RECOMP_CTX c) {
    {   /* 009acfd4 PUSH 0x9e4700 */
        uint32_t v_ = 0x9e4700u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009acfd9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9acfdeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9acfd9u; recomp_jump(c, 0x9acfdeu); return;
}
__attribute__((noinline)) void fn_009acfde(X86 *RECOMP_CTX c) {
    {   /* 009acfde POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009acfdf RET */
}
__attribute__((noinline)) void fn_009acfe0(X86 *RECOMP_CTX c) {
    {   /* 009acfe0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009acfe2 PUSH 0xa17f78 */
        uint32_t v_ = 0xa17f78u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade428u;  /* 009acfe7 MOV ECX,0xade428 */
    {   /* 009acfec CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9acff1u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9acfecu; recomp_jump(c, 0x9acff1u); return;
}
__attribute__((noinline)) void fn_009acff1(X86 *RECOMP_CTX c) {
    {   /* 009acff1 PUSH 0x9e4710 */
        uint32_t v_ = 0x9e4710u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009acff6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9acffbu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9acff6u; recomp_jump(c, 0x9acffbu); return;
}
__attribute__((noinline)) void fn_009acffb(X86 *RECOMP_CTX c) {
    {   /* 009acffb POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009acffc RET */
}
__attribute__((noinline)) void fn_009ad000(X86 *RECOMP_CTX c) {
    {   /* 009ad000 PUSH 0x42480000 */
        uint32_t v_ = 0x42480000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ad005 PUSH 0xa17f90 */
        uint32_t v_ = 0xa17f90u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade720u;  /* 009ad00a MOV ECX,0xade720 */
    {   /* 009ad00f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ad014u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9ad00fu; recomp_jump(c, 0x9ad014u); return;
}
__attribute__((noinline)) void fn_009ad014(X86 *RECOMP_CTX c) {
    {   /* 009ad014 PUSH 0x9e4720 */
        uint32_t v_ = 0x9e4720u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ad019 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ad01eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ad019u; recomp_jump(c, 0x9ad01eu); return;
}
__attribute__((noinline)) void fn_009ad01e(X86 *RECOMP_CTX c) {
    {   /* 009ad01e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ad01f RET */
}
__attribute__((noinline)) void fn_009ad020(X86 *RECOMP_CTX c) {
    {   /* 009ad020 PUSH 0x43c80000 */
        uint32_t v_ = 0x43c80000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ad025 PUSH 0xa17fac */
        uint32_t v_ = 0xa17facu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade578u;  /* 009ad02a MOV ECX,0xade578 */
    {   /* 009ad02f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ad034u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9ad02fu; recomp_jump(c, 0x9ad034u); return;
}
__attribute__((noinline)) void fn_009ad034(X86 *RECOMP_CTX c) {
    {   /* 009ad034 PUSH 0x9e4730 */
        uint32_t v_ = 0x9e4730u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ad039 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ad03eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ad039u; recomp_jump(c, 0x9ad03eu); return;
}
__attribute__((noinline)) void fn_009ad03e(X86 *RECOMP_CTX c) {
    {   /* 009ad03e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ad03f RET */
}
__attribute__((noinline)) void fn_009ad040(X86 *RECOMP_CTX c) {
    {   /* 009ad040 PUSH 0x447a0000 */
        uint32_t v_ = 0x447a0000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ad045 PUSH 0xa17fcc */
        uint32_t v_ = 0xa17fccu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade6f8u;  /* 009ad04a MOV ECX,0xade6f8 */
    {   /* 009ad04f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ad054u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9ad04fu; recomp_jump(c, 0x9ad054u); return;
}
__attribute__((noinline)) void fn_009ad054(X86 *RECOMP_CTX c) {
    {   /* 009ad054 PUSH 0x9e4740 */
        uint32_t v_ = 0x9e4740u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ad059 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ad05eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ad059u; recomp_jump(c, 0x9ad05eu); return;
}
__attribute__((noinline)) void fn_009ad05e(X86 *RECOMP_CTX c) {
    {   /* 009ad05e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ad05f RET */
}
__attribute__((noinline)) void fn_009ad060(X86 *RECOMP_CTX c) {
    {   /* 009ad060 PUSH 0x42400000 */
        uint32_t v_ = 0x42400000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ad065 PUSH 0xa17fe8 */
        uint32_t v_ = 0xa17fe8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade360u;  /* 009ad06a MOV ECX,0xade360 */
    {   /* 009ad06f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ad074u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9ad06fu; recomp_jump(c, 0x9ad074u); return;
}
__attribute__((noinline)) void fn_009ad074(X86 *RECOMP_CTX c) {
    {   /* 009ad074 PUSH 0x9e4750 */
        uint32_t v_ = 0x9e4750u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ad079 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ad07eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ad079u; recomp_jump(c, 0x9ad07eu); return;
}
__attribute__((noinline)) void fn_009ad07e(X86 *RECOMP_CTX c) {
    {   /* 009ad07e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ad07f RET */
}
__attribute__((noinline)) void fn_009ad080(X86 *RECOMP_CTX c) {
    {   /* 009ad080 PUSH 0x447a0000 */
        uint32_t v_ = 0x447a0000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ad085 PUSH 0xa18008 */
        uint32_t v_ = 0xa18008u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade3d8u;  /* 009ad08a MOV ECX,0xade3d8 */
    {   /* 009ad08f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ad094u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9ad08fu; recomp_jump(c, 0x9ad094u); return;
}
__attribute__((noinline)) void fn_009ad094(X86 *RECOMP_CTX c) {
    {   /* 009ad094 PUSH 0x9e4760 */
        uint32_t v_ = 0x9e4760u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ad099 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ad09eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ad099u; recomp_jump(c, 0x9ad09eu); return;
}
__attribute__((noinline)) void fn_009ad09e(X86 *RECOMP_CTX c) {
    {   /* 009ad09e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ad09f RET */
}
__attribute__((noinline)) void fn_009ad0a0(X86 *RECOMP_CTX c) {
    {   /* 009ad0a0 PUSH 0x3f000000 */
        uint32_t v_ = 0x3f000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ad0a5 PUSH 0xa18020 */
        uint32_t v_ = 0xa18020u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade740u;  /* 009ad0aa MOV ECX,0xade740 */
    {   /* 009ad0af CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ad0b4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9ad0afu; recomp_jump(c, 0x9ad0b4u); return;
}
__attribute__((noinline)) void fn_009ad0b4(X86 *RECOMP_CTX c) {
    {   /* 009ad0b4 PUSH 0x9e4770 */
        uint32_t v_ = 0x9e4770u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ad0b9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ad0beu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ad0b9u; recomp_jump(c, 0x9ad0beu); return;
}
__attribute__((noinline)) void fn_009ad0be(X86 *RECOMP_CTX c) {
    {   /* 009ad0be POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ad0bf RET */
}
__attribute__((noinline)) void fn_009ad0c0(X86 *RECOMP_CTX c) {
    {   /* 009ad0c0 PUSH 0x3d99999a */
        uint32_t v_ = 0x3d99999au;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ad0c5 PUSH 0xa18040 */
        uint32_t v_ = 0xa18040u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade6e0u;  /* 009ad0ca MOV ECX,0xade6e0 */
    {   /* 009ad0cf CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ad0d4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9ad0cfu; recomp_jump(c, 0x9ad0d4u); return;
}
__attribute__((noinline)) void fn_009ad0d4(X86 *RECOMP_CTX c) {
    {   /* 009ad0d4 PUSH 0x9e4780 */
        uint32_t v_ = 0x9e4780u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ad0d9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ad0deu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ad0d9u; recomp_jump(c, 0x9ad0deu); return;
}
__attribute__((noinline)) void fn_009ad0de(X86 *RECOMP_CTX c) {
    {   /* 009ad0de POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ad0df RET */
}
__attribute__((noinline)) void fn_009ad0e0(X86 *RECOMP_CTX c) {
    {   /* 009ad0e0 PUSH 0x3f733333 */
        uint32_t v_ = 0x3f733333u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ad0e5 PUSH 0xa18064 */
        uint32_t v_ = 0xa18064u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade588u;  /* 009ad0ea MOV ECX,0xade588 */
    {   /* 009ad0ef CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ad0f4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9ad0efu; recomp_jump(c, 0x9ad0f4u); return;
}
__attribute__((noinline)) void fn_009ad0f4(X86 *RECOMP_CTX c) {
    {   /* 009ad0f4 PUSH 0x9e4790 */
        uint32_t v_ = 0x9e4790u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ad0f9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ad0feu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ad0f9u; recomp_jump(c, 0x9ad0feu); return;
}
__attribute__((noinline)) void fn_009ad0fe(X86 *RECOMP_CTX c) {
    {   /* 009ad0fe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ad0ff RET */
}
__attribute__((noinline)) void fn_009ad100(X86 *RECOMP_CTX c) {
    {   /* 009ad100 PUSH 0x447a0000 */
        uint32_t v_ = 0x447a0000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ad105 PUSH 0xa18084 */
        uint32_t v_ = 0xa18084u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade280u;  /* 009ad10a MOV ECX,0xade280 */
    {   /* 009ad10f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ad114u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9ad10fu; recomp_jump(c, 0x9ad114u); return;
}
__attribute__((noinline)) void fn_009ad114(X86 *RECOMP_CTX c) {
    {   /* 009ad114 PUSH 0x9e47a0 */
        uint32_t v_ = 0x9e47a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ad119 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ad11eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ad119u; recomp_jump(c, 0x9ad11eu); return;
}
__attribute__((noinline)) void fn_009ad11e(X86 *RECOMP_CTX c) {
    {   /* 009ad11e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ad11f RET */
}
__attribute__((noinline)) void fn_009ad120(X86 *RECOMP_CTX c) {
    {   /* 009ad120 PUSH 0x3f666666 */
        uint32_t v_ = 0x3f666666u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ad125 PUSH 0xa180a0 */
        uint32_t v_ = 0xa180a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade498u;  /* 009ad12a MOV ECX,0xade498 */
    {   /* 009ad12f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ad134u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9ad12fu; recomp_jump(c, 0x9ad134u); return;
}
__attribute__((noinline)) void fn_009ad134(X86 *RECOMP_CTX c) {
    {   /* 009ad134 PUSH 0x9e47b0 */
        uint32_t v_ = 0x9e47b0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ad139 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ad13eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ad139u; recomp_jump(c, 0x9ad13eu); return;
}
__attribute__((noinline)) void fn_009ad13e(X86 *RECOMP_CTX c) {
    {   /* 009ad13e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ad13f RET */
}
__attribute__((noinline)) void fn_009ad140(X86 *RECOMP_CTX c) {
    {   /* 009ad140 PUSH 0x3dcccccd */
        uint32_t v_ = 0x3dcccccdu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ad145 PUSH 0xa180c8 */
        uint32_t v_ = 0xa180c8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade410u;  /* 009ad14a MOV ECX,0xade410 */
    {   /* 009ad14f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ad154u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9ad14fu; recomp_jump(c, 0x9ad154u); return;
}
__attribute__((noinline)) void fn_009ad154(X86 *RECOMP_CTX c) {
    {   /* 009ad154 PUSH 0x9e47c0 */
        uint32_t v_ = 0x9e47c0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ad159 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ad15eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ad159u; recomp_jump(c, 0x9ad15eu); return;
}
__attribute__((noinline)) void fn_009ad15e(X86 *RECOMP_CTX c) {
    {   /* 009ad15e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ad15f RET */
}
__attribute__((noinline)) void fn_009ad160(X86 *RECOMP_CTX c) {
    {   /* 009ad160 PUSH 0x3f333333 */
        uint32_t v_ = 0x3f333333u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ad165 PUSH 0xa180f4 */
        uint32_t v_ = 0xa180f4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade2c8u;  /* 009ad16a MOV ECX,0xade2c8 */
    {   /* 009ad16f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ad174u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9ad16fu; recomp_jump(c, 0x9ad174u); return;
}
__attribute__((noinline)) void fn_009ad174(X86 *RECOMP_CTX c) {
    {   /* 009ad174 PUSH 0x9e47d0 */
        uint32_t v_ = 0x9e47d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ad179 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ad17eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ad179u; recomp_jump(c, 0x9ad17eu); return;
}
__attribute__((noinline)) void fn_009ad17e(X86 *RECOMP_CTX c) {
    {   /* 009ad17e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ad17f RET */
}
__attribute__((noinline)) void fn_009ad180(X86 *RECOMP_CTX c) {
    {   /* 009ad180 PUSH 0x447a0000 */
        uint32_t v_ = 0x447a0000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ad185 PUSH 0xa1811c */
        uint32_t v_ = 0xa1811cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade288u;  /* 009ad18a MOV ECX,0xade288 */
    {   /* 009ad18f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ad194u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9ad18fu; recomp_jump(c, 0x9ad194u); return;
}
__attribute__((noinline)) void fn_009ad194(X86 *RECOMP_CTX c) {
    {   /* 009ad194 PUSH 0x9e47e0 */
        uint32_t v_ = 0x9e47e0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ad199 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ad19eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ad199u; recomp_jump(c, 0x9ad19eu); return;
}
__attribute__((noinline)) void fn_009ad19e(X86 *RECOMP_CTX c) {
    {   /* 009ad19e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ad19f RET */
}
__attribute__((noinline)) void fn_009ad1a0(X86 *RECOMP_CTX c) {
    {   /* 009ad1a0 PUSH 0x3f000000 */
        uint32_t v_ = 0x3f000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ad1a5 PUSH 0xa18140 */
        uint32_t v_ = 0xa18140u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade4e8u;  /* 009ad1aa MOV ECX,0xade4e8 */
    {   /* 009ad1af CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ad1b4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9ad1afu; recomp_jump(c, 0x9ad1b4u); return;
}
__attribute__((noinline)) void fn_009ad1b4(X86 *RECOMP_CTX c) {
    {   /* 009ad1b4 PUSH 0x9e47f0 */
        uint32_t v_ = 0x9e47f0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ad1b9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ad1beu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ad1b9u; recomp_jump(c, 0x9ad1beu); return;
}
__attribute__((noinline)) void fn_009ad1be(X86 *RECOMP_CTX c) {
    {   /* 009ad1be POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ad1bf RET */
}
__attribute__((noinline)) void fn_009ad1c0(X86 *RECOMP_CTX c) {
    {   /* 009ad1c0 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ad1c5 PUSH 0xa18160 */
        uint32_t v_ = 0xa18160u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade738u;  /* 009ad1ca MOV ECX,0xade738 */
    {   /* 009ad1cf CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ad1d4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9ad1cfu; recomp_jump(c, 0x9ad1d4u); return;
}
__attribute__((noinline)) void fn_009ad1d4(X86 *RECOMP_CTX c) {
    {   /* 009ad1d4 PUSH 0x9e4800 */
        uint32_t v_ = 0x9e4800u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ad1d9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ad1deu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ad1d9u; recomp_jump(c, 0x9ad1deu); return;
}
__attribute__((noinline)) void fn_009ad1de(X86 *RECOMP_CTX c) {
    {   /* 009ad1de POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ad1df RET */
}
__attribute__((noinline)) void fn_009ad1e0(X86 *RECOMP_CTX c) {
    {   /* 009ad1e0 PUSH 0x3f400000 */
        uint32_t v_ = 0x3f400000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ad1e5 PUSH 0xa18180 */
        uint32_t v_ = 0xa18180u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade660u;  /* 009ad1ea MOV ECX,0xade660 */
    {   /* 009ad1ef CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ad1f4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9ad1efu; recomp_jump(c, 0x9ad1f4u); return;
}
__attribute__((noinline)) void fn_009ad1f4(X86 *RECOMP_CTX c) {
    {   /* 009ad1f4 PUSH 0x9e4810 */
        uint32_t v_ = 0x9e4810u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ad1f9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ad1feu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ad1f9u; recomp_jump(c, 0x9ad1feu); return;
}
__attribute__((noinline)) void fn_009ad1fe(X86 *RECOMP_CTX c) {
    {   /* 009ad1fe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ad1ff RET */
}
__attribute__((noinline)) void fn_009ad200(X86 *RECOMP_CTX c) {
    {   /* 009ad200 PUSH 0x5 */
        uint32_t v_ = 0x5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ad202 PUSH 0xa18198 */
        uint32_t v_ = 0xa18198u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade6d0u;  /* 009ad207 MOV ECX,0xade6d0 */
    {   /* 009ad20c CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ad211u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x9ad20cu; recomp_jump(c, 0x9ad211u); return;
}
__attribute__((noinline)) void fn_009ad211(X86 *RECOMP_CTX c) {
    {   /* 009ad211 PUSH 0x9e4820 */
        uint32_t v_ = 0x9e4820u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ad216 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ad21bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ad216u; recomp_jump(c, 0x9ad21bu); return;
}
__attribute__((noinline)) void fn_009ad21b(X86 *RECOMP_CTX c) {
    {   /* 009ad21b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ad21c RET */
}
__attribute__((noinline)) void fn_009ad220(X86 *RECOMP_CTX c) {
    {   /* 009ad220 PUSH 0x5 */
        uint32_t v_ = 0x5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ad222 PUSH 0xa181b0 */
        uint32_t v_ = 0xa181b0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade690u;  /* 009ad227 MOV ECX,0xade690 */
    {   /* 009ad22c CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ad231u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x9ad22cu; recomp_jump(c, 0x9ad231u); return;
}
__attribute__((noinline)) void fn_009ad231(X86 *RECOMP_CTX c) {
    {   /* 009ad231 PUSH 0x9e4830 */
        uint32_t v_ = 0x9e4830u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ad236 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ad23bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ad236u; recomp_jump(c, 0x9ad23bu); return;
}
__attribute__((noinline)) void fn_009ad23b(X86 *RECOMP_CTX c) {
    {   /* 009ad23b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ad23c RET */
}
__attribute__((noinline)) void fn_009ad240(X86 *RECOMP_CTX c) {
    {   /* 009ad240 PUSH 0x7 */
        uint32_t v_ = 0x7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ad242 PUSH 0xa181cc */
        uint32_t v_ = 0xa181ccu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade450u;  /* 009ad247 MOV ECX,0xade450 */
    {   /* 009ad24c CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ad251u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x9ad24cu; recomp_jump(c, 0x9ad251u); return;
}
__attribute__((noinline)) void fn_009ad251(X86 *RECOMP_CTX c) {
    {   /* 009ad251 PUSH 0x9e4840 */
        uint32_t v_ = 0x9e4840u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ad256 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ad25bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ad256u; recomp_jump(c, 0x9ad25bu); return;
}
__attribute__((noinline)) void fn_009ad25b(X86 *RECOMP_CTX c) {
    {   /* 009ad25b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ad25c RET */
}
__attribute__((noinline)) void fn_009ad260(X86 *RECOMP_CTX c) {
    {   /* 009ad260 PUSH 0x7 */
        uint32_t v_ = 0x7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ad262 PUSH 0xa181e8 */
        uint32_t v_ = 0xa181e8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade3a0u;  /* 009ad267 MOV ECX,0xade3a0 */
    {   /* 009ad26c CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ad271u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x9ad26cu; recomp_jump(c, 0x9ad271u); return;
}
__attribute__((noinline)) void fn_009ad271(X86 *RECOMP_CTX c) {
    {   /* 009ad271 PUSH 0x9e4850 */
        uint32_t v_ = 0x9e4850u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ad276 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ad27bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ad276u; recomp_jump(c, 0x9ad27bu); return;
}
__attribute__((noinline)) void fn_009ad27b(X86 *RECOMP_CTX c) {
    {   /* 009ad27b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ad27c RET */
}
__attribute__((noinline)) void fn_009ad280(X86 *RECOMP_CTX c) {
    {   /* 009ad280 PUSH 0xa */
        uint32_t v_ = 0xau;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ad282 PUSH 0xa18200 */
        uint32_t v_ = 0xa18200u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade4f0u;  /* 009ad287 MOV ECX,0xade4f0 */
    {   /* 009ad28c CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ad291u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x9ad28cu; recomp_jump(c, 0x9ad291u); return;
}
__attribute__((noinline)) void fn_009ad291(X86 *RECOMP_CTX c) {
    {   /* 009ad291 PUSH 0x9e4860 */
        uint32_t v_ = 0x9e4860u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ad296 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ad29bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ad296u; recomp_jump(c, 0x9ad29bu); return;
}
__attribute__((noinline)) void fn_009ad29b(X86 *RECOMP_CTX c) {
    {   /* 009ad29b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ad29c RET */
}
__attribute__((noinline)) void fn_009ad2a0(X86 *RECOMP_CTX c) {
    {   /* 009ad2a0 PUSH 0x3e800000 */
        uint32_t v_ = 0x3e800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ad2a5 PUSH 0xa18218 */
        uint32_t v_ = 0xa18218u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade290u;  /* 009ad2aa MOV ECX,0xade290 */
    {   /* 009ad2af CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ad2b4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9ad2afu; recomp_jump(c, 0x9ad2b4u); return;
}
__attribute__((noinline)) void fn_009ad2b4(X86 *RECOMP_CTX c) {
    {   /* 009ad2b4 PUSH 0x9e4870 */
        uint32_t v_ = 0x9e4870u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ad2b9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ad2beu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ad2b9u; recomp_jump(c, 0x9ad2beu); return;
}
__attribute__((noinline)) void fn_009ad2be(X86 *RECOMP_CTX c) {
    {   /* 009ad2be POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ad2bf RET */
}
__attribute__((noinline)) void fn_009ad2c0(X86 *RECOMP_CTX c) {
    {   /* 009ad2c0 PUSH 0x40a00000 */
        uint32_t v_ = 0x40a00000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ad2c5 PUSH 0xa18234 */
        uint32_t v_ = 0xa18234u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade400u;  /* 009ad2ca MOV ECX,0xade400 */
    {   /* 009ad2cf CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ad2d4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9ad2cfu; recomp_jump(c, 0x9ad2d4u); return;
}
__attribute__((noinline)) void fn_009ad2d4(X86 *RECOMP_CTX c) {
    {   /* 009ad2d4 PUSH 0x9e4880 */
        uint32_t v_ = 0x9e4880u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ad2d9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ad2deu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ad2d9u; recomp_jump(c, 0x9ad2deu); return;
}
__attribute__((noinline)) void fn_009ad2de(X86 *RECOMP_CTX c) {
    {   /* 009ad2de POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ad2df RET */
}
__attribute__((noinline)) void fn_009ad2e0(X86 *RECOMP_CTX c) {
    {   /* 009ad2e0 PUSH 0x40a00000 */
        uint32_t v_ = 0x40a00000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ad2e5 PUSH 0xa18250 */
        uint32_t v_ = 0xa18250u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade710u;  /* 009ad2ea MOV ECX,0xade710 */
    {   /* 009ad2ef CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ad2f4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9ad2efu; recomp_jump(c, 0x9ad2f4u); return;
}
__attribute__((noinline)) void fn_009ad2f4(X86 *RECOMP_CTX c) {
    {   /* 009ad2f4 PUSH 0x9e4890 */
        uint32_t v_ = 0x9e4890u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ad2f9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ad2feu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ad2f9u; recomp_jump(c, 0x9ad2feu); return;
}
__attribute__((noinline)) void fn_009ad2fe(X86 *RECOMP_CTX c) {
    {   /* 009ad2fe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ad2ff RET */
}
__attribute__((noinline)) void fn_009ad300(X86 *RECOMP_CTX c) {
    {   /* 009ad300 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ad302 PUSH 0xa1826c */
        uint32_t v_ = 0xa1826cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade708u;  /* 009ad307 MOV ECX,0xade708 */
    {   /* 009ad30c CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ad311u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9ad30cu; recomp_jump(c, 0x9ad311u); return;
}
__attribute__((noinline)) void fn_009ad311(X86 *RECOMP_CTX c) {
    {   /* 009ad311 PUSH 0x9e48a0 */
        uint32_t v_ = 0x9e48a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ad316 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ad31bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ad316u; recomp_jump(c, 0x9ad31bu); return;
}
__attribute__((noinline)) void fn_009ad31b(X86 *RECOMP_CTX c) {
    {   /* 009ad31b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ad31c RET */
}
__attribute__((noinline)) void fn_009ad320(X86 *RECOMP_CTX c) {
    {   /* 009ad320 PUSH 0x3e800000 */
        uint32_t v_ = 0x3e800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ad325 PUSH 0xa18288 */
        uint32_t v_ = 0xa18288u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade490u;  /* 009ad32a MOV ECX,0xade490 */
    {   /* 009ad32f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ad334u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9ad32fu; recomp_jump(c, 0x9ad334u); return;
}
__attribute__((noinline)) void fn_009ad334(X86 *RECOMP_CTX c) {
    {   /* 009ad334 PUSH 0x9e48b0 */
        uint32_t v_ = 0x9e48b0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ad339 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ad33eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ad339u; recomp_jump(c, 0x9ad33eu); return;
}
__attribute__((noinline)) void fn_009ad33e(X86 *RECOMP_CTX c) {
    {   /* 009ad33e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ad33f RET */
}
__attribute__((noinline)) void fn_009ad340(X86 *RECOMP_CTX c) {
    {   /* 009ad340 PUSH 0x40400000 */
        uint32_t v_ = 0x40400000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ad345 PUSH 0xa182a4 */
        uint32_t v_ = 0xa182a4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade5a8u;  /* 009ad34a MOV ECX,0xade5a8 */
    {   /* 009ad34f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ad354u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9ad34fu; recomp_jump(c, 0x9ad354u); return;
}
__attribute__((noinline)) void fn_009ad354(X86 *RECOMP_CTX c) {
    {   /* 009ad354 PUSH 0x9e48c0 */
        uint32_t v_ = 0x9e48c0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ad359 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ad35eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ad359u; recomp_jump(c, 0x9ad35eu); return;
}
__attribute__((noinline)) void fn_009ad35e(X86 *RECOMP_CTX c) {
    {   /* 009ad35e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ad35f RET */
}
__attribute__((noinline)) void fn_009ad360(X86 *RECOMP_CTX c) {
    {   /* 009ad360 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ad365 PUSH 0xa182b8 */
        uint32_t v_ = 0xa182b8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade2f8u;  /* 009ad36a MOV ECX,0xade2f8 */
    {   /* 009ad36f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ad374u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9ad36fu; recomp_jump(c, 0x9ad374u); return;
}
__attribute__((noinline)) void fn_009ad374(X86 *RECOMP_CTX c) {
    {   /* 009ad374 PUSH 0x9e48d0 */
        uint32_t v_ = 0x9e48d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ad379 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ad37eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ad379u; recomp_jump(c, 0x9ad37eu); return;
}
__attribute__((noinline)) void fn_009ad37e(X86 *RECOMP_CTX c) {
    {   /* 009ad37e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ad37f RET */
}
__attribute__((noinline)) void fn_009ad380(X86 *RECOMP_CTX c) {
    {   /* 009ad380 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ad385 PUSH 0xa182d4 */
        uint32_t v_ = 0xa182d4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade2d8u;  /* 009ad38a MOV ECX,0xade2d8 */
    {   /* 009ad38f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ad394u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9ad38fu; recomp_jump(c, 0x9ad394u); return;
}
__attribute__((noinline)) void fn_009ad394(X86 *RECOMP_CTX c) {
    {   /* 009ad394 PUSH 0x9e48e0 */
        uint32_t v_ = 0x9e48e0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ad399 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ad39eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ad399u; recomp_jump(c, 0x9ad39eu); return;
}
__attribute__((noinline)) void fn_009ad39e(X86 *RECOMP_CTX c) {
    {   /* 009ad39e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ad39f RET */
}
__attribute__((noinline)) void fn_009ad3a0(X86 *RECOMP_CTX c) {
    {   /* 009ad3a0 PUSH 0x3f000000 */
        uint32_t v_ = 0x3f000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ad3a5 PUSH 0xa182ec */
        uint32_t v_ = 0xa182ecu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade430u;  /* 009ad3aa MOV ECX,0xade430 */
    {   /* 009ad3af CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ad3b4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9ad3afu; recomp_jump(c, 0x9ad3b4u); return;
}
__attribute__((noinline)) void fn_009ad3b4(X86 *RECOMP_CTX c) {
    {   /* 009ad3b4 PUSH 0x9e48f0 */
        uint32_t v_ = 0x9e48f0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ad3b9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ad3beu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ad3b9u; recomp_jump(c, 0x9ad3beu); return;
}
__attribute__((noinline)) void fn_009ad3be(X86 *RECOMP_CTX c) {
    {   /* 009ad3be POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ad3bf RET */
}
__attribute__((noinline)) void fn_009ad3c0(X86 *RECOMP_CTX c) {
    {   /* 009ad3c0 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ad3c5 PUSH 0xa18304 */
        uint32_t v_ = 0xa18304u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade310u;  /* 009ad3ca MOV ECX,0xade310 */
    {   /* 009ad3cf CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ad3d4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9ad3cfu; recomp_jump(c, 0x9ad3d4u); return;
}
__attribute__((noinline)) void fn_009ad3d4(X86 *RECOMP_CTX c) {
    {   /* 009ad3d4 PUSH 0x9e4900 */
        uint32_t v_ = 0x9e4900u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ad3d9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ad3deu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ad3d9u; recomp_jump(c, 0x9ad3deu); return;
}
__attribute__((noinline)) void fn_009ad3de(X86 *RECOMP_CTX c) {
    {   /* 009ad3de POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ad3df RET */
}
__attribute__((noinline)) void fn_009ad3e0(X86 *RECOMP_CTX c) {
    {   /* 009ad3e0 PUSH 0x44800000 */
        uint32_t v_ = 0x44800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ad3e5 PUSH 0xa1831c */
        uint32_t v_ = 0xa1831cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade5c8u;  /* 009ad3ea MOV ECX,0xade5c8 */
    {   /* 009ad3ef CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ad3f4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9ad3efu; recomp_jump(c, 0x9ad3f4u); return;
}
__attribute__((noinline)) void fn_009ad3f4(X86 *RECOMP_CTX c) {
    {   /* 009ad3f4 PUSH 0x9e4910 */
        uint32_t v_ = 0x9e4910u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ad3f9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ad3feu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ad3f9u; recomp_jump(c, 0x9ad3feu); return;
}
__attribute__((noinline)) void fn_009ad3fe(X86 *RECOMP_CTX c) {
    {   /* 009ad3fe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ad3ff RET */
}
__attribute__((noinline)) void fn_009ad400(X86 *RECOMP_CTX c) {
    {   /* 009ad400 PUSH 0x42400000 */
        uint32_t v_ = 0x42400000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ad405 PUSH 0xa18330 */
        uint32_t v_ = 0xa18330u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade390u;  /* 009ad40a MOV ECX,0xade390 */
    {   /* 009ad40f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ad414u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9ad40fu; recomp_jump(c, 0x9ad414u); return;
}
__attribute__((noinline)) void fn_009ad414(X86 *RECOMP_CTX c) {
    {   /* 009ad414 PUSH 0x9e4920 */
        uint32_t v_ = 0x9e4920u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ad419 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ad41eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ad419u; recomp_jump(c, 0x9ad41eu); return;
}
__attribute__((noinline)) void fn_009ad41e(X86 *RECOMP_CTX c) {
    {   /* 009ad41e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ad41f RET */
}
__attribute__((noinline)) void fn_009ad420(X86 *RECOMP_CTX c) {
    {   /* 009ad420 PUSH 0x40400000 */
        uint32_t v_ = 0x40400000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ad425 PUSH 0xa18344 */
        uint32_t v_ = 0xa18344u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade568u;  /* 009ad42a MOV ECX,0xade568 */
    {   /* 009ad42f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ad434u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9ad42fu; recomp_jump(c, 0x9ad434u); return;
}
__attribute__((noinline)) void fn_009ad434(X86 *RECOMP_CTX c) {
    {   /* 009ad434 PUSH 0x9e4930 */
        uint32_t v_ = 0x9e4930u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ad439 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ad43eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ad439u; recomp_jump(c, 0x9ad43eu); return;
}
__attribute__((noinline)) void fn_009ad43e(X86 *RECOMP_CTX c) {
    {   /* 009ad43e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ad43f RET */
}
__attribute__((noinline)) void fn_009ad440(X86 *RECOMP_CTX c) {
    {   /* 009ad440 PUSH 0x40400000 */
        uint32_t v_ = 0x40400000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ad445 PUSH 0xa18360 */
        uint32_t v_ = 0xa18360u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade408u;  /* 009ad44a MOV ECX,0xade408 */
    {   /* 009ad44f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ad454u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9ad44fu; recomp_jump(c, 0x9ad454u); return;
}
__attribute__((noinline)) void fn_009ad454(X86 *RECOMP_CTX c) {
    {   /* 009ad454 PUSH 0x9e4940 */
        uint32_t v_ = 0x9e4940u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ad459 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ad45eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ad459u; recomp_jump(c, 0x9ad45eu); return;
}
__attribute__((noinline)) void fn_009ad45e(X86 *RECOMP_CTX c) {
    {   /* 009ad45e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ad45f RET */
}
__attribute__((noinline)) void fn_009ad460(X86 *RECOMP_CTX c) {
    {   /* 009ad460 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ad465 PUSH 0xa18378 */
        uint32_t v_ = 0xa18378u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade630u;  /* 009ad46a MOV ECX,0xade630 */
    {   /* 009ad46f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ad474u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9ad46fu; recomp_jump(c, 0x9ad474u); return;
}
__attribute__((noinline)) void fn_009ad474(X86 *RECOMP_CTX c) {
    {   /* 009ad474 PUSH 0x9e4950 */
        uint32_t v_ = 0x9e4950u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ad479 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ad47eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ad479u; recomp_jump(c, 0x9ad47eu); return;
}
__attribute__((noinline)) void fn_009ad47e(X86 *RECOMP_CTX c) {
    {   /* 009ad47e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ad47f RET */
}
__attribute__((noinline)) void fn_009ad480(X86 *RECOMP_CTX c) {
    {   /* 009ad480 PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ad482 PUSH 0xa1838c */
        uint32_t v_ = 0xa1838cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade468u;  /* 009ad487 MOV ECX,0xade468 */
    {   /* 009ad48c CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ad491u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x9ad48cu; recomp_jump(c, 0x9ad491u); return;
}
__attribute__((noinline)) void fn_009ad491(X86 *RECOMP_CTX c) {
    {   /* 009ad491 PUSH 0x9e4960 */
        uint32_t v_ = 0x9e4960u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ad496 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ad49bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ad496u; recomp_jump(c, 0x9ad49bu); return;
}
__attribute__((noinline)) void fn_009ad49b(X86 *RECOMP_CTX c) {
    {   /* 009ad49b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ad49c RET */
}
__attribute__((noinline)) void fn_009ad4a0(X86 *RECOMP_CTX c) {
    {   /* 009ad4a0 PUSH 0xc0a00000 */
        uint32_t v_ = 0xc0a00000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ad4a5 PUSH 0xa1839c */
        uint32_t v_ = 0xa1839cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade600u;  /* 009ad4aa MOV ECX,0xade600 */
    {   /* 009ad4af CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ad4b4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9ad4afu; recomp_jump(c, 0x9ad4b4u); return;
}
__attribute__((noinline)) void fn_009ad4b4(X86 *RECOMP_CTX c) {
    {   /* 009ad4b4 PUSH 0x9e4970 */
        uint32_t v_ = 0x9e4970u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ad4b9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ad4beu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ad4b9u; recomp_jump(c, 0x9ad4beu); return;
}
__attribute__((noinline)) void fn_009ad4be(X86 *RECOMP_CTX c) {
    {   /* 009ad4be POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ad4bf RET */
}
__attribute__((noinline)) void fn_009ad4c0(X86 *RECOMP_CTX c) {
    {   /* 009ad4c0 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ad4c5 PUSH 0xa183b0 */
        uint32_t v_ = 0xa183b0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade510u;  /* 009ad4ca MOV ECX,0xade510 */
    {   /* 009ad4cf CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ad4d4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9ad4cfu; recomp_jump(c, 0x9ad4d4u); return;
}
__attribute__((noinline)) void fn_009ad4d4(X86 *RECOMP_CTX c) {
    {   /* 009ad4d4 PUSH 0x9e4980 */
        uint32_t v_ = 0x9e4980u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ad4d9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ad4deu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ad4d9u; recomp_jump(c, 0x9ad4deu); return;
}
__attribute__((noinline)) void fn_009ad4de(X86 *RECOMP_CTX c) {
    {   /* 009ad4de POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ad4df RET */
}
__attribute__((noinline)) void fn_009ad4e0(X86 *RECOMP_CTX c) {
    {   /* 009ad4e0 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ad4e5 PUSH 0xa183c4 */
        uint32_t v_ = 0xa183c4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade4d0u;  /* 009ad4ea MOV ECX,0xade4d0 */
    {   /* 009ad4ef CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ad4f4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9ad4efu; recomp_jump(c, 0x9ad4f4u); return;
}
__attribute__((noinline)) void fn_009ad4f4(X86 *RECOMP_CTX c) {
    {   /* 009ad4f4 PUSH 0x9e4990 */
        uint32_t v_ = 0x9e4990u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ad4f9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ad4feu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ad4f9u; recomp_jump(c, 0x9ad4feu); return;
}
__attribute__((noinline)) void fn_009ad4fe(X86 *RECOMP_CTX c) {
    {   /* 009ad4fe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ad4ff RET */
}
__attribute__((noinline)) void fn_009ad500(X86 *RECOMP_CTX c) {
    {   /* 009ad500 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ad505 PUSH 0xa183d8 */
        uint32_t v_ = 0xa183d8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade508u;  /* 009ad50a MOV ECX,0xade508 */
    {   /* 009ad50f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ad514u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9ad50fu; recomp_jump(c, 0x9ad514u); return;
}
__attribute__((noinline)) void fn_009ad514(X86 *RECOMP_CTX c) {
    {   /* 009ad514 PUSH 0x9e49a0 */
        uint32_t v_ = 0x9e49a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ad519 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ad51eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ad519u; recomp_jump(c, 0x9ad51eu); return;
}
__attribute__((noinline)) void fn_009ad51e(X86 *RECOMP_CTX c) {
    {   /* 009ad51e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ad51f RET */
}
__attribute__((noinline)) void fn_009ad520(X86 *RECOMP_CTX c) {
    {   /* 009ad520 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ad522 PUSH 0xa183ec */
        uint32_t v_ = 0xa183ecu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade4b8u;  /* 009ad527 MOV ECX,0xade4b8 */
    {   /* 009ad52c CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ad531u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9ad52cu; recomp_jump(c, 0x9ad531u); return;
}
__attribute__((noinline)) void fn_009ad531(X86 *RECOMP_CTX c) {
    {   /* 009ad531 PUSH 0x9e49b0 */
        uint32_t v_ = 0x9e49b0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ad536 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ad53bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ad536u; recomp_jump(c, 0x9ad53bu); return;
}
__attribute__((noinline)) void fn_009ad53b(X86 *RECOMP_CTX c) {
    {   /* 009ad53b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ad53c RET */
}
__attribute__((noinline)) void fn_009ad540(X86 *RECOMP_CTX c) {
    {   /* 009ad540 PUSH 0x3f19999a */
        uint32_t v_ = 0x3f19999au;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ad545 PUSH 0xa18400 */
        uint32_t v_ = 0xa18400u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade688u;  /* 009ad54a MOV ECX,0xade688 */
    {   /* 009ad54f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ad554u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9ad54fu; recomp_jump(c, 0x9ad554u); return;
}
__attribute__((noinline)) void fn_009ad554(X86 *RECOMP_CTX c) {
    {   /* 009ad554 PUSH 0x9e49c0 */
        uint32_t v_ = 0x9e49c0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ad559 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ad55eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ad559u; recomp_jump(c, 0x9ad55eu); return;
}
__attribute__((noinline)) void fn_009ad55e(X86 *RECOMP_CTX c) {
    {   /* 009ad55e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ad55f RET */
}
__attribute__((noinline)) void fn_009ad560(X86 *RECOMP_CTX c) {
    {   /* 009ad560 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ad565 PUSH 0xa18414 */
        uint32_t v_ = 0xa18414u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade718u;  /* 009ad56a MOV ECX,0xade718 */
    {   /* 009ad56f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ad574u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9ad56fu; recomp_jump(c, 0x9ad574u); return;
}
__attribute__((noinline)) void fn_009ad574(X86 *RECOMP_CTX c) {
    {   /* 009ad574 PUSH 0x9e49d0 */
        uint32_t v_ = 0x9e49d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ad579 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ad57eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ad579u; recomp_jump(c, 0x9ad57eu); return;
}
__attribute__((noinline)) void fn_009ad57e(X86 *RECOMP_CTX c) {
    {   /* 009ad57e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ad57f RET */
}
__attribute__((noinline)) void fn_009ad580(X86 *RECOMP_CTX c) {
    {   /* 009ad580 PUSH 0x19 */
        uint32_t v_ = 0x19u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ad582 PUSH 0xa18428 */
        uint32_t v_ = 0xa18428u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade648u;  /* 009ad587 MOV ECX,0xade648 */
    {   /* 009ad58c CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ad591u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x9ad58cu; recomp_jump(c, 0x9ad591u); return;
}
__attribute__((noinline)) void fn_009ad591(X86 *RECOMP_CTX c) {
    {   /* 009ad591 PUSH 0x9e49e0 */
        uint32_t v_ = 0x9e49e0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ad596 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ad59bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ad596u; recomp_jump(c, 0x9ad59bu); return;
}
__attribute__((noinline)) void fn_009ad59b(X86 *RECOMP_CTX c) {
    {   /* 009ad59b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ad59c RET */
}
__attribute__((noinline)) void fn_009ad5a0(X86 *RECOMP_CTX c) {
    {   /* 009ad5a0 PUSH 0x42000000 */
        uint32_t v_ = 0x42000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ad5a5 PUSH 0xa18440 */
        uint32_t v_ = 0xa18440u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade4c0u;  /* 009ad5aa MOV ECX,0xade4c0 */
    {   /* 009ad5af CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ad5b4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9ad5afu; recomp_jump(c, 0x9ad5b4u); return;
}
__attribute__((noinline)) void fn_009ad5b4(X86 *RECOMP_CTX c) {
    {   /* 009ad5b4 PUSH 0x9e49f0 */
        uint32_t v_ = 0x9e49f0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ad5b9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ad5beu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ad5b9u; recomp_jump(c, 0x9ad5beu); return;
}
__attribute__((noinline)) void fn_009ad5be(X86 *RECOMP_CTX c) {
    {   /* 009ad5be POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ad5bf RET */
}
__attribute__((noinline)) void fn_009ad5c0(X86 *RECOMP_CTX c) {
    {   /* 009ad5c0 PUSH 0x41a00000 */
        uint32_t v_ = 0x41a00000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ad5c5 PUSH 0xa18454 */
        uint32_t v_ = 0xa18454u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade368u;  /* 009ad5ca MOV ECX,0xade368 */
    {   /* 009ad5cf CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ad5d4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9ad5cfu; recomp_jump(c, 0x9ad5d4u); return;
}
__attribute__((noinline)) void fn_009ad5d4(X86 *RECOMP_CTX c) {
    {   /* 009ad5d4 PUSH 0x9e4a00 */
        uint32_t v_ = 0x9e4a00u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ad5d9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ad5deu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ad5d9u; recomp_jump(c, 0x9ad5deu); return;
}
__attribute__((noinline)) void fn_009ad5de(X86 *RECOMP_CTX c) {
    {   /* 009ad5de POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ad5df RET */
}
__attribute__((noinline)) void fn_009ad5e0(X86 *RECOMP_CTX c) {
    {   /* 009ad5e0 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ad5e2 PUSH 0xa1846c */
        uint32_t v_ = 0xa1846cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade470u;  /* 009ad5e7 MOV ECX,0xade470 */
    {   /* 009ad5ec CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ad5f1u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x9ad5ecu; recomp_jump(c, 0x9ad5f1u); return;
}
__attribute__((noinline)) void fn_009ad5f1(X86 *RECOMP_CTX c) {
    {   /* 009ad5f1 PUSH 0x9e4a10 */
        uint32_t v_ = 0x9e4a10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ad5f6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ad5fbu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ad5f6u; recomp_jump(c, 0x9ad5fbu); return;
}
__attribute__((noinline)) void fn_009ad5fb(X86 *RECOMP_CTX c) {
    {   /* 009ad5fb POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ad5fc RET */
}
__attribute__((noinline)) void fn_009ad600(X86 *RECOMP_CTX c) {
    {   /* 009ad600 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ad602 PUSH 0xa18480 */
        uint32_t v_ = 0xa18480u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade520u;  /* 009ad607 MOV ECX,0xade520 */
    {   /* 009ad60c CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ad611u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9ad60cu; recomp_jump(c, 0x9ad611u); return;
}
__attribute__((noinline)) void fn_009ad611(X86 *RECOMP_CTX c) {
    {   /* 009ad611 PUSH 0x9e4a20 */
        uint32_t v_ = 0x9e4a20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ad616 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ad61bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ad616u; recomp_jump(c, 0x9ad61bu); return;
}
__attribute__((noinline)) void fn_009ad61b(X86 *RECOMP_CTX c) {
    {   /* 009ad61b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ad61c RET */
}
__attribute__((noinline)) void fn_009ad620(X86 *RECOMP_CTX c) {
    {   /* 009ad620 PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ad622 PUSH 0xa1849c */
        uint32_t v_ = 0xa1849cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade380u;  /* 009ad627 MOV ECX,0xade380 */
    {   /* 009ad62c CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ad631u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x9ad62cu; recomp_jump(c, 0x9ad631u); return;
}
__attribute__((noinline)) void fn_009ad631(X86 *RECOMP_CTX c) {
    {   /* 009ad631 PUSH 0x9e4a30 */
        uint32_t v_ = 0x9e4a30u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ad636 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ad63bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ad636u; recomp_jump(c, 0x9ad63bu); return;
}
__attribute__((noinline)) void fn_009ad63b(X86 *RECOMP_CTX c) {
    {   /* 009ad63b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ad63c RET */
}
__attribute__((noinline)) void fn_009ad640(X86 *RECOMP_CTX c) {
    {   /* 009ad640 PUSH 0x41c00000 */
        uint32_t v_ = 0x41c00000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ad645 PUSH 0xa184b4 */
        uint32_t v_ = 0xa184b4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade730u;  /* 009ad64a MOV ECX,0xade730 */
    {   /* 009ad64f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ad654u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9ad64fu; recomp_jump(c, 0x9ad654u); return;
}
__attribute__((noinline)) void fn_009ad654(X86 *RECOMP_CTX c) {
    {   /* 009ad654 PUSH 0x9e4a40 */
        uint32_t v_ = 0x9e4a40u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ad659 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ad65eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ad659u; recomp_jump(c, 0x9ad65eu); return;
}
__attribute__((noinline)) void fn_009ad65e(X86 *RECOMP_CTX c) {
    {   /* 009ad65e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ad65f RET */
}
__attribute__((noinline)) void fn_009ad660(X86 *RECOMP_CTX c) {
    {   /* 009ad660 PUSH 0x40400000 */
        uint32_t v_ = 0x40400000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ad665 PUSH 0xa184cc */
        uint32_t v_ = 0xa184ccu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade270u;  /* 009ad66a MOV ECX,0xade270 */
    {   /* 009ad66f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ad674u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9ad66fu; recomp_jump(c, 0x9ad674u); return;
}
__attribute__((noinline)) void fn_009ad674(X86 *RECOMP_CTX c) {
    {   /* 009ad674 PUSH 0x9e4a50 */
        uint32_t v_ = 0x9e4a50u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ad679 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ad67eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ad679u; recomp_jump(c, 0x9ad67eu); return;
}
__attribute__((noinline)) void fn_009ad67e(X86 *RECOMP_CTX c) {
    {   /* 009ad67e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ad67f RET */
}
__attribute__((noinline)) void fn_009ad680(X86 *RECOMP_CTX c) {
    {   /* 009ad680 PUSH 0x32 */
        uint32_t v_ = 0x32u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ad682 PUSH 0xa184ec */
        uint32_t v_ = 0xa184ecu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade3e8u;  /* 009ad687 MOV ECX,0xade3e8 */
    {   /* 009ad68c CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ad691u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x9ad68cu; recomp_jump(c, 0x9ad691u); return;
}
__attribute__((noinline)) void fn_009ad691(X86 *RECOMP_CTX c) {
    {   /* 009ad691 PUSH 0x9e4a60 */
        uint32_t v_ = 0x9e4a60u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ad696 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ad69bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ad696u; recomp_jump(c, 0x9ad69bu); return;
}
__attribute__((noinline)) void fn_009ad69b(X86 *RECOMP_CTX c) {
    {   /* 009ad69b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ad69c RET */
}
__attribute__((noinline)) void fn_009ad6a0(X86 *RECOMP_CTX c) {
    {   /* 009ad6a0 PUSH 0x42000000 */
        uint32_t v_ = 0x42000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ad6a5 PUSH 0xa18508 */
        uint32_t v_ = 0xa18508u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade618u;  /* 009ad6aa MOV ECX,0xade618 */
    {   /* 009ad6af CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ad6b4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9ad6afu; recomp_jump(c, 0x9ad6b4u); return;
}
__attribute__((noinline)) void fn_009ad6b4(X86 *RECOMP_CTX c) {
    {   /* 009ad6b4 PUSH 0x9e4a70 */
        uint32_t v_ = 0x9e4a70u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ad6b9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ad6beu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ad6b9u; recomp_jump(c, 0x9ad6beu); return;
}
__attribute__((noinline)) void fn_009ad6be(X86 *RECOMP_CTX c) {
    {   /* 009ad6be POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ad6bf RET */
}
__attribute__((noinline)) void fn_009ad6c0(X86 *RECOMP_CTX c) {
    {   /* 009ad6c0 PUSH 0x41a00000 */
        uint32_t v_ = 0x41a00000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ad6c5 PUSH 0xa18524 */
        uint32_t v_ = 0xa18524u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade4b0u;  /* 009ad6ca MOV ECX,0xade4b0 */
    {   /* 009ad6cf CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ad6d4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9ad6cfu; recomp_jump(c, 0x9ad6d4u); return;
}
__attribute__((noinline)) void fn_009ad6d4(X86 *RECOMP_CTX c) {
    {   /* 009ad6d4 PUSH 0x9e4a80 */
        uint32_t v_ = 0x9e4a80u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ad6d9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ad6deu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ad6d9u; recomp_jump(c, 0x9ad6deu); return;
}
__attribute__((noinline)) void fn_009ad6de(X86 *RECOMP_CTX c) {
    {   /* 009ad6de POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ad6df RET */
}
__attribute__((noinline)) void fn_009ad6e0(X86 *RECOMP_CTX c) {
    {   /* 009ad6e0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ad6e2 PUSH 0xa18540 */
        uint32_t v_ = 0xa18540u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade680u;  /* 009ad6e7 MOV ECX,0xade680 */
    {   /* 009ad6ec CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ad6f1u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9ad6ecu; recomp_jump(c, 0x9ad6f1u); return;
}
__attribute__((noinline)) void fn_009ad6f1(X86 *RECOMP_CTX c) {
    {   /* 009ad6f1 PUSH 0x9e4a90 */
        uint32_t v_ = 0x9e4a90u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ad6f6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ad6fbu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ad6f6u; recomp_jump(c, 0x9ad6fbu); return;
}
__attribute__((noinline)) void fn_009ad6fb(X86 *RECOMP_CTX c) {
    {   /* 009ad6fb POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ad6fc RET */
}
__attribute__((noinline)) void fn_009ad700(X86 *RECOMP_CTX c) {
    {   /* 009ad700 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ad705 PUSH 0xa18554 */
        uint32_t v_ = 0xa18554u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade460u;  /* 009ad70a MOV ECX,0xade460 */
    {   /* 009ad70f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ad714u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9ad70fu; recomp_jump(c, 0x9ad714u); return;
}
__attribute__((noinline)) void fn_009ad714(X86 *RECOMP_CTX c) {
    {   /* 009ad714 PUSH 0x9e4aa0 */
        uint32_t v_ = 0x9e4aa0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ad719 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ad71eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ad719u; recomp_jump(c, 0x9ad71eu); return;
}
__attribute__((noinline)) void fn_009ad71e(X86 *RECOMP_CTX c) {
    {   /* 009ad71e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ad71f RET */
}
__attribute__((noinline)) void fn_009ad720(X86 *RECOMP_CTX c) {
    {   /* 009ad720 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ad722 PUSH 0xa1856c */
        uint32_t v_ = 0xa1856cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade6b0u;  /* 009ad727 MOV ECX,0xade6b0 */
    {   /* 009ad72c CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ad731u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x9ad72cu; recomp_jump(c, 0x9ad731u); return;
}
__attribute__((noinline)) void fn_009ad731(X86 *RECOMP_CTX c) {
    {   /* 009ad731 PUSH 0x9e4ab0 */
        uint32_t v_ = 0x9e4ab0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ad736 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ad73bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ad736u; recomp_jump(c, 0x9ad73bu); return;
}
__attribute__((noinline)) void fn_009ad73b(X86 *RECOMP_CTX c) {
    {   /* 009ad73b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ad73c RET */
}
__attribute__((noinline)) void fn_009ad740(X86 *RECOMP_CTX c) {
    {   /* 009ad740 PUSH 0x40a00000 */
        uint32_t v_ = 0x40a00000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ad745 PUSH 0xa18578 */
        uint32_t v_ = 0xa18578u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade608u;  /* 009ad74a MOV ECX,0xade608 */
    {   /* 009ad74f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ad754u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9ad74fu; recomp_jump(c, 0x9ad754u); return;
}
__attribute__((noinline)) void fn_009ad754(X86 *RECOMP_CTX c) {
    {   /* 009ad754 PUSH 0x9e4ac0 */
        uint32_t v_ = 0x9e4ac0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ad759 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ad75eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ad759u; recomp_jump(c, 0x9ad75eu); return;
}
__attribute__((noinline)) void fn_009ad75e(X86 *RECOMP_CTX c) {
    {   /* 009ad75e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ad75f RET */
}
__attribute__((noinline)) void fn_009ad760(X86 *RECOMP_CTX c) {
    {   /* 009ad760 PUSH 0x40400000 */
        uint32_t v_ = 0x40400000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ad765 PUSH 0xa1858c */
        uint32_t v_ = 0xa1858cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade5d8u;  /* 009ad76a MOV ECX,0xade5d8 */
    {   /* 009ad76f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ad774u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9ad76fu; recomp_jump(c, 0x9ad774u); return;
}
__attribute__((noinline)) void fn_009ad774(X86 *RECOMP_CTX c) {
    {   /* 009ad774 PUSH 0x9e4ad0 */
        uint32_t v_ = 0x9e4ad0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ad779 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ad77eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ad779u; recomp_jump(c, 0x9ad77eu); return;
}
__attribute__((noinline)) void fn_009ad77e(X86 *RECOMP_CTX c) {
    {   /* 009ad77e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ad77f RET */
}
__attribute__((noinline)) void fn_009ad780(X86 *RECOMP_CTX c) {
    {   /* 009ad780 PUSH 0x40e00000 */
        uint32_t v_ = 0x40e00000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ad785 PUSH 0xa185a8 */
        uint32_t v_ = 0xa185a8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade528u;  /* 009ad78a MOV ECX,0xade528 */
    {   /* 009ad78f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ad794u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9ad78fu; recomp_jump(c, 0x9ad794u); return;
}
__attribute__((noinline)) void fn_009ad794(X86 *RECOMP_CTX c) {
    {   /* 009ad794 PUSH 0x9e4ae0 */
        uint32_t v_ = 0x9e4ae0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ad799 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ad79eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ad799u; recomp_jump(c, 0x9ad79eu); return;
}
__attribute__((noinline)) void fn_009ad79e(X86 *RECOMP_CTX c) {
    {   /* 009ad79e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ad79f RET */
}
__attribute__((noinline)) void fn_009ad7a0(X86 *RECOMP_CTX c) {
    {   /* 009ad7a0 PUSH 0x40000000 */
        uint32_t v_ = 0x40000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ad7a5 PUSH 0xa185c0 */
        uint32_t v_ = 0xa185c0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade5e8u;  /* 009ad7aa MOV ECX,0xade5e8 */
    {   /* 009ad7af CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ad7b4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9ad7afu; recomp_jump(c, 0x9ad7b4u); return;
}
__attribute__((noinline)) void fn_009ad7b4(X86 *RECOMP_CTX c) {
    {   /* 009ad7b4 PUSH 0x9e4af0 */
        uint32_t v_ = 0x9e4af0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ad7b9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ad7beu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ad7b9u; recomp_jump(c, 0x9ad7beu); return;
}
__attribute__((noinline)) void fn_009ad7be(X86 *RECOMP_CTX c) {
    {   /* 009ad7be POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ad7bf RET */
}
__attribute__((noinline)) void fn_009ad7c0(X86 *RECOMP_CTX c) {
    {   /* 009ad7c0 PUSH 0x40e00000 */
        uint32_t v_ = 0x40e00000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ad7c5 PUSH 0xa185dc */
        uint32_t v_ = 0xa185dcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade3c0u;  /* 009ad7ca MOV ECX,0xade3c0 */
    {   /* 009ad7cf CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ad7d4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9ad7cfu; recomp_jump(c, 0x9ad7d4u); return;
}
__attribute__((noinline)) void fn_009ad7d4(X86 *RECOMP_CTX c) {
    {   /* 009ad7d4 PUSH 0x9e4b00 */
        uint32_t v_ = 0x9e4b00u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ad7d9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ad7deu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ad7d9u; recomp_jump(c, 0x9ad7deu); return;
}
__attribute__((noinline)) void fn_009ad7de(X86 *RECOMP_CTX c) {
    {   /* 009ad7de POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ad7df RET */
}
__attribute__((noinline)) void fn_009ad7e0(X86 *RECOMP_CTX c) {
    {   /* 009ad7e0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ad7e2 PUSH 0xa185f4 */
        uint32_t v_ = 0xa185f4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade2b8u;  /* 009ad7e7 MOV ECX,0xade2b8 */
    {   /* 009ad7ec CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ad7f1u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9ad7ecu; recomp_jump(c, 0x9ad7f1u); return;
}
__attribute__((noinline)) void fn_009ad7f1(X86 *RECOMP_CTX c) {
    {   /* 009ad7f1 PUSH 0x9e4b10 */
        uint32_t v_ = 0x9e4b10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ad7f6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ad7fbu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ad7f6u; recomp_jump(c, 0x9ad7fbu); return;
}
__attribute__((noinline)) void fn_009ad7fb(X86 *RECOMP_CTX c) {
    {   /* 009ad7fb POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ad7fc RET */
}
__attribute__((noinline)) void fn_009ad800(X86 *RECOMP_CTX c) {
    {   /* 009ad800 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ad802 PUSH 0xa1860c */
        uint32_t v_ = 0xa1860cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade308u;  /* 009ad807 MOV ECX,0xade308 */
    {   /* 009ad80c CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ad811u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x9ad80cu; recomp_jump(c, 0x9ad811u); return;
}
__attribute__((noinline)) void fn_009ad811(X86 *RECOMP_CTX c) {
    {   /* 009ad811 PUSH 0x9e4b20 */
        uint32_t v_ = 0x9e4b20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ad816 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ad81bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ad816u; recomp_jump(c, 0x9ad81bu); return;
}
__attribute__((noinline)) void fn_009ad81b(X86 *RECOMP_CTX c) {
    {   /* 009ad81b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ad81c RET */
}
__attribute__((noinline)) void fn_009ad820(X86 *RECOMP_CTX c) {
    {   /* 009ad820 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ad825 PUSH 0xa1861c */
        uint32_t v_ = 0xa1861cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade6e8u;  /* 009ad82a MOV ECX,0xade6e8 */
    {   /* 009ad82f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ad834u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9ad82fu; recomp_jump(c, 0x9ad834u); return;
}
__attribute__((noinline)) void fn_009ad834(X86 *RECOMP_CTX c) {
    {   /* 009ad834 PUSH 0x9e4b30 */
        uint32_t v_ = 0x9e4b30u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ad839 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ad83eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ad839u; recomp_jump(c, 0x9ad83eu); return;
}
__attribute__((noinline)) void fn_009ad83e(X86 *RECOMP_CTX c) {
    {   /* 009ad83e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ad83f RET */
}
__attribute__((noinline)) void fn_009ad840(X86 *RECOMP_CTX c) {
    {   /* 009ad840 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ad845 PUSH 0xa18630 */
        uint32_t v_ = 0xa18630u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade440u;  /* 009ad84a MOV ECX,0xade440 */
    {   /* 009ad84f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ad854u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9ad84fu; recomp_jump(c, 0x9ad854u); return;
}
__attribute__((noinline)) void fn_009ad854(X86 *RECOMP_CTX c) {
    {   /* 009ad854 PUSH 0x9e4b40 */
        uint32_t v_ = 0x9e4b40u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ad859 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ad85eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ad859u; recomp_jump(c, 0x9ad85eu); return;
}
__attribute__((noinline)) void fn_009ad85e(X86 *RECOMP_CTX c) {
    {   /* 009ad85e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ad85f RET */
}
__attribute__((noinline)) void fn_009ad860(X86 *RECOMP_CTX c) {
    {   /* 009ad860 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ad865 PUSH 0xa18644 */
        uint32_t v_ = 0xa18644u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade4a0u;  /* 009ad86a MOV ECX,0xade4a0 */
    {   /* 009ad86f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ad874u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9ad86fu; recomp_jump(c, 0x9ad874u); return;
}
__attribute__((noinline)) void fn_009ad874(X86 *RECOMP_CTX c) {
    {   /* 009ad874 PUSH 0x9e4b50 */
        uint32_t v_ = 0x9e4b50u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ad879 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ad87eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ad879u; recomp_jump(c, 0x9ad87eu); return;
}
__attribute__((noinline)) void fn_009ad87e(X86 *RECOMP_CTX c) {
    {   /* 009ad87e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ad87f RET */
}
__attribute__((noinline)) void fn_009ad880(X86 *RECOMP_CTX c) {
    {   /* 009ad880 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ad882 PUSH 0xa18658 */
        uint32_t v_ = 0xa18658u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade350u;  /* 009ad887 MOV ECX,0xade350 */
    {   /* 009ad88c CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ad891u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9ad88cu; recomp_jump(c, 0x9ad891u); return;
}
__attribute__((noinline)) void fn_009ad891(X86 *RECOMP_CTX c) {
    {   /* 009ad891 PUSH 0x9e4b60 */
        uint32_t v_ = 0x9e4b60u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ad896 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ad89bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ad896u; recomp_jump(c, 0x9ad89bu); return;
}
__attribute__((noinline)) void fn_009ad89b(X86 *RECOMP_CTX c) {
    {   /* 009ad89b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ad89c RET */
}
__attribute__((noinline)) void fn_009ad8a0(X86 *RECOMP_CTX c) {
    {   /* 009ad8a0 PUSH 0x3f19999a */
        uint32_t v_ = 0x3f19999au;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ad8a5 PUSH 0xa1866c */
        uint32_t v_ = 0xa1866cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade2d0u;  /* 009ad8aa MOV ECX,0xade2d0 */
    {   /* 009ad8af CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ad8b4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9ad8afu; recomp_jump(c, 0x9ad8b4u); return;
}
__attribute__((noinline)) void fn_009ad8b4(X86 *RECOMP_CTX c) {
    {   /* 009ad8b4 PUSH 0x9e4b70 */
        uint32_t v_ = 0x9e4b70u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ad8b9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ad8beu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ad8b9u; recomp_jump(c, 0x9ad8beu); return;
}
__attribute__((noinline)) void fn_009ad8be(X86 *RECOMP_CTX c) {
    {   /* 009ad8be POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ad8bf RET */
}
__attribute__((noinline)) void fn_009ad8c0(X86 *RECOMP_CTX c) {
    {   /* 009ad8c0 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ad8c5 PUSH 0xa18680 */
        uint32_t v_ = 0xa18680u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade420u;  /* 009ad8ca MOV ECX,0xade420 */
    {   /* 009ad8cf CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ad8d4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9ad8cfu; recomp_jump(c, 0x9ad8d4u); return;
}
__attribute__((noinline)) void fn_009ad8d4(X86 *RECOMP_CTX c) {
    {   /* 009ad8d4 PUSH 0x9e4b80 */
        uint32_t v_ = 0x9e4b80u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ad8d9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ad8deu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ad8d9u; recomp_jump(c, 0x9ad8deu); return;
}
__attribute__((noinline)) void fn_009ad8de(X86 *RECOMP_CTX c) {
    {   /* 009ad8de POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ad8df RET */
}
__attribute__((noinline)) void fn_009ad8e0(X86 *RECOMP_CTX c) {
    {   /* 009ad8e0 PUSH 0xc3fa0000 */
        uint32_t v_ = 0xc3fa0000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ad8e5 PUSH 0xa18694 */
        uint32_t v_ = 0xa18694u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade6a0u;  /* 009ad8ea MOV ECX,0xade6a0 */
    {   /* 009ad8ef CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ad8f4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9ad8efu; recomp_jump(c, 0x9ad8f4u); return;
}
__attribute__((noinline)) void fn_009ad8f4(X86 *RECOMP_CTX c) {
    {   /* 009ad8f4 PUSH 0x9e4b90 */
        uint32_t v_ = 0x9e4b90u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ad8f9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ad8feu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ad8f9u; recomp_jump(c, 0x9ad8feu); return;
}
__attribute__((noinline)) void fn_009ad8fe(X86 *RECOMP_CTX c) {
    {   /* 009ad8fe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ad8ff RET */
}
__attribute__((noinline)) void fn_009ad900(X86 *RECOMP_CTX c) {
    {   /* 009ad900 PUSH 0x41200000 */
        uint32_t v_ = 0x41200000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ad905 PUSH 0xa186a8 */
        uint32_t v_ = 0xa186a8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade3f0u;  /* 009ad90a MOV ECX,0xade3f0 */
    {   /* 009ad90f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ad914u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9ad90fu; recomp_jump(c, 0x9ad914u); return;
}
__attribute__((noinline)) void fn_009ad914(X86 *RECOMP_CTX c) {
    {   /* 009ad914 PUSH 0x9e4ba0 */
        uint32_t v_ = 0x9e4ba0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ad919 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ad91eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ad919u; recomp_jump(c, 0x9ad91eu); return;
}
__attribute__((noinline)) void fn_009ad91e(X86 *RECOMP_CTX c) {
    {   /* 009ad91e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ad91f RET */
}
__attribute__((noinline)) void fn_009ad920(X86 *RECOMP_CTX c) {
    {   /* 009ad920 PUSH 0x3fa00000 */
        uint32_t v_ = 0x3fa00000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ad925 PUSH 0xa186c0 */
        uint32_t v_ = 0xa186c0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade6d8u;  /* 009ad92a MOV ECX,0xade6d8 */
    {   /* 009ad92f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ad934u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9ad92fu; recomp_jump(c, 0x9ad934u); return;
}
__attribute__((noinline)) void fn_009ad934(X86 *RECOMP_CTX c) {
    {   /* 009ad934 PUSH 0x9e4bb0 */
        uint32_t v_ = 0x9e4bb0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ad939 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ad93eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ad939u; recomp_jump(c, 0x9ad93eu); return;
}
__attribute__((noinline)) void fn_009ad93e(X86 *RECOMP_CTX c) {
    {   /* 009ad93e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ad93f RET */
}
__attribute__((noinline)) void fn_009ad940(X86 *RECOMP_CTX c) {
    {   /* 009ad940 PUSH 0x3f000000 */
        uint32_t v_ = 0x3f000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ad945 PUSH 0xa186d0 */
        uint32_t v_ = 0xa186d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade3b0u;  /* 009ad94a MOV ECX,0xade3b0 */
    {   /* 009ad94f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ad954u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9ad94fu; recomp_jump(c, 0x9ad954u); return;
}
__attribute__((noinline)) void fn_009ad954(X86 *RECOMP_CTX c) {
    {   /* 009ad954 PUSH 0x9e4bc0 */
        uint32_t v_ = 0x9e4bc0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ad959 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ad95eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ad959u; recomp_jump(c, 0x9ad95eu); return;
}
__attribute__((noinline)) void fn_009ad95e(X86 *RECOMP_CTX c) {
    {   /* 009ad95e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ad95f RET */
}
__attribute__((noinline)) void fn_009ad960(X86 *RECOMP_CTX c) {
    {   /* 009ad960 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ad962 PUSH 0xa186e0 */
        uint32_t v_ = 0xa186e0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade388u;  /* 009ad967 MOV ECX,0xade388 */
    {   /* 009ad96c CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ad971u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x9ad96cu; recomp_jump(c, 0x9ad971u); return;
}
__attribute__((noinline)) void fn_009ad971(X86 *RECOMP_CTX c) {
    {   /* 009ad971 PUSH 0x9e4bd0 */
        uint32_t v_ = 0x9e4bd0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ad976 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ad97bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ad976u; recomp_jump(c, 0x9ad97bu); return;
}
__attribute__((noinline)) void fn_009ad97b(X86 *RECOMP_CTX c) {
    {   /* 009ad97b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ad97c RET */
}
__attribute__((noinline)) void fn_009ad980(X86 *RECOMP_CTX c) {
    {   /* 009ad980 PUSH 0x19 */
        uint32_t v_ = 0x19u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ad982 PUSH 0xa186fc */
        uint32_t v_ = 0xa186fcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade370u;  /* 009ad987 MOV ECX,0xade370 */
    {   /* 009ad98c CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ad991u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x9ad98cu; recomp_jump(c, 0x9ad991u); return;
}
__attribute__((noinline)) void fn_009ad991(X86 *RECOMP_CTX c) {
    {   /* 009ad991 PUSH 0x9e4be0 */
        uint32_t v_ = 0x9e4be0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ad996 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ad99bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ad996u; recomp_jump(c, 0x9ad99bu); return;
}
__attribute__((noinline)) void fn_009ad99b(X86 *RECOMP_CTX c) {
    {   /* 009ad99b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ad99c RET */
}
__attribute__((noinline)) void fn_009ad9a0(X86 *RECOMP_CTX c) {
    {   /* 009ad9a0 PUSH 0x3f000000 */
        uint32_t v_ = 0x3f000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ad9a5 PUSH 0xa18718 */
        uint32_t v_ = 0xa18718u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade2a8u;  /* 009ad9aa MOV ECX,0xade2a8 */
    {   /* 009ad9af CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ad9b4u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9ad9afu; recomp_jump(c, 0x9ad9b4u); return;
}
__attribute__((noinline)) void fn_009ad9b4(X86 *RECOMP_CTX c) {
    {   /* 009ad9b4 PUSH 0x9e4bf0 */
        uint32_t v_ = 0x9e4bf0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ad9b9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ad9beu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ad9b9u; recomp_jump(c, 0x9ad9beu); return;
}
__attribute__((noinline)) void fn_009ad9be(X86 *RECOMP_CTX c) {
    {   /* 009ad9be POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ad9bf RET */
}
__attribute__((noinline)) void fn_009ad9c0(X86 *RECOMP_CTX c) {
    {   /* 009ad9c0 PUSH 0xa18740 */
        uint32_t v_ = 0xa18740u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ad9c5 PUSH 0xa18738 */
        uint32_t v_ = 0xa18738u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadef20u;  /* 009ad9ca MOV ECX,0xadef20 */
    {   /* 009ad9cf CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ad9d4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9ad9cfu; recomp_jump(c, 0x9ad9d4u); return;
}
__attribute__((noinline)) void fn_009ad9d4(X86 *RECOMP_CTX c) {
    {   /* 009ad9d4 PUSH 0x9e4c00 */
        uint32_t v_ = 0x9e4c00u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ad9d9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ad9deu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ad9d9u; recomp_jump(c, 0x9ad9deu); return;
}
__attribute__((noinline)) void fn_009ad9de(X86 *RECOMP_CTX c) {
    {   /* 009ad9de POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ad9df RET */
}
__attribute__((noinline)) void fn_009ad9e0(X86 *RECOMP_CTX c) {
    {   /* 009ad9e0 PUSH 0xa18758 */
        uint32_t v_ = 0xa18758u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ad9e5 PUSH 0xa18744 */
        uint32_t v_ = 0xa18744u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadefa0u;  /* 009ad9ea MOV ECX,0xadefa0 */
    {   /* 009ad9ef CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ad9f4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9ad9efu; recomp_jump(c, 0x9ad9f4u); return;
}
__attribute__((noinline)) void fn_009ad9f4(X86 *RECOMP_CTX c) {
    {   /* 009ad9f4 PUSH 0x9e4c10 */
        uint32_t v_ = 0x9e4c10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ad9f9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ad9feu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ad9f9u; recomp_jump(c, 0x9ad9feu); return;
}
__attribute__((noinline)) void fn_009ad9fe(X86 *RECOMP_CTX c) {
    {   /* 009ad9fe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ad9ff RET */
}
__attribute__((noinline)) void fn_009ada00(X86 *RECOMP_CTX c) {
    {   /* 009ada00 PUSH 0xa1878c */
        uint32_t v_ = 0xa1878cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ada05 PUSH 0xa18778 */
        uint32_t v_ = 0xa18778u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadf1f8u;  /* 009ada0a MOV ECX,0xadf1f8 */
    {   /* 009ada0f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ada14u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9ada0fu; recomp_jump(c, 0x9ada14u); return;
}
__attribute__((noinline)) void fn_009ada14(X86 *RECOMP_CTX c) {
    {   /* 009ada14 PUSH 0x9e4c20 */
        uint32_t v_ = 0x9e4c20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ada19 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ada1eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ada19u; recomp_jump(c, 0x9ada1eu); return;
}
__attribute__((noinline)) void fn_009ada1e(X86 *RECOMP_CTX c) {
    {   /* 009ada1e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ada1f RET */
}
__attribute__((noinline)) void fn_009ada20(X86 *RECOMP_CTX c) {
    {   /* 009ada20 PUSH 0xa187c8 */
        uint32_t v_ = 0xa187c8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ada25 PUSH 0xa187b0 */
        uint32_t v_ = 0xa187b0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadf378u;  /* 009ada2a MOV ECX,0xadf378 */
    {   /* 009ada2f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ada34u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9ada2fu; recomp_jump(c, 0x9ada34u); return;
}
__attribute__((noinline)) void fn_009ada34(X86 *RECOMP_CTX c) {
    {   /* 009ada34 PUSH 0x9e4c30 */
        uint32_t v_ = 0x9e4c30u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ada39 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ada3eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ada39u; recomp_jump(c, 0x9ada3eu); return;
}
__attribute__((noinline)) void fn_009ada3e(X86 *RECOMP_CTX c) {
    {   /* 009ada3e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ada3f RET */
}
__attribute__((noinline)) void fn_009ada40(X86 *RECOMP_CTX c) {
    {   /* 009ada40 PUSH 0xa18800 */
        uint32_t v_ = 0xa18800u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ada45 PUSH 0xa187ec */
        uint32_t v_ = 0xa187ecu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadf290u;  /* 009ada4a MOV ECX,0xadf290 */
    {   /* 009ada4f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ada54u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9ada4fu; recomp_jump(c, 0x9ada54u); return;
}
__attribute__((noinline)) void fn_009ada54(X86 *RECOMP_CTX c) {
    {   /* 009ada54 PUSH 0x9e4c40 */
        uint32_t v_ = 0x9e4c40u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ada59 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ada5eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ada59u; recomp_jump(c, 0x9ada5eu); return;
}
__attribute__((noinline)) void fn_009ada5e(X86 *RECOMP_CTX c) {
    {   /* 009ada5e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ada5f RET */
}
__attribute__((noinline)) void fn_009ada60(X86 *RECOMP_CTX c) {
    {   /* 009ada60 PUSH 0xa18834 */
        uint32_t v_ = 0xa18834u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ada65 PUSH 0xa1881c */
        uint32_t v_ = 0xa1881cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadf040u;  /* 009ada6a MOV ECX,0xadf040 */
    {   /* 009ada6f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ada74u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9ada6fu; recomp_jump(c, 0x9ada74u); return;
}
__attribute__((noinline)) void fn_009ada74(X86 *RECOMP_CTX c) {
    {   /* 009ada74 PUSH 0x9e4c50 */
        uint32_t v_ = 0x9e4c50u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ada79 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ada7eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ada79u; recomp_jump(c, 0x9ada7eu); return;
}
__attribute__((noinline)) void fn_009ada7e(X86 *RECOMP_CTX c) {
    {   /* 009ada7e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ada7f RET */
}
__attribute__((noinline)) void fn_009ada80(X86 *RECOMP_CTX c) {
    {   /* 009ada80 PUSH 0xa18864 */
        uint32_t v_ = 0xa18864u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ada85 PUSH 0xa18854 */
        uint32_t v_ = 0xa18854u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadf468u;  /* 009ada8a MOV ECX,0xadf468 */
    {   /* 009ada8f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ada94u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9ada8fu; recomp_jump(c, 0x9ada94u); return;
}
__attribute__((noinline)) void fn_009ada94(X86 *RECOMP_CTX c) {
    {   /* 009ada94 PUSH 0x9e4c60 */
        uint32_t v_ = 0x9e4c60u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ada99 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ada9eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ada99u; recomp_jump(c, 0x9ada9eu); return;
}
__attribute__((noinline)) void fn_009ada9e(X86 *RECOMP_CTX c) {
    {   /* 009ada9e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ada9f RET */
}
__attribute__((noinline)) void fn_009adaa0(X86 *RECOMP_CTX c) {
    {   /* 009adaa0 PUSH 0xa18884 */
        uint32_t v_ = 0xa18884u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009adaa5 PUSH 0xa18870 */
        uint32_t v_ = 0xa18870u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade828u;  /* 009adaaa MOV ECX,0xade828 */
    {   /* 009adaaf CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9adab4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9adaafu; recomp_jump(c, 0x9adab4u); return;
}
__attribute__((noinline)) void fn_009adab4(X86 *RECOMP_CTX c) {
    {   /* 009adab4 PUSH 0x9e4c70 */
        uint32_t v_ = 0x9e4c70u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009adab9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9adabeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9adab9u; recomp_jump(c, 0x9adabeu); return;
}
__attribute__((noinline)) void fn_009adabe(X86 *RECOMP_CTX c) {
    {   /* 009adabe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009adabf RET */
}
__attribute__((noinline)) void fn_009adac0(X86 *RECOMP_CTX c) {
    {   /* 009adac0 PUSH 0xa188a8 */
        uint32_t v_ = 0xa188a8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009adac5 PUSH 0xa18894 */
        uint32_t v_ = 0xa18894u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadf420u;  /* 009adaca MOV ECX,0xadf420 */
    {   /* 009adacf CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9adad4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9adacfu; recomp_jump(c, 0x9adad4u); return;
}
__attribute__((noinline)) void fn_009adad4(X86 *RECOMP_CTX c) {
    {   /* 009adad4 PUSH 0x9e4c80 */
        uint32_t v_ = 0x9e4c80u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009adad9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9adadeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9adad9u; recomp_jump(c, 0x9adadeu); return;
}
__attribute__((noinline)) void fn_009adade(X86 *RECOMP_CTX c) {
    {   /* 009adade POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009adadf RET */
}
__attribute__((noinline)) void fn_009adae0(X86 *RECOMP_CTX c) {
    {   /* 009adae0 PUSH 0xa188c8 */
        uint32_t v_ = 0xa188c8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009adae5 PUSH 0xa188b8 */
        uint32_t v_ = 0xa188b8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade998u;  /* 009adaea MOV ECX,0xade998 */
    {   /* 009adaef CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9adaf4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9adaefu; recomp_jump(c, 0x9adaf4u); return;
}
__attribute__((noinline)) void fn_009adaf4(X86 *RECOMP_CTX c) {
    {   /* 009adaf4 PUSH 0x9e4c90 */
        uint32_t v_ = 0x9e4c90u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009adaf9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9adafeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9adaf9u; recomp_jump(c, 0x9adafeu); return;
}
__attribute__((noinline)) void fn_009adafe(X86 *RECOMP_CTX c) {
    {   /* 009adafe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009adaff RET */
}
__attribute__((noinline)) void fn_009adb00(X86 *RECOMP_CTX c) {
    {   /* 009adb00 PUSH 0xa188dc */
        uint32_t v_ = 0xa188dcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009adb05 PUSH 0xa188d4 */
        uint32_t v_ = 0xa188d4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade9e8u;  /* 009adb0a MOV ECX,0xade9e8 */
    {   /* 009adb0f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9adb14u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9adb0fu; recomp_jump(c, 0x9adb14u); return;
}
__attribute__((noinline)) void fn_009adb14(X86 *RECOMP_CTX c) {
    {   /* 009adb14 PUSH 0x9e4ca0 */
        uint32_t v_ = 0x9e4ca0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009adb19 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9adb1eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9adb19u; recomp_jump(c, 0x9adb1eu); return;
}
__attribute__((noinline)) void fn_009adb1e(X86 *RECOMP_CTX c) {
    {   /* 009adb1e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009adb1f RET */
}
__attribute__((noinline)) void fn_009adb20(X86 *RECOMP_CTX c) {
    {   /* 009adb20 PUSH 0xa18904 */
        uint32_t v_ = 0xa18904u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009adb25 PUSH 0xa188f8 */
        uint32_t v_ = 0xa188f8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadf610u;  /* 009adb2a MOV ECX,0xadf610 */
    {   /* 009adb2f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9adb34u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9adb2fu; recomp_jump(c, 0x9adb34u); return;
}
__attribute__((noinline)) void fn_009adb34(X86 *RECOMP_CTX c) {
    {   /* 009adb34 PUSH 0x9e4cb0 */
        uint32_t v_ = 0x9e4cb0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009adb39 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9adb3eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9adb39u; recomp_jump(c, 0x9adb3eu); return;
}
__attribute__((noinline)) void fn_009adb3e(X86 *RECOMP_CTX c) {
    {   /* 009adb3e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009adb3f RET */
}
__attribute__((noinline)) void fn_009adb40(X86 *RECOMP_CTX c) {
    {   /* 009adb40 PUSH 0xa1891c */
        uint32_t v_ = 0xa1891cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009adb45 PUSH 0xa18910 */
        uint32_t v_ = 0xa18910u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadeea8u;  /* 009adb4a MOV ECX,0xadeea8 */
    {   /* 009adb4f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9adb54u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9adb4fu; recomp_jump(c, 0x9adb54u); return;
}
__attribute__((noinline)) void fn_009adb54(X86 *RECOMP_CTX c) {
    {   /* 009adb54 PUSH 0x9e4cc0 */
        uint32_t v_ = 0x9e4cc0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009adb59 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9adb5eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9adb59u; recomp_jump(c, 0x9adb5eu); return;
}
__attribute__((noinline)) void fn_009adb5e(X86 *RECOMP_CTX c) {
    {   /* 009adb5e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009adb5f RET */
}
__attribute__((noinline)) void fn_009adb60(X86 *RECOMP_CTX c) {
    {   /* 009adb60 PUSH 0xa18948 */
        uint32_t v_ = 0xa18948u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009adb65 PUSH 0xa18938 */
        uint32_t v_ = 0xa18938u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadf4e8u;  /* 009adb6a MOV ECX,0xadf4e8 */
    {   /* 009adb6f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9adb74u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9adb6fu; recomp_jump(c, 0x9adb74u); return;
}
__attribute__((noinline)) void fn_009adb74(X86 *RECOMP_CTX c) {
    {   /* 009adb74 PUSH 0x9e4cd0 */
        uint32_t v_ = 0x9e4cd0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009adb79 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9adb7eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9adb79u; recomp_jump(c, 0x9adb7eu); return;
}
__attribute__((noinline)) void fn_009adb7e(X86 *RECOMP_CTX c) {
    {   /* 009adb7e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009adb7f RET */
}
__attribute__((noinline)) void fn_009adb80(X86 *RECOMP_CTX c) {
    {   /* 009adb80 PUSH 0xa189f8 */
        uint32_t v_ = 0xa189f8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009adb85 PUSH 0xa189e8 */
        uint32_t v_ = 0xa189e8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadf4d0u;  /* 009adb8a MOV ECX,0xadf4d0 */
    {   /* 009adb8f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9adb94u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9adb8fu; recomp_jump(c, 0x9adb94u); return;
}
__attribute__((noinline)) void fn_009adb94(X86 *RECOMP_CTX c) {
    {   /* 009adb94 PUSH 0x9e4ce0 */
        uint32_t v_ = 0x9e4ce0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009adb99 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9adb9eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9adb99u; recomp_jump(c, 0x9adb9eu); return;
}
__attribute__((noinline)) void fn_009adb9e(X86 *RECOMP_CTX c) {
    {   /* 009adb9e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009adb9f RET */
}
__attribute__((noinline)) void fn_009adba0(X86 *RECOMP_CTX c) {
    {   /* 009adba0 PUSH 0xa18a68 */
        uint32_t v_ = 0xa18a68u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009adba5 PUSH 0xa18a5c */
        uint32_t v_ = 0xa18a5cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadf6f0u;  /* 009adbaa MOV ECX,0xadf6f0 */
    {   /* 009adbaf CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9adbb4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9adbafu; recomp_jump(c, 0x9adbb4u); return;
}
__attribute__((noinline)) void fn_009adbb4(X86 *RECOMP_CTX c) {
    {   /* 009adbb4 PUSH 0x9e4cf0 */
        uint32_t v_ = 0x9e4cf0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009adbb9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9adbbeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9adbb9u; recomp_jump(c, 0x9adbbeu); return;
}
__attribute__((noinline)) void fn_009adbbe(X86 *RECOMP_CTX c) {
    {   /* 009adbbe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009adbbf RET */
}
__attribute__((noinline)) void fn_009adbc0(X86 *RECOMP_CTX c) {
    {   /* 009adbc0 PUSH 0xa18b68 */
        uint32_t v_ = 0xa18b68u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009adbc5 PUSH 0xa18b58 */
        uint32_t v_ = 0xa18b58u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade838u;  /* 009adbca MOV ECX,0xade838 */
    {   /* 009adbcf CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9adbd4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9adbcfu; recomp_jump(c, 0x9adbd4u); return;
}
__attribute__((noinline)) void fn_009adbd4(X86 *RECOMP_CTX c) {
    {   /* 009adbd4 PUSH 0x9e4d00 */
        uint32_t v_ = 0x9e4d00u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009adbd9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9adbdeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9adbd9u; recomp_jump(c, 0x9adbdeu); return;
}
__attribute__((noinline)) void fn_009adbde(X86 *RECOMP_CTX c) {
    {   /* 009adbde POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009adbdf RET */
}
__attribute__((noinline)) void fn_009adbe0(X86 *RECOMP_CTX c) {
    {   /* 009adbe0 PUSH 0xa18c08 */
        uint32_t v_ = 0xa18c08u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009adbe5 PUSH 0xa18bfc */
        uint32_t v_ = 0xa18bfcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadf380u;  /* 009adbea MOV ECX,0xadf380 */
    {   /* 009adbef CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9adbf4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9adbefu; recomp_jump(c, 0x9adbf4u); return;
}
__attribute__((noinline)) void fn_009adbf4(X86 *RECOMP_CTX c) {
    {   /* 009adbf4 PUSH 0x9e4d10 */
        uint32_t v_ = 0x9e4d10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009adbf9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9adbfeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9adbf9u; recomp_jump(c, 0x9adbfeu); return;
}
__attribute__((noinline)) void fn_009adbfe(X86 *RECOMP_CTX c) {
    {   /* 009adbfe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009adbff RET */
}
__attribute__((noinline)) void fn_009adc00(X86 *RECOMP_CTX c) {
    {   /* 009adc00 PUSH 0xa18cc8 */
        uint32_t v_ = 0xa18cc8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009adc05 PUSH 0xa18cbc */
        uint32_t v_ = 0xa18cbcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xaded38u;  /* 009adc0a MOV ECX,0xaded38 */
    {   /* 009adc0f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9adc14u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9adc0fu; recomp_jump(c, 0x9adc14u); return;
}
__attribute__((noinline)) void fn_009adc14(X86 *RECOMP_CTX c) {
    {   /* 009adc14 PUSH 0x9e4d20 */
        uint32_t v_ = 0x9e4d20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009adc19 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9adc1eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9adc19u; recomp_jump(c, 0x9adc1eu); return;
}
__attribute__((noinline)) void fn_009adc1e(X86 *RECOMP_CTX c) {
    {   /* 009adc1e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009adc1f RET */
}
__attribute__((noinline)) void fn_009adc20(X86 *RECOMP_CTX c) {
    {   /* 009adc20 PUSH 0xa18d30 */
        uint32_t v_ = 0xa18d30u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009adc25 PUSH 0xa18d20 */
        uint32_t v_ = 0xa18d20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadf560u;  /* 009adc2a MOV ECX,0xadf560 */
    {   /* 009adc2f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9adc34u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9adc2fu; recomp_jump(c, 0x9adc34u); return;
}
__attribute__((noinline)) void fn_009adc34(X86 *RECOMP_CTX c) {
    {   /* 009adc34 PUSH 0x9e4d30 */
        uint32_t v_ = 0x9e4d30u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009adc39 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9adc3eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9adc39u; recomp_jump(c, 0x9adc3eu); return;
}
__attribute__((noinline)) void fn_009adc3e(X86 *RECOMP_CTX c) {
    {   /* 009adc3e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009adc3f RET */
}
__attribute__((noinline)) void fn_009adc40(X86 *RECOMP_CTX c) {
    {   /* 009adc40 PUSH 0xa18da0 */
        uint32_t v_ = 0xa18da0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009adc45 PUSH 0xa18d94 */
        uint32_t v_ = 0xa18d94u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadeeb8u;  /* 009adc4a MOV ECX,0xadeeb8 */
    {   /* 009adc4f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9adc54u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9adc4fu; recomp_jump(c, 0x9adc54u); return;
}
__attribute__((noinline)) void fn_009adc54(X86 *RECOMP_CTX c) {
    {   /* 009adc54 PUSH 0x9e4d40 */
        uint32_t v_ = 0x9e4d40u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009adc59 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9adc5eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9adc59u; recomp_jump(c, 0x9adc5eu); return;
}
__attribute__((noinline)) void fn_009adc5e(X86 *RECOMP_CTX c) {
    {   /* 009adc5e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009adc5f RET */
}
__attribute__((noinline)) void fn_009adc60(X86 *RECOMP_CTX c) {
    {   /* 009adc60 PUSH 0xa18e48 */
        uint32_t v_ = 0xa18e48u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009adc65 PUSH 0xa18e3c */
        uint32_t v_ = 0xa18e3cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadf528u;  /* 009adc6a MOV ECX,0xadf528 */
    {   /* 009adc6f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9adc74u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9adc6fu; recomp_jump(c, 0x9adc74u); return;
}
__attribute__((noinline)) void fn_009adc74(X86 *RECOMP_CTX c) {
    {   /* 009adc74 PUSH 0x9e4d50 */
        uint32_t v_ = 0x9e4d50u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009adc79 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9adc7eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9adc79u; recomp_jump(c, 0x9adc7eu); return;
}
__attribute__((noinline)) void fn_009adc7e(X86 *RECOMP_CTX c) {
    {   /* 009adc7e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009adc7f RET */
}
__attribute__((noinline)) void fn_009adc80(X86 *RECOMP_CTX c) {
    {   /* 009adc80 PUSH 0xa18ee0 */
        uint32_t v_ = 0xa18ee0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009adc85 PUSH 0xa18ed0 */
        uint32_t v_ = 0xa18ed0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadf0a8u;  /* 009adc8a MOV ECX,0xadf0a8 */
    {   /* 009adc8f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9adc94u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9adc8fu; recomp_jump(c, 0x9adc94u); return;
}
__attribute__((noinline)) void fn_009adc94(X86 *RECOMP_CTX c) {
    {   /* 009adc94 PUSH 0x9e4d60 */
        uint32_t v_ = 0x9e4d60u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009adc99 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9adc9eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9adc99u; recomp_jump(c, 0x9adc9eu); return;
}
__attribute__((noinline)) void fn_009adc9e(X86 *RECOMP_CTX c) {
    {   /* 009adc9e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009adc9f RET */
}
__attribute__((noinline)) void fn_009adca0(X86 *RECOMP_CTX c) {
    {   /* 009adca0 PUSH 0xa18f78 */
        uint32_t v_ = 0xa18f78u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009adca5 PUSH 0xa18f6c */
        uint32_t v_ = 0xa18f6cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade770u;  /* 009adcaa MOV ECX,0xade770 */
    {   /* 009adcaf CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9adcb4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9adcafu; recomp_jump(c, 0x9adcb4u); return;
}
__attribute__((noinline)) void fn_009adcb4(X86 *RECOMP_CTX c) {
    {   /* 009adcb4 PUSH 0x9e4d70 */
        uint32_t v_ = 0x9e4d70u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009adcb9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9adcbeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9adcb9u; recomp_jump(c, 0x9adcbeu); return;
}
__attribute__((noinline)) void fn_009adcbe(X86 *RECOMP_CTX c) {
    {   /* 009adcbe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009adcbf RET */
}
__attribute__((noinline)) void fn_009adcc0(X86 *RECOMP_CTX c) {
    {   /* 009adcc0 PUSH 0xa19020 */
        uint32_t v_ = 0xa19020u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009adcc5 PUSH 0xa19010 */
        uint32_t v_ = 0xa19010u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadf7e0u;  /* 009adcca MOV ECX,0xadf7e0 */
    {   /* 009adccf CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9adcd4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9adccfu; recomp_jump(c, 0x9adcd4u); return;
}
__attribute__((noinline)) void fn_009adcd4(X86 *RECOMP_CTX c) {
    {   /* 009adcd4 PUSH 0x9e4d80 */
        uint32_t v_ = 0x9e4d80u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009adcd9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9adcdeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9adcd9u; recomp_jump(c, 0x9adcdeu); return;
}
__attribute__((noinline)) void fn_009adcde(X86 *RECOMP_CTX c) {
    {   /* 009adcde POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009adcdf RET */
}
__attribute__((noinline)) void fn_009adce0(X86 *RECOMP_CTX c) {
    {   /* 009adce0 PUSH 0xa190c8 */
        uint32_t v_ = 0xa190c8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009adce5 PUSH 0xa190b8 */
        uint32_t v_ = 0xa190b8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadf438u;  /* 009adcea MOV ECX,0xadf438 */
    {   /* 009adcef CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9adcf4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9adcefu; recomp_jump(c, 0x9adcf4u); return;
}
__attribute__((noinline)) void fn_009adcf4(X86 *RECOMP_CTX c) {
    {   /* 009adcf4 PUSH 0x9e4d90 */
        uint32_t v_ = 0x9e4d90u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009adcf9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9adcfeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9adcf9u; recomp_jump(c, 0x9adcfeu); return;
}
__attribute__((noinline)) void fn_009adcfe(X86 *RECOMP_CTX c) {
    {   /* 009adcfe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009adcff RET */
}
__attribute__((noinline)) void fn_009add00(X86 *RECOMP_CTX c) {
    {   /* 009add00 PUSH 0xa19160 */
        uint32_t v_ = 0xa19160u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009add05 PUSH 0xa19154 */
        uint32_t v_ = 0xa19154u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadef40u;  /* 009add0a MOV ECX,0xadef40 */
    {   /* 009add0f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9add14u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9add0fu; recomp_jump(c, 0x9add14u); return;
}
__attribute__((noinline)) void fn_009add14(X86 *RECOMP_CTX c) {
    {   /* 009add14 PUSH 0x9e4da0 */
        uint32_t v_ = 0x9e4da0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009add19 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9add1eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9add19u; recomp_jump(c, 0x9add1eu); return;
}
__attribute__((noinline)) void fn_009add1e(X86 *RECOMP_CTX c) {
    {   /* 009add1e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009add1f RET */
}
__attribute__((noinline)) void fn_009add20(X86 *RECOMP_CTX c) {
    {   /* 009add20 PUSH 0xa19260 */
        uint32_t v_ = 0xa19260u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009add25 PUSH 0xa19250 */
        uint32_t v_ = 0xa19250u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadf028u;  /* 009add2a MOV ECX,0xadf028 */
    {   /* 009add2f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9add34u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9add2fu; recomp_jump(c, 0x9add34u); return;
}
__attribute__((noinline)) void fn_009add34(X86 *RECOMP_CTX c) {
    {   /* 009add34 PUSH 0x9e4db0 */
        uint32_t v_ = 0x9e4db0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009add39 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9add3eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9add39u; recomp_jump(c, 0x9add3eu); return;
}
__attribute__((noinline)) void fn_009add3e(X86 *RECOMP_CTX c) {
    {   /* 009add3e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009add3f RET */
}
__attribute__((noinline)) void fn_009add40(X86 *RECOMP_CTX c) {
    {   /* 009add40 PUSH 0xa19310 */
        uint32_t v_ = 0xa19310u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009add45 PUSH 0xa19304 */
        uint32_t v_ = 0xa19304u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade938u;  /* 009add4a MOV ECX,0xade938 */
    {   /* 009add4f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9add54u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9add4fu; recomp_jump(c, 0x9add54u); return;
}
__attribute__((noinline)) void fn_009add54(X86 *RECOMP_CTX c) {
    {   /* 009add54 PUSH 0x9e4dc0 */
        uint32_t v_ = 0x9e4dc0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009add59 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9add5eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9add59u; recomp_jump(c, 0x9add5eu); return;
}
__attribute__((noinline)) void fn_009add5e(X86 *RECOMP_CTX c) {
    {   /* 009add5e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009add5f RET */
}
__attribute__((noinline)) void fn_009add60(X86 *RECOMP_CTX c) {
    {   /* 009add60 PUSH 0xa19160 */
        uint32_t v_ = 0xa19160u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009add65 PUSH 0xa193a8 */
        uint32_t v_ = 0xa193a8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade970u;  /* 009add6a MOV ECX,0xade970 */
    {   /* 009add6f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9add74u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9add6fu; recomp_jump(c, 0x9add74u); return;
}
__attribute__((noinline)) void fn_009add74(X86 *RECOMP_CTX c) {
    {   /* 009add74 PUSH 0x9e4dd0 */
        uint32_t v_ = 0x9e4dd0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009add79 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9add7eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9add79u; recomp_jump(c, 0x9add7eu); return;
}
__attribute__((noinline)) void fn_009add7e(X86 *RECOMP_CTX c) {
    {   /* 009add7e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009add7f RET */
}
__attribute__((noinline)) void fn_009add80(X86 *RECOMP_CTX c) {
    {   /* 009add80 PUSH 0xa19260 */
        uint32_t v_ = 0xa19260u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009add85 PUSH 0xa193b4 */
        uint32_t v_ = 0xa193b4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadf170u;  /* 009add8a MOV ECX,0xadf170 */
    {   /* 009add8f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9add94u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9add8fu; recomp_jump(c, 0x9add94u); return;
}
__attribute__((noinline)) void fn_009add94(X86 *RECOMP_CTX c) {
    {   /* 009add94 PUSH 0x9e4de0 */
        uint32_t v_ = 0x9e4de0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009add99 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9add9eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9add99u; recomp_jump(c, 0x9add9eu); return;
}
__attribute__((noinline)) void fn_009add9e(X86 *RECOMP_CTX c) {
    {   /* 009add9e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009add9f RET */
}
__attribute__((noinline)) void fn_009adda0(X86 *RECOMP_CTX c) {
    {   /* 009adda0 PUSH 0xa19310 */
        uint32_t v_ = 0xa19310u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009adda5 PUSH 0xa193c0 */
        uint32_t v_ = 0xa193c0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade980u;  /* 009addaa MOV ECX,0xade980 */
    {   /* 009addaf CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9addb4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9addafu; recomp_jump(c, 0x9addb4u); return;
}
__attribute__((noinline)) void fn_009addb4(X86 *RECOMP_CTX c) {
    {   /* 009addb4 PUSH 0x9e4df0 */
        uint32_t v_ = 0x9e4df0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009addb9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9addbeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9addb9u; recomp_jump(c, 0x9addbeu); return;
}
__attribute__((noinline)) void fn_009addbe(X86 *RECOMP_CTX c) {
    {   /* 009addbe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009addbf RET */
}
__attribute__((noinline)) void fn_009addc0(X86 *RECOMP_CTX c) {
    {   /* 009addc0 PUSH 0xa193e0 */
        uint32_t v_ = 0xa193e0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009addc5 PUSH 0xa193cc */
        uint32_t v_ = 0xa193ccu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadeb70u;  /* 009addca MOV ECX,0xadeb70 */
    {   /* 009addcf CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9addd4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9addcfu; recomp_jump(c, 0x9addd4u); return;
}
__attribute__((noinline)) void fn_009addd4(X86 *RECOMP_CTX c) {
    {   /* 009addd4 PUSH 0x9e4e00 */
        uint32_t v_ = 0x9e4e00u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009addd9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9adddeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9addd9u; recomp_jump(c, 0x9adddeu); return;
}
__attribute__((noinline)) void fn_009addde(X86 *RECOMP_CTX c) {
    {   /* 009addde POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009adddf RET */
}
__attribute__((noinline)) void fn_009adde0(X86 *RECOMP_CTX c) {
    {   /* 009adde0 PUSH 0xa19478 */
        uint32_t v_ = 0xa19478u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009adde5 PUSH 0xa19460 */
        uint32_t v_ = 0xa19460u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadf428u;  /* 009addea MOV ECX,0xadf428 */
    {   /* 009addef CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9addf4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9addefu; recomp_jump(c, 0x9addf4u); return;
}
__attribute__((noinline)) void fn_009addf4(X86 *RECOMP_CTX c) {
    {   /* 009addf4 PUSH 0x9e4e10 */
        uint32_t v_ = 0x9e4e10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009addf9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9addfeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9addf9u; recomp_jump(c, 0x9addfeu); return;
}
__attribute__((noinline)) void fn_009addfe(X86 *RECOMP_CTX c) {
    {   /* 009addfe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009addff RET */
}
__attribute__((noinline)) void fn_009ade00(X86 *RECOMP_CTX c) {
    {   /* 009ade00 PUSH 0xa194d4 */
        uint32_t v_ = 0xa194d4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ade05 PUSH 0xa194c4 */
        uint32_t v_ = 0xa194c4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadf1e8u;  /* 009ade0a MOV ECX,0xadf1e8 */
    {   /* 009ade0f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ade14u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9ade0fu; recomp_jump(c, 0x9ade14u); return;
}
__attribute__((noinline)) void fn_009ade14(X86 *RECOMP_CTX c) {
    {   /* 009ade14 PUSH 0x9e4e20 */
        uint32_t v_ = 0x9e4e20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ade19 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ade1eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ade19u; recomp_jump(c, 0x9ade1eu); return;
}
__attribute__((noinline)) void fn_009ade1e(X86 *RECOMP_CTX c) {
    {   /* 009ade1e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ade1f RET */
}
__attribute__((noinline)) void fn_009ade20(X86 *RECOMP_CTX c) {
    {   /* 009ade20 PUSH 0xa194f4 */
        uint32_t v_ = 0xa194f4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ade25 PUSH 0xa194e4 */
        uint32_t v_ = 0xa194e4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade788u;  /* 009ade2a MOV ECX,0xade788 */
    {   /* 009ade2f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ade34u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9ade2fu; recomp_jump(c, 0x9ade34u); return;
}
__attribute__((noinline)) void fn_009ade34(X86 *RECOMP_CTX c) {
    {   /* 009ade34 PUSH 0x9e4e30 */
        uint32_t v_ = 0x9e4e30u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ade39 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ade3eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ade39u; recomp_jump(c, 0x9ade3eu); return;
}
__attribute__((noinline)) void fn_009ade3e(X86 *RECOMP_CTX c) {
    {   /* 009ade3e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ade3f RET */
}
__attribute__((noinline)) void fn_009ade40(X86 *RECOMP_CTX c) {
    {   /* 009ade40 PUSH 0xa19510 */
        uint32_t v_ = 0xa19510u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ade45 PUSH 0xa19504 */
        uint32_t v_ = 0xa19504u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadf820u;  /* 009ade4a MOV ECX,0xadf820 */
    {   /* 009ade4f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ade54u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9ade4fu; recomp_jump(c, 0x9ade54u); return;
}
__attribute__((noinline)) void fn_009ade54(X86 *RECOMP_CTX c) {
    {   /* 009ade54 PUSH 0x9e4e40 */
        uint32_t v_ = 0x9e4e40u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ade59 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ade5eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ade59u; recomp_jump(c, 0x9ade5eu); return;
}
__attribute__((noinline)) void fn_009ade5e(X86 *RECOMP_CTX c) {
    {   /* 009ade5e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ade5f RET */
}
__attribute__((noinline)) void fn_009ade60(X86 *RECOMP_CTX c) {
    {   /* 009ade60 PUSH 0xa19560 */
        uint32_t v_ = 0xa19560u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ade65 PUSH 0xa19548 */
        uint32_t v_ = 0xa19548u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade840u;  /* 009ade6a MOV ECX,0xade840 */
    {   /* 009ade6f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ade74u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9ade6fu; recomp_jump(c, 0x9ade74u); return;
}
__attribute__((noinline)) void fn_009ade74(X86 *RECOMP_CTX c) {
    {   /* 009ade74 PUSH 0x9e4e50 */
        uint32_t v_ = 0x9e4e50u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ade79 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ade7eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ade79u; recomp_jump(c, 0x9ade7eu); return;
}
__attribute__((noinline)) void fn_009ade7e(X86 *RECOMP_CTX c) {
    {   /* 009ade7e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ade7f RET */
}
__attribute__((noinline)) void fn_009ade80(X86 *RECOMP_CTX c) {
    {   /* 009ade80 PUSH 0xa195c4 */
        uint32_t v_ = 0xa195c4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ade85 PUSH 0xa195b0 */
        uint32_t v_ = 0xa195b0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadf850u;  /* 009ade8a MOV ECX,0xadf850 */
    {   /* 009ade8f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ade94u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9ade8fu; recomp_jump(c, 0x9ade94u); return;
}
__attribute__((noinline)) void fn_009ade94(X86 *RECOMP_CTX c) {
    {   /* 009ade94 PUSH 0x9e4e60 */
        uint32_t v_ = 0x9e4e60u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ade99 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ade9eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ade99u; recomp_jump(c, 0x9ade9eu); return;
}
__attribute__((noinline)) void fn_009ade9e(X86 *RECOMP_CTX c) {
    {   /* 009ade9e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ade9f RET */
}
__attribute__((noinline)) void fn_009adea0(X86 *RECOMP_CTX c) {
    {   /* 009adea0 PUSH 0xa195e8 */
        uint32_t v_ = 0xa195e8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009adea5 PUSH 0xa195dc */
        uint32_t v_ = 0xa195dcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade7d0u;  /* 009adeaa MOV ECX,0xade7d0 */
    {   /* 009adeaf CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9adeb4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9adeafu; recomp_jump(c, 0x9adeb4u); return;
}
__attribute__((noinline)) void fn_009adeb4(X86 *RECOMP_CTX c) {
    {   /* 009adeb4 PUSH 0x9e4e70 */
        uint32_t v_ = 0x9e4e70u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009adeb9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9adebeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9adeb9u; recomp_jump(c, 0x9adebeu); return;
}
__attribute__((noinline)) void fn_009adebe(X86 *RECOMP_CTX c) {
    {   /* 009adebe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009adebf RET */
}
__attribute__((noinline)) void fn_009adec0(X86 *RECOMP_CTX c) {
    {   /* 009adec0 PUSH 0xa19608 */
        uint32_t v_ = 0xa19608u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009adec5 PUSH 0xa195f0 */
        uint32_t v_ = 0xa195f0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade930u;  /* 009adeca MOV ECX,0xade930 */
    {   /* 009adecf CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aded4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9adecfu; recomp_jump(c, 0x9aded4u); return;
}
__attribute__((noinline)) void fn_009aded4(X86 *RECOMP_CTX c) {
    {   /* 009aded4 PUSH 0x9e4e80 */
        uint32_t v_ = 0x9e4e80u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aded9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9adedeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aded9u; recomp_jump(c, 0x9adedeu); return;
}
__attribute__((noinline)) void fn_009adede(X86 *RECOMP_CTX c) {
    {   /* 009adede POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009adedf RET */
}
__attribute__((noinline)) void fn_009adee0(X86 *RECOMP_CTX c) {
    {   /* 009adee0 PUSH 0xa19630 */
        uint32_t v_ = 0xa19630u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009adee5 PUSH 0xa1961c */
        uint32_t v_ = 0xa1961cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadea98u;  /* 009adeea MOV ECX,0xadea98 */
    {   /* 009adeef CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9adef4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9adeefu; recomp_jump(c, 0x9adef4u); return;
}
__attribute__((noinline)) void fn_009adef4(X86 *RECOMP_CTX c) {
    {   /* 009adef4 PUSH 0x9e4e90 */
        uint32_t v_ = 0x9e4e90u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009adef9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9adefeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9adef9u; recomp_jump(c, 0x9adefeu); return;
}
__attribute__((noinline)) void fn_009adefe(X86 *RECOMP_CTX c) {
    {   /* 009adefe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009adeff RET */
}
__attribute__((noinline)) void fn_009adf00(X86 *RECOMP_CTX c) {
    {   /* 009adf00 PUSH 0xa19690 */
        uint32_t v_ = 0xa19690u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009adf05 PUSH 0xa1967c */
        uint32_t v_ = 0xa1967cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadf8e8u;  /* 009adf0a MOV ECX,0xadf8e8 */
    {   /* 009adf0f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9adf14u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9adf0fu; recomp_jump(c, 0x9adf14u); return;
}
__attribute__((noinline)) void fn_009adf14(X86 *RECOMP_CTX c) {
    {   /* 009adf14 PUSH 0x9e4ea0 */
        uint32_t v_ = 0x9e4ea0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009adf19 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9adf1eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9adf19u; recomp_jump(c, 0x9adf1eu); return;
}
__attribute__((noinline)) void fn_009adf1e(X86 *RECOMP_CTX c) {
    {   /* 009adf1e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009adf1f RET */
}
__attribute__((noinline)) void fn_009adf20(X86 *RECOMP_CTX c) {
    {   /* 009adf20 PUSH 0xa196ac */
        uint32_t v_ = 0xa196acu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009adf25 PUSH 0xa196a0 */
        uint32_t v_ = 0xa196a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadf310u;  /* 009adf2a MOV ECX,0xadf310 */
    {   /* 009adf2f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9adf34u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9adf2fu; recomp_jump(c, 0x9adf34u); return;
}
__attribute__((noinline)) void fn_009adf34(X86 *RECOMP_CTX c) {
    {   /* 009adf34 PUSH 0x9e4eb0 */
        uint32_t v_ = 0x9e4eb0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009adf39 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9adf3eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9adf39u; recomp_jump(c, 0x9adf3eu); return;
}
__attribute__((noinline)) void fn_009adf3e(X86 *RECOMP_CTX c) {
    {   /* 009adf3e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009adf3f RET */
}
__attribute__((noinline)) void fn_009adf40(X86 *RECOMP_CTX c) {
    {   /* 009adf40 PUSH 0xa196c0 */
        uint32_t v_ = 0xa196c0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009adf45 PUSH 0xa196b4 */
        uint32_t v_ = 0xa196b4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadecc0u;  /* 009adf4a MOV ECX,0xadecc0 */
    {   /* 009adf4f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9adf54u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9adf4fu; recomp_jump(c, 0x9adf54u); return;
}
__attribute__((noinline)) void fn_009adf54(X86 *RECOMP_CTX c) {
    {   /* 009adf54 PUSH 0x9e4ec0 */
        uint32_t v_ = 0x9e4ec0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009adf59 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9adf5eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9adf59u; recomp_jump(c, 0x9adf5eu); return;
}
__attribute__((noinline)) void fn_009adf5e(X86 *RECOMP_CTX c) {
    {   /* 009adf5e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009adf5f RET */
}
__attribute__((noinline)) void fn_009adf60(X86 *RECOMP_CTX c) {
    {   /* 009adf60 PUSH 0xa196d4 */
        uint32_t v_ = 0xa196d4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009adf65 PUSH 0xa196c8 */
        uint32_t v_ = 0xa196c8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadef68u;  /* 009adf6a MOV ECX,0xadef68 */
    {   /* 009adf6f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9adf74u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9adf6fu; recomp_jump(c, 0x9adf74u); return;
}
__attribute__((noinline)) void fn_009adf74(X86 *RECOMP_CTX c) {
    {   /* 009adf74 PUSH 0x9e4ed0 */
        uint32_t v_ = 0x9e4ed0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009adf79 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9adf7eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9adf79u; recomp_jump(c, 0x9adf7eu); return;
}
__attribute__((noinline)) void fn_009adf7e(X86 *RECOMP_CTX c) {
    {   /* 009adf7e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009adf7f RET */
}
__attribute__((noinline)) void fn_009adf80(X86 *RECOMP_CTX c) {
    {   /* 009adf80 PUSH 0xa196ec */
        uint32_t v_ = 0xa196ecu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009adf85 PUSH 0xa196dc */
        uint32_t v_ = 0xa196dcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadf990u;  /* 009adf8a MOV ECX,0xadf990 */
    {   /* 009adf8f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9adf94u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9adf8fu; recomp_jump(c, 0x9adf94u); return;
}
__attribute__((noinline)) void fn_009adf94(X86 *RECOMP_CTX c) {
    {   /* 009adf94 PUSH 0x9e4ee0 */
        uint32_t v_ = 0x9e4ee0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009adf99 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9adf9eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9adf99u; recomp_jump(c, 0x9adf9eu); return;
}
__attribute__((noinline)) void fn_009adf9e(X86 *RECOMP_CTX c) {
    {   /* 009adf9e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009adf9f RET */
}
__attribute__((noinline)) void fn_009adfa0(X86 *RECOMP_CTX c) {
    {   /* 009adfa0 PUSH 0xa19708 */
        uint32_t v_ = 0xa19708u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009adfa5 PUSH 0xa196f8 */
        uint32_t v_ = 0xa196f8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadf670u;  /* 009adfaa MOV ECX,0xadf670 */
    {   /* 009adfaf CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9adfb4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9adfafu; recomp_jump(c, 0x9adfb4u); return;
}
__attribute__((noinline)) void fn_009adfb4(X86 *RECOMP_CTX c) {
    {   /* 009adfb4 PUSH 0x9e4ef0 */
        uint32_t v_ = 0x9e4ef0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009adfb9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9adfbeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9adfb9u; recomp_jump(c, 0x9adfbeu); return;
}
__attribute__((noinline)) void fn_009adfbe(X86 *RECOMP_CTX c) {
    {   /* 009adfbe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009adfbf RET */
}
__attribute__((noinline)) void fn_009adfc0(X86 *RECOMP_CTX c) {
    {   /* 009adfc0 PUSH 0xa19730 */
        uint32_t v_ = 0xa19730u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009adfc5 PUSH 0xa1971c */
        uint32_t v_ = 0xa1971cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadebb8u;  /* 009adfca MOV ECX,0xadebb8 */
    {   /* 009adfcf CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9adfd4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9adfcfu; recomp_jump(c, 0x9adfd4u); return;
}
__attribute__((noinline)) void fn_009adfd4(X86 *RECOMP_CTX c) {
    {   /* 009adfd4 PUSH 0x9e4f00 */
        uint32_t v_ = 0x9e4f00u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009adfd9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9adfdeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9adfd9u; recomp_jump(c, 0x9adfdeu); return;
}
__attribute__((noinline)) void fn_009adfde(X86 *RECOMP_CTX c) {
    {   /* 009adfde POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009adfdf RET */
}
__attribute__((noinline)) void fn_009adfe0(X86 *RECOMP_CTX c) {
    {   /* 009adfe0 PUSH 0xa19754 */
        uint32_t v_ = 0xa19754u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009adfe5 PUSH 0xa19740 */
        uint32_t v_ = 0xa19740u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadec90u;  /* 009adfea MOV ECX,0xadec90 */
    {   /* 009adfef CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9adff4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9adfefu; recomp_jump(c, 0x9adff4u); return;
}
__attribute__((noinline)) void fn_009adff4(X86 *RECOMP_CTX c) {
    {   /* 009adff4 PUSH 0x9e4f10 */
        uint32_t v_ = 0x9e4f10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009adff9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9adffeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9adff9u; recomp_jump(c, 0x9adffeu); return;
}
__attribute__((noinline)) void fn_009adffe(X86 *RECOMP_CTX c) {
    {   /* 009adffe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009adfff RET */
}
__attribute__((noinline)) void fn_009ae000(X86 *RECOMP_CTX c) {
    {   /* 009ae000 PUSH 0xa19778 */
        uint32_t v_ = 0xa19778u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ae005 PUSH 0xa19764 */
        uint32_t v_ = 0xa19764u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadea18u;  /* 009ae00a MOV ECX,0xadea18 */
    {   /* 009ae00f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ae014u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9ae00fu; recomp_jump(c, 0x9ae014u); return;
}
__attribute__((noinline)) void fn_009ae014(X86 *RECOMP_CTX c) {
    {   /* 009ae014 PUSH 0x9e4f20 */
        uint32_t v_ = 0x9e4f20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ae019 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ae01eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ae019u; recomp_jump(c, 0x9ae01eu); return;
}
__attribute__((noinline)) void fn_009ae01e(X86 *RECOMP_CTX c) {
    {   /* 009ae01e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ae01f RET */
}
__attribute__((noinline)) void fn_009ae020(X86 *RECOMP_CTX c) {
    {   /* 009ae020 PUSH 0xa197a8 */
        uint32_t v_ = 0xa197a8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ae025 PUSH 0xa19794 */
        uint32_t v_ = 0xa19794u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadede0u;  /* 009ae02a MOV ECX,0xadede0 */
    {   /* 009ae02f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ae034u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9ae02fu; recomp_jump(c, 0x9ae034u); return;
}
__attribute__((noinline)) void fn_009ae034(X86 *RECOMP_CTX c) {
    {   /* 009ae034 PUSH 0x9e4f30 */
        uint32_t v_ = 0x9e4f30u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ae039 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ae03eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ae039u; recomp_jump(c, 0x9ae03eu); return;
}
__attribute__((noinline)) void fn_009ae03e(X86 *RECOMP_CTX c) {
    {   /* 009ae03e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ae03f RET */
}
__attribute__((noinline)) void fn_009ae040(X86 *RECOMP_CTX c) {
    {   /* 009ae040 PUSH 0xa197cc */
        uint32_t v_ = 0xa197ccu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ae045 PUSH 0xa197bc */
        uint32_t v_ = 0xa197bcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadee88u;  /* 009ae04a MOV ECX,0xadee88 */
    {   /* 009ae04f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ae054u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9ae04fu; recomp_jump(c, 0x9ae054u); return;
}
__attribute__((noinline)) void fn_009ae054(X86 *RECOMP_CTX c) {
    {   /* 009ae054 PUSH 0x9e4f40 */
        uint32_t v_ = 0x9e4f40u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ae059 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ae05eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ae059u; recomp_jump(c, 0x9ae05eu); return;
}
__attribute__((noinline)) void fn_009ae05e(X86 *RECOMP_CTX c) {
    {   /* 009ae05e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ae05f RET */
}
__attribute__((noinline)) void fn_009ae060(X86 *RECOMP_CTX c) {
    {   /* 009ae060 PUSH 0xa197ec */
        uint32_t v_ = 0xa197ecu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ae065 PUSH 0xa197dc */
        uint32_t v_ = 0xa197dcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadeff0u;  /* 009ae06a MOV ECX,0xadeff0 */
    {   /* 009ae06f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ae074u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9ae06fu; recomp_jump(c, 0x9ae074u); return;
}
__attribute__((noinline)) void fn_009ae074(X86 *RECOMP_CTX c) {
    {   /* 009ae074 PUSH 0x9e4f50 */
        uint32_t v_ = 0x9e4f50u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ae079 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ae07eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ae079u; recomp_jump(c, 0x9ae07eu); return;
}
__attribute__((noinline)) void fn_009ae07e(X86 *RECOMP_CTX c) {
    {   /* 009ae07e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ae07f RET */
}
__attribute__((noinline)) void fn_009ae080(X86 *RECOMP_CTX c) {
    {   /* 009ae080 PUSH 0xa19810 */
        uint32_t v_ = 0xa19810u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ae085 PUSH 0xa197fc */
        uint32_t v_ = 0xa197fcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadeaa8u;  /* 009ae08a MOV ECX,0xadeaa8 */
    {   /* 009ae08f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ae094u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9ae08fu; recomp_jump(c, 0x9ae094u); return;
}
__attribute__((noinline)) void fn_009ae094(X86 *RECOMP_CTX c) {
    {   /* 009ae094 PUSH 0x9e4f60 */
        uint32_t v_ = 0x9e4f60u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ae099 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ae09eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ae099u; recomp_jump(c, 0x9ae09eu); return;
}
__attribute__((noinline)) void fn_009ae09e(X86 *RECOMP_CTX c) {
    {   /* 009ae09e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ae09f RET */
}
__attribute__((noinline)) void fn_009ae0a0(X86 *RECOMP_CTX c) {
    {   /* 009ae0a0 PUSH 0xa19834 */
        uint32_t v_ = 0xa19834u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ae0a5 PUSH 0xa19820 */
        uint32_t v_ = 0xa19820u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadf5e0u;  /* 009ae0aa MOV ECX,0xadf5e0 */
    {   /* 009ae0af CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ae0b4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9ae0afu; recomp_jump(c, 0x9ae0b4u); return;
}
__attribute__((noinline)) void fn_009ae0b4(X86 *RECOMP_CTX c) {
    {   /* 009ae0b4 PUSH 0x9e4f70 */
        uint32_t v_ = 0x9e4f70u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ae0b9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ae0beu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ae0b9u; recomp_jump(c, 0x9ae0beu); return;
}
__attribute__((noinline)) void fn_009ae0be(X86 *RECOMP_CTX c) {
    {   /* 009ae0be POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ae0bf RET */
}
__attribute__((noinline)) void fn_009ae0c0(X86 *RECOMP_CTX c) {
    {   /* 009ae0c0 PUSH 0xa19858 */
        uint32_t v_ = 0xa19858u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ae0c5 PUSH 0xa19840 */
        uint32_t v_ = 0xa19840u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xaded90u;  /* 009ae0ca MOV ECX,0xaded90 */
    {   /* 009ae0cf CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ae0d4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9ae0cfu; recomp_jump(c, 0x9ae0d4u); return;
}
__attribute__((noinline)) void fn_009ae0d4(X86 *RECOMP_CTX c) {
    {   /* 009ae0d4 PUSH 0x9e4f80 */
        uint32_t v_ = 0x9e4f80u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ae0d9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ae0deu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ae0d9u; recomp_jump(c, 0x9ae0deu); return;
}
__attribute__((noinline)) void fn_009ae0de(X86 *RECOMP_CTX c) {
    {   /* 009ae0de POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ae0df RET */
}
__attribute__((noinline)) void fn_009ae0e0(X86 *RECOMP_CTX c) {
    {   /* 009ae0e0 PUSH 0xa19884 */
        uint32_t v_ = 0xa19884u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ae0e5 PUSH 0xa19870 */
        uint32_t v_ = 0xa19870u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade8a0u;  /* 009ae0ea MOV ECX,0xade8a0 */
    {   /* 009ae0ef CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ae0f4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9ae0efu; recomp_jump(c, 0x9ae0f4u); return;
}
__attribute__((noinline)) void fn_009ae0f4(X86 *RECOMP_CTX c) {
    {   /* 009ae0f4 PUSH 0x9e4f90 */
        uint32_t v_ = 0x9e4f90u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ae0f9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ae0feu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ae0f9u; recomp_jump(c, 0x9ae0feu); return;
}
__attribute__((noinline)) void fn_009ae0fe(X86 *RECOMP_CTX c) {
    {   /* 009ae0fe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ae0ff RET */
}
__attribute__((noinline)) void fn_009ae100(X86 *RECOMP_CTX c) {
    {   /* 009ae100 PUSH 0xa198b0 */
        uint32_t v_ = 0xa198b0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ae105 PUSH 0xa19898 */
        uint32_t v_ = 0xa19898u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadeb00u;  /* 009ae10a MOV ECX,0xadeb00 */
    {   /* 009ae10f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ae114u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9ae10fu; recomp_jump(c, 0x9ae114u); return;
}
__attribute__((noinline)) void fn_009ae114(X86 *RECOMP_CTX c) {
    {   /* 009ae114 PUSH 0x9e4fa0 */
        uint32_t v_ = 0x9e4fa0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ae119 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ae11eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ae119u; recomp_jump(c, 0x9ae11eu); return;
}
__attribute__((noinline)) void fn_009ae11e(X86 *RECOMP_CTX c) {
    {   /* 009ae11e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ae11f RET */
}
__attribute__((noinline)) void fn_009ae120(X86 *RECOMP_CTX c) {
    {   /* 009ae120 PUSH 0xa198dc */
        uint32_t v_ = 0xa198dcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ae125 PUSH 0xa198c0 */
        uint32_t v_ = 0xa198c0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadf738u;  /* 009ae12a MOV ECX,0xadf738 */
    {   /* 009ae12f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ae134u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9ae12fu; recomp_jump(c, 0x9ae134u); return;
}
__attribute__((noinline)) void fn_009ae134(X86 *RECOMP_CTX c) {
    {   /* 009ae134 PUSH 0x9e4fb0 */
        uint32_t v_ = 0x9e4fb0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ae139 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ae13eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ae139u; recomp_jump(c, 0x9ae13eu); return;
}
__attribute__((noinline)) void fn_009ae13e(X86 *RECOMP_CTX c) {
    {   /* 009ae13e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ae13f RET */
}
__attribute__((noinline)) void fn_009ae140(X86 *RECOMP_CTX c) {
    {   /* 009ae140 PUSH 0xa19904 */
        uint32_t v_ = 0xa19904u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ae145 PUSH 0xa198f0 */
        uint32_t v_ = 0xa198f0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadf5b8u;  /* 009ae14a MOV ECX,0xadf5b8 */
    {   /* 009ae14f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ae154u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9ae14fu; recomp_jump(c, 0x9ae154u); return;
}
__attribute__((noinline)) void fn_009ae154(X86 *RECOMP_CTX c) {
    {   /* 009ae154 PUSH 0x9e4fc0 */
        uint32_t v_ = 0x9e4fc0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ae159 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ae15eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ae159u; recomp_jump(c, 0x9ae15eu); return;
}
__attribute__((noinline)) void fn_009ae15e(X86 *RECOMP_CTX c) {
    {   /* 009ae15e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ae15f RET */
}
__attribute__((noinline)) void fn_009ae160(X86 *RECOMP_CTX c) {
    {   /* 009ae160 PUSH 0xa19928 */
        uint32_t v_ = 0xa19928u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ae165 PUSH 0xa19914 */
        uint32_t v_ = 0xa19914u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadf060u;  /* 009ae16a MOV ECX,0xadf060 */
    {   /* 009ae16f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ae174u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9ae16fu; recomp_jump(c, 0x9ae174u); return;
}
__attribute__((noinline)) void fn_009ae174(X86 *RECOMP_CTX c) {
    {   /* 009ae174 PUSH 0x9e4fd0 */
        uint32_t v_ = 0x9e4fd0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ae179 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ae17eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ae179u; recomp_jump(c, 0x9ae17eu); return;
}
__attribute__((noinline)) void fn_009ae17e(X86 *RECOMP_CTX c) {
    {   /* 009ae17e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ae17f RET */
}
__attribute__((noinline)) void fn_009ae180(X86 *RECOMP_CTX c) {
    {   /* 009ae180 PUSH 0xa1994c */
        uint32_t v_ = 0xa1994cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ae185 PUSH 0xa19938 */
        uint32_t v_ = 0xa19938u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade988u;  /* 009ae18a MOV ECX,0xade988 */
    {   /* 009ae18f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ae194u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9ae18fu; recomp_jump(c, 0x9ae194u); return;
}
__attribute__((noinline)) void fn_009ae194(X86 *RECOMP_CTX c) {
    {   /* 009ae194 PUSH 0x9e4fe0 */
        uint32_t v_ = 0x9e4fe0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ae199 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ae19eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ae199u; recomp_jump(c, 0x9ae19eu); return;
}
__attribute__((noinline)) void fn_009ae19e(X86 *RECOMP_CTX c) {
    {   /* 009ae19e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ae19f RET */
}
__attribute__((noinline)) void fn_009ae1a0(X86 *RECOMP_CTX c) {
    {   /* 009ae1a0 PUSH 0xa19974 */
        uint32_t v_ = 0xa19974u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ae1a5 PUSH 0xa1995c */
        uint32_t v_ = 0xa1995cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadedf0u;  /* 009ae1aa MOV ECX,0xadedf0 */
    {   /* 009ae1af CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ae1b4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9ae1afu; recomp_jump(c, 0x9ae1b4u); return;
}
__attribute__((noinline)) void fn_009ae1b4(X86 *RECOMP_CTX c) {
    {   /* 009ae1b4 PUSH 0x9e4ff0 */
        uint32_t v_ = 0x9e4ff0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ae1b9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ae1beu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ae1b9u; recomp_jump(c, 0x9ae1beu); return;
}
__attribute__((noinline)) void fn_009ae1be(X86 *RECOMP_CTX c) {
    {   /* 009ae1be POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ae1bf RET */
}
__attribute__((noinline)) void fn_009ae1c0(X86 *RECOMP_CTX c) {
    {   /* 009ae1c0 PUSH 0xa199a0 */
        uint32_t v_ = 0xa199a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ae1c5 PUSH 0xa19988 */
        uint32_t v_ = 0xa19988u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadf3f8u;  /* 009ae1ca MOV ECX,0xadf3f8 */
    {   /* 009ae1cf CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ae1d4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9ae1cfu; recomp_jump(c, 0x9ae1d4u); return;
}
__attribute__((noinline)) void fn_009ae1d4(X86 *RECOMP_CTX c) {
    {   /* 009ae1d4 PUSH 0x9e5000 */
        uint32_t v_ = 0x9e5000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ae1d9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ae1deu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ae1d9u; recomp_jump(c, 0x9ae1deu); return;
}
__attribute__((noinline)) void fn_009ae1de(X86 *RECOMP_CTX c) {
    {   /* 009ae1de POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ae1df RET */
}
__attribute__((noinline)) void fn_009ae1e0(X86 *RECOMP_CTX c) {
    {   /* 009ae1e0 PUSH 0xa199c8 */
        uint32_t v_ = 0xa199c8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ae1e5 PUSH 0xa199b4 */
        uint32_t v_ = 0xa199b4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadf440u;  /* 009ae1ea MOV ECX,0xadf440 */
    {   /* 009ae1ef CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ae1f4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9ae1efu; recomp_jump(c, 0x9ae1f4u); return;
}
__attribute__((noinline)) void fn_009ae1f4(X86 *RECOMP_CTX c) {
    {   /* 009ae1f4 PUSH 0x9e5010 */
        uint32_t v_ = 0x9e5010u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ae1f9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ae1feu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ae1f9u; recomp_jump(c, 0x9ae1feu); return;
}
__attribute__((noinline)) void fn_009ae1fe(X86 *RECOMP_CTX c) {
    {   /* 009ae1fe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ae1ff RET */
}
__attribute__((noinline)) void fn_009ae200(X86 *RECOMP_CTX c) {
    {   /* 009ae200 PUSH 0xa199ec */
        uint32_t v_ = 0xa199ecu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ae205 PUSH 0xa199d8 */
        uint32_t v_ = 0xa199d8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade9b0u;  /* 009ae20a MOV ECX,0xade9b0 */
    {   /* 009ae20f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ae214u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9ae20fu; recomp_jump(c, 0x9ae214u); return;
}
__attribute__((noinline)) void fn_009ae214(X86 *RECOMP_CTX c) {
    {   /* 009ae214 PUSH 0x9e5020 */
        uint32_t v_ = 0x9e5020u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ae219 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ae21eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ae219u; recomp_jump(c, 0x9ae21eu); return;
}
__attribute__((noinline)) void fn_009ae21e(X86 *RECOMP_CTX c) {
    {   /* 009ae21e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ae21f RET */
}
__attribute__((noinline)) void fn_009ae220(X86 *RECOMP_CTX c) {
    {   /* 009ae220 PUSH 0xa19a14 */
        uint32_t v_ = 0xa19a14u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ae225 PUSH 0xa199fc */
        uint32_t v_ = 0xa199fcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadf1a0u;  /* 009ae22a MOV ECX,0xadf1a0 */
    {   /* 009ae22f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ae234u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9ae22fu; recomp_jump(c, 0x9ae234u); return;
}
__attribute__((noinline)) void fn_009ae234(X86 *RECOMP_CTX c) {
    {   /* 009ae234 PUSH 0x9e5030 */
        uint32_t v_ = 0x9e5030u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ae239 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ae23eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ae239u; recomp_jump(c, 0x9ae23eu); return;
}
__attribute__((noinline)) void fn_009ae23e(X86 *RECOMP_CTX c) {
    {   /* 009ae23e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ae23f RET */
}
__attribute__((noinline)) void fn_009ae240(X86 *RECOMP_CTX c) {
    {   /* 009ae240 PUSH 0xa19a3c */
        uint32_t v_ = 0xa19a3cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ae245 PUSH 0xa19a28 */
        uint32_t v_ = 0xa19a28u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadf2d0u;  /* 009ae24a MOV ECX,0xadf2d0 */
    {   /* 009ae24f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ae254u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9ae24fu; recomp_jump(c, 0x9ae254u); return;
}
__attribute__((noinline)) void fn_009ae254(X86 *RECOMP_CTX c) {
    {   /* 009ae254 PUSH 0x9e5040 */
        uint32_t v_ = 0x9e5040u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ae259 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ae25eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ae259u; recomp_jump(c, 0x9ae25eu); return;
}
__attribute__((noinline)) void fn_009ae25e(X86 *RECOMP_CTX c) {
    {   /* 009ae25e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ae25f RET */
}
__attribute__((noinline)) void fn_009ae260(X86 *RECOMP_CTX c) {
    {   /* 009ae260 PUSH 0xa19a60 */
        uint32_t v_ = 0xa19a60u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ae265 PUSH 0xa19a50 */
        uint32_t v_ = 0xa19a50u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadebe8u;  /* 009ae26a MOV ECX,0xadebe8 */
    {   /* 009ae26f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ae274u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9ae26fu; recomp_jump(c, 0x9ae274u); return;
}
__attribute__((noinline)) void fn_009ae274(X86 *RECOMP_CTX c) {
    {   /* 009ae274 PUSH 0x9e5050 */
        uint32_t v_ = 0x9e5050u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ae279 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ae27eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ae279u; recomp_jump(c, 0x9ae27eu); return;
}
__attribute__((noinline)) void fn_009ae27e(X86 *RECOMP_CTX c) {
    {   /* 009ae27e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ae27f RET */
}
__attribute__((noinline)) void fn_009ae280(X86 *RECOMP_CTX c) {
    {   /* 009ae280 PUSH 0xa19a84 */
        uint32_t v_ = 0xa19a84u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ae285 PUSH 0xa19a70 */
        uint32_t v_ = 0xa19a70u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadf088u;  /* 009ae28a MOV ECX,0xadf088 */
    {   /* 009ae28f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ae294u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9ae28fu; recomp_jump(c, 0x9ae294u); return;
}
__attribute__((noinline)) void fn_009ae294(X86 *RECOMP_CTX c) {
    {   /* 009ae294 PUSH 0x9e5060 */
        uint32_t v_ = 0x9e5060u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ae299 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ae29eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ae299u; recomp_jump(c, 0x9ae29eu); return;
}
__attribute__((noinline)) void fn_009ae29e(X86 *RECOMP_CTX c) {
    {   /* 009ae29e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ae29f RET */
}
__attribute__((noinline)) void fn_009ae2a0(X86 *RECOMP_CTX c) {
    {   /* 009ae2a0 PUSH 0xa19aa4 */
        uint32_t v_ = 0xa19aa4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ae2a5 PUSH 0xa19a94 */
        uint32_t v_ = 0xa19a94u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade950u;  /* 009ae2aa MOV ECX,0xade950 */
    {   /* 009ae2af CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ae2b4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9ae2afu; recomp_jump(c, 0x9ae2b4u); return;
}
__attribute__((noinline)) void fn_009ae2b4(X86 *RECOMP_CTX c) {
    {   /* 009ae2b4 PUSH 0x9e5070 */
        uint32_t v_ = 0x9e5070u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ae2b9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ae2beu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ae2b9u; recomp_jump(c, 0x9ae2beu); return;
}
__attribute__((noinline)) void fn_009ae2be(X86 *RECOMP_CTX c) {
    {   /* 009ae2be POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ae2bf RET */
}
__attribute__((noinline)) void fn_009ae2c0(X86 *RECOMP_CTX c) {
    {   /* 009ae2c0 PUSH 0xa19acc */
        uint32_t v_ = 0xa19accu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ae2c5 PUSH 0xa19ab4 */
        uint32_t v_ = 0xa19ab4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadf970u;  /* 009ae2ca MOV ECX,0xadf970 */
    {   /* 009ae2cf CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ae2d4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9ae2cfu; recomp_jump(c, 0x9ae2d4u); return;
}
__attribute__((noinline)) void fn_009ae2d4(X86 *RECOMP_CTX c) {
    {   /* 009ae2d4 PUSH 0x9e5080 */
        uint32_t v_ = 0x9e5080u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ae2d9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ae2deu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ae2d9u; recomp_jump(c, 0x9ae2deu); return;
}
__attribute__((noinline)) void fn_009ae2de(X86 *RECOMP_CTX c) {
    {   /* 009ae2de POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ae2df RET */
}
__attribute__((noinline)) void fn_009ae2e0(X86 *RECOMP_CTX c) {
    {   /* 009ae2e0 PUSH 0xa19af8 */
        uint32_t v_ = 0xa19af8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ae2e5 PUSH 0xa19ae4 */
        uint32_t v_ = 0xa19ae4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade888u;  /* 009ae2ea MOV ECX,0xade888 */
    {   /* 009ae2ef CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ae2f4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9ae2efu; recomp_jump(c, 0x9ae2f4u); return;
}
__attribute__((noinline)) void fn_009ae2f4(X86 *RECOMP_CTX c) {
    {   /* 009ae2f4 PUSH 0x9e5090 */
        uint32_t v_ = 0x9e5090u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ae2f9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ae2feu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ae2f9u; recomp_jump(c, 0x9ae2feu); return;
}
__attribute__((noinline)) void fn_009ae2fe(X86 *RECOMP_CTX c) {
    {   /* 009ae2fe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ae2ff RET */
}
__attribute__((noinline)) void fn_009ae300(X86 *RECOMP_CTX c) {
    {   /* 009ae300 PUSH 0xa19b1c */
        uint32_t v_ = 0xa19b1cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ae305 PUSH 0xa19b08 */
        uint32_t v_ = 0xa19b08u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadf878u;  /* 009ae30a MOV ECX,0xadf878 */
    {   /* 009ae30f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ae314u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9ae30fu; recomp_jump(c, 0x9ae314u); return;
}
__attribute__((noinline)) void fn_009ae314(X86 *RECOMP_CTX c) {
    {   /* 009ae314 PUSH 0x9e50a0 */
        uint32_t v_ = 0x9e50a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ae319 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ae31eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ae319u; recomp_jump(c, 0x9ae31eu); return;
}
__attribute__((noinline)) void fn_009ae31e(X86 *RECOMP_CTX c) {
    {   /* 009ae31e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ae31f RET */
}
__attribute__((noinline)) void fn_009ae320(X86 *RECOMP_CTX c) {
    {   /* 009ae320 PUSH 0xa19b44 */
        uint32_t v_ = 0xa19b44u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ae325 PUSH 0xa19b2c */
        uint32_t v_ = 0xa19b2cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadf0f8u;  /* 009ae32a MOV ECX,0xadf0f8 */
    {   /* 009ae32f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ae334u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9ae32fu; recomp_jump(c, 0x9ae334u); return;
}
__attribute__((noinline)) void fn_009ae334(X86 *RECOMP_CTX c) {
    {   /* 009ae334 PUSH 0x9e50b0 */
        uint32_t v_ = 0x9e50b0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ae339 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ae33eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ae339u; recomp_jump(c, 0x9ae33eu); return;
}
__attribute__((noinline)) void fn_009ae33e(X86 *RECOMP_CTX c) {
    {   /* 009ae33e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ae33f RET */
}
__attribute__((noinline)) void fn_009ae340(X86 *RECOMP_CTX c) {
    {   /* 009ae340 PUSH 0xa19b70 */
        uint32_t v_ = 0xa19b70u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ae345 PUSH 0xa19b58 */
        uint32_t v_ = 0xa19b58u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xaded80u;  /* 009ae34a MOV ECX,0xaded80 */
    {   /* 009ae34f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ae354u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9ae34fu; recomp_jump(c, 0x9ae354u); return;
}
__attribute__((noinline)) void fn_009ae354(X86 *RECOMP_CTX c) {
    {   /* 009ae354 PUSH 0x9e50c0 */
        uint32_t v_ = 0x9e50c0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ae359 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ae35eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ae359u; recomp_jump(c, 0x9ae35eu); return;
}
__attribute__((noinline)) void fn_009ae35e(X86 *RECOMP_CTX c) {
    {   /* 009ae35e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ae35f RET */
}
__attribute__((noinline)) void fn_009ae360(X86 *RECOMP_CTX c) {
    {   /* 009ae360 PUSH 0xa19b9c */
        uint32_t v_ = 0xa19b9cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ae365 PUSH 0xa19b84 */
        uint32_t v_ = 0xa19b84u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadef38u;  /* 009ae36a MOV ECX,0xadef38 */
    {   /* 009ae36f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ae374u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9ae36fu; recomp_jump(c, 0x9ae374u); return;
}
__attribute__((noinline)) void fn_009ae374(X86 *RECOMP_CTX c) {
    {   /* 009ae374 PUSH 0x9e50d0 */
        uint32_t v_ = 0x9e50d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ae379 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ae37eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ae379u; recomp_jump(c, 0x9ae37eu); return;
}
__attribute__((noinline)) void fn_009ae37e(X86 *RECOMP_CTX c) {
    {   /* 009ae37e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ae37f RET */
}
__attribute__((noinline)) void fn_009ae380(X86 *RECOMP_CTX c) {
    {   /* 009ae380 PUSH 0xa19bc8 */
        uint32_t v_ = 0xa19bc8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ae385 PUSH 0xa19bb4 */
        uint32_t v_ = 0xa19bb4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadf300u;  /* 009ae38a MOV ECX,0xadf300 */
    {   /* 009ae38f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ae394u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9ae38fu; recomp_jump(c, 0x9ae394u); return;
}
__attribute__((noinline)) void fn_009ae394(X86 *RECOMP_CTX c) {
    {   /* 009ae394 PUSH 0x9e50e0 */
        uint32_t v_ = 0x9e50e0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ae399 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ae39eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ae399u; recomp_jump(c, 0x9ae39eu); return;
}
__attribute__((noinline)) void fn_009ae39e(X86 *RECOMP_CTX c) {
    {   /* 009ae39e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ae39f RET */
}
__attribute__((noinline)) void fn_009ae3a0(X86 *RECOMP_CTX c) {
    {   /* 009ae3a0 PUSH 0xa19bec */
        uint32_t v_ = 0xa19becu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ae3a5 PUSH 0xa19bd8 */
        uint32_t v_ = 0xa19bd8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadeac0u;  /* 009ae3aa MOV ECX,0xadeac0 */
    {   /* 009ae3af CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ae3b4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9ae3afu; recomp_jump(c, 0x9ae3b4u); return;
}
__attribute__((noinline)) void fn_009ae3b4(X86 *RECOMP_CTX c) {
    {   /* 009ae3b4 PUSH 0x9e50f0 */
        uint32_t v_ = 0x9e50f0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ae3b9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ae3beu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ae3b9u; recomp_jump(c, 0x9ae3beu); return;
}
__attribute__((noinline)) void fn_009ae3be(X86 *RECOMP_CTX c) {
    {   /* 009ae3be POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ae3bf RET */
}
__attribute__((noinline)) void fn_009ae3c0(X86 *RECOMP_CTX c) {
    {   /* 009ae3c0 PUSH 0xa19c14 */
        uint32_t v_ = 0xa19c14u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ae3c5 PUSH 0xa19bfc */
        uint32_t v_ = 0xa19bfcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadf620u;  /* 009ae3ca MOV ECX,0xadf620 */
    {   /* 009ae3cf CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ae3d4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9ae3cfu; recomp_jump(c, 0x9ae3d4u); return;
}
__attribute__((noinline)) void fn_009ae3d4(X86 *RECOMP_CTX c) {
    {   /* 009ae3d4 PUSH 0x9e5100 */
        uint32_t v_ = 0x9e5100u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ae3d9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ae3deu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ae3d9u; recomp_jump(c, 0x9ae3deu); return;
}
__attribute__((noinline)) void fn_009ae3de(X86 *RECOMP_CTX c) {
    {   /* 009ae3de POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ae3df RET */
}
__attribute__((noinline)) void fn_009ae3e0(X86 *RECOMP_CTX c) {
    {   /* 009ae3e0 PUSH 0xa19c40 */
        uint32_t v_ = 0xa19c40u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ae3e5 PUSH 0xa19c2c */
        uint32_t v_ = 0xa19c2cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadf858u;  /* 009ae3ea MOV ECX,0xadf858 */
    {   /* 009ae3ef CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ae3f4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9ae3efu; recomp_jump(c, 0x9ae3f4u); return;
}
__attribute__((noinline)) void fn_009ae3f4(X86 *RECOMP_CTX c) {
    {   /* 009ae3f4 PUSH 0x9e5110 */
        uint32_t v_ = 0x9e5110u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ae3f9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ae3feu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ae3f9u; recomp_jump(c, 0x9ae3feu); return;
}
__attribute__((noinline)) void fn_009ae3fe(X86 *RECOMP_CTX c) {
    {   /* 009ae3fe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ae3ff RET */
}
__attribute__((noinline)) void fn_009ae400(X86 *RECOMP_CTX c) {
    {   /* 009ae400 PUSH 0xa19c64 */
        uint32_t v_ = 0xa19c64u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ae405 PUSH 0xa19c54 */
        uint32_t v_ = 0xa19c54u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade908u;  /* 009ae40a MOV ECX,0xade908 */
    {   /* 009ae40f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ae414u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9ae40fu; recomp_jump(c, 0x9ae414u); return;
}
__attribute__((noinline)) void fn_009ae414(X86 *RECOMP_CTX c) {
    {   /* 009ae414 PUSH 0x9e5120 */
        uint32_t v_ = 0x9e5120u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ae419 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ae41eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ae419u; recomp_jump(c, 0x9ae41eu); return;
}
__attribute__((noinline)) void fn_009ae41e(X86 *RECOMP_CTX c) {
    {   /* 009ae41e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ae41f RET */
}
__attribute__((noinline)) void fn_009ae420(X86 *RECOMP_CTX c) {
    {   /* 009ae420 PUSH 0xa19c88 */
        uint32_t v_ = 0xa19c88u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ae425 PUSH 0xa19c74 */
        uint32_t v_ = 0xa19c74u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadf998u;  /* 009ae42a MOV ECX,0xadf998 */
    {   /* 009ae42f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ae434u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9ae42fu; recomp_jump(c, 0x9ae434u); return;
}
__attribute__((noinline)) void fn_009ae434(X86 *RECOMP_CTX c) {
    {   /* 009ae434 PUSH 0x9e5130 */
        uint32_t v_ = 0x9e5130u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ae439 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ae43eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ae439u; recomp_jump(c, 0x9ae43eu); return;
}
__attribute__((noinline)) void fn_009ae43e(X86 *RECOMP_CTX c) {
    {   /* 009ae43e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ae43f RET */
}
__attribute__((noinline)) void fn_009ae440(X86 *RECOMP_CTX c) {
    {   /* 009ae440 PUSH 0xa19cb0 */
        uint32_t v_ = 0xa19cb0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ae445 PUSH 0xa19c9c */
        uint32_t v_ = 0xa19c9cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadf008u;  /* 009ae44a MOV ECX,0xadf008 */
    {   /* 009ae44f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ae454u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9ae44fu; recomp_jump(c, 0x9ae454u); return;
}
__attribute__((noinline)) void fn_009ae454(X86 *RECOMP_CTX c) {
    {   /* 009ae454 PUSH 0x9e5140 */
        uint32_t v_ = 0x9e5140u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ae459 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ae45eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ae459u; recomp_jump(c, 0x9ae45eu); return;
}
__attribute__((noinline)) void fn_009ae45e(X86 *RECOMP_CTX c) {
    {   /* 009ae45e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ae45f RET */
}
__attribute__((noinline)) void fn_009ae460(X86 *RECOMP_CTX c) {
    {   /* 009ae460 PUSH 0xa19cd8 */
        uint32_t v_ = 0xa19cd8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ae465 PUSH 0xa19cc0 */
        uint32_t v_ = 0xa19cc0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadf2e8u;  /* 009ae46a MOV ECX,0xadf2e8 */
    {   /* 009ae46f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ae474u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9ae46fu; recomp_jump(c, 0x9ae474u); return;
}
__attribute__((noinline)) void fn_009ae474(X86 *RECOMP_CTX c) {
    {   /* 009ae474 PUSH 0x9e5150 */
        uint32_t v_ = 0x9e5150u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ae479 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ae47eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ae479u; recomp_jump(c, 0x9ae47eu); return;
}
__attribute__((noinline)) void fn_009ae47e(X86 *RECOMP_CTX c) {
    {   /* 009ae47e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ae47f RET */
}
__attribute__((noinline)) void fn_009ae480(X86 *RECOMP_CTX c) {
    {   /* 009ae480 PUSH 0xa19d00 */
        uint32_t v_ = 0xa19d00u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ae485 PUSH 0xa19cec */
        uint32_t v_ = 0xa19cecu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadef00u;  /* 009ae48a MOV ECX,0xadef00 */
    {   /* 009ae48f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ae494u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9ae48fu; recomp_jump(c, 0x9ae494u); return;
}
__attribute__((noinline)) void fn_009ae494(X86 *RECOMP_CTX c) {
    {   /* 009ae494 PUSH 0x9e5160 */
        uint32_t v_ = 0x9e5160u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ae499 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ae49eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ae499u; recomp_jump(c, 0x9ae49eu); return;
}
__attribute__((noinline)) void fn_009ae49e(X86 *RECOMP_CTX c) {
    {   /* 009ae49e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ae49f RET */
}
__attribute__((noinline)) void fn_009ae4a0(X86 *RECOMP_CTX c) {
    {   /* 009ae4a0 PUSH 0xa19d2c */
        uint32_t v_ = 0xa19d2cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ae4a5 PUSH 0xa19d14 */
        uint32_t v_ = 0xa19d14u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadec28u;  /* 009ae4aa MOV ECX,0xadec28 */
    {   /* 009ae4af CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ae4b4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9ae4afu; recomp_jump(c, 0x9ae4b4u); return;
}
__attribute__((noinline)) void fn_009ae4b4(X86 *RECOMP_CTX c) {
    {   /* 009ae4b4 PUSH 0x9e5170 */
        uint32_t v_ = 0x9e5170u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ae4b9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ae4beu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ae4b9u; recomp_jump(c, 0x9ae4beu); return;
}
__attribute__((noinline)) void fn_009ae4be(X86 *RECOMP_CTX c) {
    {   /* 009ae4be POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ae4bf RET */
}
__attribute__((noinline)) void fn_009ae4c0(X86 *RECOMP_CTX c) {
    {   /* 009ae4c0 PUSH 0xa19d80 */
        uint32_t v_ = 0xa19d80u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ae4c5 PUSH 0xa19d6c */
        uint32_t v_ = 0xa19d6cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadef98u;  /* 009ae4ca MOV ECX,0xadef98 */
    {   /* 009ae4cf CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ae4d4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9ae4cfu; recomp_jump(c, 0x9ae4d4u); return;
}
__attribute__((noinline)) void fn_009ae4d4(X86 *RECOMP_CTX c) {
    {   /* 009ae4d4 PUSH 0x9e5180 */
        uint32_t v_ = 0x9e5180u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ae4d9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ae4deu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ae4d9u; recomp_jump(c, 0x9ae4deu); return;
}
__attribute__((noinline)) void fn_009ae4de(X86 *RECOMP_CTX c) {
    {   /* 009ae4de POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ae4df RET */
}
__attribute__((noinline)) void fn_009ae4e0(X86 *RECOMP_CTX c) {
    {   /* 009ae4e0 PUSH 0xa19db8 */
        uint32_t v_ = 0xa19db8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ae4e5 PUSH 0xa19da0 */
        uint32_t v_ = 0xa19da0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadeb20u;  /* 009ae4ea MOV ECX,0xadeb20 */
    {   /* 009ae4ef CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ae4f4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9ae4efu; recomp_jump(c, 0x9ae4f4u); return;
}
__attribute__((noinline)) void fn_009ae4f4(X86 *RECOMP_CTX c) {
    {   /* 009ae4f4 PUSH 0x9e5190 */
        uint32_t v_ = 0x9e5190u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ae4f9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ae4feu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ae4f9u; recomp_jump(c, 0x9ae4feu); return;
}
__attribute__((noinline)) void fn_009ae4fe(X86 *RECOMP_CTX c) {
    {   /* 009ae4fe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ae4ff RET */
}
__attribute__((noinline)) void fn_009ae500(X86 *RECOMP_CTX c) {
    {   /* 009ae500 PUSH 0xa19e04 */
        uint32_t v_ = 0xa19e04u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ae505 PUSH 0xa19dec */
        uint32_t v_ = 0xa19decu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadf188u;  /* 009ae50a MOV ECX,0xadf188 */
    {   /* 009ae50f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ae514u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9ae50fu; recomp_jump(c, 0x9ae514u); return;
}
__attribute__((noinline)) void fn_009ae514(X86 *RECOMP_CTX c) {
    {   /* 009ae514 PUSH 0x9e51a0 */
        uint32_t v_ = 0x9e51a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ae519 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ae51eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ae519u; recomp_jump(c, 0x9ae51eu); return;
}
__attribute__((noinline)) void fn_009ae51e(X86 *RECOMP_CTX c) {
    {   /* 009ae51e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ae51f RET */
}
__attribute__((noinline)) void fn_009ae520(X86 *RECOMP_CTX c) {
    {   /* 009ae520 PUSH 0xa19e3c */
        uint32_t v_ = 0xa19e3cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ae525 PUSH 0xa19e28 */
        uint32_t v_ = 0xa19e28u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadf918u;  /* 009ae52a MOV ECX,0xadf918 */
    {   /* 009ae52f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ae534u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9ae52fu; recomp_jump(c, 0x9ae534u); return;
}
__attribute__((noinline)) void fn_009ae534(X86 *RECOMP_CTX c) {
    {   /* 009ae534 PUSH 0x9e51b0 */
        uint32_t v_ = 0x9e51b0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ae539 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ae53eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ae539u; recomp_jump(c, 0x9ae53eu); return;
}
__attribute__((noinline)) void fn_009ae53e(X86 *RECOMP_CTX c) {
    {   /* 009ae53e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ae53f RET */
}
__attribute__((noinline)) void fn_009ae540(X86 *RECOMP_CTX c) {
    {   /* 009ae540 PUSH 0xa19e8c */
        uint32_t v_ = 0xa19e8cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ae545 PUSH 0xa19e78 */
        uint32_t v_ = 0xa19e78u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadf958u;  /* 009ae54a MOV ECX,0xadf958 */
    {   /* 009ae54f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ae554u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9ae54fu; recomp_jump(c, 0x9ae554u); return;
}
__attribute__((noinline)) void fn_009ae554(X86 *RECOMP_CTX c) {
    {   /* 009ae554 PUSH 0x9e51c0 */
        uint32_t v_ = 0x9e51c0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ae559 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ae55eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ae559u; recomp_jump(c, 0x9ae55eu); return;
}
__attribute__((noinline)) void fn_009ae55e(X86 *RECOMP_CTX c) {
    {   /* 009ae55e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ae55f RET */
}
__attribute__((noinline)) void fn_009ae560(X86 *RECOMP_CTX c) {
    {   /* 009ae560 PUSH 0xa19ec8 */
        uint32_t v_ = 0xa19ec8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ae565 PUSH 0xa19eb8 */
        uint32_t v_ = 0xa19eb8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadf698u;  /* 009ae56a MOV ECX,0xadf698 */
    {   /* 009ae56f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ae574u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9ae56fu; recomp_jump(c, 0x9ae574u); return;
}
__attribute__((noinline)) void fn_009ae574(X86 *RECOMP_CTX c) {
    {   /* 009ae574 PUSH 0x9e51d0 */
        uint32_t v_ = 0x9e51d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ae579 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ae57eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ae579u; recomp_jump(c, 0x9ae57eu); return;
}
__attribute__((noinline)) void fn_009ae57e(X86 *RECOMP_CTX c) {
    {   /* 009ae57e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ae57f RET */
}
__attribute__((noinline)) void fn_009ae580(X86 *RECOMP_CTX c) {
    {   /* 009ae580 PUSH 0xa19eec */
        uint32_t v_ = 0xa19eecu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ae585 PUSH 0xa19ed4 */
        uint32_t v_ = 0xa19ed4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadeab0u;  /* 009ae58a MOV ECX,0xadeab0 */
    {   /* 009ae58f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ae594u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9ae58fu; recomp_jump(c, 0x9ae594u); return;
}
__attribute__((noinline)) void fn_009ae594(X86 *RECOMP_CTX c) {
    {   /* 009ae594 PUSH 0x9e51e0 */
        uint32_t v_ = 0x9e51e0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ae599 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ae59eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ae599u; recomp_jump(c, 0x9ae59eu); return;
}
__attribute__((noinline)) void fn_009ae59e(X86 *RECOMP_CTX c) {
    {   /* 009ae59e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ae59f RET */
}
__attribute__((noinline)) void fn_009ae5a0(X86 *RECOMP_CTX c) {
    {   /* 009ae5a0 PUSH 0xa19eec */
        uint32_t v_ = 0xa19eecu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ae5a5 PUSH 0xa19f0c */
        uint32_t v_ = 0xa19f0cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadec58u;  /* 009ae5aa MOV ECX,0xadec58 */
    {   /* 009ae5af CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ae5b4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9ae5afu; recomp_jump(c, 0x9ae5b4u); return;
}
__attribute__((noinline)) void fn_009ae5b4(X86 *RECOMP_CTX c) {
    {   /* 009ae5b4 PUSH 0x9e51f0 */
        uint32_t v_ = 0x9e51f0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ae5b9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ae5beu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ae5b9u; recomp_jump(c, 0x9ae5beu); return;
}
bool unit_009a9260(X86* c, uint32_t va) {
    switch (va) {
    case 0x9a9260: fn_009a9260(c); return true;
    case 0x9a9271: fn_009a9271(c); return true;
    case 0x9a927b: fn_009a927b(c); return true;
    case 0x9a9280: fn_009a9280(c); return true;
    case 0x9a9291: fn_009a9291(c); return true;
    case 0x9a929b: fn_009a929b(c); return true;
    case 0x9a92a0: fn_009a92a0(c); return true;
    case 0x9a92b1: fn_009a92b1(c); return true;
    case 0x9a92bb: fn_009a92bb(c); return true;
    case 0x9a92c0: fn_009a92c0(c); return true;
    case 0x9a92d4: fn_009a92d4(c); return true;
    case 0x9a92de: fn_009a92de(c); return true;
    case 0x9a92e0: fn_009a92e0(c); return true;
    case 0x9a92f4: fn_009a92f4(c); return true;
    case 0x9a92fe: fn_009a92fe(c); return true;
    case 0x9a9300: fn_009a9300(c); return true;
    case 0x9a9314: fn_009a9314(c); return true;
    case 0x9a931e: fn_009a931e(c); return true;
    case 0x9a9320: fn_009a9320(c); return true;
    case 0x9a9334: fn_009a9334(c); return true;
    case 0x9a933e: fn_009a933e(c); return true;
    case 0x9a9340: fn_009a9340(c); return true;
    case 0x9a9354: fn_009a9354(c); return true;
    case 0x9a935e: fn_009a935e(c); return true;
    case 0x9a9360: fn_009a9360(c); return true;
    case 0x9a9374: fn_009a9374(c); return true;
    case 0x9a937e: fn_009a937e(c); return true;
    case 0x9a9380: fn_009a9380(c); return true;
    case 0x9a9394: fn_009a9394(c); return true;
    case 0x9a939e: fn_009a939e(c); return true;
    case 0x9a93a0: fn_009a93a0(c); return true;
    case 0x9a93b4: fn_009a93b4(c); return true;
    case 0x9a93be: fn_009a93be(c); return true;
    case 0x9a93c0: fn_009a93c0(c); return true;
    case 0x9a93d4: fn_009a93d4(c); return true;
    case 0x9a93de: fn_009a93de(c); return true;
    case 0x9a93e0: fn_009a93e0(c); return true;
    case 0x9a93f4: fn_009a93f4(c); return true;
    case 0x9a93fe: fn_009a93fe(c); return true;
    case 0x9a9400: fn_009a9400(c); return true;
    case 0x9a9414: fn_009a9414(c); return true;
    case 0x9a941e: fn_009a941e(c); return true;
    case 0x9a9420: fn_009a9420(c); return true;
    case 0x9a9434: fn_009a9434(c); return true;
    case 0x9a943e: fn_009a943e(c); return true;
    case 0x9a9440: fn_009a9440(c); return true;
    case 0x9a9454: fn_009a9454(c); return true;
    case 0x9a945e: fn_009a945e(c); return true;
    case 0x9a9460: fn_009a9460(c); return true;
    case 0x9a9474: fn_009a9474(c); return true;
    case 0x9a947e: fn_009a947e(c); return true;
    case 0x9a9480: fn_009a9480(c); return true;
    case 0x9a9494: fn_009a9494(c); return true;
    case 0x9a949e: fn_009a949e(c); return true;
    case 0x9a94a0: fn_009a94a0(c); return true;
    case 0x9a94b4: fn_009a94b4(c); return true;
    case 0x9a94be: fn_009a94be(c); return true;
    case 0x9a94c0: fn_009a94c0(c); return true;
    case 0x9a94d4: fn_009a94d4(c); return true;
    case 0x9a94de: fn_009a94de(c); return true;
    case 0x9a94e0: fn_009a94e0(c); return true;
    case 0x9a94f4: fn_009a94f4(c); return true;
    case 0x9a94fe: fn_009a94fe(c); return true;
    case 0x9a9500: fn_009a9500(c); return true;
    case 0x9a9514: fn_009a9514(c); return true;
    case 0x9a951e: fn_009a951e(c); return true;
    case 0x9a9520: fn_009a9520(c); return true;
    case 0x9a9534: fn_009a9534(c); return true;
    case 0x9a953e: fn_009a953e(c); return true;
    case 0x9a9540: fn_009a9540(c); return true;
    case 0x9a9554: fn_009a9554(c); return true;
    case 0x9a955e: fn_009a955e(c); return true;
    case 0x9a9560: fn_009a9560(c); return true;
    case 0x9a9574: fn_009a9574(c); return true;
    case 0x9a957e: fn_009a957e(c); return true;
    case 0x9a9580: fn_009a9580(c); return true;
    case 0x9a9594: fn_009a9594(c); return true;
    case 0x9a959e: fn_009a959e(c); return true;
    case 0x9a95a0: fn_009a95a0(c); return true;
    case 0x9a95b4: fn_009a95b4(c); return true;
    case 0x9a95be: fn_009a95be(c); return true;
    case 0x9a95c0: fn_009a95c0(c); return true;
    case 0x9a95d4: fn_009a95d4(c); return true;
    case 0x9a95de: fn_009a95de(c); return true;
    case 0x9a95e0: fn_009a95e0(c); return true;
    case 0x9a95f4: fn_009a95f4(c); return true;
    case 0x9a95fe: fn_009a95fe(c); return true;
    case 0x9a9600: fn_009a9600(c); return true;
    case 0x9a9614: fn_009a9614(c); return true;
    case 0x9a961e: fn_009a961e(c); return true;
    case 0x9a9620: fn_009a9620(c); return true;
    case 0x9a9634: fn_009a9634(c); return true;
    case 0x9a963e: fn_009a963e(c); return true;
    case 0x9a9640: fn_009a9640(c); return true;
    case 0x9a9654: fn_009a9654(c); return true;
    case 0x9a965e: fn_009a965e(c); return true;
    case 0x9a9660: fn_009a9660(c); return true;
    case 0x9a9674: fn_009a9674(c); return true;
    case 0x9a967e: fn_009a967e(c); return true;
    case 0x9a9680: fn_009a9680(c); return true;
    case 0x9a9694: fn_009a9694(c); return true;
    case 0x9a969e: fn_009a969e(c); return true;
    case 0x9a96a0: fn_009a96a0(c); return true;
    case 0x9a96b4: fn_009a96b4(c); return true;
    case 0x9a96be: fn_009a96be(c); return true;
    case 0x9a96c0: fn_009a96c0(c); return true;
    case 0x9a96d4: fn_009a96d4(c); return true;
    case 0x9a96de: fn_009a96de(c); return true;
    case 0x9a96e0: fn_009a96e0(c); return true;
    case 0x9a96f4: fn_009a96f4(c); return true;
    case 0x9a96fe: fn_009a96fe(c); return true;
    case 0x9a9700: fn_009a9700(c); return true;
    case 0x9a9714: fn_009a9714(c); return true;
    case 0x9a971e: fn_009a971e(c); return true;
    case 0x9a9720: fn_009a9720(c); return true;
    case 0x9a9731: fn_009a9731(c); return true;
    case 0x9a973b: fn_009a973b(c); return true;
    case 0x9a9740: fn_009a9740(c); return true;
    case 0x9a9754: fn_009a9754(c); return true;
    case 0x9a975e: fn_009a975e(c); return true;
    case 0x9a9760: fn_009a9760(c); return true;
    case 0x9a9771: fn_009a9771(c); return true;
    case 0x9a977b: fn_009a977b(c); return true;
    case 0x9a9780: fn_009a9780(c); return true;
    case 0x9a9794: fn_009a9794(c); return true;
    case 0x9a979e: fn_009a979e(c); return true;
    case 0x9a97a0: fn_009a97a0(c); return true;
    case 0x9a97b1: fn_009a97b1(c); return true;
    case 0x9a97bb: fn_009a97bb(c); return true;
    case 0x9a97c0: fn_009a97c0(c); return true;
    case 0x9a97d4: fn_009a97d4(c); return true;
    case 0x9a97de: fn_009a97de(c); return true;
    case 0x9a97e0: fn_009a97e0(c); return true;
    case 0x9a97f4: fn_009a97f4(c); return true;
    case 0x9a97fe: fn_009a97fe(c); return true;
    case 0x9a9800: fn_009a9800(c); return true;
    case 0x9a9811: fn_009a9811(c); return true;
    case 0x9a981b: fn_009a981b(c); return true;
    case 0x9a9820: fn_009a9820(c); return true;
    case 0x9a9831: fn_009a9831(c); return true;
    case 0x9a983b: fn_009a983b(c); return true;
    case 0x9a9840: fn_009a9840(c); return true;
    case 0x9a9851: fn_009a9851(c); return true;
    case 0x9a985b: fn_009a985b(c); return true;
    case 0x9a9860: fn_009a9860(c); return true;
    case 0x9a9871: fn_009a9871(c); return true;
    case 0x9a987b: fn_009a987b(c); return true;
    case 0x9a9880: fn_009a9880(c); return true;
    case 0x9a9891: fn_009a9891(c); return true;
    case 0x9a989b: fn_009a989b(c); return true;
    case 0x9a98a0: fn_009a98a0(c); return true;
    case 0x9a98b1: fn_009a98b1(c); return true;
    case 0x9a98bb: fn_009a98bb(c); return true;
    case 0x9a98c0: fn_009a98c0(c); return true;
    case 0x9a98d4: fn_009a98d4(c); return true;
    case 0x9a98de: fn_009a98de(c); return true;
    case 0x9a98e0: fn_009a98e0(c); return true;
    case 0x9a98f1: fn_009a98f1(c); return true;
    case 0x9a98fb: fn_009a98fb(c); return true;
    case 0x9a9900: fn_009a9900(c); return true;
    case 0x9a9914: fn_009a9914(c); return true;
    case 0x9a991e: fn_009a991e(c); return true;
    case 0x9a9920: fn_009a9920(c); return true;
    case 0x9a9931: fn_009a9931(c); return true;
    case 0x9a993b: fn_009a993b(c); return true;
    case 0x9a9940: fn_009a9940(c); return true;
    case 0x9a9954: fn_009a9954(c); return true;
    case 0x9a995e: fn_009a995e(c); return true;
    case 0x9a9960: fn_009a9960(c); return true;
    case 0x9a9974: fn_009a9974(c); return true;
    case 0x9a997e: fn_009a997e(c); return true;
    case 0x9a9980: fn_009a9980(c); return true;
    case 0x9a9994: fn_009a9994(c); return true;
    case 0x9a999e: fn_009a999e(c); return true;
    case 0x9a99a0: fn_009a99a0(c); return true;
    case 0x9a99b4: fn_009a99b4(c); return true;
    case 0x9a99be: fn_009a99be(c); return true;
    case 0x9a99c0: fn_009a99c0(c); return true;
    case 0x9a99d4: fn_009a99d4(c); return true;
    case 0x9a99de: fn_009a99de(c); return true;
    case 0x9a99e0: fn_009a99e0(c); return true;
    case 0x9a99f4: fn_009a99f4(c); return true;
    case 0x9a99fe: fn_009a99fe(c); return true;
    case 0x9a9a00: fn_009a9a00(c); return true;
    case 0x9a9a14: fn_009a9a14(c); return true;
    case 0x9a9a1e: fn_009a9a1e(c); return true;
    case 0x9a9a20: fn_009a9a20(c); return true;
    case 0x9a9a31: fn_009a9a31(c); return true;
    case 0x9a9a3b: fn_009a9a3b(c); return true;
    case 0x9a9a40: fn_009a9a40(c); return true;
    case 0x9a9a54: fn_009a9a54(c); return true;
    case 0x9a9a5e: fn_009a9a5e(c); return true;
    case 0x9a9a60: fn_009a9a60(c); return true;
    case 0x9a9a74: fn_009a9a74(c); return true;
    case 0x9a9a7e: fn_009a9a7e(c); return true;
    case 0x9a9a80: fn_009a9a80(c); return true;
    case 0x9a9a94: fn_009a9a94(c); return true;
    case 0x9a9a9e: fn_009a9a9e(c); return true;
    case 0x9a9aa0: fn_009a9aa0(c); return true;
    case 0x9a9ab1: fn_009a9ab1(c); return true;
    case 0x9a9abb: fn_009a9abb(c); return true;
    case 0x9a9ac0: fn_009a9ac0(c); return true;
    case 0x9a9ad1: fn_009a9ad1(c); return true;
    case 0x9a9adb: fn_009a9adb(c); return true;
    case 0x9a9ae0: fn_009a9ae0(c); return true;
    case 0x9a9af1: fn_009a9af1(c); return true;
    case 0x9a9afb: fn_009a9afb(c); return true;
    case 0x9a9b00: fn_009a9b00(c); return true;
    case 0x9a9b14: fn_009a9b14(c); return true;
    case 0x9a9b1e: fn_009a9b1e(c); return true;
    case 0x9a9b20: fn_009a9b20(c); return true;
    case 0x9a9b31: fn_009a9b31(c); return true;
    case 0x9a9b3b: fn_009a9b3b(c); return true;
    case 0x9a9b40: fn_009a9b40(c); return true;
    case 0x9a9b54: fn_009a9b54(c); return true;
    case 0x9a9b5e: fn_009a9b5e(c); return true;
    case 0x9a9b60: fn_009a9b60(c); return true;
    case 0x9a9b74: fn_009a9b74(c); return true;
    case 0x9a9b7e: fn_009a9b7e(c); return true;
    case 0x9a9b80: fn_009a9b80(c); return true;
    case 0x9a9b94: fn_009a9b94(c); return true;
    case 0x9a9b9e: fn_009a9b9e(c); return true;
    case 0x9a9ba0: fn_009a9ba0(c); return true;
    case 0x9a9bb4: fn_009a9bb4(c); return true;
    case 0x9a9bbe: fn_009a9bbe(c); return true;
    case 0x9a9bc0: fn_009a9bc0(c); return true;
    case 0x9a9bd4: fn_009a9bd4(c); return true;
    case 0x9a9bde: fn_009a9bde(c); return true;
    case 0x9a9be0: fn_009a9be0(c); return true;
    case 0x9a9bf4: fn_009a9bf4(c); return true;
    case 0x9a9bfe: fn_009a9bfe(c); return true;
    case 0x9a9c00: fn_009a9c00(c); return true;
    case 0x9a9c14: fn_009a9c14(c); return true;
    case 0x9a9c1e: fn_009a9c1e(c); return true;
    case 0x9a9c20: fn_009a9c20(c); return true;
    case 0x9a9c34: fn_009a9c34(c); return true;
    case 0x9a9c3e: fn_009a9c3e(c); return true;
    case 0x9a9c40: fn_009a9c40(c); return true;
    case 0x9a9c54: fn_009a9c54(c); return true;
    case 0x9a9c5e: fn_009a9c5e(c); return true;
    case 0x9a9c60: fn_009a9c60(c); return true;
    case 0x9a9c74: fn_009a9c74(c); return true;
    case 0x9a9c7e: fn_009a9c7e(c); return true;
    case 0x9a9c80: fn_009a9c80(c); return true;
    case 0x9a9c94: fn_009a9c94(c); return true;
    case 0x9a9c9e: fn_009a9c9e(c); return true;
    case 0x9a9ca0: fn_009a9ca0(c); return true;
    case 0x9a9cb4: fn_009a9cb4(c); return true;
    case 0x9a9cbe: fn_009a9cbe(c); return true;
    case 0x9a9cc0: fn_009a9cc0(c); return true;
    case 0x9a9cd4: fn_009a9cd4(c); return true;
    case 0x9a9cde: fn_009a9cde(c); return true;
    case 0x9a9ce0: fn_009a9ce0(c); return true;
    case 0x9a9cf4: fn_009a9cf4(c); return true;
    case 0x9a9cfe: fn_009a9cfe(c); return true;
    case 0x9a9d00: fn_009a9d00(c); return true;
    case 0x9a9d14: fn_009a9d14(c); return true;
    case 0x9a9d1e: fn_009a9d1e(c); return true;
    case 0x9a9d20: fn_009a9d20(c); return true;
    case 0x9a9d34: fn_009a9d34(c); return true;
    case 0x9a9d3e: fn_009a9d3e(c); return true;
    case 0x9a9d40: fn_009a9d40(c); return true;
    case 0x9a9d54: fn_009a9d54(c); return true;
    case 0x9a9d5e: fn_009a9d5e(c); return true;
    case 0x9a9d60: fn_009a9d60(c); return true;
    case 0x9a9d74: fn_009a9d74(c); return true;
    case 0x9a9d7e: fn_009a9d7e(c); return true;
    case 0x9a9d80: fn_009a9d80(c); return true;
    case 0x9a9d91: fn_009a9d91(c); return true;
    case 0x9a9d9b: fn_009a9d9b(c); return true;
    case 0x9a9da0: fn_009a9da0(c); return true;
    case 0x9a9db4: fn_009a9db4(c); return true;
    case 0x9a9dbe: fn_009a9dbe(c); return true;
    case 0x9a9dc0: fn_009a9dc0(c); return true;
    case 0x9a9dd4: fn_009a9dd4(c); return true;
    case 0x9a9dde: fn_009a9dde(c); return true;
    case 0x9a9de0: fn_009a9de0(c); return true;
    case 0x9a9df1: fn_009a9df1(c); return true;
    case 0x9a9dfb: fn_009a9dfb(c); return true;
    case 0x9a9e00: fn_009a9e00(c); return true;
    case 0x9a9e14: fn_009a9e14(c); return true;
    case 0x9a9e1e: fn_009a9e1e(c); return true;
    case 0x9a9e20: fn_009a9e20(c); return true;
    case 0x9a9e34: fn_009a9e34(c); return true;
    case 0x9a9e3e: fn_009a9e3e(c); return true;
    case 0x9a9e40: fn_009a9e40(c); return true;
    case 0x9a9e54: fn_009a9e54(c); return true;
    case 0x9a9e5e: fn_009a9e5e(c); return true;
    case 0x9a9e60: fn_009a9e60(c); return true;
    case 0x9a9e74: fn_009a9e74(c); return true;
    case 0x9a9e7e: fn_009a9e7e(c); return true;
    case 0x9a9e80: fn_009a9e80(c); return true;
    case 0x9a9e94: fn_009a9e94(c); return true;
    case 0x9a9e9e: fn_009a9e9e(c); return true;
    case 0x9a9ea0: fn_009a9ea0(c); return true;
    case 0x9a9eb4: fn_009a9eb4(c); return true;
    case 0x9a9ebe: fn_009a9ebe(c); return true;
    case 0x9a9ec0: fn_009a9ec0(c); return true;
    case 0x9a9ed4: fn_009a9ed4(c); return true;
    case 0x9a9ede: fn_009a9ede(c); return true;
    case 0x9a9ee0: fn_009a9ee0(c); return true;
    case 0x9a9ef4: fn_009a9ef4(c); return true;
    case 0x9a9efe: fn_009a9efe(c); return true;
    case 0x9a9f00: fn_009a9f00(c); return true;
    case 0x9a9f14: fn_009a9f14(c); return true;
    case 0x9a9f1e: fn_009a9f1e(c); return true;
    case 0x9a9f20: fn_009a9f20(c); return true;
    case 0x9a9f34: fn_009a9f34(c); return true;
    case 0x9a9f3e: fn_009a9f3e(c); return true;
    case 0x9a9f40: fn_009a9f40(c); return true;
    case 0x9a9f54: fn_009a9f54(c); return true;
    case 0x9a9f5e: fn_009a9f5e(c); return true;
    case 0x9a9f60: fn_009a9f60(c); return true;
    case 0x9a9f74: fn_009a9f74(c); return true;
    case 0x9a9f7e: fn_009a9f7e(c); return true;
    case 0x9a9f80: fn_009a9f80(c); return true;
    case 0x9a9f94: fn_009a9f94(c); return true;
    case 0x9a9f9e: fn_009a9f9e(c); return true;
    case 0x9a9fa0: fn_009a9fa0(c); return true;
    case 0x9a9fb1: fn_009a9fb1(c); return true;
    case 0x9a9fbb: fn_009a9fbb(c); return true;
    case 0x9a9fc0: fn_009a9fc0(c); return true;
    case 0x9a9fd4: fn_009a9fd4(c); return true;
    case 0x9a9fde: fn_009a9fde(c); return true;
    case 0x9a9fe0: fn_009a9fe0(c); return true;
    case 0x9a9ff4: fn_009a9ff4(c); return true;
    case 0x9a9ffe: fn_009a9ffe(c); return true;
    case 0x9aa000: fn_009aa000(c); return true;
    case 0x9aa014: fn_009aa014(c); return true;
    case 0x9aa01e: fn_009aa01e(c); return true;
    case 0x9aa020: fn_009aa020(c); return true;
    case 0x9aa034: fn_009aa034(c); return true;
    case 0x9aa03e: fn_009aa03e(c); return true;
    case 0x9aa040: fn_009aa040(c); return true;
    case 0x9aa054: fn_009aa054(c); return true;
    case 0x9aa05e: fn_009aa05e(c); return true;
    case 0x9aa060: fn_009aa060(c); return true;
    case 0x9aa074: fn_009aa074(c); return true;
    case 0x9aa07e: fn_009aa07e(c); return true;
    case 0x9aa080: fn_009aa080(c); return true;
    case 0x9aa094: fn_009aa094(c); return true;
    case 0x9aa09e: fn_009aa09e(c); return true;
    case 0x9aa0a0: fn_009aa0a0(c); return true;
    case 0x9aa0b4: fn_009aa0b4(c); return true;
    case 0x9aa0be: fn_009aa0be(c); return true;
    case 0x9aa0c0: fn_009aa0c0(c); return true;
    case 0x9aa0d4: fn_009aa0d4(c); return true;
    case 0x9aa0de: fn_009aa0de(c); return true;
    case 0x9aa0e0: fn_009aa0e0(c); return true;
    case 0x9aa0f1: fn_009aa0f1(c); return true;
    case 0x9aa0fb: fn_009aa0fb(c); return true;
    case 0x9aa100: fn_009aa100(c); return true;
    case 0x9aa114: fn_009aa114(c); return true;
    case 0x9aa11e: fn_009aa11e(c); return true;
    case 0x9aa120: fn_009aa120(c); return true;
    case 0x9aa134: fn_009aa134(c); return true;
    case 0x9aa13e: fn_009aa13e(c); return true;
    case 0x9aa140: fn_009aa140(c); return true;
    case 0x9aa154: fn_009aa154(c); return true;
    case 0x9aa15e: fn_009aa15e(c); return true;
    case 0x9aa160: fn_009aa160(c); return true;
    case 0x9aa174: fn_009aa174(c); return true;
    case 0x9aa17e: fn_009aa17e(c); return true;
    case 0x9aa180: fn_009aa180(c); return true;
    case 0x9aa194: fn_009aa194(c); return true;
    case 0x9aa19e: fn_009aa19e(c); return true;
    case 0x9aa1a0: fn_009aa1a0(c); return true;
    case 0x9aa1b1: fn_009aa1b1(c); return true;
    case 0x9aa1bb: fn_009aa1bb(c); return true;
    case 0x9aa1c0: fn_009aa1c0(c); return true;
    case 0x9aa1d4: fn_009aa1d4(c); return true;
    case 0x9aa1de: fn_009aa1de(c); return true;
    case 0x9aa1e0: fn_009aa1e0(c); return true;
    case 0x9aa1f4: fn_009aa1f4(c); return true;
    case 0x9aa1fe: fn_009aa1fe(c); return true;
    case 0x9aa200: fn_009aa200(c); return true;
    case 0x9aa214: fn_009aa214(c); return true;
    case 0x9aa21e: fn_009aa21e(c); return true;
    case 0x9aa220: fn_009aa220(c); return true;
    case 0x9aa231: fn_009aa231(c); return true;
    case 0x9aa23b: fn_009aa23b(c); return true;
    case 0x9aa240: fn_009aa240(c); return true;
    case 0x9aa254: fn_009aa254(c); return true;
    case 0x9aa25e: fn_009aa25e(c); return true;
    case 0x9aa260: fn_009aa260(c); return true;
    case 0x9aa271: fn_009aa271(c); return true;
    case 0x9aa27b: fn_009aa27b(c); return true;
    case 0x9aa280: fn_009aa280(c); return true;
    case 0x9aa291: fn_009aa291(c); return true;
    case 0x9aa29b: fn_009aa29b(c); return true;
    case 0x9aa2a0: fn_009aa2a0(c); return true;
    case 0x9aa2b4: fn_009aa2b4(c); return true;
    case 0x9aa2be: fn_009aa2be(c); return true;
    case 0x9aa2c0: fn_009aa2c0(c); return true;
    case 0x9aa2d4: fn_009aa2d4(c); return true;
    case 0x9aa2de: fn_009aa2de(c); return true;
    case 0x9aa2e0: fn_009aa2e0(c); return true;
    case 0x9aa2f1: fn_009aa2f1(c); return true;
    case 0x9aa2fb: fn_009aa2fb(c); return true;
    case 0x9aa300: fn_009aa300(c); return true;
    case 0x9aa311: fn_009aa311(c); return true;
    case 0x9aa31b: fn_009aa31b(c); return true;
    case 0x9aa320: fn_009aa320(c); return true;
    case 0x9aa334: fn_009aa334(c); return true;
    case 0x9aa33e: fn_009aa33e(c); return true;
    case 0x9aa340: fn_009aa340(c); return true;
    case 0x9aa354: fn_009aa354(c); return true;
    case 0x9aa35e: fn_009aa35e(c); return true;
    case 0x9aa360: fn_009aa360(c); return true;
    case 0x9aa374: fn_009aa374(c); return true;
    case 0x9aa37e: fn_009aa37e(c); return true;
    case 0x9aa380: fn_009aa380(c); return true;
    case 0x9aa394: fn_009aa394(c); return true;
    case 0x9aa39e: fn_009aa39e(c); return true;
    case 0x9aa3a0: fn_009aa3a0(c); return true;
    case 0x9aa3b4: fn_009aa3b4(c); return true;
    case 0x9aa3be: fn_009aa3be(c); return true;
    case 0x9aa3c0: fn_009aa3c0(c); return true;
    case 0x9aa3d1: fn_009aa3d1(c); return true;
    case 0x9aa3db: fn_009aa3db(c); return true;
    case 0x9aa3e0: fn_009aa3e0(c); return true;
    case 0x9aa3f1: fn_009aa3f1(c); return true;
    case 0x9aa3fb: fn_009aa3fb(c); return true;
    case 0x9aa400: fn_009aa400(c); return true;
    case 0x9aa414: fn_009aa414(c); return true;
    case 0x9aa41e: fn_009aa41e(c); return true;
    case 0x9aa420: fn_009aa420(c); return true;
    case 0x9aa434: fn_009aa434(c); return true;
    case 0x9aa43e: fn_009aa43e(c); return true;
    case 0x9aa440: fn_009aa440(c); return true;
    case 0x9aa454: fn_009aa454(c); return true;
    case 0x9aa45e: fn_009aa45e(c); return true;
    case 0x9aa460: fn_009aa460(c); return true;
    case 0x9aa474: fn_009aa474(c); return true;
    case 0x9aa47e: fn_009aa47e(c); return true;
    case 0x9aa480: fn_009aa480(c); return true;
    case 0x9aa491: fn_009aa491(c); return true;
    case 0x9aa49b: fn_009aa49b(c); return true;
    case 0x9aa4a0: fn_009aa4a0(c); return true;
    case 0x9aa4b4: fn_009aa4b4(c); return true;
    case 0x9aa4be: fn_009aa4be(c); return true;
    case 0x9aa4c0: fn_009aa4c0(c); return true;
    case 0x9aa4d1: fn_009aa4d1(c); return true;
    case 0x9aa4db: fn_009aa4db(c); return true;
    case 0x9aa4e0: fn_009aa4e0(c); return true;
    case 0x9aa4f4: fn_009aa4f4(c); return true;
    case 0x9aa4fe: fn_009aa4fe(c); return true;
    case 0x9aa500: fn_009aa500(c); return true;
    case 0x9aa514: fn_009aa514(c); return true;
    case 0x9aa51e: fn_009aa51e(c); return true;
    case 0x9aa520: fn_009aa520(c); return true;
    case 0x9aa534: fn_009aa534(c); return true;
    case 0x9aa53e: fn_009aa53e(c); return true;
    case 0x9aa540: fn_009aa540(c); return true;
    case 0x9aa554: fn_009aa554(c); return true;
    case 0x9aa55e: fn_009aa55e(c); return true;
    case 0x9aa560: fn_009aa560(c); return true;
    case 0x9aa574: fn_009aa574(c); return true;
    case 0x9aa57e: fn_009aa57e(c); return true;
    case 0x9aa580: fn_009aa580(c); return true;
    case 0x9aa594: fn_009aa594(c); return true;
    case 0x9aa59e: fn_009aa59e(c); return true;
    case 0x9aa5a0: fn_009aa5a0(c); return true;
    case 0x9aa5b4: fn_009aa5b4(c); return true;
    case 0x9aa5be: fn_009aa5be(c); return true;
    case 0x9aa5c0: fn_009aa5c0(c); return true;
    case 0x9aa5d4: fn_009aa5d4(c); return true;
    case 0x9aa5de: fn_009aa5de(c); return true;
    case 0x9aa5e0: fn_009aa5e0(c); return true;
    case 0x9aa5f4: fn_009aa5f4(c); return true;
    case 0x9aa5fe: fn_009aa5fe(c); return true;
    case 0x9aa600: fn_009aa600(c); return true;
    case 0x9aa614: fn_009aa614(c); return true;
    case 0x9aa61e: fn_009aa61e(c); return true;
    case 0x9aa620: fn_009aa620(c); return true;
    case 0x9aa634: fn_009aa634(c); return true;
    case 0x9aa63e: fn_009aa63e(c); return true;
    case 0x9aa640: fn_009aa640(c); return true;
    case 0x9aa654: fn_009aa654(c); return true;
    case 0x9aa65e: fn_009aa65e(c); return true;
    case 0x9aa660: fn_009aa660(c); return true;
    case 0x9aa674: fn_009aa674(c); return true;
    case 0x9aa67e: fn_009aa67e(c); return true;
    case 0x9aa680: fn_009aa680(c); return true;
    case 0x9aa694: fn_009aa694(c); return true;
    case 0x9aa69e: fn_009aa69e(c); return true;
    case 0x9aa6a0: fn_009aa6a0(c); return true;
    case 0x9aa6b4: fn_009aa6b4(c); return true;
    case 0x9aa6be: fn_009aa6be(c); return true;
    case 0x9aa6c0: fn_009aa6c0(c); return true;
    case 0x9aa6d4: fn_009aa6d4(c); return true;
    case 0x9aa6de: fn_009aa6de(c); return true;
    case 0x9aa6e0: fn_009aa6e0(c); return true;
    case 0x9aa6f1: fn_009aa6f1(c); return true;
    case 0x9aa6fb: fn_009aa6fb(c); return true;
    case 0x9aa700: fn_009aa700(c); return true;
    case 0x9aa714: fn_009aa714(c); return true;
    case 0x9aa71e: fn_009aa71e(c); return true;
    case 0x9aa720: fn_009aa720(c); return true;
    case 0x9aa734: fn_009aa734(c); return true;
    case 0x9aa73e: fn_009aa73e(c); return true;
    case 0x9aa740: fn_009aa740(c); return true;
    case 0x9aa754: fn_009aa754(c); return true;
    case 0x9aa75e: fn_009aa75e(c); return true;
    case 0x9aa760: fn_009aa760(c); return true;
    case 0x9aa774: fn_009aa774(c); return true;
    case 0x9aa77e: fn_009aa77e(c); return true;
    case 0x9aa780: fn_009aa780(c); return true;
    case 0x9aa794: fn_009aa794(c); return true;
    case 0x9aa79e: fn_009aa79e(c); return true;
    case 0x9aa7a0: fn_009aa7a0(c); return true;
    case 0x9aa7b1: fn_009aa7b1(c); return true;
    case 0x9aa7bb: fn_009aa7bb(c); return true;
    case 0x9aa7c0: fn_009aa7c0(c); return true;
    case 0x9aa7d1: fn_009aa7d1(c); return true;
    case 0x9aa7db: fn_009aa7db(c); return true;
    case 0x9aa7e0: fn_009aa7e0(c); return true;
    case 0x9aa7f1: fn_009aa7f1(c); return true;
    case 0x9aa7fb: fn_009aa7fb(c); return true;
    case 0x9aa800: fn_009aa800(c); return true;
    case 0x9aa811: fn_009aa811(c); return true;
    case 0x9aa81b: fn_009aa81b(c); return true;
    case 0x9aa820: fn_009aa820(c); return true;
    case 0x9aa831: fn_009aa831(c); return true;
    case 0x9aa83b: fn_009aa83b(c); return true;
    case 0x9aa840: fn_009aa840(c); return true;
    case 0x9aa851: fn_009aa851(c); return true;
    case 0x9aa85b: fn_009aa85b(c); return true;
    case 0x9aa860: fn_009aa860(c); return true;
    case 0x9aa871: fn_009aa871(c); return true;
    case 0x9aa87b: fn_009aa87b(c); return true;
    case 0x9aa880: fn_009aa880(c); return true;
    case 0x9aa891: fn_009aa891(c); return true;
    case 0x9aa89b: fn_009aa89b(c); return true;
    case 0x9aa8a0: fn_009aa8a0(c); return true;
    case 0x9aa8b1: fn_009aa8b1(c); return true;
    case 0x9aa8bb: fn_009aa8bb(c); return true;
    case 0x9aa8c0: fn_009aa8c0(c); return true;
    case 0x9aa8d1: fn_009aa8d1(c); return true;
    case 0x9aa8db: fn_009aa8db(c); return true;
    case 0x9aa8e0: fn_009aa8e0(c); return true;
    case 0x9aa8f1: fn_009aa8f1(c); return true;
    case 0x9aa8fb: fn_009aa8fb(c); return true;
    case 0x9aa900: fn_009aa900(c); return true;
    case 0x9aa911: fn_009aa911(c); return true;
    case 0x9aa91b: fn_009aa91b(c); return true;
    case 0x9aa920: fn_009aa920(c); return true;
    case 0x9aa934: fn_009aa934(c); return true;
    case 0x9aa93e: fn_009aa93e(c); return true;
    case 0x9aa940: fn_009aa940(c); return true;
    case 0x9aa954: fn_009aa954(c); return true;
    case 0x9aa95e: fn_009aa95e(c); return true;
    case 0x9aa960: fn_009aa960(c); return true;
    case 0x9aa974: fn_009aa974(c); return true;
    case 0x9aa97e: fn_009aa97e(c); return true;
    case 0x9aa980: fn_009aa980(c); return true;
    case 0x9aa991: fn_009aa991(c); return true;
    case 0x9aa99b: fn_009aa99b(c); return true;
    case 0x9aa9a0: fn_009aa9a0(c); return true;
    case 0x9aa9b4: fn_009aa9b4(c); return true;
    case 0x9aa9be: fn_009aa9be(c); return true;
    case 0x9aa9c0: fn_009aa9c0(c); return true;
    case 0x9aa9d4: fn_009aa9d4(c); return true;
    case 0x9aa9de: fn_009aa9de(c); return true;
    case 0x9aa9e0: fn_009aa9e0(c); return true;
    case 0x9aa9f1: fn_009aa9f1(c); return true;
    case 0x9aa9fb: fn_009aa9fb(c); return true;
    case 0x9aaa00: fn_009aaa00(c); return true;
    case 0x9aaa11: fn_009aaa11(c); return true;
    case 0x9aaa1b: fn_009aaa1b(c); return true;
    case 0x9aaa20: fn_009aaa20(c); return true;
    case 0x9aaa31: fn_009aaa31(c); return true;
    case 0x9aaa3b: fn_009aaa3b(c); return true;
    case 0x9aaa40: fn_009aaa40(c); return true;
    case 0x9aaa51: fn_009aaa51(c); return true;
    case 0x9aaa5b: fn_009aaa5b(c); return true;
    case 0x9aaa60: fn_009aaa60(c); return true;
    case 0x9aaa74: fn_009aaa74(c); return true;
    case 0x9aaa7e: fn_009aaa7e(c); return true;
    case 0x9aaa80: fn_009aaa80(c); return true;
    case 0x9aaa94: fn_009aaa94(c); return true;
    case 0x9aaa9e: fn_009aaa9e(c); return true;
    case 0x9aaaa0: fn_009aaaa0(c); return true;
    case 0x9aaab4: fn_009aaab4(c); return true;
    case 0x9aaabe: fn_009aaabe(c); return true;
    case 0x9aaac0: fn_009aaac0(c); return true;
    case 0x9aaad4: fn_009aaad4(c); return true;
    case 0x9aaade: fn_009aaade(c); return true;
    case 0x9aaae0: fn_009aaae0(c); return true;
    case 0x9aaaf4: fn_009aaaf4(c); return true;
    case 0x9aaafe: fn_009aaafe(c); return true;
    case 0x9aab00: fn_009aab00(c); return true;
    case 0x9aab14: fn_009aab14(c); return true;
    case 0x9aab1e: fn_009aab1e(c); return true;
    case 0x9aab20: fn_009aab20(c); return true;
    case 0x9aab31: fn_009aab31(c); return true;
    case 0x9aab3b: fn_009aab3b(c); return true;
    case 0x9aab40: fn_009aab40(c); return true;
    case 0x9aab54: fn_009aab54(c); return true;
    case 0x9aab5e: fn_009aab5e(c); return true;
    case 0x9aab60: fn_009aab60(c); return true;
    case 0x9aab74: fn_009aab74(c); return true;
    case 0x9aab7e: fn_009aab7e(c); return true;
    case 0x9aab80: fn_009aab80(c); return true;
    case 0x9aab94: fn_009aab94(c); return true;
    case 0x9aab9e: fn_009aab9e(c); return true;
    case 0x9aaba0: fn_009aaba0(c); return true;
    case 0x9aabb4: fn_009aabb4(c); return true;
    case 0x9aabbe: fn_009aabbe(c); return true;
    case 0x9aabc0: fn_009aabc0(c); return true;
    case 0x9aabd4: fn_009aabd4(c); return true;
    case 0x9aabde: fn_009aabde(c); return true;
    case 0x9aabe0: fn_009aabe0(c); return true;
    case 0x9aabf4: fn_009aabf4(c); return true;
    case 0x9aabfe: fn_009aabfe(c); return true;
    case 0x9aac00: fn_009aac00(c); return true;
    case 0x9aac11: fn_009aac11(c); return true;
    case 0x9aac1b: fn_009aac1b(c); return true;
    case 0x9aac20: fn_009aac20(c); return true;
    case 0x9aac34: fn_009aac34(c); return true;
    case 0x9aac3e: fn_009aac3e(c); return true;
    case 0x9aac40: fn_009aac40(c); return true;
    case 0x9aac54: fn_009aac54(c); return true;
    case 0x9aac5e: fn_009aac5e(c); return true;
    case 0x9aac60: fn_009aac60(c); return true;
    case 0x9aac74: fn_009aac74(c); return true;
    case 0x9aac7e: fn_009aac7e(c); return true;
    case 0x9aac80: fn_009aac80(c); return true;
    case 0x9aac94: fn_009aac94(c); return true;
    case 0x9aac9e: fn_009aac9e(c); return true;
    case 0x9aaca0: fn_009aaca0(c); return true;
    case 0x9aacb4: fn_009aacb4(c); return true;
    case 0x9aacbe: fn_009aacbe(c); return true;
    case 0x9aacc0: fn_009aacc0(c); return true;
    case 0x9aacd4: fn_009aacd4(c); return true;
    case 0x9aacde: fn_009aacde(c); return true;
    case 0x9aace0: fn_009aace0(c); return true;
    case 0x9aacf4: fn_009aacf4(c); return true;
    case 0x9aacfe: fn_009aacfe(c); return true;
    case 0x9aad00: fn_009aad00(c); return true;
    case 0x9aad14: fn_009aad14(c); return true;
    case 0x9aad1e: fn_009aad1e(c); return true;
    case 0x9aad20: fn_009aad20(c); return true;
    case 0x9aad34: fn_009aad34(c); return true;
    case 0x9aad3e: fn_009aad3e(c); return true;
    case 0x9aad40: fn_009aad40(c); return true;
    case 0x9aad54: fn_009aad54(c); return true;
    case 0x9aad5e: fn_009aad5e(c); return true;
    case 0x9aad60: fn_009aad60(c); return true;
    case 0x9aad74: fn_009aad74(c); return true;
    case 0x9aad7e: fn_009aad7e(c); return true;
    case 0x9aad80: fn_009aad80(c); return true;
    case 0x9aad94: fn_009aad94(c); return true;
    case 0x9aad9e: fn_009aad9e(c); return true;
    case 0x9aada0: fn_009aada0(c); return true;
    case 0x9aadb4: fn_009aadb4(c); return true;
    case 0x9aadbe: fn_009aadbe(c); return true;
    case 0x9aadc0: fn_009aadc0(c); return true;
    case 0x9aadd4: fn_009aadd4(c); return true;
    case 0x9aadde: fn_009aadde(c); return true;
    case 0x9aade0: fn_009aade0(c); return true;
    case 0x9aadf4: fn_009aadf4(c); return true;
    case 0x9aadfe: fn_009aadfe(c); return true;
    case 0x9aae00: fn_009aae00(c); return true;
    case 0x9aae14: fn_009aae14(c); return true;
    case 0x9aae1e: fn_009aae1e(c); return true;
    case 0x9aae20: fn_009aae20(c); return true;
    case 0x9aae34: fn_009aae34(c); return true;
    case 0x9aae3e: fn_009aae3e(c); return true;
    case 0x9aae40: fn_009aae40(c); return true;
    case 0x9aae54: fn_009aae54(c); return true;
    case 0x9aae5e: fn_009aae5e(c); return true;
    case 0x9aae60: fn_009aae60(c); return true;
    case 0x9aae74: fn_009aae74(c); return true;
    case 0x9aae7e: fn_009aae7e(c); return true;
    case 0x9aae80: fn_009aae80(c); return true;
    case 0x9aae94: fn_009aae94(c); return true;
    case 0x9aae9e: fn_009aae9e(c); return true;
    case 0x9aaea0: fn_009aaea0(c); return true;
    case 0x9aaeb4: fn_009aaeb4(c); return true;
    case 0x9aaebe: fn_009aaebe(c); return true;
    case 0x9aaec0: fn_009aaec0(c); return true;
    case 0x9aaed4: fn_009aaed4(c); return true;
    case 0x9aaede: fn_009aaede(c); return true;
    case 0x9aaee0: fn_009aaee0(c); return true;
    case 0x9aaef4: fn_009aaef4(c); return true;
    case 0x9aaefe: fn_009aaefe(c); return true;
    case 0x9aaf00: fn_009aaf00(c); return true;
    case 0x9aaf14: fn_009aaf14(c); return true;
    case 0x9aaf1e: fn_009aaf1e(c); return true;
    case 0x9aaf20: fn_009aaf20(c); return true;
    case 0x9aaf34: fn_009aaf34(c); return true;
    case 0x9aaf3e: fn_009aaf3e(c); return true;
    case 0x9aaf40: fn_009aaf40(c); return true;
    case 0x9aaf54: fn_009aaf54(c); return true;
    case 0x9aaf5e: fn_009aaf5e(c); return true;
    case 0x9aaf60: fn_009aaf60(c); return true;
    case 0x9aaf74: fn_009aaf74(c); return true;
    case 0x9aaf7e: fn_009aaf7e(c); return true;
    case 0x9aaf80: fn_009aaf80(c); return true;
    case 0x9aaf94: fn_009aaf94(c); return true;
    case 0x9aaf9e: fn_009aaf9e(c); return true;
    case 0x9aafa0: fn_009aafa0(c); return true;
    case 0x9aafb4: fn_009aafb4(c); return true;
    case 0x9aafbe: fn_009aafbe(c); return true;
    case 0x9aafc0: fn_009aafc0(c); return true;
    case 0x9aafd4: fn_009aafd4(c); return true;
    case 0x9aafde: fn_009aafde(c); return true;
    case 0x9aafe0: fn_009aafe0(c); return true;
    case 0x9aaff4: fn_009aaff4(c); return true;
    case 0x9aaffe: fn_009aaffe(c); return true;
    case 0x9ab000: fn_009ab000(c); return true;
    case 0x9ab014: fn_009ab014(c); return true;
    case 0x9ab01e: fn_009ab01e(c); return true;
    case 0x9ab020: fn_009ab020(c); return true;
    case 0x9ab034: fn_009ab034(c); return true;
    case 0x9ab03e: fn_009ab03e(c); return true;
    case 0x9ab040: fn_009ab040(c); return true;
    case 0x9ab054: fn_009ab054(c); return true;
    case 0x9ab05e: fn_009ab05e(c); return true;
    case 0x9ab060: fn_009ab060(c); return true;
    case 0x9ab074: fn_009ab074(c); return true;
    case 0x9ab07e: fn_009ab07e(c); return true;
    case 0x9ab080: fn_009ab080(c); return true;
    case 0x9ab094: fn_009ab094(c); return true;
    case 0x9ab09e: fn_009ab09e(c); return true;
    case 0x9ab0a0: fn_009ab0a0(c); return true;
    case 0x9ab0b1: fn_009ab0b1(c); return true;
    case 0x9ab0bb: fn_009ab0bb(c); return true;
    case 0x9ab0c0: fn_009ab0c0(c); return true;
    case 0x9ab0d1: fn_009ab0d1(c); return true;
    case 0x9ab0db: fn_009ab0db(c); return true;
    case 0x9ab0e0: fn_009ab0e0(c); return true;
    case 0x9ab0f1: fn_009ab0f1(c); return true;
    case 0x9ab0fb: fn_009ab0fb(c); return true;
    case 0x9ab100: fn_009ab100(c); return true;
    case 0x9ab111: fn_009ab111(c); return true;
    case 0x9ab11b: fn_009ab11b(c); return true;
    case 0x9ab120: fn_009ab120(c); return true;
    case 0x9ab131: fn_009ab131(c); return true;
    case 0x9ab13b: fn_009ab13b(c); return true;
    case 0x9ab140: fn_009ab140(c); return true;
    case 0x9ab151: fn_009ab151(c); return true;
    case 0x9ab15b: fn_009ab15b(c); return true;
    case 0x9ab160: fn_009ab160(c); return true;
    case 0x9ab171: fn_009ab171(c); return true;
    case 0x9ab17b: fn_009ab17b(c); return true;
    case 0x9ab180: fn_009ab180(c); return true;
    case 0x9ab191: fn_009ab191(c); return true;
    case 0x9ab19b: fn_009ab19b(c); return true;
    case 0x9ab1a0: fn_009ab1a0(c); return true;
    case 0x9ab1b1: fn_009ab1b1(c); return true;
    case 0x9ab1bb: fn_009ab1bb(c); return true;
    case 0x9ab1c0: fn_009ab1c0(c); return true;
    case 0x9ab1d1: fn_009ab1d1(c); return true;
    case 0x9ab1db: fn_009ab1db(c); return true;
    case 0x9ab1e0: fn_009ab1e0(c); return true;
    case 0x9ab1f1: fn_009ab1f1(c); return true;
    case 0x9ab1fb: fn_009ab1fb(c); return true;
    case 0x9ab200: fn_009ab200(c); return true;
    case 0x9ab214: fn_009ab214(c); return true;
    case 0x9ab21e: fn_009ab21e(c); return true;
    case 0x9ab220: fn_009ab220(c); return true;
    case 0x9ab231: fn_009ab231(c); return true;
    case 0x9ab23b: fn_009ab23b(c); return true;
    case 0x9ab240: fn_009ab240(c); return true;
    case 0x9ab254: fn_009ab254(c); return true;
    case 0x9ab25e: fn_009ab25e(c); return true;
    case 0x9ab260: fn_009ab260(c); return true;
    case 0x9ab274: fn_009ab274(c); return true;
    case 0x9ab27e: fn_009ab27e(c); return true;
    case 0x9ab280: fn_009ab280(c); return true;
    case 0x9ab294: fn_009ab294(c); return true;
    case 0x9ab29e: fn_009ab29e(c); return true;
    case 0x9ab2a0: fn_009ab2a0(c); return true;
    case 0x9ab2b4: fn_009ab2b4(c); return true;
    case 0x9ab2be: fn_009ab2be(c); return true;
    case 0x9ab2c0: fn_009ab2c0(c); return true;
    case 0x9ab2d4: fn_009ab2d4(c); return true;
    case 0x9ab2de: fn_009ab2de(c); return true;
    case 0x9ab2e0: fn_009ab2e0(c); return true;
    case 0x9ab2f4: fn_009ab2f4(c); return true;
    case 0x9ab2fe: fn_009ab2fe(c); return true;
    case 0x9ab300: fn_009ab300(c); return true;
    case 0x9ab314: fn_009ab314(c); return true;
    case 0x9ab31e: fn_009ab31e(c); return true;
    case 0x9ab320: fn_009ab320(c); return true;
    case 0x9ab334: fn_009ab334(c); return true;
    case 0x9ab33e: fn_009ab33e(c); return true;
    case 0x9ab340: fn_009ab340(c); return true;
    case 0x9ab354: fn_009ab354(c); return true;
    case 0x9ab35e: fn_009ab35e(c); return true;
    case 0x9ab360: fn_009ab360(c); return true;
    case 0x9ab374: fn_009ab374(c); return true;
    case 0x9ab37e: fn_009ab37e(c); return true;
    case 0x9ab380: fn_009ab380(c); return true;
    case 0x9ab394: fn_009ab394(c); return true;
    case 0x9ab39e: fn_009ab39e(c); return true;
    case 0x9ab3a0: fn_009ab3a0(c); return true;
    case 0x9ab3b4: fn_009ab3b4(c); return true;
    case 0x9ab3be: fn_009ab3be(c); return true;
    case 0x9ab3c0: fn_009ab3c0(c); return true;
    case 0x9ab3d4: fn_009ab3d4(c); return true;
    case 0x9ab3de: fn_009ab3de(c); return true;
    case 0x9ab3e0: fn_009ab3e0(c); return true;
    case 0x9ab3f4: fn_009ab3f4(c); return true;
    case 0x9ab3fe: fn_009ab3fe(c); return true;
    case 0x9ab400: fn_009ab400(c); return true;
    case 0x9ab411: fn_009ab411(c); return true;
    case 0x9ab41b: fn_009ab41b(c); return true;
    case 0x9ab420: fn_009ab420(c); return true;
    case 0x9ab434: fn_009ab434(c); return true;
    case 0x9ab43e: fn_009ab43e(c); return true;
    case 0x9ab440: fn_009ab440(c); return true;
    case 0x9ab451: fn_009ab451(c); return true;
    case 0x9ab45b: fn_009ab45b(c); return true;
    case 0x9ab460: fn_009ab460(c); return true;
    case 0x9ab474: fn_009ab474(c); return true;
    case 0x9ab47e: fn_009ab47e(c); return true;
    case 0x9ab480: fn_009ab480(c); return true;
    case 0x9ab491: fn_009ab491(c); return true;
    case 0x9ab49b: fn_009ab49b(c); return true;
    case 0x9ab4a0: fn_009ab4a0(c); return true;
    case 0x9ab4b4: fn_009ab4b4(c); return true;
    case 0x9ab4be: fn_009ab4be(c); return true;
    case 0x9ab4c0: fn_009ab4c0(c); return true;
    case 0x9ab4d1: fn_009ab4d1(c); return true;
    case 0x9ab4db: fn_009ab4db(c); return true;
    case 0x9ab4e0: fn_009ab4e0(c); return true;
    case 0x9ab4f1: fn_009ab4f1(c); return true;
    case 0x9ab4fb: fn_009ab4fb(c); return true;
    case 0x9ab500: fn_009ab500(c); return true;
    case 0x9ab511: fn_009ab511(c); return true;
    case 0x9ab51b: fn_009ab51b(c); return true;
    case 0x9ab520: fn_009ab520(c); return true;
    case 0x9ab531: fn_009ab531(c); return true;
    case 0x9ab53b: fn_009ab53b(c); return true;
    case 0x9ab540: fn_009ab540(c); return true;
    case 0x9ab551: fn_009ab551(c); return true;
    case 0x9ab55b: fn_009ab55b(c); return true;
    case 0x9ab560: fn_009ab560(c); return true;
    case 0x9ab574: fn_009ab574(c); return true;
    case 0x9ab57e: fn_009ab57e(c); return true;
    case 0x9ab580: fn_009ab580(c); return true;
    case 0x9ab591: fn_009ab591(c); return true;
    case 0x9ab59b: fn_009ab59b(c); return true;
    case 0x9ab5a0: fn_009ab5a0(c); return true;
    case 0x9ab5b4: fn_009ab5b4(c); return true;
    case 0x9ab5be: fn_009ab5be(c); return true;
    case 0x9ab5c0: fn_009ab5c0(c); return true;
    case 0x9ab5d1: fn_009ab5d1(c); return true;
    case 0x9ab5db: fn_009ab5db(c); return true;
    case 0x9ab5e0: fn_009ab5e0(c); return true;
    case 0x9ab5f4: fn_009ab5f4(c); return true;
    case 0x9ab5fe: fn_009ab5fe(c); return true;
    case 0x9ab600: fn_009ab600(c); return true;
    case 0x9ab614: fn_009ab614(c); return true;
    case 0x9ab61e: fn_009ab61e(c); return true;
    case 0x9ab620: fn_009ab620(c); return true;
    case 0x9ab634: fn_009ab634(c); return true;
    case 0x9ab63e: fn_009ab63e(c); return true;
    case 0x9ab640: fn_009ab640(c); return true;
    case 0x9ab654: fn_009ab654(c); return true;
    case 0x9ab65e: fn_009ab65e(c); return true;
    case 0x9ab660: fn_009ab660(c); return true;
    case 0x9ab674: fn_009ab674(c); return true;
    case 0x9ab67e: fn_009ab67e(c); return true;
    case 0x9ab680: fn_009ab680(c); return true;
    case 0x9ab694: fn_009ab694(c); return true;
    case 0x9ab69e: fn_009ab69e(c); return true;
    case 0x9ab6a0: fn_009ab6a0(c); return true;
    case 0x9ab6b4: fn_009ab6b4(c); return true;
    case 0x9ab6be: fn_009ab6be(c); return true;
    case 0x9ab6c0: fn_009ab6c0(c); return true;
    case 0x9ab6d4: fn_009ab6d4(c); return true;
    case 0x9ab6de: fn_009ab6de(c); return true;
    case 0x9ab6e0: fn_009ab6e0(c); return true;
    case 0x9ab6f4: fn_009ab6f4(c); return true;
    case 0x9ab6fe: fn_009ab6fe(c); return true;
    case 0x9ab700: fn_009ab700(c); return true;
    case 0x9ab714: fn_009ab714(c); return true;
    case 0x9ab71e: fn_009ab71e(c); return true;
    case 0x9ab720: fn_009ab720(c); return true;
    case 0x9ab734: fn_009ab734(c); return true;
    case 0x9ab73e: fn_009ab73e(c); return true;
    case 0x9ab740: fn_009ab740(c); return true;
    case 0x9ab754: fn_009ab754(c); return true;
    case 0x9ab75e: fn_009ab75e(c); return true;
    case 0x9ab760: fn_009ab760(c); return true;
    case 0x9ab774: fn_009ab774(c); return true;
    case 0x9ab77e: fn_009ab77e(c); return true;
    case 0x9ab780: fn_009ab780(c); return true;
    case 0x9ab794: fn_009ab794(c); return true;
    case 0x9ab79e: fn_009ab79e(c); return true;
    case 0x9ab7a0: fn_009ab7a0(c); return true;
    case 0x9ab7b4: fn_009ab7b4(c); return true;
    case 0x9ab7be: fn_009ab7be(c); return true;
    case 0x9ab7c0: fn_009ab7c0(c); return true;
    case 0x9ab7d4: fn_009ab7d4(c); return true;
    case 0x9ab7de: fn_009ab7de(c); return true;
    case 0x9ab7e0: fn_009ab7e0(c); return true;
    case 0x9ab7f4: fn_009ab7f4(c); return true;
    case 0x9ab7fe: fn_009ab7fe(c); return true;
    case 0x9ab800: fn_009ab800(c); return true;
    case 0x9ab814: fn_009ab814(c); return true;
    case 0x9ab81e: fn_009ab81e(c); return true;
    case 0x9ab820: fn_009ab820(c); return true;
    case 0x9ab834: fn_009ab834(c); return true;
    case 0x9ab83e: fn_009ab83e(c); return true;
    case 0x9ab840: fn_009ab840(c); return true;
    case 0x9ab854: fn_009ab854(c); return true;
    case 0x9ab85e: fn_009ab85e(c); return true;
    case 0x9ab860: fn_009ab860(c); return true;
    case 0x9ab874: fn_009ab874(c); return true;
    case 0x9ab87e: fn_009ab87e(c); return true;
    case 0x9ab880: fn_009ab880(c); return true;
    case 0x9ab894: fn_009ab894(c); return true;
    case 0x9ab89e: fn_009ab89e(c); return true;
    case 0x9ab8a0: fn_009ab8a0(c); return true;
    case 0x9ab8b4: fn_009ab8b4(c); return true;
    case 0x9ab8be: fn_009ab8be(c); return true;
    case 0x9ab8c0: fn_009ab8c0(c); return true;
    case 0x9ab8d4: fn_009ab8d4(c); return true;
    case 0x9ab8de: fn_009ab8de(c); return true;
    case 0x9ab8e0: fn_009ab8e0(c); return true;
    case 0x9ab8f4: fn_009ab8f4(c); return true;
    case 0x9ab8fe: fn_009ab8fe(c); return true;
    case 0x9ab900: fn_009ab900(c); return true;
    case 0x9ab914: fn_009ab914(c); return true;
    case 0x9ab91e: fn_009ab91e(c); return true;
    case 0x9ab920: fn_009ab920(c); return true;
    case 0x9ab931: fn_009ab931(c); return true;
    case 0x9ab93b: fn_009ab93b(c); return true;
    case 0x9ab940: fn_009ab940(c); return true;
    case 0x9ab954: fn_009ab954(c); return true;
    case 0x9ab95e: fn_009ab95e(c); return true;
    case 0x9ab960: fn_009ab960(c); return true;
    case 0x9ab974: fn_009ab974(c); return true;
    case 0x9ab97e: fn_009ab97e(c); return true;
    case 0x9ab980: fn_009ab980(c); return true;
    case 0x9ab994: fn_009ab994(c); return true;
    case 0x9ab99e: fn_009ab99e(c); return true;
    case 0x9ab9a0: fn_009ab9a0(c); return true;
    case 0x9ab9b4: fn_009ab9b4(c); return true;
    case 0x9ab9be: fn_009ab9be(c); return true;
    case 0x9ab9c0: fn_009ab9c0(c); return true;
    case 0x9ab9d4: fn_009ab9d4(c); return true;
    case 0x9ab9de: fn_009ab9de(c); return true;
    case 0x9ab9e0: fn_009ab9e0(c); return true;
    case 0x9ab9f4: fn_009ab9f4(c); return true;
    case 0x9ab9fe: fn_009ab9fe(c); return true;
    case 0x9aba00: fn_009aba00(c); return true;
    case 0x9aba14: fn_009aba14(c); return true;
    case 0x9aba1e: fn_009aba1e(c); return true;
    case 0x9aba20: fn_009aba20(c); return true;
    case 0x9aba34: fn_009aba34(c); return true;
    case 0x9aba3e: fn_009aba3e(c); return true;
    case 0x9aba40: fn_009aba40(c); return true;
    case 0x9aba51: fn_009aba51(c); return true;
    case 0x9aba5b: fn_009aba5b(c); return true;
    case 0x9aba60: fn_009aba60(c); return true;
    case 0x9aba74: fn_009aba74(c); return true;
    case 0x9aba7e: fn_009aba7e(c); return true;
    case 0x9aba80: fn_009aba80(c); return true;
    case 0x9aba94: fn_009aba94(c); return true;
    case 0x9aba9e: fn_009aba9e(c); return true;
    case 0x9abaa0: fn_009abaa0(c); return true;
    case 0x9abab4: fn_009abab4(c); return true;
    case 0x9ababe: fn_009ababe(c); return true;
    case 0x9abac0: fn_009abac0(c); return true;
    case 0x9abad4: fn_009abad4(c); return true;
    case 0x9abade: fn_009abade(c); return true;
    case 0x9abae0: fn_009abae0(c); return true;
    case 0x9abaf4: fn_009abaf4(c); return true;
    case 0x9abafe: fn_009abafe(c); return true;
    case 0x9abb00: fn_009abb00(c); return true;
    case 0x9abb14: fn_009abb14(c); return true;
    case 0x9abb1e: fn_009abb1e(c); return true;
    case 0x9abb20: fn_009abb20(c); return true;
    case 0x9abb34: fn_009abb34(c); return true;
    case 0x9abb3e: fn_009abb3e(c); return true;
    case 0x9abb40: fn_009abb40(c); return true;
    case 0x9abb54: fn_009abb54(c); return true;
    case 0x9abb5e: fn_009abb5e(c); return true;
    case 0x9abb60: fn_009abb60(c); return true;
    case 0x9abb74: fn_009abb74(c); return true;
    case 0x9abb7e: fn_009abb7e(c); return true;
    case 0x9abb80: fn_009abb80(c); return true;
    case 0x9abb94: fn_009abb94(c); return true;
    case 0x9abb9e: fn_009abb9e(c); return true;
    case 0x9abba0: fn_009abba0(c); return true;
    case 0x9abbb4: fn_009abbb4(c); return true;
    case 0x9abbbe: fn_009abbbe(c); return true;
    case 0x9abbc0: fn_009abbc0(c); return true;
    case 0x9abbd4: fn_009abbd4(c); return true;
    case 0x9abbde: fn_009abbde(c); return true;
    case 0x9abbe0: fn_009abbe0(c); return true;
    case 0x9abbf4: fn_009abbf4(c); return true;
    case 0x9abbfe: fn_009abbfe(c); return true;
    case 0x9abc00: fn_009abc00(c); return true;
    case 0x9abc14: fn_009abc14(c); return true;
    case 0x9abc1e: fn_009abc1e(c); return true;
    case 0x9abc20: fn_009abc20(c); return true;
    case 0x9abc34: fn_009abc34(c); return true;
    case 0x9abc3e: fn_009abc3e(c); return true;
    case 0x9abc40: fn_009abc40(c); return true;
    case 0x9abc54: fn_009abc54(c); return true;
    case 0x9abc5e: fn_009abc5e(c); return true;
    case 0x9abc60: fn_009abc60(c); return true;
    case 0x9abc74: fn_009abc74(c); return true;
    case 0x9abc7e: fn_009abc7e(c); return true;
    case 0x9abc80: fn_009abc80(c); return true;
    case 0x9abc94: fn_009abc94(c); return true;
    case 0x9abc9e: fn_009abc9e(c); return true;
    case 0x9abca0: fn_009abca0(c); return true;
    case 0x9abcb4: fn_009abcb4(c); return true;
    case 0x9abcbe: fn_009abcbe(c); return true;
    case 0x9abcc0: fn_009abcc0(c); return true;
    case 0x9abcd4: fn_009abcd4(c); return true;
    case 0x9abcde: fn_009abcde(c); return true;
    case 0x9abce0: fn_009abce0(c); return true;
    case 0x9abcf4: fn_009abcf4(c); return true;
    case 0x9abcfe: fn_009abcfe(c); return true;
    case 0x9abd00: fn_009abd00(c); return true;
    case 0x9abd14: fn_009abd14(c); return true;
    case 0x9abd1e: fn_009abd1e(c); return true;
    case 0x9abd20: fn_009abd20(c); return true;
    case 0x9abd34: fn_009abd34(c); return true;
    case 0x9abd3e: fn_009abd3e(c); return true;
    case 0x9abd40: fn_009abd40(c); return true;
    case 0x9abd54: fn_009abd54(c); return true;
    case 0x9abd5e: fn_009abd5e(c); return true;
    case 0x9abd60: fn_009abd60(c); return true;
    case 0x9abd71: fn_009abd71(c); return true;
    case 0x9abd7b: fn_009abd7b(c); return true;
    case 0x9abd80: fn_009abd80(c); return true;
    case 0x9abd94: fn_009abd94(c); return true;
    case 0x9abd9e: fn_009abd9e(c); return true;
    case 0x9abda0: fn_009abda0(c); return true;
    case 0x9abdb4: fn_009abdb4(c); return true;
    case 0x9abdbe: fn_009abdbe(c); return true;
    case 0x9abdc0: fn_009abdc0(c); return true;
    case 0x9abdd4: fn_009abdd4(c); return true;
    case 0x9abdde: fn_009abdde(c); return true;
    case 0x9abde0: fn_009abde0(c); return true;
    case 0x9abdf1: fn_009abdf1(c); return true;
    case 0x9abdfb: fn_009abdfb(c); return true;
    case 0x9abe00: fn_009abe00(c); return true;
    case 0x9abe14: fn_009abe14(c); return true;
    case 0x9abe1e: fn_009abe1e(c); return true;
    case 0x9abe20: fn_009abe20(c); return true;
    case 0x9abe34: fn_009abe34(c); return true;
    case 0x9abe3e: fn_009abe3e(c); return true;
    case 0x9abe40: fn_009abe40(c); return true;
    case 0x9abe51: fn_009abe51(c); return true;
    case 0x9abe5b: fn_009abe5b(c); return true;
    case 0x9abe60: fn_009abe60(c); return true;
    case 0x9abe74: fn_009abe74(c); return true;
    case 0x9abe7e: fn_009abe7e(c); return true;
    case 0x9abe80: fn_009abe80(c); return true;
    case 0x9abe94: fn_009abe94(c); return true;
    case 0x9abe9e: fn_009abe9e(c); return true;
    case 0x9abea0: fn_009abea0(c); return true;
    case 0x9abeb4: fn_009abeb4(c); return true;
    case 0x9abebe: fn_009abebe(c); return true;
    case 0x9abec0: fn_009abec0(c); return true;
    case 0x9abed1: fn_009abed1(c); return true;
    case 0x9abedb: fn_009abedb(c); return true;
    case 0x9abee0: fn_009abee0(c); return true;
    case 0x9abef1: fn_009abef1(c); return true;
    case 0x9abefb: fn_009abefb(c); return true;
    case 0x9abf00: fn_009abf00(c); return true;
    case 0x9abf14: fn_009abf14(c); return true;
    case 0x9abf1e: fn_009abf1e(c); return true;
    case 0x9abf20: fn_009abf20(c); return true;
    case 0x9abf34: fn_009abf34(c); return true;
    case 0x9abf3e: fn_009abf3e(c); return true;
    case 0x9abf40: fn_009abf40(c); return true;
    case 0x9abf54: fn_009abf54(c); return true;
    case 0x9abf5e: fn_009abf5e(c); return true;
    case 0x9abf60: fn_009abf60(c); return true;
    case 0x9abf74: fn_009abf74(c); return true;
    case 0x9abf7e: fn_009abf7e(c); return true;
    case 0x9abf80: fn_009abf80(c); return true;
    case 0x9abf94: fn_009abf94(c); return true;
    case 0x9abf9e: fn_009abf9e(c); return true;
    case 0x9abfa0: fn_009abfa0(c); return true;
    case 0x9abfb4: fn_009abfb4(c); return true;
    case 0x9abfbe: fn_009abfbe(c); return true;
    case 0x9abfc0: fn_009abfc0(c); return true;
    case 0x9abfd4: fn_009abfd4(c); return true;
    case 0x9abfde: fn_009abfde(c); return true;
    case 0x9abfe0: fn_009abfe0(c); return true;
    case 0x9abff4: fn_009abff4(c); return true;
    case 0x9abffe: fn_009abffe(c); return true;
    case 0x9ac000: fn_009ac000(c); return true;
    case 0x9ac014: fn_009ac014(c); return true;
    case 0x9ac01e: fn_009ac01e(c); return true;
    case 0x9ac020: fn_009ac020(c); return true;
    case 0x9ac034: fn_009ac034(c); return true;
    case 0x9ac03e: fn_009ac03e(c); return true;
    case 0x9ac040: fn_009ac040(c); return true;
    case 0x9ac054: fn_009ac054(c); return true;
    case 0x9ac05e: fn_009ac05e(c); return true;
    case 0x9ac060: fn_009ac060(c); return true;
    case 0x9ac074: fn_009ac074(c); return true;
    case 0x9ac07e: fn_009ac07e(c); return true;
    case 0x9ac080: fn_009ac080(c); return true;
    case 0x9ac094: fn_009ac094(c); return true;
    case 0x9ac09e: fn_009ac09e(c); return true;
    case 0x9ac0a0: fn_009ac0a0(c); return true;
    case 0x9ac0b4: fn_009ac0b4(c); return true;
    case 0x9ac0be: fn_009ac0be(c); return true;
    case 0x9ac0c0: fn_009ac0c0(c); return true;
    case 0x9ac0d4: fn_009ac0d4(c); return true;
    case 0x9ac0de: fn_009ac0de(c); return true;
    case 0x9ac0e0: fn_009ac0e0(c); return true;
    case 0x9ac0f4: fn_009ac0f4(c); return true;
    case 0x9ac0fe: fn_009ac0fe(c); return true;
    case 0x9ac100: fn_009ac100(c); return true;
    case 0x9ac114: fn_009ac114(c); return true;
    case 0x9ac11e: fn_009ac11e(c); return true;
    case 0x9ac120: fn_009ac120(c); return true;
    case 0x9ac134: fn_009ac134(c); return true;
    case 0x9ac13e: fn_009ac13e(c); return true;
    case 0x9ac140: fn_009ac140(c); return true;
    case 0x9ac154: fn_009ac154(c); return true;
    case 0x9ac15e: fn_009ac15e(c); return true;
    case 0x9ac160: fn_009ac160(c); return true;
    case 0x9ac174: fn_009ac174(c); return true;
    case 0x9ac17e: fn_009ac17e(c); return true;
    case 0x9ac180: fn_009ac180(c); return true;
    case 0x9ac194: fn_009ac194(c); return true;
    case 0x9ac19e: fn_009ac19e(c); return true;
    case 0x9ac1a0: fn_009ac1a0(c); return true;
    case 0x9ac1b4: fn_009ac1b4(c); return true;
    case 0x9ac1be: fn_009ac1be(c); return true;
    case 0x9ac1c0: fn_009ac1c0(c); return true;
    case 0x9ac1d4: fn_009ac1d4(c); return true;
    case 0x9ac1de: fn_009ac1de(c); return true;
    case 0x9ac1e0: fn_009ac1e0(c); return true;
    case 0x9ac1f4: fn_009ac1f4(c); return true;
    case 0x9ac1fe: fn_009ac1fe(c); return true;
    case 0x9ac200: fn_009ac200(c); return true;
    case 0x9ac214: fn_009ac214(c); return true;
    case 0x9ac21e: fn_009ac21e(c); return true;
    case 0x9ac220: fn_009ac220(c); return true;
    case 0x9ac234: fn_009ac234(c); return true;
    case 0x9ac23e: fn_009ac23e(c); return true;
    case 0x9ac240: fn_009ac240(c); return true;
    case 0x9ac254: fn_009ac254(c); return true;
    case 0x9ac25e: fn_009ac25e(c); return true;
    case 0x9ac260: fn_009ac260(c); return true;
    case 0x9ac274: fn_009ac274(c); return true;
    case 0x9ac27e: fn_009ac27e(c); return true;
    case 0x9ac280: fn_009ac280(c); return true;
    case 0x9ac294: fn_009ac294(c); return true;
    case 0x9ac29e: fn_009ac29e(c); return true;
    case 0x9ac2a0: fn_009ac2a0(c); return true;
    case 0x9ac2b4: fn_009ac2b4(c); return true;
    case 0x9ac2be: fn_009ac2be(c); return true;
    case 0x9ac2c0: fn_009ac2c0(c); return true;
    case 0x9ac2d4: fn_009ac2d4(c); return true;
    case 0x9ac2de: fn_009ac2de(c); return true;
    case 0x9ac2e0: fn_009ac2e0(c); return true;
    case 0x9ac2f4: fn_009ac2f4(c); return true;
    case 0x9ac2fe: fn_009ac2fe(c); return true;
    case 0x9ac300: fn_009ac300(c); return true;
    case 0x9ac314: fn_009ac314(c); return true;
    case 0x9ac31e: fn_009ac31e(c); return true;
    case 0x9ac320: fn_009ac320(c); return true;
    case 0x9ac334: fn_009ac334(c); return true;
    case 0x9ac33e: fn_009ac33e(c); return true;
    case 0x9ac340: fn_009ac340(c); return true;
    case 0x9ac354: fn_009ac354(c); return true;
    case 0x9ac35e: fn_009ac35e(c); return true;
    case 0x9ac360: fn_009ac360(c); return true;
    case 0x9ac374: fn_009ac374(c); return true;
    case 0x9ac37e: fn_009ac37e(c); return true;
    case 0x9ac380: fn_009ac380(c); return true;
    case 0x9ac394: fn_009ac394(c); return true;
    case 0x9ac39e: fn_009ac39e(c); return true;
    case 0x9ac3a0: fn_009ac3a0(c); return true;
    case 0x9ac3b4: fn_009ac3b4(c); return true;
    case 0x9ac3be: fn_009ac3be(c); return true;
    case 0x9ac3c0: fn_009ac3c0(c); return true;
    case 0x9ac3d1: fn_009ac3d1(c); return true;
    case 0x9ac3db: fn_009ac3db(c); return true;
    case 0x9ac3e0: fn_009ac3e0(c); return true;
    case 0x9ac3f4: fn_009ac3f4(c); return true;
    case 0x9ac3fe: fn_009ac3fe(c); return true;
    case 0x9ac400: fn_009ac400(c); return true;
    case 0x9ac414: fn_009ac414(c); return true;
    case 0x9ac41e: fn_009ac41e(c); return true;
    case 0x9ac420: fn_009ac420(c); return true;
    case 0x9ac434: fn_009ac434(c); return true;
    case 0x9ac43e: fn_009ac43e(c); return true;
    case 0x9ac440: fn_009ac440(c); return true;
    case 0x9ac454: fn_009ac454(c); return true;
    case 0x9ac45e: fn_009ac45e(c); return true;
    case 0x9ac460: fn_009ac460(c); return true;
    case 0x9ac474: fn_009ac474(c); return true;
    case 0x9ac47e: fn_009ac47e(c); return true;
    case 0x9ac480: fn_009ac480(c); return true;
    case 0x9ac491: fn_009ac491(c); return true;
    case 0x9ac49b: fn_009ac49b(c); return true;
    case 0x9ac4a0: fn_009ac4a0(c); return true;
    case 0x9ac4b1: fn_009ac4b1(c); return true;
    case 0x9ac4bb: fn_009ac4bb(c); return true;
    case 0x9ac4c0: fn_009ac4c0(c); return true;
    case 0x9ac4d4: fn_009ac4d4(c); return true;
    case 0x9ac4de: fn_009ac4de(c); return true;
    case 0x9ac4e0: fn_009ac4e0(c); return true;
    case 0x9ac4f1: fn_009ac4f1(c); return true;
    case 0x9ac4fb: fn_009ac4fb(c); return true;
    case 0x9ac500: fn_009ac500(c); return true;
    case 0x9ac511: fn_009ac511(c); return true;
    case 0x9ac51b: fn_009ac51b(c); return true;
    case 0x9ac520: fn_009ac520(c); return true;
    case 0x9ac534: fn_009ac534(c); return true;
    case 0x9ac53e: fn_009ac53e(c); return true;
    case 0x9ac540: fn_009ac540(c); return true;
    case 0x9ac554: fn_009ac554(c); return true;
    case 0x9ac55e: fn_009ac55e(c); return true;
    case 0x9ac560: fn_009ac560(c); return true;
    case 0x9ac571: fn_009ac571(c); return true;
    case 0x9ac57b: fn_009ac57b(c); return true;
    case 0x9ac580: fn_009ac580(c); return true;
    case 0x9ac591: fn_009ac591(c); return true;
    case 0x9ac59b: fn_009ac59b(c); return true;
    case 0x9ac5a0: fn_009ac5a0(c); return true;
    case 0x9ac5b4: fn_009ac5b4(c); return true;
    case 0x9ac5be: fn_009ac5be(c); return true;
    case 0x9ac5c0: fn_009ac5c0(c); return true;
    case 0x9ac5d4: fn_009ac5d4(c); return true;
    case 0x9ac5de: fn_009ac5de(c); return true;
    case 0x9ac5e0: fn_009ac5e0(c); return true;
    case 0x9ac5f4: fn_009ac5f4(c); return true;
    case 0x9ac5fe: fn_009ac5fe(c); return true;
    case 0x9ac600: fn_009ac600(c); return true;
    case 0x9ac614: fn_009ac614(c); return true;
    case 0x9ac61e: fn_009ac61e(c); return true;
    case 0x9ac620: fn_009ac620(c); return true;
    case 0x9ac634: fn_009ac634(c); return true;
    case 0x9ac63e: fn_009ac63e(c); return true;
    case 0x9ac640: fn_009ac640(c); return true;
    case 0x9ac654: fn_009ac654(c); return true;
    case 0x9ac65e: fn_009ac65e(c); return true;
    case 0x9ac660: fn_009ac660(c); return true;
    case 0x9ac671: fn_009ac671(c); return true;
    case 0x9ac67b: fn_009ac67b(c); return true;
    case 0x9ac680: fn_009ac680(c); return true;
    case 0x9ac694: fn_009ac694(c); return true;
    case 0x9ac69e: fn_009ac69e(c); return true;
    case 0x9ac6a0: fn_009ac6a0(c); return true;
    case 0x9ac6b4: fn_009ac6b4(c); return true;
    case 0x9ac6be: fn_009ac6be(c); return true;
    case 0x9ac6c0: fn_009ac6c0(c); return true;
    case 0x9ac6d4: fn_009ac6d4(c); return true;
    case 0x9ac6de: fn_009ac6de(c); return true;
    case 0x9ac6e0: fn_009ac6e0(c); return true;
    case 0x9ac6f4: fn_009ac6f4(c); return true;
    case 0x9ac6fe: fn_009ac6fe(c); return true;
    case 0x9ac700: fn_009ac700(c); return true;
    case 0x9ac714: fn_009ac714(c); return true;
    case 0x9ac71e: fn_009ac71e(c); return true;
    case 0x9ac720: fn_009ac720(c); return true;
    case 0x9ac734: fn_009ac734(c); return true;
    case 0x9ac73e: fn_009ac73e(c); return true;
    case 0x9ac740: fn_009ac740(c); return true;
    case 0x9ac751: fn_009ac751(c); return true;
    case 0x9ac75b: fn_009ac75b(c); return true;
    case 0x9ac760: fn_009ac760(c); return true;
    case 0x9ac774: fn_009ac774(c); return true;
    case 0x9ac77e: fn_009ac77e(c); return true;
    case 0x9ac780: fn_009ac780(c); return true;
    case 0x9ac794: fn_009ac794(c); return true;
    case 0x9ac79e: fn_009ac79e(c); return true;
    case 0x9ac7a0: fn_009ac7a0(c); return true;
    case 0x9ac7b4: fn_009ac7b4(c); return true;
    case 0x9ac7be: fn_009ac7be(c); return true;
    case 0x9ac7c0: fn_009ac7c0(c); return true;
    case 0x9ac7d4: fn_009ac7d4(c); return true;
    case 0x9ac7de: fn_009ac7de(c); return true;
    case 0x9ac7e0: fn_009ac7e0(c); return true;
    case 0x9ac7f4: fn_009ac7f4(c); return true;
    case 0x9ac7fe: fn_009ac7fe(c); return true;
    case 0x9ac800: fn_009ac800(c); return true;
    case 0x9ac811: fn_009ac811(c); return true;
    case 0x9ac81b: fn_009ac81b(c); return true;
    case 0x9ac820: fn_009ac820(c); return true;
    case 0x9ac834: fn_009ac834(c); return true;
    case 0x9ac83e: fn_009ac83e(c); return true;
    case 0x9ac840: fn_009ac840(c); return true;
    case 0x9ac851: fn_009ac851(c); return true;
    case 0x9ac85b: fn_009ac85b(c); return true;
    case 0x9ac860: fn_009ac860(c); return true;
    case 0x9ac874: fn_009ac874(c); return true;
    case 0x9ac87e: fn_009ac87e(c); return true;
    case 0x9ac880: fn_009ac880(c); return true;
    case 0x9ac891: fn_009ac891(c); return true;
    case 0x9ac89b: fn_009ac89b(c); return true;
    case 0x9ac8a0: fn_009ac8a0(c); return true;
    case 0x9ac8b4: fn_009ac8b4(c); return true;
    case 0x9ac8be: fn_009ac8be(c); return true;
    case 0x9ac8c0: fn_009ac8c0(c); return true;
    case 0x9ac8d1: fn_009ac8d1(c); return true;
    case 0x9ac8db: fn_009ac8db(c); return true;
    case 0x9ac8e0: fn_009ac8e0(c); return true;
    case 0x9ac8f4: fn_009ac8f4(c); return true;
    case 0x9ac8fe: fn_009ac8fe(c); return true;
    case 0x9ac900: fn_009ac900(c); return true;
    case 0x9ac914: fn_009ac914(c); return true;
    case 0x9ac91e: fn_009ac91e(c); return true;
    case 0x9ac920: fn_009ac920(c); return true;
    case 0x9ac934: fn_009ac934(c); return true;
    case 0x9ac93e: fn_009ac93e(c); return true;
    case 0x9ac940: fn_009ac940(c); return true;
    case 0x9ac954: fn_009ac954(c); return true;
    case 0x9ac95e: fn_009ac95e(c); return true;
    case 0x9ac960: fn_009ac960(c); return true;
    case 0x9ac974: fn_009ac974(c); return true;
    case 0x9ac97e: fn_009ac97e(c); return true;
    case 0x9ac980: fn_009ac980(c); return true;
    case 0x9ac994: fn_009ac994(c); return true;
    case 0x9ac99e: fn_009ac99e(c); return true;
    case 0x9ac9a0: fn_009ac9a0(c); return true;
    case 0x9ac9b1: fn_009ac9b1(c); return true;
    case 0x9ac9bb: fn_009ac9bb(c); return true;
    case 0x9ac9c0: fn_009ac9c0(c); return true;
    case 0x9ac9d4: fn_009ac9d4(c); return true;
    case 0x9ac9de: fn_009ac9de(c); return true;
    case 0x9ac9e0: fn_009ac9e0(c); return true;
    case 0x9ac9f4: fn_009ac9f4(c); return true;
    case 0x9ac9fe: fn_009ac9fe(c); return true;
    case 0x9aca00: fn_009aca00(c); return true;
    case 0x9aca14: fn_009aca14(c); return true;
    case 0x9aca1e: fn_009aca1e(c); return true;
    case 0x9aca20: fn_009aca20(c); return true;
    case 0x9aca31: fn_009aca31(c); return true;
    case 0x9aca3b: fn_009aca3b(c); return true;
    case 0x9aca40: fn_009aca40(c); return true;
    case 0x9aca54: fn_009aca54(c); return true;
    case 0x9aca5e: fn_009aca5e(c); return true;
    case 0x9aca60: fn_009aca60(c); return true;
    case 0x9aca74: fn_009aca74(c); return true;
    case 0x9aca7e: fn_009aca7e(c); return true;
    case 0x9aca80: fn_009aca80(c); return true;
    case 0x9aca94: fn_009aca94(c); return true;
    case 0x9aca9e: fn_009aca9e(c); return true;
    case 0x9acaa0: fn_009acaa0(c); return true;
    case 0x9acab4: fn_009acab4(c); return true;
    case 0x9acabe: fn_009acabe(c); return true;
    case 0x9acac0: fn_009acac0(c); return true;
    case 0x9acad4: fn_009acad4(c); return true;
    case 0x9acade: fn_009acade(c); return true;
    case 0x9acae0: fn_009acae0(c); return true;
    case 0x9acaf4: fn_009acaf4(c); return true;
    case 0x9acafe: fn_009acafe(c); return true;
    case 0x9acb00: fn_009acb00(c); return true;
    case 0x9acb14: fn_009acb14(c); return true;
    case 0x9acb1e: fn_009acb1e(c); return true;
    case 0x9acb20: fn_009acb20(c); return true;
    case 0x9acb34: fn_009acb34(c); return true;
    case 0x9acb3e: fn_009acb3e(c); return true;
    case 0x9acb40: fn_009acb40(c); return true;
    case 0x9acb54: fn_009acb54(c); return true;
    case 0x9acb5e: fn_009acb5e(c); return true;
    case 0x9acb60: fn_009acb60(c); return true;
    case 0x9acb74: fn_009acb74(c); return true;
    case 0x9acb7e: fn_009acb7e(c); return true;
    case 0x9acb80: fn_009acb80(c); return true;
    case 0x9acb94: fn_009acb94(c); return true;
    case 0x9acb9e: fn_009acb9e(c); return true;
    case 0x9acba0: fn_009acba0(c); return true;
    case 0x9acbb4: fn_009acbb4(c); return true;
    case 0x9acbbe: fn_009acbbe(c); return true;
    case 0x9acbc0: fn_009acbc0(c); return true;
    case 0x9acbd4: fn_009acbd4(c); return true;
    case 0x9acbde: fn_009acbde(c); return true;
    case 0x9acbe0: fn_009acbe0(c); return true;
    case 0x9acbf4: fn_009acbf4(c); return true;
    case 0x9acbfe: fn_009acbfe(c); return true;
    case 0x9acc00: fn_009acc00(c); return true;
    case 0x9acc14: fn_009acc14(c); return true;
    case 0x9acc1e: fn_009acc1e(c); return true;
    case 0x9acc20: fn_009acc20(c); return true;
    case 0x9acc34: fn_009acc34(c); return true;
    case 0x9acc3e: fn_009acc3e(c); return true;
    case 0x9acc40: fn_009acc40(c); return true;
    case 0x9acc54: fn_009acc54(c); return true;
    case 0x9acc5e: fn_009acc5e(c); return true;
    case 0x9acc60: fn_009acc60(c); return true;
    case 0x9acc74: fn_009acc74(c); return true;
    case 0x9acc7e: fn_009acc7e(c); return true;
    case 0x9acc80: fn_009acc80(c); return true;
    case 0x9acc91: fn_009acc91(c); return true;
    case 0x9acc9b: fn_009acc9b(c); return true;
    case 0x9acca0: fn_009acca0(c); return true;
    case 0x9accb4: fn_009accb4(c); return true;
    case 0x9accbe: fn_009accbe(c); return true;
    case 0x9accc0: fn_009accc0(c); return true;
    case 0x9accd4: fn_009accd4(c); return true;
    case 0x9accde: fn_009accde(c); return true;
    case 0x9acce0: fn_009acce0(c); return true;
    case 0x9accf4: fn_009accf4(c); return true;
    case 0x9accfe: fn_009accfe(c); return true;
    case 0x9acd00: fn_009acd00(c); return true;
    case 0x9acd14: fn_009acd14(c); return true;
    case 0x9acd1e: fn_009acd1e(c); return true;
    case 0x9acd20: fn_009acd20(c); return true;
    case 0x9acd34: fn_009acd34(c); return true;
    case 0x9acd3e: fn_009acd3e(c); return true;
    case 0x9acd40: fn_009acd40(c); return true;
    case 0x9acd54: fn_009acd54(c); return true;
    case 0x9acd5e: fn_009acd5e(c); return true;
    case 0x9acd60: fn_009acd60(c); return true;
    case 0x9acd74: fn_009acd74(c); return true;
    case 0x9acd7e: fn_009acd7e(c); return true;
    case 0x9acd80: fn_009acd80(c); return true;
    case 0x9acd94: fn_009acd94(c); return true;
    case 0x9acd9e: fn_009acd9e(c); return true;
    case 0x9acda0: fn_009acda0(c); return true;
    case 0x9acdb4: fn_009acdb4(c); return true;
    case 0x9acdbe: fn_009acdbe(c); return true;
    case 0x9acdc0: fn_009acdc0(c); return true;
    case 0x9acdd4: fn_009acdd4(c); return true;
    case 0x9acdde: fn_009acdde(c); return true;
    case 0x9acde0: fn_009acde0(c); return true;
    case 0x9acdf4: fn_009acdf4(c); return true;
    case 0x9acdfe: fn_009acdfe(c); return true;
    case 0x9ace00: fn_009ace00(c); return true;
    case 0x9ace14: fn_009ace14(c); return true;
    case 0x9ace1e: fn_009ace1e(c); return true;
    case 0x9ace20: fn_009ace20(c); return true;
    case 0x9ace31: fn_009ace31(c); return true;
    case 0x9ace3b: fn_009ace3b(c); return true;
    case 0x9ace40: fn_009ace40(c); return true;
    case 0x9ace54: fn_009ace54(c); return true;
    case 0x9ace5e: fn_009ace5e(c); return true;
    case 0x9ace60: fn_009ace60(c); return true;
    case 0x9ace74: fn_009ace74(c); return true;
    case 0x9ace7e: fn_009ace7e(c); return true;
    case 0x9ace80: fn_009ace80(c); return true;
    case 0x9ace94: fn_009ace94(c); return true;
    case 0x9ace9e: fn_009ace9e(c); return true;
    case 0x9acea0: fn_009acea0(c); return true;
    case 0x9aceb4: fn_009aceb4(c); return true;
    case 0x9acebe: fn_009acebe(c); return true;
    case 0x9acec0: fn_009acec0(c); return true;
    case 0x9aced4: fn_009aced4(c); return true;
    case 0x9acede: fn_009acede(c); return true;
    case 0x9acee0: fn_009acee0(c); return true;
    case 0x9acef4: fn_009acef4(c); return true;
    case 0x9acefe: fn_009acefe(c); return true;
    case 0x9acf00: fn_009acf00(c); return true;
    case 0x9acf14: fn_009acf14(c); return true;
    case 0x9acf1e: fn_009acf1e(c); return true;
    case 0x9acf20: fn_009acf20(c); return true;
    case 0x9acf34: fn_009acf34(c); return true;
    case 0x9acf3e: fn_009acf3e(c); return true;
    case 0x9acf40: fn_009acf40(c); return true;
    case 0x9acf54: fn_009acf54(c); return true;
    case 0x9acf5e: fn_009acf5e(c); return true;
    case 0x9acf60: fn_009acf60(c); return true;
    case 0x9acf74: fn_009acf74(c); return true;
    case 0x9acf7e: fn_009acf7e(c); return true;
    case 0x9acf80: fn_009acf80(c); return true;
    case 0x9acf91: fn_009acf91(c); return true;
    case 0x9acf9b: fn_009acf9b(c); return true;
    case 0x9acfa0: fn_009acfa0(c); return true;
    case 0x9acfb4: fn_009acfb4(c); return true;
    case 0x9acfbe: fn_009acfbe(c); return true;
    case 0x9acfc0: fn_009acfc0(c); return true;
    case 0x9acfd4: fn_009acfd4(c); return true;
    case 0x9acfde: fn_009acfde(c); return true;
    case 0x9acfe0: fn_009acfe0(c); return true;
    case 0x9acff1: fn_009acff1(c); return true;
    case 0x9acffb: fn_009acffb(c); return true;
    case 0x9ad000: fn_009ad000(c); return true;
    case 0x9ad014: fn_009ad014(c); return true;
    case 0x9ad01e: fn_009ad01e(c); return true;
    case 0x9ad020: fn_009ad020(c); return true;
    case 0x9ad034: fn_009ad034(c); return true;
    case 0x9ad03e: fn_009ad03e(c); return true;
    case 0x9ad040: fn_009ad040(c); return true;
    case 0x9ad054: fn_009ad054(c); return true;
    case 0x9ad05e: fn_009ad05e(c); return true;
    case 0x9ad060: fn_009ad060(c); return true;
    case 0x9ad074: fn_009ad074(c); return true;
    case 0x9ad07e: fn_009ad07e(c); return true;
    case 0x9ad080: fn_009ad080(c); return true;
    case 0x9ad094: fn_009ad094(c); return true;
    case 0x9ad09e: fn_009ad09e(c); return true;
    case 0x9ad0a0: fn_009ad0a0(c); return true;
    case 0x9ad0b4: fn_009ad0b4(c); return true;
    case 0x9ad0be: fn_009ad0be(c); return true;
    case 0x9ad0c0: fn_009ad0c0(c); return true;
    case 0x9ad0d4: fn_009ad0d4(c); return true;
    case 0x9ad0de: fn_009ad0de(c); return true;
    case 0x9ad0e0: fn_009ad0e0(c); return true;
    case 0x9ad0f4: fn_009ad0f4(c); return true;
    case 0x9ad0fe: fn_009ad0fe(c); return true;
    case 0x9ad100: fn_009ad100(c); return true;
    case 0x9ad114: fn_009ad114(c); return true;
    case 0x9ad11e: fn_009ad11e(c); return true;
    case 0x9ad120: fn_009ad120(c); return true;
    case 0x9ad134: fn_009ad134(c); return true;
    case 0x9ad13e: fn_009ad13e(c); return true;
    case 0x9ad140: fn_009ad140(c); return true;
    case 0x9ad154: fn_009ad154(c); return true;
    case 0x9ad15e: fn_009ad15e(c); return true;
    case 0x9ad160: fn_009ad160(c); return true;
    case 0x9ad174: fn_009ad174(c); return true;
    case 0x9ad17e: fn_009ad17e(c); return true;
    case 0x9ad180: fn_009ad180(c); return true;
    case 0x9ad194: fn_009ad194(c); return true;
    case 0x9ad19e: fn_009ad19e(c); return true;
    case 0x9ad1a0: fn_009ad1a0(c); return true;
    case 0x9ad1b4: fn_009ad1b4(c); return true;
    case 0x9ad1be: fn_009ad1be(c); return true;
    case 0x9ad1c0: fn_009ad1c0(c); return true;
    case 0x9ad1d4: fn_009ad1d4(c); return true;
    case 0x9ad1de: fn_009ad1de(c); return true;
    case 0x9ad1e0: fn_009ad1e0(c); return true;
    case 0x9ad1f4: fn_009ad1f4(c); return true;
    case 0x9ad1fe: fn_009ad1fe(c); return true;
    case 0x9ad200: fn_009ad200(c); return true;
    case 0x9ad211: fn_009ad211(c); return true;
    case 0x9ad21b: fn_009ad21b(c); return true;
    case 0x9ad220: fn_009ad220(c); return true;
    case 0x9ad231: fn_009ad231(c); return true;
    case 0x9ad23b: fn_009ad23b(c); return true;
    case 0x9ad240: fn_009ad240(c); return true;
    case 0x9ad251: fn_009ad251(c); return true;
    case 0x9ad25b: fn_009ad25b(c); return true;
    case 0x9ad260: fn_009ad260(c); return true;
    case 0x9ad271: fn_009ad271(c); return true;
    case 0x9ad27b: fn_009ad27b(c); return true;
    case 0x9ad280: fn_009ad280(c); return true;
    case 0x9ad291: fn_009ad291(c); return true;
    case 0x9ad29b: fn_009ad29b(c); return true;
    case 0x9ad2a0: fn_009ad2a0(c); return true;
    case 0x9ad2b4: fn_009ad2b4(c); return true;
    case 0x9ad2be: fn_009ad2be(c); return true;
    case 0x9ad2c0: fn_009ad2c0(c); return true;
    case 0x9ad2d4: fn_009ad2d4(c); return true;
    case 0x9ad2de: fn_009ad2de(c); return true;
    case 0x9ad2e0: fn_009ad2e0(c); return true;
    case 0x9ad2f4: fn_009ad2f4(c); return true;
    case 0x9ad2fe: fn_009ad2fe(c); return true;
    case 0x9ad300: fn_009ad300(c); return true;
    case 0x9ad311: fn_009ad311(c); return true;
    case 0x9ad31b: fn_009ad31b(c); return true;
    case 0x9ad320: fn_009ad320(c); return true;
    case 0x9ad334: fn_009ad334(c); return true;
    case 0x9ad33e: fn_009ad33e(c); return true;
    case 0x9ad340: fn_009ad340(c); return true;
    case 0x9ad354: fn_009ad354(c); return true;
    case 0x9ad35e: fn_009ad35e(c); return true;
    case 0x9ad360: fn_009ad360(c); return true;
    case 0x9ad374: fn_009ad374(c); return true;
    case 0x9ad37e: fn_009ad37e(c); return true;
    case 0x9ad380: fn_009ad380(c); return true;
    case 0x9ad394: fn_009ad394(c); return true;
    case 0x9ad39e: fn_009ad39e(c); return true;
    case 0x9ad3a0: fn_009ad3a0(c); return true;
    case 0x9ad3b4: fn_009ad3b4(c); return true;
    case 0x9ad3be: fn_009ad3be(c); return true;
    case 0x9ad3c0: fn_009ad3c0(c); return true;
    case 0x9ad3d4: fn_009ad3d4(c); return true;
    case 0x9ad3de: fn_009ad3de(c); return true;
    case 0x9ad3e0: fn_009ad3e0(c); return true;
    case 0x9ad3f4: fn_009ad3f4(c); return true;
    case 0x9ad3fe: fn_009ad3fe(c); return true;
    case 0x9ad400: fn_009ad400(c); return true;
    case 0x9ad414: fn_009ad414(c); return true;
    case 0x9ad41e: fn_009ad41e(c); return true;
    case 0x9ad420: fn_009ad420(c); return true;
    case 0x9ad434: fn_009ad434(c); return true;
    case 0x9ad43e: fn_009ad43e(c); return true;
    case 0x9ad440: fn_009ad440(c); return true;
    case 0x9ad454: fn_009ad454(c); return true;
    case 0x9ad45e: fn_009ad45e(c); return true;
    case 0x9ad460: fn_009ad460(c); return true;
    case 0x9ad474: fn_009ad474(c); return true;
    case 0x9ad47e: fn_009ad47e(c); return true;
    case 0x9ad480: fn_009ad480(c); return true;
    case 0x9ad491: fn_009ad491(c); return true;
    case 0x9ad49b: fn_009ad49b(c); return true;
    case 0x9ad4a0: fn_009ad4a0(c); return true;
    case 0x9ad4b4: fn_009ad4b4(c); return true;
    case 0x9ad4be: fn_009ad4be(c); return true;
    case 0x9ad4c0: fn_009ad4c0(c); return true;
    case 0x9ad4d4: fn_009ad4d4(c); return true;
    case 0x9ad4de: fn_009ad4de(c); return true;
    case 0x9ad4e0: fn_009ad4e0(c); return true;
    case 0x9ad4f4: fn_009ad4f4(c); return true;
    case 0x9ad4fe: fn_009ad4fe(c); return true;
    case 0x9ad500: fn_009ad500(c); return true;
    case 0x9ad514: fn_009ad514(c); return true;
    case 0x9ad51e: fn_009ad51e(c); return true;
    case 0x9ad520: fn_009ad520(c); return true;
    case 0x9ad531: fn_009ad531(c); return true;
    case 0x9ad53b: fn_009ad53b(c); return true;
    case 0x9ad540: fn_009ad540(c); return true;
    case 0x9ad554: fn_009ad554(c); return true;
    case 0x9ad55e: fn_009ad55e(c); return true;
    case 0x9ad560: fn_009ad560(c); return true;
    case 0x9ad574: fn_009ad574(c); return true;
    case 0x9ad57e: fn_009ad57e(c); return true;
    case 0x9ad580: fn_009ad580(c); return true;
    case 0x9ad591: fn_009ad591(c); return true;
    case 0x9ad59b: fn_009ad59b(c); return true;
    case 0x9ad5a0: fn_009ad5a0(c); return true;
    case 0x9ad5b4: fn_009ad5b4(c); return true;
    case 0x9ad5be: fn_009ad5be(c); return true;
    case 0x9ad5c0: fn_009ad5c0(c); return true;
    case 0x9ad5d4: fn_009ad5d4(c); return true;
    case 0x9ad5de: fn_009ad5de(c); return true;
    case 0x9ad5e0: fn_009ad5e0(c); return true;
    case 0x9ad5f1: fn_009ad5f1(c); return true;
    case 0x9ad5fb: fn_009ad5fb(c); return true;
    case 0x9ad600: fn_009ad600(c); return true;
    case 0x9ad611: fn_009ad611(c); return true;
    case 0x9ad61b: fn_009ad61b(c); return true;
    case 0x9ad620: fn_009ad620(c); return true;
    case 0x9ad631: fn_009ad631(c); return true;
    case 0x9ad63b: fn_009ad63b(c); return true;
    case 0x9ad640: fn_009ad640(c); return true;
    case 0x9ad654: fn_009ad654(c); return true;
    case 0x9ad65e: fn_009ad65e(c); return true;
    case 0x9ad660: fn_009ad660(c); return true;
    case 0x9ad674: fn_009ad674(c); return true;
    case 0x9ad67e: fn_009ad67e(c); return true;
    case 0x9ad680: fn_009ad680(c); return true;
    case 0x9ad691: fn_009ad691(c); return true;
    case 0x9ad69b: fn_009ad69b(c); return true;
    case 0x9ad6a0: fn_009ad6a0(c); return true;
    case 0x9ad6b4: fn_009ad6b4(c); return true;
    case 0x9ad6be: fn_009ad6be(c); return true;
    case 0x9ad6c0: fn_009ad6c0(c); return true;
    case 0x9ad6d4: fn_009ad6d4(c); return true;
    case 0x9ad6de: fn_009ad6de(c); return true;
    case 0x9ad6e0: fn_009ad6e0(c); return true;
    case 0x9ad6f1: fn_009ad6f1(c); return true;
    case 0x9ad6fb: fn_009ad6fb(c); return true;
    case 0x9ad700: fn_009ad700(c); return true;
    case 0x9ad714: fn_009ad714(c); return true;
    case 0x9ad71e: fn_009ad71e(c); return true;
    case 0x9ad720: fn_009ad720(c); return true;
    case 0x9ad731: fn_009ad731(c); return true;
    case 0x9ad73b: fn_009ad73b(c); return true;
    case 0x9ad740: fn_009ad740(c); return true;
    case 0x9ad754: fn_009ad754(c); return true;
    case 0x9ad75e: fn_009ad75e(c); return true;
    case 0x9ad760: fn_009ad760(c); return true;
    case 0x9ad774: fn_009ad774(c); return true;
    case 0x9ad77e: fn_009ad77e(c); return true;
    case 0x9ad780: fn_009ad780(c); return true;
    case 0x9ad794: fn_009ad794(c); return true;
    case 0x9ad79e: fn_009ad79e(c); return true;
    case 0x9ad7a0: fn_009ad7a0(c); return true;
    case 0x9ad7b4: fn_009ad7b4(c); return true;
    case 0x9ad7be: fn_009ad7be(c); return true;
    case 0x9ad7c0: fn_009ad7c0(c); return true;
    case 0x9ad7d4: fn_009ad7d4(c); return true;
    case 0x9ad7de: fn_009ad7de(c); return true;
    case 0x9ad7e0: fn_009ad7e0(c); return true;
    case 0x9ad7f1: fn_009ad7f1(c); return true;
    case 0x9ad7fb: fn_009ad7fb(c); return true;
    case 0x9ad800: fn_009ad800(c); return true;
    case 0x9ad811: fn_009ad811(c); return true;
    case 0x9ad81b: fn_009ad81b(c); return true;
    case 0x9ad820: fn_009ad820(c); return true;
    case 0x9ad834: fn_009ad834(c); return true;
    case 0x9ad83e: fn_009ad83e(c); return true;
    case 0x9ad840: fn_009ad840(c); return true;
    case 0x9ad854: fn_009ad854(c); return true;
    case 0x9ad85e: fn_009ad85e(c); return true;
    case 0x9ad860: fn_009ad860(c); return true;
    case 0x9ad874: fn_009ad874(c); return true;
    case 0x9ad87e: fn_009ad87e(c); return true;
    case 0x9ad880: fn_009ad880(c); return true;
    case 0x9ad891: fn_009ad891(c); return true;
    case 0x9ad89b: fn_009ad89b(c); return true;
    case 0x9ad8a0: fn_009ad8a0(c); return true;
    case 0x9ad8b4: fn_009ad8b4(c); return true;
    case 0x9ad8be: fn_009ad8be(c); return true;
    case 0x9ad8c0: fn_009ad8c0(c); return true;
    case 0x9ad8d4: fn_009ad8d4(c); return true;
    case 0x9ad8de: fn_009ad8de(c); return true;
    case 0x9ad8e0: fn_009ad8e0(c); return true;
    case 0x9ad8f4: fn_009ad8f4(c); return true;
    case 0x9ad8fe: fn_009ad8fe(c); return true;
    case 0x9ad900: fn_009ad900(c); return true;
    case 0x9ad914: fn_009ad914(c); return true;
    case 0x9ad91e: fn_009ad91e(c); return true;
    case 0x9ad920: fn_009ad920(c); return true;
    case 0x9ad934: fn_009ad934(c); return true;
    case 0x9ad93e: fn_009ad93e(c); return true;
    case 0x9ad940: fn_009ad940(c); return true;
    case 0x9ad954: fn_009ad954(c); return true;
    case 0x9ad95e: fn_009ad95e(c); return true;
    case 0x9ad960: fn_009ad960(c); return true;
    case 0x9ad971: fn_009ad971(c); return true;
    case 0x9ad97b: fn_009ad97b(c); return true;
    case 0x9ad980: fn_009ad980(c); return true;
    case 0x9ad991: fn_009ad991(c); return true;
    case 0x9ad99b: fn_009ad99b(c); return true;
    case 0x9ad9a0: fn_009ad9a0(c); return true;
    case 0x9ad9b4: fn_009ad9b4(c); return true;
    case 0x9ad9be: fn_009ad9be(c); return true;
    case 0x9ad9c0: fn_009ad9c0(c); return true;
    case 0x9ad9d4: fn_009ad9d4(c); return true;
    case 0x9ad9de: fn_009ad9de(c); return true;
    case 0x9ad9e0: fn_009ad9e0(c); return true;
    case 0x9ad9f4: fn_009ad9f4(c); return true;
    case 0x9ad9fe: fn_009ad9fe(c); return true;
    case 0x9ada00: fn_009ada00(c); return true;
    case 0x9ada14: fn_009ada14(c); return true;
    case 0x9ada1e: fn_009ada1e(c); return true;
    case 0x9ada20: fn_009ada20(c); return true;
    case 0x9ada34: fn_009ada34(c); return true;
    case 0x9ada3e: fn_009ada3e(c); return true;
    case 0x9ada40: fn_009ada40(c); return true;
    case 0x9ada54: fn_009ada54(c); return true;
    case 0x9ada5e: fn_009ada5e(c); return true;
    case 0x9ada60: fn_009ada60(c); return true;
    case 0x9ada74: fn_009ada74(c); return true;
    case 0x9ada7e: fn_009ada7e(c); return true;
    case 0x9ada80: fn_009ada80(c); return true;
    case 0x9ada94: fn_009ada94(c); return true;
    case 0x9ada9e: fn_009ada9e(c); return true;
    case 0x9adaa0: fn_009adaa0(c); return true;
    case 0x9adab4: fn_009adab4(c); return true;
    case 0x9adabe: fn_009adabe(c); return true;
    case 0x9adac0: fn_009adac0(c); return true;
    case 0x9adad4: fn_009adad4(c); return true;
    case 0x9adade: fn_009adade(c); return true;
    case 0x9adae0: fn_009adae0(c); return true;
    case 0x9adaf4: fn_009adaf4(c); return true;
    case 0x9adafe: fn_009adafe(c); return true;
    case 0x9adb00: fn_009adb00(c); return true;
    case 0x9adb14: fn_009adb14(c); return true;
    case 0x9adb1e: fn_009adb1e(c); return true;
    case 0x9adb20: fn_009adb20(c); return true;
    case 0x9adb34: fn_009adb34(c); return true;
    case 0x9adb3e: fn_009adb3e(c); return true;
    case 0x9adb40: fn_009adb40(c); return true;
    case 0x9adb54: fn_009adb54(c); return true;
    case 0x9adb5e: fn_009adb5e(c); return true;
    case 0x9adb60: fn_009adb60(c); return true;
    case 0x9adb74: fn_009adb74(c); return true;
    case 0x9adb7e: fn_009adb7e(c); return true;
    case 0x9adb80: fn_009adb80(c); return true;
    case 0x9adb94: fn_009adb94(c); return true;
    case 0x9adb9e: fn_009adb9e(c); return true;
    case 0x9adba0: fn_009adba0(c); return true;
    case 0x9adbb4: fn_009adbb4(c); return true;
    case 0x9adbbe: fn_009adbbe(c); return true;
    case 0x9adbc0: fn_009adbc0(c); return true;
    case 0x9adbd4: fn_009adbd4(c); return true;
    case 0x9adbde: fn_009adbde(c); return true;
    case 0x9adbe0: fn_009adbe0(c); return true;
    case 0x9adbf4: fn_009adbf4(c); return true;
    case 0x9adbfe: fn_009adbfe(c); return true;
    case 0x9adc00: fn_009adc00(c); return true;
    case 0x9adc14: fn_009adc14(c); return true;
    case 0x9adc1e: fn_009adc1e(c); return true;
    case 0x9adc20: fn_009adc20(c); return true;
    case 0x9adc34: fn_009adc34(c); return true;
    case 0x9adc3e: fn_009adc3e(c); return true;
    case 0x9adc40: fn_009adc40(c); return true;
    case 0x9adc54: fn_009adc54(c); return true;
    case 0x9adc5e: fn_009adc5e(c); return true;
    case 0x9adc60: fn_009adc60(c); return true;
    case 0x9adc74: fn_009adc74(c); return true;
    case 0x9adc7e: fn_009adc7e(c); return true;
    case 0x9adc80: fn_009adc80(c); return true;
    case 0x9adc94: fn_009adc94(c); return true;
    case 0x9adc9e: fn_009adc9e(c); return true;
    case 0x9adca0: fn_009adca0(c); return true;
    case 0x9adcb4: fn_009adcb4(c); return true;
    case 0x9adcbe: fn_009adcbe(c); return true;
    case 0x9adcc0: fn_009adcc0(c); return true;
    case 0x9adcd4: fn_009adcd4(c); return true;
    case 0x9adcde: fn_009adcde(c); return true;
    case 0x9adce0: fn_009adce0(c); return true;
    case 0x9adcf4: fn_009adcf4(c); return true;
    case 0x9adcfe: fn_009adcfe(c); return true;
    case 0x9add00: fn_009add00(c); return true;
    case 0x9add14: fn_009add14(c); return true;
    case 0x9add1e: fn_009add1e(c); return true;
    case 0x9add20: fn_009add20(c); return true;
    case 0x9add34: fn_009add34(c); return true;
    case 0x9add3e: fn_009add3e(c); return true;
    case 0x9add40: fn_009add40(c); return true;
    case 0x9add54: fn_009add54(c); return true;
    case 0x9add5e: fn_009add5e(c); return true;
    case 0x9add60: fn_009add60(c); return true;
    case 0x9add74: fn_009add74(c); return true;
    case 0x9add7e: fn_009add7e(c); return true;
    case 0x9add80: fn_009add80(c); return true;
    case 0x9add94: fn_009add94(c); return true;
    case 0x9add9e: fn_009add9e(c); return true;
    case 0x9adda0: fn_009adda0(c); return true;
    case 0x9addb4: fn_009addb4(c); return true;
    case 0x9addbe: fn_009addbe(c); return true;
    case 0x9addc0: fn_009addc0(c); return true;
    case 0x9addd4: fn_009addd4(c); return true;
    case 0x9addde: fn_009addde(c); return true;
    case 0x9adde0: fn_009adde0(c); return true;
    case 0x9addf4: fn_009addf4(c); return true;
    case 0x9addfe: fn_009addfe(c); return true;
    case 0x9ade00: fn_009ade00(c); return true;
    case 0x9ade14: fn_009ade14(c); return true;
    case 0x9ade1e: fn_009ade1e(c); return true;
    case 0x9ade20: fn_009ade20(c); return true;
    case 0x9ade34: fn_009ade34(c); return true;
    case 0x9ade3e: fn_009ade3e(c); return true;
    case 0x9ade40: fn_009ade40(c); return true;
    case 0x9ade54: fn_009ade54(c); return true;
    case 0x9ade5e: fn_009ade5e(c); return true;
    case 0x9ade60: fn_009ade60(c); return true;
    case 0x9ade74: fn_009ade74(c); return true;
    case 0x9ade7e: fn_009ade7e(c); return true;
    case 0x9ade80: fn_009ade80(c); return true;
    case 0x9ade94: fn_009ade94(c); return true;
    case 0x9ade9e: fn_009ade9e(c); return true;
    case 0x9adea0: fn_009adea0(c); return true;
    case 0x9adeb4: fn_009adeb4(c); return true;
    case 0x9adebe: fn_009adebe(c); return true;
    case 0x9adec0: fn_009adec0(c); return true;
    case 0x9aded4: fn_009aded4(c); return true;
    case 0x9adede: fn_009adede(c); return true;
    case 0x9adee0: fn_009adee0(c); return true;
    case 0x9adef4: fn_009adef4(c); return true;
    case 0x9adefe: fn_009adefe(c); return true;
    case 0x9adf00: fn_009adf00(c); return true;
    case 0x9adf14: fn_009adf14(c); return true;
    case 0x9adf1e: fn_009adf1e(c); return true;
    case 0x9adf20: fn_009adf20(c); return true;
    case 0x9adf34: fn_009adf34(c); return true;
    case 0x9adf3e: fn_009adf3e(c); return true;
    case 0x9adf40: fn_009adf40(c); return true;
    case 0x9adf54: fn_009adf54(c); return true;
    case 0x9adf5e: fn_009adf5e(c); return true;
    case 0x9adf60: fn_009adf60(c); return true;
    case 0x9adf74: fn_009adf74(c); return true;
    case 0x9adf7e: fn_009adf7e(c); return true;
    case 0x9adf80: fn_009adf80(c); return true;
    case 0x9adf94: fn_009adf94(c); return true;
    case 0x9adf9e: fn_009adf9e(c); return true;
    case 0x9adfa0: fn_009adfa0(c); return true;
    case 0x9adfb4: fn_009adfb4(c); return true;
    case 0x9adfbe: fn_009adfbe(c); return true;
    case 0x9adfc0: fn_009adfc0(c); return true;
    case 0x9adfd4: fn_009adfd4(c); return true;
    case 0x9adfde: fn_009adfde(c); return true;
    case 0x9adfe0: fn_009adfe0(c); return true;
    case 0x9adff4: fn_009adff4(c); return true;
    case 0x9adffe: fn_009adffe(c); return true;
    case 0x9ae000: fn_009ae000(c); return true;
    case 0x9ae014: fn_009ae014(c); return true;
    case 0x9ae01e: fn_009ae01e(c); return true;
    case 0x9ae020: fn_009ae020(c); return true;
    case 0x9ae034: fn_009ae034(c); return true;
    case 0x9ae03e: fn_009ae03e(c); return true;
    case 0x9ae040: fn_009ae040(c); return true;
    case 0x9ae054: fn_009ae054(c); return true;
    case 0x9ae05e: fn_009ae05e(c); return true;
    case 0x9ae060: fn_009ae060(c); return true;
    case 0x9ae074: fn_009ae074(c); return true;
    case 0x9ae07e: fn_009ae07e(c); return true;
    case 0x9ae080: fn_009ae080(c); return true;
    case 0x9ae094: fn_009ae094(c); return true;
    case 0x9ae09e: fn_009ae09e(c); return true;
    case 0x9ae0a0: fn_009ae0a0(c); return true;
    case 0x9ae0b4: fn_009ae0b4(c); return true;
    case 0x9ae0be: fn_009ae0be(c); return true;
    case 0x9ae0c0: fn_009ae0c0(c); return true;
    case 0x9ae0d4: fn_009ae0d4(c); return true;
    case 0x9ae0de: fn_009ae0de(c); return true;
    case 0x9ae0e0: fn_009ae0e0(c); return true;
    case 0x9ae0f4: fn_009ae0f4(c); return true;
    case 0x9ae0fe: fn_009ae0fe(c); return true;
    case 0x9ae100: fn_009ae100(c); return true;
    case 0x9ae114: fn_009ae114(c); return true;
    case 0x9ae11e: fn_009ae11e(c); return true;
    case 0x9ae120: fn_009ae120(c); return true;
    case 0x9ae134: fn_009ae134(c); return true;
    case 0x9ae13e: fn_009ae13e(c); return true;
    case 0x9ae140: fn_009ae140(c); return true;
    case 0x9ae154: fn_009ae154(c); return true;
    case 0x9ae15e: fn_009ae15e(c); return true;
    case 0x9ae160: fn_009ae160(c); return true;
    case 0x9ae174: fn_009ae174(c); return true;
    case 0x9ae17e: fn_009ae17e(c); return true;
    case 0x9ae180: fn_009ae180(c); return true;
    case 0x9ae194: fn_009ae194(c); return true;
    case 0x9ae19e: fn_009ae19e(c); return true;
    case 0x9ae1a0: fn_009ae1a0(c); return true;
    case 0x9ae1b4: fn_009ae1b4(c); return true;
    case 0x9ae1be: fn_009ae1be(c); return true;
    case 0x9ae1c0: fn_009ae1c0(c); return true;
    case 0x9ae1d4: fn_009ae1d4(c); return true;
    case 0x9ae1de: fn_009ae1de(c); return true;
    case 0x9ae1e0: fn_009ae1e0(c); return true;
    case 0x9ae1f4: fn_009ae1f4(c); return true;
    case 0x9ae1fe: fn_009ae1fe(c); return true;
    case 0x9ae200: fn_009ae200(c); return true;
    case 0x9ae214: fn_009ae214(c); return true;
    case 0x9ae21e: fn_009ae21e(c); return true;
    case 0x9ae220: fn_009ae220(c); return true;
    case 0x9ae234: fn_009ae234(c); return true;
    case 0x9ae23e: fn_009ae23e(c); return true;
    case 0x9ae240: fn_009ae240(c); return true;
    case 0x9ae254: fn_009ae254(c); return true;
    case 0x9ae25e: fn_009ae25e(c); return true;
    case 0x9ae260: fn_009ae260(c); return true;
    case 0x9ae274: fn_009ae274(c); return true;
    case 0x9ae27e: fn_009ae27e(c); return true;
    case 0x9ae280: fn_009ae280(c); return true;
    case 0x9ae294: fn_009ae294(c); return true;
    case 0x9ae29e: fn_009ae29e(c); return true;
    case 0x9ae2a0: fn_009ae2a0(c); return true;
    case 0x9ae2b4: fn_009ae2b4(c); return true;
    case 0x9ae2be: fn_009ae2be(c); return true;
    case 0x9ae2c0: fn_009ae2c0(c); return true;
    case 0x9ae2d4: fn_009ae2d4(c); return true;
    case 0x9ae2de: fn_009ae2de(c); return true;
    case 0x9ae2e0: fn_009ae2e0(c); return true;
    case 0x9ae2f4: fn_009ae2f4(c); return true;
    case 0x9ae2fe: fn_009ae2fe(c); return true;
    case 0x9ae300: fn_009ae300(c); return true;
    case 0x9ae314: fn_009ae314(c); return true;
    case 0x9ae31e: fn_009ae31e(c); return true;
    case 0x9ae320: fn_009ae320(c); return true;
    case 0x9ae334: fn_009ae334(c); return true;
    case 0x9ae33e: fn_009ae33e(c); return true;
    case 0x9ae340: fn_009ae340(c); return true;
    case 0x9ae354: fn_009ae354(c); return true;
    case 0x9ae35e: fn_009ae35e(c); return true;
    case 0x9ae360: fn_009ae360(c); return true;
    case 0x9ae374: fn_009ae374(c); return true;
    case 0x9ae37e: fn_009ae37e(c); return true;
    case 0x9ae380: fn_009ae380(c); return true;
    case 0x9ae394: fn_009ae394(c); return true;
    case 0x9ae39e: fn_009ae39e(c); return true;
    case 0x9ae3a0: fn_009ae3a0(c); return true;
    case 0x9ae3b4: fn_009ae3b4(c); return true;
    case 0x9ae3be: fn_009ae3be(c); return true;
    case 0x9ae3c0: fn_009ae3c0(c); return true;
    case 0x9ae3d4: fn_009ae3d4(c); return true;
    case 0x9ae3de: fn_009ae3de(c); return true;
    case 0x9ae3e0: fn_009ae3e0(c); return true;
    case 0x9ae3f4: fn_009ae3f4(c); return true;
    case 0x9ae3fe: fn_009ae3fe(c); return true;
    case 0x9ae400: fn_009ae400(c); return true;
    case 0x9ae414: fn_009ae414(c); return true;
    case 0x9ae41e: fn_009ae41e(c); return true;
    case 0x9ae420: fn_009ae420(c); return true;
    case 0x9ae434: fn_009ae434(c); return true;
    case 0x9ae43e: fn_009ae43e(c); return true;
    case 0x9ae440: fn_009ae440(c); return true;
    case 0x9ae454: fn_009ae454(c); return true;
    case 0x9ae45e: fn_009ae45e(c); return true;
    case 0x9ae460: fn_009ae460(c); return true;
    case 0x9ae474: fn_009ae474(c); return true;
    case 0x9ae47e: fn_009ae47e(c); return true;
    case 0x9ae480: fn_009ae480(c); return true;
    case 0x9ae494: fn_009ae494(c); return true;
    case 0x9ae49e: fn_009ae49e(c); return true;
    case 0x9ae4a0: fn_009ae4a0(c); return true;
    case 0x9ae4b4: fn_009ae4b4(c); return true;
    case 0x9ae4be: fn_009ae4be(c); return true;
    case 0x9ae4c0: fn_009ae4c0(c); return true;
    case 0x9ae4d4: fn_009ae4d4(c); return true;
    case 0x9ae4de: fn_009ae4de(c); return true;
    case 0x9ae4e0: fn_009ae4e0(c); return true;
    case 0x9ae4f4: fn_009ae4f4(c); return true;
    case 0x9ae4fe: fn_009ae4fe(c); return true;
    case 0x9ae500: fn_009ae500(c); return true;
    case 0x9ae514: fn_009ae514(c); return true;
    case 0x9ae51e: fn_009ae51e(c); return true;
    case 0x9ae520: fn_009ae520(c); return true;
    case 0x9ae534: fn_009ae534(c); return true;
    case 0x9ae53e: fn_009ae53e(c); return true;
    case 0x9ae540: fn_009ae540(c); return true;
    case 0x9ae554: fn_009ae554(c); return true;
    case 0x9ae55e: fn_009ae55e(c); return true;
    case 0x9ae560: fn_009ae560(c); return true;
    case 0x9ae574: fn_009ae574(c); return true;
    case 0x9ae57e: fn_009ae57e(c); return true;
    case 0x9ae580: fn_009ae580(c); return true;
    case 0x9ae594: fn_009ae594(c); return true;
    case 0x9ae59e: fn_009ae59e(c); return true;
    case 0x9ae5a0: fn_009ae5a0(c); return true;
    case 0x9ae5b4: fn_009ae5b4(c); return true;
    default: return false;
    }
}
