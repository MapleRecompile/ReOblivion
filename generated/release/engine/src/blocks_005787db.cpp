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
__attribute__((noinline)) void fn_009787db(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7e3a0u;  /* 009787db MOV EAX,0xa7e3a0 */
    c->eip = 0x9787e0u; recomp_jump(c, 0x96059du); return;  /* 009787e0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009787f8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7e3c4u;  /* 009787f8 MOV EAX,0xa7e3c4 */
    c->eip = 0x9787fdu; recomp_jump(c, 0x96059du); return;  /* 009787fd JMP 0x96059d */
}
__attribute__((noinline)) void fn_00978831(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7e3f0u;  /* 00978831 MOV EAX,0xa7e3f0 */
    c->eip = 0x978836u; recomp_jump(c, 0x96059du); return;  /* 00978836 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00978861(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7e440u;  /* 00978861 MOV EAX,0xa7e440 */
    c->eip = 0x978866u; recomp_jump(c, 0x96059du); return;  /* 00978866 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00978878(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7e464u;  /* 00978878 MOV EAX,0xa7e464 */
    c->eip = 0x97887du; recomp_jump(c, 0x96059du); return;  /* 0097887d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097889b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7e414u;  /* 0097889b MOV EAX,0xa7e414 */
    c->eip = 0x9788a0u; recomp_jump(c, 0x96059du); return;  /* 009788a0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009788bb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7e488u;  /* 009788bb MOV EAX,0xa7e488 */
    c->eip = 0x9788c0u; recomp_jump(c, 0x96059du); return;  /* 009788c0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009788e9(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7e4acu;  /* 009788e9 MOV EAX,0xa7e4ac */
    c->eip = 0x9788eeu; recomp_jump(c, 0x96059du); return;  /* 009788ee JMP 0x96059d */
}
__attribute__((noinline)) void fn_00978908(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7e4d0u;  /* 00978908 MOV EAX,0xa7e4d0 */
    c->eip = 0x97890du; recomp_jump(c, 0x96059du); return;  /* 0097890d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00978946(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7e50cu;  /* 00978946 MOV EAX,0xa7e50c */
    c->eip = 0x97894bu; recomp_jump(c, 0x96059du); return;  /* 0097894b JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097895b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7e530u;  /* 0097895b MOV EAX,0xa7e530 */
    c->eip = 0x978960u; recomp_jump(c, 0x96059du); return;  /* 00978960 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097897b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7e554u;  /* 0097897b MOV EAX,0xa7e554 */
    c->eip = 0x978980u; recomp_jump(c, 0x96059du); return;  /* 00978980 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00978998(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7e578u;  /* 00978998 MOV EAX,0xa7e578 */
    c->eip = 0x97899du; recomp_jump(c, 0x96059du); return;  /* 0097899d JMP 0x96059d */
}
__attribute__((noinline)) void fn_009789b8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7e59cu;  /* 009789b8 MOV EAX,0xa7e59c */
    c->eip = 0x9789bdu; recomp_jump(c, 0x96059du); return;  /* 009789bd JMP 0x96059d */
}
__attribute__((noinline)) void fn_009789d8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7e5c0u;  /* 009789d8 MOV EAX,0xa7e5c0 */
    c->eip = 0x9789ddu; recomp_jump(c, 0x96059du); return;  /* 009789dd JMP 0x96059d */
}
__attribute__((noinline)) void fn_009789fb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7e5e4u;  /* 009789fb MOV EAX,0xa7e5e4 */
    c->eip = 0x978a00u; recomp_jump(c, 0x96059du); return;  /* 00978a00 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00978a18(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7e608u;  /* 00978a18 MOV EAX,0xa7e608 */
    c->eip = 0x978a1du; recomp_jump(c, 0x96059du); return;  /* 00978a1d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00978a38(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7e62cu;  /* 00978a38 MOV EAX,0xa7e62c */
    c->eip = 0x978a3du; recomp_jump(c, 0x96059du); return;  /* 00978a3d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00978a58(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7e650u;  /* 00978a58 MOV EAX,0xa7e650 */
    c->eip = 0x978a5du; recomp_jump(c, 0x96059du); return;  /* 00978a5d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00978a86(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7e67cu;  /* 00978a86 MOV EAX,0xa7e67c */
    c->eip = 0x978a8bu; recomp_jump(c, 0x96059du); return;  /* 00978a8b JMP 0x96059d */
}
__attribute__((noinline)) void fn_00978aae(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7e6b0u;  /* 00978aae MOV EAX,0xa7e6b0 */
    c->eip = 0x978ab3u; recomp_jump(c, 0x96059du); return;  /* 00978ab3 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00978ac8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7e6d4u;  /* 00978ac8 MOV EAX,0xa7e6d4 */
    c->eip = 0x978acdu; recomp_jump(c, 0x96059du); return;  /* 00978acd JMP 0x96059d */
}
__attribute__((noinline)) void fn_00978af3(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7e700u;  /* 00978af3 MOV EAX,0xa7e700 */
    c->eip = 0x978af8u; recomp_jump(c, 0x96059du); return;  /* 00978af8 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00978b08(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7e724u;  /* 00978b08 MOV EAX,0xa7e724 */
    c->eip = 0x978b0du; recomp_jump(c, 0x96059du); return;  /* 00978b0d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00978b2b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7e748u;  /* 00978b2b MOV EAX,0xa7e748 */
    c->eip = 0x978b30u; recomp_jump(c, 0x96059du); return;  /* 00978b30 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00978b53(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7e774u;  /* 00978b53 MOV EAX,0xa7e774 */
    c->eip = 0x978b58u; recomp_jump(c, 0x96059du); return;  /* 00978b58 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00978b68(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7e798u;  /* 00978b68 MOV EAX,0xa7e798 */
    c->eip = 0x978b6du; recomp_jump(c, 0x96059du); return;  /* 00978b6d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00978b8b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7e7bcu;  /* 00978b8b MOV EAX,0xa7e7bc */
    c->eip = 0x978b90u; recomp_jump(c, 0x96059du); return;  /* 00978b90 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00978bab(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7e7e0u;  /* 00978bab MOV EAX,0xa7e7e0 */
    c->eip = 0x978bb0u; recomp_jump(c, 0x96059du); return;  /* 00978bb0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00978bd3(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7e80cu;  /* 00978bd3 MOV EAX,0xa7e80c */
    c->eip = 0x978bd8u; recomp_jump(c, 0x96059du); return;  /* 00978bd8 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00978be8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7e830u;  /* 00978be8 MOV EAX,0xa7e830 */
    c->eip = 0x978bedu; recomp_jump(c, 0x96059du); return;  /* 00978bed JMP 0x96059d */
}
__attribute__((noinline)) void fn_00978c0b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7e854u;  /* 00978c0b MOV EAX,0xa7e854 */
    c->eip = 0x978c10u; recomp_jump(c, 0x96059du); return;  /* 00978c10 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00978c2b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7e878u;  /* 00978c2b MOV EAX,0xa7e878 */
    c->eip = 0x978c30u; recomp_jump(c, 0x96059du); return;  /* 00978c30 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00978c48(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7e89cu;  /* 00978c48 MOV EAX,0xa7e89c */
    c->eip = 0x978c4du; recomp_jump(c, 0x96059du); return;  /* 00978c4d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00978c76(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7e8c8u;  /* 00978c76 MOV EAX,0xa7e8c8 */
    c->eip = 0x978c7bu; recomp_jump(c, 0x96059du); return;  /* 00978c7b JMP 0x96059d */
}
__attribute__((noinline)) void fn_00978c93(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7e8f4u;  /* 00978c93 MOV EAX,0xa7e8f4 */
    c->eip = 0x978c98u; recomp_jump(c, 0x96059du); return;  /* 00978c98 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00978cb3(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7e920u;  /* 00978cb3 MOV EAX,0xa7e920 */
    c->eip = 0x978cb8u; recomp_jump(c, 0x96059du); return;  /* 00978cb8 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00978ccb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7e944u;  /* 00978ccb MOV EAX,0xa7e944 */
    c->eip = 0x978cd0u; recomp_jump(c, 0x96059du); return;  /* 00978cd0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00978ce8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7e968u;  /* 00978ce8 MOV EAX,0xa7e968 */
    c->eip = 0x978cedu; recomp_jump(c, 0x96059du); return;  /* 00978ced JMP 0x96059d */
}
__attribute__((noinline)) void fn_00978d37(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7e9acu;  /* 00978d37 MOV EAX,0xa7e9ac */
    c->eip = 0x978d3cu; recomp_jump(c, 0x96059du); return;  /* 00978d3c JMP 0x96059d */
}
__attribute__((noinline)) void fn_00978d63(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7e9d8u;  /* 00978d63 MOV EAX,0xa7e9d8 */
    c->eip = 0x978d68u; recomp_jump(c, 0x96059du); return;  /* 00978d68 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00978d8b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7ea0cu;  /* 00978d8b MOV EAX,0xa7ea0c */
    c->eip = 0x978d90u; recomp_jump(c, 0x96059du); return;  /* 00978d90 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00978da8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7ea30u;  /* 00978da8 MOV EAX,0xa7ea30 */
    c->eip = 0x978dadu; recomp_jump(c, 0x96059du); return;  /* 00978dad JMP 0x96059d */
}
__attribute__((noinline)) void fn_00978dcb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7ea54u;  /* 00978dcb MOV EAX,0xa7ea54 */
    c->eip = 0x978dd0u; recomp_jump(c, 0x96059du); return;  /* 00978dd0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00978e00(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7ea90u;  /* 00978e00 MOV EAX,0xa7ea90 */
    c->eip = 0x978e05u; recomp_jump(c, 0x96059du); return;  /* 00978e05 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00978e18(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7eab4u;  /* 00978e18 MOV EAX,0xa7eab4 */
    c->eip = 0x978e1du; recomp_jump(c, 0x96059du); return;  /* 00978e1d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00978e3b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7ead8u;  /* 00978e3b MOV EAX,0xa7ead8 */
    c->eip = 0x978e40u; recomp_jump(c, 0x96059du); return;  /* 00978e40 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00978e5b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7eafcu;  /* 00978e5b MOV EAX,0xa7eafc */
    c->eip = 0x978e60u; recomp_jump(c, 0x96059du); return;  /* 00978e60 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00978e78(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7eb20u;  /* 00978e78 MOV EAX,0xa7eb20 */
    c->eip = 0x978e7du; recomp_jump(c, 0x96059du); return;  /* 00978e7d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00978ea3(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7eb4cu;  /* 00978ea3 MOV EAX,0xa7eb4c */
    c->eip = 0x978ea8u; recomp_jump(c, 0x96059du); return;  /* 00978ea8 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00978ebb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7eb70u;  /* 00978ebb MOV EAX,0xa7eb70 */
    c->eip = 0x978ec0u; recomp_jump(c, 0x96059du); return;  /* 00978ec0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00978edb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7eb94u;  /* 00978edb MOV EAX,0xa7eb94 */
    c->eip = 0x978ee0u; recomp_jump(c, 0x96059du); return;  /* 00978ee0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00978efb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7ebb8u;  /* 00978efb MOV EAX,0xa7ebb8 */
    c->eip = 0x978f00u; recomp_jump(c, 0x96059du); return;  /* 00978f00 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00978f26(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7ec08u;  /* 00978f26 MOV EAX,0xa7ec08 */
    c->eip = 0x978f2bu; recomp_jump(c, 0x96059du); return;  /* 00978f2b JMP 0x96059d */
}
__attribute__((noinline)) void fn_00978f3b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7ebdcu;  /* 00978f3b MOV EAX,0xa7ebdc */
    c->eip = 0x978f40u; recomp_jump(c, 0x96059du); return;  /* 00978f40 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00978f58(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7ec2cu;  /* 00978f58 MOV EAX,0xa7ec2c */
    c->eip = 0x978f5du; recomp_jump(c, 0x96059du); return;  /* 00978f5d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00978f86(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7ec58u;  /* 00978f86 MOV EAX,0xa7ec58 */
    c->eip = 0x978f8bu; recomp_jump(c, 0x96059du); return;  /* 00978f8b JMP 0x96059d */
}
__attribute__((noinline)) void fn_00978f98(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7ec7cu;  /* 00978f98 MOV EAX,0xa7ec7c */
    c->eip = 0x978f9du; recomp_jump(c, 0x96059du); return;  /* 00978f9d JMP 0x96059d */
}
__attribute__((noinline)) void fn_009790a2(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7ecd0u;  /* 009790a2 MOV EAX,0xa7ecd0 */
    c->eip = 0x9790a7u; recomp_jump(c, 0x96059du); return;  /* 009790a7 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009790b8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7ecf4u;  /* 009790b8 MOV EAX,0xa7ecf4 */
    c->eip = 0x9790bdu; recomp_jump(c, 0x96059du); return;  /* 009790bd JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097911a(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7ed48u;  /* 0097911a MOV EAX,0xa7ed48 */
    c->eip = 0x97911fu; recomp_jump(c, 0x96059du); return;  /* 0097911f JMP 0x96059d */
}
__attribute__((noinline)) void fn_00979138(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7ed6cu;  /* 00979138 MOV EAX,0xa7ed6c */
    c->eip = 0x97913du; recomp_jump(c, 0x96059du); return;  /* 0097913d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00979174(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7eda0u;  /* 00979174 MOV EAX,0xa7eda0 */
    c->eip = 0x979179u; recomp_jump(c, 0x96059du); return;  /* 00979179 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097918b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7edc4u;  /* 0097918b MOV EAX,0xa7edc4 */
    c->eip = 0x979190u; recomp_jump(c, 0x96059du); return;  /* 00979190 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009791ab(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7ede8u;  /* 009791ab MOV EAX,0xa7ede8 */
    c->eip = 0x9791b0u; recomp_jump(c, 0x96059du); return;  /* 009791b0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009791e7(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7ee0cu;  /* 009791e7 MOV EAX,0xa7ee0c */
    c->eip = 0x9791ecu; recomp_jump(c, 0x96059du); return;  /* 009791ec JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097921e(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7ee40u;  /* 0097921e MOV EAX,0xa7ee40 */
    c->eip = 0x979223u; recomp_jump(c, 0x96059du); return;  /* 00979223 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00979238(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7ee64u;  /* 00979238 MOV EAX,0xa7ee64 */
    c->eip = 0x97923du; recomp_jump(c, 0x96059du); return;  /* 0097923d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00979263(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7ee90u;  /* 00979263 MOV EAX,0xa7ee90 */
    c->eip = 0x979268u; recomp_jump(c, 0x96059du); return;  /* 00979268 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097929f(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7eebcu;  /* 0097929f MOV EAX,0xa7eebc */
    c->eip = 0x9792a4u; recomp_jump(c, 0x96059du); return;  /* 009792a4 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009792b8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7eee0u;  /* 009792b8 MOV EAX,0xa7eee0 */
    c->eip = 0x9792bdu; recomp_jump(c, 0x96059du); return;  /* 009792bd JMP 0x96059d */
}
__attribute__((noinline)) void fn_009792ff(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7ef0cu;  /* 009792ff MOV EAX,0xa7ef0c */
    c->eip = 0x979304u; recomp_jump(c, 0x96059du); return;  /* 00979304 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00979323(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7ef38u;  /* 00979323 MOV EAX,0xa7ef38 */
    c->eip = 0x979328u; recomp_jump(c, 0x96059du); return;  /* 00979328 JMP 0x96059d */
}
bool unit_009787db(X86* c, uint32_t va) {
    switch (va) {
    case 0x9787db: fn_009787db(c); return true;
    case 0x9787f8: fn_009787f8(c); return true;
    case 0x978831: fn_00978831(c); return true;
    case 0x978861: fn_00978861(c); return true;
    case 0x978878: fn_00978878(c); return true;
    case 0x97889b: fn_0097889b(c); return true;
    case 0x9788bb: fn_009788bb(c); return true;
    case 0x9788e9: fn_009788e9(c); return true;
    case 0x978908: fn_00978908(c); return true;
    case 0x978946: fn_00978946(c); return true;
    case 0x97895b: fn_0097895b(c); return true;
    case 0x97897b: fn_0097897b(c); return true;
    case 0x978998: fn_00978998(c); return true;
    case 0x9789b8: fn_009789b8(c); return true;
    case 0x9789d8: fn_009789d8(c); return true;
    case 0x9789fb: fn_009789fb(c); return true;
    case 0x978a18: fn_00978a18(c); return true;
    case 0x978a38: fn_00978a38(c); return true;
    case 0x978a58: fn_00978a58(c); return true;
    case 0x978a86: fn_00978a86(c); return true;
    case 0x978aae: fn_00978aae(c); return true;
    case 0x978ac8: fn_00978ac8(c); return true;
    case 0x978af3: fn_00978af3(c); return true;
    case 0x978b08: fn_00978b08(c); return true;
    case 0x978b2b: fn_00978b2b(c); return true;
    case 0x978b53: fn_00978b53(c); return true;
    case 0x978b68: fn_00978b68(c); return true;
    case 0x978b8b: fn_00978b8b(c); return true;
    case 0x978bab: fn_00978bab(c); return true;
    case 0x978bd3: fn_00978bd3(c); return true;
    case 0x978be8: fn_00978be8(c); return true;
    case 0x978c0b: fn_00978c0b(c); return true;
    case 0x978c2b: fn_00978c2b(c); return true;
    case 0x978c48: fn_00978c48(c); return true;
    case 0x978c76: fn_00978c76(c); return true;
    case 0x978c93: fn_00978c93(c); return true;
    case 0x978cb3: fn_00978cb3(c); return true;
    case 0x978ccb: fn_00978ccb(c); return true;
    case 0x978ce8: fn_00978ce8(c); return true;
    case 0x978d37: fn_00978d37(c); return true;
    case 0x978d63: fn_00978d63(c); return true;
    case 0x978d8b: fn_00978d8b(c); return true;
    case 0x978da8: fn_00978da8(c); return true;
    case 0x978dcb: fn_00978dcb(c); return true;
    case 0x978e00: fn_00978e00(c); return true;
    case 0x978e18: fn_00978e18(c); return true;
    case 0x978e3b: fn_00978e3b(c); return true;
    case 0x978e5b: fn_00978e5b(c); return true;
    case 0x978e78: fn_00978e78(c); return true;
    case 0x978ea3: fn_00978ea3(c); return true;
    case 0x978ebb: fn_00978ebb(c); return true;
    case 0x978edb: fn_00978edb(c); return true;
    case 0x978efb: fn_00978efb(c); return true;
    case 0x978f26: fn_00978f26(c); return true;
    case 0x978f3b: fn_00978f3b(c); return true;
    case 0x978f58: fn_00978f58(c); return true;
    case 0x978f86: fn_00978f86(c); return true;
    case 0x978f98: fn_00978f98(c); return true;
    case 0x9790a2: fn_009790a2(c); return true;
    case 0x9790b8: fn_009790b8(c); return true;
    case 0x97911a: fn_0097911a(c); return true;
    case 0x979138: fn_00979138(c); return true;
    case 0x979174: fn_00979174(c); return true;
    case 0x97918b: fn_0097918b(c); return true;
    case 0x9791ab: fn_009791ab(c); return true;
    case 0x9791e7: fn_009791e7(c); return true;
    case 0x97921e: fn_0097921e(c); return true;
    case 0x979238: fn_00979238(c); return true;
    case 0x979263: fn_00979263(c); return true;
    case 0x97929f: fn_0097929f(c); return true;
    case 0x9792b8: fn_009792b8(c); return true;
    case 0x9792ff: fn_009792ff(c); return true;
    case 0x979323: fn_00979323(c); return true;
    default: return false;
    }
}
