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
__attribute__((noinline)) void fn_00979343(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7ef64u;  /* 00979343 MOV EAX,0xa7ef64 */
    c->eip = 0x979348u; recomp_jump(c, 0x96059du); return;  /* 00979348 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097937f(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7ef90u;  /* 0097937f MOV EAX,0xa7ef90 */
    c->eip = 0x979384u; recomp_jump(c, 0x96059du); return;  /* 00979384 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009793a3(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7efbcu;  /* 009793a3 MOV EAX,0xa7efbc */
    c->eip = 0x9793a8u; recomp_jump(c, 0x96059du); return;  /* 009793a8 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009793c3(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7efe8u;  /* 009793c3 MOV EAX,0xa7efe8 */
    c->eip = 0x9793c8u; recomp_jump(c, 0x96059du); return;  /* 009793c8 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009793ff(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7f014u;  /* 009793ff MOV EAX,0xa7f014 */
    c->eip = 0x979404u; recomp_jump(c, 0x96059du); return;  /* 00979404 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00979426(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7f040u;  /* 00979426 MOV EAX,0xa7f040 */
    c->eip = 0x97942bu; recomp_jump(c, 0x96059du); return;  /* 0097942b JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097943e(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7f064u;  /* 0097943e MOV EAX,0xa7f064 */
    c->eip = 0x979443u; recomp_jump(c, 0x96059du); return;  /* 00979443 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00979458(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7f088u;  /* 00979458 MOV EAX,0xa7f088 */
    c->eip = 0x97945du; recomp_jump(c, 0x96059du); return;  /* 0097945d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097953b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7f0d4u;  /* 0097953b MOV EAX,0xa7f0d4 */
    c->eip = 0x979540u; recomp_jump(c, 0x96059du); return;  /* 00979540 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00979560(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7f100u;  /* 00979560 MOV EAX,0xa7f100 */
    c->eip = 0x979565u; recomp_jump(c, 0x96059du); return;  /* 00979565 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009795af(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7f14cu;  /* 009795af MOV EAX,0xa7f14c */
    c->eip = 0x9795b4u; recomp_jump(c, 0x96059du); return;  /* 009795b4 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009795c8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7f170u;  /* 009795c8 MOV EAX,0xa7f170 */
    c->eip = 0x9795cdu; recomp_jump(c, 0x96059du); return;  /* 009795cd JMP 0x96059d */
}
__attribute__((noinline)) void fn_009795eb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7f194u;  /* 009795eb MOV EAX,0xa7f194 */
    c->eip = 0x9795f0u; recomp_jump(c, 0x96059du); return;  /* 009795f0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00979608(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7f1b8u;  /* 00979608 MOV EAX,0xa7f1b8 */
    c->eip = 0x97960du; recomp_jump(c, 0x96059du); return;  /* 0097960d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00979652(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7f1f4u;  /* 00979652 MOV EAX,0xa7f1f4 */
    c->eip = 0x979657u; recomp_jump(c, 0x96059du); return;  /* 00979657 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009796b6(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7f228u;  /* 009796b6 MOV EAX,0xa7f228 */
    c->eip = 0x9796bbu; recomp_jump(c, 0x96059du); return;  /* 009796bb JMP 0x96059d */
}
__attribute__((noinline)) void fn_009796de(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7f25cu;  /* 009796de MOV EAX,0xa7f25c */
    c->eip = 0x9796e3u; recomp_jump(c, 0x96059du); return;  /* 009796e3 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009796f8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7f280u;  /* 009796f8 MOV EAX,0xa7f280 */
    c->eip = 0x9796fdu; recomp_jump(c, 0x96059du); return;  /* 009796fd JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097973f(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7f2acu;  /* 0097973f MOV EAX,0xa7f2ac */
    c->eip = 0x979744u; recomp_jump(c, 0x96059du); return;  /* 00979744 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00979842(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7f300u;  /* 00979842 MOV EAX,0xa7f300 */
    c->eip = 0x979847u; recomp_jump(c, 0x96059du); return;  /* 00979847 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097989a(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7f354u;  /* 0097989a MOV EAX,0xa7f354 */
    c->eip = 0x97989fu; recomp_jump(c, 0x96059du); return;  /* 0097989f JMP 0x96059d */
}
__attribute__((noinline)) void fn_009798dc(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7f380u;  /* 009798dc MOV EAX,0xa7f380 */
    c->eip = 0x9798e1u; recomp_jump(c, 0x96059du); return;  /* 009798e1 JMP 0x96059d */
}
__attribute__((noinline)) void fn_009799bb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7f3ccu;  /* 009799bb MOV EAX,0xa7f3cc */
    c->eip = 0x9799c0u; recomp_jump(c, 0x96059du); return;  /* 009799c0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00979a0f(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7f418u;  /* 00979a0f MOV EAX,0xa7f418 */
    c->eip = 0x979a14u; recomp_jump(c, 0x96059du); return;  /* 00979a14 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00979aeb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7f464u;  /* 00979aeb MOV EAX,0xa7f464 */
    c->eip = 0x979af0u; recomp_jump(c, 0x96059du); return;  /* 00979af0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00979b3f(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7f4b0u;  /* 00979b3f MOV EAX,0xa7f4b0 */
    c->eip = 0x979b44u; recomp_jump(c, 0x96059du); return;  /* 00979b44 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00979bf4(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7f4f4u;  /* 00979bf4 MOV EAX,0xa7f4f4 */
    c->eip = 0x979bf9u; recomp_jump(c, 0x96059du); return;  /* 00979bf9 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00979c34(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7f538u;  /* 00979c34 MOV EAX,0xa7f538 */
    c->eip = 0x979c39u; recomp_jump(c, 0x96059du); return;  /* 00979c39 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00979ce4(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7f57cu;  /* 00979ce4 MOV EAX,0xa7f57c */
    c->eip = 0x979ce9u; recomp_jump(c, 0x96059du); return;  /* 00979ce9 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00979d24(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7f5c0u;  /* 00979d24 MOV EAX,0xa7f5c0 */
    c->eip = 0x979d29u; recomp_jump(c, 0x96059du); return;  /* 00979d29 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00979d46(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7f5ecu;  /* 00979d46 MOV EAX,0xa7f5ec */
    c->eip = 0x979d4bu; recomp_jump(c, 0x96059du); return;  /* 00979d4b JMP 0x96059d */
}
__attribute__((noinline)) void fn_00979d58(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7f610u;  /* 00979d58 MOV EAX,0xa7f610 */
    c->eip = 0x979d5du; recomp_jump(c, 0x96059du); return;  /* 00979d5d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00979d78(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7f634u;  /* 00979d78 MOV EAX,0xa7f634 */
    c->eip = 0x979d7du; recomp_jump(c, 0x96059du); return;  /* 00979d7d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00979de6(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7f668u;  /* 00979de6 MOV EAX,0xa7f668 */
    c->eip = 0x979debu; recomp_jump(c, 0x96059du); return;  /* 00979deb JMP 0x96059d */
}
__attribute__((noinline)) void fn_00979e00(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7f694u;  /* 00979e00 MOV EAX,0xa7f694 */
    c->eip = 0x979e05u; recomp_jump(c, 0x96059du); return;  /* 00979e05 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00979e2e(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7f6c8u;  /* 00979e2e MOV EAX,0xa7f6c8 */
    c->eip = 0x979e33u; recomp_jump(c, 0x96059du); return;  /* 00979e33 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00979f0b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7f714u;  /* 00979f0b MOV EAX,0xa7f714 */
    c->eip = 0x979f10u; recomp_jump(c, 0x96059du); return;  /* 00979f10 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00979f5f(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7f760u;  /* 00979f5f MOV EAX,0xa7f760 */
    c->eip = 0x979f64u; recomp_jump(c, 0x96059du); return;  /* 00979f64 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00979f78(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7f784u;  /* 00979f78 MOV EAX,0xa7f784 */
    c->eip = 0x979f7du; recomp_jump(c, 0x96059du); return;  /* 00979f7d JMP 0x96059d */
}
__attribute__((noinline)) void fn_00979fbf(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7f7b0u;  /* 00979fbf MOV EAX,0xa7f7b0 */
    c->eip = 0x979fc4u; recomp_jump(c, 0x96059du); return;  /* 00979fc4 JMP 0x96059d */
}
__attribute__((noinline)) void fn_00979fee(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7f7e4u;  /* 00979fee MOV EAX,0xa7f7e4 */
    c->eip = 0x979ff3u; recomp_jump(c, 0x96059du); return;  /* 00979ff3 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097a061(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7f820u;  /* 0097a061 MOV EAX,0xa7f820 */
    c->eip = 0x97a066u; recomp_jump(c, 0x96059du); return;  /* 0097a066 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097a094(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7f84cu;  /* 0097a094 MOV EAX,0xa7f84c */
    c->eip = 0x97a099u; recomp_jump(c, 0x96059du); return;  /* 0097a099 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097a102(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7f8a0u;  /* 0097a102 MOV EAX,0xa7f8a0 */
    c->eip = 0x97a107u; recomp_jump(c, 0x96059du); return;  /* 0097a107 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097a22d(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7f8fcu;  /* 0097a22d MOV EAX,0xa7f8fc */
    c->eip = 0x97a232u; recomp_jump(c, 0x96059du); return;  /* 0097a232 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097a29b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7f958u;  /* 0097a29b MOV EAX,0xa7f958 */
    c->eip = 0x97a2a0u; recomp_jump(c, 0x96059du); return;  /* 0097a2a0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097a2c3(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7f984u;  /* 0097a2c3 MOV EAX,0xa7f984 */
    c->eip = 0x97a2c8u; recomp_jump(c, 0x96059du); return;  /* 0097a2c8 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097a2ff(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7f9b0u;  /* 0097a2ff MOV EAX,0xa7f9b0 */
    c->eip = 0x97a304u; recomp_jump(c, 0x96059du); return;  /* 0097a304 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097a318(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7f9d4u;  /* 0097a318 MOV EAX,0xa7f9d4 */
    c->eip = 0x97a31du; recomp_jump(c, 0x96059du); return;  /* 0097a31d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097a338(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7f9f8u;  /* 0097a338 MOV EAX,0xa7f9f8 */
    c->eip = 0x97a33du; recomp_jump(c, 0x96059du); return;  /* 0097a33d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097a35b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7fa1cu;  /* 0097a35b MOV EAX,0xa7fa1c */
    c->eip = 0x97a360u; recomp_jump(c, 0x96059du); return;  /* 0097a360 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097a386(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7fa60u;  /* 0097a386 MOV EAX,0xa7fa60 */
    c->eip = 0x97a38bu; recomp_jump(c, 0x96059du); return;  /* 0097a38b JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097a39b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7fa84u;  /* 0097a39b MOV EAX,0xa7fa84 */
    c->eip = 0x97a3a0u; recomp_jump(c, 0x96059du); return;  /* 0097a3a0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097a3b8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7faa8u;  /* 0097a3b8 MOV EAX,0xa7faa8 */
    c->eip = 0x97a3bdu; recomp_jump(c, 0x96059du); return;  /* 0097a3bd JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097a3d8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7faccu;  /* 0097a3d8 MOV EAX,0xa7facc */
    c->eip = 0x97a3ddu; recomp_jump(c, 0x96059du); return;  /* 0097a3dd JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097a411(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7fb00u;  /* 0097a411 MOV EAX,0xa7fb00 */
    c->eip = 0x97a416u; recomp_jump(c, 0x96059du); return;  /* 0097a416 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097a42b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7fb24u;  /* 0097a42b MOV EAX,0xa7fb24 */
    c->eip = 0x97a430u; recomp_jump(c, 0x96059du); return;  /* 0097a430 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097a45e(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7fb50u;  /* 0097a45e MOV EAX,0xa7fb50 */
    c->eip = 0x97a463u; recomp_jump(c, 0x96059du); return;  /* 0097a463 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097a47b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7fb74u;  /* 0097a47b MOV EAX,0xa7fb74 */
    c->eip = 0x97a480u; recomp_jump(c, 0x96059du); return;  /* 0097a480 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097a49b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7fb98u;  /* 0097a49b MOV EAX,0xa7fb98 */
    c->eip = 0x97a4a0u; recomp_jump(c, 0x96059du); return;  /* 0097a4a0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097a4bb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7fbbcu;  /* 0097a4bb MOV EAX,0xa7fbbc */
    c->eip = 0x97a4c0u; recomp_jump(c, 0x96059du); return;  /* 0097a4c0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097a4d8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7fbe0u;  /* 0097a4d8 MOV EAX,0xa7fbe0 */
    c->eip = 0x97a4ddu; recomp_jump(c, 0x96059du); return;  /* 0097a4dd JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097a503(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7fc0cu;  /* 0097a503 MOV EAX,0xa7fc0c */
    c->eip = 0x97a508u; recomp_jump(c, 0x96059du); return;  /* 0097a508 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097a51b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7fc30u;  /* 0097a51b MOV EAX,0xa7fc30 */
    c->eip = 0x97a520u; recomp_jump(c, 0x96059du); return;  /* 0097a520 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097a564(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7fc6cu;  /* 0097a564 MOV EAX,0xa7fc6c */
    c->eip = 0x97a569u; recomp_jump(c, 0x96059du); return;  /* 0097a569 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097a58e(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7fca0u;  /* 0097a58e MOV EAX,0xa7fca0 */
    c->eip = 0x97a593u; recomp_jump(c, 0x96059du); return;  /* 0097a593 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097a5bc(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7fcccu;  /* 0097a5bc MOV EAX,0xa7fccc */
    c->eip = 0x97a5c1u; recomp_jump(c, 0x96059du); return;  /* 0097a5c1 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097a5d8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7fcf0u;  /* 0097a5d8 MOV EAX,0xa7fcf0 */
    c->eip = 0x97a5ddu; recomp_jump(c, 0x96059du); return;  /* 0097a5dd JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097a842(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7fda4u;  /* 0097a842 MOV EAX,0xa7fda4 */
    c->eip = 0x97a847u; recomp_jump(c, 0x96059du); return;  /* 0097a847 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097a866(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7fdd0u;  /* 0097a866 MOV EAX,0xa7fdd0 */
    c->eip = 0x97a86bu; recomp_jump(c, 0x96059du); return;  /* 0097a86b JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097a878(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7fdf4u;  /* 0097a878 MOV EAX,0xa7fdf4 */
    c->eip = 0x97a87du; recomp_jump(c, 0x96059du); return;  /* 0097a87d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097a8ca(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7fe38u;  /* 0097a8ca MOV EAX,0xa7fe38 */
    c->eip = 0x97a8cfu; recomp_jump(c, 0x96059du); return;  /* 0097a8cf JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097a901(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7fe64u;  /* 0097a901 MOV EAX,0xa7fe64 */
    c->eip = 0x97a906u; recomp_jump(c, 0x96059du); return;  /* 0097a906 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097a956(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7fea8u;  /* 0097a956 MOV EAX,0xa7fea8 */
    c->eip = 0x97a95bu; recomp_jump(c, 0x96059du); return;  /* 0097a95b JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097a968(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7feccu;  /* 0097a968 MOV EAX,0xa7fecc */
    c->eip = 0x97a96du; recomp_jump(c, 0x96059du); return;  /* 0097a96d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097a988(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7fef0u;  /* 0097a988 MOV EAX,0xa7fef0 */
    c->eip = 0x97a98du; recomp_jump(c, 0x96059du); return;  /* 0097a98d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097a9cf(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7ff24u;  /* 0097a9cf MOV EAX,0xa7ff24 */
    c->eip = 0x97a9d4u; recomp_jump(c, 0x96059du); return;  /* 0097a9d4 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097a9eb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7ff48u;  /* 0097a9eb MOV EAX,0xa7ff48 */
    c->eip = 0x97a9f0u; recomp_jump(c, 0x96059du); return;  /* 0097a9f0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097ac44(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa7fff4u;  /* 0097ac44 MOV EAX,0xa7fff4 */
    c->eip = 0x97ac49u; recomp_jump(c, 0x96059du); return;  /* 0097ac49 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097ac5b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa80018u;  /* 0097ac5b MOV EAX,0xa80018 */
    c->eip = 0x97ac60u; recomp_jump(c, 0x96059du); return;  /* 0097ac60 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097ac8e(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8004cu;  /* 0097ac8e MOV EAX,0xa8004c */
    c->eip = 0x97ac93u; recomp_jump(c, 0x96059du); return;  /* 0097ac93 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097acda(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa80080u;  /* 0097acda MOV EAX,0xa80080 */
    c->eip = 0x97acdfu; recomp_jump(c, 0x96059du); return;  /* 0097acdf JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097acf8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa800a4u;  /* 0097acf8 MOV EAX,0xa800a4 */
    c->eip = 0x97acfdu; recomp_jump(c, 0x96059du); return;  /* 0097acfd JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097ad47(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa800e8u;  /* 0097ad47 MOV EAX,0xa800e8 */
    c->eip = 0x97ad4cu; recomp_jump(c, 0x96059du); return;  /* 0097ad4c JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097ad6b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8010cu;  /* 0097ad6b MOV EAX,0xa8010c */
    c->eip = 0x97ad70u; recomp_jump(c, 0x96059du); return;  /* 0097ad70 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097ad96(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa80138u;  /* 0097ad96 MOV EAX,0xa80138 */
    c->eip = 0x97ad9bu; recomp_jump(c, 0x96059du); return;  /* 0097ad9b JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097ada8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8015cu;  /* 0097ada8 MOV EAX,0xa8015c */
    c->eip = 0x97adadu; recomp_jump(c, 0x96059du); return;  /* 0097adad JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097adc8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa80180u;  /* 0097adc8 MOV EAX,0xa80180 */
    c->eip = 0x97adcdu; recomp_jump(c, 0x96059du); return;  /* 0097adcd JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097ade8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa801a4u;  /* 0097ade8 MOV EAX,0xa801a4 */
    c->eip = 0x97adedu; recomp_jump(c, 0x96059du); return;  /* 0097aded JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097ae0b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa801c8u;  /* 0097ae0b MOV EAX,0xa801c8 */
    c->eip = 0x97ae10u; recomp_jump(c, 0x96059du); return;  /* 0097ae10 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097ae36(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa801f4u;  /* 0097ae36 MOV EAX,0xa801f4 */
    c->eip = 0x97ae3bu; recomp_jump(c, 0x96059du); return;  /* 0097ae3b JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097ae8b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa80238u;  /* 0097ae8b MOV EAX,0xa80238 */
    c->eip = 0x97ae90u; recomp_jump(c, 0x96059du); return;  /* 0097ae90 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097aeb3(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa80264u;  /* 0097aeb3 MOV EAX,0xa80264 */
    c->eip = 0x97aeb8u; recomp_jump(c, 0x96059du); return;  /* 0097aeb8 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097aecb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa80288u;  /* 0097aecb MOV EAX,0xa80288 */
    c->eip = 0x97aed0u; recomp_jump(c, 0x96059du); return;  /* 0097aed0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097aeee(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa802acu;  /* 0097aeee MOV EAX,0xa802ac */
    c->eip = 0x97aef3u; recomp_jump(c, 0x96059du); return;  /* 0097aef3 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097af08(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa802d0u;  /* 0097af08 MOV EAX,0xa802d0 */
    c->eip = 0x97af0du; recomp_jump(c, 0x96059du); return;  /* 0097af0d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097af28(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa802f4u;  /* 0097af28 MOV EAX,0xa802f4 */
    c->eip = 0x97af2du; recomp_jump(c, 0x96059du); return;  /* 0097af2d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097afa4(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa80350u;  /* 0097afa4 MOV EAX,0xa80350 */
    c->eip = 0x97afa9u; recomp_jump(c, 0x96059du); return;  /* 0097afa9 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097aff7(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8039cu;  /* 0097aff7 MOV EAX,0xa8039c */
    c->eip = 0x97affcu; recomp_jump(c, 0x96059du); return;  /* 0097affc JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097b06c(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa803e8u;  /* 0097b06c MOV EAX,0xa803e8 */
    c->eip = 0x97b071u; recomp_jump(c, 0x96059du); return;  /* 0097b071 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097b0d1(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa80434u;  /* 0097b0d1 MOV EAX,0xa80434 */
    c->eip = 0x97b0d6u; recomp_jump(c, 0x96059du); return;  /* 0097b0d6 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097b123(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa80478u;  /* 0097b123 MOV EAX,0xa80478 */
    c->eip = 0x97b128u; recomp_jump(c, 0x96059du); return;  /* 0097b128 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097b15a(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa804acu;  /* 0097b15a MOV EAX,0xa804ac */
    c->eip = 0x97b15fu; recomp_jump(c, 0x96059du); return;  /* 0097b15f JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097b1b5(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa804e8u;  /* 0097b1b5 MOV EAX,0xa804e8 */
    c->eip = 0x97b1bau; recomp_jump(c, 0x96059du); return;  /* 0097b1ba JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097b1e1(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8051cu;  /* 0097b1e1 MOV EAX,0xa8051c */
    c->eip = 0x97b1e6u; recomp_jump(c, 0x96059du); return;  /* 0097b1e6 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097b1f8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa80540u;  /* 0097b1f8 MOV EAX,0xa80540 */
    c->eip = 0x97b1fdu; recomp_jump(c, 0x96059du); return;  /* 0097b1fd JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097b22b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa80574u;  /* 0097b22b MOV EAX,0xa80574 */
    c->eip = 0x97b230u; recomp_jump(c, 0x96059du); return;  /* 0097b230 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097b248(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa80598u;  /* 0097b248 MOV EAX,0xa80598 */
    c->eip = 0x97b24du; recomp_jump(c, 0x96059du); return;  /* 0097b24d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097b289(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa805ccu;  /* 0097b289 MOV EAX,0xa805cc */
    c->eip = 0x97b28eu; recomp_jump(c, 0x96059du); return;  /* 0097b28e JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097b2c9(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa80600u;  /* 0097b2c9 MOV EAX,0xa80600 */
    c->eip = 0x97b2ceu; recomp_jump(c, 0x96059du); return;  /* 0097b2ce JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097b2f3(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8062cu;  /* 0097b2f3 MOV EAX,0xa8062c */
    c->eip = 0x97b2f8u; recomp_jump(c, 0x96059du); return;  /* 0097b2f8 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097b30b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa80650u;  /* 0097b30b MOV EAX,0xa80650 */
    c->eip = 0x97b310u; recomp_jump(c, 0x96059du); return;  /* 0097b310 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097b333(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8067cu;  /* 0097b333 MOV EAX,0xa8067c */
    c->eip = 0x97b338u; recomp_jump(c, 0x96059du); return;  /* 0097b338 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097b369(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa806b8u;  /* 0097b369 MOV EAX,0xa806b8 */
    c->eip = 0x97b36eu; recomp_jump(c, 0x96059du); return;  /* 0097b36e JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097b388(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa806dcu;  /* 0097b388 MOV EAX,0xa806dc */
    c->eip = 0x97b38du; recomp_jump(c, 0x96059du); return;  /* 0097b38d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097b3ab(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa80700u;  /* 0097b3ab MOV EAX,0xa80700 */
    c->eip = 0x97b3b0u; recomp_jump(c, 0x96059du); return;  /* 0097b3b0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097b3c8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa80748u;  /* 0097b3c8 MOV EAX,0xa80748 */
    c->eip = 0x97b3cdu; recomp_jump(c, 0x96059du); return;  /* 0097b3cd JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097b401(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa807b0u;  /* 0097b401 MOV EAX,0xa807b0 */
    c->eip = 0x97b406u; recomp_jump(c, 0x96059du); return;  /* 0097b406 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097b41b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa80724u;  /* 0097b41b MOV EAX,0xa80724 */
    c->eip = 0x97b420u; recomp_jump(c, 0x96059du); return;  /* 0097b420 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097b44e(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8077cu;  /* 0097b44e MOV EAX,0xa8077c */
    c->eip = 0x97b453u; recomp_jump(c, 0x96059du); return;  /* 0097b453 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097b468(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa807d4u;  /* 0097b468 MOV EAX,0xa807d4 */
    c->eip = 0x97b46du; recomp_jump(c, 0x96059du); return;  /* 0097b46d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097b493(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa80800u;  /* 0097b493 MOV EAX,0xa80800 */
    c->eip = 0x97b498u; recomp_jump(c, 0x96059du); return;  /* 0097b498 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097b4b6(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8082cu;  /* 0097b4b6 MOV EAX,0xa8082c */
    c->eip = 0x97b4bbu; recomp_jump(c, 0x96059du); return;  /* 0097b4bb JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097b4c8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa80850u;  /* 0097b4c8 MOV EAX,0xa80850 */
    c->eip = 0x97b4cdu; recomp_jump(c, 0x96059du); return;  /* 0097b4cd JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097b4fc(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8087cu;  /* 0097b4fc MOV EAX,0xa8087c */
    c->eip = 0x97b501u; recomp_jump(c, 0x96059du); return;  /* 0097b501 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097b52b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa808b0u;  /* 0097b52b MOV EAX,0xa808b0 */
    c->eip = 0x97b530u; recomp_jump(c, 0x96059du); return;  /* 0097b530 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097b548(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa808f8u;  /* 0097b548 MOV EAX,0xa808f8 */
    c->eip = 0x97b54du; recomp_jump(c, 0x96059du); return;  /* 0097b54d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097b568(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8091cu;  /* 0097b568 MOV EAX,0xa8091c */
    c->eip = 0x97b56du; recomp_jump(c, 0x96059du); return;  /* 0097b56d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097b58b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa808d4u;  /* 0097b58b MOV EAX,0xa808d4 */
    c->eip = 0x97b590u; recomp_jump(c, 0x96059du); return;  /* 0097b590 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097b5ca(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa80950u;  /* 0097b5ca MOV EAX,0xa80950 */
    c->eip = 0x97b5cfu; recomp_jump(c, 0x96059du); return;  /* 0097b5cf JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097b5eb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa80974u;  /* 0097b5eb MOV EAX,0xa80974 */
    c->eip = 0x97b5f0u; recomp_jump(c, 0x96059du); return;  /* 0097b5f0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097b616(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa809a0u;  /* 0097b616 MOV EAX,0xa809a0 */
    c->eip = 0x97b61bu; recomp_jump(c, 0x96059du); return;  /* 0097b61b JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097b649(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa809dcu;  /* 0097b649 MOV EAX,0xa809dc */
    c->eip = 0x97b64eu; recomp_jump(c, 0x96059du); return;  /* 0097b64e JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097b676(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa80a08u;  /* 0097b676 MOV EAX,0xa80a08 */
    c->eip = 0x97b67bu; recomp_jump(c, 0x96059du); return;  /* 0097b67b JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097b688(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa80a2cu;  /* 0097b688 MOV EAX,0xa80a2c */
    c->eip = 0x97b68du; recomp_jump(c, 0x96059du); return;  /* 0097b68d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097b6a8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa80a50u;  /* 0097b6a8 MOV EAX,0xa80a50 */
    c->eip = 0x97b6adu; recomp_jump(c, 0x96059du); return;  /* 0097b6ad JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097b6f7(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa80a94u;  /* 0097b6f7 MOV EAX,0xa80a94 */
    c->eip = 0x97b6fcu; recomp_jump(c, 0x96059du); return;  /* 0097b6fc JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097b726(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa80ac0u;  /* 0097b726 MOV EAX,0xa80ac0 */
    c->eip = 0x97b72bu; recomp_jump(c, 0x96059du); return;  /* 0097b72b JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097b738(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa80ae4u;  /* 0097b738 MOV EAX,0xa80ae4 */
    c->eip = 0x97b73du; recomp_jump(c, 0x96059du); return;  /* 0097b73d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097b758(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa80b08u;  /* 0097b758 MOV EAX,0xa80b08 */
    c->eip = 0x97b75du; recomp_jump(c, 0x96059du); return;  /* 0097b75d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097b78e(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa80b3cu;  /* 0097b78e MOV EAX,0xa80b3c */
    c->eip = 0x97b793u; recomp_jump(c, 0x96059du); return;  /* 0097b793 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097b7b3(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa80b68u;  /* 0097b7b3 MOV EAX,0xa80b68 */
    c->eip = 0x97b7b8u; recomp_jump(c, 0x96059du); return;  /* 0097b7b8 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097b7cb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa80b8cu;  /* 0097b7cb MOV EAX,0xa80b8c */
    c->eip = 0x97b7d0u; recomp_jump(c, 0x96059du); return;  /* 0097b7d0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097b801(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa80bc0u;  /* 0097b801 MOV EAX,0xa80bc0 */
    c->eip = 0x97b806u; recomp_jump(c, 0x96059du); return;  /* 0097b806 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097b818(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa80c08u;  /* 0097b818 MOV EAX,0xa80c08 */
    c->eip = 0x97b81du; recomp_jump(c, 0x96059du); return;  /* 0097b81d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097b838(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa80c2cu;  /* 0097b838 MOV EAX,0xa80c2c */
    c->eip = 0x97b83du; recomp_jump(c, 0x96059du); return;  /* 0097b83d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097b858(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa80c50u;  /* 0097b858 MOV EAX,0xa80c50 */
    c->eip = 0x97b85du; recomp_jump(c, 0x96059du); return;  /* 0097b85d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097b87b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa80c74u;  /* 0097b87b MOV EAX,0xa80c74 */
    c->eip = 0x97b880u; recomp_jump(c, 0x96059du); return;  /* 0097b880 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097b89b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa80be4u;  /* 0097b89b MOV EAX,0xa80be4 */
    c->eip = 0x97b8a0u; recomp_jump(c, 0x96059du); return;  /* 0097b8a0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097b8c3(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa80ca0u;  /* 0097b8c3 MOV EAX,0xa80ca0 */
    c->eip = 0x97b8c8u; recomp_jump(c, 0x96059du); return;  /* 0097b8c8 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097b8ee(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa80cd4u;  /* 0097b8ee MOV EAX,0xa80cd4 */
    c->eip = 0x97b8f3u; recomp_jump(c, 0x96059du); return;  /* 0097b8f3 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097b90b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa80cf8u;  /* 0097b90b MOV EAX,0xa80cf8 */
    c->eip = 0x97b910u; recomp_jump(c, 0x96059du); return;  /* 0097b910 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097b928(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa80d1cu;  /* 0097b928 MOV EAX,0xa80d1c */
    c->eip = 0x97b92du; recomp_jump(c, 0x96059du); return;  /* 0097b92d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097b94b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa80d40u;  /* 0097b94b MOV EAX,0xa80d40 */
    c->eip = 0x97b950u; recomp_jump(c, 0x96059du); return;  /* 0097b950 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097b968(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa80d64u;  /* 0097b968 MOV EAX,0xa80d64 */
    c->eip = 0x97b96du; recomp_jump(c, 0x96059du); return;  /* 0097b96d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097b9b4(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa80da8u;  /* 0097b9b4 MOV EAX,0xa80da8 */
    c->eip = 0x97b9b9u; recomp_jump(c, 0x96059du); return;  /* 0097b9b9 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097b9db(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa80ddcu;  /* 0097b9db MOV EAX,0xa80ddc */
    c->eip = 0x97b9e0u; recomp_jump(c, 0x96059du); return;  /* 0097b9e0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097ba5b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa80e60u;  /* 0097ba5b MOV EAX,0xa80e60 */
    c->eip = 0x97ba60u; recomp_jump(c, 0x96059du); return;  /* 0097ba60 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097ba88(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa80e94u;  /* 0097ba88 MOV EAX,0xa80e94 */
    c->eip = 0x97ba8du; recomp_jump(c, 0x96059du); return;  /* 0097ba8d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097bae2(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa80ee0u;  /* 0097bae2 MOV EAX,0xa80ee0 */
    c->eip = 0x97bae7u; recomp_jump(c, 0x96059du); return;  /* 0097bae7 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097bb35(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa80f1cu;  /* 0097bb35 MOV EAX,0xa80f1c */
    c->eip = 0x97bb3au; recomp_jump(c, 0x96059du); return;  /* 0097bb3a JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097bb69(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa80f58u;  /* 0097bb69 MOV EAX,0xa80f58 */
    c->eip = 0x97bb6eu; recomp_jump(c, 0x96059du); return;  /* 0097bb6e JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097bba9(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa80f8cu;  /* 0097bba9 MOV EAX,0xa80f8c */
    c->eip = 0x97bbaeu; recomp_jump(c, 0x96059du); return;  /* 0097bbae JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097bbc8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa80fd4u;  /* 0097bbc8 MOV EAX,0xa80fd4 */
    c->eip = 0x97bbcdu; recomp_jump(c, 0x96059du); return;  /* 0097bbcd JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097bbe8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa80ff8u;  /* 0097bbe8 MOV EAX,0xa80ff8 */
    c->eip = 0x97bbedu; recomp_jump(c, 0x96059du); return;  /* 0097bbed JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097bc0b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa80fb0u;  /* 0097bc0b MOV EAX,0xa80fb0 */
    c->eip = 0x97bc10u; recomp_jump(c, 0x96059du); return;  /* 0097bc10 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097bc28(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8101cu;  /* 0097bc28 MOV EAX,0xa8101c */
    c->eip = 0x97bc2du; recomp_jump(c, 0x96059du); return;  /* 0097bc2d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097bcc8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa81070u;  /* 0097bcc8 MOV EAX,0xa81070 */
    c->eip = 0x97bccdu; recomp_jump(c, 0x96059du); return;  /* 0097bccd JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097bcf6(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8109cu;  /* 0097bcf6 MOV EAX,0xa8109c */
    c->eip = 0x97bcfbu; recomp_jump(c, 0x96059du); return;  /* 0097bcfb JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097bd0b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa810c0u;  /* 0097bd0b MOV EAX,0xa810c0 */
    c->eip = 0x97bd10u; recomp_jump(c, 0x96059du); return;  /* 0097bd10 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097bd28(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa810e4u;  /* 0097bd28 MOV EAX,0xa810e4 */
    c->eip = 0x97bd2du; recomp_jump(c, 0x96059du); return;  /* 0097bd2d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097bd48(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa81108u;  /* 0097bd48 MOV EAX,0xa81108 */
    c->eip = 0x97bd4du; recomp_jump(c, 0x96059du); return;  /* 0097bd4d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097bdbb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa81164u;  /* 0097bdbb MOV EAX,0xa81164 */
    c->eip = 0x97bdc0u; recomp_jump(c, 0x96059du); return;  /* 0097bdc0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097bddb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa81188u;  /* 0097bddb MOV EAX,0xa81188 */
    c->eip = 0x97bde0u; recomp_jump(c, 0x96059du); return;  /* 0097bde0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097bdf8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa811acu;  /* 0097bdf8 MOV EAX,0xa811ac */
    c->eip = 0x97bdfdu; recomp_jump(c, 0x96059du); return;  /* 0097bdfd JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097be23(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa811d8u;  /* 0097be23 MOV EAX,0xa811d8 */
    c->eip = 0x97be28u; recomp_jump(c, 0x96059du); return;  /* 0097be28 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097be4e(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8120cu;  /* 0097be4e MOV EAX,0xa8120c */
    c->eip = 0x97be53u; recomp_jump(c, 0x96059du); return;  /* 0097be53 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097be9a(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa81240u;  /* 0097be9a MOV EAX,0xa81240 */
    c->eip = 0x97be9fu; recomp_jump(c, 0x96059du); return;  /* 0097be9f JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097beb8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa81264u;  /* 0097beb8 MOV EAX,0xa81264 */
    c->eip = 0x97bebdu; recomp_jump(c, 0x96059du); return;  /* 0097bebd JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097bed8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa81288u;  /* 0097bed8 MOV EAX,0xa81288 */
    c->eip = 0x97beddu; recomp_jump(c, 0x96059du); return;  /* 0097bedd JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097bef8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa812d0u;  /* 0097bef8 MOV EAX,0xa812d0 */
    c->eip = 0x97befdu; recomp_jump(c, 0x96059du); return;  /* 0097befd JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097bf1b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa812acu;  /* 0097bf1b MOV EAX,0xa812ac */
    c->eip = 0x97bf20u; recomp_jump(c, 0x96059du); return;  /* 0097bf20 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097bf3b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa812f4u;  /* 0097bf3b MOV EAX,0xa812f4 */
    c->eip = 0x97bf40u; recomp_jump(c, 0x96059du); return;  /* 0097bf40 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097bf5b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8133cu;  /* 0097bf5b MOV EAX,0xa8133c */
    c->eip = 0x97bf60u; recomp_jump(c, 0x96059du); return;  /* 0097bf60 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097bf7b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa81318u;  /* 0097bf7b MOV EAX,0xa81318 */
    c->eip = 0x97bf80u; recomp_jump(c, 0x96059du); return;  /* 0097bf80 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097bfa9(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa81368u;  /* 0097bfa9 MOV EAX,0xa81368 */
    c->eip = 0x97bfaeu; recomp_jump(c, 0x96059du); return;  /* 0097bfae JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097bfc8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8138cu;  /* 0097bfc8 MOV EAX,0xa8138c */
    c->eip = 0x97bfcdu; recomp_jump(c, 0x96059du); return;  /* 0097bfcd JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097bfe8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa813b0u;  /* 0097bfe8 MOV EAX,0xa813b0 */
    c->eip = 0x97bfedu; recomp_jump(c, 0x96059du); return;  /* 0097bfed JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097c008(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa813d4u;  /* 0097c008 MOV EAX,0xa813d4 */
    c->eip = 0x97c00du; recomp_jump(c, 0x96059du); return;  /* 0097c00d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097c028(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8141cu;  /* 0097c028 MOV EAX,0xa8141c */
    c->eip = 0x97c02du; recomp_jump(c, 0x96059du); return;  /* 0097c02d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097c061(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa81450u;  /* 0097c061 MOV EAX,0xa81450 */
    c->eip = 0x97c066u; recomp_jump(c, 0x96059du); return;  /* 0097c066 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097c07b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa813f8u;  /* 0097c07b MOV EAX,0xa813f8 */
    c->eip = 0x97c080u; recomp_jump(c, 0x96059du); return;  /* 0097c080 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097c0a6(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8147cu;  /* 0097c0a6 MOV EAX,0xa8147c */
    c->eip = 0x97c0abu; recomp_jump(c, 0x96059du); return;  /* 0097c0ab JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097c0c8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa814b0u;  /* 0097c0c8 MOV EAX,0xa814b0 */
    c->eip = 0x97c0cdu; recomp_jump(c, 0x96059du); return;  /* 0097c0cd JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097c0eb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa814d4u;  /* 0097c0eb MOV EAX,0xa814d4 */
    c->eip = 0x97c0f0u; recomp_jump(c, 0x96059du); return;  /* 0097c0f0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097c145(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa81520u;  /* 0097c145 MOV EAX,0xa81520 */
    c->eip = 0x97c14au; recomp_jump(c, 0x96059du); return;  /* 0097c14a JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097c16b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa81554u;  /* 0097c16b MOV EAX,0xa81554 */
    c->eip = 0x97c170u; recomp_jump(c, 0x96059du); return;  /* 0097c170 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097c18b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa81578u;  /* 0097c18b MOV EAX,0xa81578 */
    c->eip = 0x97c190u; recomp_jump(c, 0x96059du); return;  /* 0097c190 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097c1c1(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa815acu;  /* 0097c1c1 MOV EAX,0xa815ac */
    c->eip = 0x97c1c6u; recomp_jump(c, 0x96059du); return;  /* 0097c1c6 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097c1f1(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa815d8u;  /* 0097c1f1 MOV EAX,0xa815d8 */
    c->eip = 0x97c1f6u; recomp_jump(c, 0x96059du); return;  /* 0097c1f6 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097c20b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa815fcu;  /* 0097c20b MOV EAX,0xa815fc */
    c->eip = 0x97c210u; recomp_jump(c, 0x96059du); return;  /* 0097c210 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097c22b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa81620u;  /* 0097c22b MOV EAX,0xa81620 */
    c->eip = 0x97c230u; recomp_jump(c, 0x96059du); return;  /* 0097c230 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097c24b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa81644u;  /* 0097c24b MOV EAX,0xa81644 */
    c->eip = 0x97c250u; recomp_jump(c, 0x96059du); return;  /* 0097c250 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097c268(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa81668u;  /* 0097c268 MOV EAX,0xa81668 */
    c->eip = 0x97c26du; recomp_jump(c, 0x96059du); return;  /* 0097c26d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097c290(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa81694u;  /* 0097c290 MOV EAX,0xa81694 */
    c->eip = 0x97c295u; recomp_jump(c, 0x96059du); return;  /* 0097c295 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097c2ab(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa816b8u;  /* 0097c2ab MOV EAX,0xa816b8 */
    c->eip = 0x97c2b0u; recomp_jump(c, 0x96059du); return;  /* 0097c2b0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097c302(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa81704u;  /* 0097c302 MOV EAX,0xa81704 */
    c->eip = 0x97c307u; recomp_jump(c, 0x96059du); return;  /* 0097c307 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097c320(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa81730u;  /* 0097c320 MOV EAX,0xa81730 */
    c->eip = 0x97c325u; recomp_jump(c, 0x96059du); return;  /* 0097c325 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097c338(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa81754u;  /* 0097c338 MOV EAX,0xa81754 */
    c->eip = 0x97c33du; recomp_jump(c, 0x96059du); return;  /* 0097c33d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097c358(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa81778u;  /* 0097c358 MOV EAX,0xa81778 */
    c->eip = 0x97c35du; recomp_jump(c, 0x96059du); return;  /* 0097c35d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097c38e(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa817acu;  /* 0097c38e MOV EAX,0xa817ac */
    c->eip = 0x97c393u; recomp_jump(c, 0x96059du); return;  /* 0097c393 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097c3cc(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa817e8u;  /* 0097c3cc MOV EAX,0xa817e8 */
    c->eip = 0x97c3d1u; recomp_jump(c, 0x96059du); return;  /* 0097c3d1 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097c3eb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8180cu;  /* 0097c3eb MOV EAX,0xa8180c */
    c->eip = 0x97c3f0u; recomp_jump(c, 0x96059du); return;  /* 0097c3f0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097c40b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa81830u;  /* 0097c40b MOV EAX,0xa81830 */
    c->eip = 0x97c410u; recomp_jump(c, 0x96059du); return;  /* 0097c410 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097c45a(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa81864u;  /* 0097c45a MOV EAX,0xa81864 */
    c->eip = 0x97c45fu; recomp_jump(c, 0x96059du); return;  /* 0097c45f JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097c48e(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa81898u;  /* 0097c48e MOV EAX,0xa81898 */
    c->eip = 0x97c493u; recomp_jump(c, 0x96059du); return;  /* 0097c493 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097c5b3(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8197cu;  /* 0097c5b3 MOV EAX,0xa8197c */
    c->eip = 0x97c5b8u; recomp_jump(c, 0x96059du); return;  /* 0097c5b8 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097c63d(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa819b8u;  /* 0097c63d MOV EAX,0xa819b8 */
    c->eip = 0x97c642u; recomp_jump(c, 0x96059du); return;  /* 0097c642 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097c679(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa819f4u;  /* 0097c679 MOV EAX,0xa819f4 */
    c->eip = 0x97c67eu; recomp_jump(c, 0x96059du); return;  /* 0097c67e JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097c698(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa81a18u;  /* 0097c698 MOV EAX,0xa81a18 */
    c->eip = 0x97c69du; recomp_jump(c, 0x96059du); return;  /* 0097c69d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097c6cc(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa81a44u;  /* 0097c6cc MOV EAX,0xa81a44 */
    c->eip = 0x97c6d1u; recomp_jump(c, 0x96059du); return;  /* 0097c6d1 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097c736(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa81a78u;  /* 0097c736 MOV EAX,0xa81a78 */
    c->eip = 0x97c73bu; recomp_jump(c, 0x96059du); return;  /* 0097c73b JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097c75e(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa81aacu;  /* 0097c75e MOV EAX,0xa81aac */
    c->eip = 0x97c763u; recomp_jump(c, 0x96059du); return;  /* 0097c763 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097c77b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa81ad0u;  /* 0097c77b MOV EAX,0xa81ad0 */
    c->eip = 0x97c780u; recomp_jump(c, 0x96059du); return;  /* 0097c780 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097c7fc(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa81b34u;  /* 0097c7fc MOV EAX,0xa81b34 */
    c->eip = 0x97c801u; recomp_jump(c, 0x96059du); return;  /* 0097c801 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097c958(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa81b98u;  /* 0097c958 MOV EAX,0xa81b98 */
    c->eip = 0x97c95du; recomp_jump(c, 0x96059du); return;  /* 0097c95d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097c9bd(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa81bd4u;  /* 0097c9bd MOV EAX,0xa81bd4 */
    c->eip = 0x97c9c2u; recomp_jump(c, 0x96059du); return;  /* 0097c9c2 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097ca02(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa81c10u;  /* 0097ca02 MOV EAX,0xa81c10 */
    c->eip = 0x97ca07u; recomp_jump(c, 0x96059du); return;  /* 0097ca07 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097ca66(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa81c44u;  /* 0097ca66 MOV EAX,0xa81c44 */
    c->eip = 0x97ca6bu; recomp_jump(c, 0x96059du); return;  /* 0097ca6b JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097ca8e(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa81c78u;  /* 0097ca8e MOV EAX,0xa81c78 */
    c->eip = 0x97ca93u; recomp_jump(c, 0x96059du); return;  /* 0097ca93 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097cab3(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa81ca4u;  /* 0097cab3 MOV EAX,0xa81ca4 */
    c->eip = 0x97cab8u; recomp_jump(c, 0x96059du); return;  /* 0097cab8 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097cacb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa81cc8u;  /* 0097cacb MOV EAX,0xa81cc8 */
    c->eip = 0x97cad0u; recomp_jump(c, 0x96059du); return;  /* 0097cad0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097cafe(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa81cfcu;  /* 0097cafe MOV EAX,0xa81cfc */
    c->eip = 0x97cb03u; recomp_jump(c, 0x96059du); return;  /* 0097cb03 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097cb1b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa81d20u;  /* 0097cb1b MOV EAX,0xa81d20 */
    c->eip = 0x97cb20u; recomp_jump(c, 0x96059du); return;  /* 0097cb20 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097cb4e(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa81d54u;  /* 0097cb4e MOV EAX,0xa81d54 */
    c->eip = 0x97cb53u; recomp_jump(c, 0x96059du); return;  /* 0097cb53 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097cbb6(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa81d88u;  /* 0097cbb6 MOV EAX,0xa81d88 */
    c->eip = 0x97cbbbu; recomp_jump(c, 0x96059du); return;  /* 0097cbbb JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097cc3d(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa81dc4u;  /* 0097cc3d MOV EAX,0xa81dc4 */
    c->eip = 0x97cc42u; recomp_jump(c, 0x96059du); return;  /* 0097cc42 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097cc79(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa81e00u;  /* 0097cc79 MOV EAX,0xa81e00 */
    c->eip = 0x97cc7eu; recomp_jump(c, 0x96059du); return;  /* 0097cc7e JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097ccae(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa81e34u;  /* 0097ccae MOV EAX,0xa81e34 */
    c->eip = 0x97ccb3u; recomp_jump(c, 0x96059du); return;  /* 0097ccb3 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097cccb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa81e58u;  /* 0097cccb MOV EAX,0xa81e58 */
    c->eip = 0x97ccd0u; recomp_jump(c, 0x96059du); return;  /* 0097ccd0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097cd1a(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa81e8cu;  /* 0097cd1a MOV EAX,0xa81e8c */
    c->eip = 0x97cd1fu; recomp_jump(c, 0x96059du); return;  /* 0097cd1f JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097cd40(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa81eb8u;  /* 0097cd40 MOV EAX,0xa81eb8 */
    c->eip = 0x97cd45u; recomp_jump(c, 0x96059du); return;  /* 0097cd45 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097cd60(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa81ee4u;  /* 0097cd60 MOV EAX,0xa81ee4 */
    c->eip = 0x97cd65u; recomp_jump(c, 0x96059du); return;  /* 0097cd65 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097cd78(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa81f08u;  /* 0097cd78 MOV EAX,0xa81f08 */
    c->eip = 0x97cd7du; recomp_jump(c, 0x96059du); return;  /* 0097cd7d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097cd98(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa81f2cu;  /* 0097cd98 MOV EAX,0xa81f2c */
    c->eip = 0x97cd9du; recomp_jump(c, 0x96059du); return;  /* 0097cd9d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097cdb8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa81f50u;  /* 0097cdb8 MOV EAX,0xa81f50 */
    c->eip = 0x97cdbdu; recomp_jump(c, 0x96059du); return;  /* 0097cdbd JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097cddb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa81f74u;  /* 0097cddb MOV EAX,0xa81f74 */
    c->eip = 0x97cde0u; recomp_jump(c, 0x96059du); return;  /* 0097cde0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097cdf8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa81f98u;  /* 0097cdf8 MOV EAX,0xa81f98 */
    c->eip = 0x97cdfdu; recomp_jump(c, 0x96059du); return;  /* 0097cdfd JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097ce3a(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa81fe8u;  /* 0097ce3a MOV EAX,0xa81fe8 */
    c->eip = 0x97ce3fu; recomp_jump(c, 0x96059du); return;  /* 0097ce3f JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097ce5b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa81fbcu;  /* 0097ce5b MOV EAX,0xa81fbc */
    c->eip = 0x97ce60u; recomp_jump(c, 0x96059du); return;  /* 0097ce60 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097ce8b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8201cu;  /* 0097ce8b MOV EAX,0xa8201c */
    c->eip = 0x97ce90u; recomp_jump(c, 0x96059du); return;  /* 0097ce90 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097ced8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa82070u;  /* 0097ced8 MOV EAX,0xa82070 */
    c->eip = 0x97ceddu; recomp_jump(c, 0x96059du); return;  /* 0097cedd JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097cf1b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa820b4u;  /* 0097cf1b MOV EAX,0xa820b4 */
    c->eip = 0x97cf20u; recomp_jump(c, 0x96059du); return;  /* 0097cf20 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097cf6a(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa82144u;  /* 0097cf6a MOV EAX,0xa82144 */
    c->eip = 0x97cf6fu; recomp_jump(c, 0x96059du); return;  /* 0097cf6f JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097cf93(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa82168u;  /* 0097cf93 MOV EAX,0xa82168 */
    c->eip = 0x97cf98u; recomp_jump(c, 0x96059du); return;  /* 0097cf98 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097cfa0(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa821ecu;  /* 0097cfa0 MOV EAX,0xa821ec */
    c->eip = 0x97cfa5u; recomp_jump(c, 0x96059du); return;  /* 0097cfa5 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097cfea(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa82230u;  /* 0097cfea MOV EAX,0xa82230 */
    c->eip = 0x97cfefu; recomp_jump(c, 0x96059du); return;  /* 0097cfef JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097d070(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa82108u;  /* 0097d070 MOV EAX,0xa82108 */
    c->eip = 0x97d075u; recomp_jump(c, 0x96059du); return;  /* 0097d075 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097d0a9(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8225cu;  /* 0097d0a9 MOV EAX,0xa8225c */
    c->eip = 0x97d0aeu; recomp_jump(c, 0x96059du); return;  /* 0097d0ae JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097d0d6(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa82288u;  /* 0097d0d6 MOV EAX,0xa82288 */
    c->eip = 0x97d0dbu; recomp_jump(c, 0x96059du); return;  /* 0097d0db JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097d0eb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa822acu;  /* 0097d0eb MOV EAX,0xa822ac */
    c->eip = 0x97d0f0u; recomp_jump(c, 0x96059du); return;  /* 0097d0f0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097d13f(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa822e0u;  /* 0097d13f MOV EAX,0xa822e0 */
    c->eip = 0x97d144u; recomp_jump(c, 0x96059du); return;  /* 0097d144 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097d171(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8230cu;  /* 0097d171 MOV EAX,0xa8230c */
    c->eip = 0x97d176u; recomp_jump(c, 0x96059du); return;  /* 0097d176 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097d188(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa82330u;  /* 0097d188 MOV EAX,0xa82330 */
    c->eip = 0x97d18du; recomp_jump(c, 0x96059du); return;  /* 0097d18d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097d1be(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa82364u;  /* 0097d1be MOV EAX,0xa82364 */
    c->eip = 0x97d1c3u; recomp_jump(c, 0x96059du); return;  /* 0097d1c3 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097d1f1(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa82398u;  /* 0097d1f1 MOV EAX,0xa82398 */
    c->eip = 0x97d1f6u; recomp_jump(c, 0x96059du); return;  /* 0097d1f6 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097d26c(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa823dcu;  /* 0097d26c MOV EAX,0xa823dc */
    c->eip = 0x97d271u; recomp_jump(c, 0x96059du); return;  /* 0097d271 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097d2b4(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa82420u;  /* 0097d2b4 MOV EAX,0xa82420 */
    c->eip = 0x97d2b9u; recomp_jump(c, 0x96059du); return;  /* 0097d2b9 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097d2cb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa82470u;  /* 0097d2cb MOV EAX,0xa82470 */
    c->eip = 0x97d2d0u; recomp_jump(c, 0x96059du); return;  /* 0097d2d0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097d2f6(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8244cu;  /* 0097d2f6 MOV EAX,0xa8244c */
    c->eip = 0x97d2fbu; recomp_jump(c, 0x96059du); return;  /* 0097d2fb JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097d308(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa82494u;  /* 0097d308 MOV EAX,0xa82494 */
    c->eip = 0x97d30du; recomp_jump(c, 0x96059du); return;  /* 0097d30d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097d43c(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa82510u;  /* 0097d43c MOV EAX,0xa82510 */
    c->eip = 0x97d441u; recomp_jump(c, 0x96059du); return;  /* 0097d441 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097d518(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8258cu;  /* 0097d518 MOV EAX,0xa8258c */
    c->eip = 0x97d51du; recomp_jump(c, 0x96059du); return;  /* 0097d51d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097d565(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa825c8u;  /* 0097d565 MOV EAX,0xa825c8 */
    c->eip = 0x97d56au; recomp_jump(c, 0x96059du); return;  /* 0097d56a JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097d5c8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8261cu;  /* 0097d5c8 MOV EAX,0xa8261c */
    c->eip = 0x97d5cdu; recomp_jump(c, 0x96059du); return;  /* 0097d5cd JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097d5eb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa82640u;  /* 0097d5eb MOV EAX,0xa82640 */
    c->eip = 0x97d5f0u; recomp_jump(c, 0x96059du); return;  /* 0097d5f0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097d608(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa82664u;  /* 0097d608 MOV EAX,0xa82664 */
    c->eip = 0x97d60du; recomp_jump(c, 0x96059du); return;  /* 0097d60d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097d630(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa82690u;  /* 0097d630 MOV EAX,0xa82690 */
    c->eip = 0x97d635u; recomp_jump(c, 0x96059du); return;  /* 0097d635 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097d66f(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa826bcu;  /* 0097d66f MOV EAX,0xa826bc */
    c->eip = 0x97d674u; recomp_jump(c, 0x96059du); return;  /* 0097d674 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097d693(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa826e8u;  /* 0097d693 MOV EAX,0xa826e8 */
    c->eip = 0x97d698u; recomp_jump(c, 0x96059du); return;  /* 0097d698 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097d6ab(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa82730u;  /* 0097d6ab MOV EAX,0xa82730 */
    c->eip = 0x97d6b0u; recomp_jump(c, 0x96059du); return;  /* 0097d6b0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097d6fa(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa82764u;  /* 0097d6fa MOV EAX,0xa82764 */
    c->eip = 0x97d6ffu; recomp_jump(c, 0x96059du); return;  /* 0097d6ff JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097d71b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8270cu;  /* 0097d71b MOV EAX,0xa8270c */
    c->eip = 0x97d720u; recomp_jump(c, 0x96059du); return;  /* 0097d720 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097d738(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa82788u;  /* 0097d738 MOV EAX,0xa82788 */
    c->eip = 0x97d73du; recomp_jump(c, 0x96059du); return;  /* 0097d73d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097d75b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa827acu;  /* 0097d75b MOV EAX,0xa827ac */
    c->eip = 0x97d760u; recomp_jump(c, 0x96059du); return;  /* 0097d760 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097d783(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa827d8u;  /* 0097d783 MOV EAX,0xa827d8 */
    c->eip = 0x97d788u; recomp_jump(c, 0x96059du); return;  /* 0097d788 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097d798(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa82820u;  /* 0097d798 MOV EAX,0xa82820 */
    c->eip = 0x97d79du; recomp_jump(c, 0x96059du); return;  /* 0097d79d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097d7b8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa82844u;  /* 0097d7b8 MOV EAX,0xa82844 */
    c->eip = 0x97d7bdu; recomp_jump(c, 0x96059du); return;  /* 0097d7bd JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097d7e6(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa82870u;  /* 0097d7e6 MOV EAX,0xa82870 */
    c->eip = 0x97d7ebu; recomp_jump(c, 0x96059du); return;  /* 0097d7eb JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097d7fb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa82894u;  /* 0097d7fb MOV EAX,0xa82894 */
    c->eip = 0x97d800u; recomp_jump(c, 0x96059du); return;  /* 0097d800 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097d81b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa827fcu;  /* 0097d81b MOV EAX,0xa827fc */
    c->eip = 0x97d820u; recomp_jump(c, 0x96059du); return;  /* 0097d820 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097d838(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa828b8u;  /* 0097d838 MOV EAX,0xa828b8 */
    c->eip = 0x97d83du; recomp_jump(c, 0x96059du); return;  /* 0097d83d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097d858(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa828dcu;  /* 0097d858 MOV EAX,0xa828dc */
    c->eip = 0x97d85du; recomp_jump(c, 0x96059du); return;  /* 0097d85d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097d878(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa82900u;  /* 0097d878 MOV EAX,0xa82900 */
    c->eip = 0x97d87du; recomp_jump(c, 0x96059du); return;  /* 0097d87d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097d898(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa82924u;  /* 0097d898 MOV EAX,0xa82924 */
    c->eip = 0x97d89du; recomp_jump(c, 0x96059du); return;  /* 0097d89d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097d8ed(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa82968u;  /* 0097d8ed MOV EAX,0xa82968 */
    c->eip = 0x97d8f2u; recomp_jump(c, 0x96059du); return;  /* 0097d8f2 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097d90b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8298cu;  /* 0097d90b MOV EAX,0xa8298c */
    c->eip = 0x97d910u; recomp_jump(c, 0x96059du); return;  /* 0097d910 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097d933(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa829b8u;  /* 0097d933 MOV EAX,0xa829b8 */
    c->eip = 0x97d938u; recomp_jump(c, 0x96059du); return;  /* 0097d938 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097d948(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa829dcu;  /* 0097d948 MOV EAX,0xa829dc */
    c->eip = 0x97d94du; recomp_jump(c, 0x96059du); return;  /* 0097d94d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097d970(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa82a08u;  /* 0097d970 MOV EAX,0xa82a08 */
    c->eip = 0x97d975u; recomp_jump(c, 0x96059du); return;  /* 0097d975 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097d988(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa82a2cu;  /* 0097d988 MOV EAX,0xa82a2c */
    c->eip = 0x97d98du; recomp_jump(c, 0x96059du); return;  /* 0097d98d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097d9bb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa82a60u;  /* 0097d9bb MOV EAX,0xa82a60 */
    c->eip = 0x97d9c0u; recomp_jump(c, 0x96059du); return;  /* 0097d9c0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097d9e3(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa82a8cu;  /* 0097d9e3 MOV EAX,0xa82a8c */
    c->eip = 0x97d9e8u; recomp_jump(c, 0x96059du); return;  /* 0097d9e8 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097d9f8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa82ab8u;  /* 0097d9f8 MOV EAX,0xa82ab8 */
    c->eip = 0x97d9fdu; recomp_jump(c, 0x96059du); return;  /* 0097d9fd JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097da23(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa82ae4u;  /* 0097da23 MOV EAX,0xa82ae4 */
    c->eip = 0x97da28u; recomp_jump(c, 0x96059du); return;  /* 0097da28 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097da6d(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa82b28u;  /* 0097da6d MOV EAX,0xa82b28 */
    c->eip = 0x97da72u; recomp_jump(c, 0x96059du); return;  /* 0097da72 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097da88(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa82b4cu;  /* 0097da88 MOV EAX,0xa82b4c */
    c->eip = 0x97da8du; recomp_jump(c, 0x96059du); return;  /* 0097da8d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097dabe(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa82b80u;  /* 0097dabe MOV EAX,0xa82b80 */
    c->eip = 0x97dac3u; recomp_jump(c, 0x96059du); return;  /* 0097dac3 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097dae6(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa82bacu;  /* 0097dae6 MOV EAX,0xa82bac */
    c->eip = 0x97daebu; recomp_jump(c, 0x96059du); return;  /* 0097daeb JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097daf8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa82bd0u;  /* 0097daf8 MOV EAX,0xa82bd0 */
    c->eip = 0x97dafdu; recomp_jump(c, 0x96059du); return;  /* 0097dafd JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097db23(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa82bfcu;  /* 0097db23 MOV EAX,0xa82bfc */
    c->eip = 0x97db28u; recomp_jump(c, 0x96059du); return;  /* 0097db28 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097db3b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa82c20u;  /* 0097db3b MOV EAX,0xa82c20 */
    c->eip = 0x97db40u; recomp_jump(c, 0x96059du); return;  /* 0097db40 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097db6e(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa82c54u;  /* 0097db6e MOV EAX,0xa82c54 */
    c->eip = 0x97db73u; recomp_jump(c, 0x96059du); return;  /* 0097db73 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097db8e(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa82c78u;  /* 0097db8e MOV EAX,0xa82c78 */
    c->eip = 0x97db93u; recomp_jump(c, 0x96059du); return;  /* 0097db93 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097dbb6(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa82ca4u;  /* 0097dbb6 MOV EAX,0xa82ca4 */
    c->eip = 0x97dbbbu; recomp_jump(c, 0x96059du); return;  /* 0097dbbb JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097dbde(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa82cd8u;  /* 0097dbde MOV EAX,0xa82cd8 */
    c->eip = 0x97dbe3u; recomp_jump(c, 0x96059du); return;  /* 0097dbe3 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097dbf8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa82cfcu;  /* 0097dbf8 MOV EAX,0xa82cfc */
    c->eip = 0x97dbfdu; recomp_jump(c, 0x96059du); return;  /* 0097dbfd JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097dc20(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa82d28u;  /* 0097dc20 MOV EAX,0xa82d28 */
    c->eip = 0x97dc25u; recomp_jump(c, 0x96059du); return;  /* 0097dc25 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097dc38(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa82d4cu;  /* 0097dc38 MOV EAX,0xa82d4c */
    c->eip = 0x97dc3du; recomp_jump(c, 0x96059du); return;  /* 0097dc3d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097dc58(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa82d70u;  /* 0097dc58 MOV EAX,0xa82d70 */
    c->eip = 0x97dc5du; recomp_jump(c, 0x96059du); return;  /* 0097dc5d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097dc78(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa82d94u;  /* 0097dc78 MOV EAX,0xa82d94 */
    c->eip = 0x97dc7du; recomp_jump(c, 0x96059du); return;  /* 0097dc7d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097dcb1(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa82dc8u;  /* 0097dcb1 MOV EAX,0xa82dc8 */
    c->eip = 0x97dcb6u; recomp_jump(c, 0x96059du); return;  /* 0097dcb6 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097dcc8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa82decu;  /* 0097dcc8 MOV EAX,0xa82dec */
    c->eip = 0x97dccdu; recomp_jump(c, 0x96059du); return;  /* 0097dccd JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097dceb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa82e10u;  /* 0097dceb MOV EAX,0xa82e10 */
    c->eip = 0x97dcf0u; recomp_jump(c, 0x96059du); return;  /* 0097dcf0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097dd0b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa82e34u;  /* 0097dd0b MOV EAX,0xa82e34 */
    c->eip = 0x97dd10u; recomp_jump(c, 0x96059du); return;  /* 0097dd10 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097dd28(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa82e58u;  /* 0097dd28 MOV EAX,0xa82e58 */
    c->eip = 0x97dd2du; recomp_jump(c, 0x96059du); return;  /* 0097dd2d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097dd48(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa82e7cu;  /* 0097dd48 MOV EAX,0xa82e7c */
    c->eip = 0x97dd4du; recomp_jump(c, 0x96059du); return;  /* 0097dd4d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097dd68(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa82ea0u;  /* 0097dd68 MOV EAX,0xa82ea0 */
    c->eip = 0x97dd6du; recomp_jump(c, 0x96059du); return;  /* 0097dd6d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097dd9e(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa82ed4u;  /* 0097dd9e MOV EAX,0xa82ed4 */
    c->eip = 0x97dda3u; recomp_jump(c, 0x96059du); return;  /* 0097dda3 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097ddd1(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa82f08u;  /* 0097ddd1 MOV EAX,0xa82f08 */
    c->eip = 0x97ddd6u; recomp_jump(c, 0x96059du); return;  /* 0097ddd6 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097dde8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa82f2cu;  /* 0097dde8 MOV EAX,0xa82f2c */
    c->eip = 0x97ddedu; recomp_jump(c, 0x96059du); return;  /* 0097dded JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097de08(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa82f50u;  /* 0097de08 MOV EAX,0xa82f50 */
    c->eip = 0x97de0du; recomp_jump(c, 0x96059du); return;  /* 0097de0d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097de39(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa82f7cu;  /* 0097de39 MOV EAX,0xa82f7c */
    c->eip = 0x97de3eu; recomp_jump(c, 0x96059du); return;  /* 0097de3e JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097de85(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa82fb8u;  /* 0097de85 MOV EAX,0xa82fb8 */
    c->eip = 0x97de8au; recomp_jump(c, 0x96059du); return;  /* 0097de8a JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097de98(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa82fdcu;  /* 0097de98 MOV EAX,0xa82fdc */
    c->eip = 0x97de9du; recomp_jump(c, 0x96059du); return;  /* 0097de9d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097dee4(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa83020u;  /* 0097dee4 MOV EAX,0xa83020 */
    c->eip = 0x97dee9u; recomp_jump(c, 0x96059du); return;  /* 0097dee9 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097df1f(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8305cu;  /* 0097df1f MOV EAX,0xa8305c */
    c->eip = 0x97df24u; recomp_jump(c, 0x96059du); return;  /* 0097df24 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097df64(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa83090u;  /* 0097df64 MOV EAX,0xa83090 */
    c->eip = 0x97df69u; recomp_jump(c, 0x96059du); return;  /* 0097df69 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097df86(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa830bcu;  /* 0097df86 MOV EAX,0xa830bc */
    c->eip = 0x97df8bu; recomp_jump(c, 0x96059du); return;  /* 0097df8b JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097dfcf(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa83108u;  /* 0097dfcf MOV EAX,0xa83108 */
    c->eip = 0x97dfd4u; recomp_jump(c, 0x96059du); return;  /* 0097dfd4 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097e02a(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa83154u;  /* 0097e02a MOV EAX,0xa83154 */
    c->eip = 0x97e02fu; recomp_jump(c, 0x96059du); return;  /* 0097e02f JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097e056(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa83180u;  /* 0097e056 MOV EAX,0xa83180 */
    c->eip = 0x97e05bu; recomp_jump(c, 0x96059du); return;  /* 0097e05b JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097e073(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa831acu;  /* 0097e073 MOV EAX,0xa831ac */
    c->eip = 0x97e078u; recomp_jump(c, 0x96059du); return;  /* 0097e078 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097e10c(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa83218u;  /* 0097e10c MOV EAX,0xa83218 */
    c->eip = 0x97e111u; recomp_jump(c, 0x96059du); return;  /* 0097e111 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097e12b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8323cu;  /* 0097e12b MOV EAX,0xa8323c */
    c->eip = 0x97e130u; recomp_jump(c, 0x96059du); return;  /* 0097e130 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097e164(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa83270u;  /* 0097e164 MOV EAX,0xa83270 */
    c->eip = 0x97e169u; recomp_jump(c, 0x96059du); return;  /* 0097e169 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097e1e3(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa83308u;  /* 0097e1e3 MOV EAX,0xa83308 */
    c->eip = 0x97e1e8u; recomp_jump(c, 0x96059du); return;  /* 0097e1e8 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097e1fb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa83294u;  /* 0097e1fb MOV EAX,0xa83294 */
    c->eip = 0x97e200u; recomp_jump(c, 0x96059du); return;  /* 0097e200 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097e218(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8332cu;  /* 0097e218 MOV EAX,0xa8332c */
    c->eip = 0x97e21du; recomp_jump(c, 0x96059du); return;  /* 0097e21d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097e246(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa83358u;  /* 0097e246 MOV EAX,0xa83358 */
    c->eip = 0x97e24bu; recomp_jump(c, 0x96059du); return;  /* 0097e24b JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097e25b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8337cu;  /* 0097e25b MOV EAX,0xa8337c */
    c->eip = 0x97e260u; recomp_jump(c, 0x96059du); return;  /* 0097e260 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097e27b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa833a0u;  /* 0097e27b MOV EAX,0xa833a0 */
    c->eip = 0x97e280u; recomp_jump(c, 0x96059du); return;  /* 0097e280 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097e2ae(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa833d4u;  /* 0097e2ae MOV EAX,0xa833d4 */
    c->eip = 0x97e2b3u; recomp_jump(c, 0x96059du); return;  /* 0097e2b3 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097e2e9(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa83410u;  /* 0097e2e9 MOV EAX,0xa83410 */
    c->eip = 0x97e2eeu; recomp_jump(c, 0x96059du); return;  /* 0097e2ee JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097e30b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa83434u;  /* 0097e30b MOV EAX,0xa83434 */
    c->eip = 0x97e310u; recomp_jump(c, 0x96059du); return;  /* 0097e310 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097e349(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa83470u;  /* 0097e349 MOV EAX,0xa83470 */
    c->eip = 0x97e34eu; recomp_jump(c, 0x96059du); return;  /* 0097e34e JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097e373(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8349cu;  /* 0097e373 MOV EAX,0xa8349c */
    c->eip = 0x97e378u; recomp_jump(c, 0x96059du); return;  /* 0097e378 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097e396(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa834c8u;  /* 0097e396 MOV EAX,0xa834c8 */
    c->eip = 0x97e39bu; recomp_jump(c, 0x96059du); return;  /* 0097e39b JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097e3df(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa83514u;  /* 0097e3df MOV EAX,0xa83514 */
    c->eip = 0x97e3e4u; recomp_jump(c, 0x96059du); return;  /* 0097e3e4 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097e432(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa83560u;  /* 0097e432 MOV EAX,0xa83560 */
    c->eip = 0x97e437u; recomp_jump(c, 0x96059du); return;  /* 0097e437 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097e477(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa835a4u;  /* 0097e477 MOV EAX,0xa835a4 */
    c->eip = 0x97e47cu; recomp_jump(c, 0x96059du); return;  /* 0097e47c JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097e4b1(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa835d8u;  /* 0097e4b1 MOV EAX,0xa835d8 */
    c->eip = 0x97e4b6u; recomp_jump(c, 0x96059du); return;  /* 0097e4b6 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097eaae(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa83a44u;  /* 0097eaae MOV EAX,0xa83a44 */
    c->eip = 0x97eab3u; recomp_jump(c, 0x96059du); return;  /* 0097eab3 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097eb23(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa83aa8u;  /* 0097eb23 MOV EAX,0xa83aa8 */
    c->eip = 0x97eb28u; recomp_jump(c, 0x96059du); return;  /* 0097eb28 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097eb88(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa83b04u;  /* 0097eb88 MOV EAX,0xa83b04 */
    c->eip = 0x97eb8du; recomp_jump(c, 0x96059du); return;  /* 0097eb8d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097ecf5(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa83c18u;  /* 0097ecf5 MOV EAX,0xa83c18 */
    c->eip = 0x97ecfau; recomp_jump(c, 0x96059du); return;  /* 0097ecfa JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097ee3f(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa83d1cu;  /* 0097ee3f MOV EAX,0xa83d1c */
    c->eip = 0x97ee44u; recomp_jump(c, 0x96059du); return;  /* 0097ee44 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097ee92(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa83d68u;  /* 0097ee92 MOV EAX,0xa83d68 */
    c->eip = 0x97ee97u; recomp_jump(c, 0x96059du); return;  /* 0097ee97 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097ef71(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa83e1cu;  /* 0097ef71 MOV EAX,0xa83e1c */
    c->eip = 0x97ef76u; recomp_jump(c, 0x96059du); return;  /* 0097ef76 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097ef88(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa83e40u;  /* 0097ef88 MOV EAX,0xa83e40 */
    c->eip = 0x97ef8du; recomp_jump(c, 0x96059du); return;  /* 0097ef8d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097efb8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa83e74u;  /* 0097efb8 MOV EAX,0xa83e74 */
    c->eip = 0x97efbdu; recomp_jump(c, 0x96059du); return;  /* 0097efbd JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097eff0(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa83eb0u;  /* 0097eff0 MOV EAX,0xa83eb0 */
    c->eip = 0x97eff5u; recomp_jump(c, 0x96059du); return;  /* 0097eff5 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097f00b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa83ed4u;  /* 0097f00b MOV EAX,0xa83ed4 */
    c->eip = 0x97f010u; recomp_jump(c, 0x96059du); return;  /* 0097f010 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097f028(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa83ef8u;  /* 0097f028 MOV EAX,0xa83ef8 */
    c->eip = 0x97f02du; recomp_jump(c, 0x96059du); return;  /* 0097f02d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097f178(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa83fecu;  /* 0097f178 MOV EAX,0xa83fec */
    c->eip = 0x97f17du; recomp_jump(c, 0x96059du); return;  /* 0097f17d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097f282(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa840a0u;  /* 0097f282 MOV EAX,0xa840a0 */
    c->eip = 0x97f287u; recomp_jump(c, 0x96059du); return;  /* 0097f287 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097f29b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa840c4u;  /* 0097f29b MOV EAX,0xa840c4 */
    c->eip = 0x97f2a0u; recomp_jump(c, 0x96059du); return;  /* 0097f2a0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097f313(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa84128u;  /* 0097f313 MOV EAX,0xa84128 */
    c->eip = 0x97f318u; recomp_jump(c, 0x96059du); return;  /* 0097f318 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097f344(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8415cu;  /* 0097f344 MOV EAX,0xa8415c */
    c->eip = 0x97f349u; recomp_jump(c, 0x96059du); return;  /* 0097f349 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097f36e(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa84238u;  /* 0097f36e MOV EAX,0xa84238 */
    c->eip = 0x97f373u; recomp_jump(c, 0x96059du); return;  /* 0097f373 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097f388(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa84180u;  /* 0097f388 MOV EAX,0xa84180 */
    c->eip = 0x97f38du; recomp_jump(c, 0x96059du); return;  /* 0097f38d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097f3a0(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa84204u;  /* 0097f3a0 MOV EAX,0xa84204 */
    c->eip = 0x97f3a5u; recomp_jump(c, 0x96059du); return;  /* 0097f3a5 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097f3b8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8425cu;  /* 0097f3b8 MOV EAX,0xa8425c */
    c->eip = 0x97f3bdu; recomp_jump(c, 0x96059du); return;  /* 0097f3bd JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097f3d8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa84280u;  /* 0097f3d8 MOV EAX,0xa84280 */
    c->eip = 0x97f3ddu; recomp_jump(c, 0x96059du); return;  /* 0097f3dd JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097f406(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa842acu;  /* 0097f406 MOV EAX,0xa842ac */
    c->eip = 0x97f40bu; recomp_jump(c, 0x96059du); return;  /* 0097f40b JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097f41b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa842d0u;  /* 0097f41b MOV EAX,0xa842d0 */
    c->eip = 0x97f420u; recomp_jump(c, 0x96059du); return;  /* 0097f420 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097f43b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa842f4u;  /* 0097f43b MOV EAX,0xa842f4 */
    c->eip = 0x97f440u; recomp_jump(c, 0x96059du); return;  /* 0097f440 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097f471(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa84328u;  /* 0097f471 MOV EAX,0xa84328 */
    c->eip = 0x97f476u; recomp_jump(c, 0x96059du); return;  /* 0097f476 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097f488(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8434cu;  /* 0097f488 MOV EAX,0xa8434c */
    c->eip = 0x97f48du; recomp_jump(c, 0x96059du); return;  /* 0097f48d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097f4a8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa84370u;  /* 0097f4a8 MOV EAX,0xa84370 */
    c->eip = 0x97f4adu; recomp_jump(c, 0x96059du); return;  /* 0097f4ad JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097f4c8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa84394u;  /* 0097f4c8 MOV EAX,0xa84394 */
    c->eip = 0x97f4cdu; recomp_jump(c, 0x96059du); return;  /* 0097f4cd JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097f4e8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa843b8u;  /* 0097f4e8 MOV EAX,0xa843b8 */
    c->eip = 0x97f4edu; recomp_jump(c, 0x96059du); return;  /* 0097f4ed JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097f52c(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa843f4u;  /* 0097f52c MOV EAX,0xa843f4 */
    c->eip = 0x97f531u; recomp_jump(c, 0x96059du); return;  /* 0097f531 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097f548(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa84418u;  /* 0097f548 MOV EAX,0xa84418 */
    c->eip = 0x97f54du; recomp_jump(c, 0x96059du); return;  /* 0097f54d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097f568(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8443cu;  /* 0097f568 MOV EAX,0xa8443c */
    c->eip = 0x97f56du; recomp_jump(c, 0x96059du); return;  /* 0097f56d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097f590(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa84468u;  /* 0097f590 MOV EAX,0xa84468 */
    c->eip = 0x97f595u; recomp_jump(c, 0x96059du); return;  /* 0097f595 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097f5ab(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8448cu;  /* 0097f5ab MOV EAX,0xa8448c */
    c->eip = 0x97f5b0u; recomp_jump(c, 0x96059du); return;  /* 0097f5b0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097f5cb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa844b0u;  /* 0097f5cb MOV EAX,0xa844b0 */
    c->eip = 0x97f5d0u; recomp_jump(c, 0x96059du); return;  /* 0097f5d0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097f5e8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa844d4u;  /* 0097f5e8 MOV EAX,0xa844d4 */
    c->eip = 0x97f5edu; recomp_jump(c, 0x96059du); return;  /* 0097f5ed JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097f61e(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa84500u;  /* 0097f61e MOV EAX,0xa84500 */
    c->eip = 0x97f623u; recomp_jump(c, 0x96059du); return;  /* 0097f623 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097f676(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa845a0u;  /* 0097f676 MOV EAX,0xa845a0 */
    c->eip = 0x97f67bu; recomp_jump(c, 0x96059du); return;  /* 0097f67b JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097f688(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa84524u;  /* 0097f688 MOV EAX,0xa84524 */
    c->eip = 0x97f68du; recomp_jump(c, 0x96059du); return;  /* 0097f68d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097f6ab(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa84548u;  /* 0097f6ab MOV EAX,0xa84548 */
    c->eip = 0x97f6b0u; recomp_jump(c, 0x96059du); return;  /* 0097f6b0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097f6c8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8456cu;  /* 0097f6c8 MOV EAX,0xa8456c */
    c->eip = 0x97f6cdu; recomp_jump(c, 0x96059du); return;  /* 0097f6cd JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097f701(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa845ccu;  /* 0097f701 MOV EAX,0xa845cc */
    c->eip = 0x97f706u; recomp_jump(c, 0x96059du); return;  /* 0097f706 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097f726(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa845f0u;  /* 0097f726 MOV EAX,0xa845f0 */
    c->eip = 0x97f72bu; recomp_jump(c, 0x96059du); return;  /* 0097f72b JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097f789(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa84644u;  /* 0097f789 MOV EAX,0xa84644 */
    c->eip = 0x97f78eu; recomp_jump(c, 0x96059du); return;  /* 0097f78e JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097f82a(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa846c0u;  /* 0097f82a MOV EAX,0xa846c0 */
    c->eip = 0x97f82fu; recomp_jump(c, 0x96059du); return;  /* 0097f82f JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097f85e(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa84718u;  /* 0097f85e MOV EAX,0xa84718 */
    c->eip = 0x97f863u; recomp_jump(c, 0x96059du); return;  /* 0097f863 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097f880(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa84744u;  /* 0097f880 MOV EAX,0xa84744 */
    c->eip = 0x97f885u; recomp_jump(c, 0x96059du); return;  /* 0097f885 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097f903(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa847b0u;  /* 0097f903 MOV EAX,0xa847b0 */
    c->eip = 0x97f908u; recomp_jump(c, 0x96059du); return;  /* 0097f908 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097f979(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa8482cu;  /* 0097f979 MOV EAX,0xa8482c */
    c->eip = 0x97f97eu; recomp_jump(c, 0x96059du); return;  /* 0097f97e JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097fa3a(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa848e0u;  /* 0097fa3a MOV EAX,0xa848e0 */
    c->eip = 0x97fa3fu; recomp_jump(c, 0x96059du); return;  /* 0097fa3f JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097fab9(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa84954u;  /* 0097fab9 MOV EAX,0xa84954 */
    c->eip = 0x97fabeu; recomp_jump(c, 0x96059du); return;  /* 0097fabe JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097fb36(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa849c0u;  /* 0097fb36 MOV EAX,0xa849c0 */
    c->eip = 0x97fb3bu; recomp_jump(c, 0x96059du); return;  /* 0097fb3b JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097fbbf(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa84a4cu;  /* 0097fbbf MOV EAX,0xa84a4c */
    c->eip = 0x97fbc4u; recomp_jump(c, 0x96059du); return;  /* 0097fbc4 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097fbdb(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa846e4u;  /* 0097fbdb MOV EAX,0xa846e4 */
    c->eip = 0x97fbe0u; recomp_jump(c, 0x96059du); return;  /* 0097fbe0 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097fc03(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa84a78u;  /* 0097fc03 MOV EAX,0xa84a78 */
    c->eip = 0x97fc08u; recomp_jump(c, 0x96059du); return;  /* 0097fc08 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097fc18(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa84a9cu;  /* 0097fc18 MOV EAX,0xa84a9c */
    c->eip = 0x97fc1du; recomp_jump(c, 0x96059du); return;  /* 0097fc1d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097fc5b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa84ae0u;  /* 0097fc5b MOV EAX,0xa84ae0 */
    c->eip = 0x97fc60u; recomp_jump(c, 0x96059du); return;  /* 0097fc60 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097fca4(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa84e00u;  /* 0097fca4 MOV EAX,0xa84e00 */
    c->eip = 0x97fca9u; recomp_jump(c, 0x96059du); return;  /* 0097fca9 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097fcb8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa84b04u;  /* 0097fcb8 MOV EAX,0xa84b04 */
    c->eip = 0x97fcbdu; recomp_jump(c, 0x96059du); return;  /* 0097fcbd JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097fcd0(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa84b54u;  /* 0097fcd0 MOV EAX,0xa84b54 */
    c->eip = 0x97fcd5u; recomp_jump(c, 0x96059du); return;  /* 0097fcd5 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097fce0(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa84ba4u;  /* 0097fce0 MOV EAX,0xa84ba4 */
    c->eip = 0x97fce5u; recomp_jump(c, 0x96059du); return;  /* 0097fce5 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097fd01(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa84bc8u;  /* 0097fd01 MOV EAX,0xa84bc8 */
    c->eip = 0x97fd06u; recomp_jump(c, 0x96059du); return;  /* 0097fd06 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097fd21(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa84c20u;  /* 0097fd21 MOV EAX,0xa84c20 */
    c->eip = 0x97fd26u; recomp_jump(c, 0x96059du); return;  /* 0097fd26 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097fd30(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa84c70u;  /* 0097fd30 MOV EAX,0xa84c70 */
    c->eip = 0x97fd35u; recomp_jump(c, 0x96059du); return;  /* 0097fd35 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097fda3(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa84cd4u;  /* 0097fda3 MOV EAX,0xa84cd4 */
    c->eip = 0x97fda8u; recomp_jump(c, 0x96059du); return;  /* 0097fda8 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097fdce(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa84d00u;  /* 0097fdce MOV EAX,0xa84d00 */
    c->eip = 0x97fdd3u; recomp_jump(c, 0x96059du); return;  /* 0097fdd3 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097fdfe(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa84d2cu;  /* 0097fdfe MOV EAX,0xa84d2c */
    c->eip = 0x97fe03u; recomp_jump(c, 0x96059du); return;  /* 0097fe03 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097fe26(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa84d50u;  /* 0097fe26 MOV EAX,0xa84d50 */
    c->eip = 0x97fe2bu; recomp_jump(c, 0x96059du); return;  /* 0097fe2b JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097fe3b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa84d98u;  /* 0097fe3b MOV EAX,0xa84d98 */
    c->eip = 0x97fe40u; recomp_jump(c, 0x96059du); return;  /* 0097fe40 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097fe5b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa84d74u;  /* 0097fe5b MOV EAX,0xa84d74 */
    c->eip = 0x97fe60u; recomp_jump(c, 0x96059du); return;  /* 0097fe60 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097fe7e(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa84dbcu;  /* 0097fe7e MOV EAX,0xa84dbc */
    c->eip = 0x97fe83u; recomp_jump(c, 0x96059du); return;  /* 0097fe83 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097fe98(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa84e24u;  /* 0097fe98 MOV EAX,0xa84e24 */
    c->eip = 0x97fe9du; recomp_jump(c, 0x96059du); return;  /* 0097fe9d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097fec3(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa84e50u;  /* 0097fec3 MOV EAX,0xa84e50 */
    c->eip = 0x97fec8u; recomp_jump(c, 0x96059du); return;  /* 0097fec8 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097fed8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa84e74u;  /* 0097fed8 MOV EAX,0xa84e74 */
    c->eip = 0x97feddu; recomp_jump(c, 0x96059du); return;  /* 0097fedd JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097ff5b(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa84ed8u;  /* 0097ff5b MOV EAX,0xa84ed8 */
    c->eip = 0x97ff60u; recomp_jump(c, 0x96059du); return;  /* 0097ff60 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097ff83(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa84f04u;  /* 0097ff83 MOV EAX,0xa84f04 */
    c->eip = 0x97ff88u; recomp_jump(c, 0x96059du); return;  /* 0097ff88 JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097ff98(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa84f28u;  /* 0097ff98 MOV EAX,0xa84f28 */
    c->eip = 0x97ff9du; recomp_jump(c, 0x96059du); return;  /* 0097ff9d JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097ffb8(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa84f4cu;  /* 0097ffb8 MOV EAX,0xa84f4c */
    c->eip = 0x97ffbdu; recomp_jump(c, 0x96059du); return;  /* 0097ffbd JMP 0x96059d */
}
__attribute__((noinline)) void fn_0097ffe3(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa84f78u;  /* 0097ffe3 MOV EAX,0xa84f78 */
    c->eip = 0x97ffe8u; recomp_jump(c, 0x96059du); return;  /* 0097ffe8 JMP 0x96059d */
}
bool unit_00979343(X86* c, uint32_t va) {
    switch (va) {
    case 0x979343: fn_00979343(c); return true;
    case 0x97937f: fn_0097937f(c); return true;
    case 0x9793a3: fn_009793a3(c); return true;
    case 0x9793c3: fn_009793c3(c); return true;
    case 0x9793ff: fn_009793ff(c); return true;
    case 0x979426: fn_00979426(c); return true;
    case 0x97943e: fn_0097943e(c); return true;
    case 0x979458: fn_00979458(c); return true;
    case 0x97953b: fn_0097953b(c); return true;
    case 0x979560: fn_00979560(c); return true;
    case 0x9795af: fn_009795af(c); return true;
    case 0x9795c8: fn_009795c8(c); return true;
    case 0x9795eb: fn_009795eb(c); return true;
    case 0x979608: fn_00979608(c); return true;
    case 0x979652: fn_00979652(c); return true;
    case 0x9796b6: fn_009796b6(c); return true;
    case 0x9796de: fn_009796de(c); return true;
    case 0x9796f8: fn_009796f8(c); return true;
    case 0x97973f: fn_0097973f(c); return true;
    case 0x979842: fn_00979842(c); return true;
    case 0x97989a: fn_0097989a(c); return true;
    case 0x9798dc: fn_009798dc(c); return true;
    case 0x9799bb: fn_009799bb(c); return true;
    case 0x979a0f: fn_00979a0f(c); return true;
    case 0x979aeb: fn_00979aeb(c); return true;
    case 0x979b3f: fn_00979b3f(c); return true;
    case 0x979bf4: fn_00979bf4(c); return true;
    case 0x979c34: fn_00979c34(c); return true;
    case 0x979ce4: fn_00979ce4(c); return true;
    case 0x979d24: fn_00979d24(c); return true;
    case 0x979d46: fn_00979d46(c); return true;
    case 0x979d58: fn_00979d58(c); return true;
    case 0x979d78: fn_00979d78(c); return true;
    case 0x979de6: fn_00979de6(c); return true;
    case 0x979e00: fn_00979e00(c); return true;
    case 0x979e2e: fn_00979e2e(c); return true;
    case 0x979f0b: fn_00979f0b(c); return true;
    case 0x979f5f: fn_00979f5f(c); return true;
    case 0x979f78: fn_00979f78(c); return true;
    case 0x979fbf: fn_00979fbf(c); return true;
    case 0x979fee: fn_00979fee(c); return true;
    case 0x97a061: fn_0097a061(c); return true;
    case 0x97a094: fn_0097a094(c); return true;
    case 0x97a102: fn_0097a102(c); return true;
    case 0x97a22d: fn_0097a22d(c); return true;
    case 0x97a29b: fn_0097a29b(c); return true;
    case 0x97a2c3: fn_0097a2c3(c); return true;
    case 0x97a2ff: fn_0097a2ff(c); return true;
    case 0x97a318: fn_0097a318(c); return true;
    case 0x97a338: fn_0097a338(c); return true;
    case 0x97a35b: fn_0097a35b(c); return true;
    case 0x97a386: fn_0097a386(c); return true;
    case 0x97a39b: fn_0097a39b(c); return true;
    case 0x97a3b8: fn_0097a3b8(c); return true;
    case 0x97a3d8: fn_0097a3d8(c); return true;
    case 0x97a411: fn_0097a411(c); return true;
    case 0x97a42b: fn_0097a42b(c); return true;
    case 0x97a45e: fn_0097a45e(c); return true;
    case 0x97a47b: fn_0097a47b(c); return true;
    case 0x97a49b: fn_0097a49b(c); return true;
    case 0x97a4bb: fn_0097a4bb(c); return true;
    case 0x97a4d8: fn_0097a4d8(c); return true;
    case 0x97a503: fn_0097a503(c); return true;
    case 0x97a51b: fn_0097a51b(c); return true;
    case 0x97a564: fn_0097a564(c); return true;
    case 0x97a58e: fn_0097a58e(c); return true;
    case 0x97a5bc: fn_0097a5bc(c); return true;
    case 0x97a5d8: fn_0097a5d8(c); return true;
    case 0x97a842: fn_0097a842(c); return true;
    case 0x97a866: fn_0097a866(c); return true;
    case 0x97a878: fn_0097a878(c); return true;
    case 0x97a8ca: fn_0097a8ca(c); return true;
    case 0x97a901: fn_0097a901(c); return true;
    case 0x97a956: fn_0097a956(c); return true;
    case 0x97a968: fn_0097a968(c); return true;
    case 0x97a988: fn_0097a988(c); return true;
    case 0x97a9cf: fn_0097a9cf(c); return true;
    case 0x97a9eb: fn_0097a9eb(c); return true;
    case 0x97ac44: fn_0097ac44(c); return true;
    case 0x97ac5b: fn_0097ac5b(c); return true;
    case 0x97ac8e: fn_0097ac8e(c); return true;
    case 0x97acda: fn_0097acda(c); return true;
    case 0x97acf8: fn_0097acf8(c); return true;
    case 0x97ad47: fn_0097ad47(c); return true;
    case 0x97ad6b: fn_0097ad6b(c); return true;
    case 0x97ad96: fn_0097ad96(c); return true;
    case 0x97ada8: fn_0097ada8(c); return true;
    case 0x97adc8: fn_0097adc8(c); return true;
    case 0x97ade8: fn_0097ade8(c); return true;
    case 0x97ae0b: fn_0097ae0b(c); return true;
    case 0x97ae36: fn_0097ae36(c); return true;
    case 0x97ae8b: fn_0097ae8b(c); return true;
    case 0x97aeb3: fn_0097aeb3(c); return true;
    case 0x97aecb: fn_0097aecb(c); return true;
    case 0x97aeee: fn_0097aeee(c); return true;
    case 0x97af08: fn_0097af08(c); return true;
    case 0x97af28: fn_0097af28(c); return true;
    case 0x97afa4: fn_0097afa4(c); return true;
    case 0x97aff7: fn_0097aff7(c); return true;
    case 0x97b06c: fn_0097b06c(c); return true;
    case 0x97b0d1: fn_0097b0d1(c); return true;
    case 0x97b123: fn_0097b123(c); return true;
    case 0x97b15a: fn_0097b15a(c); return true;
    case 0x97b1b5: fn_0097b1b5(c); return true;
    case 0x97b1e1: fn_0097b1e1(c); return true;
    case 0x97b1f8: fn_0097b1f8(c); return true;
    case 0x97b22b: fn_0097b22b(c); return true;
    case 0x97b248: fn_0097b248(c); return true;
    case 0x97b289: fn_0097b289(c); return true;
    case 0x97b2c9: fn_0097b2c9(c); return true;
    case 0x97b2f3: fn_0097b2f3(c); return true;
    case 0x97b30b: fn_0097b30b(c); return true;
    case 0x97b333: fn_0097b333(c); return true;
    case 0x97b369: fn_0097b369(c); return true;
    case 0x97b388: fn_0097b388(c); return true;
    case 0x97b3ab: fn_0097b3ab(c); return true;
    case 0x97b3c8: fn_0097b3c8(c); return true;
    case 0x97b401: fn_0097b401(c); return true;
    case 0x97b41b: fn_0097b41b(c); return true;
    case 0x97b44e: fn_0097b44e(c); return true;
    case 0x97b468: fn_0097b468(c); return true;
    case 0x97b493: fn_0097b493(c); return true;
    case 0x97b4b6: fn_0097b4b6(c); return true;
    case 0x97b4c8: fn_0097b4c8(c); return true;
    case 0x97b4fc: fn_0097b4fc(c); return true;
    case 0x97b52b: fn_0097b52b(c); return true;
    case 0x97b548: fn_0097b548(c); return true;
    case 0x97b568: fn_0097b568(c); return true;
    case 0x97b58b: fn_0097b58b(c); return true;
    case 0x97b5ca: fn_0097b5ca(c); return true;
    case 0x97b5eb: fn_0097b5eb(c); return true;
    case 0x97b616: fn_0097b616(c); return true;
    case 0x97b649: fn_0097b649(c); return true;
    case 0x97b676: fn_0097b676(c); return true;
    case 0x97b688: fn_0097b688(c); return true;
    case 0x97b6a8: fn_0097b6a8(c); return true;
    case 0x97b6f7: fn_0097b6f7(c); return true;
    case 0x97b726: fn_0097b726(c); return true;
    case 0x97b738: fn_0097b738(c); return true;
    case 0x97b758: fn_0097b758(c); return true;
    case 0x97b78e: fn_0097b78e(c); return true;
    case 0x97b7b3: fn_0097b7b3(c); return true;
    case 0x97b7cb: fn_0097b7cb(c); return true;
    case 0x97b801: fn_0097b801(c); return true;
    case 0x97b818: fn_0097b818(c); return true;
    case 0x97b838: fn_0097b838(c); return true;
    case 0x97b858: fn_0097b858(c); return true;
    case 0x97b87b: fn_0097b87b(c); return true;
    case 0x97b89b: fn_0097b89b(c); return true;
    case 0x97b8c3: fn_0097b8c3(c); return true;
    case 0x97b8ee: fn_0097b8ee(c); return true;
    case 0x97b90b: fn_0097b90b(c); return true;
    case 0x97b928: fn_0097b928(c); return true;
    case 0x97b94b: fn_0097b94b(c); return true;
    case 0x97b968: fn_0097b968(c); return true;
    case 0x97b9b4: fn_0097b9b4(c); return true;
    case 0x97b9db: fn_0097b9db(c); return true;
    case 0x97ba5b: fn_0097ba5b(c); return true;
    case 0x97ba88: fn_0097ba88(c); return true;
    case 0x97bae2: fn_0097bae2(c); return true;
    case 0x97bb35: fn_0097bb35(c); return true;
    case 0x97bb69: fn_0097bb69(c); return true;
    case 0x97bba9: fn_0097bba9(c); return true;
    case 0x97bbc8: fn_0097bbc8(c); return true;
    case 0x97bbe8: fn_0097bbe8(c); return true;
    case 0x97bc0b: fn_0097bc0b(c); return true;
    case 0x97bc28: fn_0097bc28(c); return true;
    case 0x97bcc8: fn_0097bcc8(c); return true;
    case 0x97bcf6: fn_0097bcf6(c); return true;
    case 0x97bd0b: fn_0097bd0b(c); return true;
    case 0x97bd28: fn_0097bd28(c); return true;
    case 0x97bd48: fn_0097bd48(c); return true;
    case 0x97bdbb: fn_0097bdbb(c); return true;
    case 0x97bddb: fn_0097bddb(c); return true;
    case 0x97bdf8: fn_0097bdf8(c); return true;
    case 0x97be23: fn_0097be23(c); return true;
    case 0x97be4e: fn_0097be4e(c); return true;
    case 0x97be9a: fn_0097be9a(c); return true;
    case 0x97beb8: fn_0097beb8(c); return true;
    case 0x97bed8: fn_0097bed8(c); return true;
    case 0x97bef8: fn_0097bef8(c); return true;
    case 0x97bf1b: fn_0097bf1b(c); return true;
    case 0x97bf3b: fn_0097bf3b(c); return true;
    case 0x97bf5b: fn_0097bf5b(c); return true;
    case 0x97bf7b: fn_0097bf7b(c); return true;
    case 0x97bfa9: fn_0097bfa9(c); return true;
    case 0x97bfc8: fn_0097bfc8(c); return true;
    case 0x97bfe8: fn_0097bfe8(c); return true;
    case 0x97c008: fn_0097c008(c); return true;
    case 0x97c028: fn_0097c028(c); return true;
    case 0x97c061: fn_0097c061(c); return true;
    case 0x97c07b: fn_0097c07b(c); return true;
    case 0x97c0a6: fn_0097c0a6(c); return true;
    case 0x97c0c8: fn_0097c0c8(c); return true;
    case 0x97c0eb: fn_0097c0eb(c); return true;
    case 0x97c145: fn_0097c145(c); return true;
    case 0x97c16b: fn_0097c16b(c); return true;
    case 0x97c18b: fn_0097c18b(c); return true;
    case 0x97c1c1: fn_0097c1c1(c); return true;
    case 0x97c1f1: fn_0097c1f1(c); return true;
    case 0x97c20b: fn_0097c20b(c); return true;
    case 0x97c22b: fn_0097c22b(c); return true;
    case 0x97c24b: fn_0097c24b(c); return true;
    case 0x97c268: fn_0097c268(c); return true;
    case 0x97c290: fn_0097c290(c); return true;
    case 0x97c2ab: fn_0097c2ab(c); return true;
    case 0x97c302: fn_0097c302(c); return true;
    case 0x97c320: fn_0097c320(c); return true;
    case 0x97c338: fn_0097c338(c); return true;
    case 0x97c358: fn_0097c358(c); return true;
    case 0x97c38e: fn_0097c38e(c); return true;
    case 0x97c3cc: fn_0097c3cc(c); return true;
    case 0x97c3eb: fn_0097c3eb(c); return true;
    case 0x97c40b: fn_0097c40b(c); return true;
    case 0x97c45a: fn_0097c45a(c); return true;
    case 0x97c48e: fn_0097c48e(c); return true;
    case 0x97c5b3: fn_0097c5b3(c); return true;
    case 0x97c63d: fn_0097c63d(c); return true;
    case 0x97c679: fn_0097c679(c); return true;
    case 0x97c698: fn_0097c698(c); return true;
    case 0x97c6cc: fn_0097c6cc(c); return true;
    case 0x97c736: fn_0097c736(c); return true;
    case 0x97c75e: fn_0097c75e(c); return true;
    case 0x97c77b: fn_0097c77b(c); return true;
    case 0x97c7fc: fn_0097c7fc(c); return true;
    case 0x97c958: fn_0097c958(c); return true;
    case 0x97c9bd: fn_0097c9bd(c); return true;
    case 0x97ca02: fn_0097ca02(c); return true;
    case 0x97ca66: fn_0097ca66(c); return true;
    case 0x97ca8e: fn_0097ca8e(c); return true;
    case 0x97cab3: fn_0097cab3(c); return true;
    case 0x97cacb: fn_0097cacb(c); return true;
    case 0x97cafe: fn_0097cafe(c); return true;
    case 0x97cb1b: fn_0097cb1b(c); return true;
    case 0x97cb4e: fn_0097cb4e(c); return true;
    case 0x97cbb6: fn_0097cbb6(c); return true;
    case 0x97cc3d: fn_0097cc3d(c); return true;
    case 0x97cc79: fn_0097cc79(c); return true;
    case 0x97ccae: fn_0097ccae(c); return true;
    case 0x97cccb: fn_0097cccb(c); return true;
    case 0x97cd1a: fn_0097cd1a(c); return true;
    case 0x97cd40: fn_0097cd40(c); return true;
    case 0x97cd60: fn_0097cd60(c); return true;
    case 0x97cd78: fn_0097cd78(c); return true;
    case 0x97cd98: fn_0097cd98(c); return true;
    case 0x97cdb8: fn_0097cdb8(c); return true;
    case 0x97cddb: fn_0097cddb(c); return true;
    case 0x97cdf8: fn_0097cdf8(c); return true;
    case 0x97ce3a: fn_0097ce3a(c); return true;
    case 0x97ce5b: fn_0097ce5b(c); return true;
    case 0x97ce8b: fn_0097ce8b(c); return true;
    case 0x97ced8: fn_0097ced8(c); return true;
    case 0x97cf1b: fn_0097cf1b(c); return true;
    case 0x97cf6a: fn_0097cf6a(c); return true;
    case 0x97cf93: fn_0097cf93(c); return true;
    case 0x97cfa0: fn_0097cfa0(c); return true;
    case 0x97cfea: fn_0097cfea(c); return true;
    case 0x97d070: fn_0097d070(c); return true;
    case 0x97d0a9: fn_0097d0a9(c); return true;
    case 0x97d0d6: fn_0097d0d6(c); return true;
    case 0x97d0eb: fn_0097d0eb(c); return true;
    case 0x97d13f: fn_0097d13f(c); return true;
    case 0x97d171: fn_0097d171(c); return true;
    case 0x97d188: fn_0097d188(c); return true;
    case 0x97d1be: fn_0097d1be(c); return true;
    case 0x97d1f1: fn_0097d1f1(c); return true;
    case 0x97d26c: fn_0097d26c(c); return true;
    case 0x97d2b4: fn_0097d2b4(c); return true;
    case 0x97d2cb: fn_0097d2cb(c); return true;
    case 0x97d2f6: fn_0097d2f6(c); return true;
    case 0x97d308: fn_0097d308(c); return true;
    case 0x97d43c: fn_0097d43c(c); return true;
    case 0x97d518: fn_0097d518(c); return true;
    case 0x97d565: fn_0097d565(c); return true;
    case 0x97d5c8: fn_0097d5c8(c); return true;
    case 0x97d5eb: fn_0097d5eb(c); return true;
    case 0x97d608: fn_0097d608(c); return true;
    case 0x97d630: fn_0097d630(c); return true;
    case 0x97d66f: fn_0097d66f(c); return true;
    case 0x97d693: fn_0097d693(c); return true;
    case 0x97d6ab: fn_0097d6ab(c); return true;
    case 0x97d6fa: fn_0097d6fa(c); return true;
    case 0x97d71b: fn_0097d71b(c); return true;
    case 0x97d738: fn_0097d738(c); return true;
    case 0x97d75b: fn_0097d75b(c); return true;
    case 0x97d783: fn_0097d783(c); return true;
    case 0x97d798: fn_0097d798(c); return true;
    case 0x97d7b8: fn_0097d7b8(c); return true;
    case 0x97d7e6: fn_0097d7e6(c); return true;
    case 0x97d7fb: fn_0097d7fb(c); return true;
    case 0x97d81b: fn_0097d81b(c); return true;
    case 0x97d838: fn_0097d838(c); return true;
    case 0x97d858: fn_0097d858(c); return true;
    case 0x97d878: fn_0097d878(c); return true;
    case 0x97d898: fn_0097d898(c); return true;
    case 0x97d8ed: fn_0097d8ed(c); return true;
    case 0x97d90b: fn_0097d90b(c); return true;
    case 0x97d933: fn_0097d933(c); return true;
    case 0x97d948: fn_0097d948(c); return true;
    case 0x97d970: fn_0097d970(c); return true;
    case 0x97d988: fn_0097d988(c); return true;
    case 0x97d9bb: fn_0097d9bb(c); return true;
    case 0x97d9e3: fn_0097d9e3(c); return true;
    case 0x97d9f8: fn_0097d9f8(c); return true;
    case 0x97da23: fn_0097da23(c); return true;
    case 0x97da6d: fn_0097da6d(c); return true;
    case 0x97da88: fn_0097da88(c); return true;
    case 0x97dabe: fn_0097dabe(c); return true;
    case 0x97dae6: fn_0097dae6(c); return true;
    case 0x97daf8: fn_0097daf8(c); return true;
    case 0x97db23: fn_0097db23(c); return true;
    case 0x97db3b: fn_0097db3b(c); return true;
    case 0x97db6e: fn_0097db6e(c); return true;
    case 0x97db8e: fn_0097db8e(c); return true;
    case 0x97dbb6: fn_0097dbb6(c); return true;
    case 0x97dbde: fn_0097dbde(c); return true;
    case 0x97dbf8: fn_0097dbf8(c); return true;
    case 0x97dc20: fn_0097dc20(c); return true;
    case 0x97dc38: fn_0097dc38(c); return true;
    case 0x97dc58: fn_0097dc58(c); return true;
    case 0x97dc78: fn_0097dc78(c); return true;
    case 0x97dcb1: fn_0097dcb1(c); return true;
    case 0x97dcc8: fn_0097dcc8(c); return true;
    case 0x97dceb: fn_0097dceb(c); return true;
    case 0x97dd0b: fn_0097dd0b(c); return true;
    case 0x97dd28: fn_0097dd28(c); return true;
    case 0x97dd48: fn_0097dd48(c); return true;
    case 0x97dd68: fn_0097dd68(c); return true;
    case 0x97dd9e: fn_0097dd9e(c); return true;
    case 0x97ddd1: fn_0097ddd1(c); return true;
    case 0x97dde8: fn_0097dde8(c); return true;
    case 0x97de08: fn_0097de08(c); return true;
    case 0x97de39: fn_0097de39(c); return true;
    case 0x97de85: fn_0097de85(c); return true;
    case 0x97de98: fn_0097de98(c); return true;
    case 0x97dee4: fn_0097dee4(c); return true;
    case 0x97df1f: fn_0097df1f(c); return true;
    case 0x97df64: fn_0097df64(c); return true;
    case 0x97df86: fn_0097df86(c); return true;
    case 0x97dfcf: fn_0097dfcf(c); return true;
    case 0x97e02a: fn_0097e02a(c); return true;
    case 0x97e056: fn_0097e056(c); return true;
    case 0x97e073: fn_0097e073(c); return true;
    case 0x97e10c: fn_0097e10c(c); return true;
    case 0x97e12b: fn_0097e12b(c); return true;
    case 0x97e164: fn_0097e164(c); return true;
    case 0x97e1e3: fn_0097e1e3(c); return true;
    case 0x97e1fb: fn_0097e1fb(c); return true;
    case 0x97e218: fn_0097e218(c); return true;
    case 0x97e246: fn_0097e246(c); return true;
    case 0x97e25b: fn_0097e25b(c); return true;
    case 0x97e27b: fn_0097e27b(c); return true;
    case 0x97e2ae: fn_0097e2ae(c); return true;
    case 0x97e2e9: fn_0097e2e9(c); return true;
    case 0x97e30b: fn_0097e30b(c); return true;
    case 0x97e349: fn_0097e349(c); return true;
    case 0x97e373: fn_0097e373(c); return true;
    case 0x97e396: fn_0097e396(c); return true;
    case 0x97e3df: fn_0097e3df(c); return true;
    case 0x97e432: fn_0097e432(c); return true;
    case 0x97e477: fn_0097e477(c); return true;
    case 0x97e4b1: fn_0097e4b1(c); return true;
    case 0x97eaae: fn_0097eaae(c); return true;
    case 0x97eb23: fn_0097eb23(c); return true;
    case 0x97eb88: fn_0097eb88(c); return true;
    case 0x97ecf5: fn_0097ecf5(c); return true;
    case 0x97ee3f: fn_0097ee3f(c); return true;
    case 0x97ee92: fn_0097ee92(c); return true;
    case 0x97ef71: fn_0097ef71(c); return true;
    case 0x97ef88: fn_0097ef88(c); return true;
    case 0x97efb8: fn_0097efb8(c); return true;
    case 0x97eff0: fn_0097eff0(c); return true;
    case 0x97f00b: fn_0097f00b(c); return true;
    case 0x97f028: fn_0097f028(c); return true;
    case 0x97f178: fn_0097f178(c); return true;
    case 0x97f282: fn_0097f282(c); return true;
    case 0x97f29b: fn_0097f29b(c); return true;
    case 0x97f313: fn_0097f313(c); return true;
    case 0x97f344: fn_0097f344(c); return true;
    case 0x97f36e: fn_0097f36e(c); return true;
    case 0x97f388: fn_0097f388(c); return true;
    case 0x97f3a0: fn_0097f3a0(c); return true;
    case 0x97f3b8: fn_0097f3b8(c); return true;
    case 0x97f3d8: fn_0097f3d8(c); return true;
    case 0x97f406: fn_0097f406(c); return true;
    case 0x97f41b: fn_0097f41b(c); return true;
    case 0x97f43b: fn_0097f43b(c); return true;
    case 0x97f471: fn_0097f471(c); return true;
    case 0x97f488: fn_0097f488(c); return true;
    case 0x97f4a8: fn_0097f4a8(c); return true;
    case 0x97f4c8: fn_0097f4c8(c); return true;
    case 0x97f4e8: fn_0097f4e8(c); return true;
    case 0x97f52c: fn_0097f52c(c); return true;
    case 0x97f548: fn_0097f548(c); return true;
    case 0x97f568: fn_0097f568(c); return true;
    case 0x97f590: fn_0097f590(c); return true;
    case 0x97f5ab: fn_0097f5ab(c); return true;
    case 0x97f5cb: fn_0097f5cb(c); return true;
    case 0x97f5e8: fn_0097f5e8(c); return true;
    case 0x97f61e: fn_0097f61e(c); return true;
    case 0x97f676: fn_0097f676(c); return true;
    case 0x97f688: fn_0097f688(c); return true;
    case 0x97f6ab: fn_0097f6ab(c); return true;
    case 0x97f6c8: fn_0097f6c8(c); return true;
    case 0x97f701: fn_0097f701(c); return true;
    case 0x97f726: fn_0097f726(c); return true;
    case 0x97f789: fn_0097f789(c); return true;
    case 0x97f82a: fn_0097f82a(c); return true;
    case 0x97f85e: fn_0097f85e(c); return true;
    case 0x97f880: fn_0097f880(c); return true;
    case 0x97f903: fn_0097f903(c); return true;
    case 0x97f979: fn_0097f979(c); return true;
    case 0x97fa3a: fn_0097fa3a(c); return true;
    case 0x97fab9: fn_0097fab9(c); return true;
    case 0x97fb36: fn_0097fb36(c); return true;
    case 0x97fbbf: fn_0097fbbf(c); return true;
    case 0x97fbdb: fn_0097fbdb(c); return true;
    case 0x97fc03: fn_0097fc03(c); return true;
    case 0x97fc18: fn_0097fc18(c); return true;
    case 0x97fc5b: fn_0097fc5b(c); return true;
    case 0x97fca4: fn_0097fca4(c); return true;
    case 0x97fcb8: fn_0097fcb8(c); return true;
    case 0x97fcd0: fn_0097fcd0(c); return true;
    case 0x97fce0: fn_0097fce0(c); return true;
    case 0x97fd01: fn_0097fd01(c); return true;
    case 0x97fd21: fn_0097fd21(c); return true;
    case 0x97fd30: fn_0097fd30(c); return true;
    case 0x97fda3: fn_0097fda3(c); return true;
    case 0x97fdce: fn_0097fdce(c); return true;
    case 0x97fdfe: fn_0097fdfe(c); return true;
    case 0x97fe26: fn_0097fe26(c); return true;
    case 0x97fe3b: fn_0097fe3b(c); return true;
    case 0x97fe5b: fn_0097fe5b(c); return true;
    case 0x97fe7e: fn_0097fe7e(c); return true;
    case 0x97fe98: fn_0097fe98(c); return true;
    case 0x97fec3: fn_0097fec3(c); return true;
    case 0x97fed8: fn_0097fed8(c); return true;
    case 0x97ff5b: fn_0097ff5b(c); return true;
    case 0x97ff83: fn_0097ff83(c); return true;
    case 0x97ff98: fn_0097ff98(c); return true;
    case 0x97ffb8: fn_0097ffb8(c); return true;
    case 0x97ffe3: fn_0097ffe3(c); return true;
    default: return false;
    }
}
