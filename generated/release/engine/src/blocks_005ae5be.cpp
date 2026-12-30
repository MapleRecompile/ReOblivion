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
__attribute__((noinline)) void fn_009ae5be(X86 *RECOMP_CTX c) {
    {   /* 009ae5be POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ae5bf RET */
}
__attribute__((noinline)) void fn_009ae5c0(X86 *RECOMP_CTX c) {
    {   /* 009ae5c0 PUSH 0xa19eec */
        uint32_t v_ = 0xa19eecu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ae5c5 PUSH 0xa19f28 */
        uint32_t v_ = 0xa19f28u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xaded60u;  /* 009ae5ca MOV ECX,0xaded60 */
    {   /* 009ae5cf CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ae5d4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9ae5cfu; recomp_jump(c, 0x9ae5d4u); return;
}
__attribute__((noinline)) void fn_009ae5d4(X86 *RECOMP_CTX c) {
    {   /* 009ae5d4 PUSH 0x9e5200 */
        uint32_t v_ = 0x9e5200u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ae5d9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ae5deu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ae5d9u; recomp_jump(c, 0x9ae5deu); return;
}
__attribute__((noinline)) void fn_009ae5de(X86 *RECOMP_CTX c) {
    {   /* 009ae5de POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ae5df RET */
}
__attribute__((noinline)) void fn_009ae5e0(X86 *RECOMP_CTX c) {
    {   /* 009ae5e0 PUSH 0xa19eec */
        uint32_t v_ = 0xa19eecu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ae5e5 PUSH 0xa19f40 */
        uint32_t v_ = 0xa19f40u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadf888u;  /* 009ae5ea MOV ECX,0xadf888 */
    {   /* 009ae5ef CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ae5f4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9ae5efu; recomp_jump(c, 0x9ae5f4u); return;
}
__attribute__((noinline)) void fn_009ae5f4(X86 *RECOMP_CTX c) {
    {   /* 009ae5f4 PUSH 0x9e5210 */
        uint32_t v_ = 0x9e5210u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ae5f9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ae5feu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ae5f9u; recomp_jump(c, 0x9ae5feu); return;
}
__attribute__((noinline)) void fn_009ae5fe(X86 *RECOMP_CTX c) {
    {   /* 009ae5fe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ae5ff RET */
}
__attribute__((noinline)) void fn_009ae600(X86 *RECOMP_CTX c) {
    {   /* 009ae600 PUSH 0xa19eec */
        uint32_t v_ = 0xa19eecu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ae605 PUSH 0xa19f54 */
        uint32_t v_ = 0xa19f54u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadf128u;  /* 009ae60a MOV ECX,0xadf128 */
    {   /* 009ae60f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ae614u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9ae60fu; recomp_jump(c, 0x9ae614u); return;
}
__attribute__((noinline)) void fn_009ae614(X86 *RECOMP_CTX c) {
    {   /* 009ae614 PUSH 0x9e5220 */
        uint32_t v_ = 0x9e5220u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ae619 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ae61eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ae619u; recomp_jump(c, 0x9ae61eu); return;
}
__attribute__((noinline)) void fn_009ae61e(X86 *RECOMP_CTX c) {
    {   /* 009ae61e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ae61f RET */
}
__attribute__((noinline)) void fn_009ae620(X86 *RECOMP_CTX c) {
    {   /* 009ae620 PUSH 0xa19eec */
        uint32_t v_ = 0xa19eecu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ae625 PUSH 0xa19f68 */
        uint32_t v_ = 0xa19f68u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade9a0u;  /* 009ae62a MOV ECX,0xade9a0 */
    {   /* 009ae62f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ae634u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9ae62fu; recomp_jump(c, 0x9ae634u); return;
}
__attribute__((noinline)) void fn_009ae634(X86 *RECOMP_CTX c) {
    {   /* 009ae634 PUSH 0x9e5230 */
        uint32_t v_ = 0x9e5230u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ae639 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ae63eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ae639u; recomp_jump(c, 0x9ae63eu); return;
}
__attribute__((noinline)) void fn_009ae63e(X86 *RECOMP_CTX c) {
    {   /* 009ae63e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ae63f RET */
}
__attribute__((noinline)) void fn_009ae640(X86 *RECOMP_CTX c) {
    {   /* 009ae640 PUSH 0xa19eec */
        uint32_t v_ = 0xa19eecu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ae645 PUSH 0xa19f80 */
        uint32_t v_ = 0xa19f80u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadf150u;  /* 009ae64a MOV ECX,0xadf150 */
    {   /* 009ae64f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ae654u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9ae64fu; recomp_jump(c, 0x9ae654u); return;
}
__attribute__((noinline)) void fn_009ae654(X86 *RECOMP_CTX c) {
    {   /* 009ae654 PUSH 0x9e5240 */
        uint32_t v_ = 0x9e5240u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ae659 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ae65eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ae659u; recomp_jump(c, 0x9ae65eu); return;
}
__attribute__((noinline)) void fn_009ae65e(X86 *RECOMP_CTX c) {
    {   /* 009ae65e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ae65f RET */
}
__attribute__((noinline)) void fn_009ae660(X86 *RECOMP_CTX c) {
    {   /* 009ae660 PUSH 0xa19eec */
        uint32_t v_ = 0xa19eecu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ae665 PUSH 0xa19f98 */
        uint32_t v_ = 0xa19f98u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadf908u;  /* 009ae66a MOV ECX,0xadf908 */
    {   /* 009ae66f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ae674u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9ae66fu; recomp_jump(c, 0x9ae674u); return;
}
__attribute__((noinline)) void fn_009ae674(X86 *RECOMP_CTX c) {
    {   /* 009ae674 PUSH 0x9e5250 */
        uint32_t v_ = 0x9e5250u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ae679 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ae67eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ae679u; recomp_jump(c, 0x9ae67eu); return;
}
__attribute__((noinline)) void fn_009ae67e(X86 *RECOMP_CTX c) {
    {   /* 009ae67e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ae67f RET */
}
__attribute__((noinline)) void fn_009ae680(X86 *RECOMP_CTX c) {
    {   /* 009ae680 PUSH 0xa19fb4 */
        uint32_t v_ = 0xa19fb4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ae685 PUSH 0xa19fac */
        uint32_t v_ = 0xa19facu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadf900u;  /* 009ae68a MOV ECX,0xadf900 */
    {   /* 009ae68f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ae694u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9ae68fu; recomp_jump(c, 0x9ae694u); return;
}
__attribute__((noinline)) void fn_009ae694(X86 *RECOMP_CTX c) {
    {   /* 009ae694 PUSH 0x9e5260 */
        uint32_t v_ = 0x9e5260u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ae699 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ae69eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ae699u; recomp_jump(c, 0x9ae69eu); return;
}
__attribute__((noinline)) void fn_009ae69e(X86 *RECOMP_CTX c) {
    {   /* 009ae69e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ae69f RET */
}
__attribute__((noinline)) void fn_009ae6a0(X86 *RECOMP_CTX c) {
    {   /* 009ae6a0 PUSH 0xa11088 */
        uint32_t v_ = 0xa11088u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ae6a5 PUSH 0xa19fbc */
        uint32_t v_ = 0xa19fbcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadf410u;  /* 009ae6aa MOV ECX,0xadf410 */
    {   /* 009ae6af CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ae6b4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9ae6afu; recomp_jump(c, 0x9ae6b4u); return;
}
__attribute__((noinline)) void fn_009ae6b4(X86 *RECOMP_CTX c) {
    {   /* 009ae6b4 PUSH 0x9e5270 */
        uint32_t v_ = 0x9e5270u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ae6b9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ae6beu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ae6b9u; recomp_jump(c, 0x9ae6beu); return;
}
__attribute__((noinline)) void fn_009ae6be(X86 *RECOMP_CTX c) {
    {   /* 009ae6be POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ae6bf RET */
}
__attribute__((noinline)) void fn_009ae6c0(X86 *RECOMP_CTX c) {
    {   /* 009ae6c0 PUSH 0x9ff508 */
        uint32_t v_ = 0x9ff508u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ae6c5 PUSH 0xa19fc8 */
        uint32_t v_ = 0xa19fc8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadf3f0u;  /* 009ae6ca MOV ECX,0xadf3f0 */
    {   /* 009ae6cf CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ae6d4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9ae6cfu; recomp_jump(c, 0x9ae6d4u); return;
}
__attribute__((noinline)) void fn_009ae6d4(X86 *RECOMP_CTX c) {
    {   /* 009ae6d4 PUSH 0x9e5280 */
        uint32_t v_ = 0x9e5280u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ae6d9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ae6deu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ae6d9u; recomp_jump(c, 0x9ae6deu); return;
}
__attribute__((noinline)) void fn_009ae6de(X86 *RECOMP_CTX c) {
    {   /* 009ae6de POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ae6df RET */
}
__attribute__((noinline)) void fn_009ae6e0(X86 *RECOMP_CTX c) {
    {   /* 009ae6e0 PUSH 0xa110b4 */
        uint32_t v_ = 0xa110b4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ae6e5 PUSH 0xa19fd4 */
        uint32_t v_ = 0xa19fd4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadf258u;  /* 009ae6ea MOV ECX,0xadf258 */
    {   /* 009ae6ef CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ae6f4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9ae6efu; recomp_jump(c, 0x9ae6f4u); return;
}
__attribute__((noinline)) void fn_009ae6f4(X86 *RECOMP_CTX c) {
    {   /* 009ae6f4 PUSH 0x9e5290 */
        uint32_t v_ = 0x9e5290u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ae6f9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ae6feu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ae6f9u; recomp_jump(c, 0x9ae6feu); return;
}
__attribute__((noinline)) void fn_009ae6fe(X86 *RECOMP_CTX c) {
    {   /* 009ae6fe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ae6ff RET */
}
__attribute__((noinline)) void fn_009ae700(X86 *RECOMP_CTX c) {
    {   /* 009ae700 PUSH 0xa19eec */
        uint32_t v_ = 0xa19eecu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ae705 PUSH 0xa19fe4 */
        uint32_t v_ = 0xa19fe4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade780u;  /* 009ae70a MOV ECX,0xade780 */
    {   /* 009ae70f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ae714u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9ae70fu; recomp_jump(c, 0x9ae714u); return;
}
__attribute__((noinline)) void fn_009ae714(X86 *RECOMP_CTX c) {
    {   /* 009ae714 PUSH 0x9e52a0 */
        uint32_t v_ = 0x9e52a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ae719 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ae71eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ae719u; recomp_jump(c, 0x9ae71eu); return;
}
__attribute__((noinline)) void fn_009ae71e(X86 *RECOMP_CTX c) {
    {   /* 009ae71e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ae71f RET */
}
__attribute__((noinline)) void fn_009ae720(X86 *RECOMP_CTX c) {
    {   /* 009ae720 PUSH 0xa19eec */
        uint32_t v_ = 0xa19eecu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ae725 PUSH 0xa19ff8 */
        uint32_t v_ = 0xa19ff8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadf7f8u;  /* 009ae72a MOV ECX,0xadf7f8 */
    {   /* 009ae72f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ae734u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9ae72fu; recomp_jump(c, 0x9ae734u); return;
}
__attribute__((noinline)) void fn_009ae734(X86 *RECOMP_CTX c) {
    {   /* 009ae734 PUSH 0x9e52b0 */
        uint32_t v_ = 0x9e52b0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ae739 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ae73eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ae739u; recomp_jump(c, 0x9ae73eu); return;
}
__attribute__((noinline)) void fn_009ae73e(X86 *RECOMP_CTX c) {
    {   /* 009ae73e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ae73f RET */
}
__attribute__((noinline)) void fn_009ae740(X86 *RECOMP_CTX c) {
    {   /* 009ae740 PUSH 0xa19eec */
        uint32_t v_ = 0xa19eecu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ae745 PUSH 0xa1a00c */
        uint32_t v_ = 0xa1a00cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadeda0u;  /* 009ae74a MOV ECX,0xadeda0 */
    {   /* 009ae74f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ae754u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9ae74fu; recomp_jump(c, 0x9ae754u); return;
}
__attribute__((noinline)) void fn_009ae754(X86 *RECOMP_CTX c) {
    {   /* 009ae754 PUSH 0x9e52c0 */
        uint32_t v_ = 0x9e52c0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ae759 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ae75eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ae759u; recomp_jump(c, 0x9ae75eu); return;
}
__attribute__((noinline)) void fn_009ae75e(X86 *RECOMP_CTX c) {
    {   /* 009ae75e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ae75f RET */
}
__attribute__((noinline)) void fn_009ae760(X86 *RECOMP_CTX c) {
    {   /* 009ae760 PUSH 0xa1a030 */
        uint32_t v_ = 0xa1a030u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ae765 PUSH 0xa1a020 */
        uint32_t v_ = 0xa1a020u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadf390u;  /* 009ae76a MOV ECX,0xadf390 */
    {   /* 009ae76f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ae774u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9ae76fu; recomp_jump(c, 0x9ae774u); return;
}
__attribute__((noinline)) void fn_009ae774(X86 *RECOMP_CTX c) {
    {   /* 009ae774 PUSH 0x9e52d0 */
        uint32_t v_ = 0x9e52d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ae779 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ae77eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ae779u; recomp_jump(c, 0x9ae77eu); return;
}
__attribute__((noinline)) void fn_009ae77e(X86 *RECOMP_CTX c) {
    {   /* 009ae77e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ae77f RET */
}
__attribute__((noinline)) void fn_009ae780(X86 *RECOMP_CTX c) {
    {   /* 009ae780 PUSH 0xa1a078 */
        uint32_t v_ = 0xa1a078u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ae785 PUSH 0xa1a06c */
        uint32_t v_ = 0xa1a06cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadeb90u;  /* 009ae78a MOV ECX,0xadeb90 */
    {   /* 009ae78f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ae794u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9ae78fu; recomp_jump(c, 0x9ae794u); return;
}
__attribute__((noinline)) void fn_009ae794(X86 *RECOMP_CTX c) {
    {   /* 009ae794 PUSH 0x9e52e0 */
        uint32_t v_ = 0x9e52e0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ae799 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ae79eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ae799u; recomp_jump(c, 0x9ae79eu); return;
}
__attribute__((noinline)) void fn_009ae79e(X86 *RECOMP_CTX c) {
    {   /* 009ae79e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ae79f RET */
}
__attribute__((noinline)) void fn_009ae7a0(X86 *RECOMP_CTX c) {
    {   /* 009ae7a0 PUSH 0xa1a0c0 */
        uint32_t v_ = 0xa1a0c0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ae7a5 PUSH 0xa1a0b0 */
        uint32_t v_ = 0xa1a0b0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadf2a8u;  /* 009ae7aa MOV ECX,0xadf2a8 */
    {   /* 009ae7af CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ae7b4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9ae7afu; recomp_jump(c, 0x9ae7b4u); return;
}
__attribute__((noinline)) void fn_009ae7b4(X86 *RECOMP_CTX c) {
    {   /* 009ae7b4 PUSH 0x9e52f0 */
        uint32_t v_ = 0x9e52f0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ae7b9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ae7beu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ae7b9u; recomp_jump(c, 0x9ae7beu); return;
}
__attribute__((noinline)) void fn_009ae7be(X86 *RECOMP_CTX c) {
    {   /* 009ae7be POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ae7bf RET */
}
__attribute__((noinline)) void fn_009ae7c0(X86 *RECOMP_CTX c) {
    {   /* 009ae7c0 PUSH 0xa1a104 */
        uint32_t v_ = 0xa1a104u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ae7c5 PUSH 0xa1a0f8 */
        uint32_t v_ = 0xa1a0f8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadefe0u;  /* 009ae7ca MOV ECX,0xadefe0 */
    {   /* 009ae7cf CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ae7d4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9ae7cfu; recomp_jump(c, 0x9ae7d4u); return;
}
__attribute__((noinline)) void fn_009ae7d4(X86 *RECOMP_CTX c) {
    {   /* 009ae7d4 PUSH 0x9e5300 */
        uint32_t v_ = 0x9e5300u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ae7d9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ae7deu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ae7d9u; recomp_jump(c, 0x9ae7deu); return;
}
__attribute__((noinline)) void fn_009ae7de(X86 *RECOMP_CTX c) {
    {   /* 009ae7de POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ae7df RET */
}
__attribute__((noinline)) void fn_009ae7e0(X86 *RECOMP_CTX c) {
    {   /* 009ae7e0 PUSH 0xa1a154 */
        uint32_t v_ = 0xa1a154u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ae7e5 PUSH 0xa1a13c */
        uint32_t v_ = 0xa1a13cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadf268u;  /* 009ae7ea MOV ECX,0xadf268 */
    {   /* 009ae7ef CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ae7f4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9ae7efu; recomp_jump(c, 0x9ae7f4u); return;
}
__attribute__((noinline)) void fn_009ae7f4(X86 *RECOMP_CTX c) {
    {   /* 009ae7f4 PUSH 0x9e5310 */
        uint32_t v_ = 0x9e5310u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ae7f9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ae7feu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ae7f9u; recomp_jump(c, 0x9ae7feu); return;
}
__attribute__((noinline)) void fn_009ae7fe(X86 *RECOMP_CTX c) {
    {   /* 009ae7fe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ae7ff RET */
}
__attribute__((noinline)) void fn_009ae800(X86 *RECOMP_CTX c) {
    {   /* 009ae800 PUSH 0xa1a170 */
        uint32_t v_ = 0xa1a170u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ae805 PUSH 0xa1a160 */
        uint32_t v_ = 0xa1a160u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadf3a8u;  /* 009ae80a MOV ECX,0xadf3a8 */
    {   /* 009ae80f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ae814u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9ae80fu; recomp_jump(c, 0x9ae814u); return;
}
__attribute__((noinline)) void fn_009ae814(X86 *RECOMP_CTX c) {
    {   /* 009ae814 PUSH 0x9e5320 */
        uint32_t v_ = 0x9e5320u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ae819 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ae81eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ae819u; recomp_jump(c, 0x9ae81eu); return;
}
__attribute__((noinline)) void fn_009ae81e(X86 *RECOMP_CTX c) {
    {   /* 009ae81e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ae81f RET */
}
__attribute__((noinline)) void fn_009ae820(X86 *RECOMP_CTX c) {
    {   /* 009ae820 PUSH 0xa1a1cc */
        uint32_t v_ = 0xa1a1ccu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ae825 PUSH 0xa1a1b8 */
        uint32_t v_ = 0xa1a1b8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadf498u;  /* 009ae82a MOV ECX,0xadf498 */
    {   /* 009ae82f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ae834u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9ae82fu; recomp_jump(c, 0x9ae834u); return;
}
__attribute__((noinline)) void fn_009ae834(X86 *RECOMP_CTX c) {
    {   /* 009ae834 PUSH 0x9e5330 */
        uint32_t v_ = 0x9e5330u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ae839 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ae83eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ae839u; recomp_jump(c, 0x9ae83eu); return;
}
__attribute__((noinline)) void fn_009ae83e(X86 *RECOMP_CTX c) {
    {   /* 009ae83e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ae83f RET */
}
__attribute__((noinline)) void fn_009ae840(X86 *RECOMP_CTX c) {
    {   /* 009ae840 PUSH 0xa1a218 */
        uint32_t v_ = 0xa1a218u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ae845 PUSH 0xa1a204 */
        uint32_t v_ = 0xa1a204u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade860u;  /* 009ae84a MOV ECX,0xade860 */
    {   /* 009ae84f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ae854u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9ae84fu; recomp_jump(c, 0x9ae854u); return;
}
__attribute__((noinline)) void fn_009ae854(X86 *RECOMP_CTX c) {
    {   /* 009ae854 PUSH 0x9e5340 */
        uint32_t v_ = 0x9e5340u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ae859 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ae85eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ae859u; recomp_jump(c, 0x9ae85eu); return;
}
__attribute__((noinline)) void fn_009ae85e(X86 *RECOMP_CTX c) {
    {   /* 009ae85e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ae85f RET */
}
__attribute__((noinline)) void fn_009ae860(X86 *RECOMP_CTX c) {
    {   /* 009ae860 PUSH 0x9ee6fc */
        uint32_t v_ = 0x9ee6fcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ae865 PUSH 0xa1a270 */
        uint32_t v_ = 0xa1a270u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xaded70u;  /* 009ae86a MOV ECX,0xaded70 */
    {   /* 009ae86f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ae874u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9ae86fu; recomp_jump(c, 0x9ae874u); return;
}
__attribute__((noinline)) void fn_009ae874(X86 *RECOMP_CTX c) {
    {   /* 009ae874 PUSH 0x9e5350 */
        uint32_t v_ = 0x9e5350u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ae879 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ae87eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ae879u; recomp_jump(c, 0x9ae87eu); return;
}
__attribute__((noinline)) void fn_009ae87e(X86 *RECOMP_CTX c) {
    {   /* 009ae87e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ae87f RET */
}
__attribute__((noinline)) void fn_009ae880(X86 *RECOMP_CTX c) {
    {   /* 009ae880 PUSH 0xa1a284 */
        uint32_t v_ = 0xa1a284u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ae885 PUSH 0xa1a278 */
        uint32_t v_ = 0xa1a278u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadf238u;  /* 009ae88a MOV ECX,0xadf238 */
    {   /* 009ae88f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ae894u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9ae88fu; recomp_jump(c, 0x9ae894u); return;
}
__attribute__((noinline)) void fn_009ae894(X86 *RECOMP_CTX c) {
    {   /* 009ae894 PUSH 0x9e5360 */
        uint32_t v_ = 0x9e5360u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ae899 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ae89eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ae899u; recomp_jump(c, 0x9ae89eu); return;
}
__attribute__((noinline)) void fn_009ae89e(X86 *RECOMP_CTX c) {
    {   /* 009ae89e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ae89f RET */
}
__attribute__((noinline)) void fn_009ae8a0(X86 *RECOMP_CTX c) {
    {   /* 009ae8a0 PUSH 0xa1a2a0 */
        uint32_t v_ = 0xa1a2a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ae8a5 PUSH 0xa1a28c */
        uint32_t v_ = 0xa1a28cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade7f8u;  /* 009ae8aa MOV ECX,0xade7f8 */
    {   /* 009ae8af CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ae8b4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9ae8afu; recomp_jump(c, 0x9ae8b4u); return;
}
__attribute__((noinline)) void fn_009ae8b4(X86 *RECOMP_CTX c) {
    {   /* 009ae8b4 PUSH 0x9e5370 */
        uint32_t v_ = 0x9e5370u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ae8b9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ae8beu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ae8b9u; recomp_jump(c, 0x9ae8beu); return;
}
__attribute__((noinline)) void fn_009ae8be(X86 *RECOMP_CTX c) {
    {   /* 009ae8be POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ae8bf RET */
}
__attribute__((noinline)) void fn_009ae8c0(X86 *RECOMP_CTX c) {
    {   /* 009ae8c0 PUSH 0xa1a2d4 */
        uint32_t v_ = 0xa1a2d4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ae8c5 PUSH 0xa1a2c4 */
        uint32_t v_ = 0xa1a2c4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadf780u;  /* 009ae8ca MOV ECX,0xadf780 */
    {   /* 009ae8cf CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ae8d4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9ae8cfu; recomp_jump(c, 0x9ae8d4u); return;
}
__attribute__((noinline)) void fn_009ae8d4(X86 *RECOMP_CTX c) {
    {   /* 009ae8d4 PUSH 0x9e5380 */
        uint32_t v_ = 0x9e5380u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ae8d9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ae8deu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ae8d9u; recomp_jump(c, 0x9ae8deu); return;
}
__attribute__((noinline)) void fn_009ae8de(X86 *RECOMP_CTX c) {
    {   /* 009ae8de POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ae8df RET */
}
__attribute__((noinline)) void fn_009ae8e0(X86 *RECOMP_CTX c) {
    {   /* 009ae8e0 PUSH 0xa1a304 */
        uint32_t v_ = 0xa1a304u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ae8e5 PUSH 0xa1a2f4 */
        uint32_t v_ = 0xa1a2f4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadefa8u;  /* 009ae8ea MOV ECX,0xadefa8 */
    {   /* 009ae8ef CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ae8f4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9ae8efu; recomp_jump(c, 0x9ae8f4u); return;
}
__attribute__((noinline)) void fn_009ae8f4(X86 *RECOMP_CTX c) {
    {   /* 009ae8f4 PUSH 0x9e5390 */
        uint32_t v_ = 0x9e5390u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ae8f9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ae8feu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ae8f9u; recomp_jump(c, 0x9ae8feu); return;
}
__attribute__((noinline)) void fn_009ae8fe(X86 *RECOMP_CTX c) {
    {   /* 009ae8fe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ae8ff RET */
}
__attribute__((noinline)) void fn_009ae900(X86 *RECOMP_CTX c) {
    {   /* 009ae900 PUSH 0xa1a338 */
        uint32_t v_ = 0xa1a338u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ae905 PUSH 0xa1a324 */
        uint32_t v_ = 0xa1a324u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadf630u;  /* 009ae90a MOV ECX,0xadf630 */
    {   /* 009ae90f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ae914u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9ae90fu; recomp_jump(c, 0x9ae914u); return;
}
__attribute__((noinline)) void fn_009ae914(X86 *RECOMP_CTX c) {
    {   /* 009ae914 PUSH 0x9e53a0 */
        uint32_t v_ = 0x9e53a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ae919 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ae91eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ae919u; recomp_jump(c, 0x9ae91eu); return;
}
__attribute__((noinline)) void fn_009ae91e(X86 *RECOMP_CTX c) {
    {   /* 009ae91e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ae91f RET */
}
__attribute__((noinline)) void fn_009ae920(X86 *RECOMP_CTX c) {
    {   /* 009ae920 PUSH 0xa1a384 */
        uint32_t v_ = 0xa1a384u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ae925 PUSH 0xa1a36c */
        uint32_t v_ = 0xa1a36cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadf0a0u;  /* 009ae92a MOV ECX,0xadf0a0 */
    {   /* 009ae92f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ae934u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9ae92fu; recomp_jump(c, 0x9ae934u); return;
}
__attribute__((noinline)) void fn_009ae934(X86 *RECOMP_CTX c) {
    {   /* 009ae934 PUSH 0x9e53b0 */
        uint32_t v_ = 0x9e53b0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ae939 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ae93eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ae939u; recomp_jump(c, 0x9ae93eu); return;
}
__attribute__((noinline)) void fn_009ae93e(X86 *RECOMP_CTX c) {
    {   /* 009ae93e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ae93f RET */
}
__attribute__((noinline)) void fn_009ae940(X86 *RECOMP_CTX c) {
    {   /* 009ae940 PUSH 0x3f000000 */
        uint32_t v_ = 0x3f000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ae945 PUSH 0xa1a3c0 */
        uint32_t v_ = 0xa1a3c0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadf578u;  /* 009ae94a MOV ECX,0xadf578 */
    {   /* 009ae94f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ae954u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9ae94fu; recomp_jump(c, 0x9ae954u); return;
}
__attribute__((noinline)) void fn_009ae954(X86 *RECOMP_CTX c) {
    {   /* 009ae954 PUSH 0x9e53c0 */
        uint32_t v_ = 0x9e53c0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ae959 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ae95eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ae959u; recomp_jump(c, 0x9ae95eu); return;
}
__attribute__((noinline)) void fn_009ae95e(X86 *RECOMP_CTX c) {
    {   /* 009ae95e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ae95f RET */
}
__attribute__((noinline)) void fn_009ae960(X86 *RECOMP_CTX c) {
    {   /* 009ae960 PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ae962 PUSH 0xa1a3d4 */
        uint32_t v_ = 0xa1a3d4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadef08u;  /* 009ae967 MOV ECX,0xadef08 */
    {   /* 009ae96c CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ae971u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x9ae96cu; recomp_jump(c, 0x9ae971u); return;
}
__attribute__((noinline)) void fn_009ae971(X86 *RECOMP_CTX c) {
    {   /* 009ae971 PUSH 0x9e53d0 */
        uint32_t v_ = 0x9e53d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ae976 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ae97bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ae976u; recomp_jump(c, 0x9ae97bu); return;
}
__attribute__((noinline)) void fn_009ae97b(X86 *RECOMP_CTX c) {
    {   /* 009ae97b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ae97c RET */
}
__attribute__((noinline)) void fn_009ae980(X86 *RECOMP_CTX c) {
    {   /* 009ae980 PUSH 0xa1a3fc */
        uint32_t v_ = 0xa1a3fcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ae985 PUSH 0xa1a3ec */
        uint32_t v_ = 0xa1a3ecu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadf208u;  /* 009ae98a MOV ECX,0xadf208 */
    {   /* 009ae98f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ae994u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9ae98fu; recomp_jump(c, 0x9ae994u); return;
}
__attribute__((noinline)) void fn_009ae994(X86 *RECOMP_CTX c) {
    {   /* 009ae994 PUSH 0x9e53e0 */
        uint32_t v_ = 0x9e53e0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ae999 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ae99eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ae999u; recomp_jump(c, 0x9ae99eu); return;
}
__attribute__((noinline)) void fn_009ae99e(X86 *RECOMP_CTX c) {
    {   /* 009ae99e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ae99f RET */
}
__attribute__((noinline)) void fn_009ae9a0(X86 *RECOMP_CTX c) {
    {   /* 009ae9a0 PUSH 0xa1a444 */
        uint32_t v_ = 0xa1a444u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ae9a5 PUSH 0xa1a434 */
        uint32_t v_ = 0xa1a434u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadf750u;  /* 009ae9aa MOV ECX,0xadf750 */
    {   /* 009ae9af CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ae9b4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9ae9afu; recomp_jump(c, 0x9ae9b4u); return;
}
__attribute__((noinline)) void fn_009ae9b4(X86 *RECOMP_CTX c) {
    {   /* 009ae9b4 PUSH 0x9e53f0 */
        uint32_t v_ = 0x9e53f0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ae9b9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ae9beu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ae9b9u; recomp_jump(c, 0x9ae9beu); return;
}
__attribute__((noinline)) void fn_009ae9be(X86 *RECOMP_CTX c) {
    {   /* 009ae9be POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ae9bf RET */
}
__attribute__((noinline)) void fn_009ae9c0(X86 *RECOMP_CTX c) {
    {   /* 009ae9c0 PUSH 0xa1a48c */
        uint32_t v_ = 0xa1a48cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ae9c5 PUSH 0xa1a47c */
        uint32_t v_ = 0xa1a47cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadf940u;  /* 009ae9ca MOV ECX,0xadf940 */
    {   /* 009ae9cf CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ae9d4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9ae9cfu; recomp_jump(c, 0x9ae9d4u); return;
}
__attribute__((noinline)) void fn_009ae9d4(X86 *RECOMP_CTX c) {
    {   /* 009ae9d4 PUSH 0x9e5400 */
        uint32_t v_ = 0x9e5400u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ae9d9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ae9deu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ae9d9u; recomp_jump(c, 0x9ae9deu); return;
}
__attribute__((noinline)) void fn_009ae9de(X86 *RECOMP_CTX c) {
    {   /* 009ae9de POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ae9df RET */
}
__attribute__((noinline)) void fn_009ae9e0(X86 *RECOMP_CTX c) {
    {   /* 009ae9e0 PUSH 0xa1a4b4 */
        uint32_t v_ = 0xa1a4b4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ae9e5 PUSH 0xa1a4a8 */
        uint32_t v_ = 0xa1a4a8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadef48u;  /* 009ae9ea MOV ECX,0xadef48 */
    {   /* 009ae9ef CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9ae9f4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9ae9efu; recomp_jump(c, 0x9ae9f4u); return;
}
__attribute__((noinline)) void fn_009ae9f4(X86 *RECOMP_CTX c) {
    {   /* 009ae9f4 PUSH 0x9e5410 */
        uint32_t v_ = 0x9e5410u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009ae9f9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9ae9feu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9ae9f9u; recomp_jump(c, 0x9ae9feu); return;
}
__attribute__((noinline)) void fn_009ae9fe(X86 *RECOMP_CTX c) {
    {   /* 009ae9fe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009ae9ff RET */
}
__attribute__((noinline)) void fn_009aea00(X86 *RECOMP_CTX c) {
    {   /* 009aea00 PUSH 0xa1a4fc */
        uint32_t v_ = 0xa1a4fcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aea05 PUSH 0xa1a4e4 */
        uint32_t v_ = 0xa1a4e4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xaded40u;  /* 009aea0a MOV ECX,0xaded40 */
    {   /* 009aea0f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aea14u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9aea0fu; recomp_jump(c, 0x9aea14u); return;
}
__attribute__((noinline)) void fn_009aea14(X86 *RECOMP_CTX c) {
    {   /* 009aea14 PUSH 0x9e5420 */
        uint32_t v_ = 0x9e5420u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aea19 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aea1eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aea19u; recomp_jump(c, 0x9aea1eu); return;
}
__attribute__((noinline)) void fn_009aea1e(X86 *RECOMP_CTX c) {
    {   /* 009aea1e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aea1f RET */
}
__attribute__((noinline)) void fn_009aea20(X86 *RECOMP_CTX c) {
    {   /* 009aea20 PUSH 0xa1a558 */
        uint32_t v_ = 0xa1a558u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aea25 PUSH 0xa1a534 */
        uint32_t v_ = 0xa1a534u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadf4d8u;  /* 009aea2a MOV ECX,0xadf4d8 */
    {   /* 009aea2f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aea34u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9aea2fu; recomp_jump(c, 0x9aea34u); return;
}
__attribute__((noinline)) void fn_009aea34(X86 *RECOMP_CTX c) {
    {   /* 009aea34 PUSH 0x9e5430 */
        uint32_t v_ = 0x9e5430u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aea39 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aea3eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aea39u; recomp_jump(c, 0x9aea3eu); return;
}
__attribute__((noinline)) void fn_009aea3e(X86 *RECOMP_CTX c) {
    {   /* 009aea3e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aea3f RET */
}
__attribute__((noinline)) void fn_009aea40(X86 *RECOMP_CTX c) {
    {   /* 009aea40 PUSH 0xa1a5a0 */
        uint32_t v_ = 0xa1a5a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aea45 PUSH 0xa1a580 */
        uint32_t v_ = 0xa1a580u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade858u;  /* 009aea4a MOV ECX,0xade858 */
    {   /* 009aea4f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aea54u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9aea4fu; recomp_jump(c, 0x9aea54u); return;
}
__attribute__((noinline)) void fn_009aea54(X86 *RECOMP_CTX c) {
    {   /* 009aea54 PUSH 0x9e5440 */
        uint32_t v_ = 0x9e5440u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aea59 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aea5eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aea59u; recomp_jump(c, 0x9aea5eu); return;
}
__attribute__((noinline)) void fn_009aea5e(X86 *RECOMP_CTX c) {
    {   /* 009aea5e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aea5f RET */
}
__attribute__((noinline)) void fn_009aea60(X86 *RECOMP_CTX c) {
    {   /* 009aea60 PUSH 0xa1a62c */
        uint32_t v_ = 0xa1a62cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aea65 PUSH 0xa1a614 */
        uint32_t v_ = 0xa1a614u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadf758u;  /* 009aea6a MOV ECX,0xadf758 */
    {   /* 009aea6f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aea74u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9aea6fu; recomp_jump(c, 0x9aea74u); return;
}
__attribute__((noinline)) void fn_009aea74(X86 *RECOMP_CTX c) {
    {   /* 009aea74 PUSH 0x9e5450 */
        uint32_t v_ = 0x9e5450u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aea79 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aea7eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aea79u; recomp_jump(c, 0x9aea7eu); return;
}
__attribute__((noinline)) void fn_009aea7e(X86 *RECOMP_CTX c) {
    {   /* 009aea7e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aea7f RET */
}
__attribute__((noinline)) void fn_009aea80(X86 *RECOMP_CTX c) {
    {   /* 009aea80 PUSH 0xa1a680 */
        uint32_t v_ = 0xa1a680u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aea85 PUSH 0xa1a668 */
        uint32_t v_ = 0xa1a668u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadeee0u;  /* 009aea8a MOV ECX,0xadeee0 */
    {   /* 009aea8f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aea94u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9aea8fu; recomp_jump(c, 0x9aea94u); return;
}
__attribute__((noinline)) void fn_009aea94(X86 *RECOMP_CTX c) {
    {   /* 009aea94 PUSH 0x9e5460 */
        uint32_t v_ = 0x9e5460u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aea99 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aea9eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aea99u; recomp_jump(c, 0x9aea9eu); return;
}
__attribute__((noinline)) void fn_009aea9e(X86 *RECOMP_CTX c) {
    {   /* 009aea9e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aea9f RET */
}
__attribute__((noinline)) void fn_009aeaa0(X86 *RECOMP_CTX c) {
    {   /* 009aeaa0 PUSH 0xa1a70c */
        uint32_t v_ = 0xa1a70cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aeaa5 PUSH 0xa1a6f8 */
        uint32_t v_ = 0xa1a6f8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadf7c0u;  /* 009aeaaa MOV ECX,0xadf7c0 */
    {   /* 009aeaaf CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aeab4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9aeaafu; recomp_jump(c, 0x9aeab4u); return;
}
__attribute__((noinline)) void fn_009aeab4(X86 *RECOMP_CTX c) {
    {   /* 009aeab4 PUSH 0x9e5470 */
        uint32_t v_ = 0x9e5470u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aeab9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aeabeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aeab9u; recomp_jump(c, 0x9aeabeu); return;
}
__attribute__((noinline)) void fn_009aeabe(X86 *RECOMP_CTX c) {
    {   /* 009aeabe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aeabf RET */
}
__attribute__((noinline)) void fn_009aeac0(X86 *RECOMP_CTX c) {
    {   /* 009aeac0 PUSH 0xa1a74c */
        uint32_t v_ = 0xa1a74cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aeac5 PUSH 0xa1a730 */
        uint32_t v_ = 0xa1a730u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadf4a0u;  /* 009aeaca MOV ECX,0xadf4a0 */
    {   /* 009aeacf CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aead4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9aeacfu; recomp_jump(c, 0x9aead4u); return;
}
__attribute__((noinline)) void fn_009aead4(X86 *RECOMP_CTX c) {
    {   /* 009aead4 PUSH 0x9e5480 */
        uint32_t v_ = 0x9e5480u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aead9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aeadeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aead9u; recomp_jump(c, 0x9aeadeu); return;
}
__attribute__((noinline)) void fn_009aeade(X86 *RECOMP_CTX c) {
    {   /* 009aeade POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aeadf RET */
}
__attribute__((noinline)) void fn_009aeae0(X86 *RECOMP_CTX c) {
    {   /* 009aeae0 PUSH 0xa1a7a4 */
        uint32_t v_ = 0xa1a7a4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aeae5 PUSH 0xa1a780 */
        uint32_t v_ = 0xa1a780u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadf798u;  /* 009aeaea MOV ECX,0xadf798 */
    {   /* 009aeaef CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aeaf4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9aeaefu; recomp_jump(c, 0x9aeaf4u); return;
}
__attribute__((noinline)) void fn_009aeaf4(X86 *RECOMP_CTX c) {
    {   /* 009aeaf4 PUSH 0x9e5490 */
        uint32_t v_ = 0x9e5490u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aeaf9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aeafeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aeaf9u; recomp_jump(c, 0x9aeafeu); return;
}
__attribute__((noinline)) void fn_009aeafe(X86 *RECOMP_CTX c) {
    {   /* 009aeafe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aeaff RET */
}
__attribute__((noinline)) void fn_009aeb00(X86 *RECOMP_CTX c) {
    {   /* 009aeb00 PUSH 0xa1a7c4 */
        uint32_t v_ = 0xa1a7c4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aeb05 PUSH 0xa1a7b0 */
        uint32_t v_ = 0xa1a7b0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadf3a0u;  /* 009aeb0a MOV ECX,0xadf3a0 */
    {   /* 009aeb0f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aeb14u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9aeb0fu; recomp_jump(c, 0x9aeb14u); return;
}
__attribute__((noinline)) void fn_009aeb14(X86 *RECOMP_CTX c) {
    {   /* 009aeb14 PUSH 0x9e54a0 */
        uint32_t v_ = 0x9e54a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aeb19 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aeb1eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aeb19u; recomp_jump(c, 0x9aeb1eu); return;
}
__attribute__((noinline)) void fn_009aeb1e(X86 *RECOMP_CTX c) {
    {   /* 009aeb1e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aeb1f RET */
}
__attribute__((noinline)) void fn_009aeb20(X86 *RECOMP_CTX c) {
    {   /* 009aeb20 PUSH 0xa1a7e4 */
        uint32_t v_ = 0xa1a7e4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aeb25 PUSH 0xa1a7cc */
        uint32_t v_ = 0xa1a7ccu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadebf0u;  /* 009aeb2a MOV ECX,0xadebf0 */
    {   /* 009aeb2f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aeb34u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9aeb2fu; recomp_jump(c, 0x9aeb34u); return;
}
__attribute__((noinline)) void fn_009aeb34(X86 *RECOMP_CTX c) {
    {   /* 009aeb34 PUSH 0x9e54b0 */
        uint32_t v_ = 0x9e54b0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aeb39 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aeb3eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aeb39u; recomp_jump(c, 0x9aeb3eu); return;
}
__attribute__((noinline)) void fn_009aeb3e(X86 *RECOMP_CTX c) {
    {   /* 009aeb3e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aeb3f RET */
}
__attribute__((noinline)) void fn_009aeb40(X86 *RECOMP_CTX c) {
    {   /* 009aeb40 PUSH 0xa1a804 */
        uint32_t v_ = 0xa1a804u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aeb45 PUSH 0xa1a7f0 */
        uint32_t v_ = 0xa1a7f0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadec70u;  /* 009aeb4a MOV ECX,0xadec70 */
    {   /* 009aeb4f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aeb54u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9aeb4fu; recomp_jump(c, 0x9aeb54u); return;
}
__attribute__((noinline)) void fn_009aeb54(X86 *RECOMP_CTX c) {
    {   /* 009aeb54 PUSH 0x9e54c0 */
        uint32_t v_ = 0x9e54c0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aeb59 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aeb5eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aeb59u; recomp_jump(c, 0x9aeb5eu); return;
}
__attribute__((noinline)) void fn_009aeb5e(X86 *RECOMP_CTX c) {
    {   /* 009aeb5e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aeb5f RET */
}
__attribute__((noinline)) void fn_009aeb60(X86 *RECOMP_CTX c) {
    {   /* 009aeb60 PUSH 0xa1a828 */
        uint32_t v_ = 0xa1a828u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aeb65 PUSH 0xa1a814 */
        uint32_t v_ = 0xa1a814u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadf388u;  /* 009aeb6a MOV ECX,0xadf388 */
    {   /* 009aeb6f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aeb74u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9aeb6fu; recomp_jump(c, 0x9aeb74u); return;
}
__attribute__((noinline)) void fn_009aeb74(X86 *RECOMP_CTX c) {
    {   /* 009aeb74 PUSH 0x9e54d0 */
        uint32_t v_ = 0x9e54d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aeb79 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aeb7eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aeb79u; recomp_jump(c, 0x9aeb7eu); return;
}
__attribute__((noinline)) void fn_009aeb7e(X86 *RECOMP_CTX c) {
    {   /* 009aeb7e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aeb7f RET */
}
__attribute__((noinline)) void fn_009aeb80(X86 *RECOMP_CTX c) {
    {   /* 009aeb80 PUSH 0xa1a850 */
        uint32_t v_ = 0xa1a850u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aeb85 PUSH 0xa1a834 */
        uint32_t v_ = 0xa1a834u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade7c8u;  /* 009aeb8a MOV ECX,0xade7c8 */
    {   /* 009aeb8f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aeb94u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9aeb8fu; recomp_jump(c, 0x9aeb94u); return;
}
__attribute__((noinline)) void fn_009aeb94(X86 *RECOMP_CTX c) {
    {   /* 009aeb94 PUSH 0x9e54e0 */
        uint32_t v_ = 0x9e54e0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aeb99 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aeb9eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aeb99u; recomp_jump(c, 0x9aeb9eu); return;
}
__attribute__((noinline)) void fn_009aeb9e(X86 *RECOMP_CTX c) {
    {   /* 009aeb9e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aeb9f RET */
}
__attribute__((noinline)) void fn_009aeba0(X86 *RECOMP_CTX c) {
    {   /* 009aeba0 PUSH 0xa09e2c */
        uint32_t v_ = 0xa09e2cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aeba5 PUSH 0xa1a85c */
        uint32_t v_ = 0xa1a85cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadf340u;  /* 009aebaa MOV ECX,0xadf340 */
    {   /* 009aebaf CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aebb4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9aebafu; recomp_jump(c, 0x9aebb4u); return;
}
__attribute__((noinline)) void fn_009aebb4(X86 *RECOMP_CTX c) {
    {   /* 009aebb4 PUSH 0x9e54f0 */
        uint32_t v_ = 0x9e54f0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aebb9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aebbeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aebb9u; recomp_jump(c, 0x9aebbeu); return;
}
__attribute__((noinline)) void fn_009aebbe(X86 *RECOMP_CTX c) {
    {   /* 009aebbe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aebbf RET */
}
__attribute__((noinline)) void fn_009aebc0(X86 *RECOMP_CTX c) {
    {   /* 009aebc0 PUSH 0xa1a890 */
        uint32_t v_ = 0xa1a890u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aebc5 PUSH 0xa1a878 */
        uint32_t v_ = 0xa1a878u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadeeb0u;  /* 009aebca MOV ECX,0xadeeb0 */
    {   /* 009aebcf CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aebd4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9aebcfu; recomp_jump(c, 0x9aebd4u); return;
}
__attribute__((noinline)) void fn_009aebd4(X86 *RECOMP_CTX c) {
    {   /* 009aebd4 PUSH 0x9e5500 */
        uint32_t v_ = 0x9e5500u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aebd9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aebdeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aebd9u; recomp_jump(c, 0x9aebdeu); return;
}
__attribute__((noinline)) void fn_009aebde(X86 *RECOMP_CTX c) {
    {   /* 009aebde POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aebdf RET */
}
__attribute__((noinline)) void fn_009aebe0(X86 *RECOMP_CTX c) {
    {   /* 009aebe0 PUSH 0xa1a8bc */
        uint32_t v_ = 0xa1a8bcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aebe5 PUSH 0xa1a898 */
        uint32_t v_ = 0xa1a898u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadf2b8u;  /* 009aebea MOV ECX,0xadf2b8 */
    {   /* 009aebef CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aebf4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9aebefu; recomp_jump(c, 0x9aebf4u); return;
}
__attribute__((noinline)) void fn_009aebf4(X86 *RECOMP_CTX c) {
    {   /* 009aebf4 PUSH 0x9e5510 */
        uint32_t v_ = 0x9e5510u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aebf9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aebfeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aebf9u; recomp_jump(c, 0x9aebfeu); return;
}
__attribute__((noinline)) void fn_009aebfe(X86 *RECOMP_CTX c) {
    {   /* 009aebfe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aebff RET */
}
__attribute__((noinline)) void fn_009aec00(X86 *RECOMP_CTX c) {
    {   /* 009aec00 PUSH 0xa1a8e8 */
        uint32_t v_ = 0xa1a8e8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aec05 PUSH 0xa1a8d0 */
        uint32_t v_ = 0xa1a8d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadec10u;  /* 009aec0a MOV ECX,0xadec10 */
    {   /* 009aec0f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aec14u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9aec0fu; recomp_jump(c, 0x9aec14u); return;
}
__attribute__((noinline)) void fn_009aec14(X86 *RECOMP_CTX c) {
    {   /* 009aec14 PUSH 0x9e5520 */
        uint32_t v_ = 0x9e5520u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aec19 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aec1eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aec19u; recomp_jump(c, 0x9aec1eu); return;
}
__attribute__((noinline)) void fn_009aec1e(X86 *RECOMP_CTX c) {
    {   /* 009aec1e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aec1f RET */
}
__attribute__((noinline)) void fn_009aec20(X86 *RECOMP_CTX c) {
    {   /* 009aec20 PUSH 0xa1a908 */
        uint32_t v_ = 0xa1a908u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aec25 PUSH 0xa1a8ec */
        uint32_t v_ = 0xa1a8ecu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadef18u;  /* 009aec2a MOV ECX,0xadef18 */
    {   /* 009aec2f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aec34u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9aec2fu; recomp_jump(c, 0x9aec34u); return;
}
__attribute__((noinline)) void fn_009aec34(X86 *RECOMP_CTX c) {
    {   /* 009aec34 PUSH 0x9e5530 */
        uint32_t v_ = 0x9e5530u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aec39 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aec3eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aec39u; recomp_jump(c, 0x9aec3eu); return;
}
__attribute__((noinline)) void fn_009aec3e(X86 *RECOMP_CTX c) {
    {   /* 009aec3e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aec3f RET */
}
__attribute__((noinline)) void fn_009aec40(X86 *RECOMP_CTX c) {
    {   /* 009aec40 PUSH 0xa1a96c */
        uint32_t v_ = 0xa1a96cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aec45 PUSH 0xa1a958 */
        uint32_t v_ = 0xa1a958u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xaded08u;  /* 009aec4a MOV ECX,0xaded08 */
    {   /* 009aec4f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aec54u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9aec4fu; recomp_jump(c, 0x9aec54u); return;
}
__attribute__((noinline)) void fn_009aec54(X86 *RECOMP_CTX c) {
    {   /* 009aec54 PUSH 0x9e5540 */
        uint32_t v_ = 0x9e5540u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aec59 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aec5eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aec59u; recomp_jump(c, 0x9aec5eu); return;
}
__attribute__((noinline)) void fn_009aec5e(X86 *RECOMP_CTX c) {
    {   /* 009aec5e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aec5f RET */
}
__attribute__((noinline)) void fn_009aec60(X86 *RECOMP_CTX c) {
    {   /* 009aec60 PUSH 0xa1a9b8 */
        uint32_t v_ = 0xa1a9b8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aec65 PUSH 0xa1a99c */
        uint32_t v_ = 0xa1a99cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadf190u;  /* 009aec6a MOV ECX,0xadf190 */
    {   /* 009aec6f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aec74u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9aec6fu; recomp_jump(c, 0x9aec74u); return;
}
__attribute__((noinline)) void fn_009aec74(X86 *RECOMP_CTX c) {
    {   /* 009aec74 PUSH 0x9e5550 */
        uint32_t v_ = 0x9e5550u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aec79 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aec7eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aec79u; recomp_jump(c, 0x9aec7eu); return;
}
__attribute__((noinline)) void fn_009aec7e(X86 *RECOMP_CTX c) {
    {   /* 009aec7e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aec7f RET */
}
__attribute__((noinline)) void fn_009aec80(X86 *RECOMP_CTX c) {
    {   /* 009aec80 PUSH 0xa1aa10 */
        uint32_t v_ = 0xa1aa10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aec85 PUSH 0xa1a9f4 */
        uint32_t v_ = 0xa1a9f4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xaded58u;  /* 009aec8a MOV ECX,0xaded58 */
    {   /* 009aec8f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aec94u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9aec8fu; recomp_jump(c, 0x9aec94u); return;
}
__attribute__((noinline)) void fn_009aec94(X86 *RECOMP_CTX c) {
    {   /* 009aec94 PUSH 0x9e5560 */
        uint32_t v_ = 0x9e5560u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aec99 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aec9eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aec99u; recomp_jump(c, 0x9aec9eu); return;
}
__attribute__((noinline)) void fn_009aec9e(X86 *RECOMP_CTX c) {
    {   /* 009aec9e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aec9f RET */
}
__attribute__((noinline)) void fn_009aeca0(X86 *RECOMP_CTX c) {
    {   /* 009aeca0 PUSH 0xa1aa54 */
        uint32_t v_ = 0xa1aa54u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aeca5 PUSH 0xa1aa40 */
        uint32_t v_ = 0xa1aa40u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadf8a0u;  /* 009aecaa MOV ECX,0xadf8a0 */
    {   /* 009aecaf CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aecb4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9aecafu; recomp_jump(c, 0x9aecb4u); return;
}
__attribute__((noinline)) void fn_009aecb4(X86 *RECOMP_CTX c) {
    {   /* 009aecb4 PUSH 0x9e5570 */
        uint32_t v_ = 0x9e5570u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aecb9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aecbeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aecb9u; recomp_jump(c, 0x9aecbeu); return;
}
__attribute__((noinline)) void fn_009aecbe(X86 *RECOMP_CTX c) {
    {   /* 009aecbe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aecbf RET */
}
__attribute__((noinline)) void fn_009aecc0(X86 *RECOMP_CTX c) {
    {   /* 009aecc0 PUSH 0xa1aa98 */
        uint32_t v_ = 0xa1aa98u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aecc5 PUSH 0xa1aa88 */
        uint32_t v_ = 0xa1aa88u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadec40u;  /* 009aecca MOV ECX,0xadec40 */
    {   /* 009aeccf CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aecd4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9aeccfu; recomp_jump(c, 0x9aecd4u); return;
}
__attribute__((noinline)) void fn_009aecd4(X86 *RECOMP_CTX c) {
    {   /* 009aecd4 PUSH 0x9e5580 */
        uint32_t v_ = 0x9e5580u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aecd9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aecdeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aecd9u; recomp_jump(c, 0x9aecdeu); return;
}
__attribute__((noinline)) void fn_009aecde(X86 *RECOMP_CTX c) {
    {   /* 009aecde POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aecdf RET */
}
__attribute__((noinline)) void fn_009aece0(X86 *RECOMP_CTX c) {
    {   /* 009aece0 PUSH 0xa1aadc */
        uint32_t v_ = 0xa1aadcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aece5 PUSH 0xa1aac8 */
        uint32_t v_ = 0xa1aac8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadeb78u;  /* 009aecea MOV ECX,0xadeb78 */
    {   /* 009aecef CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aecf4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9aecefu; recomp_jump(c, 0x9aecf4u); return;
}
__attribute__((noinline)) void fn_009aecf4(X86 *RECOMP_CTX c) {
    {   /* 009aecf4 PUSH 0x9e5590 */
        uint32_t v_ = 0x9e5590u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aecf9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aecfeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aecf9u; recomp_jump(c, 0x9aecfeu); return;
}
__attribute__((noinline)) void fn_009aecfe(X86 *RECOMP_CTX c) {
    {   /* 009aecfe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aecff RET */
}
__attribute__((noinline)) void fn_009aed00(X86 *RECOMP_CTX c) {
    {   /* 009aed00 PUSH 0xa1ab1c */
        uint32_t v_ = 0xa1ab1cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aed05 PUSH 0xa1ab08 */
        uint32_t v_ = 0xa1ab08u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadf9c0u;  /* 009aed0a MOV ECX,0xadf9c0 */
    {   /* 009aed0f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aed14u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9aed0fu; recomp_jump(c, 0x9aed14u); return;
}
__attribute__((noinline)) void fn_009aed14(X86 *RECOMP_CTX c) {
    {   /* 009aed14 PUSH 0x9e55a0 */
        uint32_t v_ = 0x9e55a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aed19 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aed1eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aed19u; recomp_jump(c, 0x9aed1eu); return;
}
__attribute__((noinline)) void fn_009aed1e(X86 *RECOMP_CTX c) {
    {   /* 009aed1e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aed1f RET */
}
__attribute__((noinline)) void fn_009aed20(X86 *RECOMP_CTX c) {
    {   /* 009aed20 PUSH 0xa1ab50 */
        uint32_t v_ = 0xa1ab50u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aed25 PUSH 0xa1ab40 */
        uint32_t v_ = 0xa1ab40u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadeea0u;  /* 009aed2a MOV ECX,0xadeea0 */
    {   /* 009aed2f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aed34u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9aed2fu; recomp_jump(c, 0x9aed34u); return;
}
__attribute__((noinline)) void fn_009aed34(X86 *RECOMP_CTX c) {
    {   /* 009aed34 PUSH 0x9e55b0 */
        uint32_t v_ = 0x9e55b0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aed39 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aed3eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aed39u; recomp_jump(c, 0x9aed3eu); return;
}
__attribute__((noinline)) void fn_009aed3e(X86 *RECOMP_CTX c) {
    {   /* 009aed3e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aed3f RET */
}
__attribute__((noinline)) void fn_009aed40(X86 *RECOMP_CTX c) {
    {   /* 009aed40 PUSH 0xa1ab78 */
        uint32_t v_ = 0xa1ab78u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aed45 PUSH 0xa1ab60 */
        uint32_t v_ = 0xa1ab60u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadeca8u;  /* 009aed4a MOV ECX,0xadeca8 */
    {   /* 009aed4f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aed54u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9aed4fu; recomp_jump(c, 0x9aed54u); return;
}
__attribute__((noinline)) void fn_009aed54(X86 *RECOMP_CTX c) {
    {   /* 009aed54 PUSH 0x9e55c0 */
        uint32_t v_ = 0x9e55c0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aed59 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aed5eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aed59u; recomp_jump(c, 0x9aed5eu); return;
}
__attribute__((noinline)) void fn_009aed5e(X86 *RECOMP_CTX c) {
    {   /* 009aed5e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aed5f RET */
}
__attribute__((noinline)) void fn_009aed60(X86 *RECOMP_CTX c) {
    {   /* 009aed60 PUSH 0xa1abd8 */
        uint32_t v_ = 0xa1abd8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aed65 PUSH 0xa1abc8 */
        uint32_t v_ = 0xa1abc8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade8d0u;  /* 009aed6a MOV ECX,0xade8d0 */
    {   /* 009aed6f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aed74u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9aed6fu; recomp_jump(c, 0x9aed74u); return;
}
__attribute__((noinline)) void fn_009aed74(X86 *RECOMP_CTX c) {
    {   /* 009aed74 PUSH 0x9e55d0 */
        uint32_t v_ = 0x9e55d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aed79 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aed7eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aed79u; recomp_jump(c, 0x9aed7eu); return;
}
__attribute__((noinline)) void fn_009aed7e(X86 *RECOMP_CTX c) {
    {   /* 009aed7e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aed7f RET */
}
__attribute__((noinline)) void fn_009aed80(X86 *RECOMP_CTX c) {
    {   /* 009aed80 PUSH 0xa1ac04 */
        uint32_t v_ = 0xa1ac04u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aed85 PUSH 0xa1abf4 */
        uint32_t v_ = 0xa1abf4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadeb48u;  /* 009aed8a MOV ECX,0xadeb48 */
    {   /* 009aed8f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aed94u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9aed8fu; recomp_jump(c, 0x9aed94u); return;
}
__attribute__((noinline)) void fn_009aed94(X86 *RECOMP_CTX c) {
    {   /* 009aed94 PUSH 0x9e55e0 */
        uint32_t v_ = 0x9e55e0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aed99 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aed9eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aed99u; recomp_jump(c, 0x9aed9eu); return;
}
__attribute__((noinline)) void fn_009aed9e(X86 *RECOMP_CTX c) {
    {   /* 009aed9e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aed9f RET */
}
__attribute__((noinline)) void fn_009aeda0(X86 *RECOMP_CTX c) {
    {   /* 009aeda0 PUSH 0xa1ac24 */
        uint32_t v_ = 0xa1ac24u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aeda5 PUSH 0xa1ac14 */
        uint32_t v_ = 0xa1ac14u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadf7a8u;  /* 009aedaa MOV ECX,0xadf7a8 */
    {   /* 009aedaf CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aedb4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9aedafu; recomp_jump(c, 0x9aedb4u); return;
}
__attribute__((noinline)) void fn_009aedb4(X86 *RECOMP_CTX c) {
    {   /* 009aedb4 PUSH 0x9e55f0 */
        uint32_t v_ = 0x9e55f0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aedb9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aedbeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aedb9u; recomp_jump(c, 0x9aedbeu); return;
}
__attribute__((noinline)) void fn_009aedbe(X86 *RECOMP_CTX c) {
    {   /* 009aedbe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aedbf RET */
}
__attribute__((noinline)) void fn_009aedc0(X86 *RECOMP_CTX c) {
    {   /* 009aedc0 PUSH 0xa1ac44 */
        uint32_t v_ = 0xa1ac44u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aedc5 PUSH 0xa1ac34 */
        uint32_t v_ = 0xa1ac34u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadf8c8u;  /* 009aedca MOV ECX,0xadf8c8 */
    {   /* 009aedcf CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aedd4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9aedcfu; recomp_jump(c, 0x9aedd4u); return;
}
__attribute__((noinline)) void fn_009aedd4(X86 *RECOMP_CTX c) {
    {   /* 009aedd4 PUSH 0x9e5600 */
        uint32_t v_ = 0x9e5600u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aedd9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aeddeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aedd9u; recomp_jump(c, 0x9aeddeu); return;
}
__attribute__((noinline)) void fn_009aedde(X86 *RECOMP_CTX c) {
    {   /* 009aedde POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aeddf RET */
}
__attribute__((noinline)) void fn_009aede0(X86 *RECOMP_CTX c) {
    {   /* 009aede0 PUSH 0xa1ac84 */
        uint32_t v_ = 0xa1ac84u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aede5 PUSH 0xa1ac74 */
        uint32_t v_ = 0xa1ac74u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadf430u;  /* 009aedea MOV ECX,0xadf430 */
    {   /* 009aedef CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aedf4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9aedefu; recomp_jump(c, 0x9aedf4u); return;
}
__attribute__((noinline)) void fn_009aedf4(X86 *RECOMP_CTX c) {
    {   /* 009aedf4 PUSH 0x9e5610 */
        uint32_t v_ = 0x9e5610u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aedf9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aedfeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aedf9u; recomp_jump(c, 0x9aedfeu); return;
}
__attribute__((noinline)) void fn_009aedfe(X86 *RECOMP_CTX c) {
    {   /* 009aedfe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aedff RET */
}
__attribute__((noinline)) void fn_009aee00(X86 *RECOMP_CTX c) {
    {   /* 009aee00 PUSH 0xa1acc4 */
        uint32_t v_ = 0xa1acc4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aee05 PUSH 0xa1acb4 */
        uint32_t v_ = 0xa1acb4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadf298u;  /* 009aee0a MOV ECX,0xadf298 */
    {   /* 009aee0f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aee14u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9aee0fu; recomp_jump(c, 0x9aee14u); return;
}
__attribute__((noinline)) void fn_009aee14(X86 *RECOMP_CTX c) {
    {   /* 009aee14 PUSH 0x9e5620 */
        uint32_t v_ = 0x9e5620u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aee19 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aee1eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aee19u; recomp_jump(c, 0x9aee1eu); return;
}
__attribute__((noinline)) void fn_009aee1e(X86 *RECOMP_CTX c) {
    {   /* 009aee1e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aee1f RET */
}
__attribute__((noinline)) void fn_009aee20(X86 *RECOMP_CTX c) {
    {   /* 009aee20 PUSH 0xa1ace4 */
        uint32_t v_ = 0xa1ace4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aee25 PUSH 0xa1acd8 */
        uint32_t v_ = 0xa1acd8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade820u;  /* 009aee2a MOV ECX,0xade820 */
    {   /* 009aee2f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aee34u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9aee2fu; recomp_jump(c, 0x9aee34u); return;
}
__attribute__((noinline)) void fn_009aee34(X86 *RECOMP_CTX c) {
    {   /* 009aee34 PUSH 0x9e5630 */
        uint32_t v_ = 0x9e5630u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aee39 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aee3eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aee39u; recomp_jump(c, 0x9aee3eu); return;
}
__attribute__((noinline)) void fn_009aee3e(X86 *RECOMP_CTX c) {
    {   /* 009aee3e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aee3f RET */
}
__attribute__((noinline)) void fn_009aee40(X86 *RECOMP_CTX c) {
    {   /* 009aee40 PUSH 0xa1ad04 */
        uint32_t v_ = 0xa1ad04u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aee45 PUSH 0xa1acf4 */
        uint32_t v_ = 0xa1acf4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadf6a8u;  /* 009aee4a MOV ECX,0xadf6a8 */
    {   /* 009aee4f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aee54u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9aee4fu; recomp_jump(c, 0x9aee54u); return;
}
__attribute__((noinline)) void fn_009aee54(X86 *RECOMP_CTX c) {
    {   /* 009aee54 PUSH 0x9e5640 */
        uint32_t v_ = 0x9e5640u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aee59 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aee5eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aee59u; recomp_jump(c, 0x9aee5eu); return;
}
__attribute__((noinline)) void fn_009aee5e(X86 *RECOMP_CTX c) {
    {   /* 009aee5e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aee5f RET */
}
__attribute__((noinline)) void fn_009aee60(X86 *RECOMP_CTX c) {
    {   /* 009aee60 PUSH 0xa1ad20 */
        uint32_t v_ = 0xa1ad20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aee65 PUSH 0xa1ad14 */
        uint32_t v_ = 0xa1ad14u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadeec0u;  /* 009aee6a MOV ECX,0xadeec0 */
    {   /* 009aee6f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aee74u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9aee6fu; recomp_jump(c, 0x9aee74u); return;
}
__attribute__((noinline)) void fn_009aee74(X86 *RECOMP_CTX c) {
    {   /* 009aee74 PUSH 0x9e5650 */
        uint32_t v_ = 0x9e5650u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aee79 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aee7eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aee79u; recomp_jump(c, 0x9aee7eu); return;
}
__attribute__((noinline)) void fn_009aee7e(X86 *RECOMP_CTX c) {
    {   /* 009aee7e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aee7f RET */
}
__attribute__((noinline)) void fn_009aee80(X86 *RECOMP_CTX c) {
    {   /* 009aee80 PUSH 0xa1ad3c */
        uint32_t v_ = 0xa1ad3cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aee85 PUSH 0xa1ad2c */
        uint32_t v_ = 0xa1ad2cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadf080u;  /* 009aee8a MOV ECX,0xadf080 */
    {   /* 009aee8f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aee94u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9aee8fu; recomp_jump(c, 0x9aee94u); return;
}
__attribute__((noinline)) void fn_009aee94(X86 *RECOMP_CTX c) {
    {   /* 009aee94 PUSH 0x9e5660 */
        uint32_t v_ = 0x9e5660u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aee99 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aee9eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aee99u; recomp_jump(c, 0x9aee9eu); return;
}
__attribute__((noinline)) void fn_009aee9e(X86 *RECOMP_CTX c) {
    {   /* 009aee9e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aee9f RET */
}
__attribute__((noinline)) void fn_009aeea0(X86 *RECOMP_CTX c) {
    {   /* 009aeea0 PUSH 0xa1ad5c */
        uint32_t v_ = 0xa1ad5cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aeea5 PUSH 0xa1ad50 */
        uint32_t v_ = 0xa1ad50u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadf2a0u;  /* 009aeeaa MOV ECX,0xadf2a0 */
    {   /* 009aeeaf CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aeeb4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9aeeafu; recomp_jump(c, 0x9aeeb4u); return;
}
__attribute__((noinline)) void fn_009aeeb4(X86 *RECOMP_CTX c) {
    {   /* 009aeeb4 PUSH 0x9e5670 */
        uint32_t v_ = 0x9e5670u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aeeb9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aeebeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aeeb9u; recomp_jump(c, 0x9aeebeu); return;
}
__attribute__((noinline)) void fn_009aeebe(X86 *RECOMP_CTX c) {
    {   /* 009aeebe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aeebf RET */
}
__attribute__((noinline)) void fn_009aeec0(X86 *RECOMP_CTX c) {
    {   /* 009aeec0 PUSH 0xa1ad80 */
        uint32_t v_ = 0xa1ad80u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aeec5 PUSH 0xa1ad6c */
        uint32_t v_ = 0xa1ad6cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade9f8u;  /* 009aeeca MOV ECX,0xade9f8 */
    {   /* 009aeecf CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aeed4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9aeecfu; recomp_jump(c, 0x9aeed4u); return;
}
__attribute__((noinline)) void fn_009aeed4(X86 *RECOMP_CTX c) {
    {   /* 009aeed4 PUSH 0x9e5680 */
        uint32_t v_ = 0x9e5680u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aeed9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aeedeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aeed9u; recomp_jump(c, 0x9aeedeu); return;
}
__attribute__((noinline)) void fn_009aeede(X86 *RECOMP_CTX c) {
    {   /* 009aeede POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aeedf RET */
}
__attribute__((noinline)) void fn_009aeee0(X86 *RECOMP_CTX c) {
    {   /* 009aeee0 PUSH 0xa1ada8 */
        uint32_t v_ = 0xa1ada8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aeee5 PUSH 0xa1ad94 */
        uint32_t v_ = 0xa1ad94u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadedd8u;  /* 009aeeea MOV ECX,0xadedd8 */
    {   /* 009aeeef CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aeef4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9aeeefu; recomp_jump(c, 0x9aeef4u); return;
}
__attribute__((noinline)) void fn_009aeef4(X86 *RECOMP_CTX c) {
    {   /* 009aeef4 PUSH 0x9e5690 */
        uint32_t v_ = 0x9e5690u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aeef9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aeefeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aeef9u; recomp_jump(c, 0x9aeefeu); return;
}
__attribute__((noinline)) void fn_009aeefe(X86 *RECOMP_CTX c) {
    {   /* 009aeefe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aeeff RET */
}
__attribute__((noinline)) void fn_009aef00(X86 *RECOMP_CTX c) {
    {   /* 009aef00 PUSH 0xa1ae58 */
        uint32_t v_ = 0xa1ae58u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aef05 PUSH 0xa1ae40 */
        uint32_t v_ = 0xa1ae40u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadf6e0u;  /* 009aef0a MOV ECX,0xadf6e0 */
    {   /* 009aef0f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aef14u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9aef0fu; recomp_jump(c, 0x9aef14u); return;
}
__attribute__((noinline)) void fn_009aef14(X86 *RECOMP_CTX c) {
    {   /* 009aef14 PUSH 0x9e56a0 */
        uint32_t v_ = 0x9e56a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aef19 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aef1eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aef19u; recomp_jump(c, 0x9aef1eu); return;
}
__attribute__((noinline)) void fn_009aef1e(X86 *RECOMP_CTX c) {
    {   /* 009aef1e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aef1f RET */
}
__attribute__((noinline)) void fn_009aef20(X86 *RECOMP_CTX c) {
    {   /* 009aef20 PUSH 0xa1aef0 */
        uint32_t v_ = 0xa1aef0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aef25 PUSH 0xa1aed8 */
        uint32_t v_ = 0xa1aed8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadf330u;  /* 009aef2a MOV ECX,0xadf330 */
    {   /* 009aef2f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aef34u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9aef2fu; recomp_jump(c, 0x9aef34u); return;
}
__attribute__((noinline)) void fn_009aef34(X86 *RECOMP_CTX c) {
    {   /* 009aef34 PUSH 0x9e56b0 */
        uint32_t v_ = 0x9e56b0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aef39 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aef3eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aef39u; recomp_jump(c, 0x9aef3eu); return;
}
__attribute__((noinline)) void fn_009aef3e(X86 *RECOMP_CTX c) {
    {   /* 009aef3e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aef3f RET */
}
__attribute__((noinline)) void fn_009aef40(X86 *RECOMP_CTX c) {
    {   /* 009aef40 PUSH 0xa1af6c */
        uint32_t v_ = 0xa1af6cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aef45 PUSH 0xa1af60 */
        uint32_t v_ = 0xa1af60u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadee68u;  /* 009aef4a MOV ECX,0xadee68 */
    {   /* 009aef4f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aef54u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9aef4fu; recomp_jump(c, 0x9aef54u); return;
}
__attribute__((noinline)) void fn_009aef54(X86 *RECOMP_CTX c) {
    {   /* 009aef54 PUSH 0x9e56c0 */
        uint32_t v_ = 0x9e56c0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aef59 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aef5eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aef59u; recomp_jump(c, 0x9aef5eu); return;
}
__attribute__((noinline)) void fn_009aef5e(X86 *RECOMP_CTX c) {
    {   /* 009aef5e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aef5f RET */
}
__attribute__((noinline)) void fn_009aef60(X86 *RECOMP_CTX c) {
    {   /* 009aef60 PUSH 0xa1af90 */
        uint32_t v_ = 0xa1af90u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aef65 PUSH 0xa1af84 */
        uint32_t v_ = 0xa1af84u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadf930u;  /* 009aef6a MOV ECX,0xadf930 */
    {   /* 009aef6f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aef74u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9aef6fu; recomp_jump(c, 0x9aef74u); return;
}
__attribute__((noinline)) void fn_009aef74(X86 *RECOMP_CTX c) {
    {   /* 009aef74 PUSH 0x9e56d0 */
        uint32_t v_ = 0x9e56d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aef79 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aef7eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aef79u; recomp_jump(c, 0x9aef7eu); return;
}
__attribute__((noinline)) void fn_009aef7e(X86 *RECOMP_CTX c) {
    {   /* 009aef7e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aef7f RET */
}
__attribute__((noinline)) void fn_009aef80(X86 *RECOMP_CTX c) {
    {   /* 009aef80 PUSH 0xa1afc0 */
        uint32_t v_ = 0xa1afc0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aef85 PUSH 0xa1afa4 */
        uint32_t v_ = 0xa1afa4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadea78u;  /* 009aef8a MOV ECX,0xadea78 */
    {   /* 009aef8f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aef94u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9aef8fu; recomp_jump(c, 0x9aef94u); return;
}
__attribute__((noinline)) void fn_009aef94(X86 *RECOMP_CTX c) {
    {   /* 009aef94 PUSH 0x9e56e0 */
        uint32_t v_ = 0x9e56e0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aef99 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aef9eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aef99u; recomp_jump(c, 0x9aef9eu); return;
}
__attribute__((noinline)) void fn_009aef9e(X86 *RECOMP_CTX c) {
    {   /* 009aef9e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aef9f RET */
}
__attribute__((noinline)) void fn_009aefa0(X86 *RECOMP_CTX c) {
    {   /* 009aefa0 PUSH 0xa1b020 */
        uint32_t v_ = 0xa1b020u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aefa5 PUSH 0xa1b004 */
        uint32_t v_ = 0xa1b004u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade868u;  /* 009aefaa MOV ECX,0xade868 */
    {   /* 009aefaf CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aefb4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9aefafu; recomp_jump(c, 0x9aefb4u); return;
}
__attribute__((noinline)) void fn_009aefb4(X86 *RECOMP_CTX c) {
    {   /* 009aefb4 PUSH 0x9e56f0 */
        uint32_t v_ = 0x9e56f0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aefb9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aefbeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aefb9u; recomp_jump(c, 0x9aefbeu); return;
}
__attribute__((noinline)) void fn_009aefbe(X86 *RECOMP_CTX c) {
    {   /* 009aefbe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aefbf RET */
}
__attribute__((noinline)) void fn_009aefc0(X86 *RECOMP_CTX c) {
    {   /* 009aefc0 PUSH 0xa1b0a0 */
        uint32_t v_ = 0xa1b0a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aefc5 PUSH 0xa1b080 */
        uint32_t v_ = 0xa1b080u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade778u;  /* 009aefca MOV ECX,0xade778 */
    {   /* 009aefcf CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aefd4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9aefcfu; recomp_jump(c, 0x9aefd4u); return;
}
__attribute__((noinline)) void fn_009aefd4(X86 *RECOMP_CTX c) {
    {   /* 009aefd4 PUSH 0x9e5700 */
        uint32_t v_ = 0x9e5700u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aefd9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aefdeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aefd9u; recomp_jump(c, 0x9aefdeu); return;
}
__attribute__((noinline)) void fn_009aefde(X86 *RECOMP_CTX c) {
    {   /* 009aefde POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aefdf RET */
}
__attribute__((noinline)) void fn_009aefe0(X86 *RECOMP_CTX c) {
    {   /* 009aefe0 PUSH 0xa1b100 */
        uint32_t v_ = 0xa1b100u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aefe5 PUSH 0xa1b0e8 */
        uint32_t v_ = 0xa1b0e8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadf1a8u;  /* 009aefea MOV ECX,0xadf1a8 */
    {   /* 009aefef CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aeff4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9aefefu; recomp_jump(c, 0x9aeff4u); return;
}
__attribute__((noinline)) void fn_009aeff4(X86 *RECOMP_CTX c) {
    {   /* 009aeff4 PUSH 0x9e5710 */
        uint32_t v_ = 0x9e5710u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aeff9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aeffeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aeff9u; recomp_jump(c, 0x9aeffeu); return;
}
__attribute__((noinline)) void fn_009aeffe(X86 *RECOMP_CTX c) {
    {   /* 009aeffe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aefff RET */
}
__attribute__((noinline)) void fn_009af000(X86 *RECOMP_CTX c) {
    {   /* 009af000 PUSH 0xa1b1cc */
        uint32_t v_ = 0xa1b1ccu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009af005 PUSH 0xa1b1b4 */
        uint32_t v_ = 0xa1b1b4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade928u;  /* 009af00a MOV ECX,0xade928 */
    {   /* 009af00f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9af014u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9af00fu; recomp_jump(c, 0x9af014u); return;
}
__attribute__((noinline)) void fn_009af014(X86 *RECOMP_CTX c) {
    {   /* 009af014 PUSH 0x9e5720 */
        uint32_t v_ = 0x9e5720u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009af019 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9af01eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9af019u; recomp_jump(c, 0x9af01eu); return;
}
__attribute__((noinline)) void fn_009af01e(X86 *RECOMP_CTX c) {
    {   /* 009af01e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009af01f RET */
}
__attribute__((noinline)) void fn_009af020(X86 *RECOMP_CTX c) {
    {   /* 009af020 PUSH 0xa1b208 */
        uint32_t v_ = 0xa1b208u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009af025 PUSH 0xa1b1f0 */
        uint32_t v_ = 0xa1b1f0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade7a0u;  /* 009af02a MOV ECX,0xade7a0 */
    {   /* 009af02f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9af034u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9af02fu; recomp_jump(c, 0x9af034u); return;
}
__attribute__((noinline)) void fn_009af034(X86 *RECOMP_CTX c) {
    {   /* 009af034 PUSH 0x9e5730 */
        uint32_t v_ = 0x9e5730u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009af039 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9af03eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9af039u; recomp_jump(c, 0x9af03eu); return;
}
__attribute__((noinline)) void fn_009af03e(X86 *RECOMP_CTX c) {
    {   /* 009af03e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009af03f RET */
}
__attribute__((noinline)) void fn_009af040(X86 *RECOMP_CTX c) {
    {   /* 009af040 PUSH 0xa1b23c */
        uint32_t v_ = 0xa1b23cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009af045 PUSH 0xa1b22c */
        uint32_t v_ = 0xa1b22cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadf910u;  /* 009af04a MOV ECX,0xadf910 */
    {   /* 009af04f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9af054u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9af04fu; recomp_jump(c, 0x9af054u); return;
}
__attribute__((noinline)) void fn_009af054(X86 *RECOMP_CTX c) {
    {   /* 009af054 PUSH 0x9e5740 */
        uint32_t v_ = 0x9e5740u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009af059 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9af05eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9af059u; recomp_jump(c, 0x9af05eu); return;
}
__attribute__((noinline)) void fn_009af05e(X86 *RECOMP_CTX c) {
    {   /* 009af05e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009af05f RET */
}
__attribute__((noinline)) void fn_009af060(X86 *RECOMP_CTX c) {
    {   /* 009af060 PUSH 0xa1b260 */
        uint32_t v_ = 0xa1b260u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009af065 PUSH 0xa1b254 */
        uint32_t v_ = 0xa1b254u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadf3e8u;  /* 009af06a MOV ECX,0xadf3e8 */
    {   /* 009af06f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9af074u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9af06fu; recomp_jump(c, 0x9af074u); return;
}
__attribute__((noinline)) void fn_009af074(X86 *RECOMP_CTX c) {
    {   /* 009af074 PUSH 0x9e5750 */
        uint32_t v_ = 0x9e5750u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009af079 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9af07eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9af079u; recomp_jump(c, 0x9af07eu); return;
}
__attribute__((noinline)) void fn_009af07e(X86 *RECOMP_CTX c) {
    {   /* 009af07e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009af07f RET */
}
__attribute__((noinline)) void fn_009af080(X86 *RECOMP_CTX c) {
    {   /* 009af080 PUSH 0xa1b280 */
        uint32_t v_ = 0xa1b280u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009af085 PUSH 0xa1b26c */
        uint32_t v_ = 0xa1b26cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadea48u;  /* 009af08a MOV ECX,0xadea48 */
    {   /* 009af08f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9af094u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9af08fu; recomp_jump(c, 0x9af094u); return;
}
__attribute__((noinline)) void fn_009af094(X86 *RECOMP_CTX c) {
    {   /* 009af094 PUSH 0x9e5760 */
        uint32_t v_ = 0x9e5760u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009af099 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9af09eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9af099u; recomp_jump(c, 0x9af09eu); return;
}
__attribute__((noinline)) void fn_009af09e(X86 *RECOMP_CTX c) {
    {   /* 009af09e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009af09f RET */
}
__attribute__((noinline)) void fn_009af0a0(X86 *RECOMP_CTX c) {
    {   /* 009af0a0 PUSH 0xa1b2ac */
        uint32_t v_ = 0xa1b2acu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009af0a5 PUSH 0xa1b298 */
        uint32_t v_ = 0xa1b298u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadeb08u;  /* 009af0aa MOV ECX,0xadeb08 */
    {   /* 009af0af CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9af0b4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9af0afu; recomp_jump(c, 0x9af0b4u); return;
}
__attribute__((noinline)) void fn_009af0b4(X86 *RECOMP_CTX c) {
    {   /* 009af0b4 PUSH 0x9e5770 */
        uint32_t v_ = 0x9e5770u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009af0b9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9af0beu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9af0b9u; recomp_jump(c, 0x9af0beu); return;
}
__attribute__((noinline)) void fn_009af0be(X86 *RECOMP_CTX c) {
    {   /* 009af0be POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009af0bf RET */
}
__attribute__((noinline)) void fn_009af0c0(X86 *RECOMP_CTX c) {
    {   /* 009af0c0 PUSH 0xa1b2d0 */
        uint32_t v_ = 0xa1b2d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009af0c5 PUSH 0xa1b2c4 */
        uint32_t v_ = 0xa1b2c4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadef58u;  /* 009af0ca MOV ECX,0xadef58 */
    {   /* 009af0cf CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9af0d4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9af0cfu; recomp_jump(c, 0x9af0d4u); return;
}
__attribute__((noinline)) void fn_009af0d4(X86 *RECOMP_CTX c) {
    {   /* 009af0d4 PUSH 0x9e5780 */
        uint32_t v_ = 0x9e5780u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009af0d9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9af0deu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9af0d9u; recomp_jump(c, 0x9af0deu); return;
}
__attribute__((noinline)) void fn_009af0de(X86 *RECOMP_CTX c) {
    {   /* 009af0de POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009af0df RET */
}
__attribute__((noinline)) void fn_009af0e0(X86 *RECOMP_CTX c) {
    {   /* 009af0e0 PUSH 0xa1b2fc */
        uint32_t v_ = 0xa1b2fcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009af0e5 PUSH 0xa1b2f0 */
        uint32_t v_ = 0xa1b2f0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xaded28u;  /* 009af0ea MOV ECX,0xaded28 */
    {   /* 009af0ef CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9af0f4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9af0efu; recomp_jump(c, 0x9af0f4u); return;
}
__attribute__((noinline)) void fn_009af0f4(X86 *RECOMP_CTX c) {
    {   /* 009af0f4 PUSH 0x9e5790 */
        uint32_t v_ = 0x9e5790u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009af0f9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9af0feu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9af0f9u; recomp_jump(c, 0x9af0feu); return;
}
__attribute__((noinline)) void fn_009af0fe(X86 *RECOMP_CTX c) {
    {   /* 009af0fe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009af0ff RET */
}
__attribute__((noinline)) void fn_009af100(X86 *RECOMP_CTX c) {
    {   /* 009af100 PUSH 0xa1b330 */
        uint32_t v_ = 0xa1b330u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009af105 PUSH 0xa1b320 */
        uint32_t v_ = 0xa1b320u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadf740u;  /* 009af10a MOV ECX,0xadf740 */
    {   /* 009af10f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9af114u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9af10fu; recomp_jump(c, 0x9af114u); return;
}
__attribute__((noinline)) void fn_009af114(X86 *RECOMP_CTX c) {
    {   /* 009af114 PUSH 0x9e57a0 */
        uint32_t v_ = 0x9e57a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009af119 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9af11eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9af119u; recomp_jump(c, 0x9af11eu); return;
}
__attribute__((noinline)) void fn_009af11e(X86 *RECOMP_CTX c) {
    {   /* 009af11e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009af11f RET */
}
__attribute__((noinline)) void fn_009af120(X86 *RECOMP_CTX c) {
    {   /* 009af120 PUSH 0xa1b394 */
        uint32_t v_ = 0xa1b394u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009af125 PUSH 0xa1b380 */
        uint32_t v_ = 0xa1b380u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadeff8u;  /* 009af12a MOV ECX,0xadeff8 */
    {   /* 009af12f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9af134u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9af12fu; recomp_jump(c, 0x9af134u); return;
}
__attribute__((noinline)) void fn_009af134(X86 *RECOMP_CTX c) {
    {   /* 009af134 PUSH 0x9e57b0 */
        uint32_t v_ = 0x9e57b0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009af139 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9af13eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9af139u; recomp_jump(c, 0x9af13eu); return;
}
__attribute__((noinline)) void fn_009af13e(X86 *RECOMP_CTX c) {
    {   /* 009af13e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009af13f RET */
}
__attribute__((noinline)) void fn_009af140(X86 *RECOMP_CTX c) {
    {   /* 009af140 PUSH 0xa1b3d4 */
        uint32_t v_ = 0xa1b3d4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009af145 PUSH 0xa1b3c4 */
        uint32_t v_ = 0xa1b3c4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadedc0u;  /* 009af14a MOV ECX,0xadedc0 */
    {   /* 009af14f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9af154u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9af14fu; recomp_jump(c, 0x9af154u); return;
}
__attribute__((noinline)) void fn_009af154(X86 *RECOMP_CTX c) {
    {   /* 009af154 PUSH 0x9e57c0 */
        uint32_t v_ = 0x9e57c0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009af159 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9af15eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9af159u; recomp_jump(c, 0x9af15eu); return;
}
__attribute__((noinline)) void fn_009af15e(X86 *RECOMP_CTX c) {
    {   /* 009af15e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009af15f RET */
}
__attribute__((noinline)) void fn_009af160(X86 *RECOMP_CTX c) {
    {   /* 009af160 PUSH 0xa1b428 */
        uint32_t v_ = 0xa1b428u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009af165 PUSH 0xa1b410 */
        uint32_t v_ = 0xa1b410u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade880u;  /* 009af16a MOV ECX,0xade880 */
    {   /* 009af16f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9af174u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9af16fu; recomp_jump(c, 0x9af174u); return;
}
__attribute__((noinline)) void fn_009af174(X86 *RECOMP_CTX c) {
    {   /* 009af174 PUSH 0x9e57d0 */
        uint32_t v_ = 0x9e57d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009af179 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9af17eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9af179u; recomp_jump(c, 0x9af17eu); return;
}
__attribute__((noinline)) void fn_009af17e(X86 *RECOMP_CTX c) {
    {   /* 009af17e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009af17f RET */
}
__attribute__((noinline)) void fn_009af180(X86 *RECOMP_CTX c) {
    {   /* 009af180 PUSH 0xa1b490 */
        uint32_t v_ = 0xa1b490u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009af185 PUSH 0xa1b47c */
        uint32_t v_ = 0xa1b47cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadf7d0u;  /* 009af18a MOV ECX,0xadf7d0 */
    {   /* 009af18f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9af194u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9af18fu; recomp_jump(c, 0x9af194u); return;
}
__attribute__((noinline)) void fn_009af194(X86 *RECOMP_CTX c) {
    {   /* 009af194 PUSH 0x9e57e0 */
        uint32_t v_ = 0x9e57e0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009af199 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9af19eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9af199u; recomp_jump(c, 0x9af19eu); return;
}
__attribute__((noinline)) void fn_009af19e(X86 *RECOMP_CTX c) {
    {   /* 009af19e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009af19f RET */
}
__attribute__((noinline)) void fn_009af1a0(X86 *RECOMP_CTX c) {
    {   /* 009af1a0 PUSH 0xa1b4f8 */
        uint32_t v_ = 0xa1b4f8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009af1a5 PUSH 0xa1b4f0 */
        uint32_t v_ = 0xa1b4f0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadf648u;  /* 009af1aa MOV ECX,0xadf648 */
    {   /* 009af1af CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9af1b4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9af1afu; recomp_jump(c, 0x9af1b4u); return;
}
__attribute__((noinline)) void fn_009af1b4(X86 *RECOMP_CTX c) {
    {   /* 009af1b4 PUSH 0x9e57f0 */
        uint32_t v_ = 0x9e57f0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009af1b9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9af1beu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9af1b9u; recomp_jump(c, 0x9af1beu); return;
}
__attribute__((noinline)) void fn_009af1be(X86 *RECOMP_CTX c) {
    {   /* 009af1be POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009af1bf RET */
}
__attribute__((noinline)) void fn_009af1c0(X86 *RECOMP_CTX c) {
    {   /* 009af1c0 PUSH 0xa1b50c */
        uint32_t v_ = 0xa1b50cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009af1c5 PUSH 0xa1b500 */
        uint32_t v_ = 0xa1b500u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadecb8u;  /* 009af1ca MOV ECX,0xadecb8 */
    {   /* 009af1cf CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9af1d4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9af1cfu; recomp_jump(c, 0x9af1d4u); return;
}
__attribute__((noinline)) void fn_009af1d4(X86 *RECOMP_CTX c) {
    {   /* 009af1d4 PUSH 0x9e5800 */
        uint32_t v_ = 0x9e5800u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009af1d9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9af1deu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9af1d9u; recomp_jump(c, 0x9af1deu); return;
}
__attribute__((noinline)) void fn_009af1de(X86 *RECOMP_CTX c) {
    {   /* 009af1de POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009af1df RET */
}
__attribute__((noinline)) void fn_009af1e0(X86 *RECOMP_CTX c) {
    {   /* 009af1e0 PUSH 0xa1b520 */
        uint32_t v_ = 0xa1b520u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009af1e5 PUSH 0xa1b518 */
        uint32_t v_ = 0xa1b518u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade750u;  /* 009af1ea MOV ECX,0xade750 */
    {   /* 009af1ef CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9af1f4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9af1efu; recomp_jump(c, 0x9af1f4u); return;
}
__attribute__((noinline)) void fn_009af1f4(X86 *RECOMP_CTX c) {
    {   /* 009af1f4 PUSH 0x9e5810 */
        uint32_t v_ = 0x9e5810u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009af1f9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9af1feu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9af1f9u; recomp_jump(c, 0x9af1feu); return;
}
__attribute__((noinline)) void fn_009af1fe(X86 *RECOMP_CTX c) {
    {   /* 009af1fe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009af1ff RET */
}
__attribute__((noinline)) void fn_009af200(X86 *RECOMP_CTX c) {
    {   /* 009af200 PUSH 0xa1b53c */
        uint32_t v_ = 0xa1b53cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009af205 PUSH 0xa1b524 */
        uint32_t v_ = 0xa1b524u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadf9b0u;  /* 009af20a MOV ECX,0xadf9b0 */
    {   /* 009af20f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9af214u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9af20fu; recomp_jump(c, 0x9af214u); return;
}
__attribute__((noinline)) void fn_009af214(X86 *RECOMP_CTX c) {
    {   /* 009af214 PUSH 0x9e5820 */
        uint32_t v_ = 0x9e5820u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009af219 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9af21eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9af219u; recomp_jump(c, 0x9af21eu); return;
}
__attribute__((noinline)) void fn_009af21e(X86 *RECOMP_CTX c) {
    {   /* 009af21e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009af21f RET */
}
__attribute__((noinline)) void fn_009af220(X86 *RECOMP_CTX c) {
    {   /* 009af220 PUSH 0xa1b588 */
        uint32_t v_ = 0xa1b588u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009af225 PUSH 0xa1b568 */
        uint32_t v_ = 0xa1b568u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadeb50u;  /* 009af22a MOV ECX,0xadeb50 */
    {   /* 009af22f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9af234u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9af22fu; recomp_jump(c, 0x9af234u); return;
}
__attribute__((noinline)) void fn_009af234(X86 *RECOMP_CTX c) {
    {   /* 009af234 PUSH 0x9e5830 */
        uint32_t v_ = 0x9e5830u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009af239 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9af23eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9af239u; recomp_jump(c, 0x9af23eu); return;
}
__attribute__((noinline)) void fn_009af23e(X86 *RECOMP_CTX c) {
    {   /* 009af23e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009af23f RET */
}
__attribute__((noinline)) void fn_009af240(X86 *RECOMP_CTX c) {
    {   /* 009af240 PUSH 0xa1b5c8 */
        uint32_t v_ = 0xa1b5c8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009af245 PUSH 0xa1b5b0 */
        uint32_t v_ = 0xa1b5b0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade7b8u;  /* 009af24a MOV ECX,0xade7b8 */
    {   /* 009af24f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9af254u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9af24fu; recomp_jump(c, 0x9af254u); return;
}
__attribute__((noinline)) void fn_009af254(X86 *RECOMP_CTX c) {
    {   /* 009af254 PUSH 0x9e5840 */
        uint32_t v_ = 0x9e5840u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009af259 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9af25eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9af259u; recomp_jump(c, 0x9af25eu); return;
}
__attribute__((noinline)) void fn_009af25e(X86 *RECOMP_CTX c) {
    {   /* 009af25e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009af25f RET */
}
__attribute__((noinline)) void fn_009af260(X86 *RECOMP_CTX c) {
    {   /* 009af260 PUSH 0xa1b600 */
        uint32_t v_ = 0xa1b600u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009af265 PUSH 0xa1b5e4 */
        uint32_t v_ = 0xa1b5e4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade7f0u;  /* 009af26a MOV ECX,0xade7f0 */
    {   /* 009af26f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9af274u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9af26fu; recomp_jump(c, 0x9af274u); return;
}
__attribute__((noinline)) void fn_009af274(X86 *RECOMP_CTX c) {
    {   /* 009af274 PUSH 0x9e5850 */
        uint32_t v_ = 0x9e5850u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009af279 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9af27eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9af279u; recomp_jump(c, 0x9af27eu); return;
}
__attribute__((noinline)) void fn_009af27e(X86 *RECOMP_CTX c) {
    {   /* 009af27e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009af27f RET */
}
__attribute__((noinline)) void fn_009af280(X86 *RECOMP_CTX c) {
    {   /* 009af280 PUSH 0xa1b650 */
        uint32_t v_ = 0xa1b650u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009af285 PUSH 0xa1b630 */
        uint32_t v_ = 0xa1b630u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadf520u;  /* 009af28a MOV ECX,0xadf520 */
    {   /* 009af28f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9af294u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9af28fu; recomp_jump(c, 0x9af294u); return;
}
__attribute__((noinline)) void fn_009af294(X86 *RECOMP_CTX c) {
    {   /* 009af294 PUSH 0x9e5860 */
        uint32_t v_ = 0x9e5860u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009af299 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9af29eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9af299u; recomp_jump(c, 0x9af29eu); return;
}
__attribute__((noinline)) void fn_009af29e(X86 *RECOMP_CTX c) {
    {   /* 009af29e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009af29f RET */
}
__attribute__((noinline)) void fn_009af2a0(X86 *RECOMP_CTX c) {
    {   /* 009af2a0 PUSH 0xa1b678 */
        uint32_t v_ = 0xa1b678u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009af2a5 PUSH 0xa1b66c */
        uint32_t v_ = 0xa1b66cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadee70u;  /* 009af2aa MOV ECX,0xadee70 */
    {   /* 009af2af CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9af2b4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9af2afu; recomp_jump(c, 0x9af2b4u); return;
}
__attribute__((noinline)) void fn_009af2b4(X86 *RECOMP_CTX c) {
    {   /* 009af2b4 PUSH 0x9e5870 */
        uint32_t v_ = 0x9e5870u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009af2b9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9af2beu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9af2b9u; recomp_jump(c, 0x9af2beu); return;
}
__attribute__((noinline)) void fn_009af2be(X86 *RECOMP_CTX c) {
    {   /* 009af2be POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009af2bf RET */
}
__attribute__((noinline)) void fn_009af2c0(X86 *RECOMP_CTX c) {
    {   /* 009af2c0 PUSH 0xa1b6b8 */
        uint32_t v_ = 0xa1b6b8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009af2c5 PUSH 0xa1b6a8 */
        uint32_t v_ = 0xa1b6a8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadedc8u;  /* 009af2ca MOV ECX,0xadedc8 */
    {   /* 009af2cf CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9af2d4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9af2cfu; recomp_jump(c, 0x9af2d4u); return;
}
__attribute__((noinline)) void fn_009af2d4(X86 *RECOMP_CTX c) {
    {   /* 009af2d4 PUSH 0x9e5880 */
        uint32_t v_ = 0x9e5880u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009af2d9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9af2deu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9af2d9u; recomp_jump(c, 0x9af2deu); return;
}
__attribute__((noinline)) void fn_009af2de(X86 *RECOMP_CTX c) {
    {   /* 009af2de POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009af2df RET */
}
__attribute__((noinline)) void fn_009af2e0(X86 *RECOMP_CTX c) {
    {   /* 009af2e0 PUSH 0xa1b6fc */
        uint32_t v_ = 0xa1b6fcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009af2e5 PUSH 0xa1b6ec */
        uint32_t v_ = 0xa1b6ecu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadec78u;  /* 009af2ea MOV ECX,0xadec78 */
    {   /* 009af2ef CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9af2f4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9af2efu; recomp_jump(c, 0x9af2f4u); return;
}
__attribute__((noinline)) void fn_009af2f4(X86 *RECOMP_CTX c) {
    {   /* 009af2f4 PUSH 0x9e5890 */
        uint32_t v_ = 0x9e5890u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009af2f9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9af2feu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9af2f9u; recomp_jump(c, 0x9af2feu); return;
}
__attribute__((noinline)) void fn_009af2fe(X86 *RECOMP_CTX c) {
    {   /* 009af2fe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009af2ff RET */
}
__attribute__((noinline)) void fn_009af300(X86 *RECOMP_CTX c) {
    {   /* 009af300 PUSH 0xa1b730 */
        uint32_t v_ = 0xa1b730u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009af305 PUSH 0xa1b71c */
        uint32_t v_ = 0xa1b71cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadef78u;  /* 009af30a MOV ECX,0xadef78 */
    {   /* 009af30f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9af314u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9af30fu; recomp_jump(c, 0x9af314u); return;
}
__attribute__((noinline)) void fn_009af314(X86 *RECOMP_CTX c) {
    {   /* 009af314 PUSH 0x9e58a0 */
        uint32_t v_ = 0x9e58a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009af319 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9af31eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9af319u; recomp_jump(c, 0x9af31eu); return;
}
__attribute__((noinline)) void fn_009af31e(X86 *RECOMP_CTX c) {
    {   /* 009af31e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009af31f RET */
}
__attribute__((noinline)) void fn_009af320(X86 *RECOMP_CTX c) {
    {   /* 009af320 PUSH 0xa1b770 */
        uint32_t v_ = 0xa1b770u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009af325 PUSH 0xa1b760 */
        uint32_t v_ = 0xa1b760u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadf6d8u;  /* 009af32a MOV ECX,0xadf6d8 */
    {   /* 009af32f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9af334u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9af32fu; recomp_jump(c, 0x9af334u); return;
}
__attribute__((noinline)) void fn_009af334(X86 *RECOMP_CTX c) {
    {   /* 009af334 PUSH 0x9e58b0 */
        uint32_t v_ = 0x9e58b0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009af339 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9af33eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9af339u; recomp_jump(c, 0x9af33eu); return;
}
__attribute__((noinline)) void fn_009af33e(X86 *RECOMP_CTX c) {
    {   /* 009af33e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009af33f RET */
}
__attribute__((noinline)) void fn_009af340(X86 *RECOMP_CTX c) {
    {   /* 009af340 PUSH 0xa1b78c */
        uint32_t v_ = 0xa1b78cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009af345 PUSH 0xa1b780 */
        uint32_t v_ = 0xa1b780u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadf030u;  /* 009af34a MOV ECX,0xadf030 */
    {   /* 009af34f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9af354u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9af34fu; recomp_jump(c, 0x9af354u); return;
}
__attribute__((noinline)) void fn_009af354(X86 *RECOMP_CTX c) {
    {   /* 009af354 PUSH 0x9e58c0 */
        uint32_t v_ = 0x9e58c0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009af359 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9af35eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9af359u; recomp_jump(c, 0x9af35eu); return;
}
__attribute__((noinline)) void fn_009af35e(X86 *RECOMP_CTX c) {
    {   /* 009af35e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009af35f RET */
}
__attribute__((noinline)) void fn_009af360(X86 *RECOMP_CTX c) {
    {   /* 009af360 PUSH 0xa1b7b0 */
        uint32_t v_ = 0xa1b7b0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009af365 PUSH 0xa1b798 */
        uint32_t v_ = 0xa1b798u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadf818u;  /* 009af36a MOV ECX,0xadf818 */
    {   /* 009af36f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9af374u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9af36fu; recomp_jump(c, 0x9af374u); return;
}
__attribute__((noinline)) void fn_009af374(X86 *RECOMP_CTX c) {
    {   /* 009af374 PUSH 0x9e58d0 */
        uint32_t v_ = 0x9e58d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009af379 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9af37eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9af379u; recomp_jump(c, 0x9af37eu); return;
}
__attribute__((noinline)) void fn_009af37e(X86 *RECOMP_CTX c) {
    {   /* 009af37e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009af37f RET */
}
__attribute__((noinline)) void fn_009af380(X86 *RECOMP_CTX c) {
    {   /* 009af380 PUSH 0xa1b7d0 */
        uint32_t v_ = 0xa1b7d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009af385 PUSH 0xa1b7c0 */
        uint32_t v_ = 0xa1b7c0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade850u;  /* 009af38a MOV ECX,0xade850 */
    {   /* 009af38f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9af394u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9af38fu; recomp_jump(c, 0x9af394u); return;
}
__attribute__((noinline)) void fn_009af394(X86 *RECOMP_CTX c) {
    {   /* 009af394 PUSH 0x9e58e0 */
        uint32_t v_ = 0x9e58e0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009af399 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9af39eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9af399u; recomp_jump(c, 0x9af39eu); return;
}
__attribute__((noinline)) void fn_009af39e(X86 *RECOMP_CTX c) {
    {   /* 009af39e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009af39f RET */
}
__attribute__((noinline)) void fn_009af3a0(X86 *RECOMP_CTX c) {
    {   /* 009af3a0 PUSH 0xa1b7f0 */
        uint32_t v_ = 0xa1b7f0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009af3a5 PUSH 0xa1b7e0 */
        uint32_t v_ = 0xa1b7e0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadf2f8u;  /* 009af3aa MOV ECX,0xadf2f8 */
    {   /* 009af3af CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9af3b4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9af3afu; recomp_jump(c, 0x9af3b4u); return;
}
__attribute__((noinline)) void fn_009af3b4(X86 *RECOMP_CTX c) {
    {   /* 009af3b4 PUSH 0x9e58f0 */
        uint32_t v_ = 0x9e58f0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009af3b9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9af3beu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9af3b9u; recomp_jump(c, 0x9af3beu); return;
}
__attribute__((noinline)) void fn_009af3be(X86 *RECOMP_CTX c) {
    {   /* 009af3be POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009af3bf RET */
}
__attribute__((noinline)) void fn_009af3c0(X86 *RECOMP_CTX c) {
    {   /* 009af3c0 PUSH 0xa00a54 */
        uint32_t v_ = 0xa00a54u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009af3c5 PUSH 0xa1b800 */
        uint32_t v_ = 0xa1b800u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadec80u;  /* 009af3ca MOV ECX,0xadec80 */
    {   /* 009af3cf CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9af3d4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9af3cfu; recomp_jump(c, 0x9af3d4u); return;
}
__attribute__((noinline)) void fn_009af3d4(X86 *RECOMP_CTX c) {
    {   /* 009af3d4 PUSH 0x9e5900 */
        uint32_t v_ = 0x9e5900u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009af3d9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9af3deu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9af3d9u; recomp_jump(c, 0x9af3deu); return;
}
__attribute__((noinline)) void fn_009af3de(X86 *RECOMP_CTX c) {
    {   /* 009af3de POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009af3df RET */
}
__attribute__((noinline)) void fn_009af3e0(X86 *RECOMP_CTX c) {
    {   /* 009af3e0 PUSH 0xa1b820 */
        uint32_t v_ = 0xa1b820u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009af3e5 PUSH 0xa1b810 */
        uint32_t v_ = 0xa1b810u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadf110u;  /* 009af3ea MOV ECX,0xadf110 */
    {   /* 009af3ef CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9af3f4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9af3efu; recomp_jump(c, 0x9af3f4u); return;
}
__attribute__((noinline)) void fn_009af3f4(X86 *RECOMP_CTX c) {
    {   /* 009af3f4 PUSH 0x9e5910 */
        uint32_t v_ = 0x9e5910u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009af3f9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9af3feu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9af3f9u; recomp_jump(c, 0x9af3feu); return;
}
__attribute__((noinline)) void fn_009af3fe(X86 *RECOMP_CTX c) {
    {   /* 009af3fe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009af3ff RET */
}
__attribute__((noinline)) void fn_009af400(X86 *RECOMP_CTX c) {
    {   /* 009af400 PUSH 0xa1b840 */
        uint32_t v_ = 0xa1b840u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009af405 PUSH 0xa1b830 */
        uint32_t v_ = 0xa1b830u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadf108u;  /* 009af40a MOV ECX,0xadf108 */
    {   /* 009af40f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9af414u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9af40fu; recomp_jump(c, 0x9af414u); return;
}
__attribute__((noinline)) void fn_009af414(X86 *RECOMP_CTX c) {
    {   /* 009af414 PUSH 0x9e5920 */
        uint32_t v_ = 0x9e5920u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009af419 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9af41eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9af419u; recomp_jump(c, 0x9af41eu); return;
}
__attribute__((noinline)) void fn_009af41e(X86 *RECOMP_CTX c) {
    {   /* 009af41e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009af41f RET */
}
__attribute__((noinline)) void fn_009af420(X86 *RECOMP_CTX c) {
    {   /* 009af420 PUSH 0xa1b85c */
        uint32_t v_ = 0xa1b85cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009af425 PUSH 0xa1b84c */
        uint32_t v_ = 0xa1b84cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadf118u;  /* 009af42a MOV ECX,0xadf118 */
    {   /* 009af42f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9af434u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9af42fu; recomp_jump(c, 0x9af434u); return;
}
__attribute__((noinline)) void fn_009af434(X86 *RECOMP_CTX c) {
    {   /* 009af434 PUSH 0x9e5930 */
        uint32_t v_ = 0x9e5930u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009af439 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9af43eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9af439u; recomp_jump(c, 0x9af43eu); return;
}
__attribute__((noinline)) void fn_009af43e(X86 *RECOMP_CTX c) {
    {   /* 009af43e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009af43f RET */
}
__attribute__((noinline)) void fn_009af440(X86 *RECOMP_CTX c) {
    {   /* 009af440 PUSH 0xa1b878 */
        uint32_t v_ = 0xa1b878u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009af445 PUSH 0xa1b868 */
        uint32_t v_ = 0xa1b868u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadec50u;  /* 009af44a MOV ECX,0xadec50 */
    {   /* 009af44f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9af454u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9af44fu; recomp_jump(c, 0x9af454u); return;
}
__attribute__((noinline)) void fn_009af454(X86 *RECOMP_CTX c) {
    {   /* 009af454 PUSH 0x9e5940 */
        uint32_t v_ = 0x9e5940u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009af459 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9af45eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9af459u; recomp_jump(c, 0x9af45eu); return;
}
__attribute__((noinline)) void fn_009af45e(X86 *RECOMP_CTX c) {
    {   /* 009af45e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009af45f RET */
}
__attribute__((noinline)) void fn_009af460(X86 *RECOMP_CTX c) {
    {   /* 009af460 PUSH 0xa1b89c */
        uint32_t v_ = 0xa1b89cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009af465 PUSH 0xa1b884 */
        uint32_t v_ = 0xa1b884u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadedb8u;  /* 009af46a MOV ECX,0xadedb8 */
    {   /* 009af46f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9af474u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9af46fu; recomp_jump(c, 0x9af474u); return;
}
__attribute__((noinline)) void fn_009af474(X86 *RECOMP_CTX c) {
    {   /* 009af474 PUSH 0x9e5950 */
        uint32_t v_ = 0x9e5950u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009af479 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9af47eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9af479u; recomp_jump(c, 0x9af47eu); return;
}
__attribute__((noinline)) void fn_009af47e(X86 *RECOMP_CTX c) {
    {   /* 009af47e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009af47f RET */
}
__attribute__((noinline)) void fn_009af480(X86 *RECOMP_CTX c) {
    {   /* 009af480 PUSH 0xa1b8b8 */
        uint32_t v_ = 0xa1b8b8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009af485 PUSH 0xa1b8ac */
        uint32_t v_ = 0xa1b8acu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadf5c0u;  /* 009af48a MOV ECX,0xadf5c0 */
    {   /* 009af48f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9af494u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9af48fu; recomp_jump(c, 0x9af494u); return;
}
__attribute__((noinline)) void fn_009af494(X86 *RECOMP_CTX c) {
    {   /* 009af494 PUSH 0x9e5960 */
        uint32_t v_ = 0x9e5960u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009af499 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9af49eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9af499u; recomp_jump(c, 0x9af49eu); return;
}
__attribute__((noinline)) void fn_009af49e(X86 *RECOMP_CTX c) {
    {   /* 009af49e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009af49f RET */
}
__attribute__((noinline)) void fn_009af4a0(X86 *RECOMP_CTX c) {
    {   /* 009af4a0 PUSH 0xa1b8cc */
        uint32_t v_ = 0xa1b8ccu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009af4a5 PUSH 0xa1b8c0 */
        uint32_t v_ = 0xa1b8c0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadf048u;  /* 009af4aa MOV ECX,0xadf048 */
    {   /* 009af4af CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9af4b4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9af4afu; recomp_jump(c, 0x9af4b4u); return;
}
__attribute__((noinline)) void fn_009af4b4(X86 *RECOMP_CTX c) {
    {   /* 009af4b4 PUSH 0x9e5970 */
        uint32_t v_ = 0x9e5970u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009af4b9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9af4beu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9af4b9u; recomp_jump(c, 0x9af4beu); return;
}
__attribute__((noinline)) void fn_009af4be(X86 *RECOMP_CTX c) {
    {   /* 009af4be POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009af4bf RET */
}
__attribute__((noinline)) void fn_009af4c0(X86 *RECOMP_CTX c) {
    {   /* 009af4c0 PUSH 0x9f06bc */
        uint32_t v_ = 0x9f06bcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009af4c5 PUSH 0xa1b8d4 */
        uint32_t v_ = 0xa1b8d4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadf038u;  /* 009af4ca MOV ECX,0xadf038 */
    {   /* 009af4cf CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9af4d4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9af4cfu; recomp_jump(c, 0x9af4d4u); return;
}
__attribute__((noinline)) void fn_009af4d4(X86 *RECOMP_CTX c) {
    {   /* 009af4d4 PUSH 0x9e5980 */
        uint32_t v_ = 0x9e5980u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009af4d9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9af4deu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9af4d9u; recomp_jump(c, 0x9af4deu); return;
}
__attribute__((noinline)) void fn_009af4de(X86 *RECOMP_CTX c) {
    {   /* 009af4de POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009af4df RET */
}
__attribute__((noinline)) void fn_009af4e0(X86 *RECOMP_CTX c) {
    {   /* 009af4e0 PUSH 0x9f06f4 */
        uint32_t v_ = 0x9f06f4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009af4e5 PUSH 0xa1b8e0 */
        uint32_t v_ = 0xa1b8e0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadf220u;  /* 009af4ea MOV ECX,0xadf220 */
    {   /* 009af4ef CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9af4f4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9af4efu; recomp_jump(c, 0x9af4f4u); return;
}
__attribute__((noinline)) void fn_009af4f4(X86 *RECOMP_CTX c) {
    {   /* 009af4f4 PUSH 0x9e5990 */
        uint32_t v_ = 0x9e5990u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009af4f9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9af4feu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9af4f9u; recomp_jump(c, 0x9af4feu); return;
}
__attribute__((noinline)) void fn_009af4fe(X86 *RECOMP_CTX c) {
    {   /* 009af4fe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009af4ff RET */
}
__attribute__((noinline)) void fn_009af500(X86 *RECOMP_CTX c) {
    {   /* 009af500 PUSH 0x9ee7e0 */
        uint32_t v_ = 0x9ee7e0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009af505 PUSH 0xa1b8f0 */
        uint32_t v_ = 0xa1b8f0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadf830u;  /* 009af50a MOV ECX,0xadf830 */
    {   /* 009af50f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9af514u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9af50fu; recomp_jump(c, 0x9af514u); return;
}
__attribute__((noinline)) void fn_009af514(X86 *RECOMP_CTX c) {
    {   /* 009af514 PUSH 0x9e59a0 */
        uint32_t v_ = 0x9e59a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009af519 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9af51eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9af519u; recomp_jump(c, 0x9af51eu); return;
}
__attribute__((noinline)) void fn_009af51e(X86 *RECOMP_CTX c) {
    {   /* 009af51e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009af51f RET */
}
__attribute__((noinline)) void fn_009af520(X86 *RECOMP_CTX c) {
    {   /* 009af520 PUSH 0xa1b910 */
        uint32_t v_ = 0xa1b910u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009af525 PUSH 0xa1b8fc */
        uint32_t v_ = 0xa1b8fcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadead8u;  /* 009af52a MOV ECX,0xadead8 */
    {   /* 009af52f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9af534u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9af52fu; recomp_jump(c, 0x9af534u); return;
}
__attribute__((noinline)) void fn_009af534(X86 *RECOMP_CTX c) {
    {   /* 009af534 PUSH 0x9e59b0 */
        uint32_t v_ = 0x9e59b0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009af539 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9af53eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9af539u; recomp_jump(c, 0x9af53eu); return;
}
__attribute__((noinline)) void fn_009af53e(X86 *RECOMP_CTX c) {
    {   /* 009af53e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009af53f RET */
}
__attribute__((noinline)) void fn_009af540(X86 *RECOMP_CTX c) {
    {   /* 009af540 PUSH 0xa1b934 */
        uint32_t v_ = 0xa1b934u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009af545 PUSH 0xa1b91c */
        uint32_t v_ = 0xa1b91cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadf5a8u;  /* 009af54a MOV ECX,0xadf5a8 */
    {   /* 009af54f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9af554u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9af54fu; recomp_jump(c, 0x9af554u); return;
}
__attribute__((noinline)) void fn_009af554(X86 *RECOMP_CTX c) {
    {   /* 009af554 PUSH 0x9e59c0 */
        uint32_t v_ = 0x9e59c0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009af559 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9af55eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9af559u; recomp_jump(c, 0x9af55eu); return;
}
__attribute__((noinline)) void fn_009af55e(X86 *RECOMP_CTX c) {
    {   /* 009af55e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009af55f RET */
}
__attribute__((noinline)) void fn_009af560(X86 *RECOMP_CTX c) {
    {   /* 009af560 PUSH 0xa1b954 */
        uint32_t v_ = 0xa1b954u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009af565 PUSH 0xa1b940 */
        uint32_t v_ = 0xa1b940u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadf810u;  /* 009af56a MOV ECX,0xadf810 */
    {   /* 009af56f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9af574u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9af56fu; recomp_jump(c, 0x9af574u); return;
}
__attribute__((noinline)) void fn_009af574(X86 *RECOMP_CTX c) {
    {   /* 009af574 PUSH 0x9e59d0 */
        uint32_t v_ = 0x9e59d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009af579 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9af57eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9af579u; recomp_jump(c, 0x9af57eu); return;
}
__attribute__((noinline)) void fn_009af57e(X86 *RECOMP_CTX c) {
    {   /* 009af57e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009af57f RET */
}
__attribute__((noinline)) void fn_009af580(X86 *RECOMP_CTX c) {
    {   /* 009af580 PUSH 0xa1b9a0 */
        uint32_t v_ = 0xa1b9a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009af585 PUSH 0xa1b990 */
        uint32_t v_ = 0xa1b990u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadf180u;  /* 009af58a MOV ECX,0xadf180 */
    {   /* 009af58f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9af594u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9af58fu; recomp_jump(c, 0x9af594u); return;
}
__attribute__((noinline)) void fn_009af594(X86 *RECOMP_CTX c) {
    {   /* 009af594 PUSH 0x9e59e0 */
        uint32_t v_ = 0x9e59e0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009af599 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9af59eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9af599u; recomp_jump(c, 0x9af59eu); return;
}
__attribute__((noinline)) void fn_009af59e(X86 *RECOMP_CTX c) {
    {   /* 009af59e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009af59f RET */
}
__attribute__((noinline)) void fn_009af5a0(X86 *RECOMP_CTX c) {
    {   /* 009af5a0 PUSH 0xa1b9d8 */
        uint32_t v_ = 0xa1b9d8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009af5a5 PUSH 0xa1b9c8 */
        uint32_t v_ = 0xa1b9c8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadee38u;  /* 009af5aa MOV ECX,0xadee38 */
    {   /* 009af5af CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9af5b4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9af5afu; recomp_jump(c, 0x9af5b4u); return;
}
__attribute__((noinline)) void fn_009af5b4(X86 *RECOMP_CTX c) {
    {   /* 009af5b4 PUSH 0x9e59f0 */
        uint32_t v_ = 0x9e59f0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009af5b9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9af5beu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9af5b9u; recomp_jump(c, 0x9af5beu); return;
}
__attribute__((noinline)) void fn_009af5be(X86 *RECOMP_CTX c) {
    {   /* 009af5be POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009af5bf RET */
}
__attribute__((noinline)) void fn_009af5c0(X86 *RECOMP_CTX c) {
    {   /* 009af5c0 PUSH 0xa1ba2c */
        uint32_t v_ = 0xa1ba2cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009af5c5 PUSH 0xa1ba18 */
        uint32_t v_ = 0xa1ba18u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadf678u;  /* 009af5ca MOV ECX,0xadf678 */
    {   /* 009af5cf CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9af5d4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9af5cfu; recomp_jump(c, 0x9af5d4u); return;
}
__attribute__((noinline)) void fn_009af5d4(X86 *RECOMP_CTX c) {
    {   /* 009af5d4 PUSH 0x9e5a00 */
        uint32_t v_ = 0x9e5a00u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009af5d9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9af5deu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9af5d9u; recomp_jump(c, 0x9af5deu); return;
}
__attribute__((noinline)) void fn_009af5de(X86 *RECOMP_CTX c) {
    {   /* 009af5de POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009af5df RET */
}
__attribute__((noinline)) void fn_009af5e0(X86 *RECOMP_CTX c) {
    {   /* 009af5e0 PUSH 0xa1ba74 */
        uint32_t v_ = 0xa1ba74u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009af5e5 PUSH 0xa1ba60 */
        uint32_t v_ = 0xa1ba60u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadede8u;  /* 009af5ea MOV ECX,0xadede8 */
    {   /* 009af5ef CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9af5f4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9af5efu; recomp_jump(c, 0x9af5f4u); return;
}
__attribute__((noinline)) void fn_009af5f4(X86 *RECOMP_CTX c) {
    {   /* 009af5f4 PUSH 0x9e5a10 */
        uint32_t v_ = 0x9e5a10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009af5f9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9af5feu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9af5f9u; recomp_jump(c, 0x9af5feu); return;
}
__attribute__((noinline)) void fn_009af5fe(X86 *RECOMP_CTX c) {
    {   /* 009af5fe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009af5ff RET */
}
__attribute__((noinline)) void fn_009af600(X86 *RECOMP_CTX c) {
    {   /* 009af600 PUSH 0xa1baac */
        uint32_t v_ = 0xa1baacu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009af605 PUSH 0xa1baa4 */
        uint32_t v_ = 0xa1baa4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadf050u;  /* 009af60a MOV ECX,0xadf050 */
    {   /* 009af60f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9af614u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9af60fu; recomp_jump(c, 0x9af614u); return;
}
__attribute__((noinline)) void fn_009af614(X86 *RECOMP_CTX c) {
    {   /* 009af614 PUSH 0x9e5a20 */
        uint32_t v_ = 0x9e5a20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009af619 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9af61eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9af619u; recomp_jump(c, 0x9af61eu); return;
}
__attribute__((noinline)) void fn_009af61e(X86 *RECOMP_CTX c) {
    {   /* 009af61e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009af61f RET */
}
__attribute__((noinline)) void fn_009af620(X86 *RECOMP_CTX c) {
    {   /* 009af620 PUSH 0xa1bae0 */
        uint32_t v_ = 0xa1bae0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009af625 PUSH 0xa1bad8 */
        uint32_t v_ = 0xa1bad8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadf0f0u;  /* 009af62a MOV ECX,0xadf0f0 */
    {   /* 009af62f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9af634u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9af62fu; recomp_jump(c, 0x9af634u); return;
}
__attribute__((noinline)) void fn_009af634(X86 *RECOMP_CTX c) {
    {   /* 009af634 PUSH 0x9e5a30 */
        uint32_t v_ = 0x9e5a30u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009af639 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9af63eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9af639u; recomp_jump(c, 0x9af63eu); return;
}
__attribute__((noinline)) void fn_009af63e(X86 *RECOMP_CTX c) {
    {   /* 009af63e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009af63f RET */
}
__attribute__((noinline)) void fn_009af640(X86 *RECOMP_CTX c) {
    {   /* 009af640 PUSH 0xa1bb38 */
        uint32_t v_ = 0xa1bb38u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009af645 PUSH 0xa1bb30 */
        uint32_t v_ = 0xa1bb30u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade960u;  /* 009af64a MOV ECX,0xade960 */
    {   /* 009af64f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9af654u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9af64fu; recomp_jump(c, 0x9af654u); return;
}
__attribute__((noinline)) void fn_009af654(X86 *RECOMP_CTX c) {
    {   /* 009af654 PUSH 0x9e5a40 */
        uint32_t v_ = 0x9e5a40u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009af659 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9af65eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9af659u; recomp_jump(c, 0x9af65eu); return;
}
__attribute__((noinline)) void fn_009af65e(X86 *RECOMP_CTX c) {
    {   /* 009af65e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009af65f RET */
}
__attribute__((noinline)) void fn_009af660(X86 *RECOMP_CTX c) {
    {   /* 009af660 PUSH 0xa1bb90 */
        uint32_t v_ = 0xa1bb90u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009af665 PUSH 0xa1bb80 */
        uint32_t v_ = 0xa1bb80u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade8e0u;  /* 009af66a MOV ECX,0xade8e0 */
    {   /* 009af66f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9af674u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9af66fu; recomp_jump(c, 0x9af674u); return;
}
__attribute__((noinline)) void fn_009af674(X86 *RECOMP_CTX c) {
    {   /* 009af674 PUSH 0x9e5a50 */
        uint32_t v_ = 0x9e5a50u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009af679 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9af67eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9af679u; recomp_jump(c, 0x9af67eu); return;
}
__attribute__((noinline)) void fn_009af67e(X86 *RECOMP_CTX c) {
    {   /* 009af67e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009af67f RET */
}
__attribute__((noinline)) void fn_009af680(X86 *RECOMP_CTX c) {
    {   /* 009af680 PUSH 0xa1bbdc */
        uint32_t v_ = 0xa1bbdcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009af685 PUSH 0xa1bbd4 */
        uint32_t v_ = 0xa1bbd4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadf668u;  /* 009af68a MOV ECX,0xadf668 */
    {   /* 009af68f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9af694u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9af68fu; recomp_jump(c, 0x9af694u); return;
}
__attribute__((noinline)) void fn_009af694(X86 *RECOMP_CTX c) {
    {   /* 009af694 PUSH 0x9e5a60 */
        uint32_t v_ = 0x9e5a60u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009af699 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9af69eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9af699u; recomp_jump(c, 0x9af69eu); return;
}
__attribute__((noinline)) void fn_009af69e(X86 *RECOMP_CTX c) {
    {   /* 009af69e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009af69f RET */
}
__attribute__((noinline)) void fn_009af6a0(X86 *RECOMP_CTX c) {
    {   /* 009af6a0 PUSH 0xa1bc20 */
        uint32_t v_ = 0xa1bc20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009af6a5 PUSH 0xa1bc14 */
        uint32_t v_ = 0xa1bc14u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade7a8u;  /* 009af6aa MOV ECX,0xade7a8 */
    {   /* 009af6af CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9af6b4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9af6afu; recomp_jump(c, 0x9af6b4u); return;
}
__attribute__((noinline)) void fn_009af6b4(X86 *RECOMP_CTX c) {
    {   /* 009af6b4 PUSH 0x9e5a70 */
        uint32_t v_ = 0x9e5a70u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009af6b9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9af6beu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9af6b9u; recomp_jump(c, 0x9af6beu); return;
}
__attribute__((noinline)) void fn_009af6be(X86 *RECOMP_CTX c) {
    {   /* 009af6be POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009af6bf RET */
}
__attribute__((noinline)) void fn_009af6c0(X86 *RECOMP_CTX c) {
    {   /* 009af6c0 PUSH 0xa1bc64 */
        uint32_t v_ = 0xa1bc64u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009af6c5 PUSH 0xa1bc50 */
        uint32_t v_ = 0xa1bc50u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadf8d8u;  /* 009af6ca MOV ECX,0xadf8d8 */
    {   /* 009af6cf CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9af6d4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9af6cfu; recomp_jump(c, 0x9af6d4u); return;
}
__attribute__((noinline)) void fn_009af6d4(X86 *RECOMP_CTX c) {
    {   /* 009af6d4 PUSH 0x9e5a80 */
        uint32_t v_ = 0x9e5a80u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009af6d9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9af6deu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9af6d9u; recomp_jump(c, 0x9af6deu); return;
}
__attribute__((noinline)) void fn_009af6de(X86 *RECOMP_CTX c) {
    {   /* 009af6de POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009af6df RET */
}
__attribute__((noinline)) void fn_009af6e0(X86 *RECOMP_CTX c) {
    {   /* 009af6e0 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009af6e2 PUSH 0x97e477 */
        uint32_t v_ = 0x97e477u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 009af6e7 MOV EAX,dword ptr FS:[0x0] */
    {   /* 009af6ed PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 009af6ee MOV dword ptr FS:[0x0],ESP */
    {   /* 009af6f5 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009af6f6 PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009af6f8 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9af6fdu);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x9af6f8u; recomp_jump(c, 0x9af6fdu); return;
}
__attribute__((noinline)) void fn_009af6fd(X86 *RECOMP_CTX c) {
    {   /* 009af6fd ADD ESP,0x4 */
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
    wr32(c->r[4], (uint32_t)(c->r[0]));  /* 009af700 MOV dword ptr [ESP],EAX */
    {   /* 009af703 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0xcu), (uint32_t)(0x0u));  /* 009af705 MOV dword ptr [ESP + 0xc],0x0 */
    if (c->eflags_zf) { c->eip = 0x9af70du; recomp_jump(c, 0x9af722u); return; }  /* 009af70d JE 0x9af722 */
    c->eip = 0x9af70du; recomp_jump(c, 0x9af70fu); return;
}
__attribute__((noinline)) void fn_009af70f(X86 *RECOMP_CTX c) {
    {   /* 009af70f PUSH 0x41700000 */
        uint32_t v_ = 0x41700000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009af714 PUSH 0xa1bcf4 */
        uint32_t v_ = 0xa1bcf4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 009af719 MOV ECX,EAX */
    {   /* 009af71b CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9af720u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9af71bu; recomp_jump(c, 0x9af720u); return;
}
__attribute__((noinline)) void fn_009af720(X86 *RECOMP_CTX c) {
    c->eip = 0x9af720u; recomp_jump(c, 0x9af724u); return;  /* 009af720 JMP 0x9af724 */
}
__attribute__((noinline)) void fn_009af722(X86 *RECOMP_CTX c) {
    {   /* 009af722 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x9af722u; recomp_jump(c, 0x9af724u); return;
}
__attribute__((noinline)) void fn_009af724(X86 *RECOMP_CTX c) {
    {   /* 009af724 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009af725 OR ESI,0xffffffff */
        uint32_t r_ = (c->r[6] | 0xffffffffu) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 009af728 PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[6]));  /* 009af72a MOV dword ptr [ESP + 0x14],ESI */
    wr32(0xadfb94u, (uint32_t)(c->r[0]));  /* 009af72e MOV dword ptr [0xadfb94],EAX */
    {   /* 009af733 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9af738u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x9af733u; recomp_jump(c, 0x9af738u); return;
}
__attribute__((noinline)) void fn_009af738(X86 *RECOMP_CTX c) {
    {   /* 009af738 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x4u), (uint32_t)(c->r[0]));  /* 009af73b MOV dword ptr [ESP + 0x4],EAX */
    {   /* 009af73f TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(0x1u));  /* 009af741 MOV dword ptr [ESP + 0x10],0x1 */
    if (c->eflags_zf) { c->eip = 0x9af749u; recomp_jump(c, 0x9af75eu); return; }  /* 009af749 JE 0x9af75e */
    c->eip = 0x9af749u; recomp_jump(c, 0x9af74bu); return;
}
__attribute__((noinline)) void fn_009af74b(X86 *RECOMP_CTX c) {
    {   /* 009af74b PUSH 0x41c80000 */
        uint32_t v_ = 0x41c80000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009af750 PUSH 0xa1bce0 */
        uint32_t v_ = 0xa1bce0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 009af755 MOV ECX,EAX */
    {   /* 009af757 CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9af75cu);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9af757u; recomp_jump(c, 0x9af75cu); return;
}
__attribute__((noinline)) void fn_009af75c(X86 *RECOMP_CTX c) {
    c->eip = 0x9af75cu; recomp_jump(c, 0x9af760u); return;  /* 009af75c JMP 0x9af760 */
}
__attribute__((noinline)) void fn_009af75e(X86 *RECOMP_CTX c) {
    {   /* 009af75e XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x9af75eu; recomp_jump(c, 0x9af760u); return;
}
__attribute__((noinline)) void fn_009af760(X86 *RECOMP_CTX c) {
    {   /* 009af760 PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[6]));  /* 009af762 MOV dword ptr [ESP + 0x14],ESI */
    wr32(0xadfb98u, (uint32_t)(c->r[0]));  /* 009af766 MOV dword ptr [0xadfb98],EAX */
    {   /* 009af76b CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9af770u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x9af76bu; recomp_jump(c, 0x9af770u); return;
}
__attribute__((noinline)) void fn_009af770(X86 *RECOMP_CTX c) {
    {   /* 009af770 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x4u), (uint32_t)(c->r[0]));  /* 009af773 MOV dword ptr [ESP + 0x4],EAX */
    {   /* 009af777 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(0x2u));  /* 009af779 MOV dword ptr [ESP + 0x10],0x2 */
    if (c->eflags_zf) { c->eip = 0x9af781u; recomp_jump(c, 0x9af796u); return; }  /* 009af781 JE 0x9af796 */
    c->eip = 0x9af781u; recomp_jump(c, 0x9af783u); return;
}
__attribute__((noinline)) void fn_009af783(X86 *RECOMP_CTX c) {
    {   /* 009af783 PUSH 0x42200000 */
        uint32_t v_ = 0x42200000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009af788 PUSH 0xa1bccc */
        uint32_t v_ = 0xa1bcccu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 009af78d MOV ECX,EAX */
    {   /* 009af78f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9af794u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9af78fu; recomp_jump(c, 0x9af794u); return;
}
__attribute__((noinline)) void fn_009af794(X86 *RECOMP_CTX c) {
    c->eip = 0x9af794u; recomp_jump(c, 0x9af798u); return;  /* 009af794 JMP 0x9af798 */
}
__attribute__((noinline)) void fn_009af796(X86 *RECOMP_CTX c) {
    {   /* 009af796 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x9af796u; recomp_jump(c, 0x9af798u); return;
}
__attribute__((noinline)) void fn_009af798(X86 *RECOMP_CTX c) {
    {   /* 009af798 PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[6]));  /* 009af79a MOV dword ptr [ESP + 0x14],ESI */
    wr32(0xadfb9cu, (uint32_t)(c->r[0]));  /* 009af79e MOV dword ptr [0xadfb9c],EAX */
    {   /* 009af7a3 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9af7a8u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x9af7a3u; recomp_jump(c, 0x9af7a8u); return;
}
__attribute__((noinline)) void fn_009af7a8(X86 *RECOMP_CTX c) {
    {   /* 009af7a8 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x4u), (uint32_t)(c->r[0]));  /* 009af7ab MOV dword ptr [ESP + 0x4],EAX */
    {   /* 009af7af TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(0x3u));  /* 009af7b1 MOV dword ptr [ESP + 0x10],0x3 */
    if (c->eflags_zf) { c->eip = 0x9af7b9u; recomp_jump(c, 0x9af7ceu); return; }  /* 009af7b9 JE 0x9af7ce */
    c->eip = 0x9af7b9u; recomp_jump(c, 0x9af7bbu); return;
}
__attribute__((noinline)) void fn_009af7bb(X86 *RECOMP_CTX c) {
    {   /* 009af7bb PUSH 0x42700000 */
        uint32_t v_ = 0x42700000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009af7c0 PUSH 0xa1bcb4 */
        uint32_t v_ = 0xa1bcb4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 009af7c5 MOV ECX,EAX */
    {   /* 009af7c7 CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9af7ccu);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9af7c7u; recomp_jump(c, 0x9af7ccu); return;
}
__attribute__((noinline)) void fn_009af7cc(X86 *RECOMP_CTX c) {
    c->eip = 0x9af7ccu; recomp_jump(c, 0x9af7d0u); return;  /* 009af7cc JMP 0x9af7d0 */
}
__attribute__((noinline)) void fn_009af7ce(X86 *RECOMP_CTX c) {
    {   /* 009af7ce XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x9af7ceu; recomp_jump(c, 0x9af7d0u); return;
}
__attribute__((noinline)) void fn_009af7d0(X86 *RECOMP_CTX c) {
    {   /* 009af7d0 PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[6]));  /* 009af7d2 MOV dword ptr [ESP + 0x14],ESI */
    wr32(0xadfba0u, (uint32_t)(c->r[0]));  /* 009af7d6 MOV dword ptr [0xadfba0],EAX */
    {   /* 009af7db CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9af7e0u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x9af7dbu; recomp_jump(c, 0x9af7e0u); return;
}
__attribute__((noinline)) void fn_009af7e0(X86 *RECOMP_CTX c) {
    {   /* 009af7e0 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x4u), (uint32_t)(c->r[0]));  /* 009af7e3 MOV dword ptr [ESP + 0x4],EAX */
    {   /* 009af7e7 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(0x4u));  /* 009af7e9 MOV dword ptr [ESP + 0x10],0x4 */
    {   /* 009af7f1 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    if (c->eflags_zf) { c->eip = 0x9af7f2u; recomp_jump(c, 0x9af819u); return; }  /* 009af7f2 JE 0x9af819 */
    c->eip = 0x9af7f2u; recomp_jump(c, 0x9af7f4u); return;
}
__attribute__((noinline)) void fn_009af7f4(X86 *RECOMP_CTX c) {
    {   /* 009af7f4 PUSH 0x42aa0000 */
        uint32_t v_ = 0x42aa0000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009af7f9 PUSH 0xa1bca0 */
        uint32_t v_ = 0xa1bca0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 009af7fe MOV ECX,EAX */
    {   /* 009af800 CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9af805u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9af800u; recomp_jump(c, 0x9af805u); return;
}
__attribute__((noinline)) void fn_009af805(X86 *RECOMP_CTX c) {
    wr32(0xadfba4u, (uint32_t)(c->r[0]));  /* 009af805 MOV dword ptr [0xadfba4],EAX */
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 009af80a MOV ECX,dword ptr [ESP + 0x4] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 009af80e MOV dword ptr FS:[0x0],ECX */
    {   /* 009af815 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009af818 RET */
}
__attribute__((noinline)) void fn_009af819(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 009af819 MOV ECX,dword ptr [ESP + 0x4] */
    {   /* 009af81d XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(0xadfba4u, (uint32_t)(c->r[0]));  /* 009af81f MOV dword ptr [0xadfba4],EAX */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 009af824 MOV dword ptr FS:[0x0],ECX */
    {   /* 009af82b ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009af82e RET */
}
__attribute__((noinline)) void fn_009af830(X86 *RECOMP_CTX c) {
    {   /* 009af830 PUSH 0xa1bd18 */
        uint32_t v_ = 0xa1bd18u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009af835 PUSH 0xa1bd08 */
        uint32_t v_ = 0xa1bd08u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadf2c0u;  /* 009af83a MOV ECX,0xadf2c0 */
    {   /* 009af83f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9af844u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9af83fu; recomp_jump(c, 0x9af844u); return;
}
__attribute__((noinline)) void fn_009af844(X86 *RECOMP_CTX c) {
    {   /* 009af844 PUSH 0x9e5a90 */
        uint32_t v_ = 0x9e5a90u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009af849 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9af84eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9af849u; recomp_jump(c, 0x9af84eu); return;
}
__attribute__((noinline)) void fn_009af84e(X86 *RECOMP_CTX c) {
    {   /* 009af84e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009af84f RET */
}
__attribute__((noinline)) void fn_009af850(X86 *RECOMP_CTX c) {
    {   /* 009af850 PUSH 0x9f86fc */
        uint32_t v_ = 0x9f86fcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009af855 PUSH 0xa1bd24 */
        uint32_t v_ = 0xa1bd24u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadf198u;  /* 009af85a MOV ECX,0xadf198 */
    {   /* 009af85f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9af864u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9af85fu; recomp_jump(c, 0x9af864u); return;
}
__attribute__((noinline)) void fn_009af864(X86 *RECOMP_CTX c) {
    {   /* 009af864 PUSH 0x9e5aa0 */
        uint32_t v_ = 0x9e5aa0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009af869 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9af86eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9af869u; recomp_jump(c, 0x9af86eu); return;
}
__attribute__((noinline)) void fn_009af86e(X86 *RECOMP_CTX c) {
    {   /* 009af86e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009af86f RET */
}
__attribute__((noinline)) void fn_009af870(X86 *RECOMP_CTX c) {
    {   /* 009af870 PUSH 0xa1bd44 */
        uint32_t v_ = 0xa1bd44u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009af875 PUSH 0xa1bd30 */
        uint32_t v_ = 0xa1bd30u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade808u;  /* 009af87a MOV ECX,0xade808 */
    {   /* 009af87f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9af884u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9af87fu; recomp_jump(c, 0x9af884u); return;
}
__attribute__((noinline)) void fn_009af884(X86 *RECOMP_CTX c) {
    {   /* 009af884 PUSH 0x9e5ab0 */
        uint32_t v_ = 0x9e5ab0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009af889 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9af88eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9af889u; recomp_jump(c, 0x9af88eu); return;
}
__attribute__((noinline)) void fn_009af88e(X86 *RECOMP_CTX c) {
    {   /* 009af88e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009af88f RET */
}
__attribute__((noinline)) void fn_009af890(X86 *RECOMP_CTX c) {
    {   /* 009af890 PUSH 0xa1bd94 */
        uint32_t v_ = 0xa1bd94u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009af895 PUSH 0xa1bd80 */
        uint32_t v_ = 0xa1bd80u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadf478u;  /* 009af89a MOV ECX,0xadf478 */
    {   /* 009af89f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9af8a4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9af89fu; recomp_jump(c, 0x9af8a4u); return;
}
__attribute__((noinline)) void fn_009af8a4(X86 *RECOMP_CTX c) {
    {   /* 009af8a4 PUSH 0x9e5ac0 */
        uint32_t v_ = 0x9e5ac0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009af8a9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9af8aeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9af8a9u; recomp_jump(c, 0x9af8aeu); return;
}
__attribute__((noinline)) void fn_009af8ae(X86 *RECOMP_CTX c) {
    {   /* 009af8ae POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009af8af RET */
}
__attribute__((noinline)) void fn_009af8b0(X86 *RECOMP_CTX c) {
    {   /* 009af8b0 PUSH 0xa1bdd0 */
        uint32_t v_ = 0xa1bdd0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009af8b5 PUSH 0xa1bdb4 */
        uint32_t v_ = 0xa1bdb4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xaded78u;  /* 009af8ba MOV ECX,0xaded78 */
    {   /* 009af8bf CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9af8c4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9af8bfu; recomp_jump(c, 0x9af8c4u); return;
}
__attribute__((noinline)) void fn_009af8c4(X86 *RECOMP_CTX c) {
    {   /* 009af8c4 PUSH 0x9e5ad0 */
        uint32_t v_ = 0x9e5ad0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009af8c9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9af8ceu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9af8c9u; recomp_jump(c, 0x9af8ceu); return;
}
__attribute__((noinline)) void fn_009af8ce(X86 *RECOMP_CTX c) {
    {   /* 009af8ce POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009af8cf RET */
}
__attribute__((noinline)) void fn_009af8d0(X86 *RECOMP_CTX c) {
    {   /* 009af8d0 PUSH 0xa1be30 */
        uint32_t v_ = 0xa1be30u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009af8d5 PUSH 0xa1be18 */
        uint32_t v_ = 0xa1be18u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadf928u;  /* 009af8da MOV ECX,0xadf928 */
    {   /* 009af8df CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9af8e4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9af8dfu; recomp_jump(c, 0x9af8e4u); return;
}
__attribute__((noinline)) void fn_009af8e4(X86 *RECOMP_CTX c) {
    {   /* 009af8e4 PUSH 0x9e5ae0 */
        uint32_t v_ = 0x9e5ae0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009af8e9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9af8eeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9af8e9u; recomp_jump(c, 0x9af8eeu); return;
}
__attribute__((noinline)) void fn_009af8ee(X86 *RECOMP_CTX c) {
    {   /* 009af8ee POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009af8ef RET */
}
__attribute__((noinline)) void fn_009af8f0(X86 *RECOMP_CTX c) {
    {   /* 009af8f0 PUSH 0xa1be74 */
        uint32_t v_ = 0xa1be74u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009af8f5 PUSH 0xa1be64 */
        uint32_t v_ = 0xa1be64u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadf4b8u;  /* 009af8fa MOV ECX,0xadf4b8 */
    {   /* 009af8ff CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9af904u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9af8ffu; recomp_jump(c, 0x9af904u); return;
}
__attribute__((noinline)) void fn_009af904(X86 *RECOMP_CTX c) {
    {   /* 009af904 PUSH 0x9e5af0 */
        uint32_t v_ = 0x9e5af0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009af909 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9af90eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9af909u; recomp_jump(c, 0x9af90eu); return;
}
__attribute__((noinline)) void fn_009af90e(X86 *RECOMP_CTX c) {
    {   /* 009af90e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009af90f RET */
}
__attribute__((noinline)) void fn_009af910(X86 *RECOMP_CTX c) {
    {   /* 009af910 PUSH 0xa1bebc */
        uint32_t v_ = 0xa1bebcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009af915 PUSH 0xa1bea0 */
        uint32_t v_ = 0xa1bea0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadead0u;  /* 009af91a MOV ECX,0xadead0 */
    {   /* 009af91f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9af924u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9af91fu; recomp_jump(c, 0x9af924u); return;
}
__attribute__((noinline)) void fn_009af924(X86 *RECOMP_CTX c) {
    {   /* 009af924 PUSH 0x9e5b00 */
        uint32_t v_ = 0x9e5b00u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009af929 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9af92eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9af929u; recomp_jump(c, 0x9af92eu); return;
}
__attribute__((noinline)) void fn_009af92e(X86 *RECOMP_CTX c) {
    {   /* 009af92e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009af92f RET */
}
__attribute__((noinline)) void fn_009af930(X86 *RECOMP_CTX c) {
    {   /* 009af930 PUSH 0xa1bf04 */
        uint32_t v_ = 0xa1bf04u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009af935 PUSH 0xa1bee8 */
        uint32_t v_ = 0xa1bee8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadf000u;  /* 009af93a MOV ECX,0xadf000 */
    {   /* 009af93f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9af944u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9af93fu; recomp_jump(c, 0x9af944u); return;
}
__attribute__((noinline)) void fn_009af944(X86 *RECOMP_CTX c) {
    {   /* 009af944 PUSH 0x9e5b10 */
        uint32_t v_ = 0x9e5b10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009af949 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9af94eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9af949u; recomp_jump(c, 0x9af94eu); return;
}
__attribute__((noinline)) void fn_009af94e(X86 *RECOMP_CTX c) {
    {   /* 009af94e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009af94f RET */
}
__attribute__((noinline)) void fn_009af950(X86 *RECOMP_CTX c) {
    {   /* 009af950 PUSH 0xa1bf44 */
        uint32_t v_ = 0xa1bf44u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009af955 PUSH 0xa1bf30 */
        uint32_t v_ = 0xa1bf30u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadf588u;  /* 009af95a MOV ECX,0xadf588 */
    {   /* 009af95f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9af964u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9af95fu; recomp_jump(c, 0x9af964u); return;
}
__attribute__((noinline)) void fn_009af964(X86 *RECOMP_CTX c) {
    {   /* 009af964 PUSH 0x9e5b20 */
        uint32_t v_ = 0x9e5b20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009af969 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9af96eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9af969u; recomp_jump(c, 0x9af96eu); return;
}
__attribute__((noinline)) void fn_009af96e(X86 *RECOMP_CTX c) {
    {   /* 009af96e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009af96f RET */
}
__attribute__((noinline)) void fn_009af970(X86 *RECOMP_CTX c) {
    {   /* 009af970 PUSH 0xa1bebc */
        uint32_t v_ = 0xa1bebcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009af975 PUSH 0xa1bf60 */
        uint32_t v_ = 0xa1bf60u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadec38u;  /* 009af97a MOV ECX,0xadec38 */
    {   /* 009af97f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9af984u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9af97fu; recomp_jump(c, 0x9af984u); return;
}
__attribute__((noinline)) void fn_009af984(X86 *RECOMP_CTX c) {
    {   /* 009af984 PUSH 0x9e5b30 */
        uint32_t v_ = 0x9e5b30u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009af989 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9af98eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9af989u; recomp_jump(c, 0x9af98eu); return;
}
__attribute__((noinline)) void fn_009af98e(X86 *RECOMP_CTX c) {
    {   /* 009af98e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009af98f RET */
}
__attribute__((noinline)) void fn_009af990(X86 *RECOMP_CTX c) {
    {   /* 009af990 PUSH 0xa1bf8c */
        uint32_t v_ = 0xa1bf8cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009af995 PUSH 0xa1bf78 */
        uint32_t v_ = 0xa1bf78u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadf1e0u;  /* 009af99a MOV ECX,0xadf1e0 */
    {   /* 009af99f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9af9a4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9af99fu; recomp_jump(c, 0x9af9a4u); return;
}
__attribute__((noinline)) void fn_009af9a4(X86 *RECOMP_CTX c) {
    {   /* 009af9a4 PUSH 0x9e5b40 */
        uint32_t v_ = 0x9e5b40u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009af9a9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9af9aeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9af9a9u; recomp_jump(c, 0x9af9aeu); return;
}
__attribute__((noinline)) void fn_009af9ae(X86 *RECOMP_CTX c) {
    {   /* 009af9ae POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009af9af RET */
}
__attribute__((noinline)) void fn_009af9b0(X86 *RECOMP_CTX c) {
    {   /* 009af9b0 PUSH 0xa1bfbc */
        uint32_t v_ = 0xa1bfbcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009af9b5 PUSH 0xa1bfac */
        uint32_t v_ = 0xa1bfacu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade968u;  /* 009af9ba MOV ECX,0xade968 */
    {   /* 009af9bf CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9af9c4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9af9bfu; recomp_jump(c, 0x9af9c4u); return;
}
__attribute__((noinline)) void fn_009af9c4(X86 *RECOMP_CTX c) {
    {   /* 009af9c4 PUSH 0x9e5b50 */
        uint32_t v_ = 0x9e5b50u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009af9c9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9af9ceu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9af9c9u; recomp_jump(c, 0x9af9ceu); return;
}
__attribute__((noinline)) void fn_009af9ce(X86 *RECOMP_CTX c) {
    {   /* 009af9ce POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009af9cf RET */
}
__attribute__((noinline)) void fn_009af9d0(X86 *RECOMP_CTX c) {
    {   /* 009af9d0 PUSH 0xa1bfec */
        uint32_t v_ = 0xa1bfecu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009af9d5 PUSH 0xa1bfd8 */
        uint32_t v_ = 0xa1bfd8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadf590u;  /* 009af9da MOV ECX,0xadf590 */
    {   /* 009af9df CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9af9e4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9af9dfu; recomp_jump(c, 0x9af9e4u); return;
}
__attribute__((noinline)) void fn_009af9e4(X86 *RECOMP_CTX c) {
    {   /* 009af9e4 PUSH 0x9e5b60 */
        uint32_t v_ = 0x9e5b60u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009af9e9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9af9eeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9af9e9u; recomp_jump(c, 0x9af9eeu); return;
}
__attribute__((noinline)) void fn_009af9ee(X86 *RECOMP_CTX c) {
    {   /* 009af9ee POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009af9ef RET */
}
__attribute__((noinline)) void fn_009af9f0(X86 *RECOMP_CTX c) {
    {   /* 009af9f0 PUSH 0xa1c028 */
        uint32_t v_ = 0xa1c028u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009af9f5 PUSH 0xa1c018 */
        uint32_t v_ = 0xa1c018u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadf178u;  /* 009af9fa MOV ECX,0xadf178 */
    {   /* 009af9ff CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9afa04u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9af9ffu; recomp_jump(c, 0x9afa04u); return;
}
__attribute__((noinline)) void fn_009afa04(X86 *RECOMP_CTX c) {
    {   /* 009afa04 PUSH 0x9e5b70 */
        uint32_t v_ = 0x9e5b70u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009afa09 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9afa0eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9afa09u; recomp_jump(c, 0x9afa0eu); return;
}
__attribute__((noinline)) void fn_009afa0e(X86 *RECOMP_CTX c) {
    {   /* 009afa0e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009afa0f RET */
}
__attribute__((noinline)) void fn_009afa10(X86 *RECOMP_CTX c) {
    {   /* 009afa10 PUSH 0xa1c068 */
        uint32_t v_ = 0xa1c068u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009afa15 PUSH 0xa1c054 */
        uint32_t v_ = 0xa1c054u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade948u;  /* 009afa1a MOV ECX,0xade948 */
    {   /* 009afa1f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9afa24u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9afa1fu; recomp_jump(c, 0x9afa24u); return;
}
__attribute__((noinline)) void fn_009afa24(X86 *RECOMP_CTX c) {
    {   /* 009afa24 PUSH 0x9e5b80 */
        uint32_t v_ = 0x9e5b80u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009afa29 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9afa2eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9afa29u; recomp_jump(c, 0x9afa2eu); return;
}
__attribute__((noinline)) void fn_009afa2e(X86 *RECOMP_CTX c) {
    {   /* 009afa2e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009afa2f RET */
}
__attribute__((noinline)) void fn_009afa30(X86 *RECOMP_CTX c) {
    {   /* 009afa30 PUSH 0xa1c0a4 */
        uint32_t v_ = 0xa1c0a4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009afa35 PUSH 0xa1c094 */
        uint32_t v_ = 0xa1c094u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadf8d0u;  /* 009afa3a MOV ECX,0xadf8d0 */
    {   /* 009afa3f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9afa44u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9afa3fu; recomp_jump(c, 0x9afa44u); return;
}
__attribute__((noinline)) void fn_009afa44(X86 *RECOMP_CTX c) {
    {   /* 009afa44 PUSH 0x9e5b90 */
        uint32_t v_ = 0x9e5b90u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009afa49 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9afa4eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9afa49u; recomp_jump(c, 0x9afa4eu); return;
}
__attribute__((noinline)) void fn_009afa4e(X86 *RECOMP_CTX c) {
    {   /* 009afa4e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009afa4f RET */
}
__attribute__((noinline)) void fn_009afa50(X86 *RECOMP_CTX c) {
    {   /* 009afa50 PUSH 0xa1c0e8 */
        uint32_t v_ = 0xa1c0e8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009afa55 PUSH 0xa1c0d4 */
        uint32_t v_ = 0xa1c0d4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadf690u;  /* 009afa5a MOV ECX,0xadf690 */
    {   /* 009afa5f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9afa64u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9afa5fu; recomp_jump(c, 0x9afa64u); return;
}
__attribute__((noinline)) void fn_009afa64(X86 *RECOMP_CTX c) {
    {   /* 009afa64 PUSH 0x9e5ba0 */
        uint32_t v_ = 0x9e5ba0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009afa69 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9afa6eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9afa69u; recomp_jump(c, 0x9afa6eu); return;
}
__attribute__((noinline)) void fn_009afa6e(X86 *RECOMP_CTX c) {
    {   /* 009afa6e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009afa6f RET */
}
__attribute__((noinline)) void fn_009afa70(X86 *RECOMP_CTX c) {
    {   /* 009afa70 PUSH 0xa1c138 */
        uint32_t v_ = 0xa1c138u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009afa75 PUSH 0xa1c11c */
        uint32_t v_ = 0xa1c11cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade9f0u;  /* 009afa7a MOV ECX,0xade9f0 */
    {   /* 009afa7f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9afa84u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9afa7fu; recomp_jump(c, 0x9afa84u); return;
}
__attribute__((noinline)) void fn_009afa84(X86 *RECOMP_CTX c) {
    {   /* 009afa84 PUSH 0x9e5bb0 */
        uint32_t v_ = 0x9e5bb0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009afa89 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9afa8eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9afa89u; recomp_jump(c, 0x9afa8eu); return;
}
__attribute__((noinline)) void fn_009afa8e(X86 *RECOMP_CTX c) {
    {   /* 009afa8e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009afa8f RET */
}
__attribute__((noinline)) void fn_009afa90(X86 *RECOMP_CTX c) {
    {   /* 009afa90 PUSH 0xa1c17c */
        uint32_t v_ = 0xa1c17cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009afa95 PUSH 0xa1c160 */
        uint32_t v_ = 0xa1c160u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadf7c8u;  /* 009afa9a MOV ECX,0xadf7c8 */
    {   /* 009afa9f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9afaa4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9afa9fu; recomp_jump(c, 0x9afaa4u); return;
}
__attribute__((noinline)) void fn_009afaa4(X86 *RECOMP_CTX c) {
    {   /* 009afaa4 PUSH 0x9e5bc0 */
        uint32_t v_ = 0x9e5bc0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009afaa9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9afaaeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9afaa9u; recomp_jump(c, 0x9afaaeu); return;
}
__attribute__((noinline)) void fn_009afaae(X86 *RECOMP_CTX c) {
    {   /* 009afaae POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009afaaf RET */
}
__attribute__((noinline)) void fn_009afab0(X86 *RECOMP_CTX c) {
    {   /* 009afab0 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009afab2 PUSH 0xa1c1ac */
        uint32_t v_ = 0xa1c1acu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadef80u;  /* 009afab7 MOV ECX,0xadef80 */
    {   /* 009afabc CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x9afac1u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x9afabcu; recomp_jump(c, 0x9afac1u); return;
}
__attribute__((noinline)) void fn_009afac1(X86 *RECOMP_CTX c) {
    {   /* 009afac1 PUSH 0x9e5bd0 */
        uint32_t v_ = 0x9e5bd0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009afac6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9afacbu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9afac6u; recomp_jump(c, 0x9afacbu); return;
}
__attribute__((noinline)) void fn_009afacb(X86 *RECOMP_CTX c) {
    {   /* 009afacb POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009afacc RET */
}
__attribute__((noinline)) void fn_009afad0(X86 *RECOMP_CTX c) {
    {   /* 009afad0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009afad2 PUSH 0xa1c1c8 */
        uint32_t v_ = 0xa1c1c8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade798u;  /* 009afad7 MOV ECX,0xade798 */
    {   /* 009afadc CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x9afae1u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x9afadcu; recomp_jump(c, 0x9afae1u); return;
}
__attribute__((noinline)) void fn_009afae1(X86 *RECOMP_CTX c) {
    {   /* 009afae1 PUSH 0x9e5be0 */
        uint32_t v_ = 0x9e5be0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009afae6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9afaebu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9afae6u; recomp_jump(c, 0x9afaebu); return;
}
__attribute__((noinline)) void fn_009afaeb(X86 *RECOMP_CTX c) {
    {   /* 009afaeb POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009afaec RET */
}
__attribute__((noinline)) void fn_009afaf0(X86 *RECOMP_CTX c) {
    {   /* 009afaf0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009afaf2 PUSH 0xa1c1e4 */
        uint32_t v_ = 0xa1c1e4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadf898u;  /* 009afaf7 MOV ECX,0xadf898 */
    {   /* 009afafc CALL 0x419760 */
        c->r[4] -= 4; wr32(c->r[4], 0x9afb01u);
        recomp_call(c, 0x419760u);
    }
    c->eip = 0x9afafcu; recomp_jump(c, 0x9afb01u); return;
}
__attribute__((noinline)) void fn_009afb01(X86 *RECOMP_CTX c) {
    {   /* 009afb01 PUSH 0x9e5bf0 */
        uint32_t v_ = 0x9e5bf0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009afb06 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9afb0bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9afb06u; recomp_jump(c, 0x9afb0bu); return;
}
__attribute__((noinline)) void fn_009afb0b(X86 *RECOMP_CTX c) {
    {   /* 009afb0b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009afb0c RET */
}
__attribute__((noinline)) void fn_009afb10(X86 *RECOMP_CTX c) {
    {   /* 009afb10 PUSH 0xa1c214 */
        uint32_t v_ = 0xa1c214u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009afb15 PUSH 0xa1c200 */
        uint32_t v_ = 0xa1c200u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadeb40u;  /* 009afb1a MOV ECX,0xadeb40 */
    {   /* 009afb1f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9afb24u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9afb1fu; recomp_jump(c, 0x9afb24u); return;
}
__attribute__((noinline)) void fn_009afb24(X86 *RECOMP_CTX c) {
    {   /* 009afb24 PUSH 0x9e5c00 */
        uint32_t v_ = 0x9e5c00u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009afb29 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9afb2eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9afb29u; recomp_jump(c, 0x9afb2eu); return;
}
__attribute__((noinline)) void fn_009afb2e(X86 *RECOMP_CTX c) {
    {   /* 009afb2e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009afb2f RET */
}
__attribute__((noinline)) void fn_009afb30(X86 *RECOMP_CTX c) {
    {   /* 009afb30 PUSH 0xa1c24c */
        uint32_t v_ = 0xa1c24cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009afb35 PUSH 0xa1c238 */
        uint32_t v_ = 0xa1c238u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadeba8u;  /* 009afb3a MOV ECX,0xadeba8 */
    {   /* 009afb3f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9afb44u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9afb3fu; recomp_jump(c, 0x9afb44u); return;
}
__attribute__((noinline)) void fn_009afb44(X86 *RECOMP_CTX c) {
    {   /* 009afb44 PUSH 0x9e5c10 */
        uint32_t v_ = 0x9e5c10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009afb49 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9afb4eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9afb49u; recomp_jump(c, 0x9afb4eu); return;
}
__attribute__((noinline)) void fn_009afb4e(X86 *RECOMP_CTX c) {
    {   /* 009afb4e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009afb4f RET */
}
__attribute__((noinline)) void fn_009afb50(X86 *RECOMP_CTX c) {
    {   /* 009afb50 PUSH 0xa1c290 */
        uint32_t v_ = 0xa1c290u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009afb55 PUSH 0xa1c278 */
        uint32_t v_ = 0xa1c278u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadeee8u;  /* 009afb5a MOV ECX,0xadeee8 */
    {   /* 009afb5f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9afb64u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9afb5fu; recomp_jump(c, 0x9afb64u); return;
}
__attribute__((noinline)) void fn_009afb64(X86 *RECOMP_CTX c) {
    {   /* 009afb64 PUSH 0x9e5c20 */
        uint32_t v_ = 0x9e5c20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009afb69 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9afb6eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9afb69u; recomp_jump(c, 0x9afb6eu); return;
}
__attribute__((noinline)) void fn_009afb6e(X86 *RECOMP_CTX c) {
    {   /* 009afb6e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009afb6f RET */
}
__attribute__((noinline)) void fn_009afb70(X86 *RECOMP_CTX c) {
    {   /* 009afb70 PUSH 0xa1c2c4 */
        uint32_t v_ = 0xa1c2c4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009afb75 PUSH 0xa1c2b4 */
        uint32_t v_ = 0xa1c2b4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadef88u;  /* 009afb7a MOV ECX,0xadef88 */
    {   /* 009afb7f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9afb84u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9afb7fu; recomp_jump(c, 0x9afb84u); return;
}
__attribute__((noinline)) void fn_009afb84(X86 *RECOMP_CTX c) {
    {   /* 009afb84 PUSH 0x9e5c30 */
        uint32_t v_ = 0x9e5c30u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009afb89 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9afb8eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9afb89u; recomp_jump(c, 0x9afb8eu); return;
}
__attribute__((noinline)) void fn_009afb8e(X86 *RECOMP_CTX c) {
    {   /* 009afb8e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009afb8f RET */
}
__attribute__((noinline)) void fn_009afb90(X86 *RECOMP_CTX c) {
    {   /* 009afb90 PUSH 0xa1c304 */
        uint32_t v_ = 0xa1c304u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009afb95 PUSH 0xa1c2e8 */
        uint32_t v_ = 0xa1c2e8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadf5f0u;  /* 009afb9a MOV ECX,0xadf5f0 */
    {   /* 009afb9f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9afba4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9afb9fu; recomp_jump(c, 0x9afba4u); return;
}
__attribute__((noinline)) void fn_009afba4(X86 *RECOMP_CTX c) {
    {   /* 009afba4 PUSH 0x9e5c40 */
        uint32_t v_ = 0x9e5c40u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009afba9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9afbaeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9afba9u; recomp_jump(c, 0x9afbaeu); return;
}
__attribute__((noinline)) void fn_009afbae(X86 *RECOMP_CTX c) {
    {   /* 009afbae POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009afbaf RET */
}
__attribute__((noinline)) void fn_009afbb0(X86 *RECOMP_CTX c) {
    {   /* 009afbb0 PUSH 0xa0af70 */
        uint32_t v_ = 0xa0af70u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009afbb5 PUSH 0xa1c330 */
        uint32_t v_ = 0xa1c330u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadeb58u;  /* 009afbba MOV ECX,0xadeb58 */
    {   /* 009afbbf CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9afbc4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9afbbfu; recomp_jump(c, 0x9afbc4u); return;
}
__attribute__((noinline)) void fn_009afbc4(X86 *RECOMP_CTX c) {
    {   /* 009afbc4 PUSH 0x9e5c50 */
        uint32_t v_ = 0x9e5c50u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009afbc9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9afbceu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9afbc9u; recomp_jump(c, 0x9afbceu); return;
}
__attribute__((noinline)) void fn_009afbce(X86 *RECOMP_CTX c) {
    {   /* 009afbce POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009afbcf RET */
}
__attribute__((noinline)) void fn_009afbd0(X86 *RECOMP_CTX c) {
    {   /* 009afbd0 PUSH 0xa1c348 */
        uint32_t v_ = 0xa1c348u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009afbd5 PUSH 0xa1c338 */
        uint32_t v_ = 0xa1c338u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadf2f0u;  /* 009afbda MOV ECX,0xadf2f0 */
    {   /* 009afbdf CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9afbe4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9afbdfu; recomp_jump(c, 0x9afbe4u); return;
}
__attribute__((noinline)) void fn_009afbe4(X86 *RECOMP_CTX c) {
    {   /* 009afbe4 PUSH 0x9e5c60 */
        uint32_t v_ = 0x9e5c60u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009afbe9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9afbeeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9afbe9u; recomp_jump(c, 0x9afbeeu); return;
}
__attribute__((noinline)) void fn_009afbee(X86 *RECOMP_CTX c) {
    {   /* 009afbee POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009afbef RET */
}
__attribute__((noinline)) void fn_009afbf0(X86 *RECOMP_CTX c) {
    {   /* 009afbf0 PUSH 0xa1c3a8 */
        uint32_t v_ = 0xa1c3a8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009afbf5 PUSH 0xa1c388 */
        uint32_t v_ = 0xa1c388u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadeb68u;  /* 009afbfa MOV ECX,0xadeb68 */
    {   /* 009afbff CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9afc04u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9afbffu; recomp_jump(c, 0x9afc04u); return;
}
__attribute__((noinline)) void fn_009afc04(X86 *RECOMP_CTX c) {
    {   /* 009afc04 PUSH 0x9e5c70 */
        uint32_t v_ = 0x9e5c70u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009afc09 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9afc0eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9afc09u; recomp_jump(c, 0x9afc0eu); return;
}
__attribute__((noinline)) void fn_009afc0e(X86 *RECOMP_CTX c) {
    {   /* 009afc0e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009afc0f RET */
}
__attribute__((noinline)) void fn_009afc10(X86 *RECOMP_CTX c) {
    {   /* 009afc10 PUSH 0xa1c404 */
        uint32_t v_ = 0xa1c404u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009afc15 PUSH 0xa1c3f4 */
        uint32_t v_ = 0xa1c3f4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadee90u;  /* 009afc1a MOV ECX,0xadee90 */
    {   /* 009afc1f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9afc24u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9afc1fu; recomp_jump(c, 0x9afc24u); return;
}
__attribute__((noinline)) void fn_009afc24(X86 *RECOMP_CTX c) {
    {   /* 009afc24 PUSH 0x9e5c80 */
        uint32_t v_ = 0x9e5c80u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009afc29 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9afc2eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9afc29u; recomp_jump(c, 0x9afc2eu); return;
}
__attribute__((noinline)) void fn_009afc2e(X86 *RECOMP_CTX c) {
    {   /* 009afc2e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009afc2f RET */
}
__attribute__((noinline)) void fn_009afc30(X86 *RECOMP_CTX c) {
    {   /* 009afc30 PUSH 0xa1c438 */
        uint32_t v_ = 0xa1c438u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009afc35 PUSH 0xa1c428 */
        uint32_t v_ = 0xa1c428u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadf638u;  /* 009afc3a MOV ECX,0xadf638 */
    {   /* 009afc3f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9afc44u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9afc3fu; recomp_jump(c, 0x9afc44u); return;
}
__attribute__((noinline)) void fn_009afc44(X86 *RECOMP_CTX c) {
    {   /* 009afc44 PUSH 0x9e5c90 */
        uint32_t v_ = 0x9e5c90u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009afc49 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9afc4eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9afc49u; recomp_jump(c, 0x9afc4eu); return;
}
__attribute__((noinline)) void fn_009afc4e(X86 *RECOMP_CTX c) {
    {   /* 009afc4e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009afc4f RET */
}
__attribute__((noinline)) void fn_009afc50(X86 *RECOMP_CTX c) {
    {   /* 009afc50 PUSH 0xa1c470 */
        uint32_t v_ = 0xa1c470u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009afc55 PUSH 0xa1c45c */
        uint32_t v_ = 0xa1c45cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadf7a0u;  /* 009afc5a MOV ECX,0xadf7a0 */
    {   /* 009afc5f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9afc64u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9afc5fu; recomp_jump(c, 0x9afc64u); return;
}
__attribute__((noinline)) void fn_009afc64(X86 *RECOMP_CTX c) {
    {   /* 009afc64 PUSH 0x9e5ca0 */
        uint32_t v_ = 0x9e5ca0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009afc69 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9afc6eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9afc69u; recomp_jump(c, 0x9afc6eu); return;
}
__attribute__((noinline)) void fn_009afc6e(X86 *RECOMP_CTX c) {
    {   /* 009afc6e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009afc6f RET */
}
__attribute__((noinline)) void fn_009afc70(X86 *RECOMP_CTX c) {
    {   /* 009afc70 PUSH 0xa1c4ac */
        uint32_t v_ = 0xa1c4acu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009afc75 PUSH 0xa1c494 */
        uint32_t v_ = 0xa1c494u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadf450u;  /* 009afc7a MOV ECX,0xadf450 */
    {   /* 009afc7f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9afc84u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9afc7fu; recomp_jump(c, 0x9afc84u); return;
}
__attribute__((noinline)) void fn_009afc84(X86 *RECOMP_CTX c) {
    {   /* 009afc84 PUSH 0x9e5cb0 */
        uint32_t v_ = 0x9e5cb0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009afc89 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9afc8eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9afc89u; recomp_jump(c, 0x9afc8eu); return;
}
__attribute__((noinline)) void fn_009afc8e(X86 *RECOMP_CTX c) {
    {   /* 009afc8e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009afc8f RET */
}
__attribute__((noinline)) void fn_009afc90(X86 *RECOMP_CTX c) {
    {   /* 009afc90 PUSH 0xa1c4e8 */
        uint32_t v_ = 0xa1c4e8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009afc95 PUSH 0xa1c4d8 */
        uint32_t v_ = 0xa1c4d8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadf838u;  /* 009afc9a MOV ECX,0xadf838 */
    {   /* 009afc9f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9afca4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9afc9fu; recomp_jump(c, 0x9afca4u); return;
}
__attribute__((noinline)) void fn_009afca4(X86 *RECOMP_CTX c) {
    {   /* 009afca4 PUSH 0x9e5cc0 */
        uint32_t v_ = 0x9e5cc0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009afca9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9afcaeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9afca9u; recomp_jump(c, 0x9afcaeu); return;
}
__attribute__((noinline)) void fn_009afcae(X86 *RECOMP_CTX c) {
    {   /* 009afcae POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009afcaf RET */
}
__attribute__((noinline)) void fn_009afcb0(X86 *RECOMP_CTX c) {
    {   /* 009afcb0 PUSH 0xa1c51c */
        uint32_t v_ = 0xa1c51cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009afcb5 PUSH 0xa1c50c */
        uint32_t v_ = 0xa1c50cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadedd0u;  /* 009afcba MOV ECX,0xadedd0 */
    {   /* 009afcbf CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9afcc4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9afcbfu; recomp_jump(c, 0x9afcc4u); return;
}
__attribute__((noinline)) void fn_009afcc4(X86 *RECOMP_CTX c) {
    {   /* 009afcc4 PUSH 0x9e5cd0 */
        uint32_t v_ = 0x9e5cd0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009afcc9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9afcceu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9afcc9u; recomp_jump(c, 0x9afcceu); return;
}
__attribute__((noinline)) void fn_009afcce(X86 *RECOMP_CTX c) {
    {   /* 009afcce POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009afccf RET */
}
__attribute__((noinline)) void fn_009afcd0(X86 *RECOMP_CTX c) {
    {   /* 009afcd0 PUSH 0xa1c558 */
        uint32_t v_ = 0xa1c558u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009afcd5 PUSH 0xa1c540 */
        uint32_t v_ = 0xa1c540u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadf960u;  /* 009afcda MOV ECX,0xadf960 */
    {   /* 009afcdf CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9afce4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9afcdfu; recomp_jump(c, 0x9afce4u); return;
}
__attribute__((noinline)) void fn_009afce4(X86 *RECOMP_CTX c) {
    {   /* 009afce4 PUSH 0x9e5ce0 */
        uint32_t v_ = 0x9e5ce0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009afce9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9afceeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9afce9u; recomp_jump(c, 0x9afceeu); return;
}
__attribute__((noinline)) void fn_009afcee(X86 *RECOMP_CTX c) {
    {   /* 009afcee POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009afcef RET */
}
__attribute__((noinline)) void fn_009afcf0(X86 *RECOMP_CTX c) {
    {   /* 009afcf0 PUSH 0xa1c5a8 */
        uint32_t v_ = 0xa1c5a8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009afcf5 PUSH 0xa1c594 */
        uint32_t v_ = 0xa1c594u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade8a8u;  /* 009afcfa MOV ECX,0xade8a8 */
    {   /* 009afcff CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9afd04u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9afcffu; recomp_jump(c, 0x9afd04u); return;
}
__attribute__((noinline)) void fn_009afd04(X86 *RECOMP_CTX c) {
    {   /* 009afd04 PUSH 0x9e5cf0 */
        uint32_t v_ = 0x9e5cf0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009afd09 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9afd0eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9afd09u; recomp_jump(c, 0x9afd0eu); return;
}
__attribute__((noinline)) void fn_009afd0e(X86 *RECOMP_CTX c) {
    {   /* 009afd0e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009afd0f RET */
}
__attribute__((noinline)) void fn_009afd10(X86 *RECOMP_CTX c) {
    {   /* 009afd10 PUSH 0xa1c5cc */
        uint32_t v_ = 0xa1c5ccu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009afd15 PUSH 0xa1c5bc */
        uint32_t v_ = 0xa1c5bcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade890u;  /* 009afd1a MOV ECX,0xade890 */
    {   /* 009afd1f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9afd24u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9afd1fu; recomp_jump(c, 0x9afd24u); return;
}
__attribute__((noinline)) void fn_009afd24(X86 *RECOMP_CTX c) {
    {   /* 009afd24 PUSH 0x9e5d00 */
        uint32_t v_ = 0x9e5d00u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009afd29 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9afd2eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9afd29u; recomp_jump(c, 0x9afd2eu); return;
}
__attribute__((noinline)) void fn_009afd2e(X86 *RECOMP_CTX c) {
    {   /* 009afd2e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009afd2f RET */
}
__attribute__((noinline)) void fn_009afd30(X86 *RECOMP_CTX c) {
    {   /* 009afd30 PUSH 0xa1c5fc */
        uint32_t v_ = 0xa1c5fcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009afd35 PUSH 0xa1c5e8 */
        uint32_t v_ = 0xa1c5e8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade9d0u;  /* 009afd3a MOV ECX,0xade9d0 */
    {   /* 009afd3f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9afd44u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9afd3fu; recomp_jump(c, 0x9afd44u); return;
}
__attribute__((noinline)) void fn_009afd44(X86 *RECOMP_CTX c) {
    {   /* 009afd44 PUSH 0x9e5d10 */
        uint32_t v_ = 0x9e5d10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009afd49 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9afd4eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9afd49u; recomp_jump(c, 0x9afd4eu); return;
}
__attribute__((noinline)) void fn_009afd4e(X86 *RECOMP_CTX c) {
    {   /* 009afd4e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009afd4f RET */
}
__attribute__((noinline)) void fn_009afd50(X86 *RECOMP_CTX c) {
    {   /* 009afd50 PUSH 0xa1c62c */
        uint32_t v_ = 0xa1c62cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009afd55 PUSH 0xa1c618 */
        uint32_t v_ = 0xa1c618u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadebb0u;  /* 009afd5a MOV ECX,0xadebb0 */
    {   /* 009afd5f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9afd64u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9afd5fu; recomp_jump(c, 0x9afd64u); return;
}
__attribute__((noinline)) void fn_009afd64(X86 *RECOMP_CTX c) {
    {   /* 009afd64 PUSH 0x9e5d20 */
        uint32_t v_ = 0x9e5d20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009afd69 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9afd6eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9afd69u; recomp_jump(c, 0x9afd6eu); return;
}
__attribute__((noinline)) void fn_009afd6e(X86 *RECOMP_CTX c) {
    {   /* 009afd6e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009afd6f RET */
}
__attribute__((noinline)) void fn_009afd70(X86 *RECOMP_CTX c) {
    {   /* 009afd70 PUSH 0xa1c668 */
        uint32_t v_ = 0xa1c668u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009afd75 PUSH 0xa1c654 */
        uint32_t v_ = 0xa1c654u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadf7f0u;  /* 009afd7a MOV ECX,0xadf7f0 */
    {   /* 009afd7f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9afd84u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9afd7fu; recomp_jump(c, 0x9afd84u); return;
}
__attribute__((noinline)) void fn_009afd84(X86 *RECOMP_CTX c) {
    {   /* 009afd84 PUSH 0x9e5d30 */
        uint32_t v_ = 0x9e5d30u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009afd89 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9afd8eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9afd89u; recomp_jump(c, 0x9afd8eu); return;
}
__attribute__((noinline)) void fn_009afd8e(X86 *RECOMP_CTX c) {
    {   /* 009afd8e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009afd8f RET */
}
__attribute__((noinline)) void fn_009afd90(X86 *RECOMP_CTX c) {
    {   /* 009afd90 PUSH 0xa1c6a4 */
        uint32_t v_ = 0xa1c6a4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009afd95 PUSH 0xa1c690 */
        uint32_t v_ = 0xa1c690u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadee08u;  /* 009afd9a MOV ECX,0xadee08 */
    {   /* 009afd9f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9afda4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9afd9fu; recomp_jump(c, 0x9afda4u); return;
}
__attribute__((noinline)) void fn_009afda4(X86 *RECOMP_CTX c) {
    {   /* 009afda4 PUSH 0x9e5d40 */
        uint32_t v_ = 0x9e5d40u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009afda9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9afdaeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9afda9u; recomp_jump(c, 0x9afdaeu); return;
}
__attribute__((noinline)) void fn_009afdae(X86 *RECOMP_CTX c) {
    {   /* 009afdae POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009afdaf RET */
}
__attribute__((noinline)) void fn_009afdb0(X86 *RECOMP_CTX c) {
    {   /* 009afdb0 PUSH 0xa1c6ec */
        uint32_t v_ = 0xa1c6ecu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009afdb5 PUSH 0xa1c6d0 */
        uint32_t v_ = 0xa1c6d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadee80u;  /* 009afdba MOV ECX,0xadee80 */
    {   /* 009afdbf CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9afdc4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9afdbfu; recomp_jump(c, 0x9afdc4u); return;
}
__attribute__((noinline)) void fn_009afdc4(X86 *RECOMP_CTX c) {
    {   /* 009afdc4 PUSH 0x9e5d50 */
        uint32_t v_ = 0x9e5d50u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009afdc9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9afdceu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9afdc9u; recomp_jump(c, 0x9afdceu); return;
}
__attribute__((noinline)) void fn_009afdce(X86 *RECOMP_CTX c) {
    {   /* 009afdce POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009afdcf RET */
}
__attribute__((noinline)) void fn_009afdd0(X86 *RECOMP_CTX c) {
    {   /* 009afdd0 PUSH 0xa1c740 */
        uint32_t v_ = 0xa1c740u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009afdd5 PUSH 0xa1c728 */
        uint32_t v_ = 0xa1c728u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadf308u;  /* 009afdda MOV ECX,0xadf308 */
    {   /* 009afddf CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9afde4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9afddfu; recomp_jump(c, 0x9afde4u); return;
}
__attribute__((noinline)) void fn_009afde4(X86 *RECOMP_CTX c) {
    {   /* 009afde4 PUSH 0x9e5d60 */
        uint32_t v_ = 0x9e5d60u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009afde9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9afdeeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9afde9u; recomp_jump(c, 0x9afdeeu); return;
}
__attribute__((noinline)) void fn_009afdee(X86 *RECOMP_CTX c) {
    {   /* 009afdee POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009afdef RET */
}
__attribute__((noinline)) void fn_009afdf0(X86 *RECOMP_CTX c) {
    {   /* 009afdf0 PUSH 0xa1c790 */
        uint32_t v_ = 0xa1c790u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009afdf5 PUSH 0xa1c770 */
        uint32_t v_ = 0xa1c770u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade940u;  /* 009afdfa MOV ECX,0xade940 */
    {   /* 009afdff CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9afe04u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9afdffu; recomp_jump(c, 0x9afe04u); return;
}
__attribute__((noinline)) void fn_009afe04(X86 *RECOMP_CTX c) {
    {   /* 009afe04 PUSH 0x9e5d70 */
        uint32_t v_ = 0x9e5d70u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009afe09 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9afe0eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9afe09u; recomp_jump(c, 0x9afe0eu); return;
}
__attribute__((noinline)) void fn_009afe0e(X86 *RECOMP_CTX c) {
    {   /* 009afe0e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009afe0f RET */
}
__attribute__((noinline)) void fn_009afe10(X86 *RECOMP_CTX c) {
    {   /* 009afe10 PUSH 0xa1c7d8 */
        uint32_t v_ = 0xa1c7d8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009afe15 PUSH 0xa1c7c4 */
        uint32_t v_ = 0xa1c7c4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadefd8u;  /* 009afe1a MOV ECX,0xadefd8 */
    {   /* 009afe1f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9afe24u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9afe1fu; recomp_jump(c, 0x9afe24u); return;
}
__attribute__((noinline)) void fn_009afe24(X86 *RECOMP_CTX c) {
    {   /* 009afe24 PUSH 0x9e5d80 */
        uint32_t v_ = 0x9e5d80u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009afe29 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9afe2eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9afe29u; recomp_jump(c, 0x9afe2eu); return;
}
__attribute__((noinline)) void fn_009afe2e(X86 *RECOMP_CTX c) {
    {   /* 009afe2e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009afe2f RET */
}
__attribute__((noinline)) void fn_009afe30(X86 *RECOMP_CTX c) {
    {   /* 009afe30 PUSH 0xa1c820 */
        uint32_t v_ = 0xa1c820u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009afe35 PUSH 0xa1c810 */
        uint32_t v_ = 0xa1c810u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadf2b0u;  /* 009afe3a MOV ECX,0xadf2b0 */
    {   /* 009afe3f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9afe44u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9afe3fu; recomp_jump(c, 0x9afe44u); return;
}
__attribute__((noinline)) void fn_009afe44(X86 *RECOMP_CTX c) {
    {   /* 009afe44 PUSH 0x9e5d90 */
        uint32_t v_ = 0x9e5d90u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009afe49 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9afe4eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9afe49u; recomp_jump(c, 0x9afe4eu); return;
}
__attribute__((noinline)) void fn_009afe4e(X86 *RECOMP_CTX c) {
    {   /* 009afe4e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009afe4f RET */
}
__attribute__((noinline)) void fn_009afe50(X86 *RECOMP_CTX c) {
    {   /* 009afe50 PUSH 0xa1c850 */
        uint32_t v_ = 0xa1c850u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009afe55 PUSH 0xa1c844 */
        uint32_t v_ = 0xa1c844u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadf8f0u;  /* 009afe5a MOV ECX,0xadf8f0 */
    {   /* 009afe5f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9afe64u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9afe5fu; recomp_jump(c, 0x9afe64u); return;
}
__attribute__((noinline)) void fn_009afe64(X86 *RECOMP_CTX c) {
    {   /* 009afe64 PUSH 0x9e5da0 */
        uint32_t v_ = 0x9e5da0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009afe69 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9afe6eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9afe69u; recomp_jump(c, 0x9afe6eu); return;
}
__attribute__((noinline)) void fn_009afe6e(X86 *RECOMP_CTX c) {
    {   /* 009afe6e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009afe6f RET */
}
__attribute__((noinline)) void fn_009afe70(X86 *RECOMP_CTX c) {
    {   /* 009afe70 PUSH 0xa1c878 */
        uint32_t v_ = 0xa1c878u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009afe75 PUSH 0xa1c870 */
        uint32_t v_ = 0xa1c870u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadecd8u;  /* 009afe7a MOV ECX,0xadecd8 */
    {   /* 009afe7f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9afe84u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9afe7fu; recomp_jump(c, 0x9afe84u); return;
}
__attribute__((noinline)) void fn_009afe84(X86 *RECOMP_CTX c) {
    {   /* 009afe84 PUSH 0x9e5db0 */
        uint32_t v_ = 0x9e5db0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009afe89 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9afe8eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9afe89u; recomp_jump(c, 0x9afe8eu); return;
}
__attribute__((noinline)) void fn_009afe8e(X86 *RECOMP_CTX c) {
    {   /* 009afe8e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009afe8f RET */
}
__attribute__((noinline)) void fn_009afe90(X86 *RECOMP_CTX c) {
    {   /* 009afe90 PUSH 0xa1c888 */
        uint32_t v_ = 0xa1c888u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009afe95 PUSH 0xa1c880 */
        uint32_t v_ = 0xa1c880u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade910u;  /* 009afe9a MOV ECX,0xade910 */
    {   /* 009afe9f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9afea4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9afe9fu; recomp_jump(c, 0x9afea4u); return;
}
__attribute__((noinline)) void fn_009afea4(X86 *RECOMP_CTX c) {
    {   /* 009afea4 PUSH 0x9e5dc0 */
        uint32_t v_ = 0x9e5dc0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009afea9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9afeaeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9afea9u; recomp_jump(c, 0x9afeaeu); return;
}
__attribute__((noinline)) void fn_009afeae(X86 *RECOMP_CTX c) {
    {   /* 009afeae POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009afeaf RET */
}
__attribute__((noinline)) void fn_009afeb0(X86 *RECOMP_CTX c) {
    {   /* 009afeb0 PUSH 0xa1c8a0 */
        uint32_t v_ = 0xa1c8a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009afeb5 PUSH 0xa1c890 */
        uint32_t v_ = 0xa1c890u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade870u;  /* 009afeba MOV ECX,0xade870 */
    {   /* 009afebf CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9afec4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9afebfu; recomp_jump(c, 0x9afec4u); return;
}
__attribute__((noinline)) void fn_009afec4(X86 *RECOMP_CTX c) {
    {   /* 009afec4 PUSH 0x9e5dd0 */
        uint32_t v_ = 0x9e5dd0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009afec9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9afeceu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9afec9u; recomp_jump(c, 0x9afeceu); return;
}
__attribute__((noinline)) void fn_009afece(X86 *RECOMP_CTX c) {
    {   /* 009afece POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009afecf RET */
}
__attribute__((noinline)) void fn_009afed0(X86 *RECOMP_CTX c) {
    {   /* 009afed0 PUSH 0xa1c8c0 */
        uint32_t v_ = 0xa1c8c0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009afed5 PUSH 0xa1c8a8 */
        uint32_t v_ = 0xa1c8a8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadf448u;  /* 009afeda MOV ECX,0xadf448 */
    {   /* 009afedf CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9afee4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9afedfu; recomp_jump(c, 0x9afee4u); return;
}
__attribute__((noinline)) void fn_009afee4(X86 *RECOMP_CTX c) {
    {   /* 009afee4 PUSH 0x9e5de0 */
        uint32_t v_ = 0x9e5de0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009afee9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9afeeeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9afee9u; recomp_jump(c, 0x9afeeeu); return;
}
__attribute__((noinline)) void fn_009afeee(X86 *RECOMP_CTX c) {
    {   /* 009afeee POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009afeef RET */
}
__attribute__((noinline)) void fn_009afef0(X86 *RECOMP_CTX c) {
    {   /* 009afef0 PUSH 0xa1c8e8 */
        uint32_t v_ = 0xa1c8e8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009afef5 PUSH 0xa1c8cc */
        uint32_t v_ = 0xa1c8ccu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadece8u;  /* 009afefa MOV ECX,0xadece8 */
    {   /* 009afeff CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aff04u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9afeffu; recomp_jump(c, 0x9aff04u); return;
}
__attribute__((noinline)) void fn_009aff04(X86 *RECOMP_CTX c) {
    {   /* 009aff04 PUSH 0x9e5df0 */
        uint32_t v_ = 0x9e5df0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aff09 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aff0eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aff09u; recomp_jump(c, 0x9aff0eu); return;
}
__attribute__((noinline)) void fn_009aff0e(X86 *RECOMP_CTX c) {
    {   /* 009aff0e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aff0f RET */
}
__attribute__((noinline)) void fn_009aff10(X86 *RECOMP_CTX c) {
    {   /* 009aff10 PUSH 0xa1c908 */
        uint32_t v_ = 0xa1c908u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aff15 PUSH 0xa1c8f4 */
        uint32_t v_ = 0xa1c8f4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadf068u;  /* 009aff1a MOV ECX,0xadf068 */
    {   /* 009aff1f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aff24u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9aff1fu; recomp_jump(c, 0x9aff24u); return;
}
__attribute__((noinline)) void fn_009aff24(X86 *RECOMP_CTX c) {
    {   /* 009aff24 PUSH 0x9e5e00 */
        uint32_t v_ = 0x9e5e00u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aff29 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aff2eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aff29u; recomp_jump(c, 0x9aff2eu); return;
}
__attribute__((noinline)) void fn_009aff2e(X86 *RECOMP_CTX c) {
    {   /* 009aff2e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aff2f RET */
}
__attribute__((noinline)) void fn_009aff30(X86 *RECOMP_CTX c) {
    {   /* 009aff30 PUSH 0xa1c928 */
        uint32_t v_ = 0xa1c928u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aff35 PUSH 0xa1c914 */
        uint32_t v_ = 0xa1c914u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadefb8u;  /* 009aff3a MOV ECX,0xadefb8 */
    {   /* 009aff3f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aff44u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9aff3fu; recomp_jump(c, 0x9aff44u); return;
}
__attribute__((noinline)) void fn_009aff44(X86 *RECOMP_CTX c) {
    {   /* 009aff44 PUSH 0x9e5e10 */
        uint32_t v_ = 0x9e5e10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aff49 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aff4eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aff49u; recomp_jump(c, 0x9aff4eu); return;
}
__attribute__((noinline)) void fn_009aff4e(X86 *RECOMP_CTX c) {
    {   /* 009aff4e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aff4f RET */
}
__attribute__((noinline)) void fn_009aff50(X86 *RECOMP_CTX c) {
    {   /* 009aff50 PUSH 0x3f000000 */
        uint32_t v_ = 0x3f000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aff55 PUSH 0xa1c930 */
        uint32_t v_ = 0xa1c930u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadee60u;  /* 009aff5a MOV ECX,0xadee60 */
    {   /* 009aff5f CALL 0x41bd20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aff64u);
        recomp_call(c, 0x41bd20u);
    }
    c->eip = 0x9aff5fu; recomp_jump(c, 0x9aff64u); return;
}
__attribute__((noinline)) void fn_009aff64(X86 *RECOMP_CTX c) {
    {   /* 009aff64 PUSH 0x9e5e20 */
        uint32_t v_ = 0x9e5e20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aff69 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aff6eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aff69u; recomp_jump(c, 0x9aff6eu); return;
}
__attribute__((noinline)) void fn_009aff6e(X86 *RECOMP_CTX c) {
    {   /* 009aff6e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aff6f RET */
}
__attribute__((noinline)) void fn_009aff70(X86 *RECOMP_CTX c) {
    {   /* 009aff70 PUSH 0xa1c95c */
        uint32_t v_ = 0xa1c95cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aff75 PUSH 0xa1c944 */
        uint32_t v_ = 0xa1c944u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadea80u;  /* 009aff7a MOV ECX,0xadea80 */
    {   /* 009aff7f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9aff84u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9aff7fu; recomp_jump(c, 0x9aff84u); return;
}
__attribute__((noinline)) void fn_009aff84(X86 *RECOMP_CTX c) {
    {   /* 009aff84 PUSH 0x9e5e30 */
        uint32_t v_ = 0x9e5e30u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aff89 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9aff8eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9aff89u; recomp_jump(c, 0x9aff8eu); return;
}
__attribute__((noinline)) void fn_009aff8e(X86 *RECOMP_CTX c) {
    {   /* 009aff8e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009aff8f RET */
}
__attribute__((noinline)) void fn_009aff90(X86 *RECOMP_CTX c) {
    {   /* 009aff90 PUSH 0xa1c988 */
        uint32_t v_ = 0xa1c988u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009aff95 PUSH 0xa1c97c */
        uint32_t v_ = 0xa1c97cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xade9d8u;  /* 009aff9a MOV ECX,0xade9d8 */
    {   /* 009aff9f CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9affa4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9aff9fu; recomp_jump(c, 0x9affa4u); return;
}
__attribute__((noinline)) void fn_009affa4(X86 *RECOMP_CTX c) {
    {   /* 009affa4 PUSH 0x9e5e40 */
        uint32_t v_ = 0x9e5e40u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009affa9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9affaeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9affa9u; recomp_jump(c, 0x9affaeu); return;
}
__attribute__((noinline)) void fn_009affae(X86 *RECOMP_CTX c) {
    {   /* 009affae POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009affaf RET */
}
__attribute__((noinline)) void fn_009affb0(X86 *RECOMP_CTX c) {
    {   /* 009affb0 PUSH 0xa1c99c */
        uint32_t v_ = 0xa1c99cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009affb5 PUSH 0xa1c990 */
        uint32_t v_ = 0xa1c990u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadf980u;  /* 009affba MOV ECX,0xadf980 */
    {   /* 009affbf CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9affc4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9affbfu; recomp_jump(c, 0x9affc4u); return;
}
__attribute__((noinline)) void fn_009affc4(X86 *RECOMP_CTX c) {
    {   /* 009affc4 PUSH 0x9e5e50 */
        uint32_t v_ = 0x9e5e50u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009affc9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9affceu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9affc9u; recomp_jump(c, 0x9affceu); return;
}
__attribute__((noinline)) void fn_009affce(X86 *RECOMP_CTX c) {
    {   /* 009affce POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009affcf RET */
}
__attribute__((noinline)) void fn_009affd0(X86 *RECOMP_CTX c) {
    {   /* 009affd0 PUSH 0xa1c9b8 */
        uint32_t v_ = 0xa1c9b8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009affd5 PUSH 0xa1c9a4 */
        uint32_t v_ = 0xa1c9a4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadeef8u;  /* 009affda MOV ECX,0xadeef8 */
    {   /* 009affdf CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9affe4u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9affdfu; recomp_jump(c, 0x9affe4u); return;
}
__attribute__((noinline)) void fn_009affe4(X86 *RECOMP_CTX c) {
    {   /* 009affe4 PUSH 0x9e5e60 */
        uint32_t v_ = 0x9e5e60u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009affe9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9affeeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9affe9u; recomp_jump(c, 0x9affeeu); return;
}
__attribute__((noinline)) void fn_009affee(X86 *RECOMP_CTX c) {
    {   /* 009affee POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009affef RET */
}
__attribute__((noinline)) void fn_009afff0(X86 *RECOMP_CTX c) {
    {   /* 009afff0 PUSH 0xa1c9e0 */
        uint32_t v_ = 0xa1c9e0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009afff5 PUSH 0xa1c9cc */
        uint32_t v_ = 0xa1c9ccu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadf120u;  /* 009afffa MOV ECX,0xadf120 */
    {   /* 009affff CALL 0x412cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9b0004u);
        recomp_call(c, 0x412cc0u);
    }
    c->eip = 0x9affffu; recomp_jump(c, 0x9b0004u); return;
}
bool unit_009ae5be(X86* c, uint32_t va) {
    switch (va) {
    case 0x9ae5be: fn_009ae5be(c); return true;
    case 0x9ae5c0: fn_009ae5c0(c); return true;
    case 0x9ae5d4: fn_009ae5d4(c); return true;
    case 0x9ae5de: fn_009ae5de(c); return true;
    case 0x9ae5e0: fn_009ae5e0(c); return true;
    case 0x9ae5f4: fn_009ae5f4(c); return true;
    case 0x9ae5fe: fn_009ae5fe(c); return true;
    case 0x9ae600: fn_009ae600(c); return true;
    case 0x9ae614: fn_009ae614(c); return true;
    case 0x9ae61e: fn_009ae61e(c); return true;
    case 0x9ae620: fn_009ae620(c); return true;
    case 0x9ae634: fn_009ae634(c); return true;
    case 0x9ae63e: fn_009ae63e(c); return true;
    case 0x9ae640: fn_009ae640(c); return true;
    case 0x9ae654: fn_009ae654(c); return true;
    case 0x9ae65e: fn_009ae65e(c); return true;
    case 0x9ae660: fn_009ae660(c); return true;
    case 0x9ae674: fn_009ae674(c); return true;
    case 0x9ae67e: fn_009ae67e(c); return true;
    case 0x9ae680: fn_009ae680(c); return true;
    case 0x9ae694: fn_009ae694(c); return true;
    case 0x9ae69e: fn_009ae69e(c); return true;
    case 0x9ae6a0: fn_009ae6a0(c); return true;
    case 0x9ae6b4: fn_009ae6b4(c); return true;
    case 0x9ae6be: fn_009ae6be(c); return true;
    case 0x9ae6c0: fn_009ae6c0(c); return true;
    case 0x9ae6d4: fn_009ae6d4(c); return true;
    case 0x9ae6de: fn_009ae6de(c); return true;
    case 0x9ae6e0: fn_009ae6e0(c); return true;
    case 0x9ae6f4: fn_009ae6f4(c); return true;
    case 0x9ae6fe: fn_009ae6fe(c); return true;
    case 0x9ae700: fn_009ae700(c); return true;
    case 0x9ae714: fn_009ae714(c); return true;
    case 0x9ae71e: fn_009ae71e(c); return true;
    case 0x9ae720: fn_009ae720(c); return true;
    case 0x9ae734: fn_009ae734(c); return true;
    case 0x9ae73e: fn_009ae73e(c); return true;
    case 0x9ae740: fn_009ae740(c); return true;
    case 0x9ae754: fn_009ae754(c); return true;
    case 0x9ae75e: fn_009ae75e(c); return true;
    case 0x9ae760: fn_009ae760(c); return true;
    case 0x9ae774: fn_009ae774(c); return true;
    case 0x9ae77e: fn_009ae77e(c); return true;
    case 0x9ae780: fn_009ae780(c); return true;
    case 0x9ae794: fn_009ae794(c); return true;
    case 0x9ae79e: fn_009ae79e(c); return true;
    case 0x9ae7a0: fn_009ae7a0(c); return true;
    case 0x9ae7b4: fn_009ae7b4(c); return true;
    case 0x9ae7be: fn_009ae7be(c); return true;
    case 0x9ae7c0: fn_009ae7c0(c); return true;
    case 0x9ae7d4: fn_009ae7d4(c); return true;
    case 0x9ae7de: fn_009ae7de(c); return true;
    case 0x9ae7e0: fn_009ae7e0(c); return true;
    case 0x9ae7f4: fn_009ae7f4(c); return true;
    case 0x9ae7fe: fn_009ae7fe(c); return true;
    case 0x9ae800: fn_009ae800(c); return true;
    case 0x9ae814: fn_009ae814(c); return true;
    case 0x9ae81e: fn_009ae81e(c); return true;
    case 0x9ae820: fn_009ae820(c); return true;
    case 0x9ae834: fn_009ae834(c); return true;
    case 0x9ae83e: fn_009ae83e(c); return true;
    case 0x9ae840: fn_009ae840(c); return true;
    case 0x9ae854: fn_009ae854(c); return true;
    case 0x9ae85e: fn_009ae85e(c); return true;
    case 0x9ae860: fn_009ae860(c); return true;
    case 0x9ae874: fn_009ae874(c); return true;
    case 0x9ae87e: fn_009ae87e(c); return true;
    case 0x9ae880: fn_009ae880(c); return true;
    case 0x9ae894: fn_009ae894(c); return true;
    case 0x9ae89e: fn_009ae89e(c); return true;
    case 0x9ae8a0: fn_009ae8a0(c); return true;
    case 0x9ae8b4: fn_009ae8b4(c); return true;
    case 0x9ae8be: fn_009ae8be(c); return true;
    case 0x9ae8c0: fn_009ae8c0(c); return true;
    case 0x9ae8d4: fn_009ae8d4(c); return true;
    case 0x9ae8de: fn_009ae8de(c); return true;
    case 0x9ae8e0: fn_009ae8e0(c); return true;
    case 0x9ae8f4: fn_009ae8f4(c); return true;
    case 0x9ae8fe: fn_009ae8fe(c); return true;
    case 0x9ae900: fn_009ae900(c); return true;
    case 0x9ae914: fn_009ae914(c); return true;
    case 0x9ae91e: fn_009ae91e(c); return true;
    case 0x9ae920: fn_009ae920(c); return true;
    case 0x9ae934: fn_009ae934(c); return true;
    case 0x9ae93e: fn_009ae93e(c); return true;
    case 0x9ae940: fn_009ae940(c); return true;
    case 0x9ae954: fn_009ae954(c); return true;
    case 0x9ae95e: fn_009ae95e(c); return true;
    case 0x9ae960: fn_009ae960(c); return true;
    case 0x9ae971: fn_009ae971(c); return true;
    case 0x9ae97b: fn_009ae97b(c); return true;
    case 0x9ae980: fn_009ae980(c); return true;
    case 0x9ae994: fn_009ae994(c); return true;
    case 0x9ae99e: fn_009ae99e(c); return true;
    case 0x9ae9a0: fn_009ae9a0(c); return true;
    case 0x9ae9b4: fn_009ae9b4(c); return true;
    case 0x9ae9be: fn_009ae9be(c); return true;
    case 0x9ae9c0: fn_009ae9c0(c); return true;
    case 0x9ae9d4: fn_009ae9d4(c); return true;
    case 0x9ae9de: fn_009ae9de(c); return true;
    case 0x9ae9e0: fn_009ae9e0(c); return true;
    case 0x9ae9f4: fn_009ae9f4(c); return true;
    case 0x9ae9fe: fn_009ae9fe(c); return true;
    case 0x9aea00: fn_009aea00(c); return true;
    case 0x9aea14: fn_009aea14(c); return true;
    case 0x9aea1e: fn_009aea1e(c); return true;
    case 0x9aea20: fn_009aea20(c); return true;
    case 0x9aea34: fn_009aea34(c); return true;
    case 0x9aea3e: fn_009aea3e(c); return true;
    case 0x9aea40: fn_009aea40(c); return true;
    case 0x9aea54: fn_009aea54(c); return true;
    case 0x9aea5e: fn_009aea5e(c); return true;
    case 0x9aea60: fn_009aea60(c); return true;
    case 0x9aea74: fn_009aea74(c); return true;
    case 0x9aea7e: fn_009aea7e(c); return true;
    case 0x9aea80: fn_009aea80(c); return true;
    case 0x9aea94: fn_009aea94(c); return true;
    case 0x9aea9e: fn_009aea9e(c); return true;
    case 0x9aeaa0: fn_009aeaa0(c); return true;
    case 0x9aeab4: fn_009aeab4(c); return true;
    case 0x9aeabe: fn_009aeabe(c); return true;
    case 0x9aeac0: fn_009aeac0(c); return true;
    case 0x9aead4: fn_009aead4(c); return true;
    case 0x9aeade: fn_009aeade(c); return true;
    case 0x9aeae0: fn_009aeae0(c); return true;
    case 0x9aeaf4: fn_009aeaf4(c); return true;
    case 0x9aeafe: fn_009aeafe(c); return true;
    case 0x9aeb00: fn_009aeb00(c); return true;
    case 0x9aeb14: fn_009aeb14(c); return true;
    case 0x9aeb1e: fn_009aeb1e(c); return true;
    case 0x9aeb20: fn_009aeb20(c); return true;
    case 0x9aeb34: fn_009aeb34(c); return true;
    case 0x9aeb3e: fn_009aeb3e(c); return true;
    case 0x9aeb40: fn_009aeb40(c); return true;
    case 0x9aeb54: fn_009aeb54(c); return true;
    case 0x9aeb5e: fn_009aeb5e(c); return true;
    case 0x9aeb60: fn_009aeb60(c); return true;
    case 0x9aeb74: fn_009aeb74(c); return true;
    case 0x9aeb7e: fn_009aeb7e(c); return true;
    case 0x9aeb80: fn_009aeb80(c); return true;
    case 0x9aeb94: fn_009aeb94(c); return true;
    case 0x9aeb9e: fn_009aeb9e(c); return true;
    case 0x9aeba0: fn_009aeba0(c); return true;
    case 0x9aebb4: fn_009aebb4(c); return true;
    case 0x9aebbe: fn_009aebbe(c); return true;
    case 0x9aebc0: fn_009aebc0(c); return true;
    case 0x9aebd4: fn_009aebd4(c); return true;
    case 0x9aebde: fn_009aebde(c); return true;
    case 0x9aebe0: fn_009aebe0(c); return true;
    case 0x9aebf4: fn_009aebf4(c); return true;
    case 0x9aebfe: fn_009aebfe(c); return true;
    case 0x9aec00: fn_009aec00(c); return true;
    case 0x9aec14: fn_009aec14(c); return true;
    case 0x9aec1e: fn_009aec1e(c); return true;
    case 0x9aec20: fn_009aec20(c); return true;
    case 0x9aec34: fn_009aec34(c); return true;
    case 0x9aec3e: fn_009aec3e(c); return true;
    case 0x9aec40: fn_009aec40(c); return true;
    case 0x9aec54: fn_009aec54(c); return true;
    case 0x9aec5e: fn_009aec5e(c); return true;
    case 0x9aec60: fn_009aec60(c); return true;
    case 0x9aec74: fn_009aec74(c); return true;
    case 0x9aec7e: fn_009aec7e(c); return true;
    case 0x9aec80: fn_009aec80(c); return true;
    case 0x9aec94: fn_009aec94(c); return true;
    case 0x9aec9e: fn_009aec9e(c); return true;
    case 0x9aeca0: fn_009aeca0(c); return true;
    case 0x9aecb4: fn_009aecb4(c); return true;
    case 0x9aecbe: fn_009aecbe(c); return true;
    case 0x9aecc0: fn_009aecc0(c); return true;
    case 0x9aecd4: fn_009aecd4(c); return true;
    case 0x9aecde: fn_009aecde(c); return true;
    case 0x9aece0: fn_009aece0(c); return true;
    case 0x9aecf4: fn_009aecf4(c); return true;
    case 0x9aecfe: fn_009aecfe(c); return true;
    case 0x9aed00: fn_009aed00(c); return true;
    case 0x9aed14: fn_009aed14(c); return true;
    case 0x9aed1e: fn_009aed1e(c); return true;
    case 0x9aed20: fn_009aed20(c); return true;
    case 0x9aed34: fn_009aed34(c); return true;
    case 0x9aed3e: fn_009aed3e(c); return true;
    case 0x9aed40: fn_009aed40(c); return true;
    case 0x9aed54: fn_009aed54(c); return true;
    case 0x9aed5e: fn_009aed5e(c); return true;
    case 0x9aed60: fn_009aed60(c); return true;
    case 0x9aed74: fn_009aed74(c); return true;
    case 0x9aed7e: fn_009aed7e(c); return true;
    case 0x9aed80: fn_009aed80(c); return true;
    case 0x9aed94: fn_009aed94(c); return true;
    case 0x9aed9e: fn_009aed9e(c); return true;
    case 0x9aeda0: fn_009aeda0(c); return true;
    case 0x9aedb4: fn_009aedb4(c); return true;
    case 0x9aedbe: fn_009aedbe(c); return true;
    case 0x9aedc0: fn_009aedc0(c); return true;
    case 0x9aedd4: fn_009aedd4(c); return true;
    case 0x9aedde: fn_009aedde(c); return true;
    case 0x9aede0: fn_009aede0(c); return true;
    case 0x9aedf4: fn_009aedf4(c); return true;
    case 0x9aedfe: fn_009aedfe(c); return true;
    case 0x9aee00: fn_009aee00(c); return true;
    case 0x9aee14: fn_009aee14(c); return true;
    case 0x9aee1e: fn_009aee1e(c); return true;
    case 0x9aee20: fn_009aee20(c); return true;
    case 0x9aee34: fn_009aee34(c); return true;
    case 0x9aee3e: fn_009aee3e(c); return true;
    case 0x9aee40: fn_009aee40(c); return true;
    case 0x9aee54: fn_009aee54(c); return true;
    case 0x9aee5e: fn_009aee5e(c); return true;
    case 0x9aee60: fn_009aee60(c); return true;
    case 0x9aee74: fn_009aee74(c); return true;
    case 0x9aee7e: fn_009aee7e(c); return true;
    case 0x9aee80: fn_009aee80(c); return true;
    case 0x9aee94: fn_009aee94(c); return true;
    case 0x9aee9e: fn_009aee9e(c); return true;
    case 0x9aeea0: fn_009aeea0(c); return true;
    case 0x9aeeb4: fn_009aeeb4(c); return true;
    case 0x9aeebe: fn_009aeebe(c); return true;
    case 0x9aeec0: fn_009aeec0(c); return true;
    case 0x9aeed4: fn_009aeed4(c); return true;
    case 0x9aeede: fn_009aeede(c); return true;
    case 0x9aeee0: fn_009aeee0(c); return true;
    case 0x9aeef4: fn_009aeef4(c); return true;
    case 0x9aeefe: fn_009aeefe(c); return true;
    case 0x9aef00: fn_009aef00(c); return true;
    case 0x9aef14: fn_009aef14(c); return true;
    case 0x9aef1e: fn_009aef1e(c); return true;
    case 0x9aef20: fn_009aef20(c); return true;
    case 0x9aef34: fn_009aef34(c); return true;
    case 0x9aef3e: fn_009aef3e(c); return true;
    case 0x9aef40: fn_009aef40(c); return true;
    case 0x9aef54: fn_009aef54(c); return true;
    case 0x9aef5e: fn_009aef5e(c); return true;
    case 0x9aef60: fn_009aef60(c); return true;
    case 0x9aef74: fn_009aef74(c); return true;
    case 0x9aef7e: fn_009aef7e(c); return true;
    case 0x9aef80: fn_009aef80(c); return true;
    case 0x9aef94: fn_009aef94(c); return true;
    case 0x9aef9e: fn_009aef9e(c); return true;
    case 0x9aefa0: fn_009aefa0(c); return true;
    case 0x9aefb4: fn_009aefb4(c); return true;
    case 0x9aefbe: fn_009aefbe(c); return true;
    case 0x9aefc0: fn_009aefc0(c); return true;
    case 0x9aefd4: fn_009aefd4(c); return true;
    case 0x9aefde: fn_009aefde(c); return true;
    case 0x9aefe0: fn_009aefe0(c); return true;
    case 0x9aeff4: fn_009aeff4(c); return true;
    case 0x9aeffe: fn_009aeffe(c); return true;
    case 0x9af000: fn_009af000(c); return true;
    case 0x9af014: fn_009af014(c); return true;
    case 0x9af01e: fn_009af01e(c); return true;
    case 0x9af020: fn_009af020(c); return true;
    case 0x9af034: fn_009af034(c); return true;
    case 0x9af03e: fn_009af03e(c); return true;
    case 0x9af040: fn_009af040(c); return true;
    case 0x9af054: fn_009af054(c); return true;
    case 0x9af05e: fn_009af05e(c); return true;
    case 0x9af060: fn_009af060(c); return true;
    case 0x9af074: fn_009af074(c); return true;
    case 0x9af07e: fn_009af07e(c); return true;
    case 0x9af080: fn_009af080(c); return true;
    case 0x9af094: fn_009af094(c); return true;
    case 0x9af09e: fn_009af09e(c); return true;
    case 0x9af0a0: fn_009af0a0(c); return true;
    case 0x9af0b4: fn_009af0b4(c); return true;
    case 0x9af0be: fn_009af0be(c); return true;
    case 0x9af0c0: fn_009af0c0(c); return true;
    case 0x9af0d4: fn_009af0d4(c); return true;
    case 0x9af0de: fn_009af0de(c); return true;
    case 0x9af0e0: fn_009af0e0(c); return true;
    case 0x9af0f4: fn_009af0f4(c); return true;
    case 0x9af0fe: fn_009af0fe(c); return true;
    case 0x9af100: fn_009af100(c); return true;
    case 0x9af114: fn_009af114(c); return true;
    case 0x9af11e: fn_009af11e(c); return true;
    case 0x9af120: fn_009af120(c); return true;
    case 0x9af134: fn_009af134(c); return true;
    case 0x9af13e: fn_009af13e(c); return true;
    case 0x9af140: fn_009af140(c); return true;
    case 0x9af154: fn_009af154(c); return true;
    case 0x9af15e: fn_009af15e(c); return true;
    case 0x9af160: fn_009af160(c); return true;
    case 0x9af174: fn_009af174(c); return true;
    case 0x9af17e: fn_009af17e(c); return true;
    case 0x9af180: fn_009af180(c); return true;
    case 0x9af194: fn_009af194(c); return true;
    case 0x9af19e: fn_009af19e(c); return true;
    case 0x9af1a0: fn_009af1a0(c); return true;
    case 0x9af1b4: fn_009af1b4(c); return true;
    case 0x9af1be: fn_009af1be(c); return true;
    case 0x9af1c0: fn_009af1c0(c); return true;
    case 0x9af1d4: fn_009af1d4(c); return true;
    case 0x9af1de: fn_009af1de(c); return true;
    case 0x9af1e0: fn_009af1e0(c); return true;
    case 0x9af1f4: fn_009af1f4(c); return true;
    case 0x9af1fe: fn_009af1fe(c); return true;
    case 0x9af200: fn_009af200(c); return true;
    case 0x9af214: fn_009af214(c); return true;
    case 0x9af21e: fn_009af21e(c); return true;
    case 0x9af220: fn_009af220(c); return true;
    case 0x9af234: fn_009af234(c); return true;
    case 0x9af23e: fn_009af23e(c); return true;
    case 0x9af240: fn_009af240(c); return true;
    case 0x9af254: fn_009af254(c); return true;
    case 0x9af25e: fn_009af25e(c); return true;
    case 0x9af260: fn_009af260(c); return true;
    case 0x9af274: fn_009af274(c); return true;
    case 0x9af27e: fn_009af27e(c); return true;
    case 0x9af280: fn_009af280(c); return true;
    case 0x9af294: fn_009af294(c); return true;
    case 0x9af29e: fn_009af29e(c); return true;
    case 0x9af2a0: fn_009af2a0(c); return true;
    case 0x9af2b4: fn_009af2b4(c); return true;
    case 0x9af2be: fn_009af2be(c); return true;
    case 0x9af2c0: fn_009af2c0(c); return true;
    case 0x9af2d4: fn_009af2d4(c); return true;
    case 0x9af2de: fn_009af2de(c); return true;
    case 0x9af2e0: fn_009af2e0(c); return true;
    case 0x9af2f4: fn_009af2f4(c); return true;
    case 0x9af2fe: fn_009af2fe(c); return true;
    case 0x9af300: fn_009af300(c); return true;
    case 0x9af314: fn_009af314(c); return true;
    case 0x9af31e: fn_009af31e(c); return true;
    case 0x9af320: fn_009af320(c); return true;
    case 0x9af334: fn_009af334(c); return true;
    case 0x9af33e: fn_009af33e(c); return true;
    case 0x9af340: fn_009af340(c); return true;
    case 0x9af354: fn_009af354(c); return true;
    case 0x9af35e: fn_009af35e(c); return true;
    case 0x9af360: fn_009af360(c); return true;
    case 0x9af374: fn_009af374(c); return true;
    case 0x9af37e: fn_009af37e(c); return true;
    case 0x9af380: fn_009af380(c); return true;
    case 0x9af394: fn_009af394(c); return true;
    case 0x9af39e: fn_009af39e(c); return true;
    case 0x9af3a0: fn_009af3a0(c); return true;
    case 0x9af3b4: fn_009af3b4(c); return true;
    case 0x9af3be: fn_009af3be(c); return true;
    case 0x9af3c0: fn_009af3c0(c); return true;
    case 0x9af3d4: fn_009af3d4(c); return true;
    case 0x9af3de: fn_009af3de(c); return true;
    case 0x9af3e0: fn_009af3e0(c); return true;
    case 0x9af3f4: fn_009af3f4(c); return true;
    case 0x9af3fe: fn_009af3fe(c); return true;
    case 0x9af400: fn_009af400(c); return true;
    case 0x9af414: fn_009af414(c); return true;
    case 0x9af41e: fn_009af41e(c); return true;
    case 0x9af420: fn_009af420(c); return true;
    case 0x9af434: fn_009af434(c); return true;
    case 0x9af43e: fn_009af43e(c); return true;
    case 0x9af440: fn_009af440(c); return true;
    case 0x9af454: fn_009af454(c); return true;
    case 0x9af45e: fn_009af45e(c); return true;
    case 0x9af460: fn_009af460(c); return true;
    case 0x9af474: fn_009af474(c); return true;
    case 0x9af47e: fn_009af47e(c); return true;
    case 0x9af480: fn_009af480(c); return true;
    case 0x9af494: fn_009af494(c); return true;
    case 0x9af49e: fn_009af49e(c); return true;
    case 0x9af4a0: fn_009af4a0(c); return true;
    case 0x9af4b4: fn_009af4b4(c); return true;
    case 0x9af4be: fn_009af4be(c); return true;
    case 0x9af4c0: fn_009af4c0(c); return true;
    case 0x9af4d4: fn_009af4d4(c); return true;
    case 0x9af4de: fn_009af4de(c); return true;
    case 0x9af4e0: fn_009af4e0(c); return true;
    case 0x9af4f4: fn_009af4f4(c); return true;
    case 0x9af4fe: fn_009af4fe(c); return true;
    case 0x9af500: fn_009af500(c); return true;
    case 0x9af514: fn_009af514(c); return true;
    case 0x9af51e: fn_009af51e(c); return true;
    case 0x9af520: fn_009af520(c); return true;
    case 0x9af534: fn_009af534(c); return true;
    case 0x9af53e: fn_009af53e(c); return true;
    case 0x9af540: fn_009af540(c); return true;
    case 0x9af554: fn_009af554(c); return true;
    case 0x9af55e: fn_009af55e(c); return true;
    case 0x9af560: fn_009af560(c); return true;
    case 0x9af574: fn_009af574(c); return true;
    case 0x9af57e: fn_009af57e(c); return true;
    case 0x9af580: fn_009af580(c); return true;
    case 0x9af594: fn_009af594(c); return true;
    case 0x9af59e: fn_009af59e(c); return true;
    case 0x9af5a0: fn_009af5a0(c); return true;
    case 0x9af5b4: fn_009af5b4(c); return true;
    case 0x9af5be: fn_009af5be(c); return true;
    case 0x9af5c0: fn_009af5c0(c); return true;
    case 0x9af5d4: fn_009af5d4(c); return true;
    case 0x9af5de: fn_009af5de(c); return true;
    case 0x9af5e0: fn_009af5e0(c); return true;
    case 0x9af5f4: fn_009af5f4(c); return true;
    case 0x9af5fe: fn_009af5fe(c); return true;
    case 0x9af600: fn_009af600(c); return true;
    case 0x9af614: fn_009af614(c); return true;
    case 0x9af61e: fn_009af61e(c); return true;
    case 0x9af620: fn_009af620(c); return true;
    case 0x9af634: fn_009af634(c); return true;
    case 0x9af63e: fn_009af63e(c); return true;
    case 0x9af640: fn_009af640(c); return true;
    case 0x9af654: fn_009af654(c); return true;
    case 0x9af65e: fn_009af65e(c); return true;
    case 0x9af660: fn_009af660(c); return true;
    case 0x9af674: fn_009af674(c); return true;
    case 0x9af67e: fn_009af67e(c); return true;
    case 0x9af680: fn_009af680(c); return true;
    case 0x9af694: fn_009af694(c); return true;
    case 0x9af69e: fn_009af69e(c); return true;
    case 0x9af6a0: fn_009af6a0(c); return true;
    case 0x9af6b4: fn_009af6b4(c); return true;
    case 0x9af6be: fn_009af6be(c); return true;
    case 0x9af6c0: fn_009af6c0(c); return true;
    case 0x9af6d4: fn_009af6d4(c); return true;
    case 0x9af6de: fn_009af6de(c); return true;
    case 0x9af6e0: fn_009af6e0(c); return true;
    case 0x9af6fd: fn_009af6fd(c); return true;
    case 0x9af70f: fn_009af70f(c); return true;
    case 0x9af720: fn_009af720(c); return true;
    case 0x9af722: fn_009af722(c); return true;
    case 0x9af724: fn_009af724(c); return true;
    case 0x9af738: fn_009af738(c); return true;
    case 0x9af74b: fn_009af74b(c); return true;
    case 0x9af75c: fn_009af75c(c); return true;
    case 0x9af75e: fn_009af75e(c); return true;
    case 0x9af760: fn_009af760(c); return true;
    case 0x9af770: fn_009af770(c); return true;
    case 0x9af783: fn_009af783(c); return true;
    case 0x9af794: fn_009af794(c); return true;
    case 0x9af796: fn_009af796(c); return true;
    case 0x9af798: fn_009af798(c); return true;
    case 0x9af7a8: fn_009af7a8(c); return true;
    case 0x9af7bb: fn_009af7bb(c); return true;
    case 0x9af7cc: fn_009af7cc(c); return true;
    case 0x9af7ce: fn_009af7ce(c); return true;
    case 0x9af7d0: fn_009af7d0(c); return true;
    case 0x9af7e0: fn_009af7e0(c); return true;
    case 0x9af7f4: fn_009af7f4(c); return true;
    case 0x9af805: fn_009af805(c); return true;
    case 0x9af819: fn_009af819(c); return true;
    case 0x9af830: fn_009af830(c); return true;
    case 0x9af844: fn_009af844(c); return true;
    case 0x9af84e: fn_009af84e(c); return true;
    case 0x9af850: fn_009af850(c); return true;
    case 0x9af864: fn_009af864(c); return true;
    case 0x9af86e: fn_009af86e(c); return true;
    case 0x9af870: fn_009af870(c); return true;
    case 0x9af884: fn_009af884(c); return true;
    case 0x9af88e: fn_009af88e(c); return true;
    case 0x9af890: fn_009af890(c); return true;
    case 0x9af8a4: fn_009af8a4(c); return true;
    case 0x9af8ae: fn_009af8ae(c); return true;
    case 0x9af8b0: fn_009af8b0(c); return true;
    case 0x9af8c4: fn_009af8c4(c); return true;
    case 0x9af8ce: fn_009af8ce(c); return true;
    case 0x9af8d0: fn_009af8d0(c); return true;
    case 0x9af8e4: fn_009af8e4(c); return true;
    case 0x9af8ee: fn_009af8ee(c); return true;
    case 0x9af8f0: fn_009af8f0(c); return true;
    case 0x9af904: fn_009af904(c); return true;
    case 0x9af90e: fn_009af90e(c); return true;
    case 0x9af910: fn_009af910(c); return true;
    case 0x9af924: fn_009af924(c); return true;
    case 0x9af92e: fn_009af92e(c); return true;
    case 0x9af930: fn_009af930(c); return true;
    case 0x9af944: fn_009af944(c); return true;
    case 0x9af94e: fn_009af94e(c); return true;
    case 0x9af950: fn_009af950(c); return true;
    case 0x9af964: fn_009af964(c); return true;
    case 0x9af96e: fn_009af96e(c); return true;
    case 0x9af970: fn_009af970(c); return true;
    case 0x9af984: fn_009af984(c); return true;
    case 0x9af98e: fn_009af98e(c); return true;
    case 0x9af990: fn_009af990(c); return true;
    case 0x9af9a4: fn_009af9a4(c); return true;
    case 0x9af9ae: fn_009af9ae(c); return true;
    case 0x9af9b0: fn_009af9b0(c); return true;
    case 0x9af9c4: fn_009af9c4(c); return true;
    case 0x9af9ce: fn_009af9ce(c); return true;
    case 0x9af9d0: fn_009af9d0(c); return true;
    case 0x9af9e4: fn_009af9e4(c); return true;
    case 0x9af9ee: fn_009af9ee(c); return true;
    case 0x9af9f0: fn_009af9f0(c); return true;
    case 0x9afa04: fn_009afa04(c); return true;
    case 0x9afa0e: fn_009afa0e(c); return true;
    case 0x9afa10: fn_009afa10(c); return true;
    case 0x9afa24: fn_009afa24(c); return true;
    case 0x9afa2e: fn_009afa2e(c); return true;
    case 0x9afa30: fn_009afa30(c); return true;
    case 0x9afa44: fn_009afa44(c); return true;
    case 0x9afa4e: fn_009afa4e(c); return true;
    case 0x9afa50: fn_009afa50(c); return true;
    case 0x9afa64: fn_009afa64(c); return true;
    case 0x9afa6e: fn_009afa6e(c); return true;
    case 0x9afa70: fn_009afa70(c); return true;
    case 0x9afa84: fn_009afa84(c); return true;
    case 0x9afa8e: fn_009afa8e(c); return true;
    case 0x9afa90: fn_009afa90(c); return true;
    case 0x9afaa4: fn_009afaa4(c); return true;
    case 0x9afaae: fn_009afaae(c); return true;
    case 0x9afab0: fn_009afab0(c); return true;
    case 0x9afac1: fn_009afac1(c); return true;
    case 0x9afacb: fn_009afacb(c); return true;
    case 0x9afad0: fn_009afad0(c); return true;
    case 0x9afae1: fn_009afae1(c); return true;
    case 0x9afaeb: fn_009afaeb(c); return true;
    case 0x9afaf0: fn_009afaf0(c); return true;
    case 0x9afb01: fn_009afb01(c); return true;
    case 0x9afb0b: fn_009afb0b(c); return true;
    case 0x9afb10: fn_009afb10(c); return true;
    case 0x9afb24: fn_009afb24(c); return true;
    case 0x9afb2e: fn_009afb2e(c); return true;
    case 0x9afb30: fn_009afb30(c); return true;
    case 0x9afb44: fn_009afb44(c); return true;
    case 0x9afb4e: fn_009afb4e(c); return true;
    case 0x9afb50: fn_009afb50(c); return true;
    case 0x9afb64: fn_009afb64(c); return true;
    case 0x9afb6e: fn_009afb6e(c); return true;
    case 0x9afb70: fn_009afb70(c); return true;
    case 0x9afb84: fn_009afb84(c); return true;
    case 0x9afb8e: fn_009afb8e(c); return true;
    case 0x9afb90: fn_009afb90(c); return true;
    case 0x9afba4: fn_009afba4(c); return true;
    case 0x9afbae: fn_009afbae(c); return true;
    case 0x9afbb0: fn_009afbb0(c); return true;
    case 0x9afbc4: fn_009afbc4(c); return true;
    case 0x9afbce: fn_009afbce(c); return true;
    case 0x9afbd0: fn_009afbd0(c); return true;
    case 0x9afbe4: fn_009afbe4(c); return true;
    case 0x9afbee: fn_009afbee(c); return true;
    case 0x9afbf0: fn_009afbf0(c); return true;
    case 0x9afc04: fn_009afc04(c); return true;
    case 0x9afc0e: fn_009afc0e(c); return true;
    case 0x9afc10: fn_009afc10(c); return true;
    case 0x9afc24: fn_009afc24(c); return true;
    case 0x9afc2e: fn_009afc2e(c); return true;
    case 0x9afc30: fn_009afc30(c); return true;
    case 0x9afc44: fn_009afc44(c); return true;
    case 0x9afc4e: fn_009afc4e(c); return true;
    case 0x9afc50: fn_009afc50(c); return true;
    case 0x9afc64: fn_009afc64(c); return true;
    case 0x9afc6e: fn_009afc6e(c); return true;
    case 0x9afc70: fn_009afc70(c); return true;
    case 0x9afc84: fn_009afc84(c); return true;
    case 0x9afc8e: fn_009afc8e(c); return true;
    case 0x9afc90: fn_009afc90(c); return true;
    case 0x9afca4: fn_009afca4(c); return true;
    case 0x9afcae: fn_009afcae(c); return true;
    case 0x9afcb0: fn_009afcb0(c); return true;
    case 0x9afcc4: fn_009afcc4(c); return true;
    case 0x9afcce: fn_009afcce(c); return true;
    case 0x9afcd0: fn_009afcd0(c); return true;
    case 0x9afce4: fn_009afce4(c); return true;
    case 0x9afcee: fn_009afcee(c); return true;
    case 0x9afcf0: fn_009afcf0(c); return true;
    case 0x9afd04: fn_009afd04(c); return true;
    case 0x9afd0e: fn_009afd0e(c); return true;
    case 0x9afd10: fn_009afd10(c); return true;
    case 0x9afd24: fn_009afd24(c); return true;
    case 0x9afd2e: fn_009afd2e(c); return true;
    case 0x9afd30: fn_009afd30(c); return true;
    case 0x9afd44: fn_009afd44(c); return true;
    case 0x9afd4e: fn_009afd4e(c); return true;
    case 0x9afd50: fn_009afd50(c); return true;
    case 0x9afd64: fn_009afd64(c); return true;
    case 0x9afd6e: fn_009afd6e(c); return true;
    case 0x9afd70: fn_009afd70(c); return true;
    case 0x9afd84: fn_009afd84(c); return true;
    case 0x9afd8e: fn_009afd8e(c); return true;
    case 0x9afd90: fn_009afd90(c); return true;
    case 0x9afda4: fn_009afda4(c); return true;
    case 0x9afdae: fn_009afdae(c); return true;
    case 0x9afdb0: fn_009afdb0(c); return true;
    case 0x9afdc4: fn_009afdc4(c); return true;
    case 0x9afdce: fn_009afdce(c); return true;
    case 0x9afdd0: fn_009afdd0(c); return true;
    case 0x9afde4: fn_009afde4(c); return true;
    case 0x9afdee: fn_009afdee(c); return true;
    case 0x9afdf0: fn_009afdf0(c); return true;
    case 0x9afe04: fn_009afe04(c); return true;
    case 0x9afe0e: fn_009afe0e(c); return true;
    case 0x9afe10: fn_009afe10(c); return true;
    case 0x9afe24: fn_009afe24(c); return true;
    case 0x9afe2e: fn_009afe2e(c); return true;
    case 0x9afe30: fn_009afe30(c); return true;
    case 0x9afe44: fn_009afe44(c); return true;
    case 0x9afe4e: fn_009afe4e(c); return true;
    case 0x9afe50: fn_009afe50(c); return true;
    case 0x9afe64: fn_009afe64(c); return true;
    case 0x9afe6e: fn_009afe6e(c); return true;
    case 0x9afe70: fn_009afe70(c); return true;
    case 0x9afe84: fn_009afe84(c); return true;
    case 0x9afe8e: fn_009afe8e(c); return true;
    case 0x9afe90: fn_009afe90(c); return true;
    case 0x9afea4: fn_009afea4(c); return true;
    case 0x9afeae: fn_009afeae(c); return true;
    case 0x9afeb0: fn_009afeb0(c); return true;
    case 0x9afec4: fn_009afec4(c); return true;
    case 0x9afece: fn_009afece(c); return true;
    case 0x9afed0: fn_009afed0(c); return true;
    case 0x9afee4: fn_009afee4(c); return true;
    case 0x9afeee: fn_009afeee(c); return true;
    case 0x9afef0: fn_009afef0(c); return true;
    case 0x9aff04: fn_009aff04(c); return true;
    case 0x9aff0e: fn_009aff0e(c); return true;
    case 0x9aff10: fn_009aff10(c); return true;
    case 0x9aff24: fn_009aff24(c); return true;
    case 0x9aff2e: fn_009aff2e(c); return true;
    case 0x9aff30: fn_009aff30(c); return true;
    case 0x9aff44: fn_009aff44(c); return true;
    case 0x9aff4e: fn_009aff4e(c); return true;
    case 0x9aff50: fn_009aff50(c); return true;
    case 0x9aff64: fn_009aff64(c); return true;
    case 0x9aff6e: fn_009aff6e(c); return true;
    case 0x9aff70: fn_009aff70(c); return true;
    case 0x9aff84: fn_009aff84(c); return true;
    case 0x9aff8e: fn_009aff8e(c); return true;
    case 0x9aff90: fn_009aff90(c); return true;
    case 0x9affa4: fn_009affa4(c); return true;
    case 0x9affae: fn_009affae(c); return true;
    case 0x9affb0: fn_009affb0(c); return true;
    case 0x9affc4: fn_009affc4(c); return true;
    case 0x9affce: fn_009affce(c); return true;
    case 0x9affd0: fn_009affd0(c); return true;
    case 0x9affe4: fn_009affe4(c); return true;
    case 0x9affee: fn_009affee(c); return true;
    case 0x9afff0: fn_009afff0(c); return true;
    default: return false;
    }
}
